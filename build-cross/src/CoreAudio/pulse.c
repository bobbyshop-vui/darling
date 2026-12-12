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
struct lazy_symbol __elf_lazy_symbol_pa_ascii_filter = { 0, "pa_ascii_filter" };
extern void __elf_lazy_pa_ascii_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ascii_filter\n___elf_lazy_pa_ascii_filter:\n\tadrp x16, ___elf_lazy_symbol_pa_ascii_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ascii_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ascii_filter = { 0, "pa_ascii_filter" };
__asm__(".text\n.align 2\n.globl _pa_ascii_filter\n_pa_ascii_filter:\n\tmflr r0\n\tbcl 20, 31, Lpa_ascii_filter$pb\nLpa_ascii_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ascii_filter-Lpa_ascii_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ascii_filter-Lpa_ascii_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ascii_filter() {
	__asm__(".symbol_resolver _pa_ascii_filter");
#if defined(__arm64__)
	return __elf_lazy_pa_ascii_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ascii_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ascii_valid = { 0, "pa_ascii_valid" };
extern void __elf_lazy_pa_ascii_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ascii_valid\n___elf_lazy_pa_ascii_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_ascii_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ascii_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ascii_valid = { 0, "pa_ascii_valid" };
__asm__(".text\n.align 2\n.globl _pa_ascii_valid\n_pa_ascii_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_ascii_valid$pb\nLpa_ascii_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ascii_valid-Lpa_ascii_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ascii_valid-Lpa_ascii_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ascii_valid() {
	__asm__(".symbol_resolver _pa_ascii_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_ascii_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ascii_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_per_second = { 0, "pa_bytes_per_second" };
extern void __elf_lazy_pa_bytes_per_second(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_bytes_per_second\n___elf_lazy_pa_bytes_per_second:\n\tadrp x16, ___elf_lazy_symbol_pa_bytes_per_second@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_bytes_per_second@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_per_second = { 0, "pa_bytes_per_second" };
__asm__(".text\n.align 2\n.globl _pa_bytes_per_second\n_pa_bytes_per_second:\n\tmflr r0\n\tbcl 20, 31, Lpa_bytes_per_second$pb\nLpa_bytes_per_second$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_bytes_per_second-Lpa_bytes_per_second$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_bytes_per_second-Lpa_bytes_per_second$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_bytes_per_second() {
	__asm__(".symbol_resolver _pa_bytes_per_second");
#if defined(__arm64__)
	return __elf_lazy_pa_bytes_per_second;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_bytes_per_second");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_snprint = { 0, "pa_bytes_snprint" };
extern void __elf_lazy_pa_bytes_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_bytes_snprint\n___elf_lazy_pa_bytes_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_bytes_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_bytes_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_snprint = { 0, "pa_bytes_snprint" };
__asm__(".text\n.align 2\n.globl _pa_bytes_snprint\n_pa_bytes_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_bytes_snprint$pb\nLpa_bytes_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_bytes_snprint-Lpa_bytes_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_bytes_snprint-Lpa_bytes_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_bytes_snprint() {
	__asm__(".symbol_resolver _pa_bytes_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_bytes_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_bytes_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_to_usec = { 0, "pa_bytes_to_usec" };
extern void __elf_lazy_pa_bytes_to_usec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_bytes_to_usec\n___elf_lazy_pa_bytes_to_usec:\n\tadrp x16, ___elf_lazy_symbol_pa_bytes_to_usec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_bytes_to_usec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_bytes_to_usec = { 0, "pa_bytes_to_usec" };
__asm__(".text\n.align 2\n.globl _pa_bytes_to_usec\n_pa_bytes_to_usec:\n\tmflr r0\n\tbcl 20, 31, Lpa_bytes_to_usec$pb\nLpa_bytes_to_usec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_bytes_to_usec-Lpa_bytes_to_usec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_bytes_to_usec-Lpa_bytes_to_usec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_bytes_to_usec() {
	__asm__(".symbol_resolver _pa_bytes_to_usec");
#if defined(__arm64__)
	return __elf_lazy_pa_bytes_to_usec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_bytes_to_usec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_balance = { 0, "pa_channel_map_can_balance" };
extern void __elf_lazy_pa_channel_map_can_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_can_balance\n___elf_lazy_pa_channel_map_can_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_can_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_can_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_balance = { 0, "pa_channel_map_can_balance" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_can_balance\n_pa_channel_map_can_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_can_balance$pb\nLpa_channel_map_can_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_can_balance-Lpa_channel_map_can_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_can_balance-Lpa_channel_map_can_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_can_balance() {
	__asm__(".symbol_resolver _pa_channel_map_can_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_can_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_can_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_fade = { 0, "pa_channel_map_can_fade" };
extern void __elf_lazy_pa_channel_map_can_fade(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_can_fade\n___elf_lazy_pa_channel_map_can_fade:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_can_fade@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_can_fade@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_fade = { 0, "pa_channel_map_can_fade" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_can_fade\n_pa_channel_map_can_fade:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_can_fade$pb\nLpa_channel_map_can_fade$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_can_fade-Lpa_channel_map_can_fade$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_can_fade-Lpa_channel_map_can_fade$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_can_fade() {
	__asm__(".symbol_resolver _pa_channel_map_can_fade");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_can_fade;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_can_fade");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_lfe_balance = { 0, "pa_channel_map_can_lfe_balance" };
extern void __elf_lazy_pa_channel_map_can_lfe_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_can_lfe_balance\n___elf_lazy_pa_channel_map_can_lfe_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_can_lfe_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_can_lfe_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_can_lfe_balance = { 0, "pa_channel_map_can_lfe_balance" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_can_lfe_balance\n_pa_channel_map_can_lfe_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_can_lfe_balance$pb\nLpa_channel_map_can_lfe_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_can_lfe_balance-Lpa_channel_map_can_lfe_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_can_lfe_balance-Lpa_channel_map_can_lfe_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_can_lfe_balance() {
	__asm__(".symbol_resolver _pa_channel_map_can_lfe_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_can_lfe_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_can_lfe_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_compatible = { 0, "pa_channel_map_compatible" };
extern void __elf_lazy_pa_channel_map_compatible(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_compatible\n___elf_lazy_pa_channel_map_compatible:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_compatible@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_compatible@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_compatible = { 0, "pa_channel_map_compatible" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_compatible\n_pa_channel_map_compatible:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_compatible$pb\nLpa_channel_map_compatible$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_compatible-Lpa_channel_map_compatible$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_compatible-Lpa_channel_map_compatible$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_compatible() {
	__asm__(".symbol_resolver _pa_channel_map_compatible");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_compatible;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_compatible");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_equal = { 0, "pa_channel_map_equal" };
extern void __elf_lazy_pa_channel_map_equal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_equal\n___elf_lazy_pa_channel_map_equal:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_equal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_equal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_equal = { 0, "pa_channel_map_equal" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_equal\n_pa_channel_map_equal:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_equal$pb\nLpa_channel_map_equal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_equal-Lpa_channel_map_equal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_equal-Lpa_channel_map_equal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_equal() {
	__asm__(".symbol_resolver _pa_channel_map_equal");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_equal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_equal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_has_position = { 0, "pa_channel_map_has_position" };
extern void __elf_lazy_pa_channel_map_has_position(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_has_position\n___elf_lazy_pa_channel_map_has_position:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_has_position@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_has_position@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_has_position = { 0, "pa_channel_map_has_position" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_has_position\n_pa_channel_map_has_position:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_has_position$pb\nLpa_channel_map_has_position$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_has_position-Lpa_channel_map_has_position$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_has_position-Lpa_channel_map_has_position$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_has_position() {
	__asm__(".symbol_resolver _pa_channel_map_has_position");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_has_position;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_has_position");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init = { 0, "pa_channel_map_init" };
extern void __elf_lazy_pa_channel_map_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_init\n___elf_lazy_pa_channel_map_init:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init = { 0, "pa_channel_map_init" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_init\n_pa_channel_map_init:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_init$pb\nLpa_channel_map_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_init-Lpa_channel_map_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_init-Lpa_channel_map_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_init() {
	__asm__(".symbol_resolver _pa_channel_map_init");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_auto = { 0, "pa_channel_map_init_auto" };
extern void __elf_lazy_pa_channel_map_init_auto(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_init_auto\n___elf_lazy_pa_channel_map_init_auto:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_init_auto@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_init_auto@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_auto = { 0, "pa_channel_map_init_auto" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_init_auto\n_pa_channel_map_init_auto:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_init_auto$pb\nLpa_channel_map_init_auto$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_init_auto-Lpa_channel_map_init_auto$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_init_auto-Lpa_channel_map_init_auto$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_init_auto() {
	__asm__(".symbol_resolver _pa_channel_map_init_auto");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_init_auto;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_init_auto");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_extend = { 0, "pa_channel_map_init_extend" };
extern void __elf_lazy_pa_channel_map_init_extend(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_init_extend\n___elf_lazy_pa_channel_map_init_extend:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_init_extend@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_init_extend@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_extend = { 0, "pa_channel_map_init_extend" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_init_extend\n_pa_channel_map_init_extend:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_init_extend$pb\nLpa_channel_map_init_extend$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_init_extend-Lpa_channel_map_init_extend$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_init_extend-Lpa_channel_map_init_extend$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_init_extend() {
	__asm__(".symbol_resolver _pa_channel_map_init_extend");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_init_extend;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_init_extend");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_mono = { 0, "pa_channel_map_init_mono" };
extern void __elf_lazy_pa_channel_map_init_mono(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_init_mono\n___elf_lazy_pa_channel_map_init_mono:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_init_mono@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_init_mono@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_mono = { 0, "pa_channel_map_init_mono" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_init_mono\n_pa_channel_map_init_mono:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_init_mono$pb\nLpa_channel_map_init_mono$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_init_mono-Lpa_channel_map_init_mono$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_init_mono-Lpa_channel_map_init_mono$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_init_mono() {
	__asm__(".symbol_resolver _pa_channel_map_init_mono");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_init_mono;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_init_mono");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_stereo = { 0, "pa_channel_map_init_stereo" };
extern void __elf_lazy_pa_channel_map_init_stereo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_init_stereo\n___elf_lazy_pa_channel_map_init_stereo:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_init_stereo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_init_stereo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_init_stereo = { 0, "pa_channel_map_init_stereo" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_init_stereo\n_pa_channel_map_init_stereo:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_init_stereo$pb\nLpa_channel_map_init_stereo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_init_stereo-Lpa_channel_map_init_stereo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_init_stereo-Lpa_channel_map_init_stereo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_init_stereo() {
	__asm__(".symbol_resolver _pa_channel_map_init_stereo");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_init_stereo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_init_stereo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_mask = { 0, "pa_channel_map_mask" };
extern void __elf_lazy_pa_channel_map_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_mask\n___elf_lazy_pa_channel_map_mask:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_mask = { 0, "pa_channel_map_mask" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_mask\n_pa_channel_map_mask:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_mask$pb\nLpa_channel_map_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_mask-Lpa_channel_map_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_mask-Lpa_channel_map_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_mask() {
	__asm__(".symbol_resolver _pa_channel_map_mask");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_parse = { 0, "pa_channel_map_parse" };
extern void __elf_lazy_pa_channel_map_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_parse\n___elf_lazy_pa_channel_map_parse:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_parse = { 0, "pa_channel_map_parse" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_parse\n_pa_channel_map_parse:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_parse$pb\nLpa_channel_map_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_parse-Lpa_channel_map_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_parse-Lpa_channel_map_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_parse() {
	__asm__(".symbol_resolver _pa_channel_map_parse");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_snprint = { 0, "pa_channel_map_snprint" };
extern void __elf_lazy_pa_channel_map_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_snprint\n___elf_lazy_pa_channel_map_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_snprint = { 0, "pa_channel_map_snprint" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_snprint\n_pa_channel_map_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_snprint$pb\nLpa_channel_map_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_snprint-Lpa_channel_map_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_snprint-Lpa_channel_map_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_snprint() {
	__asm__(".symbol_resolver _pa_channel_map_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_superset = { 0, "pa_channel_map_superset" };
extern void __elf_lazy_pa_channel_map_superset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_superset\n___elf_lazy_pa_channel_map_superset:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_superset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_superset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_superset = { 0, "pa_channel_map_superset" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_superset\n_pa_channel_map_superset:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_superset$pb\nLpa_channel_map_superset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_superset-Lpa_channel_map_superset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_superset-Lpa_channel_map_superset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_superset() {
	__asm__(".symbol_resolver _pa_channel_map_superset");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_superset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_superset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_to_name = { 0, "pa_channel_map_to_name" };
extern void __elf_lazy_pa_channel_map_to_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_to_name\n___elf_lazy_pa_channel_map_to_name:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_to_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_to_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_to_name = { 0, "pa_channel_map_to_name" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_to_name\n_pa_channel_map_to_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_to_name$pb\nLpa_channel_map_to_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_to_name-Lpa_channel_map_to_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_to_name-Lpa_channel_map_to_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_to_name() {
	__asm__(".symbol_resolver _pa_channel_map_to_name");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_to_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_to_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_to_pretty_name = { 0, "pa_channel_map_to_pretty_name" };
extern void __elf_lazy_pa_channel_map_to_pretty_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_to_pretty_name\n___elf_lazy_pa_channel_map_to_pretty_name:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_to_pretty_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_to_pretty_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_to_pretty_name = { 0, "pa_channel_map_to_pretty_name" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_to_pretty_name\n_pa_channel_map_to_pretty_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_to_pretty_name$pb\nLpa_channel_map_to_pretty_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_to_pretty_name-Lpa_channel_map_to_pretty_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_to_pretty_name-Lpa_channel_map_to_pretty_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_to_pretty_name() {
	__asm__(".symbol_resolver _pa_channel_map_to_pretty_name");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_to_pretty_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_to_pretty_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_valid = { 0, "pa_channel_map_valid" };
extern void __elf_lazy_pa_channel_map_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_map_valid\n___elf_lazy_pa_channel_map_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_map_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_map_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_map_valid = { 0, "pa_channel_map_valid" };
__asm__(".text\n.align 2\n.globl _pa_channel_map_valid\n_pa_channel_map_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_map_valid$pb\nLpa_channel_map_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_map_valid-Lpa_channel_map_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_map_valid-Lpa_channel_map_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_map_valid() {
	__asm__(".symbol_resolver _pa_channel_map_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_map_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_map_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_from_string = { 0, "pa_channel_position_from_string" };
extern void __elf_lazy_pa_channel_position_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_position_from_string\n___elf_lazy_pa_channel_position_from_string:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_position_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_position_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_from_string = { 0, "pa_channel_position_from_string" };
__asm__(".text\n.align 2\n.globl _pa_channel_position_from_string\n_pa_channel_position_from_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_position_from_string$pb\nLpa_channel_position_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_position_from_string-Lpa_channel_position_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_position_from_string-Lpa_channel_position_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_position_from_string() {
	__asm__(".symbol_resolver _pa_channel_position_from_string");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_position_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_position_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_to_pretty_string = { 0, "pa_channel_position_to_pretty_string" };
extern void __elf_lazy_pa_channel_position_to_pretty_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_position_to_pretty_string\n___elf_lazy_pa_channel_position_to_pretty_string:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_position_to_pretty_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_position_to_pretty_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_to_pretty_string = { 0, "pa_channel_position_to_pretty_string" };
__asm__(".text\n.align 2\n.globl _pa_channel_position_to_pretty_string\n_pa_channel_position_to_pretty_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_position_to_pretty_string$pb\nLpa_channel_position_to_pretty_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_position_to_pretty_string-Lpa_channel_position_to_pretty_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_position_to_pretty_string-Lpa_channel_position_to_pretty_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_position_to_pretty_string() {
	__asm__(".symbol_resolver _pa_channel_position_to_pretty_string");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_position_to_pretty_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_position_to_pretty_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_to_string = { 0, "pa_channel_position_to_string" };
extern void __elf_lazy_pa_channel_position_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channel_position_to_string\n___elf_lazy_pa_channel_position_to_string:\n\tadrp x16, ___elf_lazy_symbol_pa_channel_position_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channel_position_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channel_position_to_string = { 0, "pa_channel_position_to_string" };
__asm__(".text\n.align 2\n.globl _pa_channel_position_to_string\n_pa_channel_position_to_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_channel_position_to_string$pb\nLpa_channel_position_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channel_position_to_string-Lpa_channel_position_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channel_position_to_string-Lpa_channel_position_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channel_position_to_string() {
	__asm__(".symbol_resolver _pa_channel_position_to_string");
#if defined(__arm64__)
	return __elf_lazy_pa_channel_position_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channel_position_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channels_valid = { 0, "pa_channels_valid" };
extern void __elf_lazy_pa_channels_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_channels_valid\n___elf_lazy_pa_channels_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_channels_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_channels_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_channels_valid = { 0, "pa_channels_valid" };
__asm__(".text\n.align 2\n.globl _pa_channels_valid\n_pa_channels_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_channels_valid$pb\nLpa_channels_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_channels_valid-Lpa_channels_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_channels_valid-Lpa_channels_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_channels_valid() {
	__asm__(".symbol_resolver _pa_channels_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_channels_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_channels_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_add_autoload = { 0, "pa_context_add_autoload" };
extern void __elf_lazy_pa_context_add_autoload(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_add_autoload\n___elf_lazy_pa_context_add_autoload:\n\tadrp x16, ___elf_lazy_symbol_pa_context_add_autoload@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_add_autoload@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_add_autoload = { 0, "pa_context_add_autoload" };
__asm__(".text\n.align 2\n.globl _pa_context_add_autoload\n_pa_context_add_autoload:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_add_autoload$pb\nLpa_context_add_autoload$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_add_autoload-Lpa_context_add_autoload$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_add_autoload-Lpa_context_add_autoload$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_add_autoload() {
	__asm__(".symbol_resolver _pa_context_add_autoload");
#if defined(__arm64__)
	return __elf_lazy_pa_context_add_autoload;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_add_autoload");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_connect = { 0, "pa_context_connect" };
extern void __elf_lazy_pa_context_connect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_connect\n___elf_lazy_pa_context_connect:\n\tadrp x16, ___elf_lazy_symbol_pa_context_connect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_connect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_connect = { 0, "pa_context_connect" };
__asm__(".text\n.align 2\n.globl _pa_context_connect\n_pa_context_connect:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_connect$pb\nLpa_context_connect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_connect-Lpa_context_connect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_connect-Lpa_context_connect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_connect() {
	__asm__(".symbol_resolver _pa_context_connect");
#if defined(__arm64__)
	return __elf_lazy_pa_context_connect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_connect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_disconnect = { 0, "pa_context_disconnect" };
extern void __elf_lazy_pa_context_disconnect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_disconnect\n___elf_lazy_pa_context_disconnect:\n\tadrp x16, ___elf_lazy_symbol_pa_context_disconnect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_disconnect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_disconnect = { 0, "pa_context_disconnect" };
__asm__(".text\n.align 2\n.globl _pa_context_disconnect\n_pa_context_disconnect:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_disconnect$pb\nLpa_context_disconnect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_disconnect-Lpa_context_disconnect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_disconnect-Lpa_context_disconnect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_disconnect() {
	__asm__(".symbol_resolver _pa_context_disconnect");
#if defined(__arm64__)
	return __elf_lazy_pa_context_disconnect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_disconnect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_drain = { 0, "pa_context_drain" };
extern void __elf_lazy_pa_context_drain(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_drain\n___elf_lazy_pa_context_drain:\n\tadrp x16, ___elf_lazy_symbol_pa_context_drain@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_drain@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_drain = { 0, "pa_context_drain" };
__asm__(".text\n.align 2\n.globl _pa_context_drain\n_pa_context_drain:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_drain$pb\nLpa_context_drain$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_drain-Lpa_context_drain$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_drain-Lpa_context_drain$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_drain() {
	__asm__(".symbol_resolver _pa_context_drain");
#if defined(__arm64__)
	return __elf_lazy_pa_context_drain;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_drain");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_errno = { 0, "pa_context_errno" };
extern void __elf_lazy_pa_context_errno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_errno\n___elf_lazy_pa_context_errno:\n\tadrp x16, ___elf_lazy_symbol_pa_context_errno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_errno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_errno = { 0, "pa_context_errno" };
__asm__(".text\n.align 2\n.globl _pa_context_errno\n_pa_context_errno:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_errno$pb\nLpa_context_errno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_errno-Lpa_context_errno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_errno-Lpa_context_errno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_errno() {
	__asm__(".symbol_resolver _pa_context_errno");
#if defined(__arm64__)
	return __elf_lazy_pa_context_errno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_errno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_exit_daemon = { 0, "pa_context_exit_daemon" };
extern void __elf_lazy_pa_context_exit_daemon(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_exit_daemon\n___elf_lazy_pa_context_exit_daemon:\n\tadrp x16, ___elf_lazy_symbol_pa_context_exit_daemon@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_exit_daemon@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_exit_daemon = { 0, "pa_context_exit_daemon" };
__asm__(".text\n.align 2\n.globl _pa_context_exit_daemon\n_pa_context_exit_daemon:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_exit_daemon$pb\nLpa_context_exit_daemon$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_exit_daemon-Lpa_context_exit_daemon$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_exit_daemon-Lpa_context_exit_daemon$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_exit_daemon() {
	__asm__(".symbol_resolver _pa_context_exit_daemon");
#if defined(__arm64__)
	return __elf_lazy_pa_context_exit_daemon;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_exit_daemon");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_by_index = { 0, "pa_context_get_autoload_info_by_index" };
extern void __elf_lazy_pa_context_get_autoload_info_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_autoload_info_by_index\n___elf_lazy_pa_context_get_autoload_info_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_autoload_info_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_autoload_info_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_by_index = { 0, "pa_context_get_autoload_info_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_autoload_info_by_index\n_pa_context_get_autoload_info_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_autoload_info_by_index$pb\nLpa_context_get_autoload_info_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_autoload_info_by_index-Lpa_context_get_autoload_info_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_autoload_info_by_index-Lpa_context_get_autoload_info_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_autoload_info_by_index() {
	__asm__(".symbol_resolver _pa_context_get_autoload_info_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_autoload_info_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_autoload_info_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_by_name = { 0, "pa_context_get_autoload_info_by_name" };
extern void __elf_lazy_pa_context_get_autoload_info_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_autoload_info_by_name\n___elf_lazy_pa_context_get_autoload_info_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_autoload_info_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_autoload_info_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_by_name = { 0, "pa_context_get_autoload_info_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_get_autoload_info_by_name\n_pa_context_get_autoload_info_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_autoload_info_by_name$pb\nLpa_context_get_autoload_info_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_autoload_info_by_name-Lpa_context_get_autoload_info_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_autoload_info_by_name-Lpa_context_get_autoload_info_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_autoload_info_by_name() {
	__asm__(".symbol_resolver _pa_context_get_autoload_info_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_autoload_info_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_autoload_info_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_list = { 0, "pa_context_get_autoload_info_list" };
extern void __elf_lazy_pa_context_get_autoload_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_autoload_info_list\n___elf_lazy_pa_context_get_autoload_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_autoload_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_autoload_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_autoload_info_list = { 0, "pa_context_get_autoload_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_autoload_info_list\n_pa_context_get_autoload_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_autoload_info_list$pb\nLpa_context_get_autoload_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_autoload_info_list-Lpa_context_get_autoload_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_autoload_info_list-Lpa_context_get_autoload_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_autoload_info_list() {
	__asm__(".symbol_resolver _pa_context_get_autoload_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_autoload_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_autoload_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_by_index = { 0, "pa_context_get_card_info_by_index" };
extern void __elf_lazy_pa_context_get_card_info_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_card_info_by_index\n___elf_lazy_pa_context_get_card_info_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_card_info_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_card_info_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_by_index = { 0, "pa_context_get_card_info_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_card_info_by_index\n_pa_context_get_card_info_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_card_info_by_index$pb\nLpa_context_get_card_info_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_card_info_by_index-Lpa_context_get_card_info_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_card_info_by_index-Lpa_context_get_card_info_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_card_info_by_index() {
	__asm__(".symbol_resolver _pa_context_get_card_info_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_card_info_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_card_info_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_by_name = { 0, "pa_context_get_card_info_by_name" };
extern void __elf_lazy_pa_context_get_card_info_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_card_info_by_name\n___elf_lazy_pa_context_get_card_info_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_card_info_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_card_info_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_by_name = { 0, "pa_context_get_card_info_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_get_card_info_by_name\n_pa_context_get_card_info_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_card_info_by_name$pb\nLpa_context_get_card_info_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_card_info_by_name-Lpa_context_get_card_info_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_card_info_by_name-Lpa_context_get_card_info_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_card_info_by_name() {
	__asm__(".symbol_resolver _pa_context_get_card_info_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_card_info_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_card_info_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_list = { 0, "pa_context_get_card_info_list" };
extern void __elf_lazy_pa_context_get_card_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_card_info_list\n___elf_lazy_pa_context_get_card_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_card_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_card_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_card_info_list = { 0, "pa_context_get_card_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_card_info_list\n_pa_context_get_card_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_card_info_list$pb\nLpa_context_get_card_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_card_info_list-Lpa_context_get_card_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_card_info_list-Lpa_context_get_card_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_card_info_list() {
	__asm__(".symbol_resolver _pa_context_get_card_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_card_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_card_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_client_info = { 0, "pa_context_get_client_info" };
extern void __elf_lazy_pa_context_get_client_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_client_info\n___elf_lazy_pa_context_get_client_info:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_client_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_client_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_client_info = { 0, "pa_context_get_client_info" };
__asm__(".text\n.align 2\n.globl _pa_context_get_client_info\n_pa_context_get_client_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_client_info$pb\nLpa_context_get_client_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_client_info-Lpa_context_get_client_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_client_info-Lpa_context_get_client_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_client_info() {
	__asm__(".symbol_resolver _pa_context_get_client_info");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_client_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_client_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_client_info_list = { 0, "pa_context_get_client_info_list" };
extern void __elf_lazy_pa_context_get_client_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_client_info_list\n___elf_lazy_pa_context_get_client_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_client_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_client_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_client_info_list = { 0, "pa_context_get_client_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_client_info_list\n_pa_context_get_client_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_client_info_list$pb\nLpa_context_get_client_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_client_info_list-Lpa_context_get_client_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_client_info_list-Lpa_context_get_client_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_client_info_list() {
	__asm__(".symbol_resolver _pa_context_get_client_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_client_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_client_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_index = { 0, "pa_context_get_index" };
extern void __elf_lazy_pa_context_get_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_index\n___elf_lazy_pa_context_get_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_index = { 0, "pa_context_get_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_index\n_pa_context_get_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_index$pb\nLpa_context_get_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_index-Lpa_context_get_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_index-Lpa_context_get_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_index() {
	__asm__(".symbol_resolver _pa_context_get_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_module_info = { 0, "pa_context_get_module_info" };
extern void __elf_lazy_pa_context_get_module_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_module_info\n___elf_lazy_pa_context_get_module_info:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_module_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_module_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_module_info = { 0, "pa_context_get_module_info" };
__asm__(".text\n.align 2\n.globl _pa_context_get_module_info\n_pa_context_get_module_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_module_info$pb\nLpa_context_get_module_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_module_info-Lpa_context_get_module_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_module_info-Lpa_context_get_module_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_module_info() {
	__asm__(".symbol_resolver _pa_context_get_module_info");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_module_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_module_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_module_info_list = { 0, "pa_context_get_module_info_list" };
extern void __elf_lazy_pa_context_get_module_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_module_info_list\n___elf_lazy_pa_context_get_module_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_module_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_module_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_module_info_list = { 0, "pa_context_get_module_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_module_info_list\n_pa_context_get_module_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_module_info_list$pb\nLpa_context_get_module_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_module_info_list-Lpa_context_get_module_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_module_info_list-Lpa_context_get_module_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_module_info_list() {
	__asm__(".symbol_resolver _pa_context_get_module_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_module_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_module_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_protocol_version = { 0, "pa_context_get_protocol_version" };
extern void __elf_lazy_pa_context_get_protocol_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_protocol_version\n___elf_lazy_pa_context_get_protocol_version:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_protocol_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_protocol_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_protocol_version = { 0, "pa_context_get_protocol_version" };
__asm__(".text\n.align 2\n.globl _pa_context_get_protocol_version\n_pa_context_get_protocol_version:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_protocol_version$pb\nLpa_context_get_protocol_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_protocol_version-Lpa_context_get_protocol_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_protocol_version-Lpa_context_get_protocol_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_protocol_version() {
	__asm__(".symbol_resolver _pa_context_get_protocol_version");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_protocol_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_protocol_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_by_index = { 0, "pa_context_get_sample_info_by_index" };
extern void __elf_lazy_pa_context_get_sample_info_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sample_info_by_index\n___elf_lazy_pa_context_get_sample_info_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sample_info_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sample_info_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_by_index = { 0, "pa_context_get_sample_info_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sample_info_by_index\n_pa_context_get_sample_info_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sample_info_by_index$pb\nLpa_context_get_sample_info_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sample_info_by_index-Lpa_context_get_sample_info_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sample_info_by_index-Lpa_context_get_sample_info_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sample_info_by_index() {
	__asm__(".symbol_resolver _pa_context_get_sample_info_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sample_info_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sample_info_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_by_name = { 0, "pa_context_get_sample_info_by_name" };
extern void __elf_lazy_pa_context_get_sample_info_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sample_info_by_name\n___elf_lazy_pa_context_get_sample_info_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sample_info_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sample_info_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_by_name = { 0, "pa_context_get_sample_info_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sample_info_by_name\n_pa_context_get_sample_info_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sample_info_by_name$pb\nLpa_context_get_sample_info_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sample_info_by_name-Lpa_context_get_sample_info_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sample_info_by_name-Lpa_context_get_sample_info_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sample_info_by_name() {
	__asm__(".symbol_resolver _pa_context_get_sample_info_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sample_info_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sample_info_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_list = { 0, "pa_context_get_sample_info_list" };
extern void __elf_lazy_pa_context_get_sample_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sample_info_list\n___elf_lazy_pa_context_get_sample_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sample_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sample_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sample_info_list = { 0, "pa_context_get_sample_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sample_info_list\n_pa_context_get_sample_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sample_info_list$pb\nLpa_context_get_sample_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sample_info_list-Lpa_context_get_sample_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sample_info_list-Lpa_context_get_sample_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sample_info_list() {
	__asm__(".symbol_resolver _pa_context_get_sample_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sample_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sample_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server = { 0, "pa_context_get_server" };
extern void __elf_lazy_pa_context_get_server(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_server\n___elf_lazy_pa_context_get_server:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_server@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_server@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server = { 0, "pa_context_get_server" };
__asm__(".text\n.align 2\n.globl _pa_context_get_server\n_pa_context_get_server:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_server$pb\nLpa_context_get_server$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_server-Lpa_context_get_server$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_server-Lpa_context_get_server$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_server() {
	__asm__(".symbol_resolver _pa_context_get_server");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_server;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_server");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server_info = { 0, "pa_context_get_server_info" };
extern void __elf_lazy_pa_context_get_server_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_server_info\n___elf_lazy_pa_context_get_server_info:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_server_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_server_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server_info = { 0, "pa_context_get_server_info" };
__asm__(".text\n.align 2\n.globl _pa_context_get_server_info\n_pa_context_get_server_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_server_info$pb\nLpa_context_get_server_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_server_info-Lpa_context_get_server_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_server_info-Lpa_context_get_server_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_server_info() {
	__asm__(".symbol_resolver _pa_context_get_server_info");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_server_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_server_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server_protocol_version = { 0, "pa_context_get_server_protocol_version" };
extern void __elf_lazy_pa_context_get_server_protocol_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_server_protocol_version\n___elf_lazy_pa_context_get_server_protocol_version:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_server_protocol_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_server_protocol_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_server_protocol_version = { 0, "pa_context_get_server_protocol_version" };
__asm__(".text\n.align 2\n.globl _pa_context_get_server_protocol_version\n_pa_context_get_server_protocol_version:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_server_protocol_version$pb\nLpa_context_get_server_protocol_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_server_protocol_version-Lpa_context_get_server_protocol_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_server_protocol_version-Lpa_context_get_server_protocol_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_server_protocol_version() {
	__asm__(".symbol_resolver _pa_context_get_server_protocol_version");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_server_protocol_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_server_protocol_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_by_index = { 0, "pa_context_get_sink_info_by_index" };
extern void __elf_lazy_pa_context_get_sink_info_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sink_info_by_index\n___elf_lazy_pa_context_get_sink_info_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sink_info_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sink_info_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_by_index = { 0, "pa_context_get_sink_info_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sink_info_by_index\n_pa_context_get_sink_info_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sink_info_by_index$pb\nLpa_context_get_sink_info_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sink_info_by_index-Lpa_context_get_sink_info_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sink_info_by_index-Lpa_context_get_sink_info_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sink_info_by_index() {
	__asm__(".symbol_resolver _pa_context_get_sink_info_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sink_info_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sink_info_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_by_name = { 0, "pa_context_get_sink_info_by_name" };
extern void __elf_lazy_pa_context_get_sink_info_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sink_info_by_name\n___elf_lazy_pa_context_get_sink_info_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sink_info_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sink_info_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_by_name = { 0, "pa_context_get_sink_info_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sink_info_by_name\n_pa_context_get_sink_info_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sink_info_by_name$pb\nLpa_context_get_sink_info_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sink_info_by_name-Lpa_context_get_sink_info_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sink_info_by_name-Lpa_context_get_sink_info_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sink_info_by_name() {
	__asm__(".symbol_resolver _pa_context_get_sink_info_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sink_info_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sink_info_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_list = { 0, "pa_context_get_sink_info_list" };
extern void __elf_lazy_pa_context_get_sink_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sink_info_list\n___elf_lazy_pa_context_get_sink_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sink_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sink_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_info_list = { 0, "pa_context_get_sink_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sink_info_list\n_pa_context_get_sink_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sink_info_list$pb\nLpa_context_get_sink_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sink_info_list-Lpa_context_get_sink_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sink_info_list-Lpa_context_get_sink_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sink_info_list() {
	__asm__(".symbol_resolver _pa_context_get_sink_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sink_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sink_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_input_info = { 0, "pa_context_get_sink_input_info" };
extern void __elf_lazy_pa_context_get_sink_input_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sink_input_info\n___elf_lazy_pa_context_get_sink_input_info:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sink_input_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sink_input_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_input_info = { 0, "pa_context_get_sink_input_info" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sink_input_info\n_pa_context_get_sink_input_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sink_input_info$pb\nLpa_context_get_sink_input_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sink_input_info-Lpa_context_get_sink_input_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sink_input_info-Lpa_context_get_sink_input_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sink_input_info() {
	__asm__(".symbol_resolver _pa_context_get_sink_input_info");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sink_input_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sink_input_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_input_info_list = { 0, "pa_context_get_sink_input_info_list" };
extern void __elf_lazy_pa_context_get_sink_input_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_sink_input_info_list\n___elf_lazy_pa_context_get_sink_input_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_sink_input_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_sink_input_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_sink_input_info_list = { 0, "pa_context_get_sink_input_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_sink_input_info_list\n_pa_context_get_sink_input_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_sink_input_info_list$pb\nLpa_context_get_sink_input_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_sink_input_info_list-Lpa_context_get_sink_input_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_sink_input_info_list-Lpa_context_get_sink_input_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_sink_input_info_list() {
	__asm__(".symbol_resolver _pa_context_get_sink_input_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_sink_input_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_sink_input_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_by_index = { 0, "pa_context_get_source_info_by_index" };
extern void __elf_lazy_pa_context_get_source_info_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_source_info_by_index\n___elf_lazy_pa_context_get_source_info_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_source_info_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_source_info_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_by_index = { 0, "pa_context_get_source_info_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_get_source_info_by_index\n_pa_context_get_source_info_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_source_info_by_index$pb\nLpa_context_get_source_info_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_source_info_by_index-Lpa_context_get_source_info_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_source_info_by_index-Lpa_context_get_source_info_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_source_info_by_index() {
	__asm__(".symbol_resolver _pa_context_get_source_info_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_source_info_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_source_info_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_by_name = { 0, "pa_context_get_source_info_by_name" };
extern void __elf_lazy_pa_context_get_source_info_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_source_info_by_name\n___elf_lazy_pa_context_get_source_info_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_source_info_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_source_info_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_by_name = { 0, "pa_context_get_source_info_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_get_source_info_by_name\n_pa_context_get_source_info_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_source_info_by_name$pb\nLpa_context_get_source_info_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_source_info_by_name-Lpa_context_get_source_info_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_source_info_by_name-Lpa_context_get_source_info_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_source_info_by_name() {
	__asm__(".symbol_resolver _pa_context_get_source_info_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_source_info_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_source_info_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_list = { 0, "pa_context_get_source_info_list" };
extern void __elf_lazy_pa_context_get_source_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_source_info_list\n___elf_lazy_pa_context_get_source_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_source_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_source_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_info_list = { 0, "pa_context_get_source_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_source_info_list\n_pa_context_get_source_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_source_info_list$pb\nLpa_context_get_source_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_source_info_list-Lpa_context_get_source_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_source_info_list-Lpa_context_get_source_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_source_info_list() {
	__asm__(".symbol_resolver _pa_context_get_source_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_source_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_source_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_output_info = { 0, "pa_context_get_source_output_info" };
extern void __elf_lazy_pa_context_get_source_output_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_source_output_info\n___elf_lazy_pa_context_get_source_output_info:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_source_output_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_source_output_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_output_info = { 0, "pa_context_get_source_output_info" };
__asm__(".text\n.align 2\n.globl _pa_context_get_source_output_info\n_pa_context_get_source_output_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_source_output_info$pb\nLpa_context_get_source_output_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_source_output_info-Lpa_context_get_source_output_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_source_output_info-Lpa_context_get_source_output_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_source_output_info() {
	__asm__(".symbol_resolver _pa_context_get_source_output_info");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_source_output_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_source_output_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_output_info_list = { 0, "pa_context_get_source_output_info_list" };
extern void __elf_lazy_pa_context_get_source_output_info_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_source_output_info_list\n___elf_lazy_pa_context_get_source_output_info_list:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_source_output_info_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_source_output_info_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_source_output_info_list = { 0, "pa_context_get_source_output_info_list" };
__asm__(".text\n.align 2\n.globl _pa_context_get_source_output_info_list\n_pa_context_get_source_output_info_list:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_source_output_info_list$pb\nLpa_context_get_source_output_info_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_source_output_info_list-Lpa_context_get_source_output_info_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_source_output_info_list-Lpa_context_get_source_output_info_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_source_output_info_list() {
	__asm__(".symbol_resolver _pa_context_get_source_output_info_list");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_source_output_info_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_source_output_info_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_state = { 0, "pa_context_get_state" };
extern void __elf_lazy_pa_context_get_state(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_state\n___elf_lazy_pa_context_get_state:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_state@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_state@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_state = { 0, "pa_context_get_state" };
__asm__(".text\n.align 2\n.globl _pa_context_get_state\n_pa_context_get_state:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_state$pb\nLpa_context_get_state$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_state-Lpa_context_get_state$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_state-Lpa_context_get_state$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_state() {
	__asm__(".symbol_resolver _pa_context_get_state");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_state;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_state");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_tile_size = { 0, "pa_context_get_tile_size" };
extern void __elf_lazy_pa_context_get_tile_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_get_tile_size\n___elf_lazy_pa_context_get_tile_size:\n\tadrp x16, ___elf_lazy_symbol_pa_context_get_tile_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_get_tile_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_get_tile_size = { 0, "pa_context_get_tile_size" };
__asm__(".text\n.align 2\n.globl _pa_context_get_tile_size\n_pa_context_get_tile_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_get_tile_size$pb\nLpa_context_get_tile_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_get_tile_size-Lpa_context_get_tile_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_get_tile_size-Lpa_context_get_tile_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_get_tile_size() {
	__asm__(".symbol_resolver _pa_context_get_tile_size");
#if defined(__arm64__)
	return __elf_lazy_pa_context_get_tile_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_get_tile_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_is_local = { 0, "pa_context_is_local" };
extern void __elf_lazy_pa_context_is_local(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_is_local\n___elf_lazy_pa_context_is_local:\n\tadrp x16, ___elf_lazy_symbol_pa_context_is_local@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_is_local@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_is_local = { 0, "pa_context_is_local" };
__asm__(".text\n.align 2\n.globl _pa_context_is_local\n_pa_context_is_local:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_is_local$pb\nLpa_context_is_local$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_is_local-Lpa_context_is_local$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_is_local-Lpa_context_is_local$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_is_local() {
	__asm__(".symbol_resolver _pa_context_is_local");
#if defined(__arm64__)
	return __elf_lazy_pa_context_is_local;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_is_local");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_is_pending = { 0, "pa_context_is_pending" };
extern void __elf_lazy_pa_context_is_pending(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_is_pending\n___elf_lazy_pa_context_is_pending:\n\tadrp x16, ___elf_lazy_symbol_pa_context_is_pending@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_is_pending@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_is_pending = { 0, "pa_context_is_pending" };
__asm__(".text\n.align 2\n.globl _pa_context_is_pending\n_pa_context_is_pending:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_is_pending$pb\nLpa_context_is_pending$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_is_pending-Lpa_context_is_pending$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_is_pending-Lpa_context_is_pending$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_is_pending() {
	__asm__(".symbol_resolver _pa_context_is_pending");
#if defined(__arm64__)
	return __elf_lazy_pa_context_is_pending;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_is_pending");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_client = { 0, "pa_context_kill_client" };
extern void __elf_lazy_pa_context_kill_client(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_kill_client\n___elf_lazy_pa_context_kill_client:\n\tadrp x16, ___elf_lazy_symbol_pa_context_kill_client@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_kill_client@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_client = { 0, "pa_context_kill_client" };
__asm__(".text\n.align 2\n.globl _pa_context_kill_client\n_pa_context_kill_client:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_kill_client$pb\nLpa_context_kill_client$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_kill_client-Lpa_context_kill_client$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_kill_client-Lpa_context_kill_client$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_kill_client() {
	__asm__(".symbol_resolver _pa_context_kill_client");
#if defined(__arm64__)
	return __elf_lazy_pa_context_kill_client;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_kill_client");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_sink_input = { 0, "pa_context_kill_sink_input" };
extern void __elf_lazy_pa_context_kill_sink_input(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_kill_sink_input\n___elf_lazy_pa_context_kill_sink_input:\n\tadrp x16, ___elf_lazy_symbol_pa_context_kill_sink_input@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_kill_sink_input@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_sink_input = { 0, "pa_context_kill_sink_input" };
__asm__(".text\n.align 2\n.globl _pa_context_kill_sink_input\n_pa_context_kill_sink_input:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_kill_sink_input$pb\nLpa_context_kill_sink_input$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_kill_sink_input-Lpa_context_kill_sink_input$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_kill_sink_input-Lpa_context_kill_sink_input$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_kill_sink_input() {
	__asm__(".symbol_resolver _pa_context_kill_sink_input");
#if defined(__arm64__)
	return __elf_lazy_pa_context_kill_sink_input;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_kill_sink_input");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_source_output = { 0, "pa_context_kill_source_output" };
extern void __elf_lazy_pa_context_kill_source_output(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_kill_source_output\n___elf_lazy_pa_context_kill_source_output:\n\tadrp x16, ___elf_lazy_symbol_pa_context_kill_source_output@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_kill_source_output@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_kill_source_output = { 0, "pa_context_kill_source_output" };
__asm__(".text\n.align 2\n.globl _pa_context_kill_source_output\n_pa_context_kill_source_output:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_kill_source_output$pb\nLpa_context_kill_source_output$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_kill_source_output-Lpa_context_kill_source_output$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_kill_source_output-Lpa_context_kill_source_output$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_kill_source_output() {
	__asm__(".symbol_resolver _pa_context_kill_source_output");
#if defined(__arm64__)
	return __elf_lazy_pa_context_kill_source_output;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_kill_source_output");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_load_cookie_from_file = { 0, "pa_context_load_cookie_from_file" };
extern void __elf_lazy_pa_context_load_cookie_from_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_load_cookie_from_file\n___elf_lazy_pa_context_load_cookie_from_file:\n\tadrp x16, ___elf_lazy_symbol_pa_context_load_cookie_from_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_load_cookie_from_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_load_cookie_from_file = { 0, "pa_context_load_cookie_from_file" };
__asm__(".text\n.align 2\n.globl _pa_context_load_cookie_from_file\n_pa_context_load_cookie_from_file:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_load_cookie_from_file$pb\nLpa_context_load_cookie_from_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_load_cookie_from_file-Lpa_context_load_cookie_from_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_load_cookie_from_file-Lpa_context_load_cookie_from_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_load_cookie_from_file() {
	__asm__(".symbol_resolver _pa_context_load_cookie_from_file");
#if defined(__arm64__)
	return __elf_lazy_pa_context_load_cookie_from_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_load_cookie_from_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_load_module = { 0, "pa_context_load_module" };
extern void __elf_lazy_pa_context_load_module(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_load_module\n___elf_lazy_pa_context_load_module:\n\tadrp x16, ___elf_lazy_symbol_pa_context_load_module@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_load_module@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_load_module = { 0, "pa_context_load_module" };
__asm__(".text\n.align 2\n.globl _pa_context_load_module\n_pa_context_load_module:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_load_module$pb\nLpa_context_load_module$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_load_module-Lpa_context_load_module$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_load_module-Lpa_context_load_module$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_load_module() {
	__asm__(".symbol_resolver _pa_context_load_module");
#if defined(__arm64__)
	return __elf_lazy_pa_context_load_module;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_load_module");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_sink_input_by_index = { 0, "pa_context_move_sink_input_by_index" };
extern void __elf_lazy_pa_context_move_sink_input_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_move_sink_input_by_index\n___elf_lazy_pa_context_move_sink_input_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_move_sink_input_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_move_sink_input_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_sink_input_by_index = { 0, "pa_context_move_sink_input_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_move_sink_input_by_index\n_pa_context_move_sink_input_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_move_sink_input_by_index$pb\nLpa_context_move_sink_input_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_move_sink_input_by_index-Lpa_context_move_sink_input_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_move_sink_input_by_index-Lpa_context_move_sink_input_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_move_sink_input_by_index() {
	__asm__(".symbol_resolver _pa_context_move_sink_input_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_move_sink_input_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_move_sink_input_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_sink_input_by_name = { 0, "pa_context_move_sink_input_by_name" };
extern void __elf_lazy_pa_context_move_sink_input_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_move_sink_input_by_name\n___elf_lazy_pa_context_move_sink_input_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_move_sink_input_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_move_sink_input_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_sink_input_by_name = { 0, "pa_context_move_sink_input_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_move_sink_input_by_name\n_pa_context_move_sink_input_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_move_sink_input_by_name$pb\nLpa_context_move_sink_input_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_move_sink_input_by_name-Lpa_context_move_sink_input_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_move_sink_input_by_name-Lpa_context_move_sink_input_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_move_sink_input_by_name() {
	__asm__(".symbol_resolver _pa_context_move_sink_input_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_move_sink_input_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_move_sink_input_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_source_output_by_index = { 0, "pa_context_move_source_output_by_index" };
extern void __elf_lazy_pa_context_move_source_output_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_move_source_output_by_index\n___elf_lazy_pa_context_move_source_output_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_move_source_output_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_move_source_output_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_source_output_by_index = { 0, "pa_context_move_source_output_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_move_source_output_by_index\n_pa_context_move_source_output_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_move_source_output_by_index$pb\nLpa_context_move_source_output_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_move_source_output_by_index-Lpa_context_move_source_output_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_move_source_output_by_index-Lpa_context_move_source_output_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_move_source_output_by_index() {
	__asm__(".symbol_resolver _pa_context_move_source_output_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_move_source_output_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_move_source_output_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_source_output_by_name = { 0, "pa_context_move_source_output_by_name" };
extern void __elf_lazy_pa_context_move_source_output_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_move_source_output_by_name\n___elf_lazy_pa_context_move_source_output_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_move_source_output_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_move_source_output_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_move_source_output_by_name = { 0, "pa_context_move_source_output_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_move_source_output_by_name\n_pa_context_move_source_output_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_move_source_output_by_name$pb\nLpa_context_move_source_output_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_move_source_output_by_name-Lpa_context_move_source_output_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_move_source_output_by_name-Lpa_context_move_source_output_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_move_source_output_by_name() {
	__asm__(".symbol_resolver _pa_context_move_source_output_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_move_source_output_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_move_source_output_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_new = { 0, "pa_context_new" };
extern void __elf_lazy_pa_context_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_new\n___elf_lazy_pa_context_new:\n\tadrp x16, ___elf_lazy_symbol_pa_context_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_new = { 0, "pa_context_new" };
__asm__(".text\n.align 2\n.globl _pa_context_new\n_pa_context_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_new$pb\nLpa_context_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_new-Lpa_context_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_new-Lpa_context_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_new() {
	__asm__(".symbol_resolver _pa_context_new");
#if defined(__arm64__)
	return __elf_lazy_pa_context_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_new_with_proplist = { 0, "pa_context_new_with_proplist" };
extern void __elf_lazy_pa_context_new_with_proplist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_new_with_proplist\n___elf_lazy_pa_context_new_with_proplist:\n\tadrp x16, ___elf_lazy_symbol_pa_context_new_with_proplist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_new_with_proplist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_new_with_proplist = { 0, "pa_context_new_with_proplist" };
__asm__(".text\n.align 2\n.globl _pa_context_new_with_proplist\n_pa_context_new_with_proplist:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_new_with_proplist$pb\nLpa_context_new_with_proplist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_new_with_proplist-Lpa_context_new_with_proplist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_new_with_proplist-Lpa_context_new_with_proplist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_new_with_proplist() {
	__asm__(".symbol_resolver _pa_context_new_with_proplist");
#if defined(__arm64__)
	return __elf_lazy_pa_context_new_with_proplist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_new_with_proplist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_play_sample = { 0, "pa_context_play_sample" };
extern void __elf_lazy_pa_context_play_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_play_sample\n___elf_lazy_pa_context_play_sample:\n\tadrp x16, ___elf_lazy_symbol_pa_context_play_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_play_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_play_sample = { 0, "pa_context_play_sample" };
__asm__(".text\n.align 2\n.globl _pa_context_play_sample\n_pa_context_play_sample:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_play_sample$pb\nLpa_context_play_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_play_sample-Lpa_context_play_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_play_sample-Lpa_context_play_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_play_sample() {
	__asm__(".symbol_resolver _pa_context_play_sample");
#if defined(__arm64__)
	return __elf_lazy_pa_context_play_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_play_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_play_sample_with_proplist = { 0, "pa_context_play_sample_with_proplist" };
extern void __elf_lazy_pa_context_play_sample_with_proplist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_play_sample_with_proplist\n___elf_lazy_pa_context_play_sample_with_proplist:\n\tadrp x16, ___elf_lazy_symbol_pa_context_play_sample_with_proplist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_play_sample_with_proplist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_play_sample_with_proplist = { 0, "pa_context_play_sample_with_proplist" };
__asm__(".text\n.align 2\n.globl _pa_context_play_sample_with_proplist\n_pa_context_play_sample_with_proplist:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_play_sample_with_proplist$pb\nLpa_context_play_sample_with_proplist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_play_sample_with_proplist-Lpa_context_play_sample_with_proplist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_play_sample_with_proplist-Lpa_context_play_sample_with_proplist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_play_sample_with_proplist() {
	__asm__(".symbol_resolver _pa_context_play_sample_with_proplist");
#if defined(__arm64__)
	return __elf_lazy_pa_context_play_sample_with_proplist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_play_sample_with_proplist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_proplist_remove = { 0, "pa_context_proplist_remove" };
extern void __elf_lazy_pa_context_proplist_remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_proplist_remove\n___elf_lazy_pa_context_proplist_remove:\n\tadrp x16, ___elf_lazy_symbol_pa_context_proplist_remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_proplist_remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_proplist_remove = { 0, "pa_context_proplist_remove" };
__asm__(".text\n.align 2\n.globl _pa_context_proplist_remove\n_pa_context_proplist_remove:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_proplist_remove$pb\nLpa_context_proplist_remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_proplist_remove-Lpa_context_proplist_remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_proplist_remove-Lpa_context_proplist_remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_proplist_remove() {
	__asm__(".symbol_resolver _pa_context_proplist_remove");
#if defined(__arm64__)
	return __elf_lazy_pa_context_proplist_remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_proplist_remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_proplist_update = { 0, "pa_context_proplist_update" };
extern void __elf_lazy_pa_context_proplist_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_proplist_update\n___elf_lazy_pa_context_proplist_update:\n\tadrp x16, ___elf_lazy_symbol_pa_context_proplist_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_proplist_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_proplist_update = { 0, "pa_context_proplist_update" };
__asm__(".text\n.align 2\n.globl _pa_context_proplist_update\n_pa_context_proplist_update:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_proplist_update$pb\nLpa_context_proplist_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_proplist_update-Lpa_context_proplist_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_proplist_update-Lpa_context_proplist_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_proplist_update() {
	__asm__(".symbol_resolver _pa_context_proplist_update");
#if defined(__arm64__)
	return __elf_lazy_pa_context_proplist_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_proplist_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_ref = { 0, "pa_context_ref" };
extern void __elf_lazy_pa_context_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_ref\n___elf_lazy_pa_context_ref:\n\tadrp x16, ___elf_lazy_symbol_pa_context_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_ref = { 0, "pa_context_ref" };
__asm__(".text\n.align 2\n.globl _pa_context_ref\n_pa_context_ref:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_ref$pb\nLpa_context_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_ref-Lpa_context_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_ref-Lpa_context_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_ref() {
	__asm__(".symbol_resolver _pa_context_ref");
#if defined(__arm64__)
	return __elf_lazy_pa_context_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_autoload_by_index = { 0, "pa_context_remove_autoload_by_index" };
extern void __elf_lazy_pa_context_remove_autoload_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_remove_autoload_by_index\n___elf_lazy_pa_context_remove_autoload_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_remove_autoload_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_remove_autoload_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_autoload_by_index = { 0, "pa_context_remove_autoload_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_remove_autoload_by_index\n_pa_context_remove_autoload_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_remove_autoload_by_index$pb\nLpa_context_remove_autoload_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_remove_autoload_by_index-Lpa_context_remove_autoload_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_remove_autoload_by_index-Lpa_context_remove_autoload_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_remove_autoload_by_index() {
	__asm__(".symbol_resolver _pa_context_remove_autoload_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_remove_autoload_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_remove_autoload_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_autoload_by_name = { 0, "pa_context_remove_autoload_by_name" };
extern void __elf_lazy_pa_context_remove_autoload_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_remove_autoload_by_name\n___elf_lazy_pa_context_remove_autoload_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_remove_autoload_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_remove_autoload_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_autoload_by_name = { 0, "pa_context_remove_autoload_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_remove_autoload_by_name\n_pa_context_remove_autoload_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_remove_autoload_by_name$pb\nLpa_context_remove_autoload_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_remove_autoload_by_name-Lpa_context_remove_autoload_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_remove_autoload_by_name-Lpa_context_remove_autoload_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_remove_autoload_by_name() {
	__asm__(".symbol_resolver _pa_context_remove_autoload_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_remove_autoload_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_remove_autoload_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_sample = { 0, "pa_context_remove_sample" };
extern void __elf_lazy_pa_context_remove_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_remove_sample\n___elf_lazy_pa_context_remove_sample:\n\tadrp x16, ___elf_lazy_symbol_pa_context_remove_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_remove_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_remove_sample = { 0, "pa_context_remove_sample" };
__asm__(".text\n.align 2\n.globl _pa_context_remove_sample\n_pa_context_remove_sample:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_remove_sample$pb\nLpa_context_remove_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_remove_sample-Lpa_context_remove_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_remove_sample-Lpa_context_remove_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_remove_sample() {
	__asm__(".symbol_resolver _pa_context_remove_sample");
#if defined(__arm64__)
	return __elf_lazy_pa_context_remove_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_remove_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_rttime_new = { 0, "pa_context_rttime_new" };
extern void __elf_lazy_pa_context_rttime_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_rttime_new\n___elf_lazy_pa_context_rttime_new:\n\tadrp x16, ___elf_lazy_symbol_pa_context_rttime_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_rttime_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_rttime_new = { 0, "pa_context_rttime_new" };
__asm__(".text\n.align 2\n.globl _pa_context_rttime_new\n_pa_context_rttime_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_rttime_new$pb\nLpa_context_rttime_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_rttime_new-Lpa_context_rttime_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_rttime_new-Lpa_context_rttime_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_rttime_new() {
	__asm__(".symbol_resolver _pa_context_rttime_new");
#if defined(__arm64__)
	return __elf_lazy_pa_context_rttime_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_rttime_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_rttime_restart = { 0, "pa_context_rttime_restart" };
extern void __elf_lazy_pa_context_rttime_restart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_rttime_restart\n___elf_lazy_pa_context_rttime_restart:\n\tadrp x16, ___elf_lazy_symbol_pa_context_rttime_restart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_rttime_restart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_rttime_restart = { 0, "pa_context_rttime_restart" };
__asm__(".text\n.align 2\n.globl _pa_context_rttime_restart\n_pa_context_rttime_restart:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_rttime_restart$pb\nLpa_context_rttime_restart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_rttime_restart-Lpa_context_rttime_restart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_rttime_restart-Lpa_context_rttime_restart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_rttime_restart() {
	__asm__(".symbol_resolver _pa_context_rttime_restart");
#if defined(__arm64__)
	return __elf_lazy_pa_context_rttime_restart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_rttime_restart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_send_message_to_object = { 0, "pa_context_send_message_to_object" };
extern void __elf_lazy_pa_context_send_message_to_object(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_send_message_to_object\n___elf_lazy_pa_context_send_message_to_object:\n\tadrp x16, ___elf_lazy_symbol_pa_context_send_message_to_object@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_send_message_to_object@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_send_message_to_object = { 0, "pa_context_send_message_to_object" };
__asm__(".text\n.align 2\n.globl _pa_context_send_message_to_object\n_pa_context_send_message_to_object:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_send_message_to_object$pb\nLpa_context_send_message_to_object$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_send_message_to_object-Lpa_context_send_message_to_object$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_send_message_to_object-Lpa_context_send_message_to_object$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_send_message_to_object() {
	__asm__(".symbol_resolver _pa_context_send_message_to_object");
#if defined(__arm64__)
	return __elf_lazy_pa_context_send_message_to_object;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_send_message_to_object");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_card_profile_by_index = { 0, "pa_context_set_card_profile_by_index" };
extern void __elf_lazy_pa_context_set_card_profile_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_card_profile_by_index\n___elf_lazy_pa_context_set_card_profile_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_card_profile_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_card_profile_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_card_profile_by_index = { 0, "pa_context_set_card_profile_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_card_profile_by_index\n_pa_context_set_card_profile_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_card_profile_by_index$pb\nLpa_context_set_card_profile_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_card_profile_by_index-Lpa_context_set_card_profile_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_card_profile_by_index-Lpa_context_set_card_profile_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_card_profile_by_index() {
	__asm__(".symbol_resolver _pa_context_set_card_profile_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_card_profile_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_card_profile_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_card_profile_by_name = { 0, "pa_context_set_card_profile_by_name" };
extern void __elf_lazy_pa_context_set_card_profile_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_card_profile_by_name\n___elf_lazy_pa_context_set_card_profile_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_card_profile_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_card_profile_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_card_profile_by_name = { 0, "pa_context_set_card_profile_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_card_profile_by_name\n_pa_context_set_card_profile_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_card_profile_by_name$pb\nLpa_context_set_card_profile_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_card_profile_by_name-Lpa_context_set_card_profile_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_card_profile_by_name-Lpa_context_set_card_profile_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_card_profile_by_name() {
	__asm__(".symbol_resolver _pa_context_set_card_profile_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_card_profile_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_card_profile_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_default_sink = { 0, "pa_context_set_default_sink" };
extern void __elf_lazy_pa_context_set_default_sink(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_default_sink\n___elf_lazy_pa_context_set_default_sink:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_default_sink@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_default_sink@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_default_sink = { 0, "pa_context_set_default_sink" };
__asm__(".text\n.align 2\n.globl _pa_context_set_default_sink\n_pa_context_set_default_sink:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_default_sink$pb\nLpa_context_set_default_sink$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_default_sink-Lpa_context_set_default_sink$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_default_sink-Lpa_context_set_default_sink$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_default_sink() {
	__asm__(".symbol_resolver _pa_context_set_default_sink");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_default_sink;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_default_sink");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_default_source = { 0, "pa_context_set_default_source" };
extern void __elf_lazy_pa_context_set_default_source(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_default_source\n___elf_lazy_pa_context_set_default_source:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_default_source@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_default_source@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_default_source = { 0, "pa_context_set_default_source" };
__asm__(".text\n.align 2\n.globl _pa_context_set_default_source\n_pa_context_set_default_source:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_default_source$pb\nLpa_context_set_default_source$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_default_source-Lpa_context_set_default_source$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_default_source-Lpa_context_set_default_source$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_default_source() {
	__asm__(".symbol_resolver _pa_context_set_default_source");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_default_source;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_default_source");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_event_callback = { 0, "pa_context_set_event_callback" };
extern void __elf_lazy_pa_context_set_event_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_event_callback\n___elf_lazy_pa_context_set_event_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_event_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_event_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_event_callback = { 0, "pa_context_set_event_callback" };
__asm__(".text\n.align 2\n.globl _pa_context_set_event_callback\n_pa_context_set_event_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_event_callback$pb\nLpa_context_set_event_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_event_callback-Lpa_context_set_event_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_event_callback-Lpa_context_set_event_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_event_callback() {
	__asm__(".symbol_resolver _pa_context_set_event_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_event_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_event_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_name = { 0, "pa_context_set_name" };
extern void __elf_lazy_pa_context_set_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_name\n___elf_lazy_pa_context_set_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_name = { 0, "pa_context_set_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_name\n_pa_context_set_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_name$pb\nLpa_context_set_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_name-Lpa_context_set_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_name-Lpa_context_set_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_name() {
	__asm__(".symbol_resolver _pa_context_set_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_port_latency_offset = { 0, "pa_context_set_port_latency_offset" };
extern void __elf_lazy_pa_context_set_port_latency_offset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_port_latency_offset\n___elf_lazy_pa_context_set_port_latency_offset:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_port_latency_offset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_port_latency_offset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_port_latency_offset = { 0, "pa_context_set_port_latency_offset" };
__asm__(".text\n.align 2\n.globl _pa_context_set_port_latency_offset\n_pa_context_set_port_latency_offset:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_port_latency_offset$pb\nLpa_context_set_port_latency_offset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_port_latency_offset-Lpa_context_set_port_latency_offset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_port_latency_offset-Lpa_context_set_port_latency_offset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_port_latency_offset() {
	__asm__(".symbol_resolver _pa_context_set_port_latency_offset");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_port_latency_offset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_port_latency_offset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_input_mute = { 0, "pa_context_set_sink_input_mute" };
extern void __elf_lazy_pa_context_set_sink_input_mute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_input_mute\n___elf_lazy_pa_context_set_sink_input_mute:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_input_mute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_input_mute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_input_mute = { 0, "pa_context_set_sink_input_mute" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_input_mute\n_pa_context_set_sink_input_mute:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_input_mute$pb\nLpa_context_set_sink_input_mute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_input_mute-Lpa_context_set_sink_input_mute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_input_mute-Lpa_context_set_sink_input_mute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_input_mute() {
	__asm__(".symbol_resolver _pa_context_set_sink_input_mute");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_input_mute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_input_mute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_input_volume = { 0, "pa_context_set_sink_input_volume" };
extern void __elf_lazy_pa_context_set_sink_input_volume(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_input_volume\n___elf_lazy_pa_context_set_sink_input_volume:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_input_volume@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_input_volume@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_input_volume = { 0, "pa_context_set_sink_input_volume" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_input_volume\n_pa_context_set_sink_input_volume:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_input_volume$pb\nLpa_context_set_sink_input_volume$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_input_volume-Lpa_context_set_sink_input_volume$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_input_volume-Lpa_context_set_sink_input_volume$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_input_volume() {
	__asm__(".symbol_resolver _pa_context_set_sink_input_volume");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_input_volume;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_input_volume");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_mute_by_index = { 0, "pa_context_set_sink_mute_by_index" };
extern void __elf_lazy_pa_context_set_sink_mute_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_mute_by_index\n___elf_lazy_pa_context_set_sink_mute_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_mute_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_mute_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_mute_by_index = { 0, "pa_context_set_sink_mute_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_mute_by_index\n_pa_context_set_sink_mute_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_mute_by_index$pb\nLpa_context_set_sink_mute_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_mute_by_index-Lpa_context_set_sink_mute_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_mute_by_index-Lpa_context_set_sink_mute_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_mute_by_index() {
	__asm__(".symbol_resolver _pa_context_set_sink_mute_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_mute_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_mute_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_mute_by_name = { 0, "pa_context_set_sink_mute_by_name" };
extern void __elf_lazy_pa_context_set_sink_mute_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_mute_by_name\n___elf_lazy_pa_context_set_sink_mute_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_mute_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_mute_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_mute_by_name = { 0, "pa_context_set_sink_mute_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_mute_by_name\n_pa_context_set_sink_mute_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_mute_by_name$pb\nLpa_context_set_sink_mute_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_mute_by_name-Lpa_context_set_sink_mute_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_mute_by_name-Lpa_context_set_sink_mute_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_mute_by_name() {
	__asm__(".symbol_resolver _pa_context_set_sink_mute_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_mute_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_mute_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_port_by_index = { 0, "pa_context_set_sink_port_by_index" };
extern void __elf_lazy_pa_context_set_sink_port_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_port_by_index\n___elf_lazy_pa_context_set_sink_port_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_port_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_port_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_port_by_index = { 0, "pa_context_set_sink_port_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_port_by_index\n_pa_context_set_sink_port_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_port_by_index$pb\nLpa_context_set_sink_port_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_port_by_index-Lpa_context_set_sink_port_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_port_by_index-Lpa_context_set_sink_port_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_port_by_index() {
	__asm__(".symbol_resolver _pa_context_set_sink_port_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_port_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_port_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_port_by_name = { 0, "pa_context_set_sink_port_by_name" };
extern void __elf_lazy_pa_context_set_sink_port_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_port_by_name\n___elf_lazy_pa_context_set_sink_port_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_port_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_port_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_port_by_name = { 0, "pa_context_set_sink_port_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_port_by_name\n_pa_context_set_sink_port_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_port_by_name$pb\nLpa_context_set_sink_port_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_port_by_name-Lpa_context_set_sink_port_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_port_by_name-Lpa_context_set_sink_port_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_port_by_name() {
	__asm__(".symbol_resolver _pa_context_set_sink_port_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_port_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_port_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_volume_by_index = { 0, "pa_context_set_sink_volume_by_index" };
extern void __elf_lazy_pa_context_set_sink_volume_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_volume_by_index\n___elf_lazy_pa_context_set_sink_volume_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_volume_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_volume_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_volume_by_index = { 0, "pa_context_set_sink_volume_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_volume_by_index\n_pa_context_set_sink_volume_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_volume_by_index$pb\nLpa_context_set_sink_volume_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_volume_by_index-Lpa_context_set_sink_volume_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_volume_by_index-Lpa_context_set_sink_volume_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_volume_by_index() {
	__asm__(".symbol_resolver _pa_context_set_sink_volume_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_volume_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_volume_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_volume_by_name = { 0, "pa_context_set_sink_volume_by_name" };
extern void __elf_lazy_pa_context_set_sink_volume_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_sink_volume_by_name\n___elf_lazy_pa_context_set_sink_volume_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_sink_volume_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_sink_volume_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_sink_volume_by_name = { 0, "pa_context_set_sink_volume_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_sink_volume_by_name\n_pa_context_set_sink_volume_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_sink_volume_by_name$pb\nLpa_context_set_sink_volume_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_sink_volume_by_name-Lpa_context_set_sink_volume_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_sink_volume_by_name-Lpa_context_set_sink_volume_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_sink_volume_by_name() {
	__asm__(".symbol_resolver _pa_context_set_sink_volume_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_sink_volume_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_sink_volume_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_mute_by_index = { 0, "pa_context_set_source_mute_by_index" };
extern void __elf_lazy_pa_context_set_source_mute_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_mute_by_index\n___elf_lazy_pa_context_set_source_mute_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_mute_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_mute_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_mute_by_index = { 0, "pa_context_set_source_mute_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_mute_by_index\n_pa_context_set_source_mute_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_mute_by_index$pb\nLpa_context_set_source_mute_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_mute_by_index-Lpa_context_set_source_mute_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_mute_by_index-Lpa_context_set_source_mute_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_mute_by_index() {
	__asm__(".symbol_resolver _pa_context_set_source_mute_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_mute_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_mute_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_mute_by_name = { 0, "pa_context_set_source_mute_by_name" };
extern void __elf_lazy_pa_context_set_source_mute_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_mute_by_name\n___elf_lazy_pa_context_set_source_mute_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_mute_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_mute_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_mute_by_name = { 0, "pa_context_set_source_mute_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_mute_by_name\n_pa_context_set_source_mute_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_mute_by_name$pb\nLpa_context_set_source_mute_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_mute_by_name-Lpa_context_set_source_mute_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_mute_by_name-Lpa_context_set_source_mute_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_mute_by_name() {
	__asm__(".symbol_resolver _pa_context_set_source_mute_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_mute_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_mute_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_output_mute = { 0, "pa_context_set_source_output_mute" };
extern void __elf_lazy_pa_context_set_source_output_mute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_output_mute\n___elf_lazy_pa_context_set_source_output_mute:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_output_mute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_output_mute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_output_mute = { 0, "pa_context_set_source_output_mute" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_output_mute\n_pa_context_set_source_output_mute:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_output_mute$pb\nLpa_context_set_source_output_mute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_output_mute-Lpa_context_set_source_output_mute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_output_mute-Lpa_context_set_source_output_mute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_output_mute() {
	__asm__(".symbol_resolver _pa_context_set_source_output_mute");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_output_mute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_output_mute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_output_volume = { 0, "pa_context_set_source_output_volume" };
extern void __elf_lazy_pa_context_set_source_output_volume(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_output_volume\n___elf_lazy_pa_context_set_source_output_volume:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_output_volume@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_output_volume@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_output_volume = { 0, "pa_context_set_source_output_volume" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_output_volume\n_pa_context_set_source_output_volume:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_output_volume$pb\nLpa_context_set_source_output_volume$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_output_volume-Lpa_context_set_source_output_volume$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_output_volume-Lpa_context_set_source_output_volume$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_output_volume() {
	__asm__(".symbol_resolver _pa_context_set_source_output_volume");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_output_volume;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_output_volume");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_port_by_index = { 0, "pa_context_set_source_port_by_index" };
extern void __elf_lazy_pa_context_set_source_port_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_port_by_index\n___elf_lazy_pa_context_set_source_port_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_port_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_port_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_port_by_index = { 0, "pa_context_set_source_port_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_port_by_index\n_pa_context_set_source_port_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_port_by_index$pb\nLpa_context_set_source_port_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_port_by_index-Lpa_context_set_source_port_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_port_by_index-Lpa_context_set_source_port_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_port_by_index() {
	__asm__(".symbol_resolver _pa_context_set_source_port_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_port_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_port_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_port_by_name = { 0, "pa_context_set_source_port_by_name" };
extern void __elf_lazy_pa_context_set_source_port_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_port_by_name\n___elf_lazy_pa_context_set_source_port_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_port_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_port_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_port_by_name = { 0, "pa_context_set_source_port_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_port_by_name\n_pa_context_set_source_port_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_port_by_name$pb\nLpa_context_set_source_port_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_port_by_name-Lpa_context_set_source_port_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_port_by_name-Lpa_context_set_source_port_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_port_by_name() {
	__asm__(".symbol_resolver _pa_context_set_source_port_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_port_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_port_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_volume_by_index = { 0, "pa_context_set_source_volume_by_index" };
extern void __elf_lazy_pa_context_set_source_volume_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_volume_by_index\n___elf_lazy_pa_context_set_source_volume_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_volume_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_volume_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_volume_by_index = { 0, "pa_context_set_source_volume_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_volume_by_index\n_pa_context_set_source_volume_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_volume_by_index$pb\nLpa_context_set_source_volume_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_volume_by_index-Lpa_context_set_source_volume_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_volume_by_index-Lpa_context_set_source_volume_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_volume_by_index() {
	__asm__(".symbol_resolver _pa_context_set_source_volume_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_volume_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_volume_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_volume_by_name = { 0, "pa_context_set_source_volume_by_name" };
extern void __elf_lazy_pa_context_set_source_volume_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_source_volume_by_name\n___elf_lazy_pa_context_set_source_volume_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_source_volume_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_source_volume_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_source_volume_by_name = { 0, "pa_context_set_source_volume_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_set_source_volume_by_name\n_pa_context_set_source_volume_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_source_volume_by_name$pb\nLpa_context_set_source_volume_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_source_volume_by_name-Lpa_context_set_source_volume_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_source_volume_by_name-Lpa_context_set_source_volume_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_source_volume_by_name() {
	__asm__(".symbol_resolver _pa_context_set_source_volume_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_source_volume_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_source_volume_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_state_callback = { 0, "pa_context_set_state_callback" };
extern void __elf_lazy_pa_context_set_state_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_state_callback\n___elf_lazy_pa_context_set_state_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_state_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_state_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_state_callback = { 0, "pa_context_set_state_callback" };
__asm__(".text\n.align 2\n.globl _pa_context_set_state_callback\n_pa_context_set_state_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_state_callback$pb\nLpa_context_set_state_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_state_callback-Lpa_context_set_state_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_state_callback-Lpa_context_set_state_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_state_callback() {
	__asm__(".symbol_resolver _pa_context_set_state_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_state_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_state_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_subscribe_callback = { 0, "pa_context_set_subscribe_callback" };
extern void __elf_lazy_pa_context_set_subscribe_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_set_subscribe_callback\n___elf_lazy_pa_context_set_subscribe_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_context_set_subscribe_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_set_subscribe_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_set_subscribe_callback = { 0, "pa_context_set_subscribe_callback" };
__asm__(".text\n.align 2\n.globl _pa_context_set_subscribe_callback\n_pa_context_set_subscribe_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_set_subscribe_callback$pb\nLpa_context_set_subscribe_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_set_subscribe_callback-Lpa_context_set_subscribe_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_set_subscribe_callback-Lpa_context_set_subscribe_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_set_subscribe_callback() {
	__asm__(".symbol_resolver _pa_context_set_subscribe_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_context_set_subscribe_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_set_subscribe_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_stat = { 0, "pa_context_stat" };
extern void __elf_lazy_pa_context_stat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_stat\n___elf_lazy_pa_context_stat:\n\tadrp x16, ___elf_lazy_symbol_pa_context_stat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_stat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_stat = { 0, "pa_context_stat" };
__asm__(".text\n.align 2\n.globl _pa_context_stat\n_pa_context_stat:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_stat$pb\nLpa_context_stat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_stat-Lpa_context_stat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_stat-Lpa_context_stat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_stat() {
	__asm__(".symbol_resolver _pa_context_stat");
#if defined(__arm64__)
	return __elf_lazy_pa_context_stat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_stat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_subscribe = { 0, "pa_context_subscribe" };
extern void __elf_lazy_pa_context_subscribe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_subscribe\n___elf_lazy_pa_context_subscribe:\n\tadrp x16, ___elf_lazy_symbol_pa_context_subscribe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_subscribe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_subscribe = { 0, "pa_context_subscribe" };
__asm__(".text\n.align 2\n.globl _pa_context_subscribe\n_pa_context_subscribe:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_subscribe$pb\nLpa_context_subscribe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_subscribe-Lpa_context_subscribe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_subscribe-Lpa_context_subscribe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_subscribe() {
	__asm__(".symbol_resolver _pa_context_subscribe");
#if defined(__arm64__)
	return __elf_lazy_pa_context_subscribe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_subscribe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_sink_by_index = { 0, "pa_context_suspend_sink_by_index" };
extern void __elf_lazy_pa_context_suspend_sink_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_suspend_sink_by_index\n___elf_lazy_pa_context_suspend_sink_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_suspend_sink_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_suspend_sink_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_sink_by_index = { 0, "pa_context_suspend_sink_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_suspend_sink_by_index\n_pa_context_suspend_sink_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_suspend_sink_by_index$pb\nLpa_context_suspend_sink_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_suspend_sink_by_index-Lpa_context_suspend_sink_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_suspend_sink_by_index-Lpa_context_suspend_sink_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_suspend_sink_by_index() {
	__asm__(".symbol_resolver _pa_context_suspend_sink_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_suspend_sink_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_suspend_sink_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_sink_by_name = { 0, "pa_context_suspend_sink_by_name" };
extern void __elf_lazy_pa_context_suspend_sink_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_suspend_sink_by_name\n___elf_lazy_pa_context_suspend_sink_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_suspend_sink_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_suspend_sink_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_sink_by_name = { 0, "pa_context_suspend_sink_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_suspend_sink_by_name\n_pa_context_suspend_sink_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_suspend_sink_by_name$pb\nLpa_context_suspend_sink_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_suspend_sink_by_name-Lpa_context_suspend_sink_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_suspend_sink_by_name-Lpa_context_suspend_sink_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_suspend_sink_by_name() {
	__asm__(".symbol_resolver _pa_context_suspend_sink_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_suspend_sink_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_suspend_sink_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_source_by_index = { 0, "pa_context_suspend_source_by_index" };
extern void __elf_lazy_pa_context_suspend_source_by_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_suspend_source_by_index\n___elf_lazy_pa_context_suspend_source_by_index:\n\tadrp x16, ___elf_lazy_symbol_pa_context_suspend_source_by_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_suspend_source_by_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_source_by_index = { 0, "pa_context_suspend_source_by_index" };
__asm__(".text\n.align 2\n.globl _pa_context_suspend_source_by_index\n_pa_context_suspend_source_by_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_suspend_source_by_index$pb\nLpa_context_suspend_source_by_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_suspend_source_by_index-Lpa_context_suspend_source_by_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_suspend_source_by_index-Lpa_context_suspend_source_by_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_suspend_source_by_index() {
	__asm__(".symbol_resolver _pa_context_suspend_source_by_index");
#if defined(__arm64__)
	return __elf_lazy_pa_context_suspend_source_by_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_suspend_source_by_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_source_by_name = { 0, "pa_context_suspend_source_by_name" };
extern void __elf_lazy_pa_context_suspend_source_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_suspend_source_by_name\n___elf_lazy_pa_context_suspend_source_by_name:\n\tadrp x16, ___elf_lazy_symbol_pa_context_suspend_source_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_suspend_source_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_suspend_source_by_name = { 0, "pa_context_suspend_source_by_name" };
__asm__(".text\n.align 2\n.globl _pa_context_suspend_source_by_name\n_pa_context_suspend_source_by_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_suspend_source_by_name$pb\nLpa_context_suspend_source_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_suspend_source_by_name-Lpa_context_suspend_source_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_suspend_source_by_name-Lpa_context_suspend_source_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_suspend_source_by_name() {
	__asm__(".symbol_resolver _pa_context_suspend_source_by_name");
#if defined(__arm64__)
	return __elf_lazy_pa_context_suspend_source_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_suspend_source_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_unload_module = { 0, "pa_context_unload_module" };
extern void __elf_lazy_pa_context_unload_module(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_unload_module\n___elf_lazy_pa_context_unload_module:\n\tadrp x16, ___elf_lazy_symbol_pa_context_unload_module@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_unload_module@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_unload_module = { 0, "pa_context_unload_module" };
__asm__(".text\n.align 2\n.globl _pa_context_unload_module\n_pa_context_unload_module:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_unload_module$pb\nLpa_context_unload_module$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_unload_module-Lpa_context_unload_module$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_unload_module-Lpa_context_unload_module$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_unload_module() {
	__asm__(".symbol_resolver _pa_context_unload_module");
#if defined(__arm64__)
	return __elf_lazy_pa_context_unload_module;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_unload_module");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_unref = { 0, "pa_context_unref" };
extern void __elf_lazy_pa_context_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_context_unref\n___elf_lazy_pa_context_unref:\n\tadrp x16, ___elf_lazy_symbol_pa_context_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_context_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_context_unref = { 0, "pa_context_unref" };
__asm__(".text\n.align 2\n.globl _pa_context_unref\n_pa_context_unref:\n\tmflr r0\n\tbcl 20, 31, Lpa_context_unref$pb\nLpa_context_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_context_unref-Lpa_context_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_context_unref-Lpa_context_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_context_unref() {
	__asm__(".symbol_resolver _pa_context_unref");
#if defined(__arm64__)
	return __elf_lazy_pa_context_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_context_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_avg = { 0, "pa_cvolume_avg" };
extern void __elf_lazy_pa_cvolume_avg(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_avg\n___elf_lazy_pa_cvolume_avg:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_avg@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_avg@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_avg = { 0, "pa_cvolume_avg" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_avg\n_pa_cvolume_avg:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_avg$pb\nLpa_cvolume_avg$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_avg-Lpa_cvolume_avg$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_avg-Lpa_cvolume_avg$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_avg() {
	__asm__(".symbol_resolver _pa_cvolume_avg");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_avg;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_avg");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_avg_mask = { 0, "pa_cvolume_avg_mask" };
extern void __elf_lazy_pa_cvolume_avg_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_avg_mask\n___elf_lazy_pa_cvolume_avg_mask:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_avg_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_avg_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_avg_mask = { 0, "pa_cvolume_avg_mask" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_avg_mask\n_pa_cvolume_avg_mask:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_avg_mask$pb\nLpa_cvolume_avg_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_avg_mask-Lpa_cvolume_avg_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_avg_mask-Lpa_cvolume_avg_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_avg_mask() {
	__asm__(".symbol_resolver _pa_cvolume_avg_mask");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_avg_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_avg_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_channels_equal_to = { 0, "pa_cvolume_channels_equal_to" };
extern void __elf_lazy_pa_cvolume_channels_equal_to(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_channels_equal_to\n___elf_lazy_pa_cvolume_channels_equal_to:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_channels_equal_to@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_channels_equal_to@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_channels_equal_to = { 0, "pa_cvolume_channels_equal_to" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_channels_equal_to\n_pa_cvolume_channels_equal_to:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_channels_equal_to$pb\nLpa_cvolume_channels_equal_to$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_channels_equal_to-Lpa_cvolume_channels_equal_to$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_channels_equal_to-Lpa_cvolume_channels_equal_to$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_channels_equal_to() {
	__asm__(".symbol_resolver _pa_cvolume_channels_equal_to");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_channels_equal_to;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_channels_equal_to");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_compatible = { 0, "pa_cvolume_compatible" };
extern void __elf_lazy_pa_cvolume_compatible(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_compatible\n___elf_lazy_pa_cvolume_compatible:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_compatible@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_compatible@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_compatible = { 0, "pa_cvolume_compatible" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_compatible\n_pa_cvolume_compatible:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_compatible$pb\nLpa_cvolume_compatible$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_compatible-Lpa_cvolume_compatible$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_compatible-Lpa_cvolume_compatible$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_compatible() {
	__asm__(".symbol_resolver _pa_cvolume_compatible");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_compatible;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_compatible");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_compatible_with_channel_map = { 0, "pa_cvolume_compatible_with_channel_map" };
extern void __elf_lazy_pa_cvolume_compatible_with_channel_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_compatible_with_channel_map\n___elf_lazy_pa_cvolume_compatible_with_channel_map:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_compatible_with_channel_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_compatible_with_channel_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_compatible_with_channel_map = { 0, "pa_cvolume_compatible_with_channel_map" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_compatible_with_channel_map\n_pa_cvolume_compatible_with_channel_map:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_compatible_with_channel_map$pb\nLpa_cvolume_compatible_with_channel_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_compatible_with_channel_map-Lpa_cvolume_compatible_with_channel_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_compatible_with_channel_map-Lpa_cvolume_compatible_with_channel_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_compatible_with_channel_map() {
	__asm__(".symbol_resolver _pa_cvolume_compatible_with_channel_map");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_compatible_with_channel_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_compatible_with_channel_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_dec = { 0, "pa_cvolume_dec" };
extern void __elf_lazy_pa_cvolume_dec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_dec\n___elf_lazy_pa_cvolume_dec:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_dec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_dec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_dec = { 0, "pa_cvolume_dec" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_dec\n_pa_cvolume_dec:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_dec$pb\nLpa_cvolume_dec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_dec-Lpa_cvolume_dec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_dec-Lpa_cvolume_dec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_dec() {
	__asm__(".symbol_resolver _pa_cvolume_dec");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_dec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_dec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_equal = { 0, "pa_cvolume_equal" };
extern void __elf_lazy_pa_cvolume_equal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_equal\n___elf_lazy_pa_cvolume_equal:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_equal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_equal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_equal = { 0, "pa_cvolume_equal" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_equal\n_pa_cvolume_equal:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_equal$pb\nLpa_cvolume_equal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_equal-Lpa_cvolume_equal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_equal-Lpa_cvolume_equal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_equal() {
	__asm__(".symbol_resolver _pa_cvolume_equal");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_equal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_equal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_balance = { 0, "pa_cvolume_get_balance" };
extern void __elf_lazy_pa_cvolume_get_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_get_balance\n___elf_lazy_pa_cvolume_get_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_get_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_get_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_balance = { 0, "pa_cvolume_get_balance" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_get_balance\n_pa_cvolume_get_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_get_balance$pb\nLpa_cvolume_get_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_get_balance-Lpa_cvolume_get_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_get_balance-Lpa_cvolume_get_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_get_balance() {
	__asm__(".symbol_resolver _pa_cvolume_get_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_get_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_get_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_fade = { 0, "pa_cvolume_get_fade" };
extern void __elf_lazy_pa_cvolume_get_fade(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_get_fade\n___elf_lazy_pa_cvolume_get_fade:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_get_fade@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_get_fade@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_fade = { 0, "pa_cvolume_get_fade" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_get_fade\n_pa_cvolume_get_fade:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_get_fade$pb\nLpa_cvolume_get_fade$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_get_fade-Lpa_cvolume_get_fade$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_get_fade-Lpa_cvolume_get_fade$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_get_fade() {
	__asm__(".symbol_resolver _pa_cvolume_get_fade");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_get_fade;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_get_fade");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_lfe_balance = { 0, "pa_cvolume_get_lfe_balance" };
extern void __elf_lazy_pa_cvolume_get_lfe_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_get_lfe_balance\n___elf_lazy_pa_cvolume_get_lfe_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_get_lfe_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_get_lfe_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_lfe_balance = { 0, "pa_cvolume_get_lfe_balance" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_get_lfe_balance\n_pa_cvolume_get_lfe_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_get_lfe_balance$pb\nLpa_cvolume_get_lfe_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_get_lfe_balance-Lpa_cvolume_get_lfe_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_get_lfe_balance-Lpa_cvolume_get_lfe_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_get_lfe_balance() {
	__asm__(".symbol_resolver _pa_cvolume_get_lfe_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_get_lfe_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_get_lfe_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_position = { 0, "pa_cvolume_get_position" };
extern void __elf_lazy_pa_cvolume_get_position(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_get_position\n___elf_lazy_pa_cvolume_get_position:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_get_position@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_get_position@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_get_position = { 0, "pa_cvolume_get_position" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_get_position\n_pa_cvolume_get_position:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_get_position$pb\nLpa_cvolume_get_position$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_get_position-Lpa_cvolume_get_position$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_get_position-Lpa_cvolume_get_position$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_get_position() {
	__asm__(".symbol_resolver _pa_cvolume_get_position");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_get_position;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_get_position");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_inc = { 0, "pa_cvolume_inc" };
extern void __elf_lazy_pa_cvolume_inc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_inc\n___elf_lazy_pa_cvolume_inc:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_inc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_inc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_inc = { 0, "pa_cvolume_inc" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_inc\n_pa_cvolume_inc:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_inc$pb\nLpa_cvolume_inc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_inc-Lpa_cvolume_inc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_inc-Lpa_cvolume_inc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_inc() {
	__asm__(".symbol_resolver _pa_cvolume_inc");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_inc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_inc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_inc_clamp = { 0, "pa_cvolume_inc_clamp" };
extern void __elf_lazy_pa_cvolume_inc_clamp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_inc_clamp\n___elf_lazy_pa_cvolume_inc_clamp:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_inc_clamp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_inc_clamp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_inc_clamp = { 0, "pa_cvolume_inc_clamp" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_inc_clamp\n_pa_cvolume_inc_clamp:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_inc_clamp$pb\nLpa_cvolume_inc_clamp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_inc_clamp-Lpa_cvolume_inc_clamp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_inc_clamp-Lpa_cvolume_inc_clamp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_inc_clamp() {
	__asm__(".symbol_resolver _pa_cvolume_inc_clamp");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_inc_clamp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_inc_clamp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_init = { 0, "pa_cvolume_init" };
extern void __elf_lazy_pa_cvolume_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_init\n___elf_lazy_pa_cvolume_init:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_init = { 0, "pa_cvolume_init" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_init\n_pa_cvolume_init:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_init$pb\nLpa_cvolume_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_init-Lpa_cvolume_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_init-Lpa_cvolume_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_init() {
	__asm__(".symbol_resolver _pa_cvolume_init");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_max = { 0, "pa_cvolume_max" };
extern void __elf_lazy_pa_cvolume_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_max\n___elf_lazy_pa_cvolume_max:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_max = { 0, "pa_cvolume_max" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_max\n_pa_cvolume_max:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_max$pb\nLpa_cvolume_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_max-Lpa_cvolume_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_max-Lpa_cvolume_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_max() {
	__asm__(".symbol_resolver _pa_cvolume_max");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_max_mask = { 0, "pa_cvolume_max_mask" };
extern void __elf_lazy_pa_cvolume_max_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_max_mask\n___elf_lazy_pa_cvolume_max_mask:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_max_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_max_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_max_mask = { 0, "pa_cvolume_max_mask" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_max_mask\n_pa_cvolume_max_mask:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_max_mask$pb\nLpa_cvolume_max_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_max_mask-Lpa_cvolume_max_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_max_mask-Lpa_cvolume_max_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_max_mask() {
	__asm__(".symbol_resolver _pa_cvolume_max_mask");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_max_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_max_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_merge = { 0, "pa_cvolume_merge" };
extern void __elf_lazy_pa_cvolume_merge(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_merge\n___elf_lazy_pa_cvolume_merge:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_merge@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_merge@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_merge = { 0, "pa_cvolume_merge" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_merge\n_pa_cvolume_merge:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_merge$pb\nLpa_cvolume_merge$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_merge-Lpa_cvolume_merge$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_merge-Lpa_cvolume_merge$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_merge() {
	__asm__(".symbol_resolver _pa_cvolume_merge");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_merge;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_merge");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_min = { 0, "pa_cvolume_min" };
extern void __elf_lazy_pa_cvolume_min(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_min\n___elf_lazy_pa_cvolume_min:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_min@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_min@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_min = { 0, "pa_cvolume_min" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_min\n_pa_cvolume_min:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_min$pb\nLpa_cvolume_min$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_min-Lpa_cvolume_min$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_min-Lpa_cvolume_min$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_min() {
	__asm__(".symbol_resolver _pa_cvolume_min");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_min;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_min");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_min_mask = { 0, "pa_cvolume_min_mask" };
extern void __elf_lazy_pa_cvolume_min_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_min_mask\n___elf_lazy_pa_cvolume_min_mask:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_min_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_min_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_min_mask = { 0, "pa_cvolume_min_mask" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_min_mask\n_pa_cvolume_min_mask:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_min_mask$pb\nLpa_cvolume_min_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_min_mask-Lpa_cvolume_min_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_min_mask-Lpa_cvolume_min_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_min_mask() {
	__asm__(".symbol_resolver _pa_cvolume_min_mask");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_min_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_min_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_remap = { 0, "pa_cvolume_remap" };
extern void __elf_lazy_pa_cvolume_remap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_remap\n___elf_lazy_pa_cvolume_remap:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_remap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_remap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_remap = { 0, "pa_cvolume_remap" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_remap\n_pa_cvolume_remap:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_remap$pb\nLpa_cvolume_remap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_remap-Lpa_cvolume_remap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_remap-Lpa_cvolume_remap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_remap() {
	__asm__(".symbol_resolver _pa_cvolume_remap");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_remap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_remap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_scale = { 0, "pa_cvolume_scale" };
extern void __elf_lazy_pa_cvolume_scale(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_scale\n___elf_lazy_pa_cvolume_scale:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_scale@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_scale@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_scale = { 0, "pa_cvolume_scale" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_scale\n_pa_cvolume_scale:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_scale$pb\nLpa_cvolume_scale$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_scale-Lpa_cvolume_scale$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_scale-Lpa_cvolume_scale$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_scale() {
	__asm__(".symbol_resolver _pa_cvolume_scale");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_scale;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_scale");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_scale_mask = { 0, "pa_cvolume_scale_mask" };
extern void __elf_lazy_pa_cvolume_scale_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_scale_mask\n___elf_lazy_pa_cvolume_scale_mask:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_scale_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_scale_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_scale_mask = { 0, "pa_cvolume_scale_mask" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_scale_mask\n_pa_cvolume_scale_mask:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_scale_mask$pb\nLpa_cvolume_scale_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_scale_mask-Lpa_cvolume_scale_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_scale_mask-Lpa_cvolume_scale_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_scale_mask() {
	__asm__(".symbol_resolver _pa_cvolume_scale_mask");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_scale_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_scale_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set = { 0, "pa_cvolume_set" };
extern void __elf_lazy_pa_cvolume_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_set\n___elf_lazy_pa_cvolume_set:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set = { 0, "pa_cvolume_set" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_set\n_pa_cvolume_set:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_set$pb\nLpa_cvolume_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_set-Lpa_cvolume_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_set-Lpa_cvolume_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_set() {
	__asm__(".symbol_resolver _pa_cvolume_set");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_balance = { 0, "pa_cvolume_set_balance" };
extern void __elf_lazy_pa_cvolume_set_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_set_balance\n___elf_lazy_pa_cvolume_set_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_set_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_set_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_balance = { 0, "pa_cvolume_set_balance" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_set_balance\n_pa_cvolume_set_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_set_balance$pb\nLpa_cvolume_set_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_set_balance-Lpa_cvolume_set_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_set_balance-Lpa_cvolume_set_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_set_balance() {
	__asm__(".symbol_resolver _pa_cvolume_set_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_set_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_set_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_fade = { 0, "pa_cvolume_set_fade" };
extern void __elf_lazy_pa_cvolume_set_fade(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_set_fade\n___elf_lazy_pa_cvolume_set_fade:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_set_fade@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_set_fade@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_fade = { 0, "pa_cvolume_set_fade" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_set_fade\n_pa_cvolume_set_fade:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_set_fade$pb\nLpa_cvolume_set_fade$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_set_fade-Lpa_cvolume_set_fade$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_set_fade-Lpa_cvolume_set_fade$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_set_fade() {
	__asm__(".symbol_resolver _pa_cvolume_set_fade");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_set_fade;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_set_fade");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_lfe_balance = { 0, "pa_cvolume_set_lfe_balance" };
extern void __elf_lazy_pa_cvolume_set_lfe_balance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_set_lfe_balance\n___elf_lazy_pa_cvolume_set_lfe_balance:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_set_lfe_balance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_set_lfe_balance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_lfe_balance = { 0, "pa_cvolume_set_lfe_balance" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_set_lfe_balance\n_pa_cvolume_set_lfe_balance:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_set_lfe_balance$pb\nLpa_cvolume_set_lfe_balance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_set_lfe_balance-Lpa_cvolume_set_lfe_balance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_set_lfe_balance-Lpa_cvolume_set_lfe_balance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_set_lfe_balance() {
	__asm__(".symbol_resolver _pa_cvolume_set_lfe_balance");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_set_lfe_balance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_set_lfe_balance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_position = { 0, "pa_cvolume_set_position" };
extern void __elf_lazy_pa_cvolume_set_position(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_set_position\n___elf_lazy_pa_cvolume_set_position:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_set_position@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_set_position@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_set_position = { 0, "pa_cvolume_set_position" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_set_position\n_pa_cvolume_set_position:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_set_position$pb\nLpa_cvolume_set_position$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_set_position-Lpa_cvolume_set_position$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_set_position-Lpa_cvolume_set_position$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_set_position() {
	__asm__(".symbol_resolver _pa_cvolume_set_position");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_set_position;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_set_position");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_snprint = { 0, "pa_cvolume_snprint" };
extern void __elf_lazy_pa_cvolume_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_snprint\n___elf_lazy_pa_cvolume_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_snprint = { 0, "pa_cvolume_snprint" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_snprint\n_pa_cvolume_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_snprint$pb\nLpa_cvolume_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_snprint-Lpa_cvolume_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_snprint-Lpa_cvolume_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_snprint() {
	__asm__(".symbol_resolver _pa_cvolume_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_snprint_verbose = { 0, "pa_cvolume_snprint_verbose" };
extern void __elf_lazy_pa_cvolume_snprint_verbose(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_snprint_verbose\n___elf_lazy_pa_cvolume_snprint_verbose:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_snprint_verbose@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_snprint_verbose@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_snprint_verbose = { 0, "pa_cvolume_snprint_verbose" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_snprint_verbose\n_pa_cvolume_snprint_verbose:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_snprint_verbose$pb\nLpa_cvolume_snprint_verbose$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_snprint_verbose-Lpa_cvolume_snprint_verbose$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_snprint_verbose-Lpa_cvolume_snprint_verbose$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_snprint_verbose() {
	__asm__(".symbol_resolver _pa_cvolume_snprint_verbose");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_snprint_verbose;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_snprint_verbose");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_valid = { 0, "pa_cvolume_valid" };
extern void __elf_lazy_pa_cvolume_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_cvolume_valid\n___elf_lazy_pa_cvolume_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_cvolume_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_cvolume_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_cvolume_valid = { 0, "pa_cvolume_valid" };
__asm__(".text\n.align 2\n.globl _pa_cvolume_valid\n_pa_cvolume_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_cvolume_valid$pb\nLpa_cvolume_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_cvolume_valid-Lpa_cvolume_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_cvolume_valid-Lpa_cvolume_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_cvolume_valid() {
	__asm__(".symbol_resolver _pa_cvolume_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_cvolume_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_cvolume_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_direction_to_string = { 0, "pa_direction_to_string" };
extern void __elf_lazy_pa_direction_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_direction_to_string\n___elf_lazy_pa_direction_to_string:\n\tadrp x16, ___elf_lazy_symbol_pa_direction_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_direction_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_direction_to_string = { 0, "pa_direction_to_string" };
__asm__(".text\n.align 2\n.globl _pa_direction_to_string\n_pa_direction_to_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_direction_to_string$pb\nLpa_direction_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_direction_to_string-Lpa_direction_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_direction_to_string-Lpa_direction_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_direction_to_string() {
	__asm__(".symbol_resolver _pa_direction_to_string");
#if defined(__arm64__)
	return __elf_lazy_pa_direction_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_direction_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_direction_valid = { 0, "pa_direction_valid" };
extern void __elf_lazy_pa_direction_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_direction_valid\n___elf_lazy_pa_direction_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_direction_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_direction_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_direction_valid = { 0, "pa_direction_valid" };
__asm__(".text\n.align 2\n.globl _pa_direction_valid\n_pa_direction_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_direction_valid$pb\nLpa_direction_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_direction_valid-Lpa_direction_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_direction_valid-Lpa_direction_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_direction_valid() {
	__asm__(".symbol_resolver _pa_direction_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_direction_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_direction_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_encoding_from_string = { 0, "pa_encoding_from_string" };
extern void __elf_lazy_pa_encoding_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_encoding_from_string\n___elf_lazy_pa_encoding_from_string:\n\tadrp x16, ___elf_lazy_symbol_pa_encoding_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_encoding_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_encoding_from_string = { 0, "pa_encoding_from_string" };
__asm__(".text\n.align 2\n.globl _pa_encoding_from_string\n_pa_encoding_from_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_encoding_from_string$pb\nLpa_encoding_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_encoding_from_string-Lpa_encoding_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_encoding_from_string-Lpa_encoding_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_encoding_from_string() {
	__asm__(".symbol_resolver _pa_encoding_from_string");
#if defined(__arm64__)
	return __elf_lazy_pa_encoding_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_encoding_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_encoding_to_string = { 0, "pa_encoding_to_string" };
extern void __elf_lazy_pa_encoding_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_encoding_to_string\n___elf_lazy_pa_encoding_to_string:\n\tadrp x16, ___elf_lazy_symbol_pa_encoding_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_encoding_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_encoding_to_string = { 0, "pa_encoding_to_string" };
__asm__(".text\n.align 2\n.globl _pa_encoding_to_string\n_pa_encoding_to_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_encoding_to_string$pb\nLpa_encoding_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_encoding_to_string-Lpa_encoding_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_encoding_to_string-Lpa_encoding_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_encoding_to_string() {
	__asm__(".symbol_resolver _pa_encoding_to_string");
#if defined(__arm64__)
	return __elf_lazy_pa_encoding_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_encoding_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_delete = { 0, "pa_ext_device_manager_delete" };
extern void __elf_lazy_pa_ext_device_manager_delete(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_delete\n___elf_lazy_pa_ext_device_manager_delete:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_delete@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_delete@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_delete = { 0, "pa_ext_device_manager_delete" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_delete\n_pa_ext_device_manager_delete:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_delete$pb\nLpa_ext_device_manager_delete$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_delete-Lpa_ext_device_manager_delete$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_delete-Lpa_ext_device_manager_delete$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_delete() {
	__asm__(".symbol_resolver _pa_ext_device_manager_delete");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_delete;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_delete");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing = { 0, "pa_ext_device_manager_enable_role_device_priority_routing" };
extern void __elf_lazy_pa_ext_device_manager_enable_role_device_priority_routing(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_enable_role_device_priority_routing\n___elf_lazy_pa_ext_device_manager_enable_role_device_priority_routing:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing = { 0, "pa_ext_device_manager_enable_role_device_priority_routing" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_enable_role_device_priority_routing\n_pa_ext_device_manager_enable_role_device_priority_routing:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_enable_role_device_priority_routing$pb\nLpa_ext_device_manager_enable_role_device_priority_routing$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing-Lpa_ext_device_manager_enable_role_device_priority_routing$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_enable_role_device_priority_routing-Lpa_ext_device_manager_enable_role_device_priority_routing$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_enable_role_device_priority_routing() {
	__asm__(".symbol_resolver _pa_ext_device_manager_enable_role_device_priority_routing");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_enable_role_device_priority_routing;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_enable_role_device_priority_routing");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_read = { 0, "pa_ext_device_manager_read" };
extern void __elf_lazy_pa_ext_device_manager_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_read\n___elf_lazy_pa_ext_device_manager_read:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_read = { 0, "pa_ext_device_manager_read" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_read\n_pa_ext_device_manager_read:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_read$pb\nLpa_ext_device_manager_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_read-Lpa_ext_device_manager_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_read-Lpa_ext_device_manager_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_read() {
	__asm__(".symbol_resolver _pa_ext_device_manager_read");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role = { 0, "pa_ext_device_manager_reorder_devices_for_role" };
extern void __elf_lazy_pa_ext_device_manager_reorder_devices_for_role(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_reorder_devices_for_role\n___elf_lazy_pa_ext_device_manager_reorder_devices_for_role:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role = { 0, "pa_ext_device_manager_reorder_devices_for_role" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_reorder_devices_for_role\n_pa_ext_device_manager_reorder_devices_for_role:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_reorder_devices_for_role$pb\nLpa_ext_device_manager_reorder_devices_for_role$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role-Lpa_ext_device_manager_reorder_devices_for_role$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_reorder_devices_for_role-Lpa_ext_device_manager_reorder_devices_for_role$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_reorder_devices_for_role() {
	__asm__(".symbol_resolver _pa_ext_device_manager_reorder_devices_for_role");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_reorder_devices_for_role;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_reorder_devices_for_role");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_set_device_description = { 0, "pa_ext_device_manager_set_device_description" };
extern void __elf_lazy_pa_ext_device_manager_set_device_description(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_set_device_description\n___elf_lazy_pa_ext_device_manager_set_device_description:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_set_device_description@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_set_device_description@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_set_device_description = { 0, "pa_ext_device_manager_set_device_description" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_set_device_description\n_pa_ext_device_manager_set_device_description:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_set_device_description$pb\nLpa_ext_device_manager_set_device_description$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_set_device_description-Lpa_ext_device_manager_set_device_description$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_set_device_description-Lpa_ext_device_manager_set_device_description$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_set_device_description() {
	__asm__(".symbol_resolver _pa_ext_device_manager_set_device_description");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_set_device_description;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_set_device_description");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb = { 0, "pa_ext_device_manager_set_subscribe_cb" };
extern void __elf_lazy_pa_ext_device_manager_set_subscribe_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_set_subscribe_cb\n___elf_lazy_pa_ext_device_manager_set_subscribe_cb:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb = { 0, "pa_ext_device_manager_set_subscribe_cb" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_set_subscribe_cb\n_pa_ext_device_manager_set_subscribe_cb:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_set_subscribe_cb$pb\nLpa_ext_device_manager_set_subscribe_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb-Lpa_ext_device_manager_set_subscribe_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_set_subscribe_cb-Lpa_ext_device_manager_set_subscribe_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_set_subscribe_cb() {
	__asm__(".symbol_resolver _pa_ext_device_manager_set_subscribe_cb");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_set_subscribe_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_set_subscribe_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_subscribe = { 0, "pa_ext_device_manager_subscribe" };
extern void __elf_lazy_pa_ext_device_manager_subscribe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_subscribe\n___elf_lazy_pa_ext_device_manager_subscribe:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_subscribe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_subscribe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_subscribe = { 0, "pa_ext_device_manager_subscribe" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_subscribe\n_pa_ext_device_manager_subscribe:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_subscribe$pb\nLpa_ext_device_manager_subscribe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_subscribe-Lpa_ext_device_manager_subscribe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_subscribe-Lpa_ext_device_manager_subscribe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_subscribe() {
	__asm__(".symbol_resolver _pa_ext_device_manager_subscribe");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_subscribe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_subscribe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_test = { 0, "pa_ext_device_manager_test" };
extern void __elf_lazy_pa_ext_device_manager_test(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_manager_test\n___elf_lazy_pa_ext_device_manager_test:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_manager_test@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_manager_test@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_manager_test = { 0, "pa_ext_device_manager_test" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_manager_test\n_pa_ext_device_manager_test:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_manager_test$pb\nLpa_ext_device_manager_test$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_manager_test-Lpa_ext_device_manager_test$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_manager_test-Lpa_ext_device_manager_test$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_manager_test() {
	__asm__(".symbol_resolver _pa_ext_device_manager_test");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_manager_test;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_manager_test");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_read_formats = { 0, "pa_ext_device_restore_read_formats" };
extern void __elf_lazy_pa_ext_device_restore_read_formats(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_read_formats\n___elf_lazy_pa_ext_device_restore_read_formats:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_read_formats@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_read_formats@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_read_formats = { 0, "pa_ext_device_restore_read_formats" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_read_formats\n_pa_ext_device_restore_read_formats:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_read_formats$pb\nLpa_ext_device_restore_read_formats$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_read_formats-Lpa_ext_device_restore_read_formats$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_read_formats-Lpa_ext_device_restore_read_formats$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_read_formats() {
	__asm__(".symbol_resolver _pa_ext_device_restore_read_formats");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_read_formats;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_read_formats");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_read_formats_all = { 0, "pa_ext_device_restore_read_formats_all" };
extern void __elf_lazy_pa_ext_device_restore_read_formats_all(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_read_formats_all\n___elf_lazy_pa_ext_device_restore_read_formats_all:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_read_formats_all@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_read_formats_all@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_read_formats_all = { 0, "pa_ext_device_restore_read_formats_all" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_read_formats_all\n_pa_ext_device_restore_read_formats_all:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_read_formats_all$pb\nLpa_ext_device_restore_read_formats_all$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_read_formats_all-Lpa_ext_device_restore_read_formats_all$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_read_formats_all-Lpa_ext_device_restore_read_formats_all$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_read_formats_all() {
	__asm__(".symbol_resolver _pa_ext_device_restore_read_formats_all");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_read_formats_all;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_read_formats_all");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_save_formats = { 0, "pa_ext_device_restore_save_formats" };
extern void __elf_lazy_pa_ext_device_restore_save_formats(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_save_formats\n___elf_lazy_pa_ext_device_restore_save_formats:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_save_formats@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_save_formats@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_save_formats = { 0, "pa_ext_device_restore_save_formats" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_save_formats\n_pa_ext_device_restore_save_formats:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_save_formats$pb\nLpa_ext_device_restore_save_formats$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_save_formats-Lpa_ext_device_restore_save_formats$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_save_formats-Lpa_ext_device_restore_save_formats$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_save_formats() {
	__asm__(".symbol_resolver _pa_ext_device_restore_save_formats");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_save_formats;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_save_formats");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb = { 0, "pa_ext_device_restore_set_subscribe_cb" };
extern void __elf_lazy_pa_ext_device_restore_set_subscribe_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_set_subscribe_cb\n___elf_lazy_pa_ext_device_restore_set_subscribe_cb:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb = { 0, "pa_ext_device_restore_set_subscribe_cb" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_set_subscribe_cb\n_pa_ext_device_restore_set_subscribe_cb:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_set_subscribe_cb$pb\nLpa_ext_device_restore_set_subscribe_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb-Lpa_ext_device_restore_set_subscribe_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_set_subscribe_cb-Lpa_ext_device_restore_set_subscribe_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_set_subscribe_cb() {
	__asm__(".symbol_resolver _pa_ext_device_restore_set_subscribe_cb");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_set_subscribe_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_set_subscribe_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_subscribe = { 0, "pa_ext_device_restore_subscribe" };
extern void __elf_lazy_pa_ext_device_restore_subscribe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_subscribe\n___elf_lazy_pa_ext_device_restore_subscribe:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_subscribe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_subscribe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_subscribe = { 0, "pa_ext_device_restore_subscribe" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_subscribe\n_pa_ext_device_restore_subscribe:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_subscribe$pb\nLpa_ext_device_restore_subscribe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_subscribe-Lpa_ext_device_restore_subscribe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_subscribe-Lpa_ext_device_restore_subscribe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_subscribe() {
	__asm__(".symbol_resolver _pa_ext_device_restore_subscribe");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_subscribe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_subscribe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_test = { 0, "pa_ext_device_restore_test" };
extern void __elf_lazy_pa_ext_device_restore_test(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_device_restore_test\n___elf_lazy_pa_ext_device_restore_test:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_device_restore_test@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_device_restore_test@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_device_restore_test = { 0, "pa_ext_device_restore_test" };
__asm__(".text\n.align 2\n.globl _pa_ext_device_restore_test\n_pa_ext_device_restore_test:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_device_restore_test$pb\nLpa_ext_device_restore_test$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_device_restore_test-Lpa_ext_device_restore_test$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_device_restore_test-Lpa_ext_device_restore_test$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_device_restore_test() {
	__asm__(".symbol_resolver _pa_ext_device_restore_test");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_device_restore_test;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_device_restore_test");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_delete = { 0, "pa_ext_stream_restore_delete" };
extern void __elf_lazy_pa_ext_stream_restore_delete(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_delete\n___elf_lazy_pa_ext_stream_restore_delete:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_delete@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_delete@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_delete = { 0, "pa_ext_stream_restore_delete" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_delete\n_pa_ext_stream_restore_delete:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_delete$pb\nLpa_ext_stream_restore_delete$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_delete-Lpa_ext_stream_restore_delete$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_delete-Lpa_ext_stream_restore_delete$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_delete() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_delete");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_delete;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_delete");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_read = { 0, "pa_ext_stream_restore_read" };
extern void __elf_lazy_pa_ext_stream_restore_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_read\n___elf_lazy_pa_ext_stream_restore_read:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_read = { 0, "pa_ext_stream_restore_read" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_read\n_pa_ext_stream_restore_read:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_read$pb\nLpa_ext_stream_restore_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_read-Lpa_ext_stream_restore_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_read-Lpa_ext_stream_restore_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_read() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_read");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb = { 0, "pa_ext_stream_restore_set_subscribe_cb" };
extern void __elf_lazy_pa_ext_stream_restore_set_subscribe_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_set_subscribe_cb\n___elf_lazy_pa_ext_stream_restore_set_subscribe_cb:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb = { 0, "pa_ext_stream_restore_set_subscribe_cb" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_set_subscribe_cb\n_pa_ext_stream_restore_set_subscribe_cb:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_set_subscribe_cb$pb\nLpa_ext_stream_restore_set_subscribe_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb-Lpa_ext_stream_restore_set_subscribe_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_set_subscribe_cb-Lpa_ext_stream_restore_set_subscribe_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_set_subscribe_cb() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_set_subscribe_cb");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_set_subscribe_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_set_subscribe_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_subscribe = { 0, "pa_ext_stream_restore_subscribe" };
extern void __elf_lazy_pa_ext_stream_restore_subscribe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_subscribe\n___elf_lazy_pa_ext_stream_restore_subscribe:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_subscribe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_subscribe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_subscribe = { 0, "pa_ext_stream_restore_subscribe" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_subscribe\n_pa_ext_stream_restore_subscribe:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_subscribe$pb\nLpa_ext_stream_restore_subscribe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_subscribe-Lpa_ext_stream_restore_subscribe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_subscribe-Lpa_ext_stream_restore_subscribe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_subscribe() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_subscribe");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_subscribe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_subscribe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_test = { 0, "pa_ext_stream_restore_test" };
extern void __elf_lazy_pa_ext_stream_restore_test(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_test\n___elf_lazy_pa_ext_stream_restore_test:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_test@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_test@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_test = { 0, "pa_ext_stream_restore_test" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_test\n_pa_ext_stream_restore_test:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_test$pb\nLpa_ext_stream_restore_test$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_test-Lpa_ext_stream_restore_test$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_test-Lpa_ext_stream_restore_test$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_test() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_test");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_test;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_test");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_write = { 0, "pa_ext_stream_restore_write" };
extern void __elf_lazy_pa_ext_stream_restore_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_ext_stream_restore_write\n___elf_lazy_pa_ext_stream_restore_write:\n\tadrp x16, ___elf_lazy_symbol_pa_ext_stream_restore_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_ext_stream_restore_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_ext_stream_restore_write = { 0, "pa_ext_stream_restore_write" };
__asm__(".text\n.align 2\n.globl _pa_ext_stream_restore_write\n_pa_ext_stream_restore_write:\n\tmflr r0\n\tbcl 20, 31, Lpa_ext_stream_restore_write$pb\nLpa_ext_stream_restore_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_ext_stream_restore_write-Lpa_ext_stream_restore_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_ext_stream_restore_write-Lpa_ext_stream_restore_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_ext_stream_restore_write() {
	__asm__(".symbol_resolver _pa_ext_stream_restore_write");
#if defined(__arm64__)
	return __elf_lazy_pa_ext_stream_restore_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_ext_stream_restore_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_copy = { 0, "pa_format_info_copy" };
extern void __elf_lazy_pa_format_info_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_copy\n___elf_lazy_pa_format_info_copy:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_copy = { 0, "pa_format_info_copy" };
__asm__(".text\n.align 2\n.globl _pa_format_info_copy\n_pa_format_info_copy:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_copy$pb\nLpa_format_info_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_copy-Lpa_format_info_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_copy-Lpa_format_info_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_copy() {
	__asm__(".symbol_resolver _pa_format_info_copy");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_free = { 0, "pa_format_info_free" };
extern void __elf_lazy_pa_format_info_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_free\n___elf_lazy_pa_format_info_free:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_free = { 0, "pa_format_info_free" };
__asm__(".text\n.align 2\n.globl _pa_format_info_free\n_pa_format_info_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_free$pb\nLpa_format_info_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_free-Lpa_format_info_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_free-Lpa_format_info_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_free() {
	__asm__(".symbol_resolver _pa_format_info_free");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_free_string_array = { 0, "pa_format_info_free_string_array" };
extern void __elf_lazy_pa_format_info_free_string_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_free_string_array\n___elf_lazy_pa_format_info_free_string_array:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_free_string_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_free_string_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_free_string_array = { 0, "pa_format_info_free_string_array" };
__asm__(".text\n.align 2\n.globl _pa_format_info_free_string_array\n_pa_format_info_free_string_array:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_free_string_array$pb\nLpa_format_info_free_string_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_free_string_array-Lpa_format_info_free_string_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_free_string_array-Lpa_format_info_free_string_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_free_string_array() {
	__asm__(".symbol_resolver _pa_format_info_free_string_array");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_free_string_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_free_string_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_from_sample_spec = { 0, "pa_format_info_from_sample_spec" };
extern void __elf_lazy_pa_format_info_from_sample_spec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_from_sample_spec\n___elf_lazy_pa_format_info_from_sample_spec:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_from_sample_spec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_from_sample_spec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_from_sample_spec = { 0, "pa_format_info_from_sample_spec" };
__asm__(".text\n.align 2\n.globl _pa_format_info_from_sample_spec\n_pa_format_info_from_sample_spec:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_from_sample_spec$pb\nLpa_format_info_from_sample_spec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_from_sample_spec-Lpa_format_info_from_sample_spec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_from_sample_spec-Lpa_format_info_from_sample_spec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_from_sample_spec() {
	__asm__(".symbol_resolver _pa_format_info_from_sample_spec");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_from_sample_spec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_from_sample_spec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_from_string = { 0, "pa_format_info_from_string" };
extern void __elf_lazy_pa_format_info_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_from_string\n___elf_lazy_pa_format_info_from_string:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_from_string = { 0, "pa_format_info_from_string" };
__asm__(".text\n.align 2\n.globl _pa_format_info_from_string\n_pa_format_info_from_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_from_string$pb\nLpa_format_info_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_from_string-Lpa_format_info_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_from_string-Lpa_format_info_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_from_string() {
	__asm__(".symbol_resolver _pa_format_info_from_string");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_channel_map = { 0, "pa_format_info_get_channel_map" };
extern void __elf_lazy_pa_format_info_get_channel_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_channel_map\n___elf_lazy_pa_format_info_get_channel_map:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_channel_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_channel_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_channel_map = { 0, "pa_format_info_get_channel_map" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_channel_map\n_pa_format_info_get_channel_map:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_channel_map$pb\nLpa_format_info_get_channel_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_channel_map-Lpa_format_info_get_channel_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_channel_map-Lpa_format_info_get_channel_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_channel_map() {
	__asm__(".symbol_resolver _pa_format_info_get_channel_map");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_channel_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_channel_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_channels = { 0, "pa_format_info_get_channels" };
extern void __elf_lazy_pa_format_info_get_channels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_channels\n___elf_lazy_pa_format_info_get_channels:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_channels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_channels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_channels = { 0, "pa_format_info_get_channels" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_channels\n_pa_format_info_get_channels:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_channels$pb\nLpa_format_info_get_channels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_channels-Lpa_format_info_get_channels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_channels-Lpa_format_info_get_channels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_channels() {
	__asm__(".symbol_resolver _pa_format_info_get_channels");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_channels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_channels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int = { 0, "pa_format_info_get_prop_int" };
extern void __elf_lazy_pa_format_info_get_prop_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_int\n___elf_lazy_pa_format_info_get_prop_int:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int = { 0, "pa_format_info_get_prop_int" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_int\n_pa_format_info_get_prop_int:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_int$pb\nLpa_format_info_get_prop_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_int-Lpa_format_info_get_prop_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_int-Lpa_format_info_get_prop_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_int() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_int");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int_array = { 0, "pa_format_info_get_prop_int_array" };
extern void __elf_lazy_pa_format_info_get_prop_int_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_int_array\n___elf_lazy_pa_format_info_get_prop_int_array:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_int_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_int_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int_array = { 0, "pa_format_info_get_prop_int_array" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_int_array\n_pa_format_info_get_prop_int_array:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_int_array$pb\nLpa_format_info_get_prop_int_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_int_array-Lpa_format_info_get_prop_int_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_int_array-Lpa_format_info_get_prop_int_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_int_array() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_int_array");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_int_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_int_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int_range = { 0, "pa_format_info_get_prop_int_range" };
extern void __elf_lazy_pa_format_info_get_prop_int_range(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_int_range\n___elf_lazy_pa_format_info_get_prop_int_range:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_int_range@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_int_range@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_int_range = { 0, "pa_format_info_get_prop_int_range" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_int_range\n_pa_format_info_get_prop_int_range:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_int_range$pb\nLpa_format_info_get_prop_int_range$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_int_range-Lpa_format_info_get_prop_int_range$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_int_range-Lpa_format_info_get_prop_int_range$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_int_range() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_int_range");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_int_range;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_int_range");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_string = { 0, "pa_format_info_get_prop_string" };
extern void __elf_lazy_pa_format_info_get_prop_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_string\n___elf_lazy_pa_format_info_get_prop_string:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_string = { 0, "pa_format_info_get_prop_string" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_string\n_pa_format_info_get_prop_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_string$pb\nLpa_format_info_get_prop_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_string-Lpa_format_info_get_prop_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_string-Lpa_format_info_get_prop_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_string() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_string");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_string_array = { 0, "pa_format_info_get_prop_string_array" };
extern void __elf_lazy_pa_format_info_get_prop_string_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_string_array\n___elf_lazy_pa_format_info_get_prop_string_array:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_string_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_string_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_string_array = { 0, "pa_format_info_get_prop_string_array" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_string_array\n_pa_format_info_get_prop_string_array:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_string_array$pb\nLpa_format_info_get_prop_string_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_string_array-Lpa_format_info_get_prop_string_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_string_array-Lpa_format_info_get_prop_string_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_string_array() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_string_array");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_string_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_string_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_type = { 0, "pa_format_info_get_prop_type" };
extern void __elf_lazy_pa_format_info_get_prop_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_prop_type\n___elf_lazy_pa_format_info_get_prop_type:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_prop_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_prop_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_prop_type = { 0, "pa_format_info_get_prop_type" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_prop_type\n_pa_format_info_get_prop_type:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_prop_type$pb\nLpa_format_info_get_prop_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_prop_type-Lpa_format_info_get_prop_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_prop_type-Lpa_format_info_get_prop_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_prop_type() {
	__asm__(".symbol_resolver _pa_format_info_get_prop_type");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_prop_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_prop_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_rate = { 0, "pa_format_info_get_rate" };
extern void __elf_lazy_pa_format_info_get_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_rate\n___elf_lazy_pa_format_info_get_rate:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_rate = { 0, "pa_format_info_get_rate" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_rate\n_pa_format_info_get_rate:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_rate$pb\nLpa_format_info_get_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_rate-Lpa_format_info_get_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_rate-Lpa_format_info_get_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_rate() {
	__asm__(".symbol_resolver _pa_format_info_get_rate");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_sample_format = { 0, "pa_format_info_get_sample_format" };
extern void __elf_lazy_pa_format_info_get_sample_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_get_sample_format\n___elf_lazy_pa_format_info_get_sample_format:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_get_sample_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_get_sample_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_get_sample_format = { 0, "pa_format_info_get_sample_format" };
__asm__(".text\n.align 2\n.globl _pa_format_info_get_sample_format\n_pa_format_info_get_sample_format:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_get_sample_format$pb\nLpa_format_info_get_sample_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_get_sample_format-Lpa_format_info_get_sample_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_get_sample_format-Lpa_format_info_get_sample_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_get_sample_format() {
	__asm__(".symbol_resolver _pa_format_info_get_sample_format");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_get_sample_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_get_sample_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_is_compatible = { 0, "pa_format_info_is_compatible" };
extern void __elf_lazy_pa_format_info_is_compatible(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_is_compatible\n___elf_lazy_pa_format_info_is_compatible:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_is_compatible@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_is_compatible@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_is_compatible = { 0, "pa_format_info_is_compatible" };
__asm__(".text\n.align 2\n.globl _pa_format_info_is_compatible\n_pa_format_info_is_compatible:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_is_compatible$pb\nLpa_format_info_is_compatible$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_is_compatible-Lpa_format_info_is_compatible$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_is_compatible-Lpa_format_info_is_compatible$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_is_compatible() {
	__asm__(".symbol_resolver _pa_format_info_is_compatible");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_is_compatible;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_is_compatible");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_is_pcm = { 0, "pa_format_info_is_pcm" };
extern void __elf_lazy_pa_format_info_is_pcm(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_is_pcm\n___elf_lazy_pa_format_info_is_pcm:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_is_pcm@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_is_pcm@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_is_pcm = { 0, "pa_format_info_is_pcm" };
__asm__(".text\n.align 2\n.globl _pa_format_info_is_pcm\n_pa_format_info_is_pcm:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_is_pcm$pb\nLpa_format_info_is_pcm$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_is_pcm-Lpa_format_info_is_pcm$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_is_pcm-Lpa_format_info_is_pcm$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_is_pcm() {
	__asm__(".symbol_resolver _pa_format_info_is_pcm");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_is_pcm;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_is_pcm");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_new = { 0, "pa_format_info_new" };
extern void __elf_lazy_pa_format_info_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_new\n___elf_lazy_pa_format_info_new:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_new = { 0, "pa_format_info_new" };
__asm__(".text\n.align 2\n.globl _pa_format_info_new\n_pa_format_info_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_new$pb\nLpa_format_info_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_new-Lpa_format_info_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_new-Lpa_format_info_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_new() {
	__asm__(".symbol_resolver _pa_format_info_new");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_channel_map = { 0, "pa_format_info_set_channel_map" };
extern void __elf_lazy_pa_format_info_set_channel_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_channel_map\n___elf_lazy_pa_format_info_set_channel_map:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_channel_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_channel_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_channel_map = { 0, "pa_format_info_set_channel_map" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_channel_map\n_pa_format_info_set_channel_map:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_channel_map$pb\nLpa_format_info_set_channel_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_channel_map-Lpa_format_info_set_channel_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_channel_map-Lpa_format_info_set_channel_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_channel_map() {
	__asm__(".symbol_resolver _pa_format_info_set_channel_map");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_channel_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_channel_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_channels = { 0, "pa_format_info_set_channels" };
extern void __elf_lazy_pa_format_info_set_channels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_channels\n___elf_lazy_pa_format_info_set_channels:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_channels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_channels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_channels = { 0, "pa_format_info_set_channels" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_channels\n_pa_format_info_set_channels:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_channels$pb\nLpa_format_info_set_channels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_channels-Lpa_format_info_set_channels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_channels-Lpa_format_info_set_channels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_channels() {
	__asm__(".symbol_resolver _pa_format_info_set_channels");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_channels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_channels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int = { 0, "pa_format_info_set_prop_int" };
extern void __elf_lazy_pa_format_info_set_prop_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_prop_int\n___elf_lazy_pa_format_info_set_prop_int:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_prop_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_prop_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int = { 0, "pa_format_info_set_prop_int" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_prop_int\n_pa_format_info_set_prop_int:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_prop_int$pb\nLpa_format_info_set_prop_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_prop_int-Lpa_format_info_set_prop_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_prop_int-Lpa_format_info_set_prop_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_prop_int() {
	__asm__(".symbol_resolver _pa_format_info_set_prop_int");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_prop_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_prop_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int_array = { 0, "pa_format_info_set_prop_int_array" };
extern void __elf_lazy_pa_format_info_set_prop_int_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_prop_int_array\n___elf_lazy_pa_format_info_set_prop_int_array:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_prop_int_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_prop_int_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int_array = { 0, "pa_format_info_set_prop_int_array" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_prop_int_array\n_pa_format_info_set_prop_int_array:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_prop_int_array$pb\nLpa_format_info_set_prop_int_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_prop_int_array-Lpa_format_info_set_prop_int_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_prop_int_array-Lpa_format_info_set_prop_int_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_prop_int_array() {
	__asm__(".symbol_resolver _pa_format_info_set_prop_int_array");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_prop_int_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_prop_int_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int_range = { 0, "pa_format_info_set_prop_int_range" };
extern void __elf_lazy_pa_format_info_set_prop_int_range(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_prop_int_range\n___elf_lazy_pa_format_info_set_prop_int_range:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_prop_int_range@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_prop_int_range@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_int_range = { 0, "pa_format_info_set_prop_int_range" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_prop_int_range\n_pa_format_info_set_prop_int_range:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_prop_int_range$pb\nLpa_format_info_set_prop_int_range$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_prop_int_range-Lpa_format_info_set_prop_int_range$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_prop_int_range-Lpa_format_info_set_prop_int_range$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_prop_int_range() {
	__asm__(".symbol_resolver _pa_format_info_set_prop_int_range");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_prop_int_range;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_prop_int_range");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_string = { 0, "pa_format_info_set_prop_string" };
extern void __elf_lazy_pa_format_info_set_prop_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_prop_string\n___elf_lazy_pa_format_info_set_prop_string:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_prop_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_prop_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_string = { 0, "pa_format_info_set_prop_string" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_prop_string\n_pa_format_info_set_prop_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_prop_string$pb\nLpa_format_info_set_prop_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_prop_string-Lpa_format_info_set_prop_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_prop_string-Lpa_format_info_set_prop_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_prop_string() {
	__asm__(".symbol_resolver _pa_format_info_set_prop_string");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_prop_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_prop_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_string_array = { 0, "pa_format_info_set_prop_string_array" };
extern void __elf_lazy_pa_format_info_set_prop_string_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_prop_string_array\n___elf_lazy_pa_format_info_set_prop_string_array:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_prop_string_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_prop_string_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_prop_string_array = { 0, "pa_format_info_set_prop_string_array" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_prop_string_array\n_pa_format_info_set_prop_string_array:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_prop_string_array$pb\nLpa_format_info_set_prop_string_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_prop_string_array-Lpa_format_info_set_prop_string_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_prop_string_array-Lpa_format_info_set_prop_string_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_prop_string_array() {
	__asm__(".symbol_resolver _pa_format_info_set_prop_string_array");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_prop_string_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_prop_string_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_rate = { 0, "pa_format_info_set_rate" };
extern void __elf_lazy_pa_format_info_set_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_rate\n___elf_lazy_pa_format_info_set_rate:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_rate = { 0, "pa_format_info_set_rate" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_rate\n_pa_format_info_set_rate:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_rate$pb\nLpa_format_info_set_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_rate-Lpa_format_info_set_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_rate-Lpa_format_info_set_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_rate() {
	__asm__(".symbol_resolver _pa_format_info_set_rate");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_sample_format = { 0, "pa_format_info_set_sample_format" };
extern void __elf_lazy_pa_format_info_set_sample_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_set_sample_format\n___elf_lazy_pa_format_info_set_sample_format:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_set_sample_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_set_sample_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_set_sample_format = { 0, "pa_format_info_set_sample_format" };
__asm__(".text\n.align 2\n.globl _pa_format_info_set_sample_format\n_pa_format_info_set_sample_format:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_set_sample_format$pb\nLpa_format_info_set_sample_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_set_sample_format-Lpa_format_info_set_sample_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_set_sample_format-Lpa_format_info_set_sample_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_set_sample_format() {
	__asm__(".symbol_resolver _pa_format_info_set_sample_format");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_set_sample_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_set_sample_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_snprint = { 0, "pa_format_info_snprint" };
extern void __elf_lazy_pa_format_info_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_snprint\n___elf_lazy_pa_format_info_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_snprint = { 0, "pa_format_info_snprint" };
__asm__(".text\n.align 2\n.globl _pa_format_info_snprint\n_pa_format_info_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_snprint$pb\nLpa_format_info_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_snprint-Lpa_format_info_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_snprint-Lpa_format_info_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_snprint() {
	__asm__(".symbol_resolver _pa_format_info_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_to_sample_spec = { 0, "pa_format_info_to_sample_spec" };
extern void __elf_lazy_pa_format_info_to_sample_spec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_to_sample_spec\n___elf_lazy_pa_format_info_to_sample_spec:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_to_sample_spec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_to_sample_spec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_to_sample_spec = { 0, "pa_format_info_to_sample_spec" };
__asm__(".text\n.align 2\n.globl _pa_format_info_to_sample_spec\n_pa_format_info_to_sample_spec:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_to_sample_spec$pb\nLpa_format_info_to_sample_spec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_to_sample_spec-Lpa_format_info_to_sample_spec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_to_sample_spec-Lpa_format_info_to_sample_spec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_to_sample_spec() {
	__asm__(".symbol_resolver _pa_format_info_to_sample_spec");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_to_sample_spec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_to_sample_spec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_valid = { 0, "pa_format_info_valid" };
extern void __elf_lazy_pa_format_info_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_format_info_valid\n___elf_lazy_pa_format_info_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_format_info_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_format_info_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_format_info_valid = { 0, "pa_format_info_valid" };
__asm__(".text\n.align 2\n.globl _pa_format_info_valid\n_pa_format_info_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_format_info_valid$pb\nLpa_format_info_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_format_info_valid-Lpa_format_info_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_format_info_valid-Lpa_format_info_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_format_info_valid() {
	__asm__(".symbol_resolver _pa_format_info_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_format_info_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_format_info_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_frame_size = { 0, "pa_frame_size" };
extern void __elf_lazy_pa_frame_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_frame_size\n___elf_lazy_pa_frame_size:\n\tadrp x16, ___elf_lazy_symbol_pa_frame_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_frame_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_frame_size = { 0, "pa_frame_size" };
__asm__(".text\n.align 2\n.globl _pa_frame_size\n_pa_frame_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_frame_size$pb\nLpa_frame_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_frame_size-Lpa_frame_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_frame_size-Lpa_frame_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_frame_size() {
	__asm__(".symbol_resolver _pa_frame_size");
#if defined(__arm64__)
	return __elf_lazy_pa_frame_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_frame_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_binary_name = { 0, "pa_get_binary_name" };
extern void __elf_lazy_pa_get_binary_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_binary_name\n___elf_lazy_pa_get_binary_name:\n\tadrp x16, ___elf_lazy_symbol_pa_get_binary_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_binary_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_binary_name = { 0, "pa_get_binary_name" };
__asm__(".text\n.align 2\n.globl _pa_get_binary_name\n_pa_get_binary_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_binary_name$pb\nLpa_get_binary_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_binary_name-Lpa_get_binary_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_binary_name-Lpa_get_binary_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_binary_name() {
	__asm__(".symbol_resolver _pa_get_binary_name");
#if defined(__arm64__)
	return __elf_lazy_pa_get_binary_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_binary_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_fqdn = { 0, "pa_get_fqdn" };
extern void __elf_lazy_pa_get_fqdn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_fqdn\n___elf_lazy_pa_get_fqdn:\n\tadrp x16, ___elf_lazy_symbol_pa_get_fqdn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_fqdn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_fqdn = { 0, "pa_get_fqdn" };
__asm__(".text\n.align 2\n.globl _pa_get_fqdn\n_pa_get_fqdn:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_fqdn$pb\nLpa_get_fqdn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_fqdn-Lpa_get_fqdn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_fqdn-Lpa_get_fqdn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_fqdn() {
	__asm__(".symbol_resolver _pa_get_fqdn");
#if defined(__arm64__)
	return __elf_lazy_pa_get_fqdn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_fqdn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_home_dir = { 0, "pa_get_home_dir" };
extern void __elf_lazy_pa_get_home_dir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_home_dir\n___elf_lazy_pa_get_home_dir:\n\tadrp x16, ___elf_lazy_symbol_pa_get_home_dir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_home_dir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_home_dir = { 0, "pa_get_home_dir" };
__asm__(".text\n.align 2\n.globl _pa_get_home_dir\n_pa_get_home_dir:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_home_dir$pb\nLpa_get_home_dir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_home_dir-Lpa_get_home_dir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_home_dir-Lpa_get_home_dir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_home_dir() {
	__asm__(".symbol_resolver _pa_get_home_dir");
#if defined(__arm64__)
	return __elf_lazy_pa_get_home_dir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_home_dir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_host_name = { 0, "pa_get_host_name" };
extern void __elf_lazy_pa_get_host_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_host_name\n___elf_lazy_pa_get_host_name:\n\tadrp x16, ___elf_lazy_symbol_pa_get_host_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_host_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_host_name = { 0, "pa_get_host_name" };
__asm__(".text\n.align 2\n.globl _pa_get_host_name\n_pa_get_host_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_host_name$pb\nLpa_get_host_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_host_name-Lpa_get_host_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_host_name-Lpa_get_host_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_host_name() {
	__asm__(".symbol_resolver _pa_get_host_name");
#if defined(__arm64__)
	return __elf_lazy_pa_get_host_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_host_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_library_version = { 0, "pa_get_library_version" };
extern void __elf_lazy_pa_get_library_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_library_version\n___elf_lazy_pa_get_library_version:\n\tadrp x16, ___elf_lazy_symbol_pa_get_library_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_library_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_library_version = { 0, "pa_get_library_version" };
__asm__(".text\n.align 2\n.globl _pa_get_library_version\n_pa_get_library_version:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_library_version$pb\nLpa_get_library_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_library_version-Lpa_get_library_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_library_version-Lpa_get_library_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_library_version() {
	__asm__(".symbol_resolver _pa_get_library_version");
#if defined(__arm64__)
	return __elf_lazy_pa_get_library_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_library_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_user_name = { 0, "pa_get_user_name" };
extern void __elf_lazy_pa_get_user_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_get_user_name\n___elf_lazy_pa_get_user_name:\n\tadrp x16, ___elf_lazy_symbol_pa_get_user_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_get_user_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_get_user_name = { 0, "pa_get_user_name" };
__asm__(".text\n.align 2\n.globl _pa_get_user_name\n_pa_get_user_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_get_user_name$pb\nLpa_get_user_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_get_user_name-Lpa_get_user_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_get_user_name-Lpa_get_user_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_get_user_name() {
	__asm__(".symbol_resolver _pa_get_user_name");
#if defined(__arm64__)
	return __elf_lazy_pa_get_user_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_get_user_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_gettimeofday = { 0, "pa_gettimeofday" };
extern void __elf_lazy_pa_gettimeofday(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_gettimeofday\n___elf_lazy_pa_gettimeofday:\n\tadrp x16, ___elf_lazy_symbol_pa_gettimeofday@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_gettimeofday@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_gettimeofday = { 0, "pa_gettimeofday" };
__asm__(".text\n.align 2\n.globl _pa_gettimeofday\n_pa_gettimeofday:\n\tmflr r0\n\tbcl 20, 31, Lpa_gettimeofday$pb\nLpa_gettimeofday$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_gettimeofday-Lpa_gettimeofday$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_gettimeofday-Lpa_gettimeofday$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_gettimeofday() {
	__asm__(".symbol_resolver _pa_gettimeofday");
#if defined(__arm64__)
	return __elf_lazy_pa_gettimeofday;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_gettimeofday");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_locale_to_utf8 = { 0, "pa_locale_to_utf8" };
extern void __elf_lazy_pa_locale_to_utf8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_locale_to_utf8\n___elf_lazy_pa_locale_to_utf8:\n\tadrp x16, ___elf_lazy_symbol_pa_locale_to_utf8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_locale_to_utf8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_locale_to_utf8 = { 0, "pa_locale_to_utf8" };
__asm__(".text\n.align 2\n.globl _pa_locale_to_utf8\n_pa_locale_to_utf8:\n\tmflr r0\n\tbcl 20, 31, Lpa_locale_to_utf8$pb\nLpa_locale_to_utf8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_locale_to_utf8-Lpa_locale_to_utf8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_locale_to_utf8-Lpa_locale_to_utf8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_locale_to_utf8() {
	__asm__(".symbol_resolver _pa_locale_to_utf8");
#if defined(__arm64__)
	return __elf_lazy_pa_locale_to_utf8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_locale_to_utf8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_api_once = { 0, "pa_mainloop_api_once" };
extern void __elf_lazy_pa_mainloop_api_once(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_api_once\n___elf_lazy_pa_mainloop_api_once:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_api_once@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_api_once@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_api_once = { 0, "pa_mainloop_api_once" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_api_once\n_pa_mainloop_api_once:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_api_once$pb\nLpa_mainloop_api_once$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_api_once-Lpa_mainloop_api_once$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_api_once-Lpa_mainloop_api_once$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_api_once() {
	__asm__(".symbol_resolver _pa_mainloop_api_once");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_api_once;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_api_once");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_dispatch = { 0, "pa_mainloop_dispatch" };
extern void __elf_lazy_pa_mainloop_dispatch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_dispatch\n___elf_lazy_pa_mainloop_dispatch:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_dispatch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_dispatch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_dispatch = { 0, "pa_mainloop_dispatch" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_dispatch\n_pa_mainloop_dispatch:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_dispatch$pb\nLpa_mainloop_dispatch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_dispatch-Lpa_mainloop_dispatch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_dispatch-Lpa_mainloop_dispatch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_dispatch() {
	__asm__(".symbol_resolver _pa_mainloop_dispatch");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_dispatch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_dispatch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_free = { 0, "pa_mainloop_free" };
extern void __elf_lazy_pa_mainloop_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_free\n___elf_lazy_pa_mainloop_free:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_free = { 0, "pa_mainloop_free" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_free\n_pa_mainloop_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_free$pb\nLpa_mainloop_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_free-Lpa_mainloop_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_free-Lpa_mainloop_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_free() {
	__asm__(".symbol_resolver _pa_mainloop_free");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_get_api = { 0, "pa_mainloop_get_api" };
extern void __elf_lazy_pa_mainloop_get_api(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_get_api\n___elf_lazy_pa_mainloop_get_api:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_get_api@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_get_api@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_get_api = { 0, "pa_mainloop_get_api" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_get_api\n_pa_mainloop_get_api:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_get_api$pb\nLpa_mainloop_get_api$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_get_api-Lpa_mainloop_get_api$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_get_api-Lpa_mainloop_get_api$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_get_api() {
	__asm__(".symbol_resolver _pa_mainloop_get_api");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_get_api;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_get_api");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_get_retval = { 0, "pa_mainloop_get_retval" };
extern void __elf_lazy_pa_mainloop_get_retval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_get_retval\n___elf_lazy_pa_mainloop_get_retval:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_get_retval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_get_retval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_get_retval = { 0, "pa_mainloop_get_retval" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_get_retval\n_pa_mainloop_get_retval:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_get_retval$pb\nLpa_mainloop_get_retval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_get_retval-Lpa_mainloop_get_retval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_get_retval-Lpa_mainloop_get_retval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_get_retval() {
	__asm__(".symbol_resolver _pa_mainloop_get_retval");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_get_retval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_get_retval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_iterate = { 0, "pa_mainloop_iterate" };
extern void __elf_lazy_pa_mainloop_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_iterate\n___elf_lazy_pa_mainloop_iterate:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_iterate = { 0, "pa_mainloop_iterate" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_iterate\n_pa_mainloop_iterate:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_iterate$pb\nLpa_mainloop_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_iterate-Lpa_mainloop_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_iterate-Lpa_mainloop_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_iterate() {
	__asm__(".symbol_resolver _pa_mainloop_iterate");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_new = { 0, "pa_mainloop_new" };
extern void __elf_lazy_pa_mainloop_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_new\n___elf_lazy_pa_mainloop_new:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_new = { 0, "pa_mainloop_new" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_new\n_pa_mainloop_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_new$pb\nLpa_mainloop_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_new-Lpa_mainloop_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_new-Lpa_mainloop_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_new() {
	__asm__(".symbol_resolver _pa_mainloop_new");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_poll = { 0, "pa_mainloop_poll" };
extern void __elf_lazy_pa_mainloop_poll(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_poll\n___elf_lazy_pa_mainloop_poll:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_poll@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_poll@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_poll = { 0, "pa_mainloop_poll" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_poll\n_pa_mainloop_poll:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_poll$pb\nLpa_mainloop_poll$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_poll-Lpa_mainloop_poll$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_poll-Lpa_mainloop_poll$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_poll() {
	__asm__(".symbol_resolver _pa_mainloop_poll");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_poll;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_poll");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_prepare = { 0, "pa_mainloop_prepare" };
extern void __elf_lazy_pa_mainloop_prepare(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_prepare\n___elf_lazy_pa_mainloop_prepare:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_prepare@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_prepare@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_prepare = { 0, "pa_mainloop_prepare" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_prepare\n_pa_mainloop_prepare:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_prepare$pb\nLpa_mainloop_prepare$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_prepare-Lpa_mainloop_prepare$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_prepare-Lpa_mainloop_prepare$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_prepare() {
	__asm__(".symbol_resolver _pa_mainloop_prepare");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_prepare;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_prepare");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_quit = { 0, "pa_mainloop_quit" };
extern void __elf_lazy_pa_mainloop_quit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_quit\n___elf_lazy_pa_mainloop_quit:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_quit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_quit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_quit = { 0, "pa_mainloop_quit" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_quit\n_pa_mainloop_quit:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_quit$pb\nLpa_mainloop_quit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_quit-Lpa_mainloop_quit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_quit-Lpa_mainloop_quit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_quit() {
	__asm__(".symbol_resolver _pa_mainloop_quit");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_quit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_quit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_run = { 0, "pa_mainloop_run" };
extern void __elf_lazy_pa_mainloop_run(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_run\n___elf_lazy_pa_mainloop_run:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_run@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_run@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_run = { 0, "pa_mainloop_run" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_run\n_pa_mainloop_run:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_run$pb\nLpa_mainloop_run$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_run-Lpa_mainloop_run$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_run-Lpa_mainloop_run$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_run() {
	__asm__(".symbol_resolver _pa_mainloop_run");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_run;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_run");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_set_poll_func = { 0, "pa_mainloop_set_poll_func" };
extern void __elf_lazy_pa_mainloop_set_poll_func(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_set_poll_func\n___elf_lazy_pa_mainloop_set_poll_func:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_set_poll_func@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_set_poll_func@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_set_poll_func = { 0, "pa_mainloop_set_poll_func" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_set_poll_func\n_pa_mainloop_set_poll_func:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_set_poll_func$pb\nLpa_mainloop_set_poll_func$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_set_poll_func-Lpa_mainloop_set_poll_func$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_set_poll_func-Lpa_mainloop_set_poll_func$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_set_poll_func() {
	__asm__(".symbol_resolver _pa_mainloop_set_poll_func");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_set_poll_func;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_set_poll_func");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_wakeup = { 0, "pa_mainloop_wakeup" };
extern void __elf_lazy_pa_mainloop_wakeup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_mainloop_wakeup\n___elf_lazy_pa_mainloop_wakeup:\n\tadrp x16, ___elf_lazy_symbol_pa_mainloop_wakeup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_mainloop_wakeup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_mainloop_wakeup = { 0, "pa_mainloop_wakeup" };
__asm__(".text\n.align 2\n.globl _pa_mainloop_wakeup\n_pa_mainloop_wakeup:\n\tmflr r0\n\tbcl 20, 31, Lpa_mainloop_wakeup$pb\nLpa_mainloop_wakeup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_mainloop_wakeup-Lpa_mainloop_wakeup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_mainloop_wakeup-Lpa_mainloop_wakeup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_mainloop_wakeup() {
	__asm__(".symbol_resolver _pa_mainloop_wakeup");
#if defined(__arm64__)
	return __elf_lazy_pa_mainloop_wakeup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_mainloop_wakeup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_msleep = { 0, "pa_msleep" };
extern void __elf_lazy_pa_msleep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_msleep\n___elf_lazy_pa_msleep:\n\tadrp x16, ___elf_lazy_symbol_pa_msleep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_msleep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_msleep = { 0, "pa_msleep" };
__asm__(".text\n.align 2\n.globl _pa_msleep\n_pa_msleep:\n\tmflr r0\n\tbcl 20, 31, Lpa_msleep$pb\nLpa_msleep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_msleep-Lpa_msleep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_msleep-Lpa_msleep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_msleep() {
	__asm__(".symbol_resolver _pa_msleep");
#if defined(__arm64__)
	return __elf_lazy_pa_msleep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_msleep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_cancel = { 0, "pa_operation_cancel" };
extern void __elf_lazy_pa_operation_cancel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_operation_cancel\n___elf_lazy_pa_operation_cancel:\n\tadrp x16, ___elf_lazy_symbol_pa_operation_cancel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_operation_cancel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_cancel = { 0, "pa_operation_cancel" };
__asm__(".text\n.align 2\n.globl _pa_operation_cancel\n_pa_operation_cancel:\n\tmflr r0\n\tbcl 20, 31, Lpa_operation_cancel$pb\nLpa_operation_cancel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_operation_cancel-Lpa_operation_cancel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_operation_cancel-Lpa_operation_cancel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_operation_cancel() {
	__asm__(".symbol_resolver _pa_operation_cancel");
#if defined(__arm64__)
	return __elf_lazy_pa_operation_cancel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_operation_cancel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_get_state = { 0, "pa_operation_get_state" };
extern void __elf_lazy_pa_operation_get_state(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_operation_get_state\n___elf_lazy_pa_operation_get_state:\n\tadrp x16, ___elf_lazy_symbol_pa_operation_get_state@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_operation_get_state@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_get_state = { 0, "pa_operation_get_state" };
__asm__(".text\n.align 2\n.globl _pa_operation_get_state\n_pa_operation_get_state:\n\tmflr r0\n\tbcl 20, 31, Lpa_operation_get_state$pb\nLpa_operation_get_state$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_operation_get_state-Lpa_operation_get_state$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_operation_get_state-Lpa_operation_get_state$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_operation_get_state() {
	__asm__(".symbol_resolver _pa_operation_get_state");
#if defined(__arm64__)
	return __elf_lazy_pa_operation_get_state;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_operation_get_state");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_ref = { 0, "pa_operation_ref" };
extern void __elf_lazy_pa_operation_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_operation_ref\n___elf_lazy_pa_operation_ref:\n\tadrp x16, ___elf_lazy_symbol_pa_operation_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_operation_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_ref = { 0, "pa_operation_ref" };
__asm__(".text\n.align 2\n.globl _pa_operation_ref\n_pa_operation_ref:\n\tmflr r0\n\tbcl 20, 31, Lpa_operation_ref$pb\nLpa_operation_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_operation_ref-Lpa_operation_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_operation_ref-Lpa_operation_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_operation_ref() {
	__asm__(".symbol_resolver _pa_operation_ref");
#if defined(__arm64__)
	return __elf_lazy_pa_operation_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_operation_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_set_state_callback = { 0, "pa_operation_set_state_callback" };
extern void __elf_lazy_pa_operation_set_state_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_operation_set_state_callback\n___elf_lazy_pa_operation_set_state_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_operation_set_state_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_operation_set_state_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_set_state_callback = { 0, "pa_operation_set_state_callback" };
__asm__(".text\n.align 2\n.globl _pa_operation_set_state_callback\n_pa_operation_set_state_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_operation_set_state_callback$pb\nLpa_operation_set_state_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_operation_set_state_callback-Lpa_operation_set_state_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_operation_set_state_callback-Lpa_operation_set_state_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_operation_set_state_callback() {
	__asm__(".symbol_resolver _pa_operation_set_state_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_operation_set_state_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_operation_set_state_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_unref = { 0, "pa_operation_unref" };
extern void __elf_lazy_pa_operation_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_operation_unref\n___elf_lazy_pa_operation_unref:\n\tadrp x16, ___elf_lazy_symbol_pa_operation_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_operation_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_operation_unref = { 0, "pa_operation_unref" };
__asm__(".text\n.align 2\n.globl _pa_operation_unref\n_pa_operation_unref:\n\tmflr r0\n\tbcl 20, 31, Lpa_operation_unref$pb\nLpa_operation_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_operation_unref-Lpa_operation_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_operation_unref-Lpa_operation_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_operation_unref() {
	__asm__(".symbol_resolver _pa_operation_unref");
#if defined(__arm64__)
	return __elf_lazy_pa_operation_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_operation_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_parse_sample_format = { 0, "pa_parse_sample_format" };
extern void __elf_lazy_pa_parse_sample_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_parse_sample_format\n___elf_lazy_pa_parse_sample_format:\n\tadrp x16, ___elf_lazy_symbol_pa_parse_sample_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_parse_sample_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_parse_sample_format = { 0, "pa_parse_sample_format" };
__asm__(".text\n.align 2\n.globl _pa_parse_sample_format\n_pa_parse_sample_format:\n\tmflr r0\n\tbcl 20, 31, Lpa_parse_sample_format$pb\nLpa_parse_sample_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_parse_sample_format-Lpa_parse_sample_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_parse_sample_format-Lpa_parse_sample_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_parse_sample_format() {
	__asm__(".symbol_resolver _pa_parse_sample_format");
#if defined(__arm64__)
	return __elf_lazy_pa_parse_sample_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_parse_sample_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_path_get_filename = { 0, "pa_path_get_filename" };
extern void __elf_lazy_pa_path_get_filename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_path_get_filename\n___elf_lazy_pa_path_get_filename:\n\tadrp x16, ___elf_lazy_symbol_pa_path_get_filename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_path_get_filename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_path_get_filename = { 0, "pa_path_get_filename" };
__asm__(".text\n.align 2\n.globl _pa_path_get_filename\n_pa_path_get_filename:\n\tmflr r0\n\tbcl 20, 31, Lpa_path_get_filename$pb\nLpa_path_get_filename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_path_get_filename-Lpa_path_get_filename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_path_get_filename-Lpa_path_get_filename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_path_get_filename() {
	__asm__(".symbol_resolver _pa_path_get_filename");
#if defined(__arm64__)
	return __elf_lazy_pa_path_get_filename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_path_get_filename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_clear = { 0, "pa_proplist_clear" };
extern void __elf_lazy_pa_proplist_clear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_clear\n___elf_lazy_pa_proplist_clear:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_clear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_clear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_clear = { 0, "pa_proplist_clear" };
__asm__(".text\n.align 2\n.globl _pa_proplist_clear\n_pa_proplist_clear:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_clear$pb\nLpa_proplist_clear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_clear-Lpa_proplist_clear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_clear-Lpa_proplist_clear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_clear() {
	__asm__(".symbol_resolver _pa_proplist_clear");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_clear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_clear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_contains = { 0, "pa_proplist_contains" };
extern void __elf_lazy_pa_proplist_contains(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_contains\n___elf_lazy_pa_proplist_contains:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_contains@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_contains@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_contains = { 0, "pa_proplist_contains" };
__asm__(".text\n.align 2\n.globl _pa_proplist_contains\n_pa_proplist_contains:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_contains$pb\nLpa_proplist_contains$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_contains-Lpa_proplist_contains$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_contains-Lpa_proplist_contains$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_contains() {
	__asm__(".symbol_resolver _pa_proplist_contains");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_contains;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_contains");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_copy = { 0, "pa_proplist_copy" };
extern void __elf_lazy_pa_proplist_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_copy\n___elf_lazy_pa_proplist_copy:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_copy = { 0, "pa_proplist_copy" };
__asm__(".text\n.align 2\n.globl _pa_proplist_copy\n_pa_proplist_copy:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_copy$pb\nLpa_proplist_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_copy-Lpa_proplist_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_copy-Lpa_proplist_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_copy() {
	__asm__(".symbol_resolver _pa_proplist_copy");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_equal = { 0, "pa_proplist_equal" };
extern void __elf_lazy_pa_proplist_equal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_equal\n___elf_lazy_pa_proplist_equal:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_equal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_equal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_equal = { 0, "pa_proplist_equal" };
__asm__(".text\n.align 2\n.globl _pa_proplist_equal\n_pa_proplist_equal:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_equal$pb\nLpa_proplist_equal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_equal-Lpa_proplist_equal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_equal-Lpa_proplist_equal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_equal() {
	__asm__(".symbol_resolver _pa_proplist_equal");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_equal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_equal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_free = { 0, "pa_proplist_free" };
extern void __elf_lazy_pa_proplist_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_free\n___elf_lazy_pa_proplist_free:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_free = { 0, "pa_proplist_free" };
__asm__(".text\n.align 2\n.globl _pa_proplist_free\n_pa_proplist_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_free$pb\nLpa_proplist_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_free-Lpa_proplist_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_free-Lpa_proplist_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_free() {
	__asm__(".symbol_resolver _pa_proplist_free");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_from_string = { 0, "pa_proplist_from_string" };
extern void __elf_lazy_pa_proplist_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_from_string\n___elf_lazy_pa_proplist_from_string:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_from_string = { 0, "pa_proplist_from_string" };
__asm__(".text\n.align 2\n.globl _pa_proplist_from_string\n_pa_proplist_from_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_from_string$pb\nLpa_proplist_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_from_string-Lpa_proplist_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_from_string-Lpa_proplist_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_from_string() {
	__asm__(".symbol_resolver _pa_proplist_from_string");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_get = { 0, "pa_proplist_get" };
extern void __elf_lazy_pa_proplist_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_get\n___elf_lazy_pa_proplist_get:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_get = { 0, "pa_proplist_get" };
__asm__(".text\n.align 2\n.globl _pa_proplist_get\n_pa_proplist_get:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_get$pb\nLpa_proplist_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_get-Lpa_proplist_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_get-Lpa_proplist_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_get() {
	__asm__(".symbol_resolver _pa_proplist_get");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_gets = { 0, "pa_proplist_gets" };
extern void __elf_lazy_pa_proplist_gets(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_gets\n___elf_lazy_pa_proplist_gets:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_gets@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_gets@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_gets = { 0, "pa_proplist_gets" };
__asm__(".text\n.align 2\n.globl _pa_proplist_gets\n_pa_proplist_gets:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_gets$pb\nLpa_proplist_gets$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_gets-Lpa_proplist_gets$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_gets-Lpa_proplist_gets$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_gets() {
	__asm__(".symbol_resolver _pa_proplist_gets");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_gets;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_gets");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_isempty = { 0, "pa_proplist_isempty" };
extern void __elf_lazy_pa_proplist_isempty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_isempty\n___elf_lazy_pa_proplist_isempty:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_isempty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_isempty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_isempty = { 0, "pa_proplist_isempty" };
__asm__(".text\n.align 2\n.globl _pa_proplist_isempty\n_pa_proplist_isempty:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_isempty$pb\nLpa_proplist_isempty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_isempty-Lpa_proplist_isempty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_isempty-Lpa_proplist_isempty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_isempty() {
	__asm__(".symbol_resolver _pa_proplist_isempty");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_isempty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_isempty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_iterate = { 0, "pa_proplist_iterate" };
extern void __elf_lazy_pa_proplist_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_iterate\n___elf_lazy_pa_proplist_iterate:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_iterate = { 0, "pa_proplist_iterate" };
__asm__(".text\n.align 2\n.globl _pa_proplist_iterate\n_pa_proplist_iterate:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_iterate$pb\nLpa_proplist_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_iterate-Lpa_proplist_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_iterate-Lpa_proplist_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_iterate() {
	__asm__(".symbol_resolver _pa_proplist_iterate");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_key_valid = { 0, "pa_proplist_key_valid" };
extern void __elf_lazy_pa_proplist_key_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_key_valid\n___elf_lazy_pa_proplist_key_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_key_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_key_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_key_valid = { 0, "pa_proplist_key_valid" };
__asm__(".text\n.align 2\n.globl _pa_proplist_key_valid\n_pa_proplist_key_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_key_valid$pb\nLpa_proplist_key_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_key_valid-Lpa_proplist_key_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_key_valid-Lpa_proplist_key_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_key_valid() {
	__asm__(".symbol_resolver _pa_proplist_key_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_key_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_key_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_new = { 0, "pa_proplist_new" };
extern void __elf_lazy_pa_proplist_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_new\n___elf_lazy_pa_proplist_new:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_new = { 0, "pa_proplist_new" };
__asm__(".text\n.align 2\n.globl _pa_proplist_new\n_pa_proplist_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_new$pb\nLpa_proplist_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_new-Lpa_proplist_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_new-Lpa_proplist_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_new() {
	__asm__(".symbol_resolver _pa_proplist_new");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_set = { 0, "pa_proplist_set" };
extern void __elf_lazy_pa_proplist_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_set\n___elf_lazy_pa_proplist_set:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_set = { 0, "pa_proplist_set" };
__asm__(".text\n.align 2\n.globl _pa_proplist_set\n_pa_proplist_set:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_set$pb\nLpa_proplist_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_set-Lpa_proplist_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_set-Lpa_proplist_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_set() {
	__asm__(".symbol_resolver _pa_proplist_set");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_setf = { 0, "pa_proplist_setf" };
extern void __elf_lazy_pa_proplist_setf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_setf\n___elf_lazy_pa_proplist_setf:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_setf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_setf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_setf = { 0, "pa_proplist_setf" };
__asm__(".text\n.align 2\n.globl _pa_proplist_setf\n_pa_proplist_setf:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_setf$pb\nLpa_proplist_setf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_setf-Lpa_proplist_setf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_setf-Lpa_proplist_setf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_setf() {
	__asm__(".symbol_resolver _pa_proplist_setf");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_setf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_setf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_setp = { 0, "pa_proplist_setp" };
extern void __elf_lazy_pa_proplist_setp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_setp\n___elf_lazy_pa_proplist_setp:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_setp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_setp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_setp = { 0, "pa_proplist_setp" };
__asm__(".text\n.align 2\n.globl _pa_proplist_setp\n_pa_proplist_setp:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_setp$pb\nLpa_proplist_setp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_setp-Lpa_proplist_setp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_setp-Lpa_proplist_setp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_setp() {
	__asm__(".symbol_resolver _pa_proplist_setp");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_setp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_setp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_sets = { 0, "pa_proplist_sets" };
extern void __elf_lazy_pa_proplist_sets(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_sets\n___elf_lazy_pa_proplist_sets:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_sets@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_sets@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_sets = { 0, "pa_proplist_sets" };
__asm__(".text\n.align 2\n.globl _pa_proplist_sets\n_pa_proplist_sets:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_sets$pb\nLpa_proplist_sets$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_sets-Lpa_proplist_sets$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_sets-Lpa_proplist_sets$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_sets() {
	__asm__(".symbol_resolver _pa_proplist_sets");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_sets;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_sets");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_size = { 0, "pa_proplist_size" };
extern void __elf_lazy_pa_proplist_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_size\n___elf_lazy_pa_proplist_size:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_size = { 0, "pa_proplist_size" };
__asm__(".text\n.align 2\n.globl _pa_proplist_size\n_pa_proplist_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_size$pb\nLpa_proplist_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_size-Lpa_proplist_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_size-Lpa_proplist_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_size() {
	__asm__(".symbol_resolver _pa_proplist_size");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_to_string = { 0, "pa_proplist_to_string" };
extern void __elf_lazy_pa_proplist_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_to_string\n___elf_lazy_pa_proplist_to_string:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_to_string = { 0, "pa_proplist_to_string" };
__asm__(".text\n.align 2\n.globl _pa_proplist_to_string\n_pa_proplist_to_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_to_string$pb\nLpa_proplist_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_to_string-Lpa_proplist_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_to_string-Lpa_proplist_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_to_string() {
	__asm__(".symbol_resolver _pa_proplist_to_string");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_to_string_sep = { 0, "pa_proplist_to_string_sep" };
extern void __elf_lazy_pa_proplist_to_string_sep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_to_string_sep\n___elf_lazy_pa_proplist_to_string_sep:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_to_string_sep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_to_string_sep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_to_string_sep = { 0, "pa_proplist_to_string_sep" };
__asm__(".text\n.align 2\n.globl _pa_proplist_to_string_sep\n_pa_proplist_to_string_sep:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_to_string_sep$pb\nLpa_proplist_to_string_sep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_to_string_sep-Lpa_proplist_to_string_sep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_to_string_sep-Lpa_proplist_to_string_sep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_to_string_sep() {
	__asm__(".symbol_resolver _pa_proplist_to_string_sep");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_to_string_sep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_to_string_sep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_unset = { 0, "pa_proplist_unset" };
extern void __elf_lazy_pa_proplist_unset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_unset\n___elf_lazy_pa_proplist_unset:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_unset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_unset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_unset = { 0, "pa_proplist_unset" };
__asm__(".text\n.align 2\n.globl _pa_proplist_unset\n_pa_proplist_unset:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_unset$pb\nLpa_proplist_unset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_unset-Lpa_proplist_unset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_unset-Lpa_proplist_unset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_unset() {
	__asm__(".symbol_resolver _pa_proplist_unset");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_unset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_unset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_unset_many = { 0, "pa_proplist_unset_many" };
extern void __elf_lazy_pa_proplist_unset_many(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_unset_many\n___elf_lazy_pa_proplist_unset_many:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_unset_many@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_unset_many@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_unset_many = { 0, "pa_proplist_unset_many" };
__asm__(".text\n.align 2\n.globl _pa_proplist_unset_many\n_pa_proplist_unset_many:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_unset_many$pb\nLpa_proplist_unset_many$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_unset_many-Lpa_proplist_unset_many$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_unset_many-Lpa_proplist_unset_many$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_unset_many() {
	__asm__(".symbol_resolver _pa_proplist_unset_many");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_unset_many;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_unset_many");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_update = { 0, "pa_proplist_update" };
extern void __elf_lazy_pa_proplist_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_proplist_update\n___elf_lazy_pa_proplist_update:\n\tadrp x16, ___elf_lazy_symbol_pa_proplist_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_proplist_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_proplist_update = { 0, "pa_proplist_update" };
__asm__(".text\n.align 2\n.globl _pa_proplist_update\n_pa_proplist_update:\n\tmflr r0\n\tbcl 20, 31, Lpa_proplist_update$pb\nLpa_proplist_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_proplist_update-Lpa_proplist_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_proplist_update-Lpa_proplist_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_proplist_update() {
	__asm__(".symbol_resolver _pa_proplist_update");
#if defined(__arm64__)
	return __elf_lazy_pa_proplist_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_proplist_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_rtclock_now = { 0, "pa_rtclock_now" };
extern void __elf_lazy_pa_rtclock_now(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_rtclock_now\n___elf_lazy_pa_rtclock_now:\n\tadrp x16, ___elf_lazy_symbol_pa_rtclock_now@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_rtclock_now@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_rtclock_now = { 0, "pa_rtclock_now" };
__asm__(".text\n.align 2\n.globl _pa_rtclock_now\n_pa_rtclock_now:\n\tmflr r0\n\tbcl 20, 31, Lpa_rtclock_now$pb\nLpa_rtclock_now$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_rtclock_now-Lpa_rtclock_now$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_rtclock_now-Lpa_rtclock_now$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_rtclock_now() {
	__asm__(".symbol_resolver _pa_rtclock_now");
#if defined(__arm64__)
	return __elf_lazy_pa_rtclock_now;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_rtclock_now");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_is_be = { 0, "pa_sample_format_is_be" };
extern void __elf_lazy_pa_sample_format_is_be(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_format_is_be\n___elf_lazy_pa_sample_format_is_be:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_format_is_be@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_format_is_be@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_is_be = { 0, "pa_sample_format_is_be" };
__asm__(".text\n.align 2\n.globl _pa_sample_format_is_be\n_pa_sample_format_is_be:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_format_is_be$pb\nLpa_sample_format_is_be$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_format_is_be-Lpa_sample_format_is_be$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_format_is_be-Lpa_sample_format_is_be$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_format_is_be() {
	__asm__(".symbol_resolver _pa_sample_format_is_be");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_format_is_be;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_format_is_be");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_is_le = { 0, "pa_sample_format_is_le" };
extern void __elf_lazy_pa_sample_format_is_le(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_format_is_le\n___elf_lazy_pa_sample_format_is_le:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_format_is_le@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_format_is_le@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_is_le = { 0, "pa_sample_format_is_le" };
__asm__(".text\n.align 2\n.globl _pa_sample_format_is_le\n_pa_sample_format_is_le:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_format_is_le$pb\nLpa_sample_format_is_le$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_format_is_le-Lpa_sample_format_is_le$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_format_is_le-Lpa_sample_format_is_le$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_format_is_le() {
	__asm__(".symbol_resolver _pa_sample_format_is_le");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_format_is_le;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_format_is_le");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_to_string = { 0, "pa_sample_format_to_string" };
extern void __elf_lazy_pa_sample_format_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_format_to_string\n___elf_lazy_pa_sample_format_to_string:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_format_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_format_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_to_string = { 0, "pa_sample_format_to_string" };
__asm__(".text\n.align 2\n.globl _pa_sample_format_to_string\n_pa_sample_format_to_string:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_format_to_string$pb\nLpa_sample_format_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_format_to_string-Lpa_sample_format_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_format_to_string-Lpa_sample_format_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_format_to_string() {
	__asm__(".symbol_resolver _pa_sample_format_to_string");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_format_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_format_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_valid = { 0, "pa_sample_format_valid" };
extern void __elf_lazy_pa_sample_format_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_format_valid\n___elf_lazy_pa_sample_format_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_format_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_format_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_format_valid = { 0, "pa_sample_format_valid" };
__asm__(".text\n.align 2\n.globl _pa_sample_format_valid\n_pa_sample_format_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_format_valid$pb\nLpa_sample_format_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_format_valid-Lpa_sample_format_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_format_valid-Lpa_sample_format_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_format_valid() {
	__asm__(".symbol_resolver _pa_sample_format_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_format_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_format_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_rate_valid = { 0, "pa_sample_rate_valid" };
extern void __elf_lazy_pa_sample_rate_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_rate_valid\n___elf_lazy_pa_sample_rate_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_rate_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_rate_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_rate_valid = { 0, "pa_sample_rate_valid" };
__asm__(".text\n.align 2\n.globl _pa_sample_rate_valid\n_pa_sample_rate_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_rate_valid$pb\nLpa_sample_rate_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_rate_valid-Lpa_sample_rate_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_rate_valid-Lpa_sample_rate_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_rate_valid() {
	__asm__(".symbol_resolver _pa_sample_rate_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_rate_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_rate_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_size = { 0, "pa_sample_size" };
extern void __elf_lazy_pa_sample_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_size\n___elf_lazy_pa_sample_size:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_size = { 0, "pa_sample_size" };
__asm__(".text\n.align 2\n.globl _pa_sample_size\n_pa_sample_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_size$pb\nLpa_sample_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_size-Lpa_sample_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_size-Lpa_sample_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_size() {
	__asm__(".symbol_resolver _pa_sample_size");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_size_of_format = { 0, "pa_sample_size_of_format" };
extern void __elf_lazy_pa_sample_size_of_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_size_of_format\n___elf_lazy_pa_sample_size_of_format:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_size_of_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_size_of_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_size_of_format = { 0, "pa_sample_size_of_format" };
__asm__(".text\n.align 2\n.globl _pa_sample_size_of_format\n_pa_sample_size_of_format:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_size_of_format$pb\nLpa_sample_size_of_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_size_of_format-Lpa_sample_size_of_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_size_of_format-Lpa_sample_size_of_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_size_of_format() {
	__asm__(".symbol_resolver _pa_sample_size_of_format");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_size_of_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_size_of_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_equal = { 0, "pa_sample_spec_equal" };
extern void __elf_lazy_pa_sample_spec_equal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_spec_equal\n___elf_lazy_pa_sample_spec_equal:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_spec_equal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_spec_equal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_equal = { 0, "pa_sample_spec_equal" };
__asm__(".text\n.align 2\n.globl _pa_sample_spec_equal\n_pa_sample_spec_equal:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_spec_equal$pb\nLpa_sample_spec_equal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_spec_equal-Lpa_sample_spec_equal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_spec_equal-Lpa_sample_spec_equal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_spec_equal() {
	__asm__(".symbol_resolver _pa_sample_spec_equal");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_spec_equal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_spec_equal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_init = { 0, "pa_sample_spec_init" };
extern void __elf_lazy_pa_sample_spec_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_spec_init\n___elf_lazy_pa_sample_spec_init:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_spec_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_spec_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_init = { 0, "pa_sample_spec_init" };
__asm__(".text\n.align 2\n.globl _pa_sample_spec_init\n_pa_sample_spec_init:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_spec_init$pb\nLpa_sample_spec_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_spec_init-Lpa_sample_spec_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_spec_init-Lpa_sample_spec_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_spec_init() {
	__asm__(".symbol_resolver _pa_sample_spec_init");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_spec_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_spec_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_snprint = { 0, "pa_sample_spec_snprint" };
extern void __elf_lazy_pa_sample_spec_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_spec_snprint\n___elf_lazy_pa_sample_spec_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_spec_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_spec_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_snprint = { 0, "pa_sample_spec_snprint" };
__asm__(".text\n.align 2\n.globl _pa_sample_spec_snprint\n_pa_sample_spec_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_spec_snprint$pb\nLpa_sample_spec_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_spec_snprint-Lpa_sample_spec_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_spec_snprint-Lpa_sample_spec_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_spec_snprint() {
	__asm__(".symbol_resolver _pa_sample_spec_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_spec_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_spec_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_valid = { 0, "pa_sample_spec_valid" };
extern void __elf_lazy_pa_sample_spec_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sample_spec_valid\n___elf_lazy_pa_sample_spec_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_sample_spec_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sample_spec_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sample_spec_valid = { 0, "pa_sample_spec_valid" };
__asm__(".text\n.align 2\n.globl _pa_sample_spec_valid\n_pa_sample_spec_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_sample_spec_valid$pb\nLpa_sample_spec_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sample_spec_valid-Lpa_sample_spec_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sample_spec_valid-Lpa_sample_spec_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sample_spec_valid() {
	__asm__(".symbol_resolver _pa_sample_spec_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_sample_spec_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sample_spec_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_done = { 0, "pa_signal_done" };
extern void __elf_lazy_pa_signal_done(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_signal_done\n___elf_lazy_pa_signal_done:\n\tadrp x16, ___elf_lazy_symbol_pa_signal_done@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_signal_done@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_done = { 0, "pa_signal_done" };
__asm__(".text\n.align 2\n.globl _pa_signal_done\n_pa_signal_done:\n\tmflr r0\n\tbcl 20, 31, Lpa_signal_done$pb\nLpa_signal_done$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_signal_done-Lpa_signal_done$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_signal_done-Lpa_signal_done$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_signal_done() {
	__asm__(".symbol_resolver _pa_signal_done");
#if defined(__arm64__)
	return __elf_lazy_pa_signal_done;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_signal_done");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_free = { 0, "pa_signal_free" };
extern void __elf_lazy_pa_signal_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_signal_free\n___elf_lazy_pa_signal_free:\n\tadrp x16, ___elf_lazy_symbol_pa_signal_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_signal_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_free = { 0, "pa_signal_free" };
__asm__(".text\n.align 2\n.globl _pa_signal_free\n_pa_signal_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_signal_free$pb\nLpa_signal_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_signal_free-Lpa_signal_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_signal_free-Lpa_signal_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_signal_free() {
	__asm__(".symbol_resolver _pa_signal_free");
#if defined(__arm64__)
	return __elf_lazy_pa_signal_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_signal_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_init = { 0, "pa_signal_init" };
extern void __elf_lazy_pa_signal_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_signal_init\n___elf_lazy_pa_signal_init:\n\tadrp x16, ___elf_lazy_symbol_pa_signal_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_signal_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_init = { 0, "pa_signal_init" };
__asm__(".text\n.align 2\n.globl _pa_signal_init\n_pa_signal_init:\n\tmflr r0\n\tbcl 20, 31, Lpa_signal_init$pb\nLpa_signal_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_signal_init-Lpa_signal_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_signal_init-Lpa_signal_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_signal_init() {
	__asm__(".symbol_resolver _pa_signal_init");
#if defined(__arm64__)
	return __elf_lazy_pa_signal_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_signal_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_new = { 0, "pa_signal_new" };
extern void __elf_lazy_pa_signal_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_signal_new\n___elf_lazy_pa_signal_new:\n\tadrp x16, ___elf_lazy_symbol_pa_signal_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_signal_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_new = { 0, "pa_signal_new" };
__asm__(".text\n.align 2\n.globl _pa_signal_new\n_pa_signal_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_signal_new$pb\nLpa_signal_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_signal_new-Lpa_signal_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_signal_new-Lpa_signal_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_signal_new() {
	__asm__(".symbol_resolver _pa_signal_new");
#if defined(__arm64__)
	return __elf_lazy_pa_signal_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_signal_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_set_destroy = { 0, "pa_signal_set_destroy" };
extern void __elf_lazy_pa_signal_set_destroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_signal_set_destroy\n___elf_lazy_pa_signal_set_destroy:\n\tadrp x16, ___elf_lazy_symbol_pa_signal_set_destroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_signal_set_destroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_signal_set_destroy = { 0, "pa_signal_set_destroy" };
__asm__(".text\n.align 2\n.globl _pa_signal_set_destroy\n_pa_signal_set_destroy:\n\tmflr r0\n\tbcl 20, 31, Lpa_signal_set_destroy$pb\nLpa_signal_set_destroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_signal_set_destroy-Lpa_signal_set_destroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_signal_set_destroy-Lpa_signal_set_destroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_signal_set_destroy() {
	__asm__(".symbol_resolver _pa_signal_set_destroy");
#if defined(__arm64__)
	return __elf_lazy_pa_signal_set_destroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_signal_set_destroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_begin_write = { 0, "pa_stream_begin_write" };
extern void __elf_lazy_pa_stream_begin_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_begin_write\n___elf_lazy_pa_stream_begin_write:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_begin_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_begin_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_begin_write = { 0, "pa_stream_begin_write" };
__asm__(".text\n.align 2\n.globl _pa_stream_begin_write\n_pa_stream_begin_write:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_begin_write$pb\nLpa_stream_begin_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_begin_write-Lpa_stream_begin_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_begin_write-Lpa_stream_begin_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_begin_write() {
	__asm__(".symbol_resolver _pa_stream_begin_write");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_begin_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_begin_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_cancel_write = { 0, "pa_stream_cancel_write" };
extern void __elf_lazy_pa_stream_cancel_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_cancel_write\n___elf_lazy_pa_stream_cancel_write:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_cancel_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_cancel_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_cancel_write = { 0, "pa_stream_cancel_write" };
__asm__(".text\n.align 2\n.globl _pa_stream_cancel_write\n_pa_stream_cancel_write:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_cancel_write$pb\nLpa_stream_cancel_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_cancel_write-Lpa_stream_cancel_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_cancel_write-Lpa_stream_cancel_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_cancel_write() {
	__asm__(".symbol_resolver _pa_stream_cancel_write");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_cancel_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_cancel_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_playback = { 0, "pa_stream_connect_playback" };
extern void __elf_lazy_pa_stream_connect_playback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_connect_playback\n___elf_lazy_pa_stream_connect_playback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_connect_playback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_connect_playback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_playback = { 0, "pa_stream_connect_playback" };
__asm__(".text\n.align 2\n.globl _pa_stream_connect_playback\n_pa_stream_connect_playback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_connect_playback$pb\nLpa_stream_connect_playback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_connect_playback-Lpa_stream_connect_playback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_connect_playback-Lpa_stream_connect_playback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_connect_playback() {
	__asm__(".symbol_resolver _pa_stream_connect_playback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_connect_playback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_connect_playback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_record = { 0, "pa_stream_connect_record" };
extern void __elf_lazy_pa_stream_connect_record(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_connect_record\n___elf_lazy_pa_stream_connect_record:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_connect_record@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_connect_record@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_record = { 0, "pa_stream_connect_record" };
__asm__(".text\n.align 2\n.globl _pa_stream_connect_record\n_pa_stream_connect_record:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_connect_record$pb\nLpa_stream_connect_record$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_connect_record-Lpa_stream_connect_record$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_connect_record-Lpa_stream_connect_record$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_connect_record() {
	__asm__(".symbol_resolver _pa_stream_connect_record");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_connect_record;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_connect_record");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_upload = { 0, "pa_stream_connect_upload" };
extern void __elf_lazy_pa_stream_connect_upload(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_connect_upload\n___elf_lazy_pa_stream_connect_upload:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_connect_upload@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_connect_upload@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_connect_upload = { 0, "pa_stream_connect_upload" };
__asm__(".text\n.align 2\n.globl _pa_stream_connect_upload\n_pa_stream_connect_upload:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_connect_upload$pb\nLpa_stream_connect_upload$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_connect_upload-Lpa_stream_connect_upload$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_connect_upload-Lpa_stream_connect_upload$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_connect_upload() {
	__asm__(".symbol_resolver _pa_stream_connect_upload");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_connect_upload;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_connect_upload");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_cork = { 0, "pa_stream_cork" };
extern void __elf_lazy_pa_stream_cork(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_cork\n___elf_lazy_pa_stream_cork:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_cork@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_cork@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_cork = { 0, "pa_stream_cork" };
__asm__(".text\n.align 2\n.globl _pa_stream_cork\n_pa_stream_cork:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_cork$pb\nLpa_stream_cork$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_cork-Lpa_stream_cork$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_cork-Lpa_stream_cork$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_cork() {
	__asm__(".symbol_resolver _pa_stream_cork");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_cork;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_cork");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_disconnect = { 0, "pa_stream_disconnect" };
extern void __elf_lazy_pa_stream_disconnect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_disconnect\n___elf_lazy_pa_stream_disconnect:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_disconnect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_disconnect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_disconnect = { 0, "pa_stream_disconnect" };
__asm__(".text\n.align 2\n.globl _pa_stream_disconnect\n_pa_stream_disconnect:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_disconnect$pb\nLpa_stream_disconnect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_disconnect-Lpa_stream_disconnect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_disconnect-Lpa_stream_disconnect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_disconnect() {
	__asm__(".symbol_resolver _pa_stream_disconnect");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_disconnect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_disconnect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_drain = { 0, "pa_stream_drain" };
extern void __elf_lazy_pa_stream_drain(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_drain\n___elf_lazy_pa_stream_drain:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_drain@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_drain@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_drain = { 0, "pa_stream_drain" };
__asm__(".text\n.align 2\n.globl _pa_stream_drain\n_pa_stream_drain:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_drain$pb\nLpa_stream_drain$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_drain-Lpa_stream_drain$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_drain-Lpa_stream_drain$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_drain() {
	__asm__(".symbol_resolver _pa_stream_drain");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_drain;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_drain");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_drop = { 0, "pa_stream_drop" };
extern void __elf_lazy_pa_stream_drop(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_drop\n___elf_lazy_pa_stream_drop:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_drop@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_drop@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_drop = { 0, "pa_stream_drop" };
__asm__(".text\n.align 2\n.globl _pa_stream_drop\n_pa_stream_drop:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_drop$pb\nLpa_stream_drop$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_drop-Lpa_stream_drop$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_drop-Lpa_stream_drop$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_drop() {
	__asm__(".symbol_resolver _pa_stream_drop");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_drop;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_drop");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_finish_upload = { 0, "pa_stream_finish_upload" };
extern void __elf_lazy_pa_stream_finish_upload(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_finish_upload\n___elf_lazy_pa_stream_finish_upload:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_finish_upload@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_finish_upload@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_finish_upload = { 0, "pa_stream_finish_upload" };
__asm__(".text\n.align 2\n.globl _pa_stream_finish_upload\n_pa_stream_finish_upload:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_finish_upload$pb\nLpa_stream_finish_upload$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_finish_upload-Lpa_stream_finish_upload$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_finish_upload-Lpa_stream_finish_upload$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_finish_upload() {
	__asm__(".symbol_resolver _pa_stream_finish_upload");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_finish_upload;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_finish_upload");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_flush = { 0, "pa_stream_flush" };
extern void __elf_lazy_pa_stream_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_flush\n___elf_lazy_pa_stream_flush:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_flush = { 0, "pa_stream_flush" };
__asm__(".text\n.align 2\n.globl _pa_stream_flush\n_pa_stream_flush:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_flush$pb\nLpa_stream_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_flush-Lpa_stream_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_flush-Lpa_stream_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_flush() {
	__asm__(".symbol_resolver _pa_stream_flush");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_buffer_attr = { 0, "pa_stream_get_buffer_attr" };
extern void __elf_lazy_pa_stream_get_buffer_attr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_buffer_attr\n___elf_lazy_pa_stream_get_buffer_attr:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_buffer_attr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_buffer_attr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_buffer_attr = { 0, "pa_stream_get_buffer_attr" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_buffer_attr\n_pa_stream_get_buffer_attr:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_buffer_attr$pb\nLpa_stream_get_buffer_attr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_buffer_attr-Lpa_stream_get_buffer_attr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_buffer_attr-Lpa_stream_get_buffer_attr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_buffer_attr() {
	__asm__(".symbol_resolver _pa_stream_get_buffer_attr");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_buffer_attr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_buffer_attr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_channel_map = { 0, "pa_stream_get_channel_map" };
extern void __elf_lazy_pa_stream_get_channel_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_channel_map\n___elf_lazy_pa_stream_get_channel_map:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_channel_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_channel_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_channel_map = { 0, "pa_stream_get_channel_map" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_channel_map\n_pa_stream_get_channel_map:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_channel_map$pb\nLpa_stream_get_channel_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_channel_map-Lpa_stream_get_channel_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_channel_map-Lpa_stream_get_channel_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_channel_map() {
	__asm__(".symbol_resolver _pa_stream_get_channel_map");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_channel_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_channel_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_context = { 0, "pa_stream_get_context" };
extern void __elf_lazy_pa_stream_get_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_context\n___elf_lazy_pa_stream_get_context:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_context = { 0, "pa_stream_get_context" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_context\n_pa_stream_get_context:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_context$pb\nLpa_stream_get_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_context-Lpa_stream_get_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_context-Lpa_stream_get_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_context() {
	__asm__(".symbol_resolver _pa_stream_get_context");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_device_index = { 0, "pa_stream_get_device_index" };
extern void __elf_lazy_pa_stream_get_device_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_device_index\n___elf_lazy_pa_stream_get_device_index:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_device_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_device_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_device_index = { 0, "pa_stream_get_device_index" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_device_index\n_pa_stream_get_device_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_device_index$pb\nLpa_stream_get_device_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_device_index-Lpa_stream_get_device_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_device_index-Lpa_stream_get_device_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_device_index() {
	__asm__(".symbol_resolver _pa_stream_get_device_index");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_device_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_device_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_device_name = { 0, "pa_stream_get_device_name" };
extern void __elf_lazy_pa_stream_get_device_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_device_name\n___elf_lazy_pa_stream_get_device_name:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_device_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_device_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_device_name = { 0, "pa_stream_get_device_name" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_device_name\n_pa_stream_get_device_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_device_name$pb\nLpa_stream_get_device_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_device_name-Lpa_stream_get_device_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_device_name-Lpa_stream_get_device_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_device_name() {
	__asm__(".symbol_resolver _pa_stream_get_device_name");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_device_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_device_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_format_info = { 0, "pa_stream_get_format_info" };
extern void __elf_lazy_pa_stream_get_format_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_format_info\n___elf_lazy_pa_stream_get_format_info:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_format_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_format_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_format_info = { 0, "pa_stream_get_format_info" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_format_info\n_pa_stream_get_format_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_format_info$pb\nLpa_stream_get_format_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_format_info-Lpa_stream_get_format_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_format_info-Lpa_stream_get_format_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_format_info() {
	__asm__(".symbol_resolver _pa_stream_get_format_info");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_format_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_format_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_index = { 0, "pa_stream_get_index" };
extern void __elf_lazy_pa_stream_get_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_index\n___elf_lazy_pa_stream_get_index:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_index = { 0, "pa_stream_get_index" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_index\n_pa_stream_get_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_index$pb\nLpa_stream_get_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_index-Lpa_stream_get_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_index-Lpa_stream_get_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_index() {
	__asm__(".symbol_resolver _pa_stream_get_index");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_latency = { 0, "pa_stream_get_latency" };
extern void __elf_lazy_pa_stream_get_latency(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_latency\n___elf_lazy_pa_stream_get_latency:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_latency@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_latency@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_latency = { 0, "pa_stream_get_latency" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_latency\n_pa_stream_get_latency:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_latency$pb\nLpa_stream_get_latency$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_latency-Lpa_stream_get_latency$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_latency-Lpa_stream_get_latency$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_latency() {
	__asm__(".symbol_resolver _pa_stream_get_latency");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_latency;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_latency");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_monitor_stream = { 0, "pa_stream_get_monitor_stream" };
extern void __elf_lazy_pa_stream_get_monitor_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_monitor_stream\n___elf_lazy_pa_stream_get_monitor_stream:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_monitor_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_monitor_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_monitor_stream = { 0, "pa_stream_get_monitor_stream" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_monitor_stream\n_pa_stream_get_monitor_stream:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_monitor_stream$pb\nLpa_stream_get_monitor_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_monitor_stream-Lpa_stream_get_monitor_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_monitor_stream-Lpa_stream_get_monitor_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_monitor_stream() {
	__asm__(".symbol_resolver _pa_stream_get_monitor_stream");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_monitor_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_monitor_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_sample_spec = { 0, "pa_stream_get_sample_spec" };
extern void __elf_lazy_pa_stream_get_sample_spec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_sample_spec\n___elf_lazy_pa_stream_get_sample_spec:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_sample_spec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_sample_spec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_sample_spec = { 0, "pa_stream_get_sample_spec" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_sample_spec\n_pa_stream_get_sample_spec:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_sample_spec$pb\nLpa_stream_get_sample_spec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_sample_spec-Lpa_stream_get_sample_spec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_sample_spec-Lpa_stream_get_sample_spec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_sample_spec() {
	__asm__(".symbol_resolver _pa_stream_get_sample_spec");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_sample_spec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_sample_spec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_state = { 0, "pa_stream_get_state" };
extern void __elf_lazy_pa_stream_get_state(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_state\n___elf_lazy_pa_stream_get_state:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_state@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_state@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_state = { 0, "pa_stream_get_state" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_state\n_pa_stream_get_state:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_state$pb\nLpa_stream_get_state$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_state-Lpa_stream_get_state$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_state-Lpa_stream_get_state$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_state() {
	__asm__(".symbol_resolver _pa_stream_get_state");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_state;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_state");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_time = { 0, "pa_stream_get_time" };
extern void __elf_lazy_pa_stream_get_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_time\n___elf_lazy_pa_stream_get_time:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_time = { 0, "pa_stream_get_time" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_time\n_pa_stream_get_time:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_time$pb\nLpa_stream_get_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_time-Lpa_stream_get_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_time-Lpa_stream_get_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_time() {
	__asm__(".symbol_resolver _pa_stream_get_time");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_timing_info = { 0, "pa_stream_get_timing_info" };
extern void __elf_lazy_pa_stream_get_timing_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_timing_info\n___elf_lazy_pa_stream_get_timing_info:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_timing_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_timing_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_timing_info = { 0, "pa_stream_get_timing_info" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_timing_info\n_pa_stream_get_timing_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_timing_info$pb\nLpa_stream_get_timing_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_timing_info-Lpa_stream_get_timing_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_timing_info-Lpa_stream_get_timing_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_timing_info() {
	__asm__(".symbol_resolver _pa_stream_get_timing_info");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_timing_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_timing_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_underflow_index = { 0, "pa_stream_get_underflow_index" };
extern void __elf_lazy_pa_stream_get_underflow_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_get_underflow_index\n___elf_lazy_pa_stream_get_underflow_index:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_get_underflow_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_get_underflow_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_get_underflow_index = { 0, "pa_stream_get_underflow_index" };
__asm__(".text\n.align 2\n.globl _pa_stream_get_underflow_index\n_pa_stream_get_underflow_index:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_get_underflow_index$pb\nLpa_stream_get_underflow_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_get_underflow_index-Lpa_stream_get_underflow_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_get_underflow_index-Lpa_stream_get_underflow_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_get_underflow_index() {
	__asm__(".symbol_resolver _pa_stream_get_underflow_index");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_get_underflow_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_get_underflow_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_is_corked = { 0, "pa_stream_is_corked" };
extern void __elf_lazy_pa_stream_is_corked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_is_corked\n___elf_lazy_pa_stream_is_corked:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_is_corked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_is_corked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_is_corked = { 0, "pa_stream_is_corked" };
__asm__(".text\n.align 2\n.globl _pa_stream_is_corked\n_pa_stream_is_corked:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_is_corked$pb\nLpa_stream_is_corked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_is_corked-Lpa_stream_is_corked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_is_corked-Lpa_stream_is_corked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_is_corked() {
	__asm__(".symbol_resolver _pa_stream_is_corked");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_is_corked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_is_corked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_is_suspended = { 0, "pa_stream_is_suspended" };
extern void __elf_lazy_pa_stream_is_suspended(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_is_suspended\n___elf_lazy_pa_stream_is_suspended:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_is_suspended@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_is_suspended@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_is_suspended = { 0, "pa_stream_is_suspended" };
__asm__(".text\n.align 2\n.globl _pa_stream_is_suspended\n_pa_stream_is_suspended:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_is_suspended$pb\nLpa_stream_is_suspended$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_is_suspended-Lpa_stream_is_suspended$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_is_suspended-Lpa_stream_is_suspended$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_is_suspended() {
	__asm__(".symbol_resolver _pa_stream_is_suspended");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_is_suspended;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_is_suspended");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new = { 0, "pa_stream_new" };
extern void __elf_lazy_pa_stream_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_new\n___elf_lazy_pa_stream_new:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new = { 0, "pa_stream_new" };
__asm__(".text\n.align 2\n.globl _pa_stream_new\n_pa_stream_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_new$pb\nLpa_stream_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_new-Lpa_stream_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_new-Lpa_stream_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_new() {
	__asm__(".symbol_resolver _pa_stream_new");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new_extended = { 0, "pa_stream_new_extended" };
extern void __elf_lazy_pa_stream_new_extended(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_new_extended\n___elf_lazy_pa_stream_new_extended:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_new_extended@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_new_extended@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new_extended = { 0, "pa_stream_new_extended" };
__asm__(".text\n.align 2\n.globl _pa_stream_new_extended\n_pa_stream_new_extended:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_new_extended$pb\nLpa_stream_new_extended$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_new_extended-Lpa_stream_new_extended$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_new_extended-Lpa_stream_new_extended$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_new_extended() {
	__asm__(".symbol_resolver _pa_stream_new_extended");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_new_extended;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_new_extended");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new_with_proplist = { 0, "pa_stream_new_with_proplist" };
extern void __elf_lazy_pa_stream_new_with_proplist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_new_with_proplist\n___elf_lazy_pa_stream_new_with_proplist:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_new_with_proplist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_new_with_proplist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_new_with_proplist = { 0, "pa_stream_new_with_proplist" };
__asm__(".text\n.align 2\n.globl _pa_stream_new_with_proplist\n_pa_stream_new_with_proplist:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_new_with_proplist$pb\nLpa_stream_new_with_proplist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_new_with_proplist-Lpa_stream_new_with_proplist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_new_with_proplist-Lpa_stream_new_with_proplist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_new_with_proplist() {
	__asm__(".symbol_resolver _pa_stream_new_with_proplist");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_new_with_proplist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_new_with_proplist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_peek = { 0, "pa_stream_peek" };
extern void __elf_lazy_pa_stream_peek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_peek\n___elf_lazy_pa_stream_peek:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_peek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_peek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_peek = { 0, "pa_stream_peek" };
__asm__(".text\n.align 2\n.globl _pa_stream_peek\n_pa_stream_peek:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_peek$pb\nLpa_stream_peek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_peek-Lpa_stream_peek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_peek-Lpa_stream_peek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_peek() {
	__asm__(".symbol_resolver _pa_stream_peek");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_peek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_peek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_prebuf = { 0, "pa_stream_prebuf" };
extern void __elf_lazy_pa_stream_prebuf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_prebuf\n___elf_lazy_pa_stream_prebuf:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_prebuf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_prebuf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_prebuf = { 0, "pa_stream_prebuf" };
__asm__(".text\n.align 2\n.globl _pa_stream_prebuf\n_pa_stream_prebuf:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_prebuf$pb\nLpa_stream_prebuf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_prebuf-Lpa_stream_prebuf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_prebuf-Lpa_stream_prebuf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_prebuf() {
	__asm__(".symbol_resolver _pa_stream_prebuf");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_prebuf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_prebuf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_proplist_remove = { 0, "pa_stream_proplist_remove" };
extern void __elf_lazy_pa_stream_proplist_remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_proplist_remove\n___elf_lazy_pa_stream_proplist_remove:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_proplist_remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_proplist_remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_proplist_remove = { 0, "pa_stream_proplist_remove" };
__asm__(".text\n.align 2\n.globl _pa_stream_proplist_remove\n_pa_stream_proplist_remove:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_proplist_remove$pb\nLpa_stream_proplist_remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_proplist_remove-Lpa_stream_proplist_remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_proplist_remove-Lpa_stream_proplist_remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_proplist_remove() {
	__asm__(".symbol_resolver _pa_stream_proplist_remove");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_proplist_remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_proplist_remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_proplist_update = { 0, "pa_stream_proplist_update" };
extern void __elf_lazy_pa_stream_proplist_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_proplist_update\n___elf_lazy_pa_stream_proplist_update:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_proplist_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_proplist_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_proplist_update = { 0, "pa_stream_proplist_update" };
__asm__(".text\n.align 2\n.globl _pa_stream_proplist_update\n_pa_stream_proplist_update:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_proplist_update$pb\nLpa_stream_proplist_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_proplist_update-Lpa_stream_proplist_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_proplist_update-Lpa_stream_proplist_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_proplist_update() {
	__asm__(".symbol_resolver _pa_stream_proplist_update");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_proplist_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_proplist_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_readable_size = { 0, "pa_stream_readable_size" };
extern void __elf_lazy_pa_stream_readable_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_readable_size\n___elf_lazy_pa_stream_readable_size:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_readable_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_readable_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_readable_size = { 0, "pa_stream_readable_size" };
__asm__(".text\n.align 2\n.globl _pa_stream_readable_size\n_pa_stream_readable_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_readable_size$pb\nLpa_stream_readable_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_readable_size-Lpa_stream_readable_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_readable_size-Lpa_stream_readable_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_readable_size() {
	__asm__(".symbol_resolver _pa_stream_readable_size");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_readable_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_readable_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_ref = { 0, "pa_stream_ref" };
extern void __elf_lazy_pa_stream_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_ref\n___elf_lazy_pa_stream_ref:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_ref = { 0, "pa_stream_ref" };
__asm__(".text\n.align 2\n.globl _pa_stream_ref\n_pa_stream_ref:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_ref$pb\nLpa_stream_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_ref-Lpa_stream_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_ref-Lpa_stream_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_ref() {
	__asm__(".symbol_resolver _pa_stream_ref");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_buffer_attr = { 0, "pa_stream_set_buffer_attr" };
extern void __elf_lazy_pa_stream_set_buffer_attr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_buffer_attr\n___elf_lazy_pa_stream_set_buffer_attr:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_buffer_attr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_buffer_attr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_buffer_attr = { 0, "pa_stream_set_buffer_attr" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_buffer_attr\n_pa_stream_set_buffer_attr:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_buffer_attr$pb\nLpa_stream_set_buffer_attr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_buffer_attr-Lpa_stream_set_buffer_attr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_buffer_attr-Lpa_stream_set_buffer_attr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_buffer_attr() {
	__asm__(".symbol_resolver _pa_stream_set_buffer_attr");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_buffer_attr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_buffer_attr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_buffer_attr_callback = { 0, "pa_stream_set_buffer_attr_callback" };
extern void __elf_lazy_pa_stream_set_buffer_attr_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_buffer_attr_callback\n___elf_lazy_pa_stream_set_buffer_attr_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_buffer_attr_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_buffer_attr_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_buffer_attr_callback = { 0, "pa_stream_set_buffer_attr_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_buffer_attr_callback\n_pa_stream_set_buffer_attr_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_buffer_attr_callback$pb\nLpa_stream_set_buffer_attr_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_buffer_attr_callback-Lpa_stream_set_buffer_attr_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_buffer_attr_callback-Lpa_stream_set_buffer_attr_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_buffer_attr_callback() {
	__asm__(".symbol_resolver _pa_stream_set_buffer_attr_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_buffer_attr_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_buffer_attr_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_event_callback = { 0, "pa_stream_set_event_callback" };
extern void __elf_lazy_pa_stream_set_event_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_event_callback\n___elf_lazy_pa_stream_set_event_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_event_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_event_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_event_callback = { 0, "pa_stream_set_event_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_event_callback\n_pa_stream_set_event_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_event_callback$pb\nLpa_stream_set_event_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_event_callback-Lpa_stream_set_event_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_event_callback-Lpa_stream_set_event_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_event_callback() {
	__asm__(".symbol_resolver _pa_stream_set_event_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_event_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_event_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_latency_update_callback = { 0, "pa_stream_set_latency_update_callback" };
extern void __elf_lazy_pa_stream_set_latency_update_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_latency_update_callback\n___elf_lazy_pa_stream_set_latency_update_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_latency_update_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_latency_update_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_latency_update_callback = { 0, "pa_stream_set_latency_update_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_latency_update_callback\n_pa_stream_set_latency_update_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_latency_update_callback$pb\nLpa_stream_set_latency_update_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_latency_update_callback-Lpa_stream_set_latency_update_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_latency_update_callback-Lpa_stream_set_latency_update_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_latency_update_callback() {
	__asm__(".symbol_resolver _pa_stream_set_latency_update_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_latency_update_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_latency_update_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_monitor_stream = { 0, "pa_stream_set_monitor_stream" };
extern void __elf_lazy_pa_stream_set_monitor_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_monitor_stream\n___elf_lazy_pa_stream_set_monitor_stream:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_monitor_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_monitor_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_monitor_stream = { 0, "pa_stream_set_monitor_stream" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_monitor_stream\n_pa_stream_set_monitor_stream:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_monitor_stream$pb\nLpa_stream_set_monitor_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_monitor_stream-Lpa_stream_set_monitor_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_monitor_stream-Lpa_stream_set_monitor_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_monitor_stream() {
	__asm__(".symbol_resolver _pa_stream_set_monitor_stream");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_monitor_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_monitor_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_moved_callback = { 0, "pa_stream_set_moved_callback" };
extern void __elf_lazy_pa_stream_set_moved_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_moved_callback\n___elf_lazy_pa_stream_set_moved_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_moved_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_moved_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_moved_callback = { 0, "pa_stream_set_moved_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_moved_callback\n_pa_stream_set_moved_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_moved_callback$pb\nLpa_stream_set_moved_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_moved_callback-Lpa_stream_set_moved_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_moved_callback-Lpa_stream_set_moved_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_moved_callback() {
	__asm__(".symbol_resolver _pa_stream_set_moved_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_moved_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_moved_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_name = { 0, "pa_stream_set_name" };
extern void __elf_lazy_pa_stream_set_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_name\n___elf_lazy_pa_stream_set_name:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_name = { 0, "pa_stream_set_name" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_name\n_pa_stream_set_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_name$pb\nLpa_stream_set_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_name-Lpa_stream_set_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_name-Lpa_stream_set_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_name() {
	__asm__(".symbol_resolver _pa_stream_set_name");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_overflow_callback = { 0, "pa_stream_set_overflow_callback" };
extern void __elf_lazy_pa_stream_set_overflow_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_overflow_callback\n___elf_lazy_pa_stream_set_overflow_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_overflow_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_overflow_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_overflow_callback = { 0, "pa_stream_set_overflow_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_overflow_callback\n_pa_stream_set_overflow_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_overflow_callback$pb\nLpa_stream_set_overflow_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_overflow_callback-Lpa_stream_set_overflow_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_overflow_callback-Lpa_stream_set_overflow_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_overflow_callback() {
	__asm__(".symbol_resolver _pa_stream_set_overflow_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_overflow_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_overflow_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_read_callback = { 0, "pa_stream_set_read_callback" };
extern void __elf_lazy_pa_stream_set_read_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_read_callback\n___elf_lazy_pa_stream_set_read_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_read_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_read_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_read_callback = { 0, "pa_stream_set_read_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_read_callback\n_pa_stream_set_read_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_read_callback$pb\nLpa_stream_set_read_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_read_callback-Lpa_stream_set_read_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_read_callback-Lpa_stream_set_read_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_read_callback() {
	__asm__(".symbol_resolver _pa_stream_set_read_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_read_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_read_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_started_callback = { 0, "pa_stream_set_started_callback" };
extern void __elf_lazy_pa_stream_set_started_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_started_callback\n___elf_lazy_pa_stream_set_started_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_started_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_started_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_started_callback = { 0, "pa_stream_set_started_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_started_callback\n_pa_stream_set_started_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_started_callback$pb\nLpa_stream_set_started_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_started_callback-Lpa_stream_set_started_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_started_callback-Lpa_stream_set_started_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_started_callback() {
	__asm__(".symbol_resolver _pa_stream_set_started_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_started_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_started_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_state_callback = { 0, "pa_stream_set_state_callback" };
extern void __elf_lazy_pa_stream_set_state_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_state_callback\n___elf_lazy_pa_stream_set_state_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_state_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_state_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_state_callback = { 0, "pa_stream_set_state_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_state_callback\n_pa_stream_set_state_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_state_callback$pb\nLpa_stream_set_state_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_state_callback-Lpa_stream_set_state_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_state_callback-Lpa_stream_set_state_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_state_callback() {
	__asm__(".symbol_resolver _pa_stream_set_state_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_state_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_state_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_suspended_callback = { 0, "pa_stream_set_suspended_callback" };
extern void __elf_lazy_pa_stream_set_suspended_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_suspended_callback\n___elf_lazy_pa_stream_set_suspended_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_suspended_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_suspended_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_suspended_callback = { 0, "pa_stream_set_suspended_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_suspended_callback\n_pa_stream_set_suspended_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_suspended_callback$pb\nLpa_stream_set_suspended_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_suspended_callback-Lpa_stream_set_suspended_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_suspended_callback-Lpa_stream_set_suspended_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_suspended_callback() {
	__asm__(".symbol_resolver _pa_stream_set_suspended_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_suspended_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_suspended_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_underflow_callback = { 0, "pa_stream_set_underflow_callback" };
extern void __elf_lazy_pa_stream_set_underflow_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_underflow_callback\n___elf_lazy_pa_stream_set_underflow_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_underflow_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_underflow_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_underflow_callback = { 0, "pa_stream_set_underflow_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_underflow_callback\n_pa_stream_set_underflow_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_underflow_callback$pb\nLpa_stream_set_underflow_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_underflow_callback-Lpa_stream_set_underflow_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_underflow_callback-Lpa_stream_set_underflow_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_underflow_callback() {
	__asm__(".symbol_resolver _pa_stream_set_underflow_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_underflow_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_underflow_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_write_callback = { 0, "pa_stream_set_write_callback" };
extern void __elf_lazy_pa_stream_set_write_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_set_write_callback\n___elf_lazy_pa_stream_set_write_callback:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_set_write_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_set_write_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_set_write_callback = { 0, "pa_stream_set_write_callback" };
__asm__(".text\n.align 2\n.globl _pa_stream_set_write_callback\n_pa_stream_set_write_callback:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_set_write_callback$pb\nLpa_stream_set_write_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_set_write_callback-Lpa_stream_set_write_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_set_write_callback-Lpa_stream_set_write_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_set_write_callback() {
	__asm__(".symbol_resolver _pa_stream_set_write_callback");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_set_write_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_set_write_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_trigger = { 0, "pa_stream_trigger" };
extern void __elf_lazy_pa_stream_trigger(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_trigger\n___elf_lazy_pa_stream_trigger:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_trigger@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_trigger@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_trigger = { 0, "pa_stream_trigger" };
__asm__(".text\n.align 2\n.globl _pa_stream_trigger\n_pa_stream_trigger:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_trigger$pb\nLpa_stream_trigger$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_trigger-Lpa_stream_trigger$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_trigger-Lpa_stream_trigger$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_trigger() {
	__asm__(".symbol_resolver _pa_stream_trigger");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_trigger;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_trigger");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_unref = { 0, "pa_stream_unref" };
extern void __elf_lazy_pa_stream_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_unref\n___elf_lazy_pa_stream_unref:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_unref = { 0, "pa_stream_unref" };
__asm__(".text\n.align 2\n.globl _pa_stream_unref\n_pa_stream_unref:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_unref$pb\nLpa_stream_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_unref-Lpa_stream_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_unref-Lpa_stream_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_unref() {
	__asm__(".symbol_resolver _pa_stream_unref");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_update_sample_rate = { 0, "pa_stream_update_sample_rate" };
extern void __elf_lazy_pa_stream_update_sample_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_update_sample_rate\n___elf_lazy_pa_stream_update_sample_rate:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_update_sample_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_update_sample_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_update_sample_rate = { 0, "pa_stream_update_sample_rate" };
__asm__(".text\n.align 2\n.globl _pa_stream_update_sample_rate\n_pa_stream_update_sample_rate:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_update_sample_rate$pb\nLpa_stream_update_sample_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_update_sample_rate-Lpa_stream_update_sample_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_update_sample_rate-Lpa_stream_update_sample_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_update_sample_rate() {
	__asm__(".symbol_resolver _pa_stream_update_sample_rate");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_update_sample_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_update_sample_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_update_timing_info = { 0, "pa_stream_update_timing_info" };
extern void __elf_lazy_pa_stream_update_timing_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_update_timing_info\n___elf_lazy_pa_stream_update_timing_info:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_update_timing_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_update_timing_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_update_timing_info = { 0, "pa_stream_update_timing_info" };
__asm__(".text\n.align 2\n.globl _pa_stream_update_timing_info\n_pa_stream_update_timing_info:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_update_timing_info$pb\nLpa_stream_update_timing_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_update_timing_info-Lpa_stream_update_timing_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_update_timing_info-Lpa_stream_update_timing_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_update_timing_info() {
	__asm__(".symbol_resolver _pa_stream_update_timing_info");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_update_timing_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_update_timing_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_writable_size = { 0, "pa_stream_writable_size" };
extern void __elf_lazy_pa_stream_writable_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_writable_size\n___elf_lazy_pa_stream_writable_size:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_writable_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_writable_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_writable_size = { 0, "pa_stream_writable_size" };
__asm__(".text\n.align 2\n.globl _pa_stream_writable_size\n_pa_stream_writable_size:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_writable_size$pb\nLpa_stream_writable_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_writable_size-Lpa_stream_writable_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_writable_size-Lpa_stream_writable_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_writable_size() {
	__asm__(".symbol_resolver _pa_stream_writable_size");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_writable_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_writable_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_write = { 0, "pa_stream_write" };
extern void __elf_lazy_pa_stream_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_write\n___elf_lazy_pa_stream_write:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_write = { 0, "pa_stream_write" };
__asm__(".text\n.align 2\n.globl _pa_stream_write\n_pa_stream_write:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_write$pb\nLpa_stream_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_write-Lpa_stream_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_write-Lpa_stream_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_write() {
	__asm__(".symbol_resolver _pa_stream_write");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_write_ext_free = { 0, "pa_stream_write_ext_free" };
extern void __elf_lazy_pa_stream_write_ext_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_stream_write_ext_free\n___elf_lazy_pa_stream_write_ext_free:\n\tadrp x16, ___elf_lazy_symbol_pa_stream_write_ext_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_stream_write_ext_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_stream_write_ext_free = { 0, "pa_stream_write_ext_free" };
__asm__(".text\n.align 2\n.globl _pa_stream_write_ext_free\n_pa_stream_write_ext_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_stream_write_ext_free$pb\nLpa_stream_write_ext_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_stream_write_ext_free-Lpa_stream_write_ext_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_stream_write_ext_free-Lpa_stream_write_ext_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_stream_write_ext_free() {
	__asm__(".symbol_resolver _pa_stream_write_ext_free");
#if defined(__arm64__)
	return __elf_lazy_pa_stream_write_ext_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_stream_write_ext_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_strerror = { 0, "pa_strerror" };
extern void __elf_lazy_pa_strerror(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_strerror\n___elf_lazy_pa_strerror:\n\tadrp x16, ___elf_lazy_symbol_pa_strerror@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_strerror@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_strerror = { 0, "pa_strerror" };
__asm__(".text\n.align 2\n.globl _pa_strerror\n_pa_strerror:\n\tmflr r0\n\tbcl 20, 31, Lpa_strerror$pb\nLpa_strerror$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_strerror-Lpa_strerror$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_strerror-Lpa_strerror$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_strerror() {
	__asm__(".symbol_resolver _pa_strerror");
#if defined(__arm64__)
	return __elf_lazy_pa_strerror;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_strerror");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_divide = { 0, "pa_sw_cvolume_divide" };
extern void __elf_lazy_pa_sw_cvolume_divide(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_cvolume_divide\n___elf_lazy_pa_sw_cvolume_divide:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_cvolume_divide@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_cvolume_divide@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_divide = { 0, "pa_sw_cvolume_divide" };
__asm__(".text\n.align 2\n.globl _pa_sw_cvolume_divide\n_pa_sw_cvolume_divide:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_cvolume_divide$pb\nLpa_sw_cvolume_divide$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_cvolume_divide-Lpa_sw_cvolume_divide$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_cvolume_divide-Lpa_sw_cvolume_divide$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_cvolume_divide() {
	__asm__(".symbol_resolver _pa_sw_cvolume_divide");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_cvolume_divide;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_cvolume_divide");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_divide_scalar = { 0, "pa_sw_cvolume_divide_scalar" };
extern void __elf_lazy_pa_sw_cvolume_divide_scalar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_cvolume_divide_scalar\n___elf_lazy_pa_sw_cvolume_divide_scalar:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_cvolume_divide_scalar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_cvolume_divide_scalar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_divide_scalar = { 0, "pa_sw_cvolume_divide_scalar" };
__asm__(".text\n.align 2\n.globl _pa_sw_cvolume_divide_scalar\n_pa_sw_cvolume_divide_scalar:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_cvolume_divide_scalar$pb\nLpa_sw_cvolume_divide_scalar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_cvolume_divide_scalar-Lpa_sw_cvolume_divide_scalar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_cvolume_divide_scalar-Lpa_sw_cvolume_divide_scalar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_cvolume_divide_scalar() {
	__asm__(".symbol_resolver _pa_sw_cvolume_divide_scalar");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_cvolume_divide_scalar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_cvolume_divide_scalar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_multiply = { 0, "pa_sw_cvolume_multiply" };
extern void __elf_lazy_pa_sw_cvolume_multiply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_cvolume_multiply\n___elf_lazy_pa_sw_cvolume_multiply:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_cvolume_multiply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_cvolume_multiply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_multiply = { 0, "pa_sw_cvolume_multiply" };
__asm__(".text\n.align 2\n.globl _pa_sw_cvolume_multiply\n_pa_sw_cvolume_multiply:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_cvolume_multiply$pb\nLpa_sw_cvolume_multiply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_cvolume_multiply-Lpa_sw_cvolume_multiply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_cvolume_multiply-Lpa_sw_cvolume_multiply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_cvolume_multiply() {
	__asm__(".symbol_resolver _pa_sw_cvolume_multiply");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_cvolume_multiply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_cvolume_multiply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_multiply_scalar = { 0, "pa_sw_cvolume_multiply_scalar" };
extern void __elf_lazy_pa_sw_cvolume_multiply_scalar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_cvolume_multiply_scalar\n___elf_lazy_pa_sw_cvolume_multiply_scalar:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_cvolume_multiply_scalar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_cvolume_multiply_scalar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_multiply_scalar = { 0, "pa_sw_cvolume_multiply_scalar" };
__asm__(".text\n.align 2\n.globl _pa_sw_cvolume_multiply_scalar\n_pa_sw_cvolume_multiply_scalar:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_cvolume_multiply_scalar$pb\nLpa_sw_cvolume_multiply_scalar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_cvolume_multiply_scalar-Lpa_sw_cvolume_multiply_scalar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_cvolume_multiply_scalar-Lpa_sw_cvolume_multiply_scalar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_cvolume_multiply_scalar() {
	__asm__(".symbol_resolver _pa_sw_cvolume_multiply_scalar");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_cvolume_multiply_scalar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_cvolume_multiply_scalar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_snprint_dB = { 0, "pa_sw_cvolume_snprint_dB" };
extern void __elf_lazy_pa_sw_cvolume_snprint_dB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_cvolume_snprint_dB\n___elf_lazy_pa_sw_cvolume_snprint_dB:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_cvolume_snprint_dB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_cvolume_snprint_dB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_cvolume_snprint_dB = { 0, "pa_sw_cvolume_snprint_dB" };
__asm__(".text\n.align 2\n.globl _pa_sw_cvolume_snprint_dB\n_pa_sw_cvolume_snprint_dB:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_cvolume_snprint_dB$pb\nLpa_sw_cvolume_snprint_dB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_cvolume_snprint_dB-Lpa_sw_cvolume_snprint_dB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_cvolume_snprint_dB-Lpa_sw_cvolume_snprint_dB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_cvolume_snprint_dB() {
	__asm__(".symbol_resolver _pa_sw_cvolume_snprint_dB");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_cvolume_snprint_dB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_cvolume_snprint_dB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_divide = { 0, "pa_sw_volume_divide" };
extern void __elf_lazy_pa_sw_volume_divide(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_divide\n___elf_lazy_pa_sw_volume_divide:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_divide@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_divide@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_divide = { 0, "pa_sw_volume_divide" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_divide\n_pa_sw_volume_divide:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_divide$pb\nLpa_sw_volume_divide$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_divide-Lpa_sw_volume_divide$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_divide-Lpa_sw_volume_divide$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_divide() {
	__asm__(".symbol_resolver _pa_sw_volume_divide");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_divide;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_divide");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_from_dB = { 0, "pa_sw_volume_from_dB" };
extern void __elf_lazy_pa_sw_volume_from_dB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_from_dB\n___elf_lazy_pa_sw_volume_from_dB:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_from_dB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_from_dB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_from_dB = { 0, "pa_sw_volume_from_dB" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_from_dB\n_pa_sw_volume_from_dB:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_from_dB$pb\nLpa_sw_volume_from_dB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_from_dB-Lpa_sw_volume_from_dB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_from_dB-Lpa_sw_volume_from_dB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_from_dB() {
	__asm__(".symbol_resolver _pa_sw_volume_from_dB");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_from_dB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_from_dB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_from_linear = { 0, "pa_sw_volume_from_linear" };
extern void __elf_lazy_pa_sw_volume_from_linear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_from_linear\n___elf_lazy_pa_sw_volume_from_linear:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_from_linear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_from_linear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_from_linear = { 0, "pa_sw_volume_from_linear" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_from_linear\n_pa_sw_volume_from_linear:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_from_linear$pb\nLpa_sw_volume_from_linear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_from_linear-Lpa_sw_volume_from_linear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_from_linear-Lpa_sw_volume_from_linear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_from_linear() {
	__asm__(".symbol_resolver _pa_sw_volume_from_linear");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_from_linear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_from_linear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_multiply = { 0, "pa_sw_volume_multiply" };
extern void __elf_lazy_pa_sw_volume_multiply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_multiply\n___elf_lazy_pa_sw_volume_multiply:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_multiply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_multiply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_multiply = { 0, "pa_sw_volume_multiply" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_multiply\n_pa_sw_volume_multiply:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_multiply$pb\nLpa_sw_volume_multiply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_multiply-Lpa_sw_volume_multiply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_multiply-Lpa_sw_volume_multiply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_multiply() {
	__asm__(".symbol_resolver _pa_sw_volume_multiply");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_multiply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_multiply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_snprint_dB = { 0, "pa_sw_volume_snprint_dB" };
extern void __elf_lazy_pa_sw_volume_snprint_dB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_snprint_dB\n___elf_lazy_pa_sw_volume_snprint_dB:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_snprint_dB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_snprint_dB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_snprint_dB = { 0, "pa_sw_volume_snprint_dB" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_snprint_dB\n_pa_sw_volume_snprint_dB:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_snprint_dB$pb\nLpa_sw_volume_snprint_dB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_snprint_dB-Lpa_sw_volume_snprint_dB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_snprint_dB-Lpa_sw_volume_snprint_dB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_snprint_dB() {
	__asm__(".symbol_resolver _pa_sw_volume_snprint_dB");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_snprint_dB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_snprint_dB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_to_dB = { 0, "pa_sw_volume_to_dB" };
extern void __elf_lazy_pa_sw_volume_to_dB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_to_dB\n___elf_lazy_pa_sw_volume_to_dB:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_to_dB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_to_dB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_to_dB = { 0, "pa_sw_volume_to_dB" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_to_dB\n_pa_sw_volume_to_dB:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_to_dB$pb\nLpa_sw_volume_to_dB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_to_dB-Lpa_sw_volume_to_dB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_to_dB-Lpa_sw_volume_to_dB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_to_dB() {
	__asm__(".symbol_resolver _pa_sw_volume_to_dB");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_to_dB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_to_dB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_to_linear = { 0, "pa_sw_volume_to_linear" };
extern void __elf_lazy_pa_sw_volume_to_linear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_sw_volume_to_linear\n___elf_lazy_pa_sw_volume_to_linear:\n\tadrp x16, ___elf_lazy_symbol_pa_sw_volume_to_linear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_sw_volume_to_linear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_sw_volume_to_linear = { 0, "pa_sw_volume_to_linear" };
__asm__(".text\n.align 2\n.globl _pa_sw_volume_to_linear\n_pa_sw_volume_to_linear:\n\tmflr r0\n\tbcl 20, 31, Lpa_sw_volume_to_linear$pb\nLpa_sw_volume_to_linear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_sw_volume_to_linear-Lpa_sw_volume_to_linear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_sw_volume_to_linear-Lpa_sw_volume_to_linear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_sw_volume_to_linear() {
	__asm__(".symbol_resolver _pa_sw_volume_to_linear");
#if defined(__arm64__)
	return __elf_lazy_pa_sw_volume_to_linear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_sw_volume_to_linear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_thread_make_realtime = { 0, "pa_thread_make_realtime" };
extern void __elf_lazy_pa_thread_make_realtime(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_thread_make_realtime\n___elf_lazy_pa_thread_make_realtime:\n\tadrp x16, ___elf_lazy_symbol_pa_thread_make_realtime@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_thread_make_realtime@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_thread_make_realtime = { 0, "pa_thread_make_realtime" };
__asm__(".text\n.align 2\n.globl _pa_thread_make_realtime\n_pa_thread_make_realtime:\n\tmflr r0\n\tbcl 20, 31, Lpa_thread_make_realtime$pb\nLpa_thread_make_realtime$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_thread_make_realtime-Lpa_thread_make_realtime$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_thread_make_realtime-Lpa_thread_make_realtime$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_thread_make_realtime() {
	__asm__(".symbol_resolver _pa_thread_make_realtime");
#if defined(__arm64__)
	return __elf_lazy_pa_thread_make_realtime;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_thread_make_realtime");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_accept = { 0, "pa_threaded_mainloop_accept" };
extern void __elf_lazy_pa_threaded_mainloop_accept(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_accept\n___elf_lazy_pa_threaded_mainloop_accept:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_accept@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_accept@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_accept = { 0, "pa_threaded_mainloop_accept" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_accept\n_pa_threaded_mainloop_accept:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_accept$pb\nLpa_threaded_mainloop_accept$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_accept-Lpa_threaded_mainloop_accept$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_accept-Lpa_threaded_mainloop_accept$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_accept() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_accept");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_accept;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_accept");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_free = { 0, "pa_threaded_mainloop_free" };
extern void __elf_lazy_pa_threaded_mainloop_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_free\n___elf_lazy_pa_threaded_mainloop_free:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_free = { 0, "pa_threaded_mainloop_free" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_free\n_pa_threaded_mainloop_free:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_free$pb\nLpa_threaded_mainloop_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_free-Lpa_threaded_mainloop_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_free-Lpa_threaded_mainloop_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_free() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_free");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_get_api = { 0, "pa_threaded_mainloop_get_api" };
extern void __elf_lazy_pa_threaded_mainloop_get_api(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_get_api\n___elf_lazy_pa_threaded_mainloop_get_api:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_get_api@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_get_api@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_get_api = { 0, "pa_threaded_mainloop_get_api" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_get_api\n_pa_threaded_mainloop_get_api:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_get_api$pb\nLpa_threaded_mainloop_get_api$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_get_api-Lpa_threaded_mainloop_get_api$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_get_api-Lpa_threaded_mainloop_get_api$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_get_api() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_get_api");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_get_api;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_get_api");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_get_retval = { 0, "pa_threaded_mainloop_get_retval" };
extern void __elf_lazy_pa_threaded_mainloop_get_retval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_get_retval\n___elf_lazy_pa_threaded_mainloop_get_retval:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_get_retval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_get_retval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_get_retval = { 0, "pa_threaded_mainloop_get_retval" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_get_retval\n_pa_threaded_mainloop_get_retval:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_get_retval$pb\nLpa_threaded_mainloop_get_retval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_get_retval-Lpa_threaded_mainloop_get_retval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_get_retval-Lpa_threaded_mainloop_get_retval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_get_retval() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_get_retval");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_get_retval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_get_retval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_in_thread = { 0, "pa_threaded_mainloop_in_thread" };
extern void __elf_lazy_pa_threaded_mainloop_in_thread(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_in_thread\n___elf_lazy_pa_threaded_mainloop_in_thread:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_in_thread@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_in_thread@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_in_thread = { 0, "pa_threaded_mainloop_in_thread" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_in_thread\n_pa_threaded_mainloop_in_thread:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_in_thread$pb\nLpa_threaded_mainloop_in_thread$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_in_thread-Lpa_threaded_mainloop_in_thread$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_in_thread-Lpa_threaded_mainloop_in_thread$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_in_thread() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_in_thread");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_in_thread;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_in_thread");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_lock = { 0, "pa_threaded_mainloop_lock" };
extern void __elf_lazy_pa_threaded_mainloop_lock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_lock\n___elf_lazy_pa_threaded_mainloop_lock:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_lock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_lock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_lock = { 0, "pa_threaded_mainloop_lock" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_lock\n_pa_threaded_mainloop_lock:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_lock$pb\nLpa_threaded_mainloop_lock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_lock-Lpa_threaded_mainloop_lock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_lock-Lpa_threaded_mainloop_lock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_lock() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_lock");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_lock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_lock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_new = { 0, "pa_threaded_mainloop_new" };
extern void __elf_lazy_pa_threaded_mainloop_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_new\n___elf_lazy_pa_threaded_mainloop_new:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_new = { 0, "pa_threaded_mainloop_new" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_new\n_pa_threaded_mainloop_new:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_new$pb\nLpa_threaded_mainloop_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_new-Lpa_threaded_mainloop_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_new-Lpa_threaded_mainloop_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_new() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_new");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_once_unlocked = { 0, "pa_threaded_mainloop_once_unlocked" };
extern void __elf_lazy_pa_threaded_mainloop_once_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_once_unlocked\n___elf_lazy_pa_threaded_mainloop_once_unlocked:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_once_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_once_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_once_unlocked = { 0, "pa_threaded_mainloop_once_unlocked" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_once_unlocked\n_pa_threaded_mainloop_once_unlocked:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_once_unlocked$pb\nLpa_threaded_mainloop_once_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_once_unlocked-Lpa_threaded_mainloop_once_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_once_unlocked-Lpa_threaded_mainloop_once_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_once_unlocked() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_once_unlocked");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_once_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_once_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_set_name = { 0, "pa_threaded_mainloop_set_name" };
extern void __elf_lazy_pa_threaded_mainloop_set_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_set_name\n___elf_lazy_pa_threaded_mainloop_set_name:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_set_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_set_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_set_name = { 0, "pa_threaded_mainloop_set_name" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_set_name\n_pa_threaded_mainloop_set_name:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_set_name$pb\nLpa_threaded_mainloop_set_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_set_name-Lpa_threaded_mainloop_set_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_set_name-Lpa_threaded_mainloop_set_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_set_name() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_set_name");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_set_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_set_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_signal = { 0, "pa_threaded_mainloop_signal" };
extern void __elf_lazy_pa_threaded_mainloop_signal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_signal\n___elf_lazy_pa_threaded_mainloop_signal:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_signal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_signal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_signal = { 0, "pa_threaded_mainloop_signal" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_signal\n_pa_threaded_mainloop_signal:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_signal$pb\nLpa_threaded_mainloop_signal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_signal-Lpa_threaded_mainloop_signal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_signal-Lpa_threaded_mainloop_signal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_signal() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_signal");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_signal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_signal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_start = { 0, "pa_threaded_mainloop_start" };
extern void __elf_lazy_pa_threaded_mainloop_start(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_start\n___elf_lazy_pa_threaded_mainloop_start:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_start@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_start@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_start = { 0, "pa_threaded_mainloop_start" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_start\n_pa_threaded_mainloop_start:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_start$pb\nLpa_threaded_mainloop_start$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_start-Lpa_threaded_mainloop_start$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_start-Lpa_threaded_mainloop_start$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_start() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_start");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_start;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_start");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_stop = { 0, "pa_threaded_mainloop_stop" };
extern void __elf_lazy_pa_threaded_mainloop_stop(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_stop\n___elf_lazy_pa_threaded_mainloop_stop:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_stop@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_stop@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_stop = { 0, "pa_threaded_mainloop_stop" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_stop\n_pa_threaded_mainloop_stop:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_stop$pb\nLpa_threaded_mainloop_stop$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_stop-Lpa_threaded_mainloop_stop$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_stop-Lpa_threaded_mainloop_stop$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_stop() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_stop");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_stop;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_stop");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_unlock = { 0, "pa_threaded_mainloop_unlock" };
extern void __elf_lazy_pa_threaded_mainloop_unlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_unlock\n___elf_lazy_pa_threaded_mainloop_unlock:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_unlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_unlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_unlock = { 0, "pa_threaded_mainloop_unlock" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_unlock\n_pa_threaded_mainloop_unlock:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_unlock$pb\nLpa_threaded_mainloop_unlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_unlock-Lpa_threaded_mainloop_unlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_unlock-Lpa_threaded_mainloop_unlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_unlock() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_unlock");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_unlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_unlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_wait = { 0, "pa_threaded_mainloop_wait" };
extern void __elf_lazy_pa_threaded_mainloop_wait(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_threaded_mainloop_wait\n___elf_lazy_pa_threaded_mainloop_wait:\n\tadrp x16, ___elf_lazy_symbol_pa_threaded_mainloop_wait@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_threaded_mainloop_wait@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_threaded_mainloop_wait = { 0, "pa_threaded_mainloop_wait" };
__asm__(".text\n.align 2\n.globl _pa_threaded_mainloop_wait\n_pa_threaded_mainloop_wait:\n\tmflr r0\n\tbcl 20, 31, Lpa_threaded_mainloop_wait$pb\nLpa_threaded_mainloop_wait$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_threaded_mainloop_wait-Lpa_threaded_mainloop_wait$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_threaded_mainloop_wait-Lpa_threaded_mainloop_wait$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_threaded_mainloop_wait() {
	__asm__(".symbol_resolver _pa_threaded_mainloop_wait");
#if defined(__arm64__)
	return __elf_lazy_pa_threaded_mainloop_wait;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_threaded_mainloop_wait");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_add = { 0, "pa_timeval_add" };
extern void __elf_lazy_pa_timeval_add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_add\n___elf_lazy_pa_timeval_add:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_add = { 0, "pa_timeval_add" };
__asm__(".text\n.align 2\n.globl _pa_timeval_add\n_pa_timeval_add:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_add$pb\nLpa_timeval_add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_add-Lpa_timeval_add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_add-Lpa_timeval_add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_add() {
	__asm__(".symbol_resolver _pa_timeval_add");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_age = { 0, "pa_timeval_age" };
extern void __elf_lazy_pa_timeval_age(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_age\n___elf_lazy_pa_timeval_age:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_age@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_age@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_age = { 0, "pa_timeval_age" };
__asm__(".text\n.align 2\n.globl _pa_timeval_age\n_pa_timeval_age:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_age$pb\nLpa_timeval_age$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_age-Lpa_timeval_age$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_age-Lpa_timeval_age$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_age() {
	__asm__(".symbol_resolver _pa_timeval_age");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_age;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_age");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_cmp = { 0, "pa_timeval_cmp" };
extern void __elf_lazy_pa_timeval_cmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_cmp\n___elf_lazy_pa_timeval_cmp:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_cmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_cmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_cmp = { 0, "pa_timeval_cmp" };
__asm__(".text\n.align 2\n.globl _pa_timeval_cmp\n_pa_timeval_cmp:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_cmp$pb\nLpa_timeval_cmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_cmp-Lpa_timeval_cmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_cmp-Lpa_timeval_cmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_cmp() {
	__asm__(".symbol_resolver _pa_timeval_cmp");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_cmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_cmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_diff = { 0, "pa_timeval_diff" };
extern void __elf_lazy_pa_timeval_diff(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_diff\n___elf_lazy_pa_timeval_diff:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_diff@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_diff@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_diff = { 0, "pa_timeval_diff" };
__asm__(".text\n.align 2\n.globl _pa_timeval_diff\n_pa_timeval_diff:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_diff$pb\nLpa_timeval_diff$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_diff-Lpa_timeval_diff$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_diff-Lpa_timeval_diff$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_diff() {
	__asm__(".symbol_resolver _pa_timeval_diff");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_diff;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_diff");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_load = { 0, "pa_timeval_load" };
extern void __elf_lazy_pa_timeval_load(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_load\n___elf_lazy_pa_timeval_load:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_load@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_load@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_load = { 0, "pa_timeval_load" };
__asm__(".text\n.align 2\n.globl _pa_timeval_load\n_pa_timeval_load:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_load$pb\nLpa_timeval_load$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_load-Lpa_timeval_load$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_load-Lpa_timeval_load$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_load() {
	__asm__(".symbol_resolver _pa_timeval_load");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_load;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_load");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_store = { 0, "pa_timeval_store" };
extern void __elf_lazy_pa_timeval_store(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_store\n___elf_lazy_pa_timeval_store:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_store@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_store@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_store = { 0, "pa_timeval_store" };
__asm__(".text\n.align 2\n.globl _pa_timeval_store\n_pa_timeval_store:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_store$pb\nLpa_timeval_store$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_store-Lpa_timeval_store$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_store-Lpa_timeval_store$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_store() {
	__asm__(".symbol_resolver _pa_timeval_store");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_store;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_store");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_sub = { 0, "pa_timeval_sub" };
extern void __elf_lazy_pa_timeval_sub(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_timeval_sub\n___elf_lazy_pa_timeval_sub:\n\tadrp x16, ___elf_lazy_symbol_pa_timeval_sub@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_timeval_sub@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_timeval_sub = { 0, "pa_timeval_sub" };
__asm__(".text\n.align 2\n.globl _pa_timeval_sub\n_pa_timeval_sub:\n\tmflr r0\n\tbcl 20, 31, Lpa_timeval_sub$pb\nLpa_timeval_sub$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_timeval_sub-Lpa_timeval_sub$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_timeval_sub-Lpa_timeval_sub$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_timeval_sub() {
	__asm__(".symbol_resolver _pa_timeval_sub");
#if defined(__arm64__)
	return __elf_lazy_pa_timeval_sub;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_timeval_sub");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_usec_to_bytes = { 0, "pa_usec_to_bytes" };
extern void __elf_lazy_pa_usec_to_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_usec_to_bytes\n___elf_lazy_pa_usec_to_bytes:\n\tadrp x16, ___elf_lazy_symbol_pa_usec_to_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_usec_to_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_usec_to_bytes = { 0, "pa_usec_to_bytes" };
__asm__(".text\n.align 2\n.globl _pa_usec_to_bytes\n_pa_usec_to_bytes:\n\tmflr r0\n\tbcl 20, 31, Lpa_usec_to_bytes$pb\nLpa_usec_to_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_usec_to_bytes-Lpa_usec_to_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_usec_to_bytes-Lpa_usec_to_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_usec_to_bytes() {
	__asm__(".symbol_resolver _pa_usec_to_bytes");
#if defined(__arm64__)
	return __elf_lazy_pa_usec_to_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_usec_to_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_filter = { 0, "pa_utf8_filter" };
extern void __elf_lazy_pa_utf8_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_utf8_filter\n___elf_lazy_pa_utf8_filter:\n\tadrp x16, ___elf_lazy_symbol_pa_utf8_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_utf8_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_filter = { 0, "pa_utf8_filter" };
__asm__(".text\n.align 2\n.globl _pa_utf8_filter\n_pa_utf8_filter:\n\tmflr r0\n\tbcl 20, 31, Lpa_utf8_filter$pb\nLpa_utf8_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_utf8_filter-Lpa_utf8_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_utf8_filter-Lpa_utf8_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_utf8_filter() {
	__asm__(".symbol_resolver _pa_utf8_filter");
#if defined(__arm64__)
	return __elf_lazy_pa_utf8_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_utf8_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_to_locale = { 0, "pa_utf8_to_locale" };
extern void __elf_lazy_pa_utf8_to_locale(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_utf8_to_locale\n___elf_lazy_pa_utf8_to_locale:\n\tadrp x16, ___elf_lazy_symbol_pa_utf8_to_locale@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_utf8_to_locale@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_to_locale = { 0, "pa_utf8_to_locale" };
__asm__(".text\n.align 2\n.globl _pa_utf8_to_locale\n_pa_utf8_to_locale:\n\tmflr r0\n\tbcl 20, 31, Lpa_utf8_to_locale$pb\nLpa_utf8_to_locale$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_utf8_to_locale-Lpa_utf8_to_locale$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_utf8_to_locale-Lpa_utf8_to_locale$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_utf8_to_locale() {
	__asm__(".symbol_resolver _pa_utf8_to_locale");
#if defined(__arm64__)
	return __elf_lazy_pa_utf8_to_locale;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_utf8_to_locale");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_valid = { 0, "pa_utf8_valid" };
extern void __elf_lazy_pa_utf8_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_utf8_valid\n___elf_lazy_pa_utf8_valid:\n\tadrp x16, ___elf_lazy_symbol_pa_utf8_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_utf8_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_utf8_valid = { 0, "pa_utf8_valid" };
__asm__(".text\n.align 2\n.globl _pa_utf8_valid\n_pa_utf8_valid:\n\tmflr r0\n\tbcl 20, 31, Lpa_utf8_valid$pb\nLpa_utf8_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_utf8_valid-Lpa_utf8_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_utf8_valid-Lpa_utf8_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_utf8_valid() {
	__asm__(".symbol_resolver _pa_utf8_valid");
#if defined(__arm64__)
	return __elf_lazy_pa_utf8_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_utf8_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_volume_snprint = { 0, "pa_volume_snprint" };
extern void __elf_lazy_pa_volume_snprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_volume_snprint\n___elf_lazy_pa_volume_snprint:\n\tadrp x16, ___elf_lazy_symbol_pa_volume_snprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_volume_snprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_volume_snprint = { 0, "pa_volume_snprint" };
__asm__(".text\n.align 2\n.globl _pa_volume_snprint\n_pa_volume_snprint:\n\tmflr r0\n\tbcl 20, 31, Lpa_volume_snprint$pb\nLpa_volume_snprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_volume_snprint-Lpa_volume_snprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_volume_snprint-Lpa_volume_snprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_volume_snprint() {
	__asm__(".symbol_resolver _pa_volume_snprint");
#if defined(__arm64__)
	return __elf_lazy_pa_volume_snprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_volume_snprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_volume_snprint_verbose = { 0, "pa_volume_snprint_verbose" };
extern void __elf_lazy_pa_volume_snprint_verbose(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_volume_snprint_verbose\n___elf_lazy_pa_volume_snprint_verbose:\n\tadrp x16, ___elf_lazy_symbol_pa_volume_snprint_verbose@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_volume_snprint_verbose@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_volume_snprint_verbose = { 0, "pa_volume_snprint_verbose" };
__asm__(".text\n.align 2\n.globl _pa_volume_snprint_verbose\n_pa_volume_snprint_verbose:\n\tmflr r0\n\tbcl 20, 31, Lpa_volume_snprint_verbose$pb\nLpa_volume_snprint_verbose$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_volume_snprint_verbose-Lpa_volume_snprint_verbose$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_volume_snprint_verbose-Lpa_volume_snprint_verbose$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_volume_snprint_verbose() {
	__asm__(".symbol_resolver _pa_volume_snprint_verbose");
#if defined(__arm64__)
	return __elf_lazy_pa_volume_snprint_verbose;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_volume_snprint_verbose");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xfree = { 0, "pa_xfree" };
extern void __elf_lazy_pa_xfree(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xfree\n___elf_lazy_pa_xfree:\n\tadrp x16, ___elf_lazy_symbol_pa_xfree@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xfree@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xfree = { 0, "pa_xfree" };
__asm__(".text\n.align 2\n.globl _pa_xfree\n_pa_xfree:\n\tmflr r0\n\tbcl 20, 31, Lpa_xfree$pb\nLpa_xfree$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xfree-Lpa_xfree$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xfree-Lpa_xfree$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xfree() {
	__asm__(".symbol_resolver _pa_xfree");
#if defined(__arm64__)
	return __elf_lazy_pa_xfree;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xfree");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmalloc = { 0, "pa_xmalloc" };
extern void __elf_lazy_pa_xmalloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xmalloc\n___elf_lazy_pa_xmalloc:\n\tadrp x16, ___elf_lazy_symbol_pa_xmalloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xmalloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmalloc = { 0, "pa_xmalloc" };
__asm__(".text\n.align 2\n.globl _pa_xmalloc\n_pa_xmalloc:\n\tmflr r0\n\tbcl 20, 31, Lpa_xmalloc$pb\nLpa_xmalloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xmalloc-Lpa_xmalloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xmalloc-Lpa_xmalloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xmalloc() {
	__asm__(".symbol_resolver _pa_xmalloc");
#if defined(__arm64__)
	return __elf_lazy_pa_xmalloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xmalloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmalloc0 = { 0, "pa_xmalloc0" };
extern void __elf_lazy_pa_xmalloc0(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xmalloc0\n___elf_lazy_pa_xmalloc0:\n\tadrp x16, ___elf_lazy_symbol_pa_xmalloc0@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xmalloc0@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmalloc0 = { 0, "pa_xmalloc0" };
__asm__(".text\n.align 2\n.globl _pa_xmalloc0\n_pa_xmalloc0:\n\tmflr r0\n\tbcl 20, 31, Lpa_xmalloc0$pb\nLpa_xmalloc0$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xmalloc0-Lpa_xmalloc0$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xmalloc0-Lpa_xmalloc0$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xmalloc0() {
	__asm__(".symbol_resolver _pa_xmalloc0");
#if defined(__arm64__)
	return __elf_lazy_pa_xmalloc0;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xmalloc0");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmemdup = { 0, "pa_xmemdup" };
extern void __elf_lazy_pa_xmemdup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xmemdup\n___elf_lazy_pa_xmemdup:\n\tadrp x16, ___elf_lazy_symbol_pa_xmemdup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xmemdup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xmemdup = { 0, "pa_xmemdup" };
__asm__(".text\n.align 2\n.globl _pa_xmemdup\n_pa_xmemdup:\n\tmflr r0\n\tbcl 20, 31, Lpa_xmemdup$pb\nLpa_xmemdup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xmemdup-Lpa_xmemdup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xmemdup-Lpa_xmemdup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xmemdup() {
	__asm__(".symbol_resolver _pa_xmemdup");
#if defined(__arm64__)
	return __elf_lazy_pa_xmemdup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xmemdup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xrealloc = { 0, "pa_xrealloc" };
extern void __elf_lazy_pa_xrealloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xrealloc\n___elf_lazy_pa_xrealloc:\n\tadrp x16, ___elf_lazy_symbol_pa_xrealloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xrealloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xrealloc = { 0, "pa_xrealloc" };
__asm__(".text\n.align 2\n.globl _pa_xrealloc\n_pa_xrealloc:\n\tmflr r0\n\tbcl 20, 31, Lpa_xrealloc$pb\nLpa_xrealloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xrealloc-Lpa_xrealloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xrealloc-Lpa_xrealloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xrealloc() {
	__asm__(".symbol_resolver _pa_xrealloc");
#if defined(__arm64__)
	return __elf_lazy_pa_xrealloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xrealloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xstrdup = { 0, "pa_xstrdup" };
extern void __elf_lazy_pa_xstrdup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xstrdup\n___elf_lazy_pa_xstrdup:\n\tadrp x16, ___elf_lazy_symbol_pa_xstrdup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xstrdup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xstrdup = { 0, "pa_xstrdup" };
__asm__(".text\n.align 2\n.globl _pa_xstrdup\n_pa_xstrdup:\n\tmflr r0\n\tbcl 20, 31, Lpa_xstrdup$pb\nLpa_xstrdup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xstrdup-Lpa_xstrdup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xstrdup-Lpa_xstrdup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xstrdup() {
	__asm__(".symbol_resolver _pa_xstrdup");
#if defined(__arm64__)
	return __elf_lazy_pa_xstrdup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xstrdup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xstrndup = { 0, "pa_xstrndup" };
extern void __elf_lazy_pa_xstrndup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_pa_xstrndup\n___elf_lazy_pa_xstrndup:\n\tadrp x16, ___elf_lazy_symbol_pa_xstrndup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_pa_xstrndup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_pa_xstrndup = { 0, "pa_xstrndup" };
__asm__(".text\n.align 2\n.globl _pa_xstrndup\n_pa_xstrndup:\n\tmflr r0\n\tbcl 20, 31, Lpa_xstrndup$pb\nLpa_xstrndup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_pa_xstrndup-Lpa_xstrndup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_pa_xstrndup-Lpa_xstrndup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* pa_xstrndup() {
	__asm__(".symbol_resolver _pa_xstrndup");
#if defined(__arm64__)
	return __elf_lazy_pa_xstrndup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "pa_xstrndup");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libpulse.so.0\"");
