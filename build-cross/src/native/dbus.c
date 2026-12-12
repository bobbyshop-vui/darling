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

__attribute__((visibility("default"))) int darling_dbus_available(void) {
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
struct lazy_symbol __elf_lazy_symbol__dbus_abort = { 0, "_dbus_abort" };
extern void __elf_lazy__dbus_abort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_abort\n___elf_lazy__dbus_abort:\n\tadrp x16, ___elf_lazy_symbol__dbus_abort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_abort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_abort = { 0, "_dbus_abort" };
__asm__(".text\n.align 2\n.globl __dbus_abort\n__dbus_abort:\n\tmflr r0\n\tbcl 20, 31, L_dbus_abort$pb\nL_dbus_abort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_abort-L_dbus_abort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_abort-L_dbus_abort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_abort() {
	__asm__(".symbol_resolver __dbus_abort");
#if defined(__arm64__)
	return __elf_lazy__dbus_abort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_abort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_address_append_escaped = { 0, "_dbus_address_append_escaped" };
extern void __elf_lazy__dbus_address_append_escaped(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_address_append_escaped\n___elf_lazy__dbus_address_append_escaped:\n\tadrp x16, ___elf_lazy_symbol__dbus_address_append_escaped@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_address_append_escaped@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_address_append_escaped = { 0, "_dbus_address_append_escaped" };
__asm__(".text\n.align 2\n.globl __dbus_address_append_escaped\n__dbus_address_append_escaped:\n\tmflr r0\n\tbcl 20, 31, L_dbus_address_append_escaped$pb\nL_dbus_address_append_escaped$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_address_append_escaped-L_dbus_address_append_escaped$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_address_append_escaped-L_dbus_address_append_escaped$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_address_append_escaped() {
	__asm__(".symbol_resolver __dbus_address_append_escaped");
#if defined(__arm64__)
	return __elf_lazy__dbus_address_append_escaped;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_address_append_escaped");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_append_user_from_current_process = { 0, "_dbus_append_user_from_current_process" };
extern void __elf_lazy__dbus_append_user_from_current_process(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_append_user_from_current_process\n___elf_lazy__dbus_append_user_from_current_process:\n\tadrp x16, ___elf_lazy_symbol__dbus_append_user_from_current_process@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_append_user_from_current_process@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_append_user_from_current_process = { 0, "_dbus_append_user_from_current_process" };
__asm__(".text\n.align 2\n.globl __dbus_append_user_from_current_process\n__dbus_append_user_from_current_process:\n\tmflr r0\n\tbcl 20, 31, L_dbus_append_user_from_current_process$pb\nL_dbus_append_user_from_current_process$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_append_user_from_current_process-L_dbus_append_user_from_current_process$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_append_user_from_current_process-L_dbus_append_user_from_current_process$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_append_user_from_current_process() {
	__asm__(".symbol_resolver __dbus_append_user_from_current_process");
#if defined(__arm64__)
	return __elf_lazy__dbus_append_user_from_current_process;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_append_user_from_current_process");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_dec = { 0, "_dbus_atomic_dec" };
extern void __elf_lazy__dbus_atomic_dec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_atomic_dec\n___elf_lazy__dbus_atomic_dec:\n\tadrp x16, ___elf_lazy_symbol__dbus_atomic_dec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_atomic_dec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_dec = { 0, "_dbus_atomic_dec" };
__asm__(".text\n.align 2\n.globl __dbus_atomic_dec\n__dbus_atomic_dec:\n\tmflr r0\n\tbcl 20, 31, L_dbus_atomic_dec$pb\nL_dbus_atomic_dec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_atomic_dec-L_dbus_atomic_dec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_atomic_dec-L_dbus_atomic_dec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_atomic_dec() {
	__asm__(".symbol_resolver __dbus_atomic_dec");
#if defined(__arm64__)
	return __elf_lazy__dbus_atomic_dec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_atomic_dec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_get = { 0, "_dbus_atomic_get" };
extern void __elf_lazy__dbus_atomic_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_atomic_get\n___elf_lazy__dbus_atomic_get:\n\tadrp x16, ___elf_lazy_symbol__dbus_atomic_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_atomic_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_get = { 0, "_dbus_atomic_get" };
__asm__(".text\n.align 2\n.globl __dbus_atomic_get\n__dbus_atomic_get:\n\tmflr r0\n\tbcl 20, 31, L_dbus_atomic_get$pb\nL_dbus_atomic_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_atomic_get-L_dbus_atomic_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_atomic_get-L_dbus_atomic_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_atomic_get() {
	__asm__(".symbol_resolver __dbus_atomic_get");
#if defined(__arm64__)
	return __elf_lazy__dbus_atomic_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_atomic_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_inc = { 0, "_dbus_atomic_inc" };
extern void __elf_lazy__dbus_atomic_inc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_atomic_inc\n___elf_lazy__dbus_atomic_inc:\n\tadrp x16, ___elf_lazy_symbol__dbus_atomic_inc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_atomic_inc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_inc = { 0, "_dbus_atomic_inc" };
__asm__(".text\n.align 2\n.globl __dbus_atomic_inc\n__dbus_atomic_inc:\n\tmflr r0\n\tbcl 20, 31, L_dbus_atomic_inc$pb\nL_dbus_atomic_inc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_atomic_inc-L_dbus_atomic_inc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_atomic_inc-L_dbus_atomic_inc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_atomic_inc() {
	__asm__(".symbol_resolver __dbus_atomic_inc");
#if defined(__arm64__)
	return __elf_lazy__dbus_atomic_inc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_atomic_inc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_set_nonzero = { 0, "_dbus_atomic_set_nonzero" };
extern void __elf_lazy__dbus_atomic_set_nonzero(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_atomic_set_nonzero\n___elf_lazy__dbus_atomic_set_nonzero:\n\tadrp x16, ___elf_lazy_symbol__dbus_atomic_set_nonzero@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_atomic_set_nonzero@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_set_nonzero = { 0, "_dbus_atomic_set_nonzero" };
__asm__(".text\n.align 2\n.globl __dbus_atomic_set_nonzero\n__dbus_atomic_set_nonzero:\n\tmflr r0\n\tbcl 20, 31, L_dbus_atomic_set_nonzero$pb\nL_dbus_atomic_set_nonzero$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_atomic_set_nonzero-L_dbus_atomic_set_nonzero$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_atomic_set_nonzero-L_dbus_atomic_set_nonzero$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_atomic_set_nonzero() {
	__asm__(".symbol_resolver __dbus_atomic_set_nonzero");
#if defined(__arm64__)
	return __elf_lazy__dbus_atomic_set_nonzero;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_atomic_set_nonzero");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_set_zero = { 0, "_dbus_atomic_set_zero" };
extern void __elf_lazy__dbus_atomic_set_zero(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_atomic_set_zero\n___elf_lazy__dbus_atomic_set_zero:\n\tadrp x16, ___elf_lazy_symbol__dbus_atomic_set_zero@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_atomic_set_zero@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_atomic_set_zero = { 0, "_dbus_atomic_set_zero" };
__asm__(".text\n.align 2\n.globl __dbus_atomic_set_zero\n__dbus_atomic_set_zero:\n\tmflr r0\n\tbcl 20, 31, L_dbus_atomic_set_zero$pb\nL_dbus_atomic_set_zero$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_atomic_set_zero-L_dbus_atomic_set_zero$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_atomic_set_zero-L_dbus_atomic_set_zero$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_atomic_set_zero() {
	__asm__(".symbol_resolver __dbus_atomic_set_zero");
#if defined(__arm64__)
	return __elf_lazy__dbus_atomic_set_zero;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_atomic_set_zero");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_bytes_sent = { 0, "_dbus_auth_bytes_sent" };
extern void __elf_lazy__dbus_auth_bytes_sent(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_bytes_sent\n___elf_lazy__dbus_auth_bytes_sent:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_bytes_sent@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_bytes_sent@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_bytes_sent = { 0, "_dbus_auth_bytes_sent" };
__asm__(".text\n.align 2\n.globl __dbus_auth_bytes_sent\n__dbus_auth_bytes_sent:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_bytes_sent$pb\nL_dbus_auth_bytes_sent$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_bytes_sent-L_dbus_auth_bytes_sent$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_bytes_sent-L_dbus_auth_bytes_sent$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_bytes_sent() {
	__asm__(".symbol_resolver __dbus_auth_bytes_sent");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_bytes_sent;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_bytes_sent");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_client_new = { 0, "_dbus_auth_client_new" };
extern void __elf_lazy__dbus_auth_client_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_client_new\n___elf_lazy__dbus_auth_client_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_client_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_client_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_client_new = { 0, "_dbus_auth_client_new" };
__asm__(".text\n.align 2\n.globl __dbus_auth_client_new\n__dbus_auth_client_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_client_new$pb\nL_dbus_auth_client_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_client_new-L_dbus_auth_client_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_client_new-L_dbus_auth_client_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_client_new() {
	__asm__(".symbol_resolver __dbus_auth_client_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_client_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_client_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_delete_unused_bytes = { 0, "_dbus_auth_delete_unused_bytes" };
extern void __elf_lazy__dbus_auth_delete_unused_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_delete_unused_bytes\n___elf_lazy__dbus_auth_delete_unused_bytes:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_delete_unused_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_delete_unused_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_delete_unused_bytes = { 0, "_dbus_auth_delete_unused_bytes" };
__asm__(".text\n.align 2\n.globl __dbus_auth_delete_unused_bytes\n__dbus_auth_delete_unused_bytes:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_delete_unused_bytes$pb\nL_dbus_auth_delete_unused_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_delete_unused_bytes-L_dbus_auth_delete_unused_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_delete_unused_bytes-L_dbus_auth_delete_unused_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_delete_unused_bytes() {
	__asm__(".symbol_resolver __dbus_auth_delete_unused_bytes");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_delete_unused_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_delete_unused_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_do_work = { 0, "_dbus_auth_do_work" };
extern void __elf_lazy__dbus_auth_do_work(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_do_work\n___elf_lazy__dbus_auth_do_work:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_do_work@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_do_work@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_do_work = { 0, "_dbus_auth_do_work" };
__asm__(".text\n.align 2\n.globl __dbus_auth_do_work\n__dbus_auth_do_work:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_do_work$pb\nL_dbus_auth_do_work$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_do_work-L_dbus_auth_do_work$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_do_work-L_dbus_auth_do_work$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_do_work() {
	__asm__(".symbol_resolver __dbus_auth_do_work");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_do_work;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_do_work");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_dump_supported_mechanisms = { 0, "_dbus_auth_dump_supported_mechanisms" };
extern void __elf_lazy__dbus_auth_dump_supported_mechanisms(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_dump_supported_mechanisms\n___elf_lazy__dbus_auth_dump_supported_mechanisms:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_dump_supported_mechanisms@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_dump_supported_mechanisms@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_dump_supported_mechanisms = { 0, "_dbus_auth_dump_supported_mechanisms" };
__asm__(".text\n.align 2\n.globl __dbus_auth_dump_supported_mechanisms\n__dbus_auth_dump_supported_mechanisms:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_dump_supported_mechanisms$pb\nL_dbus_auth_dump_supported_mechanisms$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_dump_supported_mechanisms-L_dbus_auth_dump_supported_mechanisms$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_dump_supported_mechanisms-L_dbus_auth_dump_supported_mechanisms$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_dump_supported_mechanisms() {
	__asm__(".symbol_resolver __dbus_auth_dump_supported_mechanisms");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_dump_supported_mechanisms;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_dump_supported_mechanisms");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_buffer = { 0, "_dbus_auth_get_buffer" };
extern void __elf_lazy__dbus_auth_get_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_get_buffer\n___elf_lazy__dbus_auth_get_buffer:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_get_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_get_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_buffer = { 0, "_dbus_auth_get_buffer" };
__asm__(".text\n.align 2\n.globl __dbus_auth_get_buffer\n__dbus_auth_get_buffer:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_get_buffer$pb\nL_dbus_auth_get_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_get_buffer-L_dbus_auth_get_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_get_buffer-L_dbus_auth_get_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_get_buffer() {
	__asm__(".symbol_resolver __dbus_auth_get_buffer");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_get_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_get_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_bytes_to_send = { 0, "_dbus_auth_get_bytes_to_send" };
extern void __elf_lazy__dbus_auth_get_bytes_to_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_get_bytes_to_send\n___elf_lazy__dbus_auth_get_bytes_to_send:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_get_bytes_to_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_get_bytes_to_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_bytes_to_send = { 0, "_dbus_auth_get_bytes_to_send" };
__asm__(".text\n.align 2\n.globl __dbus_auth_get_bytes_to_send\n__dbus_auth_get_bytes_to_send:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_get_bytes_to_send$pb\nL_dbus_auth_get_bytes_to_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_get_bytes_to_send-L_dbus_auth_get_bytes_to_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_get_bytes_to_send-L_dbus_auth_get_bytes_to_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_get_bytes_to_send() {
	__asm__(".symbol_resolver __dbus_auth_get_bytes_to_send");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_get_bytes_to_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_get_bytes_to_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_identity = { 0, "_dbus_auth_get_identity" };
extern void __elf_lazy__dbus_auth_get_identity(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_get_identity\n___elf_lazy__dbus_auth_get_identity:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_get_identity@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_get_identity@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_identity = { 0, "_dbus_auth_get_identity" };
__asm__(".text\n.align 2\n.globl __dbus_auth_get_identity\n__dbus_auth_get_identity:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_get_identity$pb\nL_dbus_auth_get_identity$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_get_identity-L_dbus_auth_get_identity$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_get_identity-L_dbus_auth_get_identity$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_get_identity() {
	__asm__(".symbol_resolver __dbus_auth_get_identity");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_get_identity;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_get_identity");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_unused_bytes = { 0, "_dbus_auth_get_unused_bytes" };
extern void __elf_lazy__dbus_auth_get_unused_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_get_unused_bytes\n___elf_lazy__dbus_auth_get_unused_bytes:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_get_unused_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_get_unused_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_get_unused_bytes = { 0, "_dbus_auth_get_unused_bytes" };
__asm__(".text\n.align 2\n.globl __dbus_auth_get_unused_bytes\n__dbus_auth_get_unused_bytes:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_get_unused_bytes$pb\nL_dbus_auth_get_unused_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_get_unused_bytes-L_dbus_auth_get_unused_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_get_unused_bytes-L_dbus_auth_get_unused_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_get_unused_bytes() {
	__asm__(".symbol_resolver __dbus_auth_get_unused_bytes");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_get_unused_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_get_unused_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_is_supported_mechanism = { 0, "_dbus_auth_is_supported_mechanism" };
extern void __elf_lazy__dbus_auth_is_supported_mechanism(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_is_supported_mechanism\n___elf_lazy__dbus_auth_is_supported_mechanism:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_is_supported_mechanism@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_is_supported_mechanism@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_is_supported_mechanism = { 0, "_dbus_auth_is_supported_mechanism" };
__asm__(".text\n.align 2\n.globl __dbus_auth_is_supported_mechanism\n__dbus_auth_is_supported_mechanism:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_is_supported_mechanism$pb\nL_dbus_auth_is_supported_mechanism$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_is_supported_mechanism-L_dbus_auth_is_supported_mechanism$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_is_supported_mechanism-L_dbus_auth_is_supported_mechanism$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_is_supported_mechanism() {
	__asm__(".symbol_resolver __dbus_auth_is_supported_mechanism");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_is_supported_mechanism;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_is_supported_mechanism");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_ref = { 0, "_dbus_auth_ref" };
extern void __elf_lazy__dbus_auth_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_ref\n___elf_lazy__dbus_auth_ref:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_ref = { 0, "_dbus_auth_ref" };
__asm__(".text\n.align 2\n.globl __dbus_auth_ref\n__dbus_auth_ref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_ref$pb\nL_dbus_auth_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_ref-L_dbus_auth_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_ref-L_dbus_auth_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_ref() {
	__asm__(".symbol_resolver __dbus_auth_ref");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_return_buffer = { 0, "_dbus_auth_return_buffer" };
extern void __elf_lazy__dbus_auth_return_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_return_buffer\n___elf_lazy__dbus_auth_return_buffer:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_return_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_return_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_return_buffer = { 0, "_dbus_auth_return_buffer" };
__asm__(".text\n.align 2\n.globl __dbus_auth_return_buffer\n__dbus_auth_return_buffer:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_return_buffer$pb\nL_dbus_auth_return_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_return_buffer-L_dbus_auth_return_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_return_buffer-L_dbus_auth_return_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_return_buffer() {
	__asm__(".symbol_resolver __dbus_auth_return_buffer");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_return_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_return_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_server_new = { 0, "_dbus_auth_server_new" };
extern void __elf_lazy__dbus_auth_server_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_server_new\n___elf_lazy__dbus_auth_server_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_server_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_server_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_server_new = { 0, "_dbus_auth_server_new" };
__asm__(".text\n.align 2\n.globl __dbus_auth_server_new\n__dbus_auth_server_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_server_new$pb\nL_dbus_auth_server_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_server_new-L_dbus_auth_server_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_server_new-L_dbus_auth_server_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_server_new() {
	__asm__(".symbol_resolver __dbus_auth_server_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_server_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_server_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_context = { 0, "_dbus_auth_set_context" };
extern void __elf_lazy__dbus_auth_set_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_set_context\n___elf_lazy__dbus_auth_set_context:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_set_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_set_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_context = { 0, "_dbus_auth_set_context" };
__asm__(".text\n.align 2\n.globl __dbus_auth_set_context\n__dbus_auth_set_context:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_set_context$pb\nL_dbus_auth_set_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_set_context-L_dbus_auth_set_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_set_context-L_dbus_auth_set_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_set_context() {
	__asm__(".symbol_resolver __dbus_auth_set_context");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_set_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_set_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_credentials = { 0, "_dbus_auth_set_credentials" };
extern void __elf_lazy__dbus_auth_set_credentials(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_set_credentials\n___elf_lazy__dbus_auth_set_credentials:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_set_credentials@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_set_credentials@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_credentials = { 0, "_dbus_auth_set_credentials" };
__asm__(".text\n.align 2\n.globl __dbus_auth_set_credentials\n__dbus_auth_set_credentials:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_set_credentials$pb\nL_dbus_auth_set_credentials$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_set_credentials-L_dbus_auth_set_credentials$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_set_credentials-L_dbus_auth_set_credentials$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_set_credentials() {
	__asm__(".symbol_resolver __dbus_auth_set_credentials");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_set_credentials;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_set_credentials");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_mechanisms = { 0, "_dbus_auth_set_mechanisms" };
extern void __elf_lazy__dbus_auth_set_mechanisms(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_set_mechanisms\n___elf_lazy__dbus_auth_set_mechanisms:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_set_mechanisms@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_set_mechanisms@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_set_mechanisms = { 0, "_dbus_auth_set_mechanisms" };
__asm__(".text\n.align 2\n.globl __dbus_auth_set_mechanisms\n__dbus_auth_set_mechanisms:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_set_mechanisms$pb\nL_dbus_auth_set_mechanisms$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_set_mechanisms-L_dbus_auth_set_mechanisms$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_set_mechanisms-L_dbus_auth_set_mechanisms$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_set_mechanisms() {
	__asm__(".symbol_resolver __dbus_auth_set_mechanisms");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_set_mechanisms;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_set_mechanisms");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_unref = { 0, "_dbus_auth_unref" };
extern void __elf_lazy__dbus_auth_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_auth_unref\n___elf_lazy__dbus_auth_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_auth_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_auth_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_auth_unref = { 0, "_dbus_auth_unref" };
__asm__(".text\n.align 2\n.globl __dbus_auth_unref\n__dbus_auth_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_auth_unref$pb\nL_dbus_auth_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_auth_unref-L_dbus_auth_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_auth_unref-L_dbus_auth_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_auth_unref() {
	__asm__(".symbol_resolver __dbus_auth_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_auth_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_auth_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_clearenv = { 0, "_dbus_clearenv" };
extern void __elf_lazy__dbus_clearenv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_clearenv\n___elf_lazy__dbus_clearenv:\n\tadrp x16, ___elf_lazy_symbol__dbus_clearenv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_clearenv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_clearenv = { 0, "_dbus_clearenv" };
__asm__(".text\n.align 2\n.globl __dbus_clearenv\n__dbus_clearenv:\n\tmflr r0\n\tbcl 20, 31, L_dbus_clearenv$pb\nL_dbus_clearenv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_clearenv-L_dbus_clearenv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_clearenv-L_dbus_clearenv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_clearenv() {
	__asm__(".symbol_resolver __dbus_clearenv");
#if defined(__arm64__)
	return __elf_lazy__dbus_clearenv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_clearenv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close = { 0, "_dbus_close" };
extern void __elf_lazy__dbus_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_close\n___elf_lazy__dbus_close:\n\tadrp x16, ___elf_lazy_symbol__dbus_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close = { 0, "_dbus_close" };
__asm__(".text\n.align 2\n.globl __dbus_close\n__dbus_close:\n\tmflr r0\n\tbcl 20, 31, L_dbus_close$pb\nL_dbus_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_close-L_dbus_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_close-L_dbus_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_close() {
	__asm__(".symbol_resolver __dbus_close");
#if defined(__arm64__)
	return __elf_lazy__dbus_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close_all = { 0, "_dbus_close_all" };
extern void __elf_lazy__dbus_close_all(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_close_all\n___elf_lazy__dbus_close_all:\n\tadrp x16, ___elf_lazy_symbol__dbus_close_all@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_close_all@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close_all = { 0, "_dbus_close_all" };
__asm__(".text\n.align 2\n.globl __dbus_close_all\n__dbus_close_all:\n\tmflr r0\n\tbcl 20, 31, L_dbus_close_all$pb\nL_dbus_close_all$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_close_all-L_dbus_close_all$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_close_all-L_dbus_close_all$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_close_all() {
	__asm__(".symbol_resolver __dbus_close_all");
#if defined(__arm64__)
	return __elf_lazy__dbus_close_all;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_close_all");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close_socket = { 0, "_dbus_close_socket" };
extern void __elf_lazy__dbus_close_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_close_socket\n___elf_lazy__dbus_close_socket:\n\tadrp x16, ___elf_lazy_symbol__dbus_close_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_close_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_close_socket = { 0, "_dbus_close_socket" };
__asm__(".text\n.align 2\n.globl __dbus_close_socket\n__dbus_close_socket:\n\tmflr r0\n\tbcl 20, 31, L_dbus_close_socket$pb\nL_dbus_close_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_close_socket-L_dbus_close_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_close_socket-L_dbus_close_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_close_socket() {
	__asm__(".symbol_resolver __dbus_close_socket");
#if defined(__arm64__)
	return __elf_lazy__dbus_close_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_close_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_concat_dir_and_file = { 0, "_dbus_concat_dir_and_file" };
extern void __elf_lazy__dbus_concat_dir_and_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_concat_dir_and_file\n___elf_lazy__dbus_concat_dir_and_file:\n\tadrp x16, ___elf_lazy_symbol__dbus_concat_dir_and_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_concat_dir_and_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_concat_dir_and_file = { 0, "_dbus_concat_dir_and_file" };
__asm__(".text\n.align 2\n.globl __dbus_concat_dir_and_file\n__dbus_concat_dir_and_file:\n\tmflr r0\n\tbcl 20, 31, L_dbus_concat_dir_and_file$pb\nL_dbus_concat_dir_and_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_concat_dir_and_file-L_dbus_concat_dir_and_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_concat_dir_and_file-L_dbus_concat_dir_and_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_concat_dir_and_file() {
	__asm__(".symbol_resolver __dbus_concat_dir_and_file");
#if defined(__arm64__)
	return __elf_lazy__dbus_concat_dir_and_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_concat_dir_and_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_credentials = { 0, "_dbus_connection_get_credentials" };
extern void __elf_lazy__dbus_connection_get_credentials(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_get_credentials\n___elf_lazy__dbus_connection_get_credentials:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_get_credentials@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_get_credentials@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_credentials = { 0, "_dbus_connection_get_credentials" };
__asm__(".text\n.align 2\n.globl __dbus_connection_get_credentials\n__dbus_connection_get_credentials:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_get_credentials$pb\nL_dbus_connection_get_credentials$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_get_credentials-L_dbus_connection_get_credentials$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_get_credentials-L_dbus_connection_get_credentials$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_get_credentials() {
	__asm__(".symbol_resolver __dbus_connection_get_credentials");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_get_credentials;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_get_credentials");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_linux_security_label = { 0, "_dbus_connection_get_linux_security_label" };
extern void __elf_lazy__dbus_connection_get_linux_security_label(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_get_linux_security_label\n___elf_lazy__dbus_connection_get_linux_security_label:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_get_linux_security_label@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_get_linux_security_label@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_linux_security_label = { 0, "_dbus_connection_get_linux_security_label" };
__asm__(".text\n.align 2\n.globl __dbus_connection_get_linux_security_label\n__dbus_connection_get_linux_security_label:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_get_linux_security_label$pb\nL_dbus_connection_get_linux_security_label$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_get_linux_security_label-L_dbus_connection_get_linux_security_label$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_get_linux_security_label-L_dbus_connection_get_linux_security_label$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_get_linux_security_label() {
	__asm__(".symbol_resolver __dbus_connection_get_linux_security_label");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_get_linux_security_label;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_get_linux_security_label");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_next_client_serial = { 0, "_dbus_connection_get_next_client_serial" };
extern void __elf_lazy__dbus_connection_get_next_client_serial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_get_next_client_serial\n___elf_lazy__dbus_connection_get_next_client_serial:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_get_next_client_serial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_get_next_client_serial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_next_client_serial = { 0, "_dbus_connection_get_next_client_serial" };
__asm__(".text\n.align 2\n.globl __dbus_connection_get_next_client_serial\n__dbus_connection_get_next_client_serial:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_get_next_client_serial$pb\nL_dbus_connection_get_next_client_serial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_get_next_client_serial-L_dbus_connection_get_next_client_serial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_get_next_client_serial-L_dbus_connection_get_next_client_serial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_get_next_client_serial() {
	__asm__(".symbol_resolver __dbus_connection_get_next_client_serial");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_get_next_client_serial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_get_next_client_serial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_pending_fds_count = { 0, "_dbus_connection_get_pending_fds_count" };
extern void __elf_lazy__dbus_connection_get_pending_fds_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_get_pending_fds_count\n___elf_lazy__dbus_connection_get_pending_fds_count:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_get_pending_fds_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_get_pending_fds_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_pending_fds_count = { 0, "_dbus_connection_get_pending_fds_count" };
__asm__(".text\n.align 2\n.globl __dbus_connection_get_pending_fds_count\n__dbus_connection_get_pending_fds_count:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_get_pending_fds_count$pb\nL_dbus_connection_get_pending_fds_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_get_pending_fds_count-L_dbus_connection_get_pending_fds_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_get_pending_fds_count-L_dbus_connection_get_pending_fds_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_get_pending_fds_count() {
	__asm__(".symbol_resolver __dbus_connection_get_pending_fds_count");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_get_pending_fds_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_get_pending_fds_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_stats = { 0, "_dbus_connection_get_stats" };
extern void __elf_lazy__dbus_connection_get_stats(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_get_stats\n___elf_lazy__dbus_connection_get_stats:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_get_stats@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_get_stats@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_get_stats = { 0, "_dbus_connection_get_stats" };
__asm__(".text\n.align 2\n.globl __dbus_connection_get_stats\n__dbus_connection_get_stats:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_get_stats$pb\nL_dbus_connection_get_stats$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_get_stats-L_dbus_connection_get_stats$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_get_stats-L_dbus_connection_get_stats$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_get_stats() {
	__asm__(".symbol_resolver __dbus_connection_get_stats");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_get_stats;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_get_stats");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_lock = { 0, "_dbus_connection_lock" };
extern void __elf_lazy__dbus_connection_lock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_lock\n___elf_lazy__dbus_connection_lock:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_lock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_lock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_lock = { 0, "_dbus_connection_lock" };
__asm__(".text\n.align 2\n.globl __dbus_connection_lock\n__dbus_connection_lock:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_lock$pb\nL_dbus_connection_lock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_lock-L_dbus_connection_lock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_lock-L_dbus_connection_lock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_lock() {
	__asm__(".symbol_resolver __dbus_connection_lock");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_lock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_lock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_ref_unlocked = { 0, "_dbus_connection_ref_unlocked" };
extern void __elf_lazy__dbus_connection_ref_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_ref_unlocked\n___elf_lazy__dbus_connection_ref_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_ref_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_ref_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_ref_unlocked = { 0, "_dbus_connection_ref_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_connection_ref_unlocked\n__dbus_connection_ref_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_ref_unlocked$pb\nL_dbus_connection_ref_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_ref_unlocked-L_dbus_connection_ref_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_ref_unlocked-L_dbus_connection_ref_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_ref_unlocked() {
	__asm__(".symbol_resolver __dbus_connection_ref_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_ref_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_ref_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_set_pending_fds_function = { 0, "_dbus_connection_set_pending_fds_function" };
extern void __elf_lazy__dbus_connection_set_pending_fds_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_set_pending_fds_function\n___elf_lazy__dbus_connection_set_pending_fds_function:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_set_pending_fds_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_set_pending_fds_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_set_pending_fds_function = { 0, "_dbus_connection_set_pending_fds_function" };
__asm__(".text\n.align 2\n.globl __dbus_connection_set_pending_fds_function\n__dbus_connection_set_pending_fds_function:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_set_pending_fds_function$pb\nL_dbus_connection_set_pending_fds_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_set_pending_fds_function-L_dbus_connection_set_pending_fds_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_set_pending_fds_function-L_dbus_connection_set_pending_fds_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_set_pending_fds_function() {
	__asm__(".symbol_resolver __dbus_connection_set_pending_fds_function");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_set_pending_fds_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_set_pending_fds_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_unlock = { 0, "_dbus_connection_unlock" };
extern void __elf_lazy__dbus_connection_unlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_unlock\n___elf_lazy__dbus_connection_unlock:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_unlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_unlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_unlock = { 0, "_dbus_connection_unlock" };
__asm__(".text\n.align 2\n.globl __dbus_connection_unlock\n__dbus_connection_unlock:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_unlock$pb\nL_dbus_connection_unlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_unlock-L_dbus_connection_unlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_unlock-L_dbus_connection_unlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_unlock() {
	__asm__(".symbol_resolver __dbus_connection_unlock");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_unlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_unlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_unref_unlocked = { 0, "_dbus_connection_unref_unlocked" };
extern void __elf_lazy__dbus_connection_unref_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_connection_unref_unlocked\n___elf_lazy__dbus_connection_unref_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_connection_unref_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_connection_unref_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_connection_unref_unlocked = { 0, "_dbus_connection_unref_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_connection_unref_unlocked\n__dbus_connection_unref_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_connection_unref_unlocked$pb\nL_dbus_connection_unref_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_connection_unref_unlocked-L_dbus_connection_unref_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_connection_unref_unlocked-L_dbus_connection_unref_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_connection_unref_unlocked() {
	__asm__(".symbol_resolver __dbus_connection_unref_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_connection_unref_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_connection_unref_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_create_directory = { 0, "_dbus_create_directory" };
extern void __elf_lazy__dbus_create_directory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_create_directory\n___elf_lazy__dbus_create_directory:\n\tadrp x16, ___elf_lazy_symbol__dbus_create_directory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_create_directory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_create_directory = { 0, "_dbus_create_directory" };
__asm__(".text\n.align 2\n.globl __dbus_create_directory\n__dbus_create_directory:\n\tmflr r0\n\tbcl 20, 31, L_dbus_create_directory$pb\nL_dbus_create_directory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_create_directory-L_dbus_create_directory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_create_directory-L_dbus_create_directory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_create_directory() {
	__asm__(".symbol_resolver __dbus_create_directory");
#if defined(__arm64__)
	return __elf_lazy__dbus_create_directory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_create_directory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_create_uuid = { 0, "_dbus_create_uuid" };
extern void __elf_lazy__dbus_create_uuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_create_uuid\n___elf_lazy__dbus_create_uuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_create_uuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_create_uuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_create_uuid = { 0, "_dbus_create_uuid" };
__asm__(".text\n.align 2\n.globl __dbus_create_uuid\n__dbus_create_uuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_create_uuid$pb\nL_dbus_create_uuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_create_uuid-L_dbus_create_uuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_create_uuid-L_dbus_create_uuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_create_uuid() {
	__asm__(".symbol_resolver __dbus_create_uuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_create_uuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_create_uuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_pid = { 0, "_dbus_credentials_add_pid" };
extern void __elf_lazy__dbus_credentials_add_pid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_add_pid\n___elf_lazy__dbus_credentials_add_pid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_add_pid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_add_pid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_pid = { 0, "_dbus_credentials_add_pid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_add_pid\n__dbus_credentials_add_pid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_add_pid$pb\nL_dbus_credentials_add_pid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_add_pid-L_dbus_credentials_add_pid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_add_pid-L_dbus_credentials_add_pid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_add_pid() {
	__asm__(".symbol_resolver __dbus_credentials_add_pid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_add_pid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_add_pid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_unix_uid = { 0, "_dbus_credentials_add_unix_uid" };
extern void __elf_lazy__dbus_credentials_add_unix_uid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_add_unix_uid\n___elf_lazy__dbus_credentials_add_unix_uid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_add_unix_uid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_add_unix_uid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_unix_uid = { 0, "_dbus_credentials_add_unix_uid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_add_unix_uid\n__dbus_credentials_add_unix_uid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_add_unix_uid$pb\nL_dbus_credentials_add_unix_uid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_add_unix_uid-L_dbus_credentials_add_unix_uid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_add_unix_uid-L_dbus_credentials_add_unix_uid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_add_unix_uid() {
	__asm__(".symbol_resolver __dbus_credentials_add_unix_uid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_add_unix_uid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_add_unix_uid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_windows_sid = { 0, "_dbus_credentials_add_windows_sid" };
extern void __elf_lazy__dbus_credentials_add_windows_sid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_add_windows_sid\n___elf_lazy__dbus_credentials_add_windows_sid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_add_windows_sid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_add_windows_sid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_add_windows_sid = { 0, "_dbus_credentials_add_windows_sid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_add_windows_sid\n__dbus_credentials_add_windows_sid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_add_windows_sid$pb\nL_dbus_credentials_add_windows_sid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_add_windows_sid-L_dbus_credentials_add_windows_sid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_add_windows_sid-L_dbus_credentials_add_windows_sid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_add_windows_sid() {
	__asm__(".symbol_resolver __dbus_credentials_add_windows_sid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_add_windows_sid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_add_windows_sid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_anonymous = { 0, "_dbus_credentials_are_anonymous" };
extern void __elf_lazy__dbus_credentials_are_anonymous(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_are_anonymous\n___elf_lazy__dbus_credentials_are_anonymous:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_are_anonymous@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_are_anonymous@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_anonymous = { 0, "_dbus_credentials_are_anonymous" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_are_anonymous\n__dbus_credentials_are_anonymous:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_are_anonymous$pb\nL_dbus_credentials_are_anonymous$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_are_anonymous-L_dbus_credentials_are_anonymous$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_are_anonymous-L_dbus_credentials_are_anonymous$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_are_anonymous() {
	__asm__(".symbol_resolver __dbus_credentials_are_anonymous");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_are_anonymous;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_are_anonymous");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_empty = { 0, "_dbus_credentials_are_empty" };
extern void __elf_lazy__dbus_credentials_are_empty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_are_empty\n___elf_lazy__dbus_credentials_are_empty:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_are_empty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_are_empty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_empty = { 0, "_dbus_credentials_are_empty" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_are_empty\n__dbus_credentials_are_empty:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_are_empty$pb\nL_dbus_credentials_are_empty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_are_empty-L_dbus_credentials_are_empty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_are_empty-L_dbus_credentials_are_empty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_are_empty() {
	__asm__(".symbol_resolver __dbus_credentials_are_empty");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_are_empty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_are_empty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_superset = { 0, "_dbus_credentials_are_superset" };
extern void __elf_lazy__dbus_credentials_are_superset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_are_superset\n___elf_lazy__dbus_credentials_are_superset:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_are_superset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_are_superset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_are_superset = { 0, "_dbus_credentials_are_superset" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_are_superset\n__dbus_credentials_are_superset:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_are_superset$pb\nL_dbus_credentials_are_superset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_are_superset-L_dbus_credentials_are_superset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_are_superset-L_dbus_credentials_are_superset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_are_superset() {
	__asm__(".symbol_resolver __dbus_credentials_are_superset");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_are_superset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_are_superset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_clear = { 0, "_dbus_credentials_clear" };
extern void __elf_lazy__dbus_credentials_clear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_clear\n___elf_lazy__dbus_credentials_clear:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_clear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_clear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_clear = { 0, "_dbus_credentials_clear" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_clear\n__dbus_credentials_clear:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_clear$pb\nL_dbus_credentials_clear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_clear-L_dbus_credentials_clear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_clear-L_dbus_credentials_clear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_clear() {
	__asm__(".symbol_resolver __dbus_credentials_clear");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_clear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_clear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_copy = { 0, "_dbus_credentials_copy" };
extern void __elf_lazy__dbus_credentials_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_copy\n___elf_lazy__dbus_credentials_copy:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_copy = { 0, "_dbus_credentials_copy" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_copy\n__dbus_credentials_copy:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_copy$pb\nL_dbus_credentials_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_copy-L_dbus_credentials_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_copy-L_dbus_credentials_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_copy() {
	__asm__(".symbol_resolver __dbus_credentials_copy");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_linux_security_label = { 0, "_dbus_credentials_get_linux_security_label" };
extern void __elf_lazy__dbus_credentials_get_linux_security_label(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_linux_security_label\n___elf_lazy__dbus_credentials_get_linux_security_label:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_linux_security_label@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_linux_security_label@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_linux_security_label = { 0, "_dbus_credentials_get_linux_security_label" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_linux_security_label\n__dbus_credentials_get_linux_security_label:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_linux_security_label$pb\nL_dbus_credentials_get_linux_security_label$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_linux_security_label-L_dbus_credentials_get_linux_security_label$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_linux_security_label-L_dbus_credentials_get_linux_security_label$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_linux_security_label() {
	__asm__(".symbol_resolver __dbus_credentials_get_linux_security_label");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_linux_security_label;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_linux_security_label");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_pid = { 0, "_dbus_credentials_get_pid" };
extern void __elf_lazy__dbus_credentials_get_pid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_pid\n___elf_lazy__dbus_credentials_get_pid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_pid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_pid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_pid = { 0, "_dbus_credentials_get_pid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_pid\n__dbus_credentials_get_pid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_pid$pb\nL_dbus_credentials_get_pid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_pid-L_dbus_credentials_get_pid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_pid-L_dbus_credentials_get_pid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_pid() {
	__asm__(".symbol_resolver __dbus_credentials_get_pid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_pid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_pid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_pid_fd = { 0, "_dbus_credentials_get_pid_fd" };
extern void __elf_lazy__dbus_credentials_get_pid_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_pid_fd\n___elf_lazy__dbus_credentials_get_pid_fd:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_pid_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_pid_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_pid_fd = { 0, "_dbus_credentials_get_pid_fd" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_pid_fd\n__dbus_credentials_get_pid_fd:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_pid_fd$pb\nL_dbus_credentials_get_pid_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_pid_fd-L_dbus_credentials_get_pid_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_pid_fd-L_dbus_credentials_get_pid_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_pid_fd() {
	__asm__(".symbol_resolver __dbus_credentials_get_pid_fd");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_pid_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_pid_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_unix_gids = { 0, "_dbus_credentials_get_unix_gids" };
extern void __elf_lazy__dbus_credentials_get_unix_gids(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_unix_gids\n___elf_lazy__dbus_credentials_get_unix_gids:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_unix_gids@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_unix_gids@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_unix_gids = { 0, "_dbus_credentials_get_unix_gids" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_unix_gids\n__dbus_credentials_get_unix_gids:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_unix_gids$pb\nL_dbus_credentials_get_unix_gids$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_unix_gids-L_dbus_credentials_get_unix_gids$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_unix_gids-L_dbus_credentials_get_unix_gids$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_unix_gids() {
	__asm__(".symbol_resolver __dbus_credentials_get_unix_gids");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_unix_gids;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_unix_gids");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_unix_uid = { 0, "_dbus_credentials_get_unix_uid" };
extern void __elf_lazy__dbus_credentials_get_unix_uid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_unix_uid\n___elf_lazy__dbus_credentials_get_unix_uid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_unix_uid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_unix_uid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_unix_uid = { 0, "_dbus_credentials_get_unix_uid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_unix_uid\n__dbus_credentials_get_unix_uid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_unix_uid$pb\nL_dbus_credentials_get_unix_uid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_unix_uid-L_dbus_credentials_get_unix_uid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_unix_uid-L_dbus_credentials_get_unix_uid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_unix_uid() {
	__asm__(".symbol_resolver __dbus_credentials_get_unix_uid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_unix_uid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_unix_uid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_windows_sid = { 0, "_dbus_credentials_get_windows_sid" };
extern void __elf_lazy__dbus_credentials_get_windows_sid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_get_windows_sid\n___elf_lazy__dbus_credentials_get_windows_sid:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_get_windows_sid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_get_windows_sid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_get_windows_sid = { 0, "_dbus_credentials_get_windows_sid" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_get_windows_sid\n__dbus_credentials_get_windows_sid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_get_windows_sid$pb\nL_dbus_credentials_get_windows_sid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_get_windows_sid-L_dbus_credentials_get_windows_sid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_get_windows_sid-L_dbus_credentials_get_windows_sid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_get_windows_sid() {
	__asm__(".symbol_resolver __dbus_credentials_get_windows_sid");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_get_windows_sid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_get_windows_sid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_include = { 0, "_dbus_credentials_include" };
extern void __elf_lazy__dbus_credentials_include(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_include\n___elf_lazy__dbus_credentials_include:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_include@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_include@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_include = { 0, "_dbus_credentials_include" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_include\n__dbus_credentials_include:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_include$pb\nL_dbus_credentials_include$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_include-L_dbus_credentials_include$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_include-L_dbus_credentials_include$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_include() {
	__asm__(".symbol_resolver __dbus_credentials_include");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_include;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_include");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_new = { 0, "_dbus_credentials_new" };
extern void __elf_lazy__dbus_credentials_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_new\n___elf_lazy__dbus_credentials_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_new = { 0, "_dbus_credentials_new" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_new\n__dbus_credentials_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_new$pb\nL_dbus_credentials_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_new-L_dbus_credentials_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_new-L_dbus_credentials_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_new() {
	__asm__(".symbol_resolver __dbus_credentials_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_new_from_current_process = { 0, "_dbus_credentials_new_from_current_process" };
extern void __elf_lazy__dbus_credentials_new_from_current_process(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_new_from_current_process\n___elf_lazy__dbus_credentials_new_from_current_process:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_new_from_current_process@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_new_from_current_process@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_new_from_current_process = { 0, "_dbus_credentials_new_from_current_process" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_new_from_current_process\n__dbus_credentials_new_from_current_process:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_new_from_current_process$pb\nL_dbus_credentials_new_from_current_process$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_new_from_current_process-L_dbus_credentials_new_from_current_process$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_new_from_current_process-L_dbus_credentials_new_from_current_process$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_new_from_current_process() {
	__asm__(".symbol_resolver __dbus_credentials_new_from_current_process");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_new_from_current_process;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_new_from_current_process");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_ref = { 0, "_dbus_credentials_ref" };
extern void __elf_lazy__dbus_credentials_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_ref\n___elf_lazy__dbus_credentials_ref:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_ref = { 0, "_dbus_credentials_ref" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_ref\n__dbus_credentials_ref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_ref$pb\nL_dbus_credentials_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_ref-L_dbus_credentials_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_ref-L_dbus_credentials_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_ref() {
	__asm__(".symbol_resolver __dbus_credentials_ref");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_same_user = { 0, "_dbus_credentials_same_user" };
extern void __elf_lazy__dbus_credentials_same_user(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_same_user\n___elf_lazy__dbus_credentials_same_user:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_same_user@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_same_user@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_same_user = { 0, "_dbus_credentials_same_user" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_same_user\n__dbus_credentials_same_user:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_same_user$pb\nL_dbus_credentials_same_user$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_same_user-L_dbus_credentials_same_user$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_same_user-L_dbus_credentials_same_user$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_same_user() {
	__asm__(".symbol_resolver __dbus_credentials_same_user");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_same_user;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_same_user");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_take_pid_fd = { 0, "_dbus_credentials_take_pid_fd" };
extern void __elf_lazy__dbus_credentials_take_pid_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_take_pid_fd\n___elf_lazy__dbus_credentials_take_pid_fd:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_take_pid_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_take_pid_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_take_pid_fd = { 0, "_dbus_credentials_take_pid_fd" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_take_pid_fd\n__dbus_credentials_take_pid_fd:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_take_pid_fd$pb\nL_dbus_credentials_take_pid_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_take_pid_fd-L_dbus_credentials_take_pid_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_take_pid_fd-L_dbus_credentials_take_pid_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_take_pid_fd() {
	__asm__(".symbol_resolver __dbus_credentials_take_pid_fd");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_take_pid_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_take_pid_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_take_unix_gids = { 0, "_dbus_credentials_take_unix_gids" };
extern void __elf_lazy__dbus_credentials_take_unix_gids(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_take_unix_gids\n___elf_lazy__dbus_credentials_take_unix_gids:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_take_unix_gids@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_take_unix_gids@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_take_unix_gids = { 0, "_dbus_credentials_take_unix_gids" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_take_unix_gids\n__dbus_credentials_take_unix_gids:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_take_unix_gids$pb\nL_dbus_credentials_take_unix_gids$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_take_unix_gids-L_dbus_credentials_take_unix_gids$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_take_unix_gids-L_dbus_credentials_take_unix_gids$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_take_unix_gids() {
	__asm__(".symbol_resolver __dbus_credentials_take_unix_gids");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_take_unix_gids;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_take_unix_gids");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_to_string_append = { 0, "_dbus_credentials_to_string_append" };
extern void __elf_lazy__dbus_credentials_to_string_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_to_string_append\n___elf_lazy__dbus_credentials_to_string_append:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_to_string_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_to_string_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_to_string_append = { 0, "_dbus_credentials_to_string_append" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_to_string_append\n__dbus_credentials_to_string_append:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_to_string_append$pb\nL_dbus_credentials_to_string_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_to_string_append-L_dbus_credentials_to_string_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_to_string_append-L_dbus_credentials_to_string_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_to_string_append() {
	__asm__(".symbol_resolver __dbus_credentials_to_string_append");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_to_string_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_to_string_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_unref = { 0, "_dbus_credentials_unref" };
extern void __elf_lazy__dbus_credentials_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_credentials_unref\n___elf_lazy__dbus_credentials_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_credentials_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_credentials_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_credentials_unref = { 0, "_dbus_credentials_unref" };
__asm__(".text\n.align 2\n.globl __dbus_credentials_unref\n__dbus_credentials_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_credentials_unref$pb\nL_dbus_credentials_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_credentials_unref-L_dbus_credentials_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_credentials_unref-L_dbus_credentials_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_credentials_unref() {
	__asm__(".symbol_resolver __dbus_credentials_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_credentials_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_credentials_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_delete_directory = { 0, "_dbus_delete_directory" };
extern void __elf_lazy__dbus_delete_directory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_delete_directory\n___elf_lazy__dbus_delete_directory:\n\tadrp x16, ___elf_lazy_symbol__dbus_delete_directory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_delete_directory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_delete_directory = { 0, "_dbus_delete_directory" };
__asm__(".text\n.align 2\n.globl __dbus_delete_directory\n__dbus_delete_directory:\n\tmflr r0\n\tbcl 20, 31, L_dbus_delete_directory$pb\nL_dbus_delete_directory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_delete_directory-L_dbus_delete_directory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_delete_directory-L_dbus_delete_directory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_delete_directory() {
	__asm__(".symbol_resolver __dbus_delete_directory");
#if defined(__arm64__)
	return __elf_lazy__dbus_delete_directory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_delete_directory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_delete_file = { 0, "_dbus_delete_file" };
extern void __elf_lazy__dbus_delete_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_delete_file\n___elf_lazy__dbus_delete_file:\n\tadrp x16, ___elf_lazy_symbol__dbus_delete_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_delete_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_delete_file = { 0, "_dbus_delete_file" };
__asm__(".text\n.align 2\n.globl __dbus_delete_file\n__dbus_delete_file:\n\tmflr r0\n\tbcl 20, 31, L_dbus_delete_file$pb\nL_dbus_delete_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_delete_file-L_dbus_delete_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_delete_file-L_dbus_delete_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_delete_file() {
	__asm__(".symbol_resolver __dbus_delete_file");
#if defined(__arm64__)
	return __elf_lazy__dbus_delete_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_delete_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_dup = { 0, "_dbus_dup" };
extern void __elf_lazy__dbus_dup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_dup\n___elf_lazy__dbus_dup:\n\tadrp x16, ___elf_lazy_symbol__dbus_dup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_dup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_dup = { 0, "_dbus_dup" };
__asm__(".text\n.align 2\n.globl __dbus_dup\n__dbus_dup:\n\tmflr r0\n\tbcl 20, 31, L_dbus_dup$pb\nL_dbus_dup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_dup-L_dbus_dup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_dup-L_dbus_dup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_dup() {
	__asm__(".symbol_resolver __dbus_dup");
#if defined(__arm64__)
	return __elf_lazy__dbus_dup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_dup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_ensure_directory = { 0, "_dbus_ensure_directory" };
extern void __elf_lazy__dbus_ensure_directory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_ensure_directory\n___elf_lazy__dbus_ensure_directory:\n\tadrp x16, ___elf_lazy_symbol__dbus_ensure_directory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_ensure_directory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_ensure_directory = { 0, "_dbus_ensure_directory" };
__asm__(".text\n.align 2\n.globl __dbus_ensure_directory\n__dbus_ensure_directory:\n\tmflr r0\n\tbcl 20, 31, L_dbus_ensure_directory$pb\nL_dbus_ensure_directory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_ensure_directory-L_dbus_ensure_directory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_ensure_directory-L_dbus_ensure_directory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_ensure_directory() {
	__asm__(".symbol_resolver __dbus_ensure_directory");
#if defined(__arm64__)
	return __elf_lazy__dbus_ensure_directory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_ensure_directory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_ensure_standard_fds = { 0, "_dbus_ensure_standard_fds" };
extern void __elf_lazy__dbus_ensure_standard_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_ensure_standard_fds\n___elf_lazy__dbus_ensure_standard_fds:\n\tadrp x16, ___elf_lazy_symbol__dbus_ensure_standard_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_ensure_standard_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_ensure_standard_fds = { 0, "_dbus_ensure_standard_fds" };
__asm__(".text\n.align 2\n.globl __dbus_ensure_standard_fds\n__dbus_ensure_standard_fds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_ensure_standard_fds$pb\nL_dbus_ensure_standard_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_ensure_standard_fds-L_dbus_ensure_standard_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_ensure_standard_fds-L_dbus_ensure_standard_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_ensure_standard_fds() {
	__asm__(".symbol_resolver __dbus_ensure_standard_fds");
#if defined(__arm64__)
	return __elf_lazy__dbus_ensure_standard_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_ensure_standard_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_error_from_errno = { 0, "_dbus_error_from_errno" };
extern void __elf_lazy__dbus_error_from_errno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_error_from_errno\n___elf_lazy__dbus_error_from_errno:\n\tadrp x16, ___elf_lazy_symbol__dbus_error_from_errno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_error_from_errno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_error_from_errno = { 0, "_dbus_error_from_errno" };
__asm__(".text\n.align 2\n.globl __dbus_error_from_errno\n__dbus_error_from_errno:\n\tmflr r0\n\tbcl 20, 31, L_dbus_error_from_errno$pb\nL_dbus_error_from_errno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_error_from_errno-L_dbus_error_from_errno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_error_from_errno-L_dbus_error_from_errno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_error_from_errno() {
	__asm__(".symbol_resolver __dbus_error_from_errno");
#if defined(__arm64__)
	return __elf_lazy__dbus_error_from_errno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_error_from_errno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_error_from_system_errno = { 0, "_dbus_error_from_system_errno" };
extern void __elf_lazy__dbus_error_from_system_errno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_error_from_system_errno\n___elf_lazy__dbus_error_from_system_errno:\n\tadrp x16, ___elf_lazy_symbol__dbus_error_from_system_errno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_error_from_system_errno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_error_from_system_errno = { 0, "_dbus_error_from_system_errno" };
__asm__(".text\n.align 2\n.globl __dbus_error_from_system_errno\n__dbus_error_from_system_errno:\n\tmflr r0\n\tbcl 20, 31, L_dbus_error_from_system_errno$pb\nL_dbus_error_from_system_errno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_error_from_system_errno-L_dbus_error_from_system_errno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_error_from_system_errno-L_dbus_error_from_system_errno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_error_from_system_errno() {
	__asm__(".symbol_resolver __dbus_error_from_system_errno");
#if defined(__arm64__)
	return __elf_lazy__dbus_error_from_system_errno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_error_from_system_errno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_exit = { 0, "_dbus_exit" };
extern void __elf_lazy__dbus_exit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_exit\n___elf_lazy__dbus_exit:\n\tadrp x16, ___elf_lazy_symbol__dbus_exit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_exit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_exit = { 0, "_dbus_exit" };
__asm__(".text\n.align 2\n.globl __dbus_exit\n__dbus_exit:\n\tmflr r0\n\tbcl 20, 31, L_dbus_exit$pb\nL_dbus_exit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_exit-L_dbus_exit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_exit-L_dbus_exit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_exit() {
	__asm__(".symbol_resolver __dbus_exit");
#if defined(__arm64__)
	return __elf_lazy__dbus_exit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_exit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_clear_close_on_exec = { 0, "_dbus_fd_clear_close_on_exec" };
extern void __elf_lazy__dbus_fd_clear_close_on_exec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_fd_clear_close_on_exec\n___elf_lazy__dbus_fd_clear_close_on_exec:\n\tadrp x16, ___elf_lazy_symbol__dbus_fd_clear_close_on_exec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_fd_clear_close_on_exec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_clear_close_on_exec = { 0, "_dbus_fd_clear_close_on_exec" };
__asm__(".text\n.align 2\n.globl __dbus_fd_clear_close_on_exec\n__dbus_fd_clear_close_on_exec:\n\tmflr r0\n\tbcl 20, 31, L_dbus_fd_clear_close_on_exec$pb\nL_dbus_fd_clear_close_on_exec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_fd_clear_close_on_exec-L_dbus_fd_clear_close_on_exec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_fd_clear_close_on_exec-L_dbus_fd_clear_close_on_exec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_fd_clear_close_on_exec() {
	__asm__(".symbol_resolver __dbus_fd_clear_close_on_exec");
#if defined(__arm64__)
	return __elf_lazy__dbus_fd_clear_close_on_exec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_fd_clear_close_on_exec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_set_all_close_on_exec = { 0, "_dbus_fd_set_all_close_on_exec" };
extern void __elf_lazy__dbus_fd_set_all_close_on_exec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_fd_set_all_close_on_exec\n___elf_lazy__dbus_fd_set_all_close_on_exec:\n\tadrp x16, ___elf_lazy_symbol__dbus_fd_set_all_close_on_exec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_fd_set_all_close_on_exec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_set_all_close_on_exec = { 0, "_dbus_fd_set_all_close_on_exec" };
__asm__(".text\n.align 2\n.globl __dbus_fd_set_all_close_on_exec\n__dbus_fd_set_all_close_on_exec:\n\tmflr r0\n\tbcl 20, 31, L_dbus_fd_set_all_close_on_exec$pb\nL_dbus_fd_set_all_close_on_exec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_fd_set_all_close_on_exec-L_dbus_fd_set_all_close_on_exec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_fd_set_all_close_on_exec-L_dbus_fd_set_all_close_on_exec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_fd_set_all_close_on_exec() {
	__asm__(".symbol_resolver __dbus_fd_set_all_close_on_exec");
#if defined(__arm64__)
	return __elf_lazy__dbus_fd_set_all_close_on_exec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_fd_set_all_close_on_exec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_set_close_on_exec = { 0, "_dbus_fd_set_close_on_exec" };
extern void __elf_lazy__dbus_fd_set_close_on_exec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_fd_set_close_on_exec\n___elf_lazy__dbus_fd_set_close_on_exec:\n\tadrp x16, ___elf_lazy_symbol__dbus_fd_set_close_on_exec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_fd_set_close_on_exec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_fd_set_close_on_exec = { 0, "_dbus_fd_set_close_on_exec" };
__asm__(".text\n.align 2\n.globl __dbus_fd_set_close_on_exec\n__dbus_fd_set_close_on_exec:\n\tmflr r0\n\tbcl 20, 31, L_dbus_fd_set_close_on_exec$pb\nL_dbus_fd_set_close_on_exec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_fd_set_close_on_exec-L_dbus_fd_set_close_on_exec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_fd_set_close_on_exec-L_dbus_fd_set_close_on_exec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_fd_set_close_on_exec() {
	__asm__(".symbol_resolver __dbus_fd_set_close_on_exec");
#if defined(__arm64__)
	return __elf_lazy__dbus_fd_set_close_on_exec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_fd_set_close_on_exec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_file_get_contents = { 0, "_dbus_file_get_contents" };
extern void __elf_lazy__dbus_file_get_contents(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_file_get_contents\n___elf_lazy__dbus_file_get_contents:\n\tadrp x16, ___elf_lazy_symbol__dbus_file_get_contents@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_file_get_contents@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_file_get_contents = { 0, "_dbus_file_get_contents" };
__asm__(".text\n.align 2\n.globl __dbus_file_get_contents\n__dbus_file_get_contents:\n\tmflr r0\n\tbcl 20, 31, L_dbus_file_get_contents$pb\nL_dbus_file_get_contents$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_file_get_contents-L_dbus_file_get_contents$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_file_get_contents-L_dbus_file_get_contents$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_file_get_contents() {
	__asm__(".symbol_resolver __dbus_file_get_contents");
#if defined(__arm64__)
	return __elf_lazy__dbus_file_get_contents;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_file_get_contents");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_first_type_in_signature = { 0, "_dbus_first_type_in_signature" };
extern void __elf_lazy__dbus_first_type_in_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_first_type_in_signature\n___elf_lazy__dbus_first_type_in_signature:\n\tadrp x16, ___elf_lazy_symbol__dbus_first_type_in_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_first_type_in_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_first_type_in_signature = { 0, "_dbus_first_type_in_signature" };
__asm__(".text\n.align 2\n.globl __dbus_first_type_in_signature\n__dbus_first_type_in_signature:\n\tmflr r0\n\tbcl 20, 31, L_dbus_first_type_in_signature$pb\nL_dbus_first_type_in_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_first_type_in_signature-L_dbus_first_type_in_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_first_type_in_signature-L_dbus_first_type_in_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_first_type_in_signature() {
	__asm__(".symbol_resolver __dbus_first_type_in_signature");
#if defined(__arm64__)
	return __elf_lazy__dbus_first_type_in_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_first_type_in_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_flush_caches = { 0, "_dbus_flush_caches" };
extern void __elf_lazy__dbus_flush_caches(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_flush_caches\n___elf_lazy__dbus_flush_caches:\n\tadrp x16, ___elf_lazy_symbol__dbus_flush_caches@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_flush_caches@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_flush_caches = { 0, "_dbus_flush_caches" };
__asm__(".text\n.align 2\n.globl __dbus_flush_caches\n__dbus_flush_caches:\n\tmflr r0\n\tbcl 20, 31, L_dbus_flush_caches$pb\nL_dbus_flush_caches$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_flush_caches-L_dbus_flush_caches$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_flush_caches-L_dbus_flush_caches$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_flush_caches() {
	__asm__(".symbol_resolver __dbus_flush_caches");
#if defined(__arm64__)
	return __elf_lazy__dbus_flush_caches;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_flush_caches");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_generate_random_ascii = { 0, "_dbus_generate_random_ascii" };
extern void __elf_lazy__dbus_generate_random_ascii(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_generate_random_ascii\n___elf_lazy__dbus_generate_random_ascii:\n\tadrp x16, ___elf_lazy_symbol__dbus_generate_random_ascii@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_generate_random_ascii@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_generate_random_ascii = { 0, "_dbus_generate_random_ascii" };
__asm__(".text\n.align 2\n.globl __dbus_generate_random_ascii\n__dbus_generate_random_ascii:\n\tmflr r0\n\tbcl 20, 31, L_dbus_generate_random_ascii$pb\nL_dbus_generate_random_ascii$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_generate_random_ascii-L_dbus_generate_random_ascii$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_generate_random_ascii-L_dbus_generate_random_ascii$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_generate_random_ascii() {
	__asm__(".symbol_resolver __dbus_generate_random_ascii");
#if defined(__arm64__)
	return __elf_lazy__dbus_generate_random_ascii;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_generate_random_ascii");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_generate_uuid = { 0, "_dbus_generate_uuid" };
extern void __elf_lazy__dbus_generate_uuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_generate_uuid\n___elf_lazy__dbus_generate_uuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_generate_uuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_generate_uuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_generate_uuid = { 0, "_dbus_generate_uuid" };
__asm__(".text\n.align 2\n.globl __dbus_generate_uuid\n__dbus_generate_uuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_generate_uuid$pb\nL_dbus_generate_uuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_generate_uuid-L_dbus_generate_uuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_generate_uuid-L_dbus_generate_uuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_generate_uuid() {
	__asm__(".symbol_resolver __dbus_generate_uuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_generate_uuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_generate_uuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_local_machine_uuid_encoded = { 0, "_dbus_get_local_machine_uuid_encoded" };
extern void __elf_lazy__dbus_get_local_machine_uuid_encoded(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_get_local_machine_uuid_encoded\n___elf_lazy__dbus_get_local_machine_uuid_encoded:\n\tadrp x16, ___elf_lazy_symbol__dbus_get_local_machine_uuid_encoded@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_get_local_machine_uuid_encoded@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_local_machine_uuid_encoded = { 0, "_dbus_get_local_machine_uuid_encoded" };
__asm__(".text\n.align 2\n.globl __dbus_get_local_machine_uuid_encoded\n__dbus_get_local_machine_uuid_encoded:\n\tmflr r0\n\tbcl 20, 31, L_dbus_get_local_machine_uuid_encoded$pb\nL_dbus_get_local_machine_uuid_encoded$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_get_local_machine_uuid_encoded-L_dbus_get_local_machine_uuid_encoded$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_get_local_machine_uuid_encoded-L_dbus_get_local_machine_uuid_encoded$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_get_local_machine_uuid_encoded() {
	__asm__(".symbol_resolver __dbus_get_local_machine_uuid_encoded");
#if defined(__arm64__)
	return __elf_lazy__dbus_get_local_machine_uuid_encoded;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_get_local_machine_uuid_encoded");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_monotonic_time = { 0, "_dbus_get_monotonic_time" };
extern void __elf_lazy__dbus_get_monotonic_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_get_monotonic_time\n___elf_lazy__dbus_get_monotonic_time:\n\tadrp x16, ___elf_lazy_symbol__dbus_get_monotonic_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_get_monotonic_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_monotonic_time = { 0, "_dbus_get_monotonic_time" };
__asm__(".text\n.align 2\n.globl __dbus_get_monotonic_time\n__dbus_get_monotonic_time:\n\tmflr r0\n\tbcl 20, 31, L_dbus_get_monotonic_time$pb\nL_dbus_get_monotonic_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_get_monotonic_time-L_dbus_get_monotonic_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_get_monotonic_time-L_dbus_get_monotonic_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_get_monotonic_time() {
	__asm__(".symbol_resolver __dbus_get_monotonic_time");
#if defined(__arm64__)
	return __elf_lazy__dbus_get_monotonic_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_get_monotonic_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_real_time = { 0, "_dbus_get_real_time" };
extern void __elf_lazy__dbus_get_real_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_get_real_time\n___elf_lazy__dbus_get_real_time:\n\tadrp x16, ___elf_lazy_symbol__dbus_get_real_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_get_real_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_real_time = { 0, "_dbus_get_real_time" };
__asm__(".text\n.align 2\n.globl __dbus_get_real_time\n__dbus_get_real_time:\n\tmflr r0\n\tbcl 20, 31, L_dbus_get_real_time$pb\nL_dbus_get_real_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_get_real_time-L_dbus_get_real_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_get_real_time-L_dbus_get_real_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_get_real_time() {
	__asm__(".symbol_resolver __dbus_get_real_time");
#if defined(__arm64__)
	return __elf_lazy__dbus_get_real_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_get_real_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_tmpdir = { 0, "_dbus_get_tmpdir" };
extern void __elf_lazy__dbus_get_tmpdir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_get_tmpdir\n___elf_lazy__dbus_get_tmpdir:\n\tadrp x16, ___elf_lazy_symbol__dbus_get_tmpdir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_get_tmpdir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_tmpdir = { 0, "_dbus_get_tmpdir" };
__asm__(".text\n.align 2\n.globl __dbus_get_tmpdir\n__dbus_get_tmpdir:\n\tmflr r0\n\tbcl 20, 31, L_dbus_get_tmpdir$pb\nL_dbus_get_tmpdir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_get_tmpdir-L_dbus_get_tmpdir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_get_tmpdir-L_dbus_get_tmpdir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_get_tmpdir() {
	__asm__(".symbol_resolver __dbus_get_tmpdir");
#if defined(__arm64__)
	return __elf_lazy__dbus_get_tmpdir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_get_tmpdir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_uuid = { 0, "_dbus_get_uuid" };
extern void __elf_lazy__dbus_get_uuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_get_uuid\n___elf_lazy__dbus_get_uuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_get_uuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_get_uuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_get_uuid = { 0, "_dbus_get_uuid" };
__asm__(".text\n.align 2\n.globl __dbus_get_uuid\n__dbus_get_uuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_get_uuid$pb\nL_dbus_get_uuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_get_uuid-L_dbus_get_uuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_get_uuid-L_dbus_get_uuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_get_uuid() {
	__asm__(".symbol_resolver __dbus_get_uuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_get_uuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_get_uuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getenv = { 0, "_dbus_getenv" };
extern void __elf_lazy__dbus_getenv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_getenv\n___elf_lazy__dbus_getenv:\n\tadrp x16, ___elf_lazy_symbol__dbus_getenv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_getenv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getenv = { 0, "_dbus_getenv" };
__asm__(".text\n.align 2\n.globl __dbus_getenv\n__dbus_getenv:\n\tmflr r0\n\tbcl 20, 31, L_dbus_getenv$pb\nL_dbus_getenv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_getenv-L_dbus_getenv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_getenv-L_dbus_getenv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_getenv() {
	__asm__(".symbol_resolver __dbus_getenv");
#if defined(__arm64__)
	return __elf_lazy__dbus_getenv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_getenv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_geteuid = { 0, "_dbus_geteuid" };
extern void __elf_lazy__dbus_geteuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_geteuid\n___elf_lazy__dbus_geteuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_geteuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_geteuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_geteuid = { 0, "_dbus_geteuid" };
__asm__(".text\n.align 2\n.globl __dbus_geteuid\n__dbus_geteuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_geteuid$pb\nL_dbus_geteuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_geteuid-L_dbus_geteuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_geteuid-L_dbus_geteuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_geteuid() {
	__asm__(".symbol_resolver __dbus_geteuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_geteuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_geteuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getpid = { 0, "_dbus_getpid" };
extern void __elf_lazy__dbus_getpid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_getpid\n___elf_lazy__dbus_getpid:\n\tadrp x16, ___elf_lazy_symbol__dbus_getpid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_getpid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getpid = { 0, "_dbus_getpid" };
__asm__(".text\n.align 2\n.globl __dbus_getpid\n__dbus_getpid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_getpid$pb\nL_dbus_getpid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_getpid-L_dbus_getpid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_getpid-L_dbus_getpid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_getpid() {
	__asm__(".symbol_resolver __dbus_getpid");
#if defined(__arm64__)
	return __elf_lazy__dbus_getpid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_getpid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getuid = { 0, "_dbus_getuid" };
extern void __elf_lazy__dbus_getuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_getuid\n___elf_lazy__dbus_getuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_getuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_getuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_getuid = { 0, "_dbus_getuid" };
__asm__(".text\n.align 2\n.globl __dbus_getuid\n__dbus_getuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_getuid$pb\nL_dbus_getuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_getuid-L_dbus_getuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_getuid-L_dbus_getuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_getuid() {
	__asm__(".symbol_resolver __dbus_getuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_getuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_getuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_group_info_unref = { 0, "_dbus_group_info_unref" };
extern void __elf_lazy__dbus_group_info_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_group_info_unref\n___elf_lazy__dbus_group_info_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_group_info_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_group_info_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_group_info_unref = { 0, "_dbus_group_info_unref" };
__asm__(".text\n.align 2\n.globl __dbus_group_info_unref\n__dbus_group_info_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_group_info_unref$pb\nL_dbus_group_info_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_group_info_unref-L_dbus_group_info_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_group_info_unref-L_dbus_group_info_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_group_info_unref() {
	__asm__(".symbol_resolver __dbus_group_info_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_group_info_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_group_info_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_int_key = { 0, "_dbus_hash_iter_get_int_key" };
extern void __elf_lazy__dbus_hash_iter_get_int_key(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_get_int_key\n___elf_lazy__dbus_hash_iter_get_int_key:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_get_int_key@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_get_int_key@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_int_key = { 0, "_dbus_hash_iter_get_int_key" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_get_int_key\n__dbus_hash_iter_get_int_key:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_get_int_key$pb\nL_dbus_hash_iter_get_int_key$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_get_int_key-L_dbus_hash_iter_get_int_key$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_get_int_key-L_dbus_hash_iter_get_int_key$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_get_int_key() {
	__asm__(".symbol_resolver __dbus_hash_iter_get_int_key");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_get_int_key;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_get_int_key");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_string_key = { 0, "_dbus_hash_iter_get_string_key" };
extern void __elf_lazy__dbus_hash_iter_get_string_key(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_get_string_key\n___elf_lazy__dbus_hash_iter_get_string_key:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_get_string_key@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_get_string_key@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_string_key = { 0, "_dbus_hash_iter_get_string_key" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_get_string_key\n__dbus_hash_iter_get_string_key:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_get_string_key$pb\nL_dbus_hash_iter_get_string_key$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_get_string_key-L_dbus_hash_iter_get_string_key$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_get_string_key-L_dbus_hash_iter_get_string_key$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_get_string_key() {
	__asm__(".symbol_resolver __dbus_hash_iter_get_string_key");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_get_string_key;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_get_string_key");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_uintptr_key = { 0, "_dbus_hash_iter_get_uintptr_key" };
extern void __elf_lazy__dbus_hash_iter_get_uintptr_key(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_get_uintptr_key\n___elf_lazy__dbus_hash_iter_get_uintptr_key:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_get_uintptr_key@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_get_uintptr_key@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_uintptr_key = { 0, "_dbus_hash_iter_get_uintptr_key" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_get_uintptr_key\n__dbus_hash_iter_get_uintptr_key:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_get_uintptr_key$pb\nL_dbus_hash_iter_get_uintptr_key$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_get_uintptr_key-L_dbus_hash_iter_get_uintptr_key$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_get_uintptr_key-L_dbus_hash_iter_get_uintptr_key$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_get_uintptr_key() {
	__asm__(".symbol_resolver __dbus_hash_iter_get_uintptr_key");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_get_uintptr_key;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_get_uintptr_key");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_value = { 0, "_dbus_hash_iter_get_value" };
extern void __elf_lazy__dbus_hash_iter_get_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_get_value\n___elf_lazy__dbus_hash_iter_get_value:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_get_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_get_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_get_value = { 0, "_dbus_hash_iter_get_value" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_get_value\n__dbus_hash_iter_get_value:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_get_value$pb\nL_dbus_hash_iter_get_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_get_value-L_dbus_hash_iter_get_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_get_value-L_dbus_hash_iter_get_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_get_value() {
	__asm__(".symbol_resolver __dbus_hash_iter_get_value");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_get_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_get_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_init = { 0, "_dbus_hash_iter_init" };
extern void __elf_lazy__dbus_hash_iter_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_init\n___elf_lazy__dbus_hash_iter_init:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_init = { 0, "_dbus_hash_iter_init" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_init\n__dbus_hash_iter_init:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_init$pb\nL_dbus_hash_iter_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_init-L_dbus_hash_iter_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_init-L_dbus_hash_iter_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_init() {
	__asm__(".symbol_resolver __dbus_hash_iter_init");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_lookup = { 0, "_dbus_hash_iter_lookup" };
extern void __elf_lazy__dbus_hash_iter_lookup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_lookup\n___elf_lazy__dbus_hash_iter_lookup:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_lookup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_lookup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_lookup = { 0, "_dbus_hash_iter_lookup" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_lookup\n__dbus_hash_iter_lookup:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_lookup$pb\nL_dbus_hash_iter_lookup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_lookup-L_dbus_hash_iter_lookup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_lookup-L_dbus_hash_iter_lookup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_lookup() {
	__asm__(".symbol_resolver __dbus_hash_iter_lookup");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_lookup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_lookup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_next = { 0, "_dbus_hash_iter_next" };
extern void __elf_lazy__dbus_hash_iter_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_next\n___elf_lazy__dbus_hash_iter_next:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_next = { 0, "_dbus_hash_iter_next" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_next\n__dbus_hash_iter_next:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_next$pb\nL_dbus_hash_iter_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_next-L_dbus_hash_iter_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_next-L_dbus_hash_iter_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_next() {
	__asm__(".symbol_resolver __dbus_hash_iter_next");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_remove_entry = { 0, "_dbus_hash_iter_remove_entry" };
extern void __elf_lazy__dbus_hash_iter_remove_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_remove_entry\n___elf_lazy__dbus_hash_iter_remove_entry:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_remove_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_remove_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_remove_entry = { 0, "_dbus_hash_iter_remove_entry" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_remove_entry\n__dbus_hash_iter_remove_entry:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_remove_entry$pb\nL_dbus_hash_iter_remove_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_remove_entry-L_dbus_hash_iter_remove_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_remove_entry-L_dbus_hash_iter_remove_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_remove_entry() {
	__asm__(".symbol_resolver __dbus_hash_iter_remove_entry");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_remove_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_remove_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_set_value = { 0, "_dbus_hash_iter_set_value" };
extern void __elf_lazy__dbus_hash_iter_set_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_iter_set_value\n___elf_lazy__dbus_hash_iter_set_value:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_iter_set_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_iter_set_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_iter_set_value = { 0, "_dbus_hash_iter_set_value" };
__asm__(".text\n.align 2\n.globl __dbus_hash_iter_set_value\n__dbus_hash_iter_set_value:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_iter_set_value$pb\nL_dbus_hash_iter_set_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_iter_set_value-L_dbus_hash_iter_set_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_iter_set_value-L_dbus_hash_iter_set_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_iter_set_value() {
	__asm__(".symbol_resolver __dbus_hash_iter_set_value");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_iter_set_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_iter_set_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_free_preallocated_entry = { 0, "_dbus_hash_table_free_preallocated_entry" };
extern void __elf_lazy__dbus_hash_table_free_preallocated_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_free_preallocated_entry\n___elf_lazy__dbus_hash_table_free_preallocated_entry:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_free_preallocated_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_free_preallocated_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_free_preallocated_entry = { 0, "_dbus_hash_table_free_preallocated_entry" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_free_preallocated_entry\n__dbus_hash_table_free_preallocated_entry:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_free_preallocated_entry$pb\nL_dbus_hash_table_free_preallocated_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_free_preallocated_entry-L_dbus_hash_table_free_preallocated_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_free_preallocated_entry-L_dbus_hash_table_free_preallocated_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_free_preallocated_entry() {
	__asm__(".symbol_resolver __dbus_hash_table_free_preallocated_entry");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_free_preallocated_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_free_preallocated_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_from_array = { 0, "_dbus_hash_table_from_array" };
extern void __elf_lazy__dbus_hash_table_from_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_from_array\n___elf_lazy__dbus_hash_table_from_array:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_from_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_from_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_from_array = { 0, "_dbus_hash_table_from_array" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_from_array\n__dbus_hash_table_from_array:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_from_array$pb\nL_dbus_hash_table_from_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_from_array-L_dbus_hash_table_from_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_from_array-L_dbus_hash_table_from_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_from_array() {
	__asm__(".symbol_resolver __dbus_hash_table_from_array");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_from_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_from_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_get_n_entries = { 0, "_dbus_hash_table_get_n_entries" };
extern void __elf_lazy__dbus_hash_table_get_n_entries(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_get_n_entries\n___elf_lazy__dbus_hash_table_get_n_entries:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_get_n_entries@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_get_n_entries@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_get_n_entries = { 0, "_dbus_hash_table_get_n_entries" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_get_n_entries\n__dbus_hash_table_get_n_entries:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_get_n_entries$pb\nL_dbus_hash_table_get_n_entries$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_get_n_entries-L_dbus_hash_table_get_n_entries$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_get_n_entries-L_dbus_hash_table_get_n_entries$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_get_n_entries() {
	__asm__(".symbol_resolver __dbus_hash_table_get_n_entries");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_get_n_entries;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_get_n_entries");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_int = { 0, "_dbus_hash_table_insert_int" };
extern void __elf_lazy__dbus_hash_table_insert_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_insert_int\n___elf_lazy__dbus_hash_table_insert_int:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_insert_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_insert_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_int = { 0, "_dbus_hash_table_insert_int" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_insert_int\n__dbus_hash_table_insert_int:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_insert_int$pb\nL_dbus_hash_table_insert_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_insert_int-L_dbus_hash_table_insert_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_insert_int-L_dbus_hash_table_insert_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_insert_int() {
	__asm__(".symbol_resolver __dbus_hash_table_insert_int");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_insert_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_insert_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_string = { 0, "_dbus_hash_table_insert_string" };
extern void __elf_lazy__dbus_hash_table_insert_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_insert_string\n___elf_lazy__dbus_hash_table_insert_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_insert_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_insert_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_string = { 0, "_dbus_hash_table_insert_string" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_insert_string\n__dbus_hash_table_insert_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_insert_string$pb\nL_dbus_hash_table_insert_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_insert_string-L_dbus_hash_table_insert_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_insert_string-L_dbus_hash_table_insert_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_insert_string() {
	__asm__(".symbol_resolver __dbus_hash_table_insert_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_insert_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_insert_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_string_preallocated = { 0, "_dbus_hash_table_insert_string_preallocated" };
extern void __elf_lazy__dbus_hash_table_insert_string_preallocated(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_insert_string_preallocated\n___elf_lazy__dbus_hash_table_insert_string_preallocated:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_insert_string_preallocated@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_insert_string_preallocated@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_string_preallocated = { 0, "_dbus_hash_table_insert_string_preallocated" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_insert_string_preallocated\n__dbus_hash_table_insert_string_preallocated:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_insert_string_preallocated$pb\nL_dbus_hash_table_insert_string_preallocated$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_insert_string_preallocated-L_dbus_hash_table_insert_string_preallocated$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_insert_string_preallocated-L_dbus_hash_table_insert_string_preallocated$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_insert_string_preallocated() {
	__asm__(".symbol_resolver __dbus_hash_table_insert_string_preallocated");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_insert_string_preallocated;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_insert_string_preallocated");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_uintptr = { 0, "_dbus_hash_table_insert_uintptr" };
extern void __elf_lazy__dbus_hash_table_insert_uintptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_insert_uintptr\n___elf_lazy__dbus_hash_table_insert_uintptr:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_insert_uintptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_insert_uintptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_insert_uintptr = { 0, "_dbus_hash_table_insert_uintptr" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_insert_uintptr\n__dbus_hash_table_insert_uintptr:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_insert_uintptr$pb\nL_dbus_hash_table_insert_uintptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_insert_uintptr-L_dbus_hash_table_insert_uintptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_insert_uintptr-L_dbus_hash_table_insert_uintptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_insert_uintptr() {
	__asm__(".symbol_resolver __dbus_hash_table_insert_uintptr");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_insert_uintptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_insert_uintptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_int = { 0, "_dbus_hash_table_lookup_int" };
extern void __elf_lazy__dbus_hash_table_lookup_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_lookup_int\n___elf_lazy__dbus_hash_table_lookup_int:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_lookup_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_lookup_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_int = { 0, "_dbus_hash_table_lookup_int" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_lookup_int\n__dbus_hash_table_lookup_int:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_lookup_int$pb\nL_dbus_hash_table_lookup_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_lookup_int-L_dbus_hash_table_lookup_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_lookup_int-L_dbus_hash_table_lookup_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_lookup_int() {
	__asm__(".symbol_resolver __dbus_hash_table_lookup_int");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_lookup_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_lookup_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_string = { 0, "_dbus_hash_table_lookup_string" };
extern void __elf_lazy__dbus_hash_table_lookup_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_lookup_string\n___elf_lazy__dbus_hash_table_lookup_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_lookup_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_lookup_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_string = { 0, "_dbus_hash_table_lookup_string" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_lookup_string\n__dbus_hash_table_lookup_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_lookup_string$pb\nL_dbus_hash_table_lookup_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_lookup_string-L_dbus_hash_table_lookup_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_lookup_string-L_dbus_hash_table_lookup_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_lookup_string() {
	__asm__(".symbol_resolver __dbus_hash_table_lookup_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_lookup_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_lookup_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_uintptr = { 0, "_dbus_hash_table_lookup_uintptr" };
extern void __elf_lazy__dbus_hash_table_lookup_uintptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_lookup_uintptr\n___elf_lazy__dbus_hash_table_lookup_uintptr:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_lookup_uintptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_lookup_uintptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_lookup_uintptr = { 0, "_dbus_hash_table_lookup_uintptr" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_lookup_uintptr\n__dbus_hash_table_lookup_uintptr:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_lookup_uintptr$pb\nL_dbus_hash_table_lookup_uintptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_lookup_uintptr-L_dbus_hash_table_lookup_uintptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_lookup_uintptr-L_dbus_hash_table_lookup_uintptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_lookup_uintptr() {
	__asm__(".symbol_resolver __dbus_hash_table_lookup_uintptr");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_lookup_uintptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_lookup_uintptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_new = { 0, "_dbus_hash_table_new" };
extern void __elf_lazy__dbus_hash_table_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_new\n___elf_lazy__dbus_hash_table_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_new = { 0, "_dbus_hash_table_new" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_new\n__dbus_hash_table_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_new$pb\nL_dbus_hash_table_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_new-L_dbus_hash_table_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_new-L_dbus_hash_table_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_new() {
	__asm__(".symbol_resolver __dbus_hash_table_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_preallocate_entry = { 0, "_dbus_hash_table_preallocate_entry" };
extern void __elf_lazy__dbus_hash_table_preallocate_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_preallocate_entry\n___elf_lazy__dbus_hash_table_preallocate_entry:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_preallocate_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_preallocate_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_preallocate_entry = { 0, "_dbus_hash_table_preallocate_entry" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_preallocate_entry\n__dbus_hash_table_preallocate_entry:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_preallocate_entry$pb\nL_dbus_hash_table_preallocate_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_preallocate_entry-L_dbus_hash_table_preallocate_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_preallocate_entry-L_dbus_hash_table_preallocate_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_preallocate_entry() {
	__asm__(".symbol_resolver __dbus_hash_table_preallocate_entry");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_preallocate_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_preallocate_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_ref = { 0, "_dbus_hash_table_ref" };
extern void __elf_lazy__dbus_hash_table_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_ref\n___elf_lazy__dbus_hash_table_ref:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_ref = { 0, "_dbus_hash_table_ref" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_ref\n__dbus_hash_table_ref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_ref$pb\nL_dbus_hash_table_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_ref-L_dbus_hash_table_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_ref-L_dbus_hash_table_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_ref() {
	__asm__(".symbol_resolver __dbus_hash_table_ref");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_int = { 0, "_dbus_hash_table_remove_int" };
extern void __elf_lazy__dbus_hash_table_remove_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_remove_int\n___elf_lazy__dbus_hash_table_remove_int:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_remove_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_remove_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_int = { 0, "_dbus_hash_table_remove_int" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_remove_int\n__dbus_hash_table_remove_int:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_remove_int$pb\nL_dbus_hash_table_remove_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_remove_int-L_dbus_hash_table_remove_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_remove_int-L_dbus_hash_table_remove_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_remove_int() {
	__asm__(".symbol_resolver __dbus_hash_table_remove_int");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_remove_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_remove_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_string = { 0, "_dbus_hash_table_remove_string" };
extern void __elf_lazy__dbus_hash_table_remove_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_remove_string\n___elf_lazy__dbus_hash_table_remove_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_remove_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_remove_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_string = { 0, "_dbus_hash_table_remove_string" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_remove_string\n__dbus_hash_table_remove_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_remove_string$pb\nL_dbus_hash_table_remove_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_remove_string-L_dbus_hash_table_remove_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_remove_string-L_dbus_hash_table_remove_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_remove_string() {
	__asm__(".symbol_resolver __dbus_hash_table_remove_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_remove_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_remove_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_uintptr = { 0, "_dbus_hash_table_remove_uintptr" };
extern void __elf_lazy__dbus_hash_table_remove_uintptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_remove_uintptr\n___elf_lazy__dbus_hash_table_remove_uintptr:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_remove_uintptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_remove_uintptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_remove_uintptr = { 0, "_dbus_hash_table_remove_uintptr" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_remove_uintptr\n__dbus_hash_table_remove_uintptr:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_remove_uintptr$pb\nL_dbus_hash_table_remove_uintptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_remove_uintptr-L_dbus_hash_table_remove_uintptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_remove_uintptr-L_dbus_hash_table_remove_uintptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_remove_uintptr() {
	__asm__(".symbol_resolver __dbus_hash_table_remove_uintptr");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_remove_uintptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_remove_uintptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_to_array = { 0, "_dbus_hash_table_to_array" };
extern void __elf_lazy__dbus_hash_table_to_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_to_array\n___elf_lazy__dbus_hash_table_to_array:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_to_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_to_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_to_array = { 0, "_dbus_hash_table_to_array" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_to_array\n__dbus_hash_table_to_array:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_to_array$pb\nL_dbus_hash_table_to_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_to_array-L_dbus_hash_table_to_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_to_array-L_dbus_hash_table_to_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_to_array() {
	__asm__(".symbol_resolver __dbus_hash_table_to_array");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_to_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_to_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_unref = { 0, "_dbus_hash_table_unref" };
extern void __elf_lazy__dbus_hash_table_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_hash_table_unref\n___elf_lazy__dbus_hash_table_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_hash_table_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_hash_table_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_hash_table_unref = { 0, "_dbus_hash_table_unref" };
__asm__(".text\n.align 2\n.globl __dbus_hash_table_unref\n__dbus_hash_table_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_hash_table_unref$pb\nL_dbus_hash_table_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_hash_table_unref-L_dbus_hash_table_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_hash_table_unref-L_dbus_hash_table_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_hash_table_unref() {
	__asm__(".symbol_resolver __dbus_hash_table_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_hash_table_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_hash_table_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_delete_field = { 0, "_dbus_header_delete_field" };
extern void __elf_lazy__dbus_header_delete_field(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_header_delete_field\n___elf_lazy__dbus_header_delete_field:\n\tadrp x16, ___elf_lazy_symbol__dbus_header_delete_field@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_header_delete_field@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_delete_field = { 0, "_dbus_header_delete_field" };
__asm__(".text\n.align 2\n.globl __dbus_header_delete_field\n__dbus_header_delete_field:\n\tmflr r0\n\tbcl 20, 31, L_dbus_header_delete_field$pb\nL_dbus_header_delete_field$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_header_delete_field-L_dbus_header_delete_field$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_header_delete_field-L_dbus_header_delete_field$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_header_delete_field() {
	__asm__(".symbol_resolver __dbus_header_delete_field");
#if defined(__arm64__)
	return __elf_lazy__dbus_header_delete_field;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_header_delete_field");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_get_byte_order = { 0, "_dbus_header_get_byte_order" };
extern void __elf_lazy__dbus_header_get_byte_order(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_header_get_byte_order\n___elf_lazy__dbus_header_get_byte_order:\n\tadrp x16, ___elf_lazy_symbol__dbus_header_get_byte_order@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_header_get_byte_order@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_get_byte_order = { 0, "_dbus_header_get_byte_order" };
__asm__(".text\n.align 2\n.globl __dbus_header_get_byte_order\n__dbus_header_get_byte_order:\n\tmflr r0\n\tbcl 20, 31, L_dbus_header_get_byte_order$pb\nL_dbus_header_get_byte_order$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_header_get_byte_order-L_dbus_header_get_byte_order$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_header_get_byte_order-L_dbus_header_get_byte_order$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_header_get_byte_order() {
	__asm__(".symbol_resolver __dbus_header_get_byte_order");
#if defined(__arm64__)
	return __elf_lazy__dbus_header_get_byte_order;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_header_get_byte_order");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_get_field_raw = { 0, "_dbus_header_get_field_raw" };
extern void __elf_lazy__dbus_header_get_field_raw(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_header_get_field_raw\n___elf_lazy__dbus_header_get_field_raw:\n\tadrp x16, ___elf_lazy_symbol__dbus_header_get_field_raw@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_header_get_field_raw@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_get_field_raw = { 0, "_dbus_header_get_field_raw" };
__asm__(".text\n.align 2\n.globl __dbus_header_get_field_raw\n__dbus_header_get_field_raw:\n\tmflr r0\n\tbcl 20, 31, L_dbus_header_get_field_raw$pb\nL_dbus_header_get_field_raw$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_header_get_field_raw-L_dbus_header_get_field_raw$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_header_get_field_raw-L_dbus_header_get_field_raw$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_header_get_field_raw() {
	__asm__(".symbol_resolver __dbus_header_get_field_raw");
#if defined(__arm64__)
	return __elf_lazy__dbus_header_get_field_raw;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_header_get_field_raw");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_set_field_basic = { 0, "_dbus_header_set_field_basic" };
extern void __elf_lazy__dbus_header_set_field_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_header_set_field_basic\n___elf_lazy__dbus_header_set_field_basic:\n\tadrp x16, ___elf_lazy_symbol__dbus_header_set_field_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_header_set_field_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_header_set_field_basic = { 0, "_dbus_header_set_field_basic" };
__asm__(".text\n.align 2\n.globl __dbus_header_set_field_basic\n__dbus_header_set_field_basic:\n\tmflr r0\n\tbcl 20, 31, L_dbus_header_set_field_basic$pb\nL_dbus_header_set_field_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_header_set_field_basic-L_dbus_header_set_field_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_header_set_field_basic-L_dbus_header_set_field_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_header_set_field_basic() {
	__asm__(".symbol_resolver __dbus_header_set_field_basic");
#if defined(__arm64__)
	return __elf_lazy__dbus_header_set_field_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_header_set_field_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_homedir_from_current_process = { 0, "_dbus_homedir_from_current_process" };
extern void __elf_lazy__dbus_homedir_from_current_process(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_homedir_from_current_process\n___elf_lazy__dbus_homedir_from_current_process:\n\tadrp x16, ___elf_lazy_symbol__dbus_homedir_from_current_process@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_homedir_from_current_process@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_homedir_from_current_process = { 0, "_dbus_homedir_from_current_process" };
__asm__(".text\n.align 2\n.globl __dbus_homedir_from_current_process\n__dbus_homedir_from_current_process:\n\tmflr r0\n\tbcl 20, 31, L_dbus_homedir_from_current_process$pb\nL_dbus_homedir_from_current_process$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_homedir_from_current_process-L_dbus_homedir_from_current_process$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_homedir_from_current_process-L_dbus_homedir_from_current_process$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_homedir_from_current_process() {
	__asm__(".symbol_resolver __dbus_homedir_from_current_process");
#if defined(__arm64__)
	return __elf_lazy__dbus_homedir_from_current_process;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_homedir_from_current_process");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_init_system_log = { 0, "_dbus_init_system_log" };
extern void __elf_lazy__dbus_init_system_log(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_init_system_log\n___elf_lazy__dbus_init_system_log:\n\tadrp x16, ___elf_lazy_symbol__dbus_init_system_log@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_init_system_log@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_init_system_log = { 0, "_dbus_init_system_log" };
__asm__(".text\n.align 2\n.globl __dbus_init_system_log\n__dbus_init_system_log:\n\tmflr r0\n\tbcl 20, 31, L_dbus_init_system_log$pb\nL_dbus_init_system_log$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_init_system_log-L_dbus_init_system_log$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_init_system_log-L_dbus_init_system_log$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_init_system_log() {
	__asm__(".symbol_resolver __dbus_init_system_log");
#if defined(__arm64__)
	return __elf_lazy__dbus_init_system_log;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_init_system_log");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_is_a_number = { 0, "_dbus_is_a_number" };
extern void __elf_lazy__dbus_is_a_number(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_is_a_number\n___elf_lazy__dbus_is_a_number:\n\tadrp x16, ___elf_lazy_symbol__dbus_is_a_number@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_is_a_number@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_is_a_number = { 0, "_dbus_is_a_number" };
__asm__(".text\n.align 2\n.globl __dbus_is_a_number\n__dbus_is_a_number:\n\tmflr r0\n\tbcl 20, 31, L_dbus_is_a_number$pb\nL_dbus_is_a_number$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_is_a_number-L_dbus_is_a_number$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_is_a_number-L_dbus_is_a_number$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_is_a_number() {
	__asm__(".symbol_resolver __dbus_is_a_number");
#if defined(__arm64__)
	return __elf_lazy__dbus_is_a_number;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_is_a_number");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_alloc_link = { 0, "_dbus_list_alloc_link" };
extern void __elf_lazy__dbus_list_alloc_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_alloc_link\n___elf_lazy__dbus_list_alloc_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_alloc_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_alloc_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_alloc_link = { 0, "_dbus_list_alloc_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_alloc_link\n__dbus_list_alloc_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_alloc_link$pb\nL_dbus_list_alloc_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_alloc_link-L_dbus_list_alloc_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_alloc_link-L_dbus_list_alloc_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_alloc_link() {
	__asm__(".symbol_resolver __dbus_list_alloc_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_alloc_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_alloc_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_append = { 0, "_dbus_list_append" };
extern void __elf_lazy__dbus_list_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_append\n___elf_lazy__dbus_list_append:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_append = { 0, "_dbus_list_append" };
__asm__(".text\n.align 2\n.globl __dbus_list_append\n__dbus_list_append:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_append$pb\nL_dbus_list_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_append-L_dbus_list_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_append-L_dbus_list_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_append() {
	__asm__(".symbol_resolver __dbus_list_append");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_append_link = { 0, "_dbus_list_append_link" };
extern void __elf_lazy__dbus_list_append_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_append_link\n___elf_lazy__dbus_list_append_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_append_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_append_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_append_link = { 0, "_dbus_list_append_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_append_link\n__dbus_list_append_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_append_link$pb\nL_dbus_list_append_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_append_link-L_dbus_list_append_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_append_link-L_dbus_list_append_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_append_link() {
	__asm__(".symbol_resolver __dbus_list_append_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_append_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_append_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_clear = { 0, "_dbus_list_clear" };
extern void __elf_lazy__dbus_list_clear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_clear\n___elf_lazy__dbus_list_clear:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_clear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_clear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_clear = { 0, "_dbus_list_clear" };
__asm__(".text\n.align 2\n.globl __dbus_list_clear\n__dbus_list_clear:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_clear$pb\nL_dbus_list_clear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_clear-L_dbus_list_clear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_clear-L_dbus_list_clear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_clear() {
	__asm__(".symbol_resolver __dbus_list_clear");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_clear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_clear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_clear_full = { 0, "_dbus_list_clear_full" };
extern void __elf_lazy__dbus_list_clear_full(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_clear_full\n___elf_lazy__dbus_list_clear_full:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_clear_full@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_clear_full@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_clear_full = { 0, "_dbus_list_clear_full" };
__asm__(".text\n.align 2\n.globl __dbus_list_clear_full\n__dbus_list_clear_full:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_clear_full$pb\nL_dbus_list_clear_full$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_clear_full-L_dbus_list_clear_full$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_clear_full-L_dbus_list_clear_full$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_clear_full() {
	__asm__(".symbol_resolver __dbus_list_clear_full");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_clear_full;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_clear_full");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_copy = { 0, "_dbus_list_copy" };
extern void __elf_lazy__dbus_list_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_copy\n___elf_lazy__dbus_list_copy:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_copy = { 0, "_dbus_list_copy" };
__asm__(".text\n.align 2\n.globl __dbus_list_copy\n__dbus_list_copy:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_copy$pb\nL_dbus_list_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_copy-L_dbus_list_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_copy-L_dbus_list_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_copy() {
	__asm__(".symbol_resolver __dbus_list_copy");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_find_last = { 0, "_dbus_list_find_last" };
extern void __elf_lazy__dbus_list_find_last(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_find_last\n___elf_lazy__dbus_list_find_last:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_find_last@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_find_last@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_find_last = { 0, "_dbus_list_find_last" };
__asm__(".text\n.align 2\n.globl __dbus_list_find_last\n__dbus_list_find_last:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_find_last$pb\nL_dbus_list_find_last$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_find_last-L_dbus_list_find_last$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_find_last-L_dbus_list_find_last$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_find_last() {
	__asm__(".symbol_resolver __dbus_list_find_last");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_find_last;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_find_last");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_foreach = { 0, "_dbus_list_foreach" };
extern void __elf_lazy__dbus_list_foreach(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_foreach\n___elf_lazy__dbus_list_foreach:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_foreach@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_foreach@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_foreach = { 0, "_dbus_list_foreach" };
__asm__(".text\n.align 2\n.globl __dbus_list_foreach\n__dbus_list_foreach:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_foreach$pb\nL_dbus_list_foreach$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_foreach-L_dbus_list_foreach$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_foreach-L_dbus_list_foreach$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_foreach() {
	__asm__(".symbol_resolver __dbus_list_foreach");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_foreach;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_foreach");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_free_link = { 0, "_dbus_list_free_link" };
extern void __elf_lazy__dbus_list_free_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_free_link\n___elf_lazy__dbus_list_free_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_free_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_free_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_free_link = { 0, "_dbus_list_free_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_free_link\n__dbus_list_free_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_free_link$pb\nL_dbus_list_free_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_free_link-L_dbus_list_free_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_free_link-L_dbus_list_free_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_free_link() {
	__asm__(".symbol_resolver __dbus_list_free_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_free_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_free_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_first = { 0, "_dbus_list_get_first" };
extern void __elf_lazy__dbus_list_get_first(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_first\n___elf_lazy__dbus_list_get_first:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_first@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_first@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_first = { 0, "_dbus_list_get_first" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_first\n__dbus_list_get_first:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_first$pb\nL_dbus_list_get_first$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_first-L_dbus_list_get_first$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_first-L_dbus_list_get_first$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_first() {
	__asm__(".symbol_resolver __dbus_list_get_first");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_first;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_first");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_first_link = { 0, "_dbus_list_get_first_link" };
extern void __elf_lazy__dbus_list_get_first_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_first_link\n___elf_lazy__dbus_list_get_first_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_first_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_first_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_first_link = { 0, "_dbus_list_get_first_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_first_link\n__dbus_list_get_first_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_first_link$pb\nL_dbus_list_get_first_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_first_link-L_dbus_list_get_first_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_first_link-L_dbus_list_get_first_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_first_link() {
	__asm__(".symbol_resolver __dbus_list_get_first_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_first_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_first_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_last = { 0, "_dbus_list_get_last" };
extern void __elf_lazy__dbus_list_get_last(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_last\n___elf_lazy__dbus_list_get_last:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_last@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_last@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_last = { 0, "_dbus_list_get_last" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_last\n__dbus_list_get_last:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_last$pb\nL_dbus_list_get_last$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_last-L_dbus_list_get_last$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_last-L_dbus_list_get_last$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_last() {
	__asm__(".symbol_resolver __dbus_list_get_last");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_last;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_last");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_last_link = { 0, "_dbus_list_get_last_link" };
extern void __elf_lazy__dbus_list_get_last_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_last_link\n___elf_lazy__dbus_list_get_last_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_last_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_last_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_last_link = { 0, "_dbus_list_get_last_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_last_link\n__dbus_list_get_last_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_last_link$pb\nL_dbus_list_get_last_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_last_link-L_dbus_list_get_last_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_last_link-L_dbus_list_get_last_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_last_link() {
	__asm__(".symbol_resolver __dbus_list_get_last_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_last_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_last_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_length = { 0, "_dbus_list_get_length" };
extern void __elf_lazy__dbus_list_get_length(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_length\n___elf_lazy__dbus_list_get_length:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_length@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_length@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_length = { 0, "_dbus_list_get_length" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_length\n__dbus_list_get_length:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_length$pb\nL_dbus_list_get_length$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_length-L_dbus_list_get_length$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_length-L_dbus_list_get_length$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_length() {
	__asm__(".symbol_resolver __dbus_list_get_length");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_length;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_length");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_stats = { 0, "_dbus_list_get_stats" };
extern void __elf_lazy__dbus_list_get_stats(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_get_stats\n___elf_lazy__dbus_list_get_stats:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_get_stats@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_get_stats@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_get_stats = { 0, "_dbus_list_get_stats" };
__asm__(".text\n.align 2\n.globl __dbus_list_get_stats\n__dbus_list_get_stats:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_get_stats$pb\nL_dbus_list_get_stats$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_get_stats-L_dbus_list_get_stats$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_get_stats-L_dbus_list_get_stats$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_get_stats() {
	__asm__(".symbol_resolver __dbus_list_get_stats");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_get_stats;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_get_stats");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_after = { 0, "_dbus_list_insert_after" };
extern void __elf_lazy__dbus_list_insert_after(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_insert_after\n___elf_lazy__dbus_list_insert_after:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_insert_after@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_insert_after@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_after = { 0, "_dbus_list_insert_after" };
__asm__(".text\n.align 2\n.globl __dbus_list_insert_after\n__dbus_list_insert_after:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_insert_after$pb\nL_dbus_list_insert_after$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_insert_after-L_dbus_list_insert_after$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_insert_after-L_dbus_list_insert_after$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_insert_after() {
	__asm__(".symbol_resolver __dbus_list_insert_after");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_insert_after;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_insert_after");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_after_link = { 0, "_dbus_list_insert_after_link" };
extern void __elf_lazy__dbus_list_insert_after_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_insert_after_link\n___elf_lazy__dbus_list_insert_after_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_insert_after_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_insert_after_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_after_link = { 0, "_dbus_list_insert_after_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_insert_after_link\n__dbus_list_insert_after_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_insert_after_link$pb\nL_dbus_list_insert_after_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_insert_after_link-L_dbus_list_insert_after_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_insert_after_link-L_dbus_list_insert_after_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_insert_after_link() {
	__asm__(".symbol_resolver __dbus_list_insert_after_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_insert_after_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_insert_after_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_before_link = { 0, "_dbus_list_insert_before_link" };
extern void __elf_lazy__dbus_list_insert_before_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_insert_before_link\n___elf_lazy__dbus_list_insert_before_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_insert_before_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_insert_before_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_insert_before_link = { 0, "_dbus_list_insert_before_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_insert_before_link\n__dbus_list_insert_before_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_insert_before_link$pb\nL_dbus_list_insert_before_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_insert_before_link-L_dbus_list_insert_before_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_insert_before_link-L_dbus_list_insert_before_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_insert_before_link() {
	__asm__(".symbol_resolver __dbus_list_insert_before_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_insert_before_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_insert_before_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_length_is_one = { 0, "_dbus_list_length_is_one" };
extern void __elf_lazy__dbus_list_length_is_one(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_length_is_one\n___elf_lazy__dbus_list_length_is_one:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_length_is_one@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_length_is_one@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_length_is_one = { 0, "_dbus_list_length_is_one" };
__asm__(".text\n.align 2\n.globl __dbus_list_length_is_one\n__dbus_list_length_is_one:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_length_is_one$pb\nL_dbus_list_length_is_one$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_length_is_one-L_dbus_list_length_is_one$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_length_is_one-L_dbus_list_length_is_one$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_length_is_one() {
	__asm__(".symbol_resolver __dbus_list_length_is_one");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_length_is_one;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_length_is_one");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_first = { 0, "_dbus_list_pop_first" };
extern void __elf_lazy__dbus_list_pop_first(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_pop_first\n___elf_lazy__dbus_list_pop_first:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_pop_first@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_pop_first@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_first = { 0, "_dbus_list_pop_first" };
__asm__(".text\n.align 2\n.globl __dbus_list_pop_first\n__dbus_list_pop_first:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_pop_first$pb\nL_dbus_list_pop_first$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_pop_first-L_dbus_list_pop_first$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_pop_first-L_dbus_list_pop_first$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_pop_first() {
	__asm__(".symbol_resolver __dbus_list_pop_first");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_pop_first;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_pop_first");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_first_link = { 0, "_dbus_list_pop_first_link" };
extern void __elf_lazy__dbus_list_pop_first_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_pop_first_link\n___elf_lazy__dbus_list_pop_first_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_pop_first_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_pop_first_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_first_link = { 0, "_dbus_list_pop_first_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_pop_first_link\n__dbus_list_pop_first_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_pop_first_link$pb\nL_dbus_list_pop_first_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_pop_first_link-L_dbus_list_pop_first_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_pop_first_link-L_dbus_list_pop_first_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_pop_first_link() {
	__asm__(".symbol_resolver __dbus_list_pop_first_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_pop_first_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_pop_first_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_last = { 0, "_dbus_list_pop_last" };
extern void __elf_lazy__dbus_list_pop_last(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_pop_last\n___elf_lazy__dbus_list_pop_last:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_pop_last@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_pop_last@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_pop_last = { 0, "_dbus_list_pop_last" };
__asm__(".text\n.align 2\n.globl __dbus_list_pop_last\n__dbus_list_pop_last:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_pop_last$pb\nL_dbus_list_pop_last$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_pop_last-L_dbus_list_pop_last$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_pop_last-L_dbus_list_pop_last$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_pop_last() {
	__asm__(".symbol_resolver __dbus_list_pop_last");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_pop_last;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_pop_last");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_prepend = { 0, "_dbus_list_prepend" };
extern void __elf_lazy__dbus_list_prepend(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_prepend\n___elf_lazy__dbus_list_prepend:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_prepend@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_prepend@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_prepend = { 0, "_dbus_list_prepend" };
__asm__(".text\n.align 2\n.globl __dbus_list_prepend\n__dbus_list_prepend:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_prepend$pb\nL_dbus_list_prepend$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_prepend-L_dbus_list_prepend$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_prepend-L_dbus_list_prepend$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_prepend() {
	__asm__(".symbol_resolver __dbus_list_prepend");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_prepend;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_prepend");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_prepend_link = { 0, "_dbus_list_prepend_link" };
extern void __elf_lazy__dbus_list_prepend_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_prepend_link\n___elf_lazy__dbus_list_prepend_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_prepend_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_prepend_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_prepend_link = { 0, "_dbus_list_prepend_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_prepend_link\n__dbus_list_prepend_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_prepend_link$pb\nL_dbus_list_prepend_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_prepend_link-L_dbus_list_prepend_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_prepend_link-L_dbus_list_prepend_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_prepend_link() {
	__asm__(".symbol_resolver __dbus_list_prepend_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_prepend_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_prepend_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove = { 0, "_dbus_list_remove" };
extern void __elf_lazy__dbus_list_remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_remove\n___elf_lazy__dbus_list_remove:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove = { 0, "_dbus_list_remove" };
__asm__(".text\n.align 2\n.globl __dbus_list_remove\n__dbus_list_remove:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_remove$pb\nL_dbus_list_remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_remove-L_dbus_list_remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_remove-L_dbus_list_remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_remove() {
	__asm__(".symbol_resolver __dbus_list_remove");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove_last = { 0, "_dbus_list_remove_last" };
extern void __elf_lazy__dbus_list_remove_last(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_remove_last\n___elf_lazy__dbus_list_remove_last:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_remove_last@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_remove_last@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove_last = { 0, "_dbus_list_remove_last" };
__asm__(".text\n.align 2\n.globl __dbus_list_remove_last\n__dbus_list_remove_last:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_remove_last$pb\nL_dbus_list_remove_last$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_remove_last-L_dbus_list_remove_last$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_remove_last-L_dbus_list_remove_last$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_remove_last() {
	__asm__(".symbol_resolver __dbus_list_remove_last");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_remove_last;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_remove_last");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove_link = { 0, "_dbus_list_remove_link" };
extern void __elf_lazy__dbus_list_remove_link(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_remove_link\n___elf_lazy__dbus_list_remove_link:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_remove_link@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_remove_link@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_remove_link = { 0, "_dbus_list_remove_link" };
__asm__(".text\n.align 2\n.globl __dbus_list_remove_link\n__dbus_list_remove_link:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_remove_link$pb\nL_dbus_list_remove_link$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_remove_link-L_dbus_list_remove_link$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_remove_link-L_dbus_list_remove_link$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_remove_link() {
	__asm__(".symbol_resolver __dbus_list_remove_link");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_remove_link;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_remove_link");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_unlink = { 0, "_dbus_list_unlink" };
extern void __elf_lazy__dbus_list_unlink(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_list_unlink\n___elf_lazy__dbus_list_unlink:\n\tadrp x16, ___elf_lazy_symbol__dbus_list_unlink@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_list_unlink@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_list_unlink = { 0, "_dbus_list_unlink" };
__asm__(".text\n.align 2\n.globl __dbus_list_unlink\n__dbus_list_unlink:\n\tmflr r0\n\tbcl 20, 31, L_dbus_list_unlink$pb\nL_dbus_list_unlink$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_list_unlink-L_dbus_list_unlink$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_list_unlink-L_dbus_list_unlink$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_list_unlink() {
	__asm__(".symbol_resolver __dbus_list_unlink");
#if defined(__arm64__)
	return __elf_lazy__dbus_list_unlink;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_list_unlink");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_log = { 0, "_dbus_log" };
extern void __elf_lazy__dbus_log(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_log\n___elf_lazy__dbus_log:\n\tadrp x16, ___elf_lazy_symbol__dbus_log@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_log@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_log = { 0, "_dbus_log" };
__asm__(".text\n.align 2\n.globl __dbus_log\n__dbus_log:\n\tmflr r0\n\tbcl 20, 31, L_dbus_log$pb\nL_dbus_log$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_log-L_dbus_log$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_log-L_dbus_log$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_log() {
	__asm__(".symbol_resolver __dbus_log");
#if defined(__arm64__)
	return __elf_lazy__dbus_log;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_log");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_logv = { 0, "_dbus_logv" };
extern void __elf_lazy__dbus_logv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_logv\n___elf_lazy__dbus_logv:\n\tadrp x16, ___elf_lazy_symbol__dbus_logv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_logv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_logv = { 0, "_dbus_logv" };
__asm__(".text\n.align 2\n.globl __dbus_logv\n__dbus_logv:\n\tmflr r0\n\tbcl 20, 31, L_dbus_logv$pb\nL_dbus_logv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_logv-L_dbus_logv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_logv-L_dbus_logv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_logv() {
	__asm__(".symbol_resolver __dbus_logv");
#if defined(__arm64__)
	return __elf_lazy__dbus_logv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_logv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_lookup_session_address = { 0, "_dbus_lookup_session_address" };
extern void __elf_lazy__dbus_lookup_session_address(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_lookup_session_address\n___elf_lazy__dbus_lookup_session_address:\n\tadrp x16, ___elf_lazy_symbol__dbus_lookup_session_address@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_lookup_session_address@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_lookup_session_address = { 0, "_dbus_lookup_session_address" };
__asm__(".text\n.align 2\n.globl __dbus_lookup_session_address\n__dbus_lookup_session_address:\n\tmflr r0\n\tbcl 20, 31, L_dbus_lookup_session_address$pb\nL_dbus_lookup_session_address$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_lookup_session_address-L_dbus_lookup_session_address$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_lookup_session_address-L_dbus_lookup_session_address$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_lookup_session_address() {
	__asm__(".symbol_resolver __dbus_lookup_session_address");
#if defined(__arm64__)
	return __elf_lazy__dbus_lookup_session_address;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_lookup_session_address");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_byteswap = { 0, "_dbus_marshal_byteswap" };
extern void __elf_lazy__dbus_marshal_byteswap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_marshal_byteswap\n___elf_lazy__dbus_marshal_byteswap:\n\tadrp x16, ___elf_lazy_symbol__dbus_marshal_byteswap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_marshal_byteswap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_byteswap = { 0, "_dbus_marshal_byteswap" };
__asm__(".text\n.align 2\n.globl __dbus_marshal_byteswap\n__dbus_marshal_byteswap:\n\tmflr r0\n\tbcl 20, 31, L_dbus_marshal_byteswap$pb\nL_dbus_marshal_byteswap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_marshal_byteswap-L_dbus_marshal_byteswap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_marshal_byteswap-L_dbus_marshal_byteswap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_marshal_byteswap() {
	__asm__(".symbol_resolver __dbus_marshal_byteswap");
#if defined(__arm64__)
	return __elf_lazy__dbus_marshal_byteswap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_marshal_byteswap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_read_uint32 = { 0, "_dbus_marshal_read_uint32" };
extern void __elf_lazy__dbus_marshal_read_uint32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_marshal_read_uint32\n___elf_lazy__dbus_marshal_read_uint32:\n\tadrp x16, ___elf_lazy_symbol__dbus_marshal_read_uint32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_marshal_read_uint32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_read_uint32 = { 0, "_dbus_marshal_read_uint32" };
__asm__(".text\n.align 2\n.globl __dbus_marshal_read_uint32\n__dbus_marshal_read_uint32:\n\tmflr r0\n\tbcl 20, 31, L_dbus_marshal_read_uint32$pb\nL_dbus_marshal_read_uint32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_marshal_read_uint32-L_dbus_marshal_read_uint32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_marshal_read_uint32-L_dbus_marshal_read_uint32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_marshal_read_uint32() {
	__asm__(".symbol_resolver __dbus_marshal_read_uint32");
#if defined(__arm64__)
	return __elf_lazy__dbus_marshal_read_uint32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_marshal_read_uint32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_set_uint32 = { 0, "_dbus_marshal_set_uint32" };
extern void __elf_lazy__dbus_marshal_set_uint32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_marshal_set_uint32\n___elf_lazy__dbus_marshal_set_uint32:\n\tadrp x16, ___elf_lazy_symbol__dbus_marshal_set_uint32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_marshal_set_uint32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_marshal_set_uint32 = { 0, "_dbus_marshal_set_uint32" };
__asm__(".text\n.align 2\n.globl __dbus_marshal_set_uint32\n__dbus_marshal_set_uint32:\n\tmflr r0\n\tbcl 20, 31, L_dbus_marshal_set_uint32$pb\nL_dbus_marshal_set_uint32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_marshal_set_uint32-L_dbus_marshal_set_uint32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_marshal_set_uint32-L_dbus_marshal_set_uint32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_marshal_set_uint32() {
	__asm__(".symbol_resolver __dbus_marshal_set_uint32");
#if defined(__arm64__)
	return __elf_lazy__dbus_marshal_set_uint32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_marshal_set_uint32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_alloc = { 0, "_dbus_mem_pool_alloc" };
extern void __elf_lazy__dbus_mem_pool_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_mem_pool_alloc\n___elf_lazy__dbus_mem_pool_alloc:\n\tadrp x16, ___elf_lazy_symbol__dbus_mem_pool_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_mem_pool_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_alloc = { 0, "_dbus_mem_pool_alloc" };
__asm__(".text\n.align 2\n.globl __dbus_mem_pool_alloc\n__dbus_mem_pool_alloc:\n\tmflr r0\n\tbcl 20, 31, L_dbus_mem_pool_alloc$pb\nL_dbus_mem_pool_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_mem_pool_alloc-L_dbus_mem_pool_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_mem_pool_alloc-L_dbus_mem_pool_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_mem_pool_alloc() {
	__asm__(".symbol_resolver __dbus_mem_pool_alloc");
#if defined(__arm64__)
	return __elf_lazy__dbus_mem_pool_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_mem_pool_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_dealloc = { 0, "_dbus_mem_pool_dealloc" };
extern void __elf_lazy__dbus_mem_pool_dealloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_mem_pool_dealloc\n___elf_lazy__dbus_mem_pool_dealloc:\n\tadrp x16, ___elf_lazy_symbol__dbus_mem_pool_dealloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_mem_pool_dealloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_dealloc = { 0, "_dbus_mem_pool_dealloc" };
__asm__(".text\n.align 2\n.globl __dbus_mem_pool_dealloc\n__dbus_mem_pool_dealloc:\n\tmflr r0\n\tbcl 20, 31, L_dbus_mem_pool_dealloc$pb\nL_dbus_mem_pool_dealloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_mem_pool_dealloc-L_dbus_mem_pool_dealloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_mem_pool_dealloc-L_dbus_mem_pool_dealloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_mem_pool_dealloc() {
	__asm__(".symbol_resolver __dbus_mem_pool_dealloc");
#if defined(__arm64__)
	return __elf_lazy__dbus_mem_pool_dealloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_mem_pool_dealloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_free = { 0, "_dbus_mem_pool_free" };
extern void __elf_lazy__dbus_mem_pool_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_mem_pool_free\n___elf_lazy__dbus_mem_pool_free:\n\tadrp x16, ___elf_lazy_symbol__dbus_mem_pool_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_mem_pool_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_free = { 0, "_dbus_mem_pool_free" };
__asm__(".text\n.align 2\n.globl __dbus_mem_pool_free\n__dbus_mem_pool_free:\n\tmflr r0\n\tbcl 20, 31, L_dbus_mem_pool_free$pb\nL_dbus_mem_pool_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_mem_pool_free-L_dbus_mem_pool_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_mem_pool_free-L_dbus_mem_pool_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_mem_pool_free() {
	__asm__(".symbol_resolver __dbus_mem_pool_free");
#if defined(__arm64__)
	return __elf_lazy__dbus_mem_pool_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_mem_pool_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_new = { 0, "_dbus_mem_pool_new" };
extern void __elf_lazy__dbus_mem_pool_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_mem_pool_new\n___elf_lazy__dbus_mem_pool_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_mem_pool_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_mem_pool_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_mem_pool_new = { 0, "_dbus_mem_pool_new" };
__asm__(".text\n.align 2\n.globl __dbus_mem_pool_new\n__dbus_mem_pool_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_mem_pool_new$pb\nL_dbus_mem_pool_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_mem_pool_new-L_dbus_mem_pool_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_mem_pool_new-L_dbus_mem_pool_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_mem_pool_new() {
	__asm__(".symbol_resolver __dbus_mem_pool_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_mem_pool_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_mem_pool_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_get_unix_fds = { 0, "_dbus_message_get_unix_fds" };
extern void __elf_lazy__dbus_message_get_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_get_unix_fds\n___elf_lazy__dbus_message_get_unix_fds:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_get_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_get_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_get_unix_fds = { 0, "_dbus_message_get_unix_fds" };
__asm__(".text\n.align 2\n.globl __dbus_message_get_unix_fds\n__dbus_message_get_unix_fds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_get_unix_fds$pb\nL_dbus_message_get_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_get_unix_fds-L_dbus_message_get_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_get_unix_fds-L_dbus_message_get_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_get_unix_fds() {
	__asm__(".symbol_resolver __dbus_message_get_unix_fds");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_get_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_get_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_iter_get_args_valist = { 0, "_dbus_message_iter_get_args_valist" };
extern void __elf_lazy__dbus_message_iter_get_args_valist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_iter_get_args_valist\n___elf_lazy__dbus_message_iter_get_args_valist:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_iter_get_args_valist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_iter_get_args_valist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_iter_get_args_valist = { 0, "_dbus_message_iter_get_args_valist" };
__asm__(".text\n.align 2\n.globl __dbus_message_iter_get_args_valist\n__dbus_message_iter_get_args_valist:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_iter_get_args_valist$pb\nL_dbus_message_iter_get_args_valist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_iter_get_args_valist-L_dbus_message_iter_get_args_valist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_iter_get_args_valist-L_dbus_message_iter_get_args_valist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_iter_get_args_valist() {
	__asm__(".symbol_resolver __dbus_message_iter_get_args_valist");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_iter_get_args_valist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_iter_get_args_valist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_buffer = { 0, "_dbus_message_loader_get_buffer" };
extern void __elf_lazy__dbus_message_loader_get_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_get_buffer\n___elf_lazy__dbus_message_loader_get_buffer:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_get_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_get_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_buffer = { 0, "_dbus_message_loader_get_buffer" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_get_buffer\n__dbus_message_loader_get_buffer:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_get_buffer$pb\nL_dbus_message_loader_get_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_get_buffer-L_dbus_message_loader_get_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_get_buffer-L_dbus_message_loader_get_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_get_buffer() {
	__asm__(".symbol_resolver __dbus_message_loader_get_buffer");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_get_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_get_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_is_corrupted = { 0, "_dbus_message_loader_get_is_corrupted" };
extern void __elf_lazy__dbus_message_loader_get_is_corrupted(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_get_is_corrupted\n___elf_lazy__dbus_message_loader_get_is_corrupted:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_get_is_corrupted@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_get_is_corrupted@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_is_corrupted = { 0, "_dbus_message_loader_get_is_corrupted" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_get_is_corrupted\n__dbus_message_loader_get_is_corrupted:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_get_is_corrupted$pb\nL_dbus_message_loader_get_is_corrupted$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_get_is_corrupted-L_dbus_message_loader_get_is_corrupted$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_get_is_corrupted-L_dbus_message_loader_get_is_corrupted$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_get_is_corrupted() {
	__asm__(".symbol_resolver __dbus_message_loader_get_is_corrupted");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_get_is_corrupted;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_get_is_corrupted");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_max_message_size = { 0, "_dbus_message_loader_get_max_message_size" };
extern void __elf_lazy__dbus_message_loader_get_max_message_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_get_max_message_size\n___elf_lazy__dbus_message_loader_get_max_message_size:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_get_max_message_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_get_max_message_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_max_message_size = { 0, "_dbus_message_loader_get_max_message_size" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_get_max_message_size\n__dbus_message_loader_get_max_message_size:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_get_max_message_size$pb\nL_dbus_message_loader_get_max_message_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_get_max_message_size-L_dbus_message_loader_get_max_message_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_get_max_message_size-L_dbus_message_loader_get_max_message_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_get_max_message_size() {
	__asm__(".symbol_resolver __dbus_message_loader_get_max_message_size");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_get_max_message_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_get_max_message_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_unix_fds = { 0, "_dbus_message_loader_get_unix_fds" };
extern void __elf_lazy__dbus_message_loader_get_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_get_unix_fds\n___elf_lazy__dbus_message_loader_get_unix_fds:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_get_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_get_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_get_unix_fds = { 0, "_dbus_message_loader_get_unix_fds" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_get_unix_fds\n__dbus_message_loader_get_unix_fds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_get_unix_fds$pb\nL_dbus_message_loader_get_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_get_unix_fds-L_dbus_message_loader_get_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_get_unix_fds-L_dbus_message_loader_get_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_get_unix_fds() {
	__asm__(".symbol_resolver __dbus_message_loader_get_unix_fds");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_get_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_get_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_new = { 0, "_dbus_message_loader_new" };
extern void __elf_lazy__dbus_message_loader_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_new\n___elf_lazy__dbus_message_loader_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_new = { 0, "_dbus_message_loader_new" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_new\n__dbus_message_loader_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_new$pb\nL_dbus_message_loader_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_new-L_dbus_message_loader_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_new-L_dbus_message_loader_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_new() {
	__asm__(".symbol_resolver __dbus_message_loader_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_pop_message = { 0, "_dbus_message_loader_pop_message" };
extern void __elf_lazy__dbus_message_loader_pop_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_pop_message\n___elf_lazy__dbus_message_loader_pop_message:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_pop_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_pop_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_pop_message = { 0, "_dbus_message_loader_pop_message" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_pop_message\n__dbus_message_loader_pop_message:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_pop_message$pb\nL_dbus_message_loader_pop_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_pop_message-L_dbus_message_loader_pop_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_pop_message-L_dbus_message_loader_pop_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_pop_message() {
	__asm__(".symbol_resolver __dbus_message_loader_pop_message");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_pop_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_pop_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_queue_messages = { 0, "_dbus_message_loader_queue_messages" };
extern void __elf_lazy__dbus_message_loader_queue_messages(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_queue_messages\n___elf_lazy__dbus_message_loader_queue_messages:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_queue_messages@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_queue_messages@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_queue_messages = { 0, "_dbus_message_loader_queue_messages" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_queue_messages\n__dbus_message_loader_queue_messages:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_queue_messages$pb\nL_dbus_message_loader_queue_messages$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_queue_messages-L_dbus_message_loader_queue_messages$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_queue_messages-L_dbus_message_loader_queue_messages$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_queue_messages() {
	__asm__(".symbol_resolver __dbus_message_loader_queue_messages");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_queue_messages;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_queue_messages");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_ref = { 0, "_dbus_message_loader_ref" };
extern void __elf_lazy__dbus_message_loader_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_ref\n___elf_lazy__dbus_message_loader_ref:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_ref = { 0, "_dbus_message_loader_ref" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_ref\n__dbus_message_loader_ref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_ref$pb\nL_dbus_message_loader_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_ref-L_dbus_message_loader_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_ref-L_dbus_message_loader_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_ref() {
	__asm__(".symbol_resolver __dbus_message_loader_ref");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_return_buffer = { 0, "_dbus_message_loader_return_buffer" };
extern void __elf_lazy__dbus_message_loader_return_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_return_buffer\n___elf_lazy__dbus_message_loader_return_buffer:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_return_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_return_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_return_buffer = { 0, "_dbus_message_loader_return_buffer" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_return_buffer\n__dbus_message_loader_return_buffer:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_return_buffer$pb\nL_dbus_message_loader_return_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_return_buffer-L_dbus_message_loader_return_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_return_buffer-L_dbus_message_loader_return_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_return_buffer() {
	__asm__(".symbol_resolver __dbus_message_loader_return_buffer");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_return_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_return_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_return_unix_fds = { 0, "_dbus_message_loader_return_unix_fds" };
extern void __elf_lazy__dbus_message_loader_return_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_return_unix_fds\n___elf_lazy__dbus_message_loader_return_unix_fds:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_return_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_return_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_return_unix_fds = { 0, "_dbus_message_loader_return_unix_fds" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_return_unix_fds\n__dbus_message_loader_return_unix_fds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_return_unix_fds$pb\nL_dbus_message_loader_return_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_return_unix_fds-L_dbus_message_loader_return_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_return_unix_fds-L_dbus_message_loader_return_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_return_unix_fds() {
	__asm__(".symbol_resolver __dbus_message_loader_return_unix_fds");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_return_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_return_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_unref = { 0, "_dbus_message_loader_unref" };
extern void __elf_lazy__dbus_message_loader_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_loader_unref\n___elf_lazy__dbus_message_loader_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_loader_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_loader_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_loader_unref = { 0, "_dbus_message_loader_unref" };
__asm__(".text\n.align 2\n.globl __dbus_message_loader_unref\n__dbus_message_loader_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_loader_unref$pb\nL_dbus_message_loader_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_loader_unref-L_dbus_message_loader_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_loader_unref-L_dbus_message_loader_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_loader_unref() {
	__asm__(".symbol_resolver __dbus_message_loader_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_loader_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_loader_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_remove_unknown_fields = { 0, "_dbus_message_remove_unknown_fields" };
extern void __elf_lazy__dbus_message_remove_unknown_fields(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_message_remove_unknown_fields\n___elf_lazy__dbus_message_remove_unknown_fields:\n\tadrp x16, ___elf_lazy_symbol__dbus_message_remove_unknown_fields@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_message_remove_unknown_fields@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_message_remove_unknown_fields = { 0, "_dbus_message_remove_unknown_fields" };
__asm__(".text\n.align 2\n.globl __dbus_message_remove_unknown_fields\n__dbus_message_remove_unknown_fields:\n\tmflr r0\n\tbcl 20, 31, L_dbus_message_remove_unknown_fields$pb\nL_dbus_message_remove_unknown_fields$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_message_remove_unknown_fields-L_dbus_message_remove_unknown_fields$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_message_remove_unknown_fields-L_dbus_message_remove_unknown_fields$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_message_remove_unknown_fields() {
	__asm__(".symbol_resolver __dbus_message_remove_unknown_fields");
#if defined(__arm64__)
	return __elf_lazy__dbus_message_remove_unknown_fields;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_message_remove_unknown_fields");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_new_unlocked = { 0, "_dbus_pending_call_new_unlocked" };
extern void __elf_lazy__dbus_pending_call_new_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pending_call_new_unlocked\n___elf_lazy__dbus_pending_call_new_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_pending_call_new_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pending_call_new_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_new_unlocked = { 0, "_dbus_pending_call_new_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_pending_call_new_unlocked\n__dbus_pending_call_new_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pending_call_new_unlocked$pb\nL_dbus_pending_call_new_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pending_call_new_unlocked-L_dbus_pending_call_new_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pending_call_new_unlocked-L_dbus_pending_call_new_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pending_call_new_unlocked() {
	__asm__(".symbol_resolver __dbus_pending_call_new_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_pending_call_new_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pending_call_new_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_ref_unlocked = { 0, "_dbus_pending_call_ref_unlocked" };
extern void __elf_lazy__dbus_pending_call_ref_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pending_call_ref_unlocked\n___elf_lazy__dbus_pending_call_ref_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_pending_call_ref_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pending_call_ref_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_ref_unlocked = { 0, "_dbus_pending_call_ref_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_pending_call_ref_unlocked\n__dbus_pending_call_ref_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pending_call_ref_unlocked$pb\nL_dbus_pending_call_ref_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pending_call_ref_unlocked-L_dbus_pending_call_ref_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pending_call_ref_unlocked-L_dbus_pending_call_ref_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pending_call_ref_unlocked() {
	__asm__(".symbol_resolver __dbus_pending_call_ref_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_pending_call_ref_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pending_call_ref_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_unref_and_unlock = { 0, "_dbus_pending_call_unref_and_unlock" };
extern void __elf_lazy__dbus_pending_call_unref_and_unlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pending_call_unref_and_unlock\n___elf_lazy__dbus_pending_call_unref_and_unlock:\n\tadrp x16, ___elf_lazy_symbol__dbus_pending_call_unref_and_unlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pending_call_unref_and_unlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pending_call_unref_and_unlock = { 0, "_dbus_pending_call_unref_and_unlock" };
__asm__(".text\n.align 2\n.globl __dbus_pending_call_unref_and_unlock\n__dbus_pending_call_unref_and_unlock:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pending_call_unref_and_unlock$pb\nL_dbus_pending_call_unref_and_unlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pending_call_unref_and_unlock-L_dbus_pending_call_unref_and_unlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pending_call_unref_and_unlock-L_dbus_pending_call_unref_and_unlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pending_call_unref_and_unlock() {
	__asm__(".symbol_resolver __dbus_pending_call_unref_and_unlock");
#if defined(__arm64__)
	return __elf_lazy__dbus_pending_call_unref_and_unlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pending_call_unref_and_unlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_close = { 0, "_dbus_pipe_close" };
extern void __elf_lazy__dbus_pipe_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_close\n___elf_lazy__dbus_pipe_close:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_close = { 0, "_dbus_pipe_close" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_close\n__dbus_pipe_close:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_close$pb\nL_dbus_pipe_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_close-L_dbus_pipe_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_close-L_dbus_pipe_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_close() {
	__asm__(".symbol_resolver __dbus_pipe_close");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_init = { 0, "_dbus_pipe_init" };
extern void __elf_lazy__dbus_pipe_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_init\n___elf_lazy__dbus_pipe_init:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_init = { 0, "_dbus_pipe_init" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_init\n__dbus_pipe_init:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_init$pb\nL_dbus_pipe_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_init-L_dbus_pipe_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_init-L_dbus_pipe_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_init() {
	__asm__(".symbol_resolver __dbus_pipe_init");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_init_stdout = { 0, "_dbus_pipe_init_stdout" };
extern void __elf_lazy__dbus_pipe_init_stdout(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_init_stdout\n___elf_lazy__dbus_pipe_init_stdout:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_init_stdout@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_init_stdout@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_init_stdout = { 0, "_dbus_pipe_init_stdout" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_init_stdout\n__dbus_pipe_init_stdout:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_init_stdout$pb\nL_dbus_pipe_init_stdout$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_init_stdout-L_dbus_pipe_init_stdout$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_init_stdout-L_dbus_pipe_init_stdout$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_init_stdout() {
	__asm__(".symbol_resolver __dbus_pipe_init_stdout");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_init_stdout;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_init_stdout");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_invalidate = { 0, "_dbus_pipe_invalidate" };
extern void __elf_lazy__dbus_pipe_invalidate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_invalidate\n___elf_lazy__dbus_pipe_invalidate:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_invalidate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_invalidate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_invalidate = { 0, "_dbus_pipe_invalidate" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_invalidate\n__dbus_pipe_invalidate:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_invalidate$pb\nL_dbus_pipe_invalidate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_invalidate-L_dbus_pipe_invalidate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_invalidate-L_dbus_pipe_invalidate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_invalidate() {
	__asm__(".symbol_resolver __dbus_pipe_invalidate");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_invalidate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_invalidate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr = { 0, "_dbus_pipe_is_stdout_or_stderr" };
extern void __elf_lazy__dbus_pipe_is_stdout_or_stderr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_is_stdout_or_stderr\n___elf_lazy__dbus_pipe_is_stdout_or_stderr:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr = { 0, "_dbus_pipe_is_stdout_or_stderr" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_is_stdout_or_stderr\n__dbus_pipe_is_stdout_or_stderr:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_is_stdout_or_stderr$pb\nL_dbus_pipe_is_stdout_or_stderr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr-L_dbus_pipe_is_stdout_or_stderr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_is_stdout_or_stderr-L_dbus_pipe_is_stdout_or_stderr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_is_stdout_or_stderr() {
	__asm__(".symbol_resolver __dbus_pipe_is_stdout_or_stderr");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_is_stdout_or_stderr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_is_stdout_or_stderr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_is_valid = { 0, "_dbus_pipe_is_valid" };
extern void __elf_lazy__dbus_pipe_is_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_is_valid\n___elf_lazy__dbus_pipe_is_valid:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_is_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_is_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_is_valid = { 0, "_dbus_pipe_is_valid" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_is_valid\n__dbus_pipe_is_valid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_is_valid$pb\nL_dbus_pipe_is_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_is_valid-L_dbus_pipe_is_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_is_valid-L_dbus_pipe_is_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_is_valid() {
	__asm__(".symbol_resolver __dbus_pipe_is_valid");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_is_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_is_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_write = { 0, "_dbus_pipe_write" };
extern void __elf_lazy__dbus_pipe_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_pipe_write\n___elf_lazy__dbus_pipe_write:\n\tadrp x16, ___elf_lazy_symbol__dbus_pipe_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_pipe_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_pipe_write = { 0, "_dbus_pipe_write" };
__asm__(".text\n.align 2\n.globl __dbus_pipe_write\n__dbus_pipe_write:\n\tmflr r0\n\tbcl 20, 31, L_dbus_pipe_write$pb\nL_dbus_pipe_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_pipe_write-L_dbus_pipe_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_pipe_write-L_dbus_pipe_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_pipe_write() {
	__asm__(".symbol_resolver __dbus_pipe_write");
#if defined(__arm64__)
	return __elf_lazy__dbus_pipe_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_pipe_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_poll = { 0, "_dbus_poll" };
extern void __elf_lazy__dbus_poll(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_poll\n___elf_lazy__dbus_poll:\n\tadrp x16, ___elf_lazy_symbol__dbus_poll@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_poll@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_poll = { 0, "_dbus_poll" };
__asm__(".text\n.align 2\n.globl __dbus_poll\n__dbus_poll:\n\tmflr r0\n\tbcl 20, 31, L_dbus_poll$pb\nL_dbus_poll$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_poll-L_dbus_poll$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_poll-L_dbus_poll$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_poll() {
	__asm__(".symbol_resolver __dbus_poll");
#if defined(__arm64__)
	return __elf_lazy__dbus_poll;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_poll");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_print_backtrace = { 0, "_dbus_print_backtrace" };
extern void __elf_lazy__dbus_print_backtrace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_print_backtrace\n___elf_lazy__dbus_print_backtrace:\n\tadrp x16, ___elf_lazy_symbol__dbus_print_backtrace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_print_backtrace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_print_backtrace = { 0, "_dbus_print_backtrace" };
__asm__(".text\n.align 2\n.globl __dbus_print_backtrace\n__dbus_print_backtrace:\n\tmflr r0\n\tbcl 20, 31, L_dbus_print_backtrace$pb\nL_dbus_print_backtrace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_print_backtrace-L_dbus_print_backtrace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_print_backtrace-L_dbus_print_backtrace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_print_backtrace() {
	__asm__(".symbol_resolver __dbus_print_backtrace");
#if defined(__arm64__)
	return __elf_lazy__dbus_print_backtrace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_print_backtrace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_printf_string_upper_bound = { 0, "_dbus_printf_string_upper_bound" };
extern void __elf_lazy__dbus_printf_string_upper_bound(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_printf_string_upper_bound\n___elf_lazy__dbus_printf_string_upper_bound:\n\tadrp x16, ___elf_lazy_symbol__dbus_printf_string_upper_bound@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_printf_string_upper_bound@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_printf_string_upper_bound = { 0, "_dbus_printf_string_upper_bound" };
__asm__(".text\n.align 2\n.globl __dbus_printf_string_upper_bound\n__dbus_printf_string_upper_bound:\n\tmflr r0\n\tbcl 20, 31, L_dbus_printf_string_upper_bound$pb\nL_dbus_printf_string_upper_bound$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_printf_string_upper_bound-L_dbus_printf_string_upper_bound$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_printf_string_upper_bound-L_dbus_printf_string_upper_bound$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_printf_string_upper_bound() {
	__asm__(".symbol_resolver __dbus_printf_string_upper_bound");
#if defined(__arm64__)
	return __elf_lazy__dbus_printf_string_upper_bound;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_printf_string_upper_bound");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read = { 0, "_dbus_read" };
extern void __elf_lazy__dbus_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_read\n___elf_lazy__dbus_read:\n\tadrp x16, ___elf_lazy_symbol__dbus_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read = { 0, "_dbus_read" };
__asm__(".text\n.align 2\n.globl __dbus_read\n__dbus_read:\n\tmflr r0\n\tbcl 20, 31, L_dbus_read$pb\nL_dbus_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_read-L_dbus_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_read-L_dbus_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_read() {
	__asm__(".symbol_resolver __dbus_read");
#if defined(__arm64__)
	return __elf_lazy__dbus_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read_local_machine_uuid = { 0, "_dbus_read_local_machine_uuid" };
extern void __elf_lazy__dbus_read_local_machine_uuid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_read_local_machine_uuid\n___elf_lazy__dbus_read_local_machine_uuid:\n\tadrp x16, ___elf_lazy_symbol__dbus_read_local_machine_uuid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_read_local_machine_uuid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read_local_machine_uuid = { 0, "_dbus_read_local_machine_uuid" };
__asm__(".text\n.align 2\n.globl __dbus_read_local_machine_uuid\n__dbus_read_local_machine_uuid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_read_local_machine_uuid$pb\nL_dbus_read_local_machine_uuid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_read_local_machine_uuid-L_dbus_read_local_machine_uuid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_read_local_machine_uuid-L_dbus_read_local_machine_uuid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_read_local_machine_uuid() {
	__asm__(".symbol_resolver __dbus_read_local_machine_uuid");
#if defined(__arm64__)
	return __elf_lazy__dbus_read_local_machine_uuid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_read_local_machine_uuid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read_socket = { 0, "_dbus_read_socket" };
extern void __elf_lazy__dbus_read_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_read_socket\n___elf_lazy__dbus_read_socket:\n\tadrp x16, ___elf_lazy_symbol__dbus_read_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_read_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_read_socket = { 0, "_dbus_read_socket" };
__asm__(".text\n.align 2\n.globl __dbus_read_socket\n__dbus_read_socket:\n\tmflr r0\n\tbcl 20, 31, L_dbus_read_socket$pb\nL_dbus_read_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_read_socket-L_dbus_read_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_read_socket-L_dbus_read_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_read_socket() {
	__asm__(".symbol_resolver __dbus_read_socket");
#if defined(__arm64__)
	return __elf_lazy__dbus_read_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_read_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_register_shutdown_func = { 0, "_dbus_register_shutdown_func" };
extern void __elf_lazy__dbus_register_shutdown_func(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_register_shutdown_func\n___elf_lazy__dbus_register_shutdown_func:\n\tadrp x16, ___elf_lazy_symbol__dbus_register_shutdown_func@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_register_shutdown_func@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_register_shutdown_func = { 0, "_dbus_register_shutdown_func" };
__asm__(".text\n.align 2\n.globl __dbus_register_shutdown_func\n__dbus_register_shutdown_func:\n\tmflr r0\n\tbcl 20, 31, L_dbus_register_shutdown_func$pb\nL_dbus_register_shutdown_func$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_register_shutdown_func-L_dbus_register_shutdown_func$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_register_shutdown_func-L_dbus_register_shutdown_func$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_register_shutdown_func() {
	__asm__(".symbol_resolver __dbus_register_shutdown_func");
#if defined(__arm64__)
	return __elf_lazy__dbus_register_shutdown_func;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_register_shutdown_func");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_resolve_pid_fd = { 0, "_dbus_resolve_pid_fd" };
extern void __elf_lazy__dbus_resolve_pid_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_resolve_pid_fd\n___elf_lazy__dbus_resolve_pid_fd:\n\tadrp x16, ___elf_lazy_symbol__dbus_resolve_pid_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_resolve_pid_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_resolve_pid_fd = { 0, "_dbus_resolve_pid_fd" };
__asm__(".text\n.align 2\n.globl __dbus_resolve_pid_fd\n__dbus_resolve_pid_fd:\n\tmflr r0\n\tbcl 20, 31, L_dbus_resolve_pid_fd$pb\nL_dbus_resolve_pid_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_resolve_pid_fd-L_dbus_resolve_pid_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_resolve_pid_fd-L_dbus_resolve_pid_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_resolve_pid_fd() {
	__asm__(".symbol_resolver __dbus_resolve_pid_fd");
#if defined(__arm64__)
	return __elf_lazy__dbus_resolve_pid_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_resolve_pid_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_rmutex_lock = { 0, "_dbus_rmutex_lock" };
extern void __elf_lazy__dbus_rmutex_lock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_rmutex_lock\n___elf_lazy__dbus_rmutex_lock:\n\tadrp x16, ___elf_lazy_symbol__dbus_rmutex_lock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_rmutex_lock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_rmutex_lock = { 0, "_dbus_rmutex_lock" };
__asm__(".text\n.align 2\n.globl __dbus_rmutex_lock\n__dbus_rmutex_lock:\n\tmflr r0\n\tbcl 20, 31, L_dbus_rmutex_lock$pb\nL_dbus_rmutex_lock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_rmutex_lock-L_dbus_rmutex_lock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_rmutex_lock-L_dbus_rmutex_lock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_rmutex_lock() {
	__asm__(".symbol_resolver __dbus_rmutex_lock");
#if defined(__arm64__)
	return __elf_lazy__dbus_rmutex_lock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_rmutex_lock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_rmutex_unlock = { 0, "_dbus_rmutex_unlock" };
extern void __elf_lazy__dbus_rmutex_unlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_rmutex_unlock\n___elf_lazy__dbus_rmutex_unlock:\n\tadrp x16, ___elf_lazy_symbol__dbus_rmutex_unlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_rmutex_unlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_rmutex_unlock = { 0, "_dbus_rmutex_unlock" };
__asm__(".text\n.align 2\n.globl __dbus_rmutex_unlock\n__dbus_rmutex_unlock:\n\tmflr r0\n\tbcl 20, 31, L_dbus_rmutex_unlock$pb\nL_dbus_rmutex_unlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_rmutex_unlock-L_dbus_rmutex_unlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_rmutex_unlock-L_dbus_rmutex_unlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_rmutex_unlock() {
	__asm__(".symbol_resolver __dbus_rmutex_unlock");
#if defined(__arm64__)
	return __elf_lazy__dbus_rmutex_unlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_rmutex_unlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_new_for_tcp_socket = { 0, "_dbus_server_new_for_tcp_socket" };
extern void __elf_lazy__dbus_server_new_for_tcp_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_server_new_for_tcp_socket\n___elf_lazy__dbus_server_new_for_tcp_socket:\n\tadrp x16, ___elf_lazy_symbol__dbus_server_new_for_tcp_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_server_new_for_tcp_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_new_for_tcp_socket = { 0, "_dbus_server_new_for_tcp_socket" };
__asm__(".text\n.align 2\n.globl __dbus_server_new_for_tcp_socket\n__dbus_server_new_for_tcp_socket:\n\tmflr r0\n\tbcl 20, 31, L_dbus_server_new_for_tcp_socket$pb\nL_dbus_server_new_for_tcp_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_server_new_for_tcp_socket-L_dbus_server_new_for_tcp_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_server_new_for_tcp_socket-L_dbus_server_new_for_tcp_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_server_new_for_tcp_socket() {
	__asm__(".symbol_resolver __dbus_server_new_for_tcp_socket");
#if defined(__arm64__)
	return __elf_lazy__dbus_server_new_for_tcp_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_server_new_for_tcp_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_ref_unlocked = { 0, "_dbus_server_ref_unlocked" };
extern void __elf_lazy__dbus_server_ref_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_server_ref_unlocked\n___elf_lazy__dbus_server_ref_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_server_ref_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_server_ref_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_ref_unlocked = { 0, "_dbus_server_ref_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_server_ref_unlocked\n__dbus_server_ref_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_server_ref_unlocked$pb\nL_dbus_server_ref_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_server_ref_unlocked-L_dbus_server_ref_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_server_ref_unlocked-L_dbus_server_ref_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_server_ref_unlocked() {
	__asm__(".symbol_resolver __dbus_server_ref_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_server_ref_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_server_ref_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_toggle_all_watches = { 0, "_dbus_server_toggle_all_watches" };
extern void __elf_lazy__dbus_server_toggle_all_watches(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_server_toggle_all_watches\n___elf_lazy__dbus_server_toggle_all_watches:\n\tadrp x16, ___elf_lazy_symbol__dbus_server_toggle_all_watches@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_server_toggle_all_watches@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_toggle_all_watches = { 0, "_dbus_server_toggle_all_watches" };
__asm__(".text\n.align 2\n.globl __dbus_server_toggle_all_watches\n__dbus_server_toggle_all_watches:\n\tmflr r0\n\tbcl 20, 31, L_dbus_server_toggle_all_watches$pb\nL_dbus_server_toggle_all_watches$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_server_toggle_all_watches-L_dbus_server_toggle_all_watches$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_server_toggle_all_watches-L_dbus_server_toggle_all_watches$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_server_toggle_all_watches() {
	__asm__(".symbol_resolver __dbus_server_toggle_all_watches");
#if defined(__arm64__)
	return __elf_lazy__dbus_server_toggle_all_watches;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_server_toggle_all_watches");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_unref_unlocked = { 0, "_dbus_server_unref_unlocked" };
extern void __elf_lazy__dbus_server_unref_unlocked(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_server_unref_unlocked\n___elf_lazy__dbus_server_unref_unlocked:\n\tadrp x16, ___elf_lazy_symbol__dbus_server_unref_unlocked@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_server_unref_unlocked@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_server_unref_unlocked = { 0, "_dbus_server_unref_unlocked" };
__asm__(".text\n.align 2\n.globl __dbus_server_unref_unlocked\n__dbus_server_unref_unlocked:\n\tmflr r0\n\tbcl 20, 31, L_dbus_server_unref_unlocked$pb\nL_dbus_server_unref_unlocked$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_server_unref_unlocked-L_dbus_server_unref_unlocked$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_server_unref_unlocked-L_dbus_server_unref_unlocked$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_server_unref_unlocked() {
	__asm__(".symbol_resolver __dbus_server_unref_unlocked");
#if defined(__arm64__)
	return __elf_lazy__dbus_server_unref_unlocked;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_server_unref_unlocked");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_set_error_valist = { 0, "_dbus_set_error_valist" };
extern void __elf_lazy__dbus_set_error_valist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_set_error_valist\n___elf_lazy__dbus_set_error_valist:\n\tadrp x16, ___elf_lazy_symbol__dbus_set_error_valist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_set_error_valist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_set_error_valist = { 0, "_dbus_set_error_valist" };
__asm__(".text\n.align 2\n.globl __dbus_set_error_valist\n__dbus_set_error_valist:\n\tmflr r0\n\tbcl 20, 31, L_dbus_set_error_valist$pb\nL_dbus_set_error_valist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_set_error_valist-L_dbus_set_error_valist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_set_error_valist-L_dbus_set_error_valist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_set_error_valist() {
	__asm__(".symbol_resolver __dbus_set_error_valist");
#if defined(__arm64__)
	return __elf_lazy__dbus_set_error_valist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_set_error_valist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_sleep_milliseconds = { 0, "_dbus_sleep_milliseconds" };
extern void __elf_lazy__dbus_sleep_milliseconds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_sleep_milliseconds\n___elf_lazy__dbus_sleep_milliseconds:\n\tadrp x16, ___elf_lazy_symbol__dbus_sleep_milliseconds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_sleep_milliseconds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_sleep_milliseconds = { 0, "_dbus_sleep_milliseconds" };
__asm__(".text\n.align 2\n.globl __dbus_sleep_milliseconds\n__dbus_sleep_milliseconds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_sleep_milliseconds$pb\nL_dbus_sleep_milliseconds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_sleep_milliseconds-L_dbus_sleep_milliseconds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_sleep_milliseconds-L_dbus_sleep_milliseconds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_sleep_milliseconds() {
	__asm__(".symbol_resolver __dbus_sleep_milliseconds");
#if defined(__arm64__)
	return __elf_lazy__dbus_sleep_milliseconds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_sleep_milliseconds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_socketpair = { 0, "_dbus_socketpair" };
extern void __elf_lazy__dbus_socketpair(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_socketpair\n___elf_lazy__dbus_socketpair:\n\tadrp x16, ___elf_lazy_symbol__dbus_socketpair@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_socketpair@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_socketpair = { 0, "_dbus_socketpair" };
__asm__(".text\n.align 2\n.globl __dbus_socketpair\n__dbus_socketpair:\n\tmflr r0\n\tbcl 20, 31, L_dbus_socketpair$pb\nL_dbus_socketpair$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_socketpair-L_dbus_socketpair$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_socketpair-L_dbus_socketpair$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_socketpair() {
	__asm__(".symbol_resolver __dbus_socketpair");
#if defined(__arm64__)
	return __elf_lazy__dbus_socketpair;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_socketpair");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_split_paths_and_append = { 0, "_dbus_split_paths_and_append" };
extern void __elf_lazy__dbus_split_paths_and_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_split_paths_and_append\n___elf_lazy__dbus_split_paths_and_append:\n\tadrp x16, ___elf_lazy_symbol__dbus_split_paths_and_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_split_paths_and_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_split_paths_and_append = { 0, "_dbus_split_paths_and_append" };
__asm__(".text\n.align 2\n.globl __dbus_split_paths_and_append\n__dbus_split_paths_and_append:\n\tmflr r0\n\tbcl 20, 31, L_dbus_split_paths_and_append$pb\nL_dbus_split_paths_and_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_split_paths_and_append-L_dbus_split_paths_and_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_split_paths_and_append-L_dbus_split_paths_and_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_split_paths_and_append() {
	__asm__(".symbol_resolver __dbus_split_paths_and_append");
#if defined(__arm64__)
	return __elf_lazy__dbus_split_paths_and_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_split_paths_and_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strdup = { 0, "_dbus_strdup" };
extern void __elf_lazy__dbus_strdup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_strdup\n___elf_lazy__dbus_strdup:\n\tadrp x16, ___elf_lazy_symbol__dbus_strdup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_strdup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strdup = { 0, "_dbus_strdup" };
__asm__(".text\n.align 2\n.globl __dbus_strdup\n__dbus_strdup:\n\tmflr r0\n\tbcl 20, 31, L_dbus_strdup$pb\nL_dbus_strdup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_strdup-L_dbus_strdup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_strdup-L_dbus_strdup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_strdup() {
	__asm__(".symbol_resolver __dbus_strdup");
#if defined(__arm64__)
	return __elf_lazy__dbus_strdup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_strdup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strerror = { 0, "_dbus_strerror" };
extern void __elf_lazy__dbus_strerror(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_strerror\n___elf_lazy__dbus_strerror:\n\tadrp x16, ___elf_lazy_symbol__dbus_strerror@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_strerror@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strerror = { 0, "_dbus_strerror" };
__asm__(".text\n.align 2\n.globl __dbus_strerror\n__dbus_strerror:\n\tmflr r0\n\tbcl 20, 31, L_dbus_strerror$pb\nL_dbus_strerror$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_strerror-L_dbus_strerror$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_strerror-L_dbus_strerror$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_strerror() {
	__asm__(".symbol_resolver __dbus_strerror");
#if defined(__arm64__)
	return __elf_lazy__dbus_strerror;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_strerror");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strerror_from_errno = { 0, "_dbus_strerror_from_errno" };
extern void __elf_lazy__dbus_strerror_from_errno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_strerror_from_errno\n___elf_lazy__dbus_strerror_from_errno:\n\tadrp x16, ___elf_lazy_symbol__dbus_strerror_from_errno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_strerror_from_errno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_strerror_from_errno = { 0, "_dbus_strerror_from_errno" };
__asm__(".text\n.align 2\n.globl __dbus_strerror_from_errno\n__dbus_strerror_from_errno:\n\tmflr r0\n\tbcl 20, 31, L_dbus_strerror_from_errno$pb\nL_dbus_strerror_from_errno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_strerror_from_errno-L_dbus_strerror_from_errno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_strerror_from_errno-L_dbus_strerror_from_errno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_strerror_from_errno() {
	__asm__(".symbol_resolver __dbus_strerror_from_errno");
#if defined(__arm64__)
	return __elf_lazy__dbus_strerror_from_errno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_strerror_from_errno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append = { 0, "_dbus_string_append" };
extern void __elf_lazy__dbus_string_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append\n___elf_lazy__dbus_string_append:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append = { 0, "_dbus_string_append" };
__asm__(".text\n.align 2\n.globl __dbus_string_append\n__dbus_string_append:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append$pb\nL_dbus_string_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append-L_dbus_string_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append-L_dbus_string_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append() {
	__asm__(".symbol_resolver __dbus_string_append");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_byte = { 0, "_dbus_string_append_byte" };
extern void __elf_lazy__dbus_string_append_byte(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append_byte\n___elf_lazy__dbus_string_append_byte:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append_byte@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append_byte@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_byte = { 0, "_dbus_string_append_byte" };
__asm__(".text\n.align 2\n.globl __dbus_string_append_byte\n__dbus_string_append_byte:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append_byte$pb\nL_dbus_string_append_byte$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append_byte-L_dbus_string_append_byte$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append_byte-L_dbus_string_append_byte$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append_byte() {
	__asm__(".symbol_resolver __dbus_string_append_byte");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append_byte;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append_byte");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_len = { 0, "_dbus_string_append_len" };
extern void __elf_lazy__dbus_string_append_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append_len\n___elf_lazy__dbus_string_append_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_len = { 0, "_dbus_string_append_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_append_len\n__dbus_string_append_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append_len$pb\nL_dbus_string_append_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append_len-L_dbus_string_append_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append_len-L_dbus_string_append_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append_len() {
	__asm__(".symbol_resolver __dbus_string_append_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_printf = { 0, "_dbus_string_append_printf" };
extern void __elf_lazy__dbus_string_append_printf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append_printf\n___elf_lazy__dbus_string_append_printf:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append_printf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append_printf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_printf = { 0, "_dbus_string_append_printf" };
__asm__(".text\n.align 2\n.globl __dbus_string_append_printf\n__dbus_string_append_printf:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append_printf$pb\nL_dbus_string_append_printf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append_printf-L_dbus_string_append_printf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append_printf-L_dbus_string_append_printf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append_printf() {
	__asm__(".symbol_resolver __dbus_string_append_printf");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append_printf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append_printf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_printf_valist = { 0, "_dbus_string_append_printf_valist" };
extern void __elf_lazy__dbus_string_append_printf_valist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append_printf_valist\n___elf_lazy__dbus_string_append_printf_valist:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append_printf_valist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append_printf_valist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_printf_valist = { 0, "_dbus_string_append_printf_valist" };
__asm__(".text\n.align 2\n.globl __dbus_string_append_printf_valist\n__dbus_string_append_printf_valist:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append_printf_valist$pb\nL_dbus_string_append_printf_valist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append_printf_valist-L_dbus_string_append_printf_valist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append_printf_valist-L_dbus_string_append_printf_valist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append_printf_valist() {
	__asm__(".symbol_resolver __dbus_string_append_printf_valist");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append_printf_valist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append_printf_valist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_strings = { 0, "_dbus_string_append_strings" };
extern void __elf_lazy__dbus_string_append_strings(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_append_strings\n___elf_lazy__dbus_string_append_strings:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_append_strings@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_append_strings@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_append_strings = { 0, "_dbus_string_append_strings" };
__asm__(".text\n.align 2\n.globl __dbus_string_append_strings\n__dbus_string_append_strings:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_append_strings$pb\nL_dbus_string_append_strings$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_append_strings-L_dbus_string_append_strings$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_append_strings-L_dbus_string_append_strings$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_append_strings() {
	__asm__(".symbol_resolver __dbus_string_append_strings");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_append_strings;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_append_strings");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_array_contains = { 0, "_dbus_string_array_contains" };
extern void __elf_lazy__dbus_string_array_contains(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_array_contains\n___elf_lazy__dbus_string_array_contains:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_array_contains@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_array_contains@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_array_contains = { 0, "_dbus_string_array_contains" };
__asm__(".text\n.align 2\n.globl __dbus_string_array_contains\n__dbus_string_array_contains:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_array_contains$pb\nL_dbus_string_array_contains$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_array_contains-L_dbus_string_array_contains$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_array_contains-L_dbus_string_array_contains$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_array_contains() {
	__asm__(".symbol_resolver __dbus_string_array_contains");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_array_contains;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_array_contains");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_array_length = { 0, "_dbus_string_array_length" };
extern void __elf_lazy__dbus_string_array_length(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_array_length\n___elf_lazy__dbus_string_array_length:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_array_length@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_array_length@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_array_length = { 0, "_dbus_string_array_length" };
__asm__(".text\n.align 2\n.globl __dbus_string_array_length\n__dbus_string_array_length:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_array_length$pb\nL_dbus_string_array_length$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_array_length-L_dbus_string_array_length$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_array_length-L_dbus_string_array_length$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_array_length() {
	__asm__(".symbol_resolver __dbus_string_array_length");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_array_length;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_array_length");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_chop_white = { 0, "_dbus_string_chop_white" };
extern void __elf_lazy__dbus_string_chop_white(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_chop_white\n___elf_lazy__dbus_string_chop_white:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_chop_white@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_chop_white@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_chop_white = { 0, "_dbus_string_chop_white" };
__asm__(".text\n.align 2\n.globl __dbus_string_chop_white\n__dbus_string_chop_white:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_chop_white$pb\nL_dbus_string_chop_white$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_chop_white-L_dbus_string_chop_white$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_chop_white-L_dbus_string_chop_white$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_chop_white() {
	__asm__(".symbol_resolver __dbus_string_chop_white");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_chop_white;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_chop_white");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_compact = { 0, "_dbus_string_compact" };
extern void __elf_lazy__dbus_string_compact(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_compact\n___elf_lazy__dbus_string_compact:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_compact@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_compact@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_compact = { 0, "_dbus_string_compact" };
__asm__(".text\n.align 2\n.globl __dbus_string_compact\n__dbus_string_compact:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_compact$pb\nL_dbus_string_compact$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_compact-L_dbus_string_compact$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_compact-L_dbus_string_compact$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_compact() {
	__asm__(".symbol_resolver __dbus_string_compact");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_compact;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_compact");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy = { 0, "_dbus_string_copy" };
extern void __elf_lazy__dbus_string_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_copy\n___elf_lazy__dbus_string_copy:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy = { 0, "_dbus_string_copy" };
__asm__(".text\n.align 2\n.globl __dbus_string_copy\n__dbus_string_copy:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_copy$pb\nL_dbus_string_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_copy-L_dbus_string_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_copy-L_dbus_string_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_copy() {
	__asm__(".symbol_resolver __dbus_string_copy");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_data = { 0, "_dbus_string_copy_data" };
extern void __elf_lazy__dbus_string_copy_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_copy_data\n___elf_lazy__dbus_string_copy_data:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_copy_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_copy_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_data = { 0, "_dbus_string_copy_data" };
__asm__(".text\n.align 2\n.globl __dbus_string_copy_data\n__dbus_string_copy_data:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_copy_data$pb\nL_dbus_string_copy_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_copy_data-L_dbus_string_copy_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_copy_data-L_dbus_string_copy_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_copy_data() {
	__asm__(".symbol_resolver __dbus_string_copy_data");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_copy_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_copy_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_len = { 0, "_dbus_string_copy_len" };
extern void __elf_lazy__dbus_string_copy_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_copy_len\n___elf_lazy__dbus_string_copy_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_copy_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_copy_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_len = { 0, "_dbus_string_copy_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_copy_len\n__dbus_string_copy_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_copy_len$pb\nL_dbus_string_copy_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_copy_len-L_dbus_string_copy_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_copy_len-L_dbus_string_copy_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_copy_len() {
	__asm__(".symbol_resolver __dbus_string_copy_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_copy_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_copy_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul = { 0, "_dbus_string_copy_to_buffer_with_nul" };
extern void __elf_lazy__dbus_string_copy_to_buffer_with_nul(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_copy_to_buffer_with_nul\n___elf_lazy__dbus_string_copy_to_buffer_with_nul:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul = { 0, "_dbus_string_copy_to_buffer_with_nul" };
__asm__(".text\n.align 2\n.globl __dbus_string_copy_to_buffer_with_nul\n__dbus_string_copy_to_buffer_with_nul:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_copy_to_buffer_with_nul$pb\nL_dbus_string_copy_to_buffer_with_nul$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul-L_dbus_string_copy_to_buffer_with_nul$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_copy_to_buffer_with_nul-L_dbus_string_copy_to_buffer_with_nul$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_copy_to_buffer_with_nul() {
	__asm__(".symbol_resolver __dbus_string_copy_to_buffer_with_nul");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_copy_to_buffer_with_nul;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_copy_to_buffer_with_nul");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_delete = { 0, "_dbus_string_delete" };
extern void __elf_lazy__dbus_string_delete(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_delete\n___elf_lazy__dbus_string_delete:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_delete@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_delete@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_delete = { 0, "_dbus_string_delete" };
__asm__(".text\n.align 2\n.globl __dbus_string_delete\n__dbus_string_delete:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_delete$pb\nL_dbus_string_delete$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_delete-L_dbus_string_delete$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_delete-L_dbus_string_delete$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_delete() {
	__asm__(".symbol_resolver __dbus_string_delete");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_delete;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_delete");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal = { 0, "_dbus_string_equal" };
extern void __elf_lazy__dbus_string_equal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_equal\n___elf_lazy__dbus_string_equal:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_equal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_equal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal = { 0, "_dbus_string_equal" };
__asm__(".text\n.align 2\n.globl __dbus_string_equal\n__dbus_string_equal:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_equal$pb\nL_dbus_string_equal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_equal-L_dbus_string_equal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_equal-L_dbus_string_equal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_equal() {
	__asm__(".symbol_resolver __dbus_string_equal");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_equal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_equal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_c_str = { 0, "_dbus_string_equal_c_str" };
extern void __elf_lazy__dbus_string_equal_c_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_equal_c_str\n___elf_lazy__dbus_string_equal_c_str:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_equal_c_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_equal_c_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_c_str = { 0, "_dbus_string_equal_c_str" };
__asm__(".text\n.align 2\n.globl __dbus_string_equal_c_str\n__dbus_string_equal_c_str:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_equal_c_str$pb\nL_dbus_string_equal_c_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_equal_c_str-L_dbus_string_equal_c_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_equal_c_str-L_dbus_string_equal_c_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_equal_c_str() {
	__asm__(".symbol_resolver __dbus_string_equal_c_str");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_equal_c_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_equal_c_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_len = { 0, "_dbus_string_equal_len" };
extern void __elf_lazy__dbus_string_equal_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_equal_len\n___elf_lazy__dbus_string_equal_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_equal_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_equal_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_len = { 0, "_dbus_string_equal_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_equal_len\n__dbus_string_equal_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_equal_len$pb\nL_dbus_string_equal_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_equal_len-L_dbus_string_equal_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_equal_len-L_dbus_string_equal_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_equal_len() {
	__asm__(".symbol_resolver __dbus_string_equal_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_equal_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_equal_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_substring = { 0, "_dbus_string_equal_substring" };
extern void __elf_lazy__dbus_string_equal_substring(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_equal_substring\n___elf_lazy__dbus_string_equal_substring:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_equal_substring@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_equal_substring@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_equal_substring = { 0, "_dbus_string_equal_substring" };
__asm__(".text\n.align 2\n.globl __dbus_string_equal_substring\n__dbus_string_equal_substring:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_equal_substring$pb\nL_dbus_string_equal_substring$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_equal_substring-L_dbus_string_equal_substring$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_equal_substring-L_dbus_string_equal_substring$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_equal_substring() {
	__asm__(".symbol_resolver __dbus_string_equal_substring");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_equal_substring;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_equal_substring");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find = { 0, "_dbus_string_find" };
extern void __elf_lazy__dbus_string_find(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_find\n___elf_lazy__dbus_string_find:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_find@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_find@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find = { 0, "_dbus_string_find" };
__asm__(".text\n.align 2\n.globl __dbus_string_find\n__dbus_string_find:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_find$pb\nL_dbus_string_find$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_find-L_dbus_string_find$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_find-L_dbus_string_find$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_find() {
	__asm__(".symbol_resolver __dbus_string_find");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_find;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_find");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_blank = { 0, "_dbus_string_find_blank" };
extern void __elf_lazy__dbus_string_find_blank(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_find_blank\n___elf_lazy__dbus_string_find_blank:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_find_blank@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_find_blank@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_blank = { 0, "_dbus_string_find_blank" };
__asm__(".text\n.align 2\n.globl __dbus_string_find_blank\n__dbus_string_find_blank:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_find_blank$pb\nL_dbus_string_find_blank$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_find_blank-L_dbus_string_find_blank$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_find_blank-L_dbus_string_find_blank$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_find_blank() {
	__asm__(".symbol_resolver __dbus_string_find_blank");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_find_blank;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_find_blank");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_eol = { 0, "_dbus_string_find_eol" };
extern void __elf_lazy__dbus_string_find_eol(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_find_eol\n___elf_lazy__dbus_string_find_eol:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_find_eol@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_find_eol@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_eol = { 0, "_dbus_string_find_eol" };
__asm__(".text\n.align 2\n.globl __dbus_string_find_eol\n__dbus_string_find_eol:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_find_eol$pb\nL_dbus_string_find_eol$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_find_eol-L_dbus_string_find_eol$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_find_eol-L_dbus_string_find_eol$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_find_eol() {
	__asm__(".symbol_resolver __dbus_string_find_eol");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_find_eol;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_find_eol");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_to = { 0, "_dbus_string_find_to" };
extern void __elf_lazy__dbus_string_find_to(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_find_to\n___elf_lazy__dbus_string_find_to:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_find_to@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_find_to@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_find_to = { 0, "_dbus_string_find_to" };
__asm__(".text\n.align 2\n.globl __dbus_string_find_to\n__dbus_string_find_to:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_find_to$pb\nL_dbus_string_find_to$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_find_to-L_dbus_string_find_to$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_find_to-L_dbus_string_find_to$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_find_to() {
	__asm__(".symbol_resolver __dbus_string_find_to");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_find_to;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_find_to");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_free = { 0, "_dbus_string_free" };
extern void __elf_lazy__dbus_string_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_free\n___elf_lazy__dbus_string_free:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_free = { 0, "_dbus_string_free" };
__asm__(".text\n.align 2\n.globl __dbus_string_free\n__dbus_string_free:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_free$pb\nL_dbus_string_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_free-L_dbus_string_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_free-L_dbus_string_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_free() {
	__asm__(".symbol_resolver __dbus_string_free");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_get_allocated_size = { 0, "_dbus_string_get_allocated_size" };
extern void __elf_lazy__dbus_string_get_allocated_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_get_allocated_size\n___elf_lazy__dbus_string_get_allocated_size:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_get_allocated_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_get_allocated_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_get_allocated_size = { 0, "_dbus_string_get_allocated_size" };
__asm__(".text\n.align 2\n.globl __dbus_string_get_allocated_size\n__dbus_string_get_allocated_size:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_get_allocated_size$pb\nL_dbus_string_get_allocated_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_get_allocated_size-L_dbus_string_get_allocated_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_get_allocated_size-L_dbus_string_get_allocated_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_get_allocated_size() {
	__asm__(".symbol_resolver __dbus_string_get_allocated_size");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_get_allocated_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_get_allocated_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_get_data_len = { 0, "_dbus_string_get_data_len" };
extern void __elf_lazy__dbus_string_get_data_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_get_data_len\n___elf_lazy__dbus_string_get_data_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_get_data_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_get_data_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_get_data_len = { 0, "_dbus_string_get_data_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_get_data_len\n__dbus_string_get_data_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_get_data_len$pb\nL_dbus_string_get_data_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_get_data_len-L_dbus_string_get_data_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_get_data_len-L_dbus_string_get_data_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_get_data_len() {
	__asm__(".symbol_resolver __dbus_string_get_data_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_get_data_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_get_data_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_hex_decode = { 0, "_dbus_string_hex_decode" };
extern void __elf_lazy__dbus_string_hex_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_hex_decode\n___elf_lazy__dbus_string_hex_decode:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_hex_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_hex_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_hex_decode = { 0, "_dbus_string_hex_decode" };
__asm__(".text\n.align 2\n.globl __dbus_string_hex_decode\n__dbus_string_hex_decode:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_hex_decode$pb\nL_dbus_string_hex_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_hex_decode-L_dbus_string_hex_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_hex_decode-L_dbus_string_hex_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_hex_decode() {
	__asm__(".symbol_resolver __dbus_string_hex_decode");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_hex_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_hex_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_hex_encode = { 0, "_dbus_string_hex_encode" };
extern void __elf_lazy__dbus_string_hex_encode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_hex_encode\n___elf_lazy__dbus_string_hex_encode:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_hex_encode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_hex_encode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_hex_encode = { 0, "_dbus_string_hex_encode" };
__asm__(".text\n.align 2\n.globl __dbus_string_hex_encode\n__dbus_string_hex_encode:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_hex_encode$pb\nL_dbus_string_hex_encode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_hex_encode-L_dbus_string_hex_encode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_hex_encode-L_dbus_string_hex_encode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_hex_encode() {
	__asm__(".symbol_resolver __dbus_string_hex_encode");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_hex_encode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_hex_encode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init = { 0, "_dbus_string_init" };
extern void __elf_lazy__dbus_string_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_init\n___elf_lazy__dbus_string_init:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init = { 0, "_dbus_string_init" };
__asm__(".text\n.align 2\n.globl __dbus_string_init\n__dbus_string_init:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_init$pb\nL_dbus_string_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_init-L_dbus_string_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_init-L_dbus_string_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_init() {
	__asm__(".symbol_resolver __dbus_string_init");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_const = { 0, "_dbus_string_init_const" };
extern void __elf_lazy__dbus_string_init_const(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_init_const\n___elf_lazy__dbus_string_init_const:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_init_const@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_init_const@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_const = { 0, "_dbus_string_init_const" };
__asm__(".text\n.align 2\n.globl __dbus_string_init_const\n__dbus_string_init_const:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_init_const$pb\nL_dbus_string_init_const$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_init_const-L_dbus_string_init_const$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_init_const-L_dbus_string_init_const$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_init_const() {
	__asm__(".symbol_resolver __dbus_string_init_const");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_init_const;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_init_const");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_const_len = { 0, "_dbus_string_init_const_len" };
extern void __elf_lazy__dbus_string_init_const_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_init_const_len\n___elf_lazy__dbus_string_init_const_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_init_const_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_init_const_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_const_len = { 0, "_dbus_string_init_const_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_init_const_len\n__dbus_string_init_const_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_init_const_len$pb\nL_dbus_string_init_const_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_init_const_len-L_dbus_string_init_const_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_init_const_len-L_dbus_string_init_const_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_init_const_len() {
	__asm__(".symbol_resolver __dbus_string_init_const_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_init_const_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_init_const_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_from_string = { 0, "_dbus_string_init_from_string" };
extern void __elf_lazy__dbus_string_init_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_init_from_string\n___elf_lazy__dbus_string_init_from_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_init_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_init_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_from_string = { 0, "_dbus_string_init_from_string" };
__asm__(".text\n.align 2\n.globl __dbus_string_init_from_string\n__dbus_string_init_from_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_init_from_string$pb\nL_dbus_string_init_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_init_from_string-L_dbus_string_init_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_init_from_string-L_dbus_string_init_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_init_from_string() {
	__asm__(".symbol_resolver __dbus_string_init_from_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_init_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_init_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_preallocated = { 0, "_dbus_string_init_preallocated" };
extern void __elf_lazy__dbus_string_init_preallocated(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_init_preallocated\n___elf_lazy__dbus_string_init_preallocated:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_init_preallocated@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_init_preallocated@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_init_preallocated = { 0, "_dbus_string_init_preallocated" };
__asm__(".text\n.align 2\n.globl __dbus_string_init_preallocated\n__dbus_string_init_preallocated:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_init_preallocated$pb\nL_dbus_string_init_preallocated$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_init_preallocated-L_dbus_string_init_preallocated$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_init_preallocated-L_dbus_string_init_preallocated$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_init_preallocated() {
	__asm__(".symbol_resolver __dbus_string_init_preallocated");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_init_preallocated;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_init_preallocated");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_8_aligned = { 0, "_dbus_string_insert_8_aligned" };
extern void __elf_lazy__dbus_string_insert_8_aligned(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_insert_8_aligned\n___elf_lazy__dbus_string_insert_8_aligned:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_insert_8_aligned@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_insert_8_aligned@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_8_aligned = { 0, "_dbus_string_insert_8_aligned" };
__asm__(".text\n.align 2\n.globl __dbus_string_insert_8_aligned\n__dbus_string_insert_8_aligned:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_insert_8_aligned$pb\nL_dbus_string_insert_8_aligned$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_insert_8_aligned-L_dbus_string_insert_8_aligned$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_insert_8_aligned-L_dbus_string_insert_8_aligned$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_insert_8_aligned() {
	__asm__(".symbol_resolver __dbus_string_insert_8_aligned");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_insert_8_aligned;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_insert_8_aligned");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_byte = { 0, "_dbus_string_insert_byte" };
extern void __elf_lazy__dbus_string_insert_byte(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_insert_byte\n___elf_lazy__dbus_string_insert_byte:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_insert_byte@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_insert_byte@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_byte = { 0, "_dbus_string_insert_byte" };
__asm__(".text\n.align 2\n.globl __dbus_string_insert_byte\n__dbus_string_insert_byte:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_insert_byte$pb\nL_dbus_string_insert_byte$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_insert_byte-L_dbus_string_insert_byte$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_insert_byte-L_dbus_string_insert_byte$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_insert_byte() {
	__asm__(".symbol_resolver __dbus_string_insert_byte");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_insert_byte;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_insert_byte");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_bytes = { 0, "_dbus_string_insert_bytes" };
extern void __elf_lazy__dbus_string_insert_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_insert_bytes\n___elf_lazy__dbus_string_insert_bytes:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_insert_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_insert_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_insert_bytes = { 0, "_dbus_string_insert_bytes" };
__asm__(".text\n.align 2\n.globl __dbus_string_insert_bytes\n__dbus_string_insert_bytes:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_insert_bytes$pb\nL_dbus_string_insert_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_insert_bytes-L_dbus_string_insert_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_insert_bytes-L_dbus_string_insert_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_insert_bytes() {
	__asm__(".symbol_resolver __dbus_string_insert_bytes");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_insert_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_insert_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_lengthen = { 0, "_dbus_string_lengthen" };
extern void __elf_lazy__dbus_string_lengthen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_lengthen\n___elf_lazy__dbus_string_lengthen:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_lengthen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_lengthen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_lengthen = { 0, "_dbus_string_lengthen" };
__asm__(".text\n.align 2\n.globl __dbus_string_lengthen\n__dbus_string_lengthen:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_lengthen$pb\nL_dbus_string_lengthen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_lengthen-L_dbus_string_lengthen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_lengthen-L_dbus_string_lengthen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_lengthen() {
	__asm__(".symbol_resolver __dbus_string_lengthen");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_lengthen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_lengthen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_move = { 0, "_dbus_string_move" };
extern void __elf_lazy__dbus_string_move(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_move\n___elf_lazy__dbus_string_move:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_move@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_move@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_move = { 0, "_dbus_string_move" };
__asm__(".text\n.align 2\n.globl __dbus_string_move\n__dbus_string_move:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_move$pb\nL_dbus_string_move$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_move-L_dbus_string_move$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_move-L_dbus_string_move$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_move() {
	__asm__(".symbol_resolver __dbus_string_move");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_move;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_move");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_int = { 0, "_dbus_string_parse_int" };
extern void __elf_lazy__dbus_string_parse_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_parse_int\n___elf_lazy__dbus_string_parse_int:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_parse_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_parse_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_int = { 0, "_dbus_string_parse_int" };
__asm__(".text\n.align 2\n.globl __dbus_string_parse_int\n__dbus_string_parse_int:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_parse_int$pb\nL_dbus_string_parse_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_parse_int-L_dbus_string_parse_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_parse_int-L_dbus_string_parse_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_parse_int() {
	__asm__(".symbol_resolver __dbus_string_parse_int");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_parse_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_parse_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_int64 = { 0, "_dbus_string_parse_int64" };
extern void __elf_lazy__dbus_string_parse_int64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_parse_int64\n___elf_lazy__dbus_string_parse_int64:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_parse_int64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_parse_int64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_int64 = { 0, "_dbus_string_parse_int64" };
__asm__(".text\n.align 2\n.globl __dbus_string_parse_int64\n__dbus_string_parse_int64:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_parse_int64$pb\nL_dbus_string_parse_int64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_parse_int64-L_dbus_string_parse_int64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_parse_int64-L_dbus_string_parse_int64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_parse_int64() {
	__asm__(".symbol_resolver __dbus_string_parse_int64");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_parse_int64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_parse_int64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_uint = { 0, "_dbus_string_parse_uint" };
extern void __elf_lazy__dbus_string_parse_uint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_parse_uint\n___elf_lazy__dbus_string_parse_uint:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_parse_uint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_parse_uint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_parse_uint = { 0, "_dbus_string_parse_uint" };
__asm__(".text\n.align 2\n.globl __dbus_string_parse_uint\n__dbus_string_parse_uint:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_parse_uint$pb\nL_dbus_string_parse_uint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_parse_uint-L_dbus_string_parse_uint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_parse_uint-L_dbus_string_parse_uint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_parse_uint() {
	__asm__(".symbol_resolver __dbus_string_parse_uint");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_parse_uint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_parse_uint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_pop_line = { 0, "_dbus_string_pop_line" };
extern void __elf_lazy__dbus_string_pop_line(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_pop_line\n___elf_lazy__dbus_string_pop_line:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_pop_line@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_pop_line@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_pop_line = { 0, "_dbus_string_pop_line" };
__asm__(".text\n.align 2\n.globl __dbus_string_pop_line\n__dbus_string_pop_line:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_pop_line$pb\nL_dbus_string_pop_line$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_pop_line-L_dbus_string_pop_line$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_pop_line-L_dbus_string_pop_line$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_pop_line() {
	__asm__(".symbol_resolver __dbus_string_pop_line");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_pop_line;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_pop_line");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_replace_len = { 0, "_dbus_string_replace_len" };
extern void __elf_lazy__dbus_string_replace_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_replace_len\n___elf_lazy__dbus_string_replace_len:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_replace_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_replace_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_replace_len = { 0, "_dbus_string_replace_len" };
__asm__(".text\n.align 2\n.globl __dbus_string_replace_len\n__dbus_string_replace_len:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_replace_len$pb\nL_dbus_string_replace_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_replace_len-L_dbus_string_replace_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_replace_len-L_dbus_string_replace_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_replace_len() {
	__asm__(".symbol_resolver __dbus_string_replace_len");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_replace_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_replace_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_set_length = { 0, "_dbus_string_set_length" };
extern void __elf_lazy__dbus_string_set_length(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_set_length\n___elf_lazy__dbus_string_set_length:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_set_length@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_set_length@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_set_length = { 0, "_dbus_string_set_length" };
__asm__(".text\n.align 2\n.globl __dbus_string_set_length\n__dbus_string_set_length:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_set_length$pb\nL_dbus_string_set_length$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_set_length-L_dbus_string_set_length$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_set_length-L_dbus_string_set_length$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_set_length() {
	__asm__(".symbol_resolver __dbus_string_set_length");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_set_length;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_set_length");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_shorten = { 0, "_dbus_string_shorten" };
extern void __elf_lazy__dbus_string_shorten(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_shorten\n___elf_lazy__dbus_string_shorten:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_shorten@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_shorten@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_shorten = { 0, "_dbus_string_shorten" };
__asm__(".text\n.align 2\n.globl __dbus_string_shorten\n__dbus_string_shorten:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_shorten$pb\nL_dbus_string_shorten$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_shorten-L_dbus_string_shorten$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_shorten-L_dbus_string_shorten$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_shorten() {
	__asm__(".symbol_resolver __dbus_string_shorten");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_shorten;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_shorten");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_skip_blank = { 0, "_dbus_string_skip_blank" };
extern void __elf_lazy__dbus_string_skip_blank(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_skip_blank\n___elf_lazy__dbus_string_skip_blank:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_skip_blank@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_skip_blank@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_skip_blank = { 0, "_dbus_string_skip_blank" };
__asm__(".text\n.align 2\n.globl __dbus_string_skip_blank\n__dbus_string_skip_blank:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_skip_blank$pb\nL_dbus_string_skip_blank$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_skip_blank-L_dbus_string_skip_blank$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_skip_blank-L_dbus_string_skip_blank$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_skip_blank() {
	__asm__(".symbol_resolver __dbus_string_skip_blank");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_skip_blank;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_skip_blank");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_skip_white = { 0, "_dbus_string_skip_white" };
extern void __elf_lazy__dbus_string_skip_white(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_skip_white\n___elf_lazy__dbus_string_skip_white:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_skip_white@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_skip_white@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_skip_white = { 0, "_dbus_string_skip_white" };
__asm__(".text\n.align 2\n.globl __dbus_string_skip_white\n__dbus_string_skip_white:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_skip_white$pb\nL_dbus_string_skip_white$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_skip_white-L_dbus_string_skip_white$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_skip_white-L_dbus_string_skip_white$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_skip_white() {
	__asm__(".symbol_resolver __dbus_string_skip_white");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_skip_white;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_skip_white");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_split_on_byte = { 0, "_dbus_string_split_on_byte" };
extern void __elf_lazy__dbus_string_split_on_byte(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_split_on_byte\n___elf_lazy__dbus_string_split_on_byte:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_split_on_byte@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_split_on_byte@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_split_on_byte = { 0, "_dbus_string_split_on_byte" };
__asm__(".text\n.align 2\n.globl __dbus_string_split_on_byte\n__dbus_string_split_on_byte:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_split_on_byte$pb\nL_dbus_string_split_on_byte$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_split_on_byte-L_dbus_string_split_on_byte$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_split_on_byte-L_dbus_string_split_on_byte$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_split_on_byte() {
	__asm__(".symbol_resolver __dbus_string_split_on_byte");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_split_on_byte;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_split_on_byte");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_starts_with_c_str = { 0, "_dbus_string_starts_with_c_str" };
extern void __elf_lazy__dbus_string_starts_with_c_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_starts_with_c_str\n___elf_lazy__dbus_string_starts_with_c_str:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_starts_with_c_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_starts_with_c_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_starts_with_c_str = { 0, "_dbus_string_starts_with_c_str" };
__asm__(".text\n.align 2\n.globl __dbus_string_starts_with_c_str\n__dbus_string_starts_with_c_str:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_starts_with_c_str$pb\nL_dbus_string_starts_with_c_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_starts_with_c_str-L_dbus_string_starts_with_c_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_starts_with_c_str-L_dbus_string_starts_with_c_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_starts_with_c_str() {
	__asm__(".symbol_resolver __dbus_string_starts_with_c_str");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_starts_with_c_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_starts_with_c_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_starts_with_words_c_str = { 0, "_dbus_string_starts_with_words_c_str" };
extern void __elf_lazy__dbus_string_starts_with_words_c_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_starts_with_words_c_str\n___elf_lazy__dbus_string_starts_with_words_c_str:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_starts_with_words_c_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_starts_with_words_c_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_starts_with_words_c_str = { 0, "_dbus_string_starts_with_words_c_str" };
__asm__(".text\n.align 2\n.globl __dbus_string_starts_with_words_c_str\n__dbus_string_starts_with_words_c_str:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_starts_with_words_c_str$pb\nL_dbus_string_starts_with_words_c_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_starts_with_words_c_str-L_dbus_string_starts_with_words_c_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_starts_with_words_c_str-L_dbus_string_starts_with_words_c_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_starts_with_words_c_str() {
	__asm__(".symbol_resolver __dbus_string_starts_with_words_c_str");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_starts_with_words_c_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_starts_with_words_c_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_steal_data = { 0, "_dbus_string_steal_data" };
extern void __elf_lazy__dbus_string_steal_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_steal_data\n___elf_lazy__dbus_string_steal_data:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_steal_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_steal_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_steal_data = { 0, "_dbus_string_steal_data" };
__asm__(".text\n.align 2\n.globl __dbus_string_steal_data\n__dbus_string_steal_data:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_steal_data$pb\nL_dbus_string_steal_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_steal_data-L_dbus_string_steal_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_steal_data-L_dbus_string_steal_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_steal_data() {
	__asm__(".symbol_resolver __dbus_string_steal_data");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_steal_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_steal_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_tolower_ascii = { 0, "_dbus_string_tolower_ascii" };
extern void __elf_lazy__dbus_string_tolower_ascii(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_tolower_ascii\n___elf_lazy__dbus_string_tolower_ascii:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_tolower_ascii@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_tolower_ascii@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_tolower_ascii = { 0, "_dbus_string_tolower_ascii" };
__asm__(".text\n.align 2\n.globl __dbus_string_tolower_ascii\n__dbus_string_tolower_ascii:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_tolower_ascii$pb\nL_dbus_string_tolower_ascii$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_tolower_ascii-L_dbus_string_tolower_ascii$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_tolower_ascii-L_dbus_string_tolower_ascii$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_tolower_ascii() {
	__asm__(".symbol_resolver __dbus_string_tolower_ascii");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_tolower_ascii;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_tolower_ascii");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_toupper_ascii = { 0, "_dbus_string_toupper_ascii" };
extern void __elf_lazy__dbus_string_toupper_ascii(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_toupper_ascii\n___elf_lazy__dbus_string_toupper_ascii:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_toupper_ascii@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_toupper_ascii@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_toupper_ascii = { 0, "_dbus_string_toupper_ascii" };
__asm__(".text\n.align 2\n.globl __dbus_string_toupper_ascii\n__dbus_string_toupper_ascii:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_toupper_ascii$pb\nL_dbus_string_toupper_ascii$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_toupper_ascii-L_dbus_string_toupper_ascii$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_toupper_ascii-L_dbus_string_toupper_ascii$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_toupper_ascii() {
	__asm__(".symbol_resolver __dbus_string_toupper_ascii");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_toupper_ascii;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_toupper_ascii");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_validate_nul = { 0, "_dbus_string_validate_nul" };
extern void __elf_lazy__dbus_string_validate_nul(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_validate_nul\n___elf_lazy__dbus_string_validate_nul:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_validate_nul@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_validate_nul@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_validate_nul = { 0, "_dbus_string_validate_nul" };
__asm__(".text\n.align 2\n.globl __dbus_string_validate_nul\n__dbus_string_validate_nul:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_validate_nul$pb\nL_dbus_string_validate_nul$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_validate_nul-L_dbus_string_validate_nul$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_validate_nul-L_dbus_string_validate_nul$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_validate_nul() {
	__asm__(".symbol_resolver __dbus_string_validate_nul");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_validate_nul;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_validate_nul");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_validate_utf8 = { 0, "_dbus_string_validate_utf8" };
extern void __elf_lazy__dbus_string_validate_utf8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_string_validate_utf8\n___elf_lazy__dbus_string_validate_utf8:\n\tadrp x16, ___elf_lazy_symbol__dbus_string_validate_utf8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_string_validate_utf8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_string_validate_utf8 = { 0, "_dbus_string_validate_utf8" };
__asm__(".text\n.align 2\n.globl __dbus_string_validate_utf8\n__dbus_string_validate_utf8:\n\tmflr r0\n\tbcl 20, 31, L_dbus_string_validate_utf8$pb\nL_dbus_string_validate_utf8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_string_validate_utf8-L_dbus_string_validate_utf8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_string_validate_utf8-L_dbus_string_validate_utf8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_string_validate_utf8() {
	__asm__(".symbol_resolver __dbus_string_validate_utf8");
#if defined(__arm64__)
	return __elf_lazy__dbus_string_validate_utf8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_string_validate_utf8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_disable = { 0, "_dbus_timeout_disable" };
extern void __elf_lazy__dbus_timeout_disable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_disable\n___elf_lazy__dbus_timeout_disable:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_disable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_disable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_disable = { 0, "_dbus_timeout_disable" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_disable\n__dbus_timeout_disable:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_disable$pb\nL_dbus_timeout_disable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_disable-L_dbus_timeout_disable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_disable-L_dbus_timeout_disable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_disable() {
	__asm__(".symbol_resolver __dbus_timeout_disable");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_disable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_disable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_needs_restart = { 0, "_dbus_timeout_needs_restart" };
extern void __elf_lazy__dbus_timeout_needs_restart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_needs_restart\n___elf_lazy__dbus_timeout_needs_restart:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_needs_restart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_needs_restart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_needs_restart = { 0, "_dbus_timeout_needs_restart" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_needs_restart\n__dbus_timeout_needs_restart:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_needs_restart$pb\nL_dbus_timeout_needs_restart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_needs_restart-L_dbus_timeout_needs_restart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_needs_restart-L_dbus_timeout_needs_restart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_needs_restart() {
	__asm__(".symbol_resolver __dbus_timeout_needs_restart");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_needs_restart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_needs_restart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_new = { 0, "_dbus_timeout_new" };
extern void __elf_lazy__dbus_timeout_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_new\n___elf_lazy__dbus_timeout_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_new = { 0, "_dbus_timeout_new" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_new\n__dbus_timeout_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_new$pb\nL_dbus_timeout_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_new-L_dbus_timeout_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_new-L_dbus_timeout_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_new() {
	__asm__(".symbol_resolver __dbus_timeout_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_restart = { 0, "_dbus_timeout_restart" };
extern void __elf_lazy__dbus_timeout_restart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_restart\n___elf_lazy__dbus_timeout_restart:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_restart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_restart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_restart = { 0, "_dbus_timeout_restart" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_restart\n__dbus_timeout_restart:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_restart$pb\nL_dbus_timeout_restart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_restart-L_dbus_timeout_restart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_restart-L_dbus_timeout_restart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_restart() {
	__asm__(".symbol_resolver __dbus_timeout_restart");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_restart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_restart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_restarted = { 0, "_dbus_timeout_restarted" };
extern void __elf_lazy__dbus_timeout_restarted(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_restarted\n___elf_lazy__dbus_timeout_restarted:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_restarted@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_restarted@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_restarted = { 0, "_dbus_timeout_restarted" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_restarted\n__dbus_timeout_restarted:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_restarted$pb\nL_dbus_timeout_restarted$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_restarted-L_dbus_timeout_restarted$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_restarted-L_dbus_timeout_restarted$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_restarted() {
	__asm__(".symbol_resolver __dbus_timeout_restarted");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_restarted;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_restarted");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_unref = { 0, "_dbus_timeout_unref" };
extern void __elf_lazy__dbus_timeout_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_timeout_unref\n___elf_lazy__dbus_timeout_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_timeout_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_timeout_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_timeout_unref = { 0, "_dbus_timeout_unref" };
__asm__(".text\n.align 2\n.globl __dbus_timeout_unref\n__dbus_timeout_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_timeout_unref$pb\nL_dbus_timeout_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_timeout_unref-L_dbus_timeout_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_timeout_unref-L_dbus_timeout_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_timeout_unref() {
	__asm__(".symbol_resolver __dbus_timeout_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_timeout_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_timeout_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_delete = { 0, "_dbus_type_reader_delete" };
extern void __elf_lazy__dbus_type_reader_delete(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_delete\n___elf_lazy__dbus_type_reader_delete:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_delete@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_delete@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_delete = { 0, "_dbus_type_reader_delete" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_delete\n__dbus_type_reader_delete:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_delete$pb\nL_dbus_type_reader_delete$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_delete-L_dbus_type_reader_delete$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_delete-L_dbus_type_reader_delete$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_delete() {
	__asm__(".symbol_resolver __dbus_type_reader_delete");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_delete;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_delete");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_current_type = { 0, "_dbus_type_reader_get_current_type" };
extern void __elf_lazy__dbus_type_reader_get_current_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_get_current_type\n___elf_lazy__dbus_type_reader_get_current_type:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_get_current_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_get_current_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_current_type = { 0, "_dbus_type_reader_get_current_type" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_get_current_type\n__dbus_type_reader_get_current_type:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_get_current_type$pb\nL_dbus_type_reader_get_current_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_get_current_type-L_dbus_type_reader_get_current_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_get_current_type-L_dbus_type_reader_get_current_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_get_current_type() {
	__asm__(".symbol_resolver __dbus_type_reader_get_current_type");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_get_current_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_get_current_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_element_type = { 0, "_dbus_type_reader_get_element_type" };
extern void __elf_lazy__dbus_type_reader_get_element_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_get_element_type\n___elf_lazy__dbus_type_reader_get_element_type:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_get_element_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_get_element_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_element_type = { 0, "_dbus_type_reader_get_element_type" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_get_element_type\n__dbus_type_reader_get_element_type:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_get_element_type$pb\nL_dbus_type_reader_get_element_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_get_element_type-L_dbus_type_reader_get_element_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_get_element_type-L_dbus_type_reader_get_element_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_get_element_type() {
	__asm__(".symbol_resolver __dbus_type_reader_get_element_type");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_get_element_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_get_element_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_signature = { 0, "_dbus_type_reader_get_signature" };
extern void __elf_lazy__dbus_type_reader_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_get_signature\n___elf_lazy__dbus_type_reader_get_signature:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_signature = { 0, "_dbus_type_reader_get_signature" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_get_signature\n__dbus_type_reader_get_signature:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_get_signature$pb\nL_dbus_type_reader_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_get_signature-L_dbus_type_reader_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_get_signature-L_dbus_type_reader_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_get_signature() {
	__asm__(".symbol_resolver __dbus_type_reader_get_signature");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_value_pos = { 0, "_dbus_type_reader_get_value_pos" };
extern void __elf_lazy__dbus_type_reader_get_value_pos(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_get_value_pos\n___elf_lazy__dbus_type_reader_get_value_pos:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_get_value_pos@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_get_value_pos@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_get_value_pos = { 0, "_dbus_type_reader_get_value_pos" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_get_value_pos\n__dbus_type_reader_get_value_pos:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_get_value_pos$pb\nL_dbus_type_reader_get_value_pos$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_get_value_pos-L_dbus_type_reader_get_value_pos$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_get_value_pos-L_dbus_type_reader_get_value_pos$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_get_value_pos() {
	__asm__(".symbol_resolver __dbus_type_reader_get_value_pos");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_get_value_pos;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_get_value_pos");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_init = { 0, "_dbus_type_reader_init" };
extern void __elf_lazy__dbus_type_reader_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_init\n___elf_lazy__dbus_type_reader_init:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_init = { 0, "_dbus_type_reader_init" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_init\n__dbus_type_reader_init:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_init$pb\nL_dbus_type_reader_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_init-L_dbus_type_reader_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_init-L_dbus_type_reader_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_init() {
	__asm__(".symbol_resolver __dbus_type_reader_init");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_init_types_only = { 0, "_dbus_type_reader_init_types_only" };
extern void __elf_lazy__dbus_type_reader_init_types_only(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_init_types_only\n___elf_lazy__dbus_type_reader_init_types_only:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_init_types_only@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_init_types_only@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_init_types_only = { 0, "_dbus_type_reader_init_types_only" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_init_types_only\n__dbus_type_reader_init_types_only:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_init_types_only$pb\nL_dbus_type_reader_init_types_only$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_init_types_only-L_dbus_type_reader_init_types_only$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_init_types_only-L_dbus_type_reader_init_types_only$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_init_types_only() {
	__asm__(".symbol_resolver __dbus_type_reader_init_types_only");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_init_types_only;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_init_types_only");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_next = { 0, "_dbus_type_reader_next" };
extern void __elf_lazy__dbus_type_reader_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_next\n___elf_lazy__dbus_type_reader_next:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_next = { 0, "_dbus_type_reader_next" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_next\n__dbus_type_reader_next:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_next$pb\nL_dbus_type_reader_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_next-L_dbus_type_reader_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_next-L_dbus_type_reader_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_next() {
	__asm__(".symbol_resolver __dbus_type_reader_next");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_read_basic = { 0, "_dbus_type_reader_read_basic" };
extern void __elf_lazy__dbus_type_reader_read_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_read_basic\n___elf_lazy__dbus_type_reader_read_basic:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_read_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_read_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_read_basic = { 0, "_dbus_type_reader_read_basic" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_read_basic\n__dbus_type_reader_read_basic:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_read_basic$pb\nL_dbus_type_reader_read_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_read_basic-L_dbus_type_reader_read_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_read_basic-L_dbus_type_reader_read_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_read_basic() {
	__asm__(".symbol_resolver __dbus_type_reader_read_basic");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_read_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_read_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_read_fixed_multi = { 0, "_dbus_type_reader_read_fixed_multi" };
extern void __elf_lazy__dbus_type_reader_read_fixed_multi(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_read_fixed_multi\n___elf_lazy__dbus_type_reader_read_fixed_multi:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_read_fixed_multi@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_read_fixed_multi@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_read_fixed_multi = { 0, "_dbus_type_reader_read_fixed_multi" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_read_fixed_multi\n__dbus_type_reader_read_fixed_multi:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_read_fixed_multi$pb\nL_dbus_type_reader_read_fixed_multi$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_read_fixed_multi-L_dbus_type_reader_read_fixed_multi$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_read_fixed_multi-L_dbus_type_reader_read_fixed_multi$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_read_fixed_multi() {
	__asm__(".symbol_resolver __dbus_type_reader_read_fixed_multi");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_read_fixed_multi;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_read_fixed_multi");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_recurse = { 0, "_dbus_type_reader_recurse" };
extern void __elf_lazy__dbus_type_reader_recurse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_recurse\n___elf_lazy__dbus_type_reader_recurse:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_recurse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_recurse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_recurse = { 0, "_dbus_type_reader_recurse" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_recurse\n__dbus_type_reader_recurse:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_recurse$pb\nL_dbus_type_reader_recurse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_recurse-L_dbus_type_reader_recurse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_recurse-L_dbus_type_reader_recurse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_recurse() {
	__asm__(".symbol_resolver __dbus_type_reader_recurse");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_recurse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_recurse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_set_basic = { 0, "_dbus_type_reader_set_basic" };
extern void __elf_lazy__dbus_type_reader_set_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_reader_set_basic\n___elf_lazy__dbus_type_reader_set_basic:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_reader_set_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_reader_set_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_reader_set_basic = { 0, "_dbus_type_reader_set_basic" };
__asm__(".text\n.align 2\n.globl __dbus_type_reader_set_basic\n__dbus_type_reader_set_basic:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_reader_set_basic$pb\nL_dbus_type_reader_set_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_reader_set_basic-L_dbus_type_reader_set_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_reader_set_basic-L_dbus_type_reader_set_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_reader_set_basic() {
	__asm__(".symbol_resolver __dbus_type_reader_set_basic");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_reader_set_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_reader_set_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_to_string = { 0, "_dbus_type_to_string" };
extern void __elf_lazy__dbus_type_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_to_string\n___elf_lazy__dbus_type_to_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_to_string = { 0, "_dbus_type_to_string" };
__asm__(".text\n.align 2\n.globl __dbus_type_to_string\n__dbus_type_to_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_to_string$pb\nL_dbus_type_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_to_string-L_dbus_type_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_to_string-L_dbus_type_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_to_string() {
	__asm__(".symbol_resolver __dbus_type_to_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_init = { 0, "_dbus_type_writer_init" };
extern void __elf_lazy__dbus_type_writer_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_init\n___elf_lazy__dbus_type_writer_init:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_init = { 0, "_dbus_type_writer_init" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_init\n__dbus_type_writer_init:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_init$pb\nL_dbus_type_writer_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_init-L_dbus_type_writer_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_init-L_dbus_type_writer_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_init() {
	__asm__(".symbol_resolver __dbus_type_writer_init");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_init_values_only = { 0, "_dbus_type_writer_init_values_only" };
extern void __elf_lazy__dbus_type_writer_init_values_only(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_init_values_only\n___elf_lazy__dbus_type_writer_init_values_only:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_init_values_only@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_init_values_only@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_init_values_only = { 0, "_dbus_type_writer_init_values_only" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_init_values_only\n__dbus_type_writer_init_values_only:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_init_values_only$pb\nL_dbus_type_writer_init_values_only$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_init_values_only-L_dbus_type_writer_init_values_only$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_init_values_only-L_dbus_type_writer_init_values_only$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_init_values_only() {
	__asm__(".symbol_resolver __dbus_type_writer_init_values_only");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_init_values_only;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_init_values_only");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_recurse = { 0, "_dbus_type_writer_recurse" };
extern void __elf_lazy__dbus_type_writer_recurse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_recurse\n___elf_lazy__dbus_type_writer_recurse:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_recurse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_recurse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_recurse = { 0, "_dbus_type_writer_recurse" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_recurse\n__dbus_type_writer_recurse:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_recurse$pb\nL_dbus_type_writer_recurse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_recurse-L_dbus_type_writer_recurse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_recurse-L_dbus_type_writer_recurse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_recurse() {
	__asm__(".symbol_resolver __dbus_type_writer_recurse");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_recurse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_recurse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_unrecurse = { 0, "_dbus_type_writer_unrecurse" };
extern void __elf_lazy__dbus_type_writer_unrecurse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_unrecurse\n___elf_lazy__dbus_type_writer_unrecurse:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_unrecurse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_unrecurse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_unrecurse = { 0, "_dbus_type_writer_unrecurse" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_unrecurse\n__dbus_type_writer_unrecurse:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_unrecurse$pb\nL_dbus_type_writer_unrecurse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_unrecurse-L_dbus_type_writer_unrecurse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_unrecurse-L_dbus_type_writer_unrecurse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_unrecurse() {
	__asm__(".symbol_resolver __dbus_type_writer_unrecurse");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_unrecurse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_unrecurse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_basic = { 0, "_dbus_type_writer_write_basic" };
extern void __elf_lazy__dbus_type_writer_write_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_write_basic\n___elf_lazy__dbus_type_writer_write_basic:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_write_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_write_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_basic = { 0, "_dbus_type_writer_write_basic" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_write_basic\n__dbus_type_writer_write_basic:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_write_basic$pb\nL_dbus_type_writer_write_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_write_basic-L_dbus_type_writer_write_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_write_basic-L_dbus_type_writer_write_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_write_basic() {
	__asm__(".symbol_resolver __dbus_type_writer_write_basic");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_write_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_write_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_fixed_multi = { 0, "_dbus_type_writer_write_fixed_multi" };
extern void __elf_lazy__dbus_type_writer_write_fixed_multi(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_write_fixed_multi\n___elf_lazy__dbus_type_writer_write_fixed_multi:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_write_fixed_multi@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_write_fixed_multi@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_fixed_multi = { 0, "_dbus_type_writer_write_fixed_multi" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_write_fixed_multi\n__dbus_type_writer_write_fixed_multi:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_write_fixed_multi$pb\nL_dbus_type_writer_write_fixed_multi$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_write_fixed_multi-L_dbus_type_writer_write_fixed_multi$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_write_fixed_multi-L_dbus_type_writer_write_fixed_multi$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_write_fixed_multi() {
	__asm__(".symbol_resolver __dbus_type_writer_write_fixed_multi");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_write_fixed_multi;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_write_fixed_multi");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_reader = { 0, "_dbus_type_writer_write_reader" };
extern void __elf_lazy__dbus_type_writer_write_reader(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_type_writer_write_reader\n___elf_lazy__dbus_type_writer_write_reader:\n\tadrp x16, ___elf_lazy_symbol__dbus_type_writer_write_reader@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_type_writer_write_reader@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_type_writer_write_reader = { 0, "_dbus_type_writer_write_reader" };
__asm__(".text\n.align 2\n.globl __dbus_type_writer_write_reader\n__dbus_type_writer_write_reader:\n\tmflr r0\n\tbcl 20, 31, L_dbus_type_writer_write_reader$pb\nL_dbus_type_writer_write_reader$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_type_writer_write_reader-L_dbus_type_writer_write_reader$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_type_writer_write_reader-L_dbus_type_writer_write_reader$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_type_writer_write_reader() {
	__asm__(".symbol_resolver __dbus_type_writer_write_reader");
#if defined(__arm64__)
	return __elf_lazy__dbus_type_writer_write_reader;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_type_writer_write_reader");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_system = { 0, "_dbus_user_database_get_system" };
extern void __elf_lazy__dbus_user_database_get_system(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_get_system\n___elf_lazy__dbus_user_database_get_system:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_get_system@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_get_system@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_system = { 0, "_dbus_user_database_get_system" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_get_system\n__dbus_user_database_get_system:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_get_system$pb\nL_dbus_user_database_get_system$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_get_system-L_dbus_user_database_get_system$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_get_system-L_dbus_user_database_get_system$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_get_system() {
	__asm__(".symbol_resolver __dbus_user_database_get_system");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_get_system;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_get_system");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_uid = { 0, "_dbus_user_database_get_uid" };
extern void __elf_lazy__dbus_user_database_get_uid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_get_uid\n___elf_lazy__dbus_user_database_get_uid:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_get_uid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_get_uid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_uid = { 0, "_dbus_user_database_get_uid" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_get_uid\n__dbus_user_database_get_uid:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_get_uid$pb\nL_dbus_user_database_get_uid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_get_uid-L_dbus_user_database_get_uid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_get_uid-L_dbus_user_database_get_uid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_get_uid() {
	__asm__(".symbol_resolver __dbus_user_database_get_uid");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_get_uid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_get_uid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_username = { 0, "_dbus_user_database_get_username" };
extern void __elf_lazy__dbus_user_database_get_username(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_get_username\n___elf_lazy__dbus_user_database_get_username:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_get_username@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_get_username@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_get_username = { 0, "_dbus_user_database_get_username" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_get_username\n__dbus_user_database_get_username:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_get_username$pb\nL_dbus_user_database_get_username$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_get_username-L_dbus_user_database_get_username$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_get_username-L_dbus_user_database_get_username$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_get_username() {
	__asm__(".symbol_resolver __dbus_user_database_get_username");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_get_username;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_get_username");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_lock_system = { 0, "_dbus_user_database_lock_system" };
extern void __elf_lazy__dbus_user_database_lock_system(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_lock_system\n___elf_lazy__dbus_user_database_lock_system:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_lock_system@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_lock_system@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_lock_system = { 0, "_dbus_user_database_lock_system" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_lock_system\n__dbus_user_database_lock_system:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_lock_system$pb\nL_dbus_user_database_lock_system$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_lock_system-L_dbus_user_database_lock_system$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_lock_system-L_dbus_user_database_lock_system$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_lock_system() {
	__asm__(".symbol_resolver __dbus_user_database_lock_system");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_lock_system;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_lock_system");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_lookup = { 0, "_dbus_user_database_lookup" };
extern void __elf_lazy__dbus_user_database_lookup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_lookup\n___elf_lazy__dbus_user_database_lookup:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_lookup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_lookup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_lookup = { 0, "_dbus_user_database_lookup" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_lookup\n__dbus_user_database_lookup:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_lookup$pb\nL_dbus_user_database_lookup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_lookup-L_dbus_user_database_lookup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_lookup-L_dbus_user_database_lookup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_lookup() {
	__asm__(".symbol_resolver __dbus_user_database_lookup");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_lookup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_lookup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_unlock_system = { 0, "_dbus_user_database_unlock_system" };
extern void __elf_lazy__dbus_user_database_unlock_system(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_user_database_unlock_system\n___elf_lazy__dbus_user_database_unlock_system:\n\tadrp x16, ___elf_lazy_symbol__dbus_user_database_unlock_system@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_user_database_unlock_system@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_user_database_unlock_system = { 0, "_dbus_user_database_unlock_system" };
__asm__(".text\n.align 2\n.globl __dbus_user_database_unlock_system\n__dbus_user_database_unlock_system:\n\tmflr r0\n\tbcl 20, 31, L_dbus_user_database_unlock_system$pb\nL_dbus_user_database_unlock_system$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_user_database_unlock_system-L_dbus_user_database_unlock_system$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_user_database_unlock_system-L_dbus_user_database_unlock_system$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_user_database_unlock_system() {
	__asm__(".symbol_resolver __dbus_user_database_unlock_system");
#if defined(__arm64__)
	return __elf_lazy__dbus_user_database_unlock_system;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_user_database_unlock_system");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_username_from_current_process = { 0, "_dbus_username_from_current_process" };
extern void __elf_lazy__dbus_username_from_current_process(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_username_from_current_process\n___elf_lazy__dbus_username_from_current_process:\n\tadrp x16, ___elf_lazy_symbol__dbus_username_from_current_process@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_username_from_current_process@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_username_from_current_process = { 0, "_dbus_username_from_current_process" };
__asm__(".text\n.align 2\n.globl __dbus_username_from_current_process\n__dbus_username_from_current_process:\n\tmflr r0\n\tbcl 20, 31, L_dbus_username_from_current_process$pb\nL_dbus_username_from_current_process$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_username_from_current_process-L_dbus_username_from_current_process$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_username_from_current_process-L_dbus_username_from_current_process$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_username_from_current_process() {
	__asm__(".symbol_resolver __dbus_username_from_current_process");
#if defined(__arm64__)
	return __elf_lazy__dbus_username_from_current_process;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_username_from_current_process");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_uuid_encode = { 0, "_dbus_uuid_encode" };
extern void __elf_lazy__dbus_uuid_encode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_uuid_encode\n___elf_lazy__dbus_uuid_encode:\n\tadrp x16, ___elf_lazy_symbol__dbus_uuid_encode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_uuid_encode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_uuid_encode = { 0, "_dbus_uuid_encode" };
__asm__(".text\n.align 2\n.globl __dbus_uuid_encode\n__dbus_uuid_encode:\n\tmflr r0\n\tbcl 20, 31, L_dbus_uuid_encode$pb\nL_dbus_uuid_encode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_uuid_encode-L_dbus_uuid_encode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_uuid_encode-L_dbus_uuid_encode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_uuid_encode() {
	__asm__(".symbol_resolver __dbus_uuid_encode");
#if defined(__arm64__)
	return __elf_lazy__dbus_uuid_encode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_uuid_encode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_body_with_reason = { 0, "_dbus_validate_body_with_reason" };
extern void __elf_lazy__dbus_validate_body_with_reason(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_body_with_reason\n___elf_lazy__dbus_validate_body_with_reason:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_body_with_reason@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_body_with_reason@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_body_with_reason = { 0, "_dbus_validate_body_with_reason" };
__asm__(".text\n.align 2\n.globl __dbus_validate_body_with_reason\n__dbus_validate_body_with_reason:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_body_with_reason$pb\nL_dbus_validate_body_with_reason$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_body_with_reason-L_dbus_validate_body_with_reason$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_body_with_reason-L_dbus_validate_body_with_reason$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_body_with_reason() {
	__asm__(".symbol_resolver __dbus_validate_body_with_reason");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_body_with_reason;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_body_with_reason");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_bus_name = { 0, "_dbus_validate_bus_name" };
extern void __elf_lazy__dbus_validate_bus_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_bus_name\n___elf_lazy__dbus_validate_bus_name:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_bus_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_bus_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_bus_name = { 0, "_dbus_validate_bus_name" };
__asm__(".text\n.align 2\n.globl __dbus_validate_bus_name\n__dbus_validate_bus_name:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_bus_name$pb\nL_dbus_validate_bus_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_bus_name-L_dbus_validate_bus_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_bus_name-L_dbus_validate_bus_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_bus_name() {
	__asm__(".symbol_resolver __dbus_validate_bus_name");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_bus_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_bus_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_bus_namespace = { 0, "_dbus_validate_bus_namespace" };
extern void __elf_lazy__dbus_validate_bus_namespace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_bus_namespace\n___elf_lazy__dbus_validate_bus_namespace:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_bus_namespace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_bus_namespace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_bus_namespace = { 0, "_dbus_validate_bus_namespace" };
__asm__(".text\n.align 2\n.globl __dbus_validate_bus_namespace\n__dbus_validate_bus_namespace:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_bus_namespace$pb\nL_dbus_validate_bus_namespace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_bus_namespace-L_dbus_validate_bus_namespace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_bus_namespace-L_dbus_validate_bus_namespace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_bus_namespace() {
	__asm__(".symbol_resolver __dbus_validate_bus_namespace");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_bus_namespace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_bus_namespace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_error_name = { 0, "_dbus_validate_error_name" };
extern void __elf_lazy__dbus_validate_error_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_error_name\n___elf_lazy__dbus_validate_error_name:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_error_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_error_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_error_name = { 0, "_dbus_validate_error_name" };
__asm__(".text\n.align 2\n.globl __dbus_validate_error_name\n__dbus_validate_error_name:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_error_name$pb\nL_dbus_validate_error_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_error_name-L_dbus_validate_error_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_error_name-L_dbus_validate_error_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_error_name() {
	__asm__(".symbol_resolver __dbus_validate_error_name");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_error_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_error_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_interface = { 0, "_dbus_validate_interface" };
extern void __elf_lazy__dbus_validate_interface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_interface\n___elf_lazy__dbus_validate_interface:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_interface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_interface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_interface = { 0, "_dbus_validate_interface" };
__asm__(".text\n.align 2\n.globl __dbus_validate_interface\n__dbus_validate_interface:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_interface$pb\nL_dbus_validate_interface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_interface-L_dbus_validate_interface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_interface-L_dbus_validate_interface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_interface() {
	__asm__(".symbol_resolver __dbus_validate_interface");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_interface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_interface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_member = { 0, "_dbus_validate_member" };
extern void __elf_lazy__dbus_validate_member(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_member\n___elf_lazy__dbus_validate_member:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_member@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_member@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_member = { 0, "_dbus_validate_member" };
__asm__(".text\n.align 2\n.globl __dbus_validate_member\n__dbus_validate_member:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_member$pb\nL_dbus_validate_member$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_member-L_dbus_validate_member$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_member-L_dbus_validate_member$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_member() {
	__asm__(".symbol_resolver __dbus_validate_member");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_member;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_member");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_path = { 0, "_dbus_validate_path" };
extern void __elf_lazy__dbus_validate_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_path\n___elf_lazy__dbus_validate_path:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_path = { 0, "_dbus_validate_path" };
__asm__(".text\n.align 2\n.globl __dbus_validate_path\n__dbus_validate_path:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_path$pb\nL_dbus_validate_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_path-L_dbus_validate_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_path-L_dbus_validate_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_path() {
	__asm__(".symbol_resolver __dbus_validate_path");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_signature_with_reason = { 0, "_dbus_validate_signature_with_reason" };
extern void __elf_lazy__dbus_validate_signature_with_reason(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_validate_signature_with_reason\n___elf_lazy__dbus_validate_signature_with_reason:\n\tadrp x16, ___elf_lazy_symbol__dbus_validate_signature_with_reason@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_validate_signature_with_reason@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_validate_signature_with_reason = { 0, "_dbus_validate_signature_with_reason" };
__asm__(".text\n.align 2\n.globl __dbus_validate_signature_with_reason\n__dbus_validate_signature_with_reason:\n\tmflr r0\n\tbcl 20, 31, L_dbus_validate_signature_with_reason$pb\nL_dbus_validate_signature_with_reason$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_validate_signature_with_reason-L_dbus_validate_signature_with_reason$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_validate_signature_with_reason-L_dbus_validate_signature_with_reason$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_validate_signature_with_reason() {
	__asm__(".symbol_resolver __dbus_validate_signature_with_reason");
#if defined(__arm64__)
	return __elf_lazy__dbus_validate_signature_with_reason;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_validate_signature_with_reason");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_free = { 0, "_dbus_variant_free" };
extern void __elf_lazy__dbus_variant_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_free\n___elf_lazy__dbus_variant_free:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_free = { 0, "_dbus_variant_free" };
__asm__(".text\n.align 2\n.globl __dbus_variant_free\n__dbus_variant_free:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_free$pb\nL_dbus_variant_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_free-L_dbus_variant_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_free-L_dbus_variant_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_free() {
	__asm__(".symbol_resolver __dbus_variant_free");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_get_length = { 0, "_dbus_variant_get_length" };
extern void __elf_lazy__dbus_variant_get_length(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_get_length\n___elf_lazy__dbus_variant_get_length:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_get_length@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_get_length@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_get_length = { 0, "_dbus_variant_get_length" };
__asm__(".text\n.align 2\n.globl __dbus_variant_get_length\n__dbus_variant_get_length:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_get_length$pb\nL_dbus_variant_get_length$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_get_length-L_dbus_variant_get_length$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_get_length-L_dbus_variant_get_length$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_get_length() {
	__asm__(".symbol_resolver __dbus_variant_get_length");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_get_length;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_get_length");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_get_signature = { 0, "_dbus_variant_get_signature" };
extern void __elf_lazy__dbus_variant_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_get_signature\n___elf_lazy__dbus_variant_get_signature:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_get_signature = { 0, "_dbus_variant_get_signature" };
__asm__(".text\n.align 2\n.globl __dbus_variant_get_signature\n__dbus_variant_get_signature:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_get_signature$pb\nL_dbus_variant_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_get_signature-L_dbus_variant_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_get_signature-L_dbus_variant_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_get_signature() {
	__asm__(".symbol_resolver __dbus_variant_get_signature");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_peek = { 0, "_dbus_variant_peek" };
extern void __elf_lazy__dbus_variant_peek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_peek\n___elf_lazy__dbus_variant_peek:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_peek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_peek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_peek = { 0, "_dbus_variant_peek" };
__asm__(".text\n.align 2\n.globl __dbus_variant_peek\n__dbus_variant_peek:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_peek$pb\nL_dbus_variant_peek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_peek-L_dbus_variant_peek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_peek-L_dbus_variant_peek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_peek() {
	__asm__(".symbol_resolver __dbus_variant_peek");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_peek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_peek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_read = { 0, "_dbus_variant_read" };
extern void __elf_lazy__dbus_variant_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_read\n___elf_lazy__dbus_variant_read:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_read = { 0, "_dbus_variant_read" };
__asm__(".text\n.align 2\n.globl __dbus_variant_read\n__dbus_variant_read:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_read$pb\nL_dbus_variant_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_read-L_dbus_variant_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_read-L_dbus_variant_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_read() {
	__asm__(".symbol_resolver __dbus_variant_read");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_write = { 0, "_dbus_variant_write" };
extern void __elf_lazy__dbus_variant_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_variant_write\n___elf_lazy__dbus_variant_write:\n\tadrp x16, ___elf_lazy_symbol__dbus_variant_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_variant_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_variant_write = { 0, "_dbus_variant_write" };
__asm__(".text\n.align 2\n.globl __dbus_variant_write\n__dbus_variant_write:\n\tmflr r0\n\tbcl 20, 31, L_dbus_variant_write$pb\nL_dbus_variant_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_variant_write-L_dbus_variant_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_variant_write-L_dbus_variant_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_variant_write() {
	__asm__(".symbol_resolver __dbus_variant_write");
#if defined(__arm64__)
	return __elf_lazy__dbus_variant_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_variant_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_verbose_bytes_of_string = { 0, "_dbus_verbose_bytes_of_string" };
extern void __elf_lazy__dbus_verbose_bytes_of_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_verbose_bytes_of_string\n___elf_lazy__dbus_verbose_bytes_of_string:\n\tadrp x16, ___elf_lazy_symbol__dbus_verbose_bytes_of_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_verbose_bytes_of_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_verbose_bytes_of_string = { 0, "_dbus_verbose_bytes_of_string" };
__asm__(".text\n.align 2\n.globl __dbus_verbose_bytes_of_string\n__dbus_verbose_bytes_of_string:\n\tmflr r0\n\tbcl 20, 31, L_dbus_verbose_bytes_of_string$pb\nL_dbus_verbose_bytes_of_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_verbose_bytes_of_string-L_dbus_verbose_bytes_of_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_verbose_bytes_of_string-L_dbus_verbose_bytes_of_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_verbose_bytes_of_string() {
	__asm__(".symbol_resolver __dbus_verbose_bytes_of_string");
#if defined(__arm64__)
	return __elf_lazy__dbus_verbose_bytes_of_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_verbose_bytes_of_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn = { 0, "_dbus_warn" };
extern void __elf_lazy__dbus_warn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_warn\n___elf_lazy__dbus_warn:\n\tadrp x16, ___elf_lazy_symbol__dbus_warn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_warn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn = { 0, "_dbus_warn" };
__asm__(".text\n.align 2\n.globl __dbus_warn\n__dbus_warn:\n\tmflr r0\n\tbcl 20, 31, L_dbus_warn$pb\nL_dbus_warn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_warn-L_dbus_warn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_warn-L_dbus_warn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_warn() {
	__asm__(".symbol_resolver __dbus_warn");
#if defined(__arm64__)
	return __elf_lazy__dbus_warn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_warn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn_check_failed = { 0, "_dbus_warn_check_failed" };
extern void __elf_lazy__dbus_warn_check_failed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_warn_check_failed\n___elf_lazy__dbus_warn_check_failed:\n\tadrp x16, ___elf_lazy_symbol__dbus_warn_check_failed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_warn_check_failed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn_check_failed = { 0, "_dbus_warn_check_failed" };
__asm__(".text\n.align 2\n.globl __dbus_warn_check_failed\n__dbus_warn_check_failed:\n\tmflr r0\n\tbcl 20, 31, L_dbus_warn_check_failed$pb\nL_dbus_warn_check_failed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_warn_check_failed-L_dbus_warn_check_failed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_warn_check_failed-L_dbus_warn_check_failed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_warn_check_failed() {
	__asm__(".symbol_resolver __dbus_warn_check_failed");
#if defined(__arm64__)
	return __elf_lazy__dbus_warn_check_failed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_warn_check_failed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn_return_if_fail = { 0, "_dbus_warn_return_if_fail" };
extern void __elf_lazy__dbus_warn_return_if_fail(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_warn_return_if_fail\n___elf_lazy__dbus_warn_return_if_fail:\n\tadrp x16, ___elf_lazy_symbol__dbus_warn_return_if_fail@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_warn_return_if_fail@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_warn_return_if_fail = { 0, "_dbus_warn_return_if_fail" };
__asm__(".text\n.align 2\n.globl __dbus_warn_return_if_fail\n__dbus_warn_return_if_fail:\n\tmflr r0\n\tbcl 20, 31, L_dbus_warn_return_if_fail$pb\nL_dbus_warn_return_if_fail$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_warn_return_if_fail-L_dbus_warn_return_if_fail$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_warn_return_if_fail-L_dbus_warn_return_if_fail$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_warn_return_if_fail() {
	__asm__(".symbol_resolver __dbus_warn_return_if_fail");
#if defined(__arm64__)
	return __elf_lazy__dbus_warn_return_if_fail;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_warn_return_if_fail");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_get_oom_last_time = { 0, "_dbus_watch_get_oom_last_time" };
extern void __elf_lazy__dbus_watch_get_oom_last_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_get_oom_last_time\n___elf_lazy__dbus_watch_get_oom_last_time:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_get_oom_last_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_get_oom_last_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_get_oom_last_time = { 0, "_dbus_watch_get_oom_last_time" };
__asm__(".text\n.align 2\n.globl __dbus_watch_get_oom_last_time\n__dbus_watch_get_oom_last_time:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_get_oom_last_time$pb\nL_dbus_watch_get_oom_last_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_get_oom_last_time-L_dbus_watch_get_oom_last_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_get_oom_last_time-L_dbus_watch_get_oom_last_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_get_oom_last_time() {
	__asm__(".symbol_resolver __dbus_watch_get_oom_last_time");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_get_oom_last_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_get_oom_last_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_get_pollable = { 0, "_dbus_watch_get_pollable" };
extern void __elf_lazy__dbus_watch_get_pollable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_get_pollable\n___elf_lazy__dbus_watch_get_pollable:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_get_pollable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_get_pollable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_get_pollable = { 0, "_dbus_watch_get_pollable" };
__asm__(".text\n.align 2\n.globl __dbus_watch_get_pollable\n__dbus_watch_get_pollable:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_get_pollable$pb\nL_dbus_watch_get_pollable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_get_pollable-L_dbus_watch_get_pollable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_get_pollable-L_dbus_watch_get_pollable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_get_pollable() {
	__asm__(".symbol_resolver __dbus_watch_get_pollable");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_get_pollable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_get_pollable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_invalidate = { 0, "_dbus_watch_invalidate" };
extern void __elf_lazy__dbus_watch_invalidate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_invalidate\n___elf_lazy__dbus_watch_invalidate:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_invalidate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_invalidate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_invalidate = { 0, "_dbus_watch_invalidate" };
__asm__(".text\n.align 2\n.globl __dbus_watch_invalidate\n__dbus_watch_invalidate:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_invalidate$pb\nL_dbus_watch_invalidate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_invalidate-L_dbus_watch_invalidate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_invalidate-L_dbus_watch_invalidate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_invalidate() {
	__asm__(".symbol_resolver __dbus_watch_invalidate");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_invalidate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_invalidate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_add_watch = { 0, "_dbus_watch_list_add_watch" };
extern void __elf_lazy__dbus_watch_list_add_watch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_list_add_watch\n___elf_lazy__dbus_watch_list_add_watch:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_list_add_watch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_list_add_watch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_add_watch = { 0, "_dbus_watch_list_add_watch" };
__asm__(".text\n.align 2\n.globl __dbus_watch_list_add_watch\n__dbus_watch_list_add_watch:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_list_add_watch$pb\nL_dbus_watch_list_add_watch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_list_add_watch-L_dbus_watch_list_add_watch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_list_add_watch-L_dbus_watch_list_add_watch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_list_add_watch() {
	__asm__(".symbol_resolver __dbus_watch_list_add_watch");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_list_add_watch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_list_add_watch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_free = { 0, "_dbus_watch_list_free" };
extern void __elf_lazy__dbus_watch_list_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_list_free\n___elf_lazy__dbus_watch_list_free:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_list_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_list_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_free = { 0, "_dbus_watch_list_free" };
__asm__(".text\n.align 2\n.globl __dbus_watch_list_free\n__dbus_watch_list_free:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_list_free$pb\nL_dbus_watch_list_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_list_free-L_dbus_watch_list_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_list_free-L_dbus_watch_list_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_list_free() {
	__asm__(".symbol_resolver __dbus_watch_list_free");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_list_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_list_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_new = { 0, "_dbus_watch_list_new" };
extern void __elf_lazy__dbus_watch_list_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_list_new\n___elf_lazy__dbus_watch_list_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_list_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_list_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_new = { 0, "_dbus_watch_list_new" };
__asm__(".text\n.align 2\n.globl __dbus_watch_list_new\n__dbus_watch_list_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_list_new$pb\nL_dbus_watch_list_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_list_new-L_dbus_watch_list_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_list_new-L_dbus_watch_list_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_list_new() {
	__asm__(".symbol_resolver __dbus_watch_list_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_list_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_list_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_remove_watch = { 0, "_dbus_watch_list_remove_watch" };
extern void __elf_lazy__dbus_watch_list_remove_watch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_list_remove_watch\n___elf_lazy__dbus_watch_list_remove_watch:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_list_remove_watch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_list_remove_watch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_remove_watch = { 0, "_dbus_watch_list_remove_watch" };
__asm__(".text\n.align 2\n.globl __dbus_watch_list_remove_watch\n__dbus_watch_list_remove_watch:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_list_remove_watch$pb\nL_dbus_watch_list_remove_watch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_list_remove_watch-L_dbus_watch_list_remove_watch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_list_remove_watch-L_dbus_watch_list_remove_watch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_list_remove_watch() {
	__asm__(".symbol_resolver __dbus_watch_list_remove_watch");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_list_remove_watch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_list_remove_watch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_set_functions = { 0, "_dbus_watch_list_set_functions" };
extern void __elf_lazy__dbus_watch_list_set_functions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_list_set_functions\n___elf_lazy__dbus_watch_list_set_functions:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_list_set_functions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_list_set_functions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_list_set_functions = { 0, "_dbus_watch_list_set_functions" };
__asm__(".text\n.align 2\n.globl __dbus_watch_list_set_functions\n__dbus_watch_list_set_functions:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_list_set_functions$pb\nL_dbus_watch_list_set_functions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_list_set_functions-L_dbus_watch_list_set_functions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_list_set_functions-L_dbus_watch_list_set_functions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_list_set_functions() {
	__asm__(".symbol_resolver __dbus_watch_list_set_functions");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_list_set_functions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_list_set_functions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_new = { 0, "_dbus_watch_new" };
extern void __elf_lazy__dbus_watch_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_new\n___elf_lazy__dbus_watch_new:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_new = { 0, "_dbus_watch_new" };
__asm__(".text\n.align 2\n.globl __dbus_watch_new\n__dbus_watch_new:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_new$pb\nL_dbus_watch_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_new-L_dbus_watch_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_new-L_dbus_watch_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_new() {
	__asm__(".symbol_resolver __dbus_watch_new");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_ref = { 0, "_dbus_watch_ref" };
extern void __elf_lazy__dbus_watch_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_ref\n___elf_lazy__dbus_watch_ref:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_ref = { 0, "_dbus_watch_ref" };
__asm__(".text\n.align 2\n.globl __dbus_watch_ref\n__dbus_watch_ref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_ref$pb\nL_dbus_watch_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_ref-L_dbus_watch_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_ref-L_dbus_watch_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_ref() {
	__asm__(".symbol_resolver __dbus_watch_ref");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_set_oom_last_time = { 0, "_dbus_watch_set_oom_last_time" };
extern void __elf_lazy__dbus_watch_set_oom_last_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_set_oom_last_time\n___elf_lazy__dbus_watch_set_oom_last_time:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_set_oom_last_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_set_oom_last_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_set_oom_last_time = { 0, "_dbus_watch_set_oom_last_time" };
__asm__(".text\n.align 2\n.globl __dbus_watch_set_oom_last_time\n__dbus_watch_set_oom_last_time:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_set_oom_last_time$pb\nL_dbus_watch_set_oom_last_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_set_oom_last_time-L_dbus_watch_set_oom_last_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_set_oom_last_time-L_dbus_watch_set_oom_last_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_set_oom_last_time() {
	__asm__(".symbol_resolver __dbus_watch_set_oom_last_time");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_set_oom_last_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_set_oom_last_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_unref = { 0, "_dbus_watch_unref" };
extern void __elf_lazy__dbus_watch_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_watch_unref\n___elf_lazy__dbus_watch_unref:\n\tadrp x16, ___elf_lazy_symbol__dbus_watch_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_watch_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_watch_unref = { 0, "_dbus_watch_unref" };
__asm__(".text\n.align 2\n.globl __dbus_watch_unref\n__dbus_watch_unref:\n\tmflr r0\n\tbcl 20, 31, L_dbus_watch_unref$pb\nL_dbus_watch_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_watch_unref-L_dbus_watch_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_watch_unref-L_dbus_watch_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_watch_unref() {
	__asm__(".symbol_resolver __dbus_watch_unref");
#if defined(__arm64__)
	return __elf_lazy__dbus_watch_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_watch_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_write_socket = { 0, "_dbus_write_socket" };
extern void __elf_lazy__dbus_write_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_write_socket\n___elf_lazy__dbus_write_socket:\n\tadrp x16, ___elf_lazy_symbol__dbus_write_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_write_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_write_socket = { 0, "_dbus_write_socket" };
__asm__(".text\n.align 2\n.globl __dbus_write_socket\n__dbus_write_socket:\n\tmflr r0\n\tbcl 20, 31, L_dbus_write_socket$pb\nL_dbus_write_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_write_socket-L_dbus_write_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_write_socket-L_dbus_write_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_write_socket() {
	__asm__(".symbol_resolver __dbus_write_socket");
#if defined(__arm64__)
	return __elf_lazy__dbus_write_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_write_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_write_socket_with_unix_fds = { 0, "_dbus_write_socket_with_unix_fds" };
extern void __elf_lazy__dbus_write_socket_with_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__dbus_write_socket_with_unix_fds\n___elf_lazy__dbus_write_socket_with_unix_fds:\n\tadrp x16, ___elf_lazy_symbol__dbus_write_socket_with_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__dbus_write_socket_with_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__dbus_write_socket_with_unix_fds = { 0, "_dbus_write_socket_with_unix_fds" };
__asm__(".text\n.align 2\n.globl __dbus_write_socket_with_unix_fds\n__dbus_write_socket_with_unix_fds:\n\tmflr r0\n\tbcl 20, 31, L_dbus_write_socket_with_unix_fds$pb\nL_dbus_write_socket_with_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__dbus_write_socket_with_unix_fds-L_dbus_write_socket_with_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__dbus_write_socket_with_unix_fds-L_dbus_write_socket_with_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _dbus_write_socket_with_unix_fds() {
	__asm__(".symbol_resolver __dbus_write_socket_with_unix_fds");
#if defined(__arm64__)
	return __elf_lazy__dbus_write_socket_with_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_write_socket_with_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entries_free = { 0, "dbus_address_entries_free" };
extern void __elf_lazy_dbus_address_entries_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_address_entries_free\n___elf_lazy_dbus_address_entries_free:\n\tadrp x16, ___elf_lazy_symbol_dbus_address_entries_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_address_entries_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entries_free = { 0, "dbus_address_entries_free" };
__asm__(".text\n.align 2\n.globl _dbus_address_entries_free\n_dbus_address_entries_free:\n\tmflr r0\n\tbcl 20, 31, Ldbus_address_entries_free$pb\nLdbus_address_entries_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_address_entries_free-Ldbus_address_entries_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_address_entries_free-Ldbus_address_entries_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_address_entries_free() {
	__asm__(".symbol_resolver _dbus_address_entries_free");
#if defined(__arm64__)
	return __elf_lazy_dbus_address_entries_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_address_entries_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entry_get_method = { 0, "dbus_address_entry_get_method" };
extern void __elf_lazy_dbus_address_entry_get_method(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_address_entry_get_method\n___elf_lazy_dbus_address_entry_get_method:\n\tadrp x16, ___elf_lazy_symbol_dbus_address_entry_get_method@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_address_entry_get_method@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entry_get_method = { 0, "dbus_address_entry_get_method" };
__asm__(".text\n.align 2\n.globl _dbus_address_entry_get_method\n_dbus_address_entry_get_method:\n\tmflr r0\n\tbcl 20, 31, Ldbus_address_entry_get_method$pb\nLdbus_address_entry_get_method$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_address_entry_get_method-Ldbus_address_entry_get_method$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_address_entry_get_method-Ldbus_address_entry_get_method$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_address_entry_get_method() {
	__asm__(".symbol_resolver _dbus_address_entry_get_method");
#if defined(__arm64__)
	return __elf_lazy_dbus_address_entry_get_method;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_address_entry_get_method");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entry_get_value = { 0, "dbus_address_entry_get_value" };
extern void __elf_lazy_dbus_address_entry_get_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_address_entry_get_value\n___elf_lazy_dbus_address_entry_get_value:\n\tadrp x16, ___elf_lazy_symbol_dbus_address_entry_get_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_address_entry_get_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_entry_get_value = { 0, "dbus_address_entry_get_value" };
__asm__(".text\n.align 2\n.globl _dbus_address_entry_get_value\n_dbus_address_entry_get_value:\n\tmflr r0\n\tbcl 20, 31, Ldbus_address_entry_get_value$pb\nLdbus_address_entry_get_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_address_entry_get_value-Ldbus_address_entry_get_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_address_entry_get_value-Ldbus_address_entry_get_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_address_entry_get_value() {
	__asm__(".symbol_resolver _dbus_address_entry_get_value");
#if defined(__arm64__)
	return __elf_lazy_dbus_address_entry_get_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_address_entry_get_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_escape_value = { 0, "dbus_address_escape_value" };
extern void __elf_lazy_dbus_address_escape_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_address_escape_value\n___elf_lazy_dbus_address_escape_value:\n\tadrp x16, ___elf_lazy_symbol_dbus_address_escape_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_address_escape_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_escape_value = { 0, "dbus_address_escape_value" };
__asm__(".text\n.align 2\n.globl _dbus_address_escape_value\n_dbus_address_escape_value:\n\tmflr r0\n\tbcl 20, 31, Ldbus_address_escape_value$pb\nLdbus_address_escape_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_address_escape_value-Ldbus_address_escape_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_address_escape_value-Ldbus_address_escape_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_address_escape_value() {
	__asm__(".symbol_resolver _dbus_address_escape_value");
#if defined(__arm64__)
	return __elf_lazy_dbus_address_escape_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_address_escape_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_unescape_value = { 0, "dbus_address_unescape_value" };
extern void __elf_lazy_dbus_address_unescape_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_address_unescape_value\n___elf_lazy_dbus_address_unescape_value:\n\tadrp x16, ___elf_lazy_symbol_dbus_address_unescape_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_address_unescape_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_address_unescape_value = { 0, "dbus_address_unescape_value" };
__asm__(".text\n.align 2\n.globl _dbus_address_unescape_value\n_dbus_address_unescape_value:\n\tmflr r0\n\tbcl 20, 31, Ldbus_address_unescape_value$pb\nLdbus_address_unescape_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_address_unescape_value-Ldbus_address_unescape_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_address_unescape_value-Ldbus_address_unescape_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_address_unescape_value() {
	__asm__(".symbol_resolver _dbus_address_unescape_value");
#if defined(__arm64__)
	return __elf_lazy_dbus_address_unescape_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_address_unescape_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_add_match = { 0, "dbus_bus_add_match" };
extern void __elf_lazy_dbus_bus_add_match(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_add_match\n___elf_lazy_dbus_bus_add_match:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_add_match@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_add_match@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_add_match = { 0, "dbus_bus_add_match" };
__asm__(".text\n.align 2\n.globl _dbus_bus_add_match\n_dbus_bus_add_match:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_add_match$pb\nLdbus_bus_add_match$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_add_match-Ldbus_bus_add_match$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_add_match-Ldbus_bus_add_match$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_add_match() {
	__asm__(".symbol_resolver _dbus_bus_add_match");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_add_match;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_add_match");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get = { 0, "dbus_bus_get" };
extern void __elf_lazy_dbus_bus_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_get\n___elf_lazy_dbus_bus_get:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get = { 0, "dbus_bus_get" };
__asm__(".text\n.align 2\n.globl _dbus_bus_get\n_dbus_bus_get:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_get$pb\nLdbus_bus_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_get-Ldbus_bus_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_get-Ldbus_bus_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_get() {
	__asm__(".symbol_resolver _dbus_bus_get");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_id = { 0, "dbus_bus_get_id" };
extern void __elf_lazy_dbus_bus_get_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_get_id\n___elf_lazy_dbus_bus_get_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_get_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_get_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_id = { 0, "dbus_bus_get_id" };
__asm__(".text\n.align 2\n.globl _dbus_bus_get_id\n_dbus_bus_get_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_get_id$pb\nLdbus_bus_get_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_get_id-Ldbus_bus_get_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_get_id-Ldbus_bus_get_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_get_id() {
	__asm__(".symbol_resolver _dbus_bus_get_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_get_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_get_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_private = { 0, "dbus_bus_get_private" };
extern void __elf_lazy_dbus_bus_get_private(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_get_private\n___elf_lazy_dbus_bus_get_private:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_get_private@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_get_private@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_private = { 0, "dbus_bus_get_private" };
__asm__(".text\n.align 2\n.globl _dbus_bus_get_private\n_dbus_bus_get_private:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_get_private$pb\nLdbus_bus_get_private$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_get_private-Ldbus_bus_get_private$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_get_private-Ldbus_bus_get_private$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_get_private() {
	__asm__(".symbol_resolver _dbus_bus_get_private");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_get_private;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_get_private");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_unique_name = { 0, "dbus_bus_get_unique_name" };
extern void __elf_lazy_dbus_bus_get_unique_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_get_unique_name\n___elf_lazy_dbus_bus_get_unique_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_get_unique_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_get_unique_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_unique_name = { 0, "dbus_bus_get_unique_name" };
__asm__(".text\n.align 2\n.globl _dbus_bus_get_unique_name\n_dbus_bus_get_unique_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_get_unique_name$pb\nLdbus_bus_get_unique_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_get_unique_name-Ldbus_bus_get_unique_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_get_unique_name-Ldbus_bus_get_unique_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_get_unique_name() {
	__asm__(".symbol_resolver _dbus_bus_get_unique_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_get_unique_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_get_unique_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_unix_user = { 0, "dbus_bus_get_unix_user" };
extern void __elf_lazy_dbus_bus_get_unix_user(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_get_unix_user\n___elf_lazy_dbus_bus_get_unix_user:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_get_unix_user@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_get_unix_user@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_get_unix_user = { 0, "dbus_bus_get_unix_user" };
__asm__(".text\n.align 2\n.globl _dbus_bus_get_unix_user\n_dbus_bus_get_unix_user:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_get_unix_user$pb\nLdbus_bus_get_unix_user$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_get_unix_user-Ldbus_bus_get_unix_user$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_get_unix_user-Ldbus_bus_get_unix_user$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_get_unix_user() {
	__asm__(".symbol_resolver _dbus_bus_get_unix_user");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_get_unix_user;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_get_unix_user");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_name_has_owner = { 0, "dbus_bus_name_has_owner" };
extern void __elf_lazy_dbus_bus_name_has_owner(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_name_has_owner\n___elf_lazy_dbus_bus_name_has_owner:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_name_has_owner@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_name_has_owner@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_name_has_owner = { 0, "dbus_bus_name_has_owner" };
__asm__(".text\n.align 2\n.globl _dbus_bus_name_has_owner\n_dbus_bus_name_has_owner:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_name_has_owner$pb\nLdbus_bus_name_has_owner$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_name_has_owner-Ldbus_bus_name_has_owner$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_name_has_owner-Ldbus_bus_name_has_owner$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_name_has_owner() {
	__asm__(".symbol_resolver _dbus_bus_name_has_owner");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_name_has_owner;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_name_has_owner");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_register = { 0, "dbus_bus_register" };
extern void __elf_lazy_dbus_bus_register(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_register\n___elf_lazy_dbus_bus_register:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_register@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_register@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_register = { 0, "dbus_bus_register" };
__asm__(".text\n.align 2\n.globl _dbus_bus_register\n_dbus_bus_register:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_register$pb\nLdbus_bus_register$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_register-Ldbus_bus_register$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_register-Ldbus_bus_register$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_register() {
	__asm__(".symbol_resolver _dbus_bus_register");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_register;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_register");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_release_name = { 0, "dbus_bus_release_name" };
extern void __elf_lazy_dbus_bus_release_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_release_name\n___elf_lazy_dbus_bus_release_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_release_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_release_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_release_name = { 0, "dbus_bus_release_name" };
__asm__(".text\n.align 2\n.globl _dbus_bus_release_name\n_dbus_bus_release_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_release_name$pb\nLdbus_bus_release_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_release_name-Ldbus_bus_release_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_release_name-Ldbus_bus_release_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_release_name() {
	__asm__(".symbol_resolver _dbus_bus_release_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_release_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_release_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_remove_match = { 0, "dbus_bus_remove_match" };
extern void __elf_lazy_dbus_bus_remove_match(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_remove_match\n___elf_lazy_dbus_bus_remove_match:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_remove_match@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_remove_match@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_remove_match = { 0, "dbus_bus_remove_match" };
__asm__(".text\n.align 2\n.globl _dbus_bus_remove_match\n_dbus_bus_remove_match:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_remove_match$pb\nLdbus_bus_remove_match$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_remove_match-Ldbus_bus_remove_match$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_remove_match-Ldbus_bus_remove_match$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_remove_match() {
	__asm__(".symbol_resolver _dbus_bus_remove_match");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_remove_match;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_remove_match");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_request_name = { 0, "dbus_bus_request_name" };
extern void __elf_lazy_dbus_bus_request_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_request_name\n___elf_lazy_dbus_bus_request_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_request_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_request_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_request_name = { 0, "dbus_bus_request_name" };
__asm__(".text\n.align 2\n.globl _dbus_bus_request_name\n_dbus_bus_request_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_request_name$pb\nLdbus_bus_request_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_request_name-Ldbus_bus_request_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_request_name-Ldbus_bus_request_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_request_name() {
	__asm__(".symbol_resolver _dbus_bus_request_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_request_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_request_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_set_unique_name = { 0, "dbus_bus_set_unique_name" };
extern void __elf_lazy_dbus_bus_set_unique_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_set_unique_name\n___elf_lazy_dbus_bus_set_unique_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_set_unique_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_set_unique_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_set_unique_name = { 0, "dbus_bus_set_unique_name" };
__asm__(".text\n.align 2\n.globl _dbus_bus_set_unique_name\n_dbus_bus_set_unique_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_set_unique_name$pb\nLdbus_bus_set_unique_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_set_unique_name-Ldbus_bus_set_unique_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_set_unique_name-Ldbus_bus_set_unique_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_set_unique_name() {
	__asm__(".symbol_resolver _dbus_bus_set_unique_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_set_unique_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_set_unique_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_start_service_by_name = { 0, "dbus_bus_start_service_by_name" };
extern void __elf_lazy_dbus_bus_start_service_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_bus_start_service_by_name\n___elf_lazy_dbus_bus_start_service_by_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_bus_start_service_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_bus_start_service_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_bus_start_service_by_name = { 0, "dbus_bus_start_service_by_name" };
__asm__(".text\n.align 2\n.globl _dbus_bus_start_service_by_name\n_dbus_bus_start_service_by_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_bus_start_service_by_name$pb\nLdbus_bus_start_service_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_bus_start_service_by_name-Ldbus_bus_start_service_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_bus_start_service_by_name-Ldbus_bus_start_service_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_bus_start_service_by_name() {
	__asm__(".symbol_resolver _dbus_bus_start_service_by_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_bus_start_service_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_bus_start_service_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_add_filter = { 0, "dbus_connection_add_filter" };
extern void __elf_lazy_dbus_connection_add_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_add_filter\n___elf_lazy_dbus_connection_add_filter:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_add_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_add_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_add_filter = { 0, "dbus_connection_add_filter" };
__asm__(".text\n.align 2\n.globl _dbus_connection_add_filter\n_dbus_connection_add_filter:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_add_filter$pb\nLdbus_connection_add_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_add_filter-Ldbus_connection_add_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_add_filter-Ldbus_connection_add_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_add_filter() {
	__asm__(".symbol_resolver _dbus_connection_add_filter");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_add_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_add_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_allocate_data_slot = { 0, "dbus_connection_allocate_data_slot" };
extern void __elf_lazy_dbus_connection_allocate_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_allocate_data_slot\n___elf_lazy_dbus_connection_allocate_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_allocate_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_allocate_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_allocate_data_slot = { 0, "dbus_connection_allocate_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_connection_allocate_data_slot\n_dbus_connection_allocate_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_allocate_data_slot$pb\nLdbus_connection_allocate_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_allocate_data_slot-Ldbus_connection_allocate_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_allocate_data_slot-Ldbus_connection_allocate_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_allocate_data_slot() {
	__asm__(".symbol_resolver _dbus_connection_allocate_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_allocate_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_allocate_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_borrow_message = { 0, "dbus_connection_borrow_message" };
extern void __elf_lazy_dbus_connection_borrow_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_borrow_message\n___elf_lazy_dbus_connection_borrow_message:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_borrow_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_borrow_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_borrow_message = { 0, "dbus_connection_borrow_message" };
__asm__(".text\n.align 2\n.globl _dbus_connection_borrow_message\n_dbus_connection_borrow_message:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_borrow_message$pb\nLdbus_connection_borrow_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_borrow_message-Ldbus_connection_borrow_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_borrow_message-Ldbus_connection_borrow_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_borrow_message() {
	__asm__(".symbol_resolver _dbus_connection_borrow_message");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_borrow_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_borrow_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_can_send_type = { 0, "dbus_connection_can_send_type" };
extern void __elf_lazy_dbus_connection_can_send_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_can_send_type\n___elf_lazy_dbus_connection_can_send_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_can_send_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_can_send_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_can_send_type = { 0, "dbus_connection_can_send_type" };
__asm__(".text\n.align 2\n.globl _dbus_connection_can_send_type\n_dbus_connection_can_send_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_can_send_type$pb\nLdbus_connection_can_send_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_can_send_type-Ldbus_connection_can_send_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_can_send_type-Ldbus_connection_can_send_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_can_send_type() {
	__asm__(".symbol_resolver _dbus_connection_can_send_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_can_send_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_can_send_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_close = { 0, "dbus_connection_close" };
extern void __elf_lazy_dbus_connection_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_close\n___elf_lazy_dbus_connection_close:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_close = { 0, "dbus_connection_close" };
__asm__(".text\n.align 2\n.globl _dbus_connection_close\n_dbus_connection_close:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_close$pb\nLdbus_connection_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_close-Ldbus_connection_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_close-Ldbus_connection_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_close() {
	__asm__(".symbol_resolver _dbus_connection_close");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_dispatch = { 0, "dbus_connection_dispatch" };
extern void __elf_lazy_dbus_connection_dispatch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_dispatch\n___elf_lazy_dbus_connection_dispatch:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_dispatch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_dispatch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_dispatch = { 0, "dbus_connection_dispatch" };
__asm__(".text\n.align 2\n.globl _dbus_connection_dispatch\n_dbus_connection_dispatch:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_dispatch$pb\nLdbus_connection_dispatch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_dispatch-Ldbus_connection_dispatch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_dispatch-Ldbus_connection_dispatch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_dispatch() {
	__asm__(".symbol_resolver _dbus_connection_dispatch");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_dispatch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_dispatch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_flush = { 0, "dbus_connection_flush" };
extern void __elf_lazy_dbus_connection_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_flush\n___elf_lazy_dbus_connection_flush:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_flush = { 0, "dbus_connection_flush" };
__asm__(".text\n.align 2\n.globl _dbus_connection_flush\n_dbus_connection_flush:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_flush$pb\nLdbus_connection_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_flush-Ldbus_connection_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_flush-Ldbus_connection_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_flush() {
	__asm__(".symbol_resolver _dbus_connection_flush");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_free_data_slot = { 0, "dbus_connection_free_data_slot" };
extern void __elf_lazy_dbus_connection_free_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_free_data_slot\n___elf_lazy_dbus_connection_free_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_free_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_free_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_free_data_slot = { 0, "dbus_connection_free_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_connection_free_data_slot\n_dbus_connection_free_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_free_data_slot$pb\nLdbus_connection_free_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_free_data_slot-Ldbus_connection_free_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_free_data_slot-Ldbus_connection_free_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_free_data_slot() {
	__asm__(".symbol_resolver _dbus_connection_free_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_free_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_free_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_free_preallocated_send = { 0, "dbus_connection_free_preallocated_send" };
extern void __elf_lazy_dbus_connection_free_preallocated_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_free_preallocated_send\n___elf_lazy_dbus_connection_free_preallocated_send:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_free_preallocated_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_free_preallocated_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_free_preallocated_send = { 0, "dbus_connection_free_preallocated_send" };
__asm__(".text\n.align 2\n.globl _dbus_connection_free_preallocated_send\n_dbus_connection_free_preallocated_send:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_free_preallocated_send$pb\nLdbus_connection_free_preallocated_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_free_preallocated_send-Ldbus_connection_free_preallocated_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_free_preallocated_send-Ldbus_connection_free_preallocated_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_free_preallocated_send() {
	__asm__(".symbol_resolver _dbus_connection_free_preallocated_send");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_free_preallocated_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_free_preallocated_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_adt_audit_session_data = { 0, "dbus_connection_get_adt_audit_session_data" };
extern void __elf_lazy_dbus_connection_get_adt_audit_session_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_adt_audit_session_data\n___elf_lazy_dbus_connection_get_adt_audit_session_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_adt_audit_session_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_adt_audit_session_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_adt_audit_session_data = { 0, "dbus_connection_get_adt_audit_session_data" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_adt_audit_session_data\n_dbus_connection_get_adt_audit_session_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_adt_audit_session_data$pb\nLdbus_connection_get_adt_audit_session_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_adt_audit_session_data-Ldbus_connection_get_adt_audit_session_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_adt_audit_session_data-Ldbus_connection_get_adt_audit_session_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_adt_audit_session_data() {
	__asm__(".symbol_resolver _dbus_connection_get_adt_audit_session_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_adt_audit_session_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_adt_audit_session_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_data = { 0, "dbus_connection_get_data" };
extern void __elf_lazy_dbus_connection_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_data\n___elf_lazy_dbus_connection_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_data = { 0, "dbus_connection_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_data\n_dbus_connection_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_data$pb\nLdbus_connection_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_data-Ldbus_connection_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_data-Ldbus_connection_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_data() {
	__asm__(".symbol_resolver _dbus_connection_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_dispatch_status = { 0, "dbus_connection_get_dispatch_status" };
extern void __elf_lazy_dbus_connection_get_dispatch_status(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_dispatch_status\n___elf_lazy_dbus_connection_get_dispatch_status:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_dispatch_status@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_dispatch_status@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_dispatch_status = { 0, "dbus_connection_get_dispatch_status" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_dispatch_status\n_dbus_connection_get_dispatch_status:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_dispatch_status$pb\nLdbus_connection_get_dispatch_status$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_dispatch_status-Ldbus_connection_get_dispatch_status$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_dispatch_status-Ldbus_connection_get_dispatch_status$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_dispatch_status() {
	__asm__(".symbol_resolver _dbus_connection_get_dispatch_status");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_dispatch_status;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_dispatch_status");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_anonymous = { 0, "dbus_connection_get_is_anonymous" };
extern void __elf_lazy_dbus_connection_get_is_anonymous(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_is_anonymous\n___elf_lazy_dbus_connection_get_is_anonymous:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_is_anonymous@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_is_anonymous@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_anonymous = { 0, "dbus_connection_get_is_anonymous" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_is_anonymous\n_dbus_connection_get_is_anonymous:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_is_anonymous$pb\nLdbus_connection_get_is_anonymous$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_is_anonymous-Ldbus_connection_get_is_anonymous$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_is_anonymous-Ldbus_connection_get_is_anonymous$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_is_anonymous() {
	__asm__(".symbol_resolver _dbus_connection_get_is_anonymous");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_is_anonymous;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_is_anonymous");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_authenticated = { 0, "dbus_connection_get_is_authenticated" };
extern void __elf_lazy_dbus_connection_get_is_authenticated(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_is_authenticated\n___elf_lazy_dbus_connection_get_is_authenticated:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_is_authenticated@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_is_authenticated@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_authenticated = { 0, "dbus_connection_get_is_authenticated" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_is_authenticated\n_dbus_connection_get_is_authenticated:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_is_authenticated$pb\nLdbus_connection_get_is_authenticated$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_is_authenticated-Ldbus_connection_get_is_authenticated$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_is_authenticated-Ldbus_connection_get_is_authenticated$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_is_authenticated() {
	__asm__(".symbol_resolver _dbus_connection_get_is_authenticated");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_is_authenticated;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_is_authenticated");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_connected = { 0, "dbus_connection_get_is_connected" };
extern void __elf_lazy_dbus_connection_get_is_connected(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_is_connected\n___elf_lazy_dbus_connection_get_is_connected:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_is_connected@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_is_connected@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_is_connected = { 0, "dbus_connection_get_is_connected" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_is_connected\n_dbus_connection_get_is_connected:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_is_connected$pb\nLdbus_connection_get_is_connected$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_is_connected-Ldbus_connection_get_is_connected$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_is_connected-Ldbus_connection_get_is_connected$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_is_connected() {
	__asm__(".symbol_resolver _dbus_connection_get_is_connected");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_is_connected;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_is_connected");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_message_size = { 0, "dbus_connection_get_max_message_size" };
extern void __elf_lazy_dbus_connection_get_max_message_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_max_message_size\n___elf_lazy_dbus_connection_get_max_message_size:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_max_message_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_max_message_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_message_size = { 0, "dbus_connection_get_max_message_size" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_max_message_size\n_dbus_connection_get_max_message_size:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_max_message_size$pb\nLdbus_connection_get_max_message_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_max_message_size-Ldbus_connection_get_max_message_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_max_message_size-Ldbus_connection_get_max_message_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_max_message_size() {
	__asm__(".symbol_resolver _dbus_connection_get_max_message_size");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_max_message_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_max_message_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_message_unix_fds = { 0, "dbus_connection_get_max_message_unix_fds" };
extern void __elf_lazy_dbus_connection_get_max_message_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_max_message_unix_fds\n___elf_lazy_dbus_connection_get_max_message_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_max_message_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_max_message_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_message_unix_fds = { 0, "dbus_connection_get_max_message_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_max_message_unix_fds\n_dbus_connection_get_max_message_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_max_message_unix_fds$pb\nLdbus_connection_get_max_message_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_max_message_unix_fds-Ldbus_connection_get_max_message_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_max_message_unix_fds-Ldbus_connection_get_max_message_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_max_message_unix_fds() {
	__asm__(".symbol_resolver _dbus_connection_get_max_message_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_max_message_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_max_message_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_received_size = { 0, "dbus_connection_get_max_received_size" };
extern void __elf_lazy_dbus_connection_get_max_received_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_max_received_size\n___elf_lazy_dbus_connection_get_max_received_size:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_max_received_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_max_received_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_received_size = { 0, "dbus_connection_get_max_received_size" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_max_received_size\n_dbus_connection_get_max_received_size:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_max_received_size$pb\nLdbus_connection_get_max_received_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_max_received_size-Ldbus_connection_get_max_received_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_max_received_size-Ldbus_connection_get_max_received_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_max_received_size() {
	__asm__(".symbol_resolver _dbus_connection_get_max_received_size");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_max_received_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_max_received_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_received_unix_fds = { 0, "dbus_connection_get_max_received_unix_fds" };
extern void __elf_lazy_dbus_connection_get_max_received_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_max_received_unix_fds\n___elf_lazy_dbus_connection_get_max_received_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_max_received_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_max_received_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_max_received_unix_fds = { 0, "dbus_connection_get_max_received_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_max_received_unix_fds\n_dbus_connection_get_max_received_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_max_received_unix_fds$pb\nLdbus_connection_get_max_received_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_max_received_unix_fds-Ldbus_connection_get_max_received_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_max_received_unix_fds-Ldbus_connection_get_max_received_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_max_received_unix_fds() {
	__asm__(".symbol_resolver _dbus_connection_get_max_received_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_max_received_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_max_received_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_object_path_data = { 0, "dbus_connection_get_object_path_data" };
extern void __elf_lazy_dbus_connection_get_object_path_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_object_path_data\n___elf_lazy_dbus_connection_get_object_path_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_object_path_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_object_path_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_object_path_data = { 0, "dbus_connection_get_object_path_data" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_object_path_data\n_dbus_connection_get_object_path_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_object_path_data$pb\nLdbus_connection_get_object_path_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_object_path_data-Ldbus_connection_get_object_path_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_object_path_data-Ldbus_connection_get_object_path_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_object_path_data() {
	__asm__(".symbol_resolver _dbus_connection_get_object_path_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_object_path_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_object_path_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_outgoing_size = { 0, "dbus_connection_get_outgoing_size" };
extern void __elf_lazy_dbus_connection_get_outgoing_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_outgoing_size\n___elf_lazy_dbus_connection_get_outgoing_size:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_outgoing_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_outgoing_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_outgoing_size = { 0, "dbus_connection_get_outgoing_size" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_outgoing_size\n_dbus_connection_get_outgoing_size:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_outgoing_size$pb\nLdbus_connection_get_outgoing_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_outgoing_size-Ldbus_connection_get_outgoing_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_outgoing_size-Ldbus_connection_get_outgoing_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_outgoing_size() {
	__asm__(".symbol_resolver _dbus_connection_get_outgoing_size");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_outgoing_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_outgoing_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds = { 0, "dbus_connection_get_outgoing_unix_fds" };
extern void __elf_lazy_dbus_connection_get_outgoing_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_outgoing_unix_fds\n___elf_lazy_dbus_connection_get_outgoing_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds = { 0, "dbus_connection_get_outgoing_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_outgoing_unix_fds\n_dbus_connection_get_outgoing_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_outgoing_unix_fds$pb\nLdbus_connection_get_outgoing_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds-Ldbus_connection_get_outgoing_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_outgoing_unix_fds-Ldbus_connection_get_outgoing_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_outgoing_unix_fds() {
	__asm__(".symbol_resolver _dbus_connection_get_outgoing_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_outgoing_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_outgoing_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_server_id = { 0, "dbus_connection_get_server_id" };
extern void __elf_lazy_dbus_connection_get_server_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_server_id\n___elf_lazy_dbus_connection_get_server_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_server_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_server_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_server_id = { 0, "dbus_connection_get_server_id" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_server_id\n_dbus_connection_get_server_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_server_id$pb\nLdbus_connection_get_server_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_server_id-Ldbus_connection_get_server_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_server_id-Ldbus_connection_get_server_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_server_id() {
	__asm__(".symbol_resolver _dbus_connection_get_server_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_server_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_server_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_socket = { 0, "dbus_connection_get_socket" };
extern void __elf_lazy_dbus_connection_get_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_socket\n___elf_lazy_dbus_connection_get_socket:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_socket = { 0, "dbus_connection_get_socket" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_socket\n_dbus_connection_get_socket:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_socket$pb\nLdbus_connection_get_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_socket-Ldbus_connection_get_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_socket-Ldbus_connection_get_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_socket() {
	__asm__(".symbol_resolver _dbus_connection_get_socket");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_fd = { 0, "dbus_connection_get_unix_fd" };
extern void __elf_lazy_dbus_connection_get_unix_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_unix_fd\n___elf_lazy_dbus_connection_get_unix_fd:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_unix_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_unix_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_fd = { 0, "dbus_connection_get_unix_fd" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_unix_fd\n_dbus_connection_get_unix_fd:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_unix_fd$pb\nLdbus_connection_get_unix_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_unix_fd-Ldbus_connection_get_unix_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_unix_fd-Ldbus_connection_get_unix_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_unix_fd() {
	__asm__(".symbol_resolver _dbus_connection_get_unix_fd");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_unix_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_unix_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_process_id = { 0, "dbus_connection_get_unix_process_id" };
extern void __elf_lazy_dbus_connection_get_unix_process_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_unix_process_id\n___elf_lazy_dbus_connection_get_unix_process_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_unix_process_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_unix_process_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_process_id = { 0, "dbus_connection_get_unix_process_id" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_unix_process_id\n_dbus_connection_get_unix_process_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_unix_process_id$pb\nLdbus_connection_get_unix_process_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_unix_process_id-Ldbus_connection_get_unix_process_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_unix_process_id-Ldbus_connection_get_unix_process_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_unix_process_id() {
	__asm__(".symbol_resolver _dbus_connection_get_unix_process_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_unix_process_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_unix_process_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_user = { 0, "dbus_connection_get_unix_user" };
extern void __elf_lazy_dbus_connection_get_unix_user(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_unix_user\n___elf_lazy_dbus_connection_get_unix_user:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_unix_user@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_unix_user@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_unix_user = { 0, "dbus_connection_get_unix_user" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_unix_user\n_dbus_connection_get_unix_user:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_unix_user$pb\nLdbus_connection_get_unix_user$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_unix_user-Ldbus_connection_get_unix_user$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_unix_user-Ldbus_connection_get_unix_user$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_unix_user() {
	__asm__(".symbol_resolver _dbus_connection_get_unix_user");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_unix_user;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_unix_user");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_windows_user = { 0, "dbus_connection_get_windows_user" };
extern void __elf_lazy_dbus_connection_get_windows_user(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_get_windows_user\n___elf_lazy_dbus_connection_get_windows_user:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_get_windows_user@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_get_windows_user@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_get_windows_user = { 0, "dbus_connection_get_windows_user" };
__asm__(".text\n.align 2\n.globl _dbus_connection_get_windows_user\n_dbus_connection_get_windows_user:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_get_windows_user$pb\nLdbus_connection_get_windows_user$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_get_windows_user-Ldbus_connection_get_windows_user$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_get_windows_user-Ldbus_connection_get_windows_user$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_get_windows_user() {
	__asm__(".symbol_resolver _dbus_connection_get_windows_user");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_get_windows_user;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_get_windows_user");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_has_messages_to_send = { 0, "dbus_connection_has_messages_to_send" };
extern void __elf_lazy_dbus_connection_has_messages_to_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_has_messages_to_send\n___elf_lazy_dbus_connection_has_messages_to_send:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_has_messages_to_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_has_messages_to_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_has_messages_to_send = { 0, "dbus_connection_has_messages_to_send" };
__asm__(".text\n.align 2\n.globl _dbus_connection_has_messages_to_send\n_dbus_connection_has_messages_to_send:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_has_messages_to_send$pb\nLdbus_connection_has_messages_to_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_has_messages_to_send-Ldbus_connection_has_messages_to_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_has_messages_to_send-Ldbus_connection_has_messages_to_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_has_messages_to_send() {
	__asm__(".symbol_resolver _dbus_connection_has_messages_to_send");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_has_messages_to_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_has_messages_to_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_list_registered = { 0, "dbus_connection_list_registered" };
extern void __elf_lazy_dbus_connection_list_registered(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_list_registered\n___elf_lazy_dbus_connection_list_registered:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_list_registered@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_list_registered@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_list_registered = { 0, "dbus_connection_list_registered" };
__asm__(".text\n.align 2\n.globl _dbus_connection_list_registered\n_dbus_connection_list_registered:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_list_registered$pb\nLdbus_connection_list_registered$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_list_registered-Ldbus_connection_list_registered$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_list_registered-Ldbus_connection_list_registered$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_list_registered() {
	__asm__(".symbol_resolver _dbus_connection_list_registered");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_list_registered;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_list_registered");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_open = { 0, "dbus_connection_open" };
extern void __elf_lazy_dbus_connection_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_open\n___elf_lazy_dbus_connection_open:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_open = { 0, "dbus_connection_open" };
__asm__(".text\n.align 2\n.globl _dbus_connection_open\n_dbus_connection_open:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_open$pb\nLdbus_connection_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_open-Ldbus_connection_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_open-Ldbus_connection_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_open() {
	__asm__(".symbol_resolver _dbus_connection_open");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_open_private = { 0, "dbus_connection_open_private" };
extern void __elf_lazy_dbus_connection_open_private(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_open_private\n___elf_lazy_dbus_connection_open_private:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_open_private@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_open_private@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_open_private = { 0, "dbus_connection_open_private" };
__asm__(".text\n.align 2\n.globl _dbus_connection_open_private\n_dbus_connection_open_private:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_open_private$pb\nLdbus_connection_open_private$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_open_private-Ldbus_connection_open_private$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_open_private-Ldbus_connection_open_private$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_open_private() {
	__asm__(".symbol_resolver _dbus_connection_open_private");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_open_private;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_open_private");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_pop_message = { 0, "dbus_connection_pop_message" };
extern void __elf_lazy_dbus_connection_pop_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_pop_message\n___elf_lazy_dbus_connection_pop_message:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_pop_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_pop_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_pop_message = { 0, "dbus_connection_pop_message" };
__asm__(".text\n.align 2\n.globl _dbus_connection_pop_message\n_dbus_connection_pop_message:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_pop_message$pb\nLdbus_connection_pop_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_pop_message-Ldbus_connection_pop_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_pop_message-Ldbus_connection_pop_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_pop_message() {
	__asm__(".symbol_resolver _dbus_connection_pop_message");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_pop_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_pop_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_preallocate_send = { 0, "dbus_connection_preallocate_send" };
extern void __elf_lazy_dbus_connection_preallocate_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_preallocate_send\n___elf_lazy_dbus_connection_preallocate_send:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_preallocate_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_preallocate_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_preallocate_send = { 0, "dbus_connection_preallocate_send" };
__asm__(".text\n.align 2\n.globl _dbus_connection_preallocate_send\n_dbus_connection_preallocate_send:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_preallocate_send$pb\nLdbus_connection_preallocate_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_preallocate_send-Ldbus_connection_preallocate_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_preallocate_send-Ldbus_connection_preallocate_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_preallocate_send() {
	__asm__(".symbol_resolver _dbus_connection_preallocate_send");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_preallocate_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_preallocate_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_read_write = { 0, "dbus_connection_read_write" };
extern void __elf_lazy_dbus_connection_read_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_read_write\n___elf_lazy_dbus_connection_read_write:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_read_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_read_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_read_write = { 0, "dbus_connection_read_write" };
__asm__(".text\n.align 2\n.globl _dbus_connection_read_write\n_dbus_connection_read_write:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_read_write$pb\nLdbus_connection_read_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_read_write-Ldbus_connection_read_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_read_write-Ldbus_connection_read_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_read_write() {
	__asm__(".symbol_resolver _dbus_connection_read_write");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_read_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_read_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_read_write_dispatch = { 0, "dbus_connection_read_write_dispatch" };
extern void __elf_lazy_dbus_connection_read_write_dispatch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_read_write_dispatch\n___elf_lazy_dbus_connection_read_write_dispatch:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_read_write_dispatch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_read_write_dispatch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_read_write_dispatch = { 0, "dbus_connection_read_write_dispatch" };
__asm__(".text\n.align 2\n.globl _dbus_connection_read_write_dispatch\n_dbus_connection_read_write_dispatch:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_read_write_dispatch$pb\nLdbus_connection_read_write_dispatch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_read_write_dispatch-Ldbus_connection_read_write_dispatch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_read_write_dispatch-Ldbus_connection_read_write_dispatch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_read_write_dispatch() {
	__asm__(".symbol_resolver _dbus_connection_read_write_dispatch");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_read_write_dispatch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_read_write_dispatch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_ref = { 0, "dbus_connection_ref" };
extern void __elf_lazy_dbus_connection_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_ref\n___elf_lazy_dbus_connection_ref:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_ref = { 0, "dbus_connection_ref" };
__asm__(".text\n.align 2\n.globl _dbus_connection_ref\n_dbus_connection_ref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_ref$pb\nLdbus_connection_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_ref-Ldbus_connection_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_ref-Ldbus_connection_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_ref() {
	__asm__(".symbol_resolver _dbus_connection_ref");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_register_fallback = { 0, "dbus_connection_register_fallback" };
extern void __elf_lazy_dbus_connection_register_fallback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_register_fallback\n___elf_lazy_dbus_connection_register_fallback:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_register_fallback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_register_fallback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_register_fallback = { 0, "dbus_connection_register_fallback" };
__asm__(".text\n.align 2\n.globl _dbus_connection_register_fallback\n_dbus_connection_register_fallback:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_register_fallback$pb\nLdbus_connection_register_fallback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_register_fallback-Ldbus_connection_register_fallback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_register_fallback-Ldbus_connection_register_fallback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_register_fallback() {
	__asm__(".symbol_resolver _dbus_connection_register_fallback");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_register_fallback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_register_fallback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_register_object_path = { 0, "dbus_connection_register_object_path" };
extern void __elf_lazy_dbus_connection_register_object_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_register_object_path\n___elf_lazy_dbus_connection_register_object_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_register_object_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_register_object_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_register_object_path = { 0, "dbus_connection_register_object_path" };
__asm__(".text\n.align 2\n.globl _dbus_connection_register_object_path\n_dbus_connection_register_object_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_register_object_path$pb\nLdbus_connection_register_object_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_register_object_path-Ldbus_connection_register_object_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_register_object_path-Ldbus_connection_register_object_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_register_object_path() {
	__asm__(".symbol_resolver _dbus_connection_register_object_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_register_object_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_register_object_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_remove_filter = { 0, "dbus_connection_remove_filter" };
extern void __elf_lazy_dbus_connection_remove_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_remove_filter\n___elf_lazy_dbus_connection_remove_filter:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_remove_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_remove_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_remove_filter = { 0, "dbus_connection_remove_filter" };
__asm__(".text\n.align 2\n.globl _dbus_connection_remove_filter\n_dbus_connection_remove_filter:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_remove_filter$pb\nLdbus_connection_remove_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_remove_filter-Ldbus_connection_remove_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_remove_filter-Ldbus_connection_remove_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_remove_filter() {
	__asm__(".symbol_resolver _dbus_connection_remove_filter");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_remove_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_remove_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_return_message = { 0, "dbus_connection_return_message" };
extern void __elf_lazy_dbus_connection_return_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_return_message\n___elf_lazy_dbus_connection_return_message:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_return_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_return_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_return_message = { 0, "dbus_connection_return_message" };
__asm__(".text\n.align 2\n.globl _dbus_connection_return_message\n_dbus_connection_return_message:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_return_message$pb\nLdbus_connection_return_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_return_message-Ldbus_connection_return_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_return_message-Ldbus_connection_return_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_return_message() {
	__asm__(".symbol_resolver _dbus_connection_return_message");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_return_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_return_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send = { 0, "dbus_connection_send" };
extern void __elf_lazy_dbus_connection_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_send\n___elf_lazy_dbus_connection_send:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send = { 0, "dbus_connection_send" };
__asm__(".text\n.align 2\n.globl _dbus_connection_send\n_dbus_connection_send:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_send$pb\nLdbus_connection_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_send-Ldbus_connection_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_send-Ldbus_connection_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_send() {
	__asm__(".symbol_resolver _dbus_connection_send");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_preallocated = { 0, "dbus_connection_send_preallocated" };
extern void __elf_lazy_dbus_connection_send_preallocated(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_send_preallocated\n___elf_lazy_dbus_connection_send_preallocated:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_send_preallocated@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_send_preallocated@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_preallocated = { 0, "dbus_connection_send_preallocated" };
__asm__(".text\n.align 2\n.globl _dbus_connection_send_preallocated\n_dbus_connection_send_preallocated:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_send_preallocated$pb\nLdbus_connection_send_preallocated$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_send_preallocated-Ldbus_connection_send_preallocated$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_send_preallocated-Ldbus_connection_send_preallocated$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_send_preallocated() {
	__asm__(".symbol_resolver _dbus_connection_send_preallocated");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_send_preallocated;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_send_preallocated");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_with_reply = { 0, "dbus_connection_send_with_reply" };
extern void __elf_lazy_dbus_connection_send_with_reply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_send_with_reply\n___elf_lazy_dbus_connection_send_with_reply:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_send_with_reply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_send_with_reply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_with_reply = { 0, "dbus_connection_send_with_reply" };
__asm__(".text\n.align 2\n.globl _dbus_connection_send_with_reply\n_dbus_connection_send_with_reply:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_send_with_reply$pb\nLdbus_connection_send_with_reply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_send_with_reply-Ldbus_connection_send_with_reply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_send_with_reply-Ldbus_connection_send_with_reply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_send_with_reply() {
	__asm__(".symbol_resolver _dbus_connection_send_with_reply");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_send_with_reply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_send_with_reply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_with_reply_and_block = { 0, "dbus_connection_send_with_reply_and_block" };
extern void __elf_lazy_dbus_connection_send_with_reply_and_block(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_send_with_reply_and_block\n___elf_lazy_dbus_connection_send_with_reply_and_block:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_send_with_reply_and_block@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_send_with_reply_and_block@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_send_with_reply_and_block = { 0, "dbus_connection_send_with_reply_and_block" };
__asm__(".text\n.align 2\n.globl _dbus_connection_send_with_reply_and_block\n_dbus_connection_send_with_reply_and_block:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_send_with_reply_and_block$pb\nLdbus_connection_send_with_reply_and_block$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_send_with_reply_and_block-Ldbus_connection_send_with_reply_and_block$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_send_with_reply_and_block-Ldbus_connection_send_with_reply_and_block$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_send_with_reply_and_block() {
	__asm__(".symbol_resolver _dbus_connection_send_with_reply_and_block");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_send_with_reply_and_block;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_send_with_reply_and_block");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_allow_anonymous = { 0, "dbus_connection_set_allow_anonymous" };
extern void __elf_lazy_dbus_connection_set_allow_anonymous(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_allow_anonymous\n___elf_lazy_dbus_connection_set_allow_anonymous:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_allow_anonymous@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_allow_anonymous@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_allow_anonymous = { 0, "dbus_connection_set_allow_anonymous" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_allow_anonymous\n_dbus_connection_set_allow_anonymous:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_allow_anonymous$pb\nLdbus_connection_set_allow_anonymous$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_allow_anonymous-Ldbus_connection_set_allow_anonymous$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_allow_anonymous-Ldbus_connection_set_allow_anonymous$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_allow_anonymous() {
	__asm__(".symbol_resolver _dbus_connection_set_allow_anonymous");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_allow_anonymous;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_allow_anonymous");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled = { 0, "dbus_connection_set_builtin_filters_enabled" };
extern void __elf_lazy_dbus_connection_set_builtin_filters_enabled(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_builtin_filters_enabled\n___elf_lazy_dbus_connection_set_builtin_filters_enabled:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled = { 0, "dbus_connection_set_builtin_filters_enabled" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_builtin_filters_enabled\n_dbus_connection_set_builtin_filters_enabled:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_builtin_filters_enabled$pb\nLdbus_connection_set_builtin_filters_enabled$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled-Ldbus_connection_set_builtin_filters_enabled$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_builtin_filters_enabled-Ldbus_connection_set_builtin_filters_enabled$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_builtin_filters_enabled() {
	__asm__(".symbol_resolver _dbus_connection_set_builtin_filters_enabled");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_builtin_filters_enabled;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_builtin_filters_enabled");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_change_sigpipe = { 0, "dbus_connection_set_change_sigpipe" };
extern void __elf_lazy_dbus_connection_set_change_sigpipe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_change_sigpipe\n___elf_lazy_dbus_connection_set_change_sigpipe:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_change_sigpipe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_change_sigpipe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_change_sigpipe = { 0, "dbus_connection_set_change_sigpipe" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_change_sigpipe\n_dbus_connection_set_change_sigpipe:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_change_sigpipe$pb\nLdbus_connection_set_change_sigpipe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_change_sigpipe-Ldbus_connection_set_change_sigpipe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_change_sigpipe-Ldbus_connection_set_change_sigpipe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_change_sigpipe() {
	__asm__(".symbol_resolver _dbus_connection_set_change_sigpipe");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_change_sigpipe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_change_sigpipe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_data = { 0, "dbus_connection_set_data" };
extern void __elf_lazy_dbus_connection_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_data\n___elf_lazy_dbus_connection_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_data = { 0, "dbus_connection_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_data\n_dbus_connection_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_data$pb\nLdbus_connection_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_data-Ldbus_connection_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_data-Ldbus_connection_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_data() {
	__asm__(".symbol_resolver _dbus_connection_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_dispatch_status_function = { 0, "dbus_connection_set_dispatch_status_function" };
extern void __elf_lazy_dbus_connection_set_dispatch_status_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_dispatch_status_function\n___elf_lazy_dbus_connection_set_dispatch_status_function:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_dispatch_status_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_dispatch_status_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_dispatch_status_function = { 0, "dbus_connection_set_dispatch_status_function" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_dispatch_status_function\n_dbus_connection_set_dispatch_status_function:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_dispatch_status_function$pb\nLdbus_connection_set_dispatch_status_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_dispatch_status_function-Ldbus_connection_set_dispatch_status_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_dispatch_status_function-Ldbus_connection_set_dispatch_status_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_dispatch_status_function() {
	__asm__(".symbol_resolver _dbus_connection_set_dispatch_status_function");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_dispatch_status_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_dispatch_status_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_exit_on_disconnect = { 0, "dbus_connection_set_exit_on_disconnect" };
extern void __elf_lazy_dbus_connection_set_exit_on_disconnect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_exit_on_disconnect\n___elf_lazy_dbus_connection_set_exit_on_disconnect:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_exit_on_disconnect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_exit_on_disconnect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_exit_on_disconnect = { 0, "dbus_connection_set_exit_on_disconnect" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_exit_on_disconnect\n_dbus_connection_set_exit_on_disconnect:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_exit_on_disconnect$pb\nLdbus_connection_set_exit_on_disconnect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_exit_on_disconnect-Ldbus_connection_set_exit_on_disconnect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_exit_on_disconnect-Ldbus_connection_set_exit_on_disconnect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_exit_on_disconnect() {
	__asm__(".symbol_resolver _dbus_connection_set_exit_on_disconnect");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_exit_on_disconnect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_exit_on_disconnect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_message_size = { 0, "dbus_connection_set_max_message_size" };
extern void __elf_lazy_dbus_connection_set_max_message_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_max_message_size\n___elf_lazy_dbus_connection_set_max_message_size:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_max_message_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_max_message_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_message_size = { 0, "dbus_connection_set_max_message_size" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_max_message_size\n_dbus_connection_set_max_message_size:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_max_message_size$pb\nLdbus_connection_set_max_message_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_max_message_size-Ldbus_connection_set_max_message_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_max_message_size-Ldbus_connection_set_max_message_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_max_message_size() {
	__asm__(".symbol_resolver _dbus_connection_set_max_message_size");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_max_message_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_max_message_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_message_unix_fds = { 0, "dbus_connection_set_max_message_unix_fds" };
extern void __elf_lazy_dbus_connection_set_max_message_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_max_message_unix_fds\n___elf_lazy_dbus_connection_set_max_message_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_max_message_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_max_message_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_message_unix_fds = { 0, "dbus_connection_set_max_message_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_max_message_unix_fds\n_dbus_connection_set_max_message_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_max_message_unix_fds$pb\nLdbus_connection_set_max_message_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_max_message_unix_fds-Ldbus_connection_set_max_message_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_max_message_unix_fds-Ldbus_connection_set_max_message_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_max_message_unix_fds() {
	__asm__(".symbol_resolver _dbus_connection_set_max_message_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_max_message_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_max_message_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_received_size = { 0, "dbus_connection_set_max_received_size" };
extern void __elf_lazy_dbus_connection_set_max_received_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_max_received_size\n___elf_lazy_dbus_connection_set_max_received_size:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_max_received_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_max_received_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_received_size = { 0, "dbus_connection_set_max_received_size" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_max_received_size\n_dbus_connection_set_max_received_size:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_max_received_size$pb\nLdbus_connection_set_max_received_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_max_received_size-Ldbus_connection_set_max_received_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_max_received_size-Ldbus_connection_set_max_received_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_max_received_size() {
	__asm__(".symbol_resolver _dbus_connection_set_max_received_size");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_max_received_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_max_received_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_received_unix_fds = { 0, "dbus_connection_set_max_received_unix_fds" };
extern void __elf_lazy_dbus_connection_set_max_received_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_max_received_unix_fds\n___elf_lazy_dbus_connection_set_max_received_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_max_received_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_max_received_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_max_received_unix_fds = { 0, "dbus_connection_set_max_received_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_max_received_unix_fds\n_dbus_connection_set_max_received_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_max_received_unix_fds$pb\nLdbus_connection_set_max_received_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_max_received_unix_fds-Ldbus_connection_set_max_received_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_max_received_unix_fds-Ldbus_connection_set_max_received_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_max_received_unix_fds() {
	__asm__(".symbol_resolver _dbus_connection_set_max_received_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_max_received_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_max_received_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_route_peer_messages = { 0, "dbus_connection_set_route_peer_messages" };
extern void __elf_lazy_dbus_connection_set_route_peer_messages(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_route_peer_messages\n___elf_lazy_dbus_connection_set_route_peer_messages:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_route_peer_messages@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_route_peer_messages@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_route_peer_messages = { 0, "dbus_connection_set_route_peer_messages" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_route_peer_messages\n_dbus_connection_set_route_peer_messages:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_route_peer_messages$pb\nLdbus_connection_set_route_peer_messages$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_route_peer_messages-Ldbus_connection_set_route_peer_messages$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_route_peer_messages-Ldbus_connection_set_route_peer_messages$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_route_peer_messages() {
	__asm__(".symbol_resolver _dbus_connection_set_route_peer_messages");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_route_peer_messages;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_route_peer_messages");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_timeout_functions = { 0, "dbus_connection_set_timeout_functions" };
extern void __elf_lazy_dbus_connection_set_timeout_functions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_timeout_functions\n___elf_lazy_dbus_connection_set_timeout_functions:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_timeout_functions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_timeout_functions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_timeout_functions = { 0, "dbus_connection_set_timeout_functions" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_timeout_functions\n_dbus_connection_set_timeout_functions:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_timeout_functions$pb\nLdbus_connection_set_timeout_functions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_timeout_functions-Ldbus_connection_set_timeout_functions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_timeout_functions-Ldbus_connection_set_timeout_functions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_timeout_functions() {
	__asm__(".symbol_resolver _dbus_connection_set_timeout_functions");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_timeout_functions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_timeout_functions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_unix_user_function = { 0, "dbus_connection_set_unix_user_function" };
extern void __elf_lazy_dbus_connection_set_unix_user_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_unix_user_function\n___elf_lazy_dbus_connection_set_unix_user_function:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_unix_user_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_unix_user_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_unix_user_function = { 0, "dbus_connection_set_unix_user_function" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_unix_user_function\n_dbus_connection_set_unix_user_function:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_unix_user_function$pb\nLdbus_connection_set_unix_user_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_unix_user_function-Ldbus_connection_set_unix_user_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_unix_user_function-Ldbus_connection_set_unix_user_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_unix_user_function() {
	__asm__(".symbol_resolver _dbus_connection_set_unix_user_function");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_unix_user_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_unix_user_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_wakeup_main_function = { 0, "dbus_connection_set_wakeup_main_function" };
extern void __elf_lazy_dbus_connection_set_wakeup_main_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_wakeup_main_function\n___elf_lazy_dbus_connection_set_wakeup_main_function:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_wakeup_main_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_wakeup_main_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_wakeup_main_function = { 0, "dbus_connection_set_wakeup_main_function" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_wakeup_main_function\n_dbus_connection_set_wakeup_main_function:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_wakeup_main_function$pb\nLdbus_connection_set_wakeup_main_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_wakeup_main_function-Ldbus_connection_set_wakeup_main_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_wakeup_main_function-Ldbus_connection_set_wakeup_main_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_wakeup_main_function() {
	__asm__(".symbol_resolver _dbus_connection_set_wakeup_main_function");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_wakeup_main_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_wakeup_main_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_watch_functions = { 0, "dbus_connection_set_watch_functions" };
extern void __elf_lazy_dbus_connection_set_watch_functions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_watch_functions\n___elf_lazy_dbus_connection_set_watch_functions:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_watch_functions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_watch_functions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_watch_functions = { 0, "dbus_connection_set_watch_functions" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_watch_functions\n_dbus_connection_set_watch_functions:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_watch_functions$pb\nLdbus_connection_set_watch_functions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_watch_functions-Ldbus_connection_set_watch_functions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_watch_functions-Ldbus_connection_set_watch_functions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_watch_functions() {
	__asm__(".symbol_resolver _dbus_connection_set_watch_functions");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_watch_functions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_watch_functions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_windows_user_function = { 0, "dbus_connection_set_windows_user_function" };
extern void __elf_lazy_dbus_connection_set_windows_user_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_set_windows_user_function\n___elf_lazy_dbus_connection_set_windows_user_function:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_set_windows_user_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_set_windows_user_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_set_windows_user_function = { 0, "dbus_connection_set_windows_user_function" };
__asm__(".text\n.align 2\n.globl _dbus_connection_set_windows_user_function\n_dbus_connection_set_windows_user_function:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_set_windows_user_function$pb\nLdbus_connection_set_windows_user_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_set_windows_user_function-Ldbus_connection_set_windows_user_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_set_windows_user_function-Ldbus_connection_set_windows_user_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_set_windows_user_function() {
	__asm__(".symbol_resolver _dbus_connection_set_windows_user_function");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_set_windows_user_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_set_windows_user_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_steal_borrowed_message = { 0, "dbus_connection_steal_borrowed_message" };
extern void __elf_lazy_dbus_connection_steal_borrowed_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_steal_borrowed_message\n___elf_lazy_dbus_connection_steal_borrowed_message:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_steal_borrowed_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_steal_borrowed_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_steal_borrowed_message = { 0, "dbus_connection_steal_borrowed_message" };
__asm__(".text\n.align 2\n.globl _dbus_connection_steal_borrowed_message\n_dbus_connection_steal_borrowed_message:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_steal_borrowed_message$pb\nLdbus_connection_steal_borrowed_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_steal_borrowed_message-Ldbus_connection_steal_borrowed_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_steal_borrowed_message-Ldbus_connection_steal_borrowed_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_steal_borrowed_message() {
	__asm__(".symbol_resolver _dbus_connection_steal_borrowed_message");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_steal_borrowed_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_steal_borrowed_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_try_register_fallback = { 0, "dbus_connection_try_register_fallback" };
extern void __elf_lazy_dbus_connection_try_register_fallback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_try_register_fallback\n___elf_lazy_dbus_connection_try_register_fallback:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_try_register_fallback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_try_register_fallback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_try_register_fallback = { 0, "dbus_connection_try_register_fallback" };
__asm__(".text\n.align 2\n.globl _dbus_connection_try_register_fallback\n_dbus_connection_try_register_fallback:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_try_register_fallback$pb\nLdbus_connection_try_register_fallback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_try_register_fallback-Ldbus_connection_try_register_fallback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_try_register_fallback-Ldbus_connection_try_register_fallback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_try_register_fallback() {
	__asm__(".symbol_resolver _dbus_connection_try_register_fallback");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_try_register_fallback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_try_register_fallback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_try_register_object_path = { 0, "dbus_connection_try_register_object_path" };
extern void __elf_lazy_dbus_connection_try_register_object_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_try_register_object_path\n___elf_lazy_dbus_connection_try_register_object_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_try_register_object_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_try_register_object_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_try_register_object_path = { 0, "dbus_connection_try_register_object_path" };
__asm__(".text\n.align 2\n.globl _dbus_connection_try_register_object_path\n_dbus_connection_try_register_object_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_try_register_object_path$pb\nLdbus_connection_try_register_object_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_try_register_object_path-Ldbus_connection_try_register_object_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_try_register_object_path-Ldbus_connection_try_register_object_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_try_register_object_path() {
	__asm__(".symbol_resolver _dbus_connection_try_register_object_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_try_register_object_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_try_register_object_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_unref = { 0, "dbus_connection_unref" };
extern void __elf_lazy_dbus_connection_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_unref\n___elf_lazy_dbus_connection_unref:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_unref = { 0, "dbus_connection_unref" };
__asm__(".text\n.align 2\n.globl _dbus_connection_unref\n_dbus_connection_unref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_unref$pb\nLdbus_connection_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_unref-Ldbus_connection_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_unref-Ldbus_connection_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_unref() {
	__asm__(".symbol_resolver _dbus_connection_unref");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_unregister_object_path = { 0, "dbus_connection_unregister_object_path" };
extern void __elf_lazy_dbus_connection_unregister_object_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_connection_unregister_object_path\n___elf_lazy_dbus_connection_unregister_object_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_connection_unregister_object_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_connection_unregister_object_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_connection_unregister_object_path = { 0, "dbus_connection_unregister_object_path" };
__asm__(".text\n.align 2\n.globl _dbus_connection_unregister_object_path\n_dbus_connection_unregister_object_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_connection_unregister_object_path$pb\nLdbus_connection_unregister_object_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_connection_unregister_object_path-Ldbus_connection_unregister_object_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_connection_unregister_object_path-Ldbus_connection_unregister_object_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_connection_unregister_object_path() {
	__asm__(".symbol_resolver _dbus_connection_unregister_object_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_connection_unregister_object_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_connection_unregister_object_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_free = { 0, "dbus_error_free" };
extern void __elf_lazy_dbus_error_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_error_free\n___elf_lazy_dbus_error_free:\n\tadrp x16, ___elf_lazy_symbol_dbus_error_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_error_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_free = { 0, "dbus_error_free" };
__asm__(".text\n.align 2\n.globl _dbus_error_free\n_dbus_error_free:\n\tmflr r0\n\tbcl 20, 31, Ldbus_error_free$pb\nLdbus_error_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_error_free-Ldbus_error_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_error_free-Ldbus_error_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_error_free() {
	__asm__(".symbol_resolver _dbus_error_free");
#if defined(__arm64__)
	return __elf_lazy_dbus_error_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_error_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_has_name = { 0, "dbus_error_has_name" };
extern void __elf_lazy_dbus_error_has_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_error_has_name\n___elf_lazy_dbus_error_has_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_error_has_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_error_has_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_has_name = { 0, "dbus_error_has_name" };
__asm__(".text\n.align 2\n.globl _dbus_error_has_name\n_dbus_error_has_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_error_has_name$pb\nLdbus_error_has_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_error_has_name-Ldbus_error_has_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_error_has_name-Ldbus_error_has_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_error_has_name() {
	__asm__(".symbol_resolver _dbus_error_has_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_error_has_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_error_has_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_init = { 0, "dbus_error_init" };
extern void __elf_lazy_dbus_error_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_error_init\n___elf_lazy_dbus_error_init:\n\tadrp x16, ___elf_lazy_symbol_dbus_error_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_error_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_init = { 0, "dbus_error_init" };
__asm__(".text\n.align 2\n.globl _dbus_error_init\n_dbus_error_init:\n\tmflr r0\n\tbcl 20, 31, Ldbus_error_init$pb\nLdbus_error_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_error_init-Ldbus_error_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_error_init-Ldbus_error_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_error_init() {
	__asm__(".symbol_resolver _dbus_error_init");
#if defined(__arm64__)
	return __elf_lazy_dbus_error_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_error_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_is_set = { 0, "dbus_error_is_set" };
extern void __elf_lazy_dbus_error_is_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_error_is_set\n___elf_lazy_dbus_error_is_set:\n\tadrp x16, ___elf_lazy_symbol_dbus_error_is_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_error_is_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_error_is_set = { 0, "dbus_error_is_set" };
__asm__(".text\n.align 2\n.globl _dbus_error_is_set\n_dbus_error_is_set:\n\tmflr r0\n\tbcl 20, 31, Ldbus_error_is_set$pb\nLdbus_error_is_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_error_is_set-Ldbus_error_is_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_error_is_set-Ldbus_error_is_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_error_is_set() {
	__asm__(".symbol_resolver _dbus_error_is_set");
#if defined(__arm64__)
	return __elf_lazy_dbus_error_is_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_error_is_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_free = { 0, "dbus_free" };
extern void __elf_lazy_dbus_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_free\n___elf_lazy_dbus_free:\n\tadrp x16, ___elf_lazy_symbol_dbus_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_free = { 0, "dbus_free" };
__asm__(".text\n.align 2\n.globl _dbus_free\n_dbus_free:\n\tmflr r0\n\tbcl 20, 31, Ldbus_free$pb\nLdbus_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_free-Ldbus_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_free-Ldbus_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_free() {
	__asm__(".symbol_resolver _dbus_free");
#if defined(__arm64__)
	return __elf_lazy_dbus_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_free_string_array = { 0, "dbus_free_string_array" };
extern void __elf_lazy_dbus_free_string_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_free_string_array\n___elf_lazy_dbus_free_string_array:\n\tadrp x16, ___elf_lazy_symbol_dbus_free_string_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_free_string_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_free_string_array = { 0, "dbus_free_string_array" };
__asm__(".text\n.align 2\n.globl _dbus_free_string_array\n_dbus_free_string_array:\n\tmflr r0\n\tbcl 20, 31, Ldbus_free_string_array$pb\nLdbus_free_string_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_free_string_array-Ldbus_free_string_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_free_string_array-Ldbus_free_string_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_free_string_array() {
	__asm__(".symbol_resolver _dbus_free_string_array");
#if defined(__arm64__)
	return __elf_lazy_dbus_free_string_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_free_string_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_get_local_machine_id = { 0, "dbus_get_local_machine_id" };
extern void __elf_lazy_dbus_get_local_machine_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_get_local_machine_id\n___elf_lazy_dbus_get_local_machine_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_get_local_machine_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_get_local_machine_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_get_local_machine_id = { 0, "dbus_get_local_machine_id" };
__asm__(".text\n.align 2\n.globl _dbus_get_local_machine_id\n_dbus_get_local_machine_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_get_local_machine_id$pb\nLdbus_get_local_machine_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_get_local_machine_id-Ldbus_get_local_machine_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_get_local_machine_id-Ldbus_get_local_machine_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_get_local_machine_id() {
	__asm__(".symbol_resolver _dbus_get_local_machine_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_get_local_machine_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_get_local_machine_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_get_version = { 0, "dbus_get_version" };
extern void __elf_lazy_dbus_get_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_get_version\n___elf_lazy_dbus_get_version:\n\tadrp x16, ___elf_lazy_symbol_dbus_get_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_get_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_get_version = { 0, "dbus_get_version" };
__asm__(".text\n.align 2\n.globl _dbus_get_version\n_dbus_get_version:\n\tmflr r0\n\tbcl 20, 31, Ldbus_get_version$pb\nLdbus_get_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_get_version-Ldbus_get_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_get_version-Ldbus_get_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_get_version() {
	__asm__(".symbol_resolver _dbus_get_version");
#if defined(__arm64__)
	return __elf_lazy_dbus_get_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_get_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_malloc = { 0, "dbus_malloc" };
extern void __elf_lazy_dbus_malloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_malloc\n___elf_lazy_dbus_malloc:\n\tadrp x16, ___elf_lazy_symbol_dbus_malloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_malloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_malloc = { 0, "dbus_malloc" };
__asm__(".text\n.align 2\n.globl _dbus_malloc\n_dbus_malloc:\n\tmflr r0\n\tbcl 20, 31, Ldbus_malloc$pb\nLdbus_malloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_malloc-Ldbus_malloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_malloc-Ldbus_malloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_malloc() {
	__asm__(".symbol_resolver _dbus_malloc");
#if defined(__arm64__)
	return __elf_lazy_dbus_malloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_malloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_malloc0 = { 0, "dbus_malloc0" };
extern void __elf_lazy_dbus_malloc0(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_malloc0\n___elf_lazy_dbus_malloc0:\n\tadrp x16, ___elf_lazy_symbol_dbus_malloc0@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_malloc0@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_malloc0 = { 0, "dbus_malloc0" };
__asm__(".text\n.align 2\n.globl _dbus_malloc0\n_dbus_malloc0:\n\tmflr r0\n\tbcl 20, 31, Ldbus_malloc0$pb\nLdbus_malloc0$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_malloc0-Ldbus_malloc0$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_malloc0-Ldbus_malloc0$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_malloc0() {
	__asm__(".symbol_resolver _dbus_malloc0");
#if defined(__arm64__)
	return __elf_lazy_dbus_malloc0;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_malloc0");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_allocate_data_slot = { 0, "dbus_message_allocate_data_slot" };
extern void __elf_lazy_dbus_message_allocate_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_allocate_data_slot\n___elf_lazy_dbus_message_allocate_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_allocate_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_allocate_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_allocate_data_slot = { 0, "dbus_message_allocate_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_message_allocate_data_slot\n_dbus_message_allocate_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_allocate_data_slot$pb\nLdbus_message_allocate_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_allocate_data_slot-Ldbus_message_allocate_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_allocate_data_slot-Ldbus_message_allocate_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_allocate_data_slot() {
	__asm__(".symbol_resolver _dbus_message_allocate_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_allocate_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_allocate_data_slot");
}
#endif

#warning "wrapgen: 'dbus_message_append_args' from libdbus-1.so.3 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_append_args = { 0, "dbus_message_append_args" };
extern void __elf_lazy_dbus_message_append_args(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_append_args\n___elf_lazy_dbus_message_append_args:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_append_args@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_append_args@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_append_args = { 0, "dbus_message_append_args" };
__asm__(".text\n.align 2\n.globl _dbus_message_append_args\n_dbus_message_append_args:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_append_args$pb\nLdbus_message_append_args$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_append_args-Ldbus_message_append_args$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_append_args-Ldbus_message_append_args$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_append_args() {
	__asm__(".symbol_resolver _dbus_message_append_args");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_append_args;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_append_args");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_append_args_valist = { 0, "dbus_message_append_args_valist" };
extern void __elf_lazy_dbus_message_append_args_valist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_append_args_valist\n___elf_lazy_dbus_message_append_args_valist:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_append_args_valist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_append_args_valist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_append_args_valist = { 0, "dbus_message_append_args_valist" };
__asm__(".text\n.align 2\n.globl _dbus_message_append_args_valist\n_dbus_message_append_args_valist:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_append_args_valist$pb\nLdbus_message_append_args_valist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_append_args_valist-Ldbus_message_append_args_valist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_append_args_valist-Ldbus_message_append_args_valist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_append_args_valist() {
	__asm__(".symbol_resolver _dbus_message_append_args_valist");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_append_args_valist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_append_args_valist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_contains_unix_fds = { 0, "dbus_message_contains_unix_fds" };
extern void __elf_lazy_dbus_message_contains_unix_fds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_contains_unix_fds\n___elf_lazy_dbus_message_contains_unix_fds:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_contains_unix_fds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_contains_unix_fds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_contains_unix_fds = { 0, "dbus_message_contains_unix_fds" };
__asm__(".text\n.align 2\n.globl _dbus_message_contains_unix_fds\n_dbus_message_contains_unix_fds:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_contains_unix_fds$pb\nLdbus_message_contains_unix_fds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_contains_unix_fds-Ldbus_message_contains_unix_fds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_contains_unix_fds-Ldbus_message_contains_unix_fds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_contains_unix_fds() {
	__asm__(".symbol_resolver _dbus_message_contains_unix_fds");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_contains_unix_fds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_contains_unix_fds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_copy = { 0, "dbus_message_copy" };
extern void __elf_lazy_dbus_message_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_copy\n___elf_lazy_dbus_message_copy:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_copy = { 0, "dbus_message_copy" };
__asm__(".text\n.align 2\n.globl _dbus_message_copy\n_dbus_message_copy:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_copy$pb\nLdbus_message_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_copy-Ldbus_message_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_copy-Ldbus_message_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_copy() {
	__asm__(".symbol_resolver _dbus_message_copy");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_demarshal = { 0, "dbus_message_demarshal" };
extern void __elf_lazy_dbus_message_demarshal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_demarshal\n___elf_lazy_dbus_message_demarshal:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_demarshal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_demarshal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_demarshal = { 0, "dbus_message_demarshal" };
__asm__(".text\n.align 2\n.globl _dbus_message_demarshal\n_dbus_message_demarshal:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_demarshal$pb\nLdbus_message_demarshal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_demarshal-Ldbus_message_demarshal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_demarshal-Ldbus_message_demarshal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_demarshal() {
	__asm__(".symbol_resolver _dbus_message_demarshal");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_demarshal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_demarshal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_demarshal_bytes_needed = { 0, "dbus_message_demarshal_bytes_needed" };
extern void __elf_lazy_dbus_message_demarshal_bytes_needed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_demarshal_bytes_needed\n___elf_lazy_dbus_message_demarshal_bytes_needed:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_demarshal_bytes_needed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_demarshal_bytes_needed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_demarshal_bytes_needed = { 0, "dbus_message_demarshal_bytes_needed" };
__asm__(".text\n.align 2\n.globl _dbus_message_demarshal_bytes_needed\n_dbus_message_demarshal_bytes_needed:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_demarshal_bytes_needed$pb\nLdbus_message_demarshal_bytes_needed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_demarshal_bytes_needed-Ldbus_message_demarshal_bytes_needed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_demarshal_bytes_needed-Ldbus_message_demarshal_bytes_needed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_demarshal_bytes_needed() {
	__asm__(".symbol_resolver _dbus_message_demarshal_bytes_needed");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_demarshal_bytes_needed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_demarshal_bytes_needed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_free_data_slot = { 0, "dbus_message_free_data_slot" };
extern void __elf_lazy_dbus_message_free_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_free_data_slot\n___elf_lazy_dbus_message_free_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_free_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_free_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_free_data_slot = { 0, "dbus_message_free_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_message_free_data_slot\n_dbus_message_free_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_free_data_slot$pb\nLdbus_message_free_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_free_data_slot-Ldbus_message_free_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_free_data_slot-Ldbus_message_free_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_free_data_slot() {
	__asm__(".symbol_resolver _dbus_message_free_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_free_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_free_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_allow_interactive_authorization = { 0, "dbus_message_get_allow_interactive_authorization" };
extern void __elf_lazy_dbus_message_get_allow_interactive_authorization(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_allow_interactive_authorization\n___elf_lazy_dbus_message_get_allow_interactive_authorization:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_allow_interactive_authorization@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_allow_interactive_authorization@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_allow_interactive_authorization = { 0, "dbus_message_get_allow_interactive_authorization" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_allow_interactive_authorization\n_dbus_message_get_allow_interactive_authorization:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_allow_interactive_authorization$pb\nLdbus_message_get_allow_interactive_authorization$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_allow_interactive_authorization-Ldbus_message_get_allow_interactive_authorization$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_allow_interactive_authorization-Ldbus_message_get_allow_interactive_authorization$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_allow_interactive_authorization() {
	__asm__(".symbol_resolver _dbus_message_get_allow_interactive_authorization");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_allow_interactive_authorization;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_allow_interactive_authorization");
}
#endif

#warning "wrapgen: 'dbus_message_get_args' from libdbus-1.so.3 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_args = { 0, "dbus_message_get_args" };
extern void __elf_lazy_dbus_message_get_args(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_args\n___elf_lazy_dbus_message_get_args:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_args@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_args@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_args = { 0, "dbus_message_get_args" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_args\n_dbus_message_get_args:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_args$pb\nLdbus_message_get_args$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_args-Ldbus_message_get_args$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_args-Ldbus_message_get_args$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_args() {
	__asm__(".symbol_resolver _dbus_message_get_args");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_args;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_args");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_args_valist = { 0, "dbus_message_get_args_valist" };
extern void __elf_lazy_dbus_message_get_args_valist(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_args_valist\n___elf_lazy_dbus_message_get_args_valist:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_args_valist@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_args_valist@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_args_valist = { 0, "dbus_message_get_args_valist" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_args_valist\n_dbus_message_get_args_valist:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_args_valist$pb\nLdbus_message_get_args_valist$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_args_valist-Ldbus_message_get_args_valist$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_args_valist-Ldbus_message_get_args_valist$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_args_valist() {
	__asm__(".symbol_resolver _dbus_message_get_args_valist");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_args_valist;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_args_valist");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_auto_start = { 0, "dbus_message_get_auto_start" };
extern void __elf_lazy_dbus_message_get_auto_start(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_auto_start\n___elf_lazy_dbus_message_get_auto_start:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_auto_start@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_auto_start@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_auto_start = { 0, "dbus_message_get_auto_start" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_auto_start\n_dbus_message_get_auto_start:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_auto_start$pb\nLdbus_message_get_auto_start$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_auto_start-Ldbus_message_get_auto_start$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_auto_start-Ldbus_message_get_auto_start$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_auto_start() {
	__asm__(".symbol_resolver _dbus_message_get_auto_start");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_auto_start;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_auto_start");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_container_instance = { 0, "dbus_message_get_container_instance" };
extern void __elf_lazy_dbus_message_get_container_instance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_container_instance\n___elf_lazy_dbus_message_get_container_instance:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_container_instance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_container_instance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_container_instance = { 0, "dbus_message_get_container_instance" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_container_instance\n_dbus_message_get_container_instance:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_container_instance$pb\nLdbus_message_get_container_instance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_container_instance-Ldbus_message_get_container_instance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_container_instance-Ldbus_message_get_container_instance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_container_instance() {
	__asm__(".symbol_resolver _dbus_message_get_container_instance");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_container_instance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_container_instance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_data = { 0, "dbus_message_get_data" };
extern void __elf_lazy_dbus_message_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_data\n___elf_lazy_dbus_message_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_data = { 0, "dbus_message_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_data\n_dbus_message_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_data$pb\nLdbus_message_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_data-Ldbus_message_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_data-Ldbus_message_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_data() {
	__asm__(".symbol_resolver _dbus_message_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_destination = { 0, "dbus_message_get_destination" };
extern void __elf_lazy_dbus_message_get_destination(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_destination\n___elf_lazy_dbus_message_get_destination:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_destination@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_destination@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_destination = { 0, "dbus_message_get_destination" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_destination\n_dbus_message_get_destination:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_destination$pb\nLdbus_message_get_destination$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_destination-Ldbus_message_get_destination$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_destination-Ldbus_message_get_destination$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_destination() {
	__asm__(".symbol_resolver _dbus_message_get_destination");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_destination;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_destination");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_error_name = { 0, "dbus_message_get_error_name" };
extern void __elf_lazy_dbus_message_get_error_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_error_name\n___elf_lazy_dbus_message_get_error_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_error_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_error_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_error_name = { 0, "dbus_message_get_error_name" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_error_name\n_dbus_message_get_error_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_error_name$pb\nLdbus_message_get_error_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_error_name-Ldbus_message_get_error_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_error_name-Ldbus_message_get_error_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_error_name() {
	__asm__(".symbol_resolver _dbus_message_get_error_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_error_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_error_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_interface = { 0, "dbus_message_get_interface" };
extern void __elf_lazy_dbus_message_get_interface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_interface\n___elf_lazy_dbus_message_get_interface:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_interface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_interface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_interface = { 0, "dbus_message_get_interface" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_interface\n_dbus_message_get_interface:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_interface$pb\nLdbus_message_get_interface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_interface-Ldbus_message_get_interface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_interface-Ldbus_message_get_interface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_interface() {
	__asm__(".symbol_resolver _dbus_message_get_interface");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_interface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_interface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_member = { 0, "dbus_message_get_member" };
extern void __elf_lazy_dbus_message_get_member(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_member\n___elf_lazy_dbus_message_get_member:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_member@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_member@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_member = { 0, "dbus_message_get_member" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_member\n_dbus_message_get_member:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_member$pb\nLdbus_message_get_member$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_member-Ldbus_message_get_member$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_member-Ldbus_message_get_member$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_member() {
	__asm__(".symbol_resolver _dbus_message_get_member");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_member;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_member");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_no_reply = { 0, "dbus_message_get_no_reply" };
extern void __elf_lazy_dbus_message_get_no_reply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_no_reply\n___elf_lazy_dbus_message_get_no_reply:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_no_reply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_no_reply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_no_reply = { 0, "dbus_message_get_no_reply" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_no_reply\n_dbus_message_get_no_reply:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_no_reply$pb\nLdbus_message_get_no_reply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_no_reply-Ldbus_message_get_no_reply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_no_reply-Ldbus_message_get_no_reply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_no_reply() {
	__asm__(".symbol_resolver _dbus_message_get_no_reply");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_no_reply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_no_reply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_path = { 0, "dbus_message_get_path" };
extern void __elf_lazy_dbus_message_get_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_path\n___elf_lazy_dbus_message_get_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_path = { 0, "dbus_message_get_path" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_path\n_dbus_message_get_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_path$pb\nLdbus_message_get_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_path-Ldbus_message_get_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_path-Ldbus_message_get_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_path() {
	__asm__(".symbol_resolver _dbus_message_get_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_path_decomposed = { 0, "dbus_message_get_path_decomposed" };
extern void __elf_lazy_dbus_message_get_path_decomposed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_path_decomposed\n___elf_lazy_dbus_message_get_path_decomposed:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_path_decomposed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_path_decomposed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_path_decomposed = { 0, "dbus_message_get_path_decomposed" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_path_decomposed\n_dbus_message_get_path_decomposed:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_path_decomposed$pb\nLdbus_message_get_path_decomposed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_path_decomposed-Ldbus_message_get_path_decomposed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_path_decomposed-Ldbus_message_get_path_decomposed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_path_decomposed() {
	__asm__(".symbol_resolver _dbus_message_get_path_decomposed");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_path_decomposed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_path_decomposed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_reply_serial = { 0, "dbus_message_get_reply_serial" };
extern void __elf_lazy_dbus_message_get_reply_serial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_reply_serial\n___elf_lazy_dbus_message_get_reply_serial:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_reply_serial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_reply_serial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_reply_serial = { 0, "dbus_message_get_reply_serial" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_reply_serial\n_dbus_message_get_reply_serial:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_reply_serial$pb\nLdbus_message_get_reply_serial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_reply_serial-Ldbus_message_get_reply_serial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_reply_serial-Ldbus_message_get_reply_serial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_reply_serial() {
	__asm__(".symbol_resolver _dbus_message_get_reply_serial");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_reply_serial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_reply_serial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_sender = { 0, "dbus_message_get_sender" };
extern void __elf_lazy_dbus_message_get_sender(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_sender\n___elf_lazy_dbus_message_get_sender:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_sender@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_sender@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_sender = { 0, "dbus_message_get_sender" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_sender\n_dbus_message_get_sender:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_sender$pb\nLdbus_message_get_sender$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_sender-Ldbus_message_get_sender$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_sender-Ldbus_message_get_sender$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_sender() {
	__asm__(".symbol_resolver _dbus_message_get_sender");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_sender;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_sender");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_serial = { 0, "dbus_message_get_serial" };
extern void __elf_lazy_dbus_message_get_serial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_serial\n___elf_lazy_dbus_message_get_serial:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_serial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_serial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_serial = { 0, "dbus_message_get_serial" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_serial\n_dbus_message_get_serial:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_serial$pb\nLdbus_message_get_serial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_serial-Ldbus_message_get_serial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_serial-Ldbus_message_get_serial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_serial() {
	__asm__(".symbol_resolver _dbus_message_get_serial");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_serial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_serial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_signature = { 0, "dbus_message_get_signature" };
extern void __elf_lazy_dbus_message_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_signature\n___elf_lazy_dbus_message_get_signature:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_signature = { 0, "dbus_message_get_signature" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_signature\n_dbus_message_get_signature:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_signature$pb\nLdbus_message_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_signature-Ldbus_message_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_signature-Ldbus_message_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_signature() {
	__asm__(".symbol_resolver _dbus_message_get_signature");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_type = { 0, "dbus_message_get_type" };
extern void __elf_lazy_dbus_message_get_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_get_type\n___elf_lazy_dbus_message_get_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_get_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_get_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_get_type = { 0, "dbus_message_get_type" };
__asm__(".text\n.align 2\n.globl _dbus_message_get_type\n_dbus_message_get_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_get_type$pb\nLdbus_message_get_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_get_type-Ldbus_message_get_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_get_type-Ldbus_message_get_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_get_type() {
	__asm__(".symbol_resolver _dbus_message_get_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_get_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_get_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_destination = { 0, "dbus_message_has_destination" };
extern void __elf_lazy_dbus_message_has_destination(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_destination\n___elf_lazy_dbus_message_has_destination:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_destination@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_destination@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_destination = { 0, "dbus_message_has_destination" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_destination\n_dbus_message_has_destination:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_destination$pb\nLdbus_message_has_destination$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_destination-Ldbus_message_has_destination$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_destination-Ldbus_message_has_destination$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_destination() {
	__asm__(".symbol_resolver _dbus_message_has_destination");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_destination;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_destination");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_interface = { 0, "dbus_message_has_interface" };
extern void __elf_lazy_dbus_message_has_interface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_interface\n___elf_lazy_dbus_message_has_interface:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_interface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_interface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_interface = { 0, "dbus_message_has_interface" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_interface\n_dbus_message_has_interface:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_interface$pb\nLdbus_message_has_interface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_interface-Ldbus_message_has_interface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_interface-Ldbus_message_has_interface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_interface() {
	__asm__(".symbol_resolver _dbus_message_has_interface");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_interface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_interface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_member = { 0, "dbus_message_has_member" };
extern void __elf_lazy_dbus_message_has_member(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_member\n___elf_lazy_dbus_message_has_member:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_member@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_member@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_member = { 0, "dbus_message_has_member" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_member\n_dbus_message_has_member:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_member$pb\nLdbus_message_has_member$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_member-Ldbus_message_has_member$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_member-Ldbus_message_has_member$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_member() {
	__asm__(".symbol_resolver _dbus_message_has_member");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_member;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_member");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_path = { 0, "dbus_message_has_path" };
extern void __elf_lazy_dbus_message_has_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_path\n___elf_lazy_dbus_message_has_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_path = { 0, "dbus_message_has_path" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_path\n_dbus_message_has_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_path$pb\nLdbus_message_has_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_path-Ldbus_message_has_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_path-Ldbus_message_has_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_path() {
	__asm__(".symbol_resolver _dbus_message_has_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_sender = { 0, "dbus_message_has_sender" };
extern void __elf_lazy_dbus_message_has_sender(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_sender\n___elf_lazy_dbus_message_has_sender:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_sender@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_sender@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_sender = { 0, "dbus_message_has_sender" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_sender\n_dbus_message_has_sender:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_sender$pb\nLdbus_message_has_sender$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_sender-Ldbus_message_has_sender$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_sender-Ldbus_message_has_sender$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_sender() {
	__asm__(".symbol_resolver _dbus_message_has_sender");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_sender;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_sender");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_signature = { 0, "dbus_message_has_signature" };
extern void __elf_lazy_dbus_message_has_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_has_signature\n___elf_lazy_dbus_message_has_signature:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_has_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_has_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_has_signature = { 0, "dbus_message_has_signature" };
__asm__(".text\n.align 2\n.globl _dbus_message_has_signature\n_dbus_message_has_signature:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_has_signature$pb\nLdbus_message_has_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_has_signature-Ldbus_message_has_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_has_signature-Ldbus_message_has_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_has_signature() {
	__asm__(".symbol_resolver _dbus_message_has_signature");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_has_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_has_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_error = { 0, "dbus_message_is_error" };
extern void __elf_lazy_dbus_message_is_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_is_error\n___elf_lazy_dbus_message_is_error:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_is_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_is_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_error = { 0, "dbus_message_is_error" };
__asm__(".text\n.align 2\n.globl _dbus_message_is_error\n_dbus_message_is_error:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_is_error$pb\nLdbus_message_is_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_is_error-Ldbus_message_is_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_is_error-Ldbus_message_is_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_is_error() {
	__asm__(".symbol_resolver _dbus_message_is_error");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_is_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_is_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_method_call = { 0, "dbus_message_is_method_call" };
extern void __elf_lazy_dbus_message_is_method_call(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_is_method_call\n___elf_lazy_dbus_message_is_method_call:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_is_method_call@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_is_method_call@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_method_call = { 0, "dbus_message_is_method_call" };
__asm__(".text\n.align 2\n.globl _dbus_message_is_method_call\n_dbus_message_is_method_call:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_is_method_call$pb\nLdbus_message_is_method_call$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_is_method_call-Ldbus_message_is_method_call$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_is_method_call-Ldbus_message_is_method_call$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_is_method_call() {
	__asm__(".symbol_resolver _dbus_message_is_method_call");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_is_method_call;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_is_method_call");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_signal = { 0, "dbus_message_is_signal" };
extern void __elf_lazy_dbus_message_is_signal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_is_signal\n___elf_lazy_dbus_message_is_signal:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_is_signal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_is_signal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_is_signal = { 0, "dbus_message_is_signal" };
__asm__(".text\n.align 2\n.globl _dbus_message_is_signal\n_dbus_message_is_signal:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_is_signal$pb\nLdbus_message_is_signal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_is_signal-Ldbus_message_is_signal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_is_signal-Ldbus_message_is_signal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_is_signal() {
	__asm__(".symbol_resolver _dbus_message_is_signal");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_is_signal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_is_signal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_abandon_container = { 0, "dbus_message_iter_abandon_container" };
extern void __elf_lazy_dbus_message_iter_abandon_container(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_abandon_container\n___elf_lazy_dbus_message_iter_abandon_container:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_abandon_container@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_abandon_container@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_abandon_container = { 0, "dbus_message_iter_abandon_container" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_abandon_container\n_dbus_message_iter_abandon_container:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_abandon_container$pb\nLdbus_message_iter_abandon_container$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_abandon_container-Ldbus_message_iter_abandon_container$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_abandon_container-Ldbus_message_iter_abandon_container$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_abandon_container() {
	__asm__(".symbol_resolver _dbus_message_iter_abandon_container");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_abandon_container;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_abandon_container");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_abandon_container_if_open = { 0, "dbus_message_iter_abandon_container_if_open" };
extern void __elf_lazy_dbus_message_iter_abandon_container_if_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_abandon_container_if_open\n___elf_lazy_dbus_message_iter_abandon_container_if_open:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_abandon_container_if_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_abandon_container_if_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_abandon_container_if_open = { 0, "dbus_message_iter_abandon_container_if_open" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_abandon_container_if_open\n_dbus_message_iter_abandon_container_if_open:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_abandon_container_if_open$pb\nLdbus_message_iter_abandon_container_if_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_abandon_container_if_open-Ldbus_message_iter_abandon_container_if_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_abandon_container_if_open-Ldbus_message_iter_abandon_container_if_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_abandon_container_if_open() {
	__asm__(".symbol_resolver _dbus_message_iter_abandon_container_if_open");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_abandon_container_if_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_abandon_container_if_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_append_basic = { 0, "dbus_message_iter_append_basic" };
extern void __elf_lazy_dbus_message_iter_append_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_append_basic\n___elf_lazy_dbus_message_iter_append_basic:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_append_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_append_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_append_basic = { 0, "dbus_message_iter_append_basic" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_append_basic\n_dbus_message_iter_append_basic:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_append_basic$pb\nLdbus_message_iter_append_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_append_basic-Ldbus_message_iter_append_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_append_basic-Ldbus_message_iter_append_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_append_basic() {
	__asm__(".symbol_resolver _dbus_message_iter_append_basic");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_append_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_append_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_append_fixed_array = { 0, "dbus_message_iter_append_fixed_array" };
extern void __elf_lazy_dbus_message_iter_append_fixed_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_append_fixed_array\n___elf_lazy_dbus_message_iter_append_fixed_array:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_append_fixed_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_append_fixed_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_append_fixed_array = { 0, "dbus_message_iter_append_fixed_array" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_append_fixed_array\n_dbus_message_iter_append_fixed_array:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_append_fixed_array$pb\nLdbus_message_iter_append_fixed_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_append_fixed_array-Ldbus_message_iter_append_fixed_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_append_fixed_array-Ldbus_message_iter_append_fixed_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_append_fixed_array() {
	__asm__(".symbol_resolver _dbus_message_iter_append_fixed_array");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_append_fixed_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_append_fixed_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_close_container = { 0, "dbus_message_iter_close_container" };
extern void __elf_lazy_dbus_message_iter_close_container(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_close_container\n___elf_lazy_dbus_message_iter_close_container:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_close_container@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_close_container@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_close_container = { 0, "dbus_message_iter_close_container" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_close_container\n_dbus_message_iter_close_container:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_close_container$pb\nLdbus_message_iter_close_container$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_close_container-Ldbus_message_iter_close_container$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_close_container-Ldbus_message_iter_close_container$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_close_container() {
	__asm__(".symbol_resolver _dbus_message_iter_close_container");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_close_container;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_close_container");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_arg_type = { 0, "dbus_message_iter_get_arg_type" };
extern void __elf_lazy_dbus_message_iter_get_arg_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_arg_type\n___elf_lazy_dbus_message_iter_get_arg_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_arg_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_arg_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_arg_type = { 0, "dbus_message_iter_get_arg_type" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_arg_type\n_dbus_message_iter_get_arg_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_arg_type$pb\nLdbus_message_iter_get_arg_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_arg_type-Ldbus_message_iter_get_arg_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_arg_type-Ldbus_message_iter_get_arg_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_arg_type() {
	__asm__(".symbol_resolver _dbus_message_iter_get_arg_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_arg_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_arg_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_array_len = { 0, "dbus_message_iter_get_array_len" };
extern void __elf_lazy_dbus_message_iter_get_array_len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_array_len\n___elf_lazy_dbus_message_iter_get_array_len:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_array_len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_array_len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_array_len = { 0, "dbus_message_iter_get_array_len" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_array_len\n_dbus_message_iter_get_array_len:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_array_len$pb\nLdbus_message_iter_get_array_len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_array_len-Ldbus_message_iter_get_array_len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_array_len-Ldbus_message_iter_get_array_len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_array_len() {
	__asm__(".symbol_resolver _dbus_message_iter_get_array_len");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_array_len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_array_len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_basic = { 0, "dbus_message_iter_get_basic" };
extern void __elf_lazy_dbus_message_iter_get_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_basic\n___elf_lazy_dbus_message_iter_get_basic:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_basic = { 0, "dbus_message_iter_get_basic" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_basic\n_dbus_message_iter_get_basic:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_basic$pb\nLdbus_message_iter_get_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_basic-Ldbus_message_iter_get_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_basic-Ldbus_message_iter_get_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_basic() {
	__asm__(".symbol_resolver _dbus_message_iter_get_basic");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_element_count = { 0, "dbus_message_iter_get_element_count" };
extern void __elf_lazy_dbus_message_iter_get_element_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_element_count\n___elf_lazy_dbus_message_iter_get_element_count:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_element_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_element_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_element_count = { 0, "dbus_message_iter_get_element_count" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_element_count\n_dbus_message_iter_get_element_count:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_element_count$pb\nLdbus_message_iter_get_element_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_element_count-Ldbus_message_iter_get_element_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_element_count-Ldbus_message_iter_get_element_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_element_count() {
	__asm__(".symbol_resolver _dbus_message_iter_get_element_count");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_element_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_element_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_element_type = { 0, "dbus_message_iter_get_element_type" };
extern void __elf_lazy_dbus_message_iter_get_element_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_element_type\n___elf_lazy_dbus_message_iter_get_element_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_element_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_element_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_element_type = { 0, "dbus_message_iter_get_element_type" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_element_type\n_dbus_message_iter_get_element_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_element_type$pb\nLdbus_message_iter_get_element_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_element_type-Ldbus_message_iter_get_element_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_element_type-Ldbus_message_iter_get_element_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_element_type() {
	__asm__(".symbol_resolver _dbus_message_iter_get_element_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_element_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_element_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_fixed_array = { 0, "dbus_message_iter_get_fixed_array" };
extern void __elf_lazy_dbus_message_iter_get_fixed_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_fixed_array\n___elf_lazy_dbus_message_iter_get_fixed_array:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_fixed_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_fixed_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_fixed_array = { 0, "dbus_message_iter_get_fixed_array" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_fixed_array\n_dbus_message_iter_get_fixed_array:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_fixed_array$pb\nLdbus_message_iter_get_fixed_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_fixed_array-Ldbus_message_iter_get_fixed_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_fixed_array-Ldbus_message_iter_get_fixed_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_fixed_array() {
	__asm__(".symbol_resolver _dbus_message_iter_get_fixed_array");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_fixed_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_fixed_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_signature = { 0, "dbus_message_iter_get_signature" };
extern void __elf_lazy_dbus_message_iter_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_get_signature\n___elf_lazy_dbus_message_iter_get_signature:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_get_signature = { 0, "dbus_message_iter_get_signature" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_get_signature\n_dbus_message_iter_get_signature:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_get_signature$pb\nLdbus_message_iter_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_get_signature-Ldbus_message_iter_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_get_signature-Ldbus_message_iter_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_get_signature() {
	__asm__(".symbol_resolver _dbus_message_iter_get_signature");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_has_next = { 0, "dbus_message_iter_has_next" };
extern void __elf_lazy_dbus_message_iter_has_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_has_next\n___elf_lazy_dbus_message_iter_has_next:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_has_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_has_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_has_next = { 0, "dbus_message_iter_has_next" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_has_next\n_dbus_message_iter_has_next:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_has_next$pb\nLdbus_message_iter_has_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_has_next-Ldbus_message_iter_has_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_has_next-Ldbus_message_iter_has_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_has_next() {
	__asm__(".symbol_resolver _dbus_message_iter_has_next");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_has_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_has_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init = { 0, "dbus_message_iter_init" };
extern void __elf_lazy_dbus_message_iter_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_init\n___elf_lazy_dbus_message_iter_init:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init = { 0, "dbus_message_iter_init" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_init\n_dbus_message_iter_init:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_init$pb\nLdbus_message_iter_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_init-Ldbus_message_iter_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_init-Ldbus_message_iter_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_init() {
	__asm__(".symbol_resolver _dbus_message_iter_init");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init_append = { 0, "dbus_message_iter_init_append" };
extern void __elf_lazy_dbus_message_iter_init_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_init_append\n___elf_lazy_dbus_message_iter_init_append:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_init_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_init_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init_append = { 0, "dbus_message_iter_init_append" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_init_append\n_dbus_message_iter_init_append:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_init_append$pb\nLdbus_message_iter_init_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_init_append-Ldbus_message_iter_init_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_init_append-Ldbus_message_iter_init_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_init_append() {
	__asm__(".symbol_resolver _dbus_message_iter_init_append");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_init_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_init_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init_closed = { 0, "dbus_message_iter_init_closed" };
extern void __elf_lazy_dbus_message_iter_init_closed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_init_closed\n___elf_lazy_dbus_message_iter_init_closed:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_init_closed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_init_closed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_init_closed = { 0, "dbus_message_iter_init_closed" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_init_closed\n_dbus_message_iter_init_closed:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_init_closed$pb\nLdbus_message_iter_init_closed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_init_closed-Ldbus_message_iter_init_closed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_init_closed-Ldbus_message_iter_init_closed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_init_closed() {
	__asm__(".symbol_resolver _dbus_message_iter_init_closed");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_init_closed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_init_closed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_next = { 0, "dbus_message_iter_next" };
extern void __elf_lazy_dbus_message_iter_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_next\n___elf_lazy_dbus_message_iter_next:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_next = { 0, "dbus_message_iter_next" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_next\n_dbus_message_iter_next:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_next$pb\nLdbus_message_iter_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_next-Ldbus_message_iter_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_next-Ldbus_message_iter_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_next() {
	__asm__(".symbol_resolver _dbus_message_iter_next");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_open_container = { 0, "dbus_message_iter_open_container" };
extern void __elf_lazy_dbus_message_iter_open_container(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_open_container\n___elf_lazy_dbus_message_iter_open_container:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_open_container@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_open_container@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_open_container = { 0, "dbus_message_iter_open_container" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_open_container\n_dbus_message_iter_open_container:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_open_container$pb\nLdbus_message_iter_open_container$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_open_container-Ldbus_message_iter_open_container$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_open_container-Ldbus_message_iter_open_container$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_open_container() {
	__asm__(".symbol_resolver _dbus_message_iter_open_container");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_open_container;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_open_container");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_recurse = { 0, "dbus_message_iter_recurse" };
extern void __elf_lazy_dbus_message_iter_recurse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_iter_recurse\n___elf_lazy_dbus_message_iter_recurse:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_iter_recurse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_iter_recurse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_iter_recurse = { 0, "dbus_message_iter_recurse" };
__asm__(".text\n.align 2\n.globl _dbus_message_iter_recurse\n_dbus_message_iter_recurse:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_iter_recurse$pb\nLdbus_message_iter_recurse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_iter_recurse-Ldbus_message_iter_recurse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_iter_recurse-Ldbus_message_iter_recurse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_iter_recurse() {
	__asm__(".symbol_resolver _dbus_message_iter_recurse");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_iter_recurse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_iter_recurse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_lock = { 0, "dbus_message_lock" };
extern void __elf_lazy_dbus_message_lock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_lock\n___elf_lazy_dbus_message_lock:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_lock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_lock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_lock = { 0, "dbus_message_lock" };
__asm__(".text\n.align 2\n.globl _dbus_message_lock\n_dbus_message_lock:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_lock$pb\nLdbus_message_lock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_lock-Ldbus_message_lock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_lock-Ldbus_message_lock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_lock() {
	__asm__(".symbol_resolver _dbus_message_lock");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_lock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_lock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_marshal = { 0, "dbus_message_marshal" };
extern void __elf_lazy_dbus_message_marshal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_marshal\n___elf_lazy_dbus_message_marshal:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_marshal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_marshal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_marshal = { 0, "dbus_message_marshal" };
__asm__(".text\n.align 2\n.globl _dbus_message_marshal\n_dbus_message_marshal:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_marshal$pb\nLdbus_message_marshal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_marshal-Ldbus_message_marshal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_marshal-Ldbus_message_marshal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_marshal() {
	__asm__(".symbol_resolver _dbus_message_marshal");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_marshal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_marshal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new = { 0, "dbus_message_new" };
extern void __elf_lazy_dbus_message_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new\n___elf_lazy_dbus_message_new:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new = { 0, "dbus_message_new" };
__asm__(".text\n.align 2\n.globl _dbus_message_new\n_dbus_message_new:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new$pb\nLdbus_message_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new-Ldbus_message_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new-Ldbus_message_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new() {
	__asm__(".symbol_resolver _dbus_message_new");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_error = { 0, "dbus_message_new_error" };
extern void __elf_lazy_dbus_message_new_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new_error\n___elf_lazy_dbus_message_new_error:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_error = { 0, "dbus_message_new_error" };
__asm__(".text\n.align 2\n.globl _dbus_message_new_error\n_dbus_message_new_error:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new_error$pb\nLdbus_message_new_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new_error-Ldbus_message_new_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new_error-Ldbus_message_new_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new_error() {
	__asm__(".symbol_resolver _dbus_message_new_error");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_error_printf = { 0, "dbus_message_new_error_printf" };
extern void __elf_lazy_dbus_message_new_error_printf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new_error_printf\n___elf_lazy_dbus_message_new_error_printf:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new_error_printf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new_error_printf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_error_printf = { 0, "dbus_message_new_error_printf" };
__asm__(".text\n.align 2\n.globl _dbus_message_new_error_printf\n_dbus_message_new_error_printf:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new_error_printf$pb\nLdbus_message_new_error_printf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new_error_printf-Ldbus_message_new_error_printf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new_error_printf-Ldbus_message_new_error_printf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new_error_printf() {
	__asm__(".symbol_resolver _dbus_message_new_error_printf");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new_error_printf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new_error_printf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_method_call = { 0, "dbus_message_new_method_call" };
extern void __elf_lazy_dbus_message_new_method_call(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new_method_call\n___elf_lazy_dbus_message_new_method_call:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new_method_call@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new_method_call@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_method_call = { 0, "dbus_message_new_method_call" };
__asm__(".text\n.align 2\n.globl _dbus_message_new_method_call\n_dbus_message_new_method_call:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new_method_call$pb\nLdbus_message_new_method_call$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new_method_call-Ldbus_message_new_method_call$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new_method_call-Ldbus_message_new_method_call$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new_method_call() {
	__asm__(".symbol_resolver _dbus_message_new_method_call");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new_method_call;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new_method_call");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_method_return = { 0, "dbus_message_new_method_return" };
extern void __elf_lazy_dbus_message_new_method_return(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new_method_return\n___elf_lazy_dbus_message_new_method_return:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new_method_return@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new_method_return@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_method_return = { 0, "dbus_message_new_method_return" };
__asm__(".text\n.align 2\n.globl _dbus_message_new_method_return\n_dbus_message_new_method_return:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new_method_return$pb\nLdbus_message_new_method_return$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new_method_return-Ldbus_message_new_method_return$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new_method_return-Ldbus_message_new_method_return$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new_method_return() {
	__asm__(".symbol_resolver _dbus_message_new_method_return");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new_method_return;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new_method_return");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_signal = { 0, "dbus_message_new_signal" };
extern void __elf_lazy_dbus_message_new_signal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_new_signal\n___elf_lazy_dbus_message_new_signal:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_new_signal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_new_signal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_new_signal = { 0, "dbus_message_new_signal" };
__asm__(".text\n.align 2\n.globl _dbus_message_new_signal\n_dbus_message_new_signal:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_new_signal$pb\nLdbus_message_new_signal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_new_signal-Ldbus_message_new_signal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_new_signal-Ldbus_message_new_signal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_new_signal() {
	__asm__(".symbol_resolver _dbus_message_new_signal");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_new_signal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_new_signal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_ref = { 0, "dbus_message_ref" };
extern void __elf_lazy_dbus_message_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_ref\n___elf_lazy_dbus_message_ref:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_ref = { 0, "dbus_message_ref" };
__asm__(".text\n.align 2\n.globl _dbus_message_ref\n_dbus_message_ref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_ref$pb\nLdbus_message_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_ref-Ldbus_message_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_ref-Ldbus_message_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_ref() {
	__asm__(".symbol_resolver _dbus_message_ref");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_allow_interactive_authorization = { 0, "dbus_message_set_allow_interactive_authorization" };
extern void __elf_lazy_dbus_message_set_allow_interactive_authorization(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_allow_interactive_authorization\n___elf_lazy_dbus_message_set_allow_interactive_authorization:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_allow_interactive_authorization@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_allow_interactive_authorization@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_allow_interactive_authorization = { 0, "dbus_message_set_allow_interactive_authorization" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_allow_interactive_authorization\n_dbus_message_set_allow_interactive_authorization:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_allow_interactive_authorization$pb\nLdbus_message_set_allow_interactive_authorization$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_allow_interactive_authorization-Ldbus_message_set_allow_interactive_authorization$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_allow_interactive_authorization-Ldbus_message_set_allow_interactive_authorization$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_allow_interactive_authorization() {
	__asm__(".symbol_resolver _dbus_message_set_allow_interactive_authorization");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_allow_interactive_authorization;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_allow_interactive_authorization");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_auto_start = { 0, "dbus_message_set_auto_start" };
extern void __elf_lazy_dbus_message_set_auto_start(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_auto_start\n___elf_lazy_dbus_message_set_auto_start:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_auto_start@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_auto_start@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_auto_start = { 0, "dbus_message_set_auto_start" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_auto_start\n_dbus_message_set_auto_start:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_auto_start$pb\nLdbus_message_set_auto_start$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_auto_start-Ldbus_message_set_auto_start$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_auto_start-Ldbus_message_set_auto_start$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_auto_start() {
	__asm__(".symbol_resolver _dbus_message_set_auto_start");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_auto_start;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_auto_start");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_container_instance = { 0, "dbus_message_set_container_instance" };
extern void __elf_lazy_dbus_message_set_container_instance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_container_instance\n___elf_lazy_dbus_message_set_container_instance:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_container_instance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_container_instance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_container_instance = { 0, "dbus_message_set_container_instance" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_container_instance\n_dbus_message_set_container_instance:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_container_instance$pb\nLdbus_message_set_container_instance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_container_instance-Ldbus_message_set_container_instance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_container_instance-Ldbus_message_set_container_instance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_container_instance() {
	__asm__(".symbol_resolver _dbus_message_set_container_instance");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_container_instance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_container_instance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_data = { 0, "dbus_message_set_data" };
extern void __elf_lazy_dbus_message_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_data\n___elf_lazy_dbus_message_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_data = { 0, "dbus_message_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_data\n_dbus_message_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_data$pb\nLdbus_message_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_data-Ldbus_message_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_data-Ldbus_message_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_data() {
	__asm__(".symbol_resolver _dbus_message_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_destination = { 0, "dbus_message_set_destination" };
extern void __elf_lazy_dbus_message_set_destination(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_destination\n___elf_lazy_dbus_message_set_destination:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_destination@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_destination@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_destination = { 0, "dbus_message_set_destination" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_destination\n_dbus_message_set_destination:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_destination$pb\nLdbus_message_set_destination$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_destination-Ldbus_message_set_destination$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_destination-Ldbus_message_set_destination$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_destination() {
	__asm__(".symbol_resolver _dbus_message_set_destination");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_destination;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_destination");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_error_name = { 0, "dbus_message_set_error_name" };
extern void __elf_lazy_dbus_message_set_error_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_error_name\n___elf_lazy_dbus_message_set_error_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_error_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_error_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_error_name = { 0, "dbus_message_set_error_name" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_error_name\n_dbus_message_set_error_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_error_name$pb\nLdbus_message_set_error_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_error_name-Ldbus_message_set_error_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_error_name-Ldbus_message_set_error_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_error_name() {
	__asm__(".symbol_resolver _dbus_message_set_error_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_error_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_error_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_interface = { 0, "dbus_message_set_interface" };
extern void __elf_lazy_dbus_message_set_interface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_interface\n___elf_lazy_dbus_message_set_interface:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_interface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_interface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_interface = { 0, "dbus_message_set_interface" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_interface\n_dbus_message_set_interface:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_interface$pb\nLdbus_message_set_interface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_interface-Ldbus_message_set_interface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_interface-Ldbus_message_set_interface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_interface() {
	__asm__(".symbol_resolver _dbus_message_set_interface");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_interface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_interface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_member = { 0, "dbus_message_set_member" };
extern void __elf_lazy_dbus_message_set_member(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_member\n___elf_lazy_dbus_message_set_member:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_member@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_member@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_member = { 0, "dbus_message_set_member" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_member\n_dbus_message_set_member:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_member$pb\nLdbus_message_set_member$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_member-Ldbus_message_set_member$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_member-Ldbus_message_set_member$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_member() {
	__asm__(".symbol_resolver _dbus_message_set_member");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_member;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_member");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_no_reply = { 0, "dbus_message_set_no_reply" };
extern void __elf_lazy_dbus_message_set_no_reply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_no_reply\n___elf_lazy_dbus_message_set_no_reply:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_no_reply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_no_reply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_no_reply = { 0, "dbus_message_set_no_reply" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_no_reply\n_dbus_message_set_no_reply:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_no_reply$pb\nLdbus_message_set_no_reply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_no_reply-Ldbus_message_set_no_reply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_no_reply-Ldbus_message_set_no_reply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_no_reply() {
	__asm__(".symbol_resolver _dbus_message_set_no_reply");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_no_reply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_no_reply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_path = { 0, "dbus_message_set_path" };
extern void __elf_lazy_dbus_message_set_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_path\n___elf_lazy_dbus_message_set_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_path = { 0, "dbus_message_set_path" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_path\n_dbus_message_set_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_path$pb\nLdbus_message_set_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_path-Ldbus_message_set_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_path-Ldbus_message_set_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_path() {
	__asm__(".symbol_resolver _dbus_message_set_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_reply_serial = { 0, "dbus_message_set_reply_serial" };
extern void __elf_lazy_dbus_message_set_reply_serial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_reply_serial\n___elf_lazy_dbus_message_set_reply_serial:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_reply_serial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_reply_serial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_reply_serial = { 0, "dbus_message_set_reply_serial" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_reply_serial\n_dbus_message_set_reply_serial:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_reply_serial$pb\nLdbus_message_set_reply_serial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_reply_serial-Ldbus_message_set_reply_serial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_reply_serial-Ldbus_message_set_reply_serial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_reply_serial() {
	__asm__(".symbol_resolver _dbus_message_set_reply_serial");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_reply_serial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_reply_serial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_sender = { 0, "dbus_message_set_sender" };
extern void __elf_lazy_dbus_message_set_sender(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_sender\n___elf_lazy_dbus_message_set_sender:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_sender@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_sender@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_sender = { 0, "dbus_message_set_sender" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_sender\n_dbus_message_set_sender:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_sender$pb\nLdbus_message_set_sender$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_sender-Ldbus_message_set_sender$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_sender-Ldbus_message_set_sender$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_sender() {
	__asm__(".symbol_resolver _dbus_message_set_sender");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_sender;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_sender");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_serial = { 0, "dbus_message_set_serial" };
extern void __elf_lazy_dbus_message_set_serial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_set_serial\n___elf_lazy_dbus_message_set_serial:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_set_serial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_set_serial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_set_serial = { 0, "dbus_message_set_serial" };
__asm__(".text\n.align 2\n.globl _dbus_message_set_serial\n_dbus_message_set_serial:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_set_serial$pb\nLdbus_message_set_serial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_set_serial-Ldbus_message_set_serial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_set_serial-Ldbus_message_set_serial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_set_serial() {
	__asm__(".symbol_resolver _dbus_message_set_serial");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_set_serial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_set_serial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_type_from_string = { 0, "dbus_message_type_from_string" };
extern void __elf_lazy_dbus_message_type_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_type_from_string\n___elf_lazy_dbus_message_type_from_string:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_type_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_type_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_type_from_string = { 0, "dbus_message_type_from_string" };
__asm__(".text\n.align 2\n.globl _dbus_message_type_from_string\n_dbus_message_type_from_string:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_type_from_string$pb\nLdbus_message_type_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_type_from_string-Ldbus_message_type_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_type_from_string-Ldbus_message_type_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_type_from_string() {
	__asm__(".symbol_resolver _dbus_message_type_from_string");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_type_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_type_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_type_to_string = { 0, "dbus_message_type_to_string" };
extern void __elf_lazy_dbus_message_type_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_type_to_string\n___elf_lazy_dbus_message_type_to_string:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_type_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_type_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_type_to_string = { 0, "dbus_message_type_to_string" };
__asm__(".text\n.align 2\n.globl _dbus_message_type_to_string\n_dbus_message_type_to_string:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_type_to_string$pb\nLdbus_message_type_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_type_to_string-Ldbus_message_type_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_type_to_string-Ldbus_message_type_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_type_to_string() {
	__asm__(".symbol_resolver _dbus_message_type_to_string");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_type_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_type_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_unref = { 0, "dbus_message_unref" };
extern void __elf_lazy_dbus_message_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_message_unref\n___elf_lazy_dbus_message_unref:\n\tadrp x16, ___elf_lazy_symbol_dbus_message_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_message_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_message_unref = { 0, "dbus_message_unref" };
__asm__(".text\n.align 2\n.globl _dbus_message_unref\n_dbus_message_unref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_message_unref$pb\nLdbus_message_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_message_unref-Ldbus_message_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_message_unref-Ldbus_message_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_message_unref() {
	__asm__(".symbol_resolver _dbus_message_unref");
#if defined(__arm64__)
	return __elf_lazy_dbus_message_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_message_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_move_error = { 0, "dbus_move_error" };
extern void __elf_lazy_dbus_move_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_move_error\n___elf_lazy_dbus_move_error:\n\tadrp x16, ___elf_lazy_symbol_dbus_move_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_move_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_move_error = { 0, "dbus_move_error" };
__asm__(".text\n.align 2\n.globl _dbus_move_error\n_dbus_move_error:\n\tmflr r0\n\tbcl 20, 31, Ldbus_move_error$pb\nLdbus_move_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_move_error-Ldbus_move_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_move_error-Ldbus_move_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_move_error() {
	__asm__(".symbol_resolver _dbus_move_error");
#if defined(__arm64__)
	return __elf_lazy_dbus_move_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_move_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_parse_address = { 0, "dbus_parse_address" };
extern void __elf_lazy_dbus_parse_address(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_parse_address\n___elf_lazy_dbus_parse_address:\n\tadrp x16, ___elf_lazy_symbol_dbus_parse_address@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_parse_address@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_parse_address = { 0, "dbus_parse_address" };
__asm__(".text\n.align 2\n.globl _dbus_parse_address\n_dbus_parse_address:\n\tmflr r0\n\tbcl 20, 31, Ldbus_parse_address$pb\nLdbus_parse_address$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_parse_address-Ldbus_parse_address$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_parse_address-Ldbus_parse_address$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_parse_address() {
	__asm__(".symbol_resolver _dbus_parse_address");
#if defined(__arm64__)
	return __elf_lazy_dbus_parse_address;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_parse_address");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_allocate_data_slot = { 0, "dbus_pending_call_allocate_data_slot" };
extern void __elf_lazy_dbus_pending_call_allocate_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_allocate_data_slot\n___elf_lazy_dbus_pending_call_allocate_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_allocate_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_allocate_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_allocate_data_slot = { 0, "dbus_pending_call_allocate_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_allocate_data_slot\n_dbus_pending_call_allocate_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_allocate_data_slot$pb\nLdbus_pending_call_allocate_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_allocate_data_slot-Ldbus_pending_call_allocate_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_allocate_data_slot-Ldbus_pending_call_allocate_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_allocate_data_slot() {
	__asm__(".symbol_resolver _dbus_pending_call_allocate_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_allocate_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_allocate_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_block = { 0, "dbus_pending_call_block" };
extern void __elf_lazy_dbus_pending_call_block(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_block\n___elf_lazy_dbus_pending_call_block:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_block@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_block@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_block = { 0, "dbus_pending_call_block" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_block\n_dbus_pending_call_block:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_block$pb\nLdbus_pending_call_block$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_block-Ldbus_pending_call_block$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_block-Ldbus_pending_call_block$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_block() {
	__asm__(".symbol_resolver _dbus_pending_call_block");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_block;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_block");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_cancel = { 0, "dbus_pending_call_cancel" };
extern void __elf_lazy_dbus_pending_call_cancel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_cancel\n___elf_lazy_dbus_pending_call_cancel:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_cancel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_cancel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_cancel = { 0, "dbus_pending_call_cancel" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_cancel\n_dbus_pending_call_cancel:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_cancel$pb\nLdbus_pending_call_cancel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_cancel-Ldbus_pending_call_cancel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_cancel-Ldbus_pending_call_cancel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_cancel() {
	__asm__(".symbol_resolver _dbus_pending_call_cancel");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_cancel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_cancel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_free_data_slot = { 0, "dbus_pending_call_free_data_slot" };
extern void __elf_lazy_dbus_pending_call_free_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_free_data_slot\n___elf_lazy_dbus_pending_call_free_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_free_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_free_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_free_data_slot = { 0, "dbus_pending_call_free_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_free_data_slot\n_dbus_pending_call_free_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_free_data_slot$pb\nLdbus_pending_call_free_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_free_data_slot-Ldbus_pending_call_free_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_free_data_slot-Ldbus_pending_call_free_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_free_data_slot() {
	__asm__(".symbol_resolver _dbus_pending_call_free_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_free_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_free_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_get_completed = { 0, "dbus_pending_call_get_completed" };
extern void __elf_lazy_dbus_pending_call_get_completed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_get_completed\n___elf_lazy_dbus_pending_call_get_completed:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_get_completed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_get_completed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_get_completed = { 0, "dbus_pending_call_get_completed" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_get_completed\n_dbus_pending_call_get_completed:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_get_completed$pb\nLdbus_pending_call_get_completed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_get_completed-Ldbus_pending_call_get_completed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_get_completed-Ldbus_pending_call_get_completed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_get_completed() {
	__asm__(".symbol_resolver _dbus_pending_call_get_completed");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_get_completed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_get_completed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_get_data = { 0, "dbus_pending_call_get_data" };
extern void __elf_lazy_dbus_pending_call_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_get_data\n___elf_lazy_dbus_pending_call_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_get_data = { 0, "dbus_pending_call_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_get_data\n_dbus_pending_call_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_get_data$pb\nLdbus_pending_call_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_get_data-Ldbus_pending_call_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_get_data-Ldbus_pending_call_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_get_data() {
	__asm__(".symbol_resolver _dbus_pending_call_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_ref = { 0, "dbus_pending_call_ref" };
extern void __elf_lazy_dbus_pending_call_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_ref\n___elf_lazy_dbus_pending_call_ref:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_ref = { 0, "dbus_pending_call_ref" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_ref\n_dbus_pending_call_ref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_ref$pb\nLdbus_pending_call_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_ref-Ldbus_pending_call_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_ref-Ldbus_pending_call_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_ref() {
	__asm__(".symbol_resolver _dbus_pending_call_ref");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_set_data = { 0, "dbus_pending_call_set_data" };
extern void __elf_lazy_dbus_pending_call_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_set_data\n___elf_lazy_dbus_pending_call_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_set_data = { 0, "dbus_pending_call_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_set_data\n_dbus_pending_call_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_set_data$pb\nLdbus_pending_call_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_set_data-Ldbus_pending_call_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_set_data-Ldbus_pending_call_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_set_data() {
	__asm__(".symbol_resolver _dbus_pending_call_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_set_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_set_notify = { 0, "dbus_pending_call_set_notify" };
extern void __elf_lazy_dbus_pending_call_set_notify(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_set_notify\n___elf_lazy_dbus_pending_call_set_notify:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_set_notify@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_set_notify@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_set_notify = { 0, "dbus_pending_call_set_notify" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_set_notify\n_dbus_pending_call_set_notify:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_set_notify$pb\nLdbus_pending_call_set_notify$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_set_notify-Ldbus_pending_call_set_notify$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_set_notify-Ldbus_pending_call_set_notify$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_set_notify() {
	__asm__(".symbol_resolver _dbus_pending_call_set_notify");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_set_notify;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_set_notify");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_steal_reply = { 0, "dbus_pending_call_steal_reply" };
extern void __elf_lazy_dbus_pending_call_steal_reply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_steal_reply\n___elf_lazy_dbus_pending_call_steal_reply:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_steal_reply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_steal_reply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_steal_reply = { 0, "dbus_pending_call_steal_reply" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_steal_reply\n_dbus_pending_call_steal_reply:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_steal_reply$pb\nLdbus_pending_call_steal_reply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_steal_reply-Ldbus_pending_call_steal_reply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_steal_reply-Ldbus_pending_call_steal_reply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_steal_reply() {
	__asm__(".symbol_resolver _dbus_pending_call_steal_reply");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_steal_reply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_steal_reply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_unref = { 0, "dbus_pending_call_unref" };
extern void __elf_lazy_dbus_pending_call_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_pending_call_unref\n___elf_lazy_dbus_pending_call_unref:\n\tadrp x16, ___elf_lazy_symbol_dbus_pending_call_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_pending_call_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_pending_call_unref = { 0, "dbus_pending_call_unref" };
__asm__(".text\n.align 2\n.globl _dbus_pending_call_unref\n_dbus_pending_call_unref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_pending_call_unref$pb\nLdbus_pending_call_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_pending_call_unref-Ldbus_pending_call_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_pending_call_unref-Ldbus_pending_call_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_pending_call_unref() {
	__asm__(".symbol_resolver _dbus_pending_call_unref");
#if defined(__arm64__)
	return __elf_lazy_dbus_pending_call_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_pending_call_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_realloc = { 0, "dbus_realloc" };
extern void __elf_lazy_dbus_realloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_realloc\n___elf_lazy_dbus_realloc:\n\tadrp x16, ___elf_lazy_symbol_dbus_realloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_realloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_realloc = { 0, "dbus_realloc" };
__asm__(".text\n.align 2\n.globl _dbus_realloc\n_dbus_realloc:\n\tmflr r0\n\tbcl 20, 31, Ldbus_realloc$pb\nLdbus_realloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_realloc-Ldbus_realloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_realloc-Ldbus_realloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_realloc() {
	__asm__(".symbol_resolver _dbus_realloc");
#if defined(__arm64__)
	return __elf_lazy_dbus_realloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_realloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_allocate_data_slot = { 0, "dbus_server_allocate_data_slot" };
extern void __elf_lazy_dbus_server_allocate_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_allocate_data_slot\n___elf_lazy_dbus_server_allocate_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_allocate_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_allocate_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_allocate_data_slot = { 0, "dbus_server_allocate_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_server_allocate_data_slot\n_dbus_server_allocate_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_allocate_data_slot$pb\nLdbus_server_allocate_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_allocate_data_slot-Ldbus_server_allocate_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_allocate_data_slot-Ldbus_server_allocate_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_allocate_data_slot() {
	__asm__(".symbol_resolver _dbus_server_allocate_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_allocate_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_allocate_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_disconnect = { 0, "dbus_server_disconnect" };
extern void __elf_lazy_dbus_server_disconnect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_disconnect\n___elf_lazy_dbus_server_disconnect:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_disconnect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_disconnect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_disconnect = { 0, "dbus_server_disconnect" };
__asm__(".text\n.align 2\n.globl _dbus_server_disconnect\n_dbus_server_disconnect:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_disconnect$pb\nLdbus_server_disconnect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_disconnect-Ldbus_server_disconnect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_disconnect-Ldbus_server_disconnect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_disconnect() {
	__asm__(".symbol_resolver _dbus_server_disconnect");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_disconnect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_disconnect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_free_data_slot = { 0, "dbus_server_free_data_slot" };
extern void __elf_lazy_dbus_server_free_data_slot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_free_data_slot\n___elf_lazy_dbus_server_free_data_slot:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_free_data_slot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_free_data_slot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_free_data_slot = { 0, "dbus_server_free_data_slot" };
__asm__(".text\n.align 2\n.globl _dbus_server_free_data_slot\n_dbus_server_free_data_slot:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_free_data_slot$pb\nLdbus_server_free_data_slot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_free_data_slot-Ldbus_server_free_data_slot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_free_data_slot-Ldbus_server_free_data_slot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_free_data_slot() {
	__asm__(".symbol_resolver _dbus_server_free_data_slot");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_free_data_slot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_free_data_slot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_address = { 0, "dbus_server_get_address" };
extern void __elf_lazy_dbus_server_get_address(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_get_address\n___elf_lazy_dbus_server_get_address:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_get_address@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_get_address@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_address = { 0, "dbus_server_get_address" };
__asm__(".text\n.align 2\n.globl _dbus_server_get_address\n_dbus_server_get_address:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_get_address$pb\nLdbus_server_get_address$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_get_address-Ldbus_server_get_address$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_get_address-Ldbus_server_get_address$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_get_address() {
	__asm__(".symbol_resolver _dbus_server_get_address");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_get_address;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_get_address");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_data = { 0, "dbus_server_get_data" };
extern void __elf_lazy_dbus_server_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_get_data\n___elf_lazy_dbus_server_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_data = { 0, "dbus_server_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_server_get_data\n_dbus_server_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_get_data$pb\nLdbus_server_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_get_data-Ldbus_server_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_get_data-Ldbus_server_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_get_data() {
	__asm__(".symbol_resolver _dbus_server_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_id = { 0, "dbus_server_get_id" };
extern void __elf_lazy_dbus_server_get_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_get_id\n___elf_lazy_dbus_server_get_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_get_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_get_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_id = { 0, "dbus_server_get_id" };
__asm__(".text\n.align 2\n.globl _dbus_server_get_id\n_dbus_server_get_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_get_id$pb\nLdbus_server_get_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_get_id-Ldbus_server_get_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_get_id-Ldbus_server_get_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_get_id() {
	__asm__(".symbol_resolver _dbus_server_get_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_get_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_get_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_is_connected = { 0, "dbus_server_get_is_connected" };
extern void __elf_lazy_dbus_server_get_is_connected(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_get_is_connected\n___elf_lazy_dbus_server_get_is_connected:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_get_is_connected@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_get_is_connected@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_get_is_connected = { 0, "dbus_server_get_is_connected" };
__asm__(".text\n.align 2\n.globl _dbus_server_get_is_connected\n_dbus_server_get_is_connected:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_get_is_connected$pb\nLdbus_server_get_is_connected$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_get_is_connected-Ldbus_server_get_is_connected$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_get_is_connected-Ldbus_server_get_is_connected$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_get_is_connected() {
	__asm__(".symbol_resolver _dbus_server_get_is_connected");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_get_is_connected;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_get_is_connected");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_listen = { 0, "dbus_server_listen" };
extern void __elf_lazy_dbus_server_listen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_listen\n___elf_lazy_dbus_server_listen:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_listen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_listen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_listen = { 0, "dbus_server_listen" };
__asm__(".text\n.align 2\n.globl _dbus_server_listen\n_dbus_server_listen:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_listen$pb\nLdbus_server_listen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_listen-Ldbus_server_listen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_listen-Ldbus_server_listen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_listen() {
	__asm__(".symbol_resolver _dbus_server_listen");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_listen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_listen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_ref = { 0, "dbus_server_ref" };
extern void __elf_lazy_dbus_server_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_ref\n___elf_lazy_dbus_server_ref:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_ref = { 0, "dbus_server_ref" };
__asm__(".text\n.align 2\n.globl _dbus_server_ref\n_dbus_server_ref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_ref$pb\nLdbus_server_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_ref-Ldbus_server_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_ref-Ldbus_server_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_ref() {
	__asm__(".symbol_resolver _dbus_server_ref");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_auth_mechanisms = { 0, "dbus_server_set_auth_mechanisms" };
extern void __elf_lazy_dbus_server_set_auth_mechanisms(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_set_auth_mechanisms\n___elf_lazy_dbus_server_set_auth_mechanisms:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_set_auth_mechanisms@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_set_auth_mechanisms@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_auth_mechanisms = { 0, "dbus_server_set_auth_mechanisms" };
__asm__(".text\n.align 2\n.globl _dbus_server_set_auth_mechanisms\n_dbus_server_set_auth_mechanisms:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_set_auth_mechanisms$pb\nLdbus_server_set_auth_mechanisms$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_set_auth_mechanisms-Ldbus_server_set_auth_mechanisms$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_set_auth_mechanisms-Ldbus_server_set_auth_mechanisms$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_set_auth_mechanisms() {
	__asm__(".symbol_resolver _dbus_server_set_auth_mechanisms");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_set_auth_mechanisms;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_set_auth_mechanisms");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_data = { 0, "dbus_server_set_data" };
extern void __elf_lazy_dbus_server_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_set_data\n___elf_lazy_dbus_server_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_data = { 0, "dbus_server_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_server_set_data\n_dbus_server_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_set_data$pb\nLdbus_server_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_set_data-Ldbus_server_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_set_data-Ldbus_server_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_set_data() {
	__asm__(".symbol_resolver _dbus_server_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_set_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_new_connection_function = { 0, "dbus_server_set_new_connection_function" };
extern void __elf_lazy_dbus_server_set_new_connection_function(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_set_new_connection_function\n___elf_lazy_dbus_server_set_new_connection_function:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_set_new_connection_function@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_set_new_connection_function@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_new_connection_function = { 0, "dbus_server_set_new_connection_function" };
__asm__(".text\n.align 2\n.globl _dbus_server_set_new_connection_function\n_dbus_server_set_new_connection_function:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_set_new_connection_function$pb\nLdbus_server_set_new_connection_function$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_set_new_connection_function-Ldbus_server_set_new_connection_function$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_set_new_connection_function-Ldbus_server_set_new_connection_function$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_set_new_connection_function() {
	__asm__(".symbol_resolver _dbus_server_set_new_connection_function");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_set_new_connection_function;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_set_new_connection_function");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_timeout_functions = { 0, "dbus_server_set_timeout_functions" };
extern void __elf_lazy_dbus_server_set_timeout_functions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_set_timeout_functions\n___elf_lazy_dbus_server_set_timeout_functions:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_set_timeout_functions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_set_timeout_functions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_timeout_functions = { 0, "dbus_server_set_timeout_functions" };
__asm__(".text\n.align 2\n.globl _dbus_server_set_timeout_functions\n_dbus_server_set_timeout_functions:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_set_timeout_functions$pb\nLdbus_server_set_timeout_functions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_set_timeout_functions-Ldbus_server_set_timeout_functions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_set_timeout_functions-Ldbus_server_set_timeout_functions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_set_timeout_functions() {
	__asm__(".symbol_resolver _dbus_server_set_timeout_functions");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_set_timeout_functions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_set_timeout_functions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_watch_functions = { 0, "dbus_server_set_watch_functions" };
extern void __elf_lazy_dbus_server_set_watch_functions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_set_watch_functions\n___elf_lazy_dbus_server_set_watch_functions:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_set_watch_functions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_set_watch_functions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_set_watch_functions = { 0, "dbus_server_set_watch_functions" };
__asm__(".text\n.align 2\n.globl _dbus_server_set_watch_functions\n_dbus_server_set_watch_functions:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_set_watch_functions$pb\nLdbus_server_set_watch_functions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_set_watch_functions-Ldbus_server_set_watch_functions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_set_watch_functions-Ldbus_server_set_watch_functions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_set_watch_functions() {
	__asm__(".symbol_resolver _dbus_server_set_watch_functions");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_set_watch_functions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_set_watch_functions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_unref = { 0, "dbus_server_unref" };
extern void __elf_lazy_dbus_server_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_server_unref\n___elf_lazy_dbus_server_unref:\n\tadrp x16, ___elf_lazy_symbol_dbus_server_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_server_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_server_unref = { 0, "dbus_server_unref" };
__asm__(".text\n.align 2\n.globl _dbus_server_unref\n_dbus_server_unref:\n\tmflr r0\n\tbcl 20, 31, Ldbus_server_unref$pb\nLdbus_server_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_server_unref-Ldbus_server_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_server_unref-Ldbus_server_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_server_unref() {
	__asm__(".symbol_resolver _dbus_server_unref");
#if defined(__arm64__)
	return __elf_lazy_dbus_server_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_server_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error = { 0, "dbus_set_error" };
extern void __elf_lazy_dbus_set_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_set_error\n___elf_lazy_dbus_set_error:\n\tadrp x16, ___elf_lazy_symbol_dbus_set_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_set_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error = { 0, "dbus_set_error" };
__asm__(".text\n.align 2\n.globl _dbus_set_error\n_dbus_set_error:\n\tmflr r0\n\tbcl 20, 31, Ldbus_set_error$pb\nLdbus_set_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_set_error-Ldbus_set_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_set_error-Ldbus_set_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_set_error() {
	__asm__(".symbol_resolver _dbus_set_error");
#if defined(__arm64__)
	return __elf_lazy_dbus_set_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_set_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error_const = { 0, "dbus_set_error_const" };
extern void __elf_lazy_dbus_set_error_const(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_set_error_const\n___elf_lazy_dbus_set_error_const:\n\tadrp x16, ___elf_lazy_symbol_dbus_set_error_const@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_set_error_const@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error_const = { 0, "dbus_set_error_const" };
__asm__(".text\n.align 2\n.globl _dbus_set_error_const\n_dbus_set_error_const:\n\tmflr r0\n\tbcl 20, 31, Ldbus_set_error_const$pb\nLdbus_set_error_const$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_set_error_const-Ldbus_set_error_const$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_set_error_const-Ldbus_set_error_const$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_set_error_const() {
	__asm__(".symbol_resolver _dbus_set_error_const");
#if defined(__arm64__)
	return __elf_lazy_dbus_set_error_const;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_set_error_const");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error_from_message = { 0, "dbus_set_error_from_message" };
extern void __elf_lazy_dbus_set_error_from_message(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_set_error_from_message\n___elf_lazy_dbus_set_error_from_message:\n\tadrp x16, ___elf_lazy_symbol_dbus_set_error_from_message@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_set_error_from_message@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_set_error_from_message = { 0, "dbus_set_error_from_message" };
__asm__(".text\n.align 2\n.globl _dbus_set_error_from_message\n_dbus_set_error_from_message:\n\tmflr r0\n\tbcl 20, 31, Ldbus_set_error_from_message$pb\nLdbus_set_error_from_message$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_set_error_from_message-Ldbus_set_error_from_message$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_set_error_from_message-Ldbus_set_error_from_message$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_set_error_from_message() {
	__asm__(".symbol_resolver _dbus_set_error_from_message");
#if defined(__arm64__)
	return __elf_lazy_dbus_set_error_from_message;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_set_error_from_message");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_setenv = { 0, "dbus_setenv" };
extern void __elf_lazy_dbus_setenv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_setenv\n___elf_lazy_dbus_setenv:\n\tadrp x16, ___elf_lazy_symbol_dbus_setenv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_setenv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_setenv = { 0, "dbus_setenv" };
__asm__(".text\n.align 2\n.globl _dbus_setenv\n_dbus_setenv:\n\tmflr r0\n\tbcl 20, 31, Ldbus_setenv$pb\nLdbus_setenv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_setenv-Ldbus_setenv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_setenv-Ldbus_setenv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_setenv() {
	__asm__(".symbol_resolver _dbus_setenv");
#if defined(__arm64__)
	return __elf_lazy_dbus_setenv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_setenv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_shutdown = { 0, "dbus_shutdown" };
extern void __elf_lazy_dbus_shutdown(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_shutdown\n___elf_lazy_dbus_shutdown:\n\tadrp x16, ___elf_lazy_symbol_dbus_shutdown@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_shutdown@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_shutdown = { 0, "dbus_shutdown" };
__asm__(".text\n.align 2\n.globl _dbus_shutdown\n_dbus_shutdown:\n\tmflr r0\n\tbcl 20, 31, Ldbus_shutdown$pb\nLdbus_shutdown$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_shutdown-Ldbus_shutdown$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_shutdown-Ldbus_shutdown$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_shutdown() {
	__asm__(".symbol_resolver _dbus_shutdown");
#if defined(__arm64__)
	return __elf_lazy_dbus_shutdown;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_shutdown");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_current_type = { 0, "dbus_signature_iter_get_current_type" };
extern void __elf_lazy_dbus_signature_iter_get_current_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_get_current_type\n___elf_lazy_dbus_signature_iter_get_current_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_get_current_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_get_current_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_current_type = { 0, "dbus_signature_iter_get_current_type" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_get_current_type\n_dbus_signature_iter_get_current_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_get_current_type$pb\nLdbus_signature_iter_get_current_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_get_current_type-Ldbus_signature_iter_get_current_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_get_current_type-Ldbus_signature_iter_get_current_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_get_current_type() {
	__asm__(".symbol_resolver _dbus_signature_iter_get_current_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_get_current_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_get_current_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_element_type = { 0, "dbus_signature_iter_get_element_type" };
extern void __elf_lazy_dbus_signature_iter_get_element_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_get_element_type\n___elf_lazy_dbus_signature_iter_get_element_type:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_get_element_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_get_element_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_element_type = { 0, "dbus_signature_iter_get_element_type" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_get_element_type\n_dbus_signature_iter_get_element_type:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_get_element_type$pb\nLdbus_signature_iter_get_element_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_get_element_type-Ldbus_signature_iter_get_element_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_get_element_type-Ldbus_signature_iter_get_element_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_get_element_type() {
	__asm__(".symbol_resolver _dbus_signature_iter_get_element_type");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_get_element_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_get_element_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_signature = { 0, "dbus_signature_iter_get_signature" };
extern void __elf_lazy_dbus_signature_iter_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_get_signature\n___elf_lazy_dbus_signature_iter_get_signature:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_get_signature = { 0, "dbus_signature_iter_get_signature" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_get_signature\n_dbus_signature_iter_get_signature:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_get_signature$pb\nLdbus_signature_iter_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_get_signature-Ldbus_signature_iter_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_get_signature-Ldbus_signature_iter_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_get_signature() {
	__asm__(".symbol_resolver _dbus_signature_iter_get_signature");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_init = { 0, "dbus_signature_iter_init" };
extern void __elf_lazy_dbus_signature_iter_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_init\n___elf_lazy_dbus_signature_iter_init:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_init = { 0, "dbus_signature_iter_init" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_init\n_dbus_signature_iter_init:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_init$pb\nLdbus_signature_iter_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_init-Ldbus_signature_iter_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_init-Ldbus_signature_iter_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_init() {
	__asm__(".symbol_resolver _dbus_signature_iter_init");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_next = { 0, "dbus_signature_iter_next" };
extern void __elf_lazy_dbus_signature_iter_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_next\n___elf_lazy_dbus_signature_iter_next:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_next = { 0, "dbus_signature_iter_next" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_next\n_dbus_signature_iter_next:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_next$pb\nLdbus_signature_iter_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_next-Ldbus_signature_iter_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_next-Ldbus_signature_iter_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_next() {
	__asm__(".symbol_resolver _dbus_signature_iter_next");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_recurse = { 0, "dbus_signature_iter_recurse" };
extern void __elf_lazy_dbus_signature_iter_recurse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_iter_recurse\n___elf_lazy_dbus_signature_iter_recurse:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_iter_recurse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_iter_recurse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_iter_recurse = { 0, "dbus_signature_iter_recurse" };
__asm__(".text\n.align 2\n.globl _dbus_signature_iter_recurse\n_dbus_signature_iter_recurse:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_iter_recurse$pb\nLdbus_signature_iter_recurse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_iter_recurse-Ldbus_signature_iter_recurse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_iter_recurse-Ldbus_signature_iter_recurse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_iter_recurse() {
	__asm__(".symbol_resolver _dbus_signature_iter_recurse");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_iter_recurse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_iter_recurse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_validate = { 0, "dbus_signature_validate" };
extern void __elf_lazy_dbus_signature_validate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_validate\n___elf_lazy_dbus_signature_validate:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_validate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_validate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_validate = { 0, "dbus_signature_validate" };
__asm__(".text\n.align 2\n.globl _dbus_signature_validate\n_dbus_signature_validate:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_validate$pb\nLdbus_signature_validate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_validate-Ldbus_signature_validate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_validate-Ldbus_signature_validate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_validate() {
	__asm__(".symbol_resolver _dbus_signature_validate");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_validate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_validate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_validate_single = { 0, "dbus_signature_validate_single" };
extern void __elf_lazy_dbus_signature_validate_single(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_signature_validate_single\n___elf_lazy_dbus_signature_validate_single:\n\tadrp x16, ___elf_lazy_symbol_dbus_signature_validate_single@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_signature_validate_single@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_signature_validate_single = { 0, "dbus_signature_validate_single" };
__asm__(".text\n.align 2\n.globl _dbus_signature_validate_single\n_dbus_signature_validate_single:\n\tmflr r0\n\tbcl 20, 31, Ldbus_signature_validate_single$pb\nLdbus_signature_validate_single$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_signature_validate_single-Ldbus_signature_validate_single$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_signature_validate_single-Ldbus_signature_validate_single$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_signature_validate_single() {
	__asm__(".symbol_resolver _dbus_signature_validate_single");
#if defined(__arm64__)
	return __elf_lazy_dbus_signature_validate_single;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_signature_validate_single");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_threads_init = { 0, "dbus_threads_init" };
extern void __elf_lazy_dbus_threads_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_threads_init\n___elf_lazy_dbus_threads_init:\n\tadrp x16, ___elf_lazy_symbol_dbus_threads_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_threads_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_threads_init = { 0, "dbus_threads_init" };
__asm__(".text\n.align 2\n.globl _dbus_threads_init\n_dbus_threads_init:\n\tmflr r0\n\tbcl 20, 31, Ldbus_threads_init$pb\nLdbus_threads_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_threads_init-Ldbus_threads_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_threads_init-Ldbus_threads_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_threads_init() {
	__asm__(".symbol_resolver _dbus_threads_init");
#if defined(__arm64__)
	return __elf_lazy_dbus_threads_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_threads_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_threads_init_default = { 0, "dbus_threads_init_default" };
extern void __elf_lazy_dbus_threads_init_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_threads_init_default\n___elf_lazy_dbus_threads_init_default:\n\tadrp x16, ___elf_lazy_symbol_dbus_threads_init_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_threads_init_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_threads_init_default = { 0, "dbus_threads_init_default" };
__asm__(".text\n.align 2\n.globl _dbus_threads_init_default\n_dbus_threads_init_default:\n\tmflr r0\n\tbcl 20, 31, Ldbus_threads_init_default$pb\nLdbus_threads_init_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_threads_init_default-Ldbus_threads_init_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_threads_init_default-Ldbus_threads_init_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_threads_init_default() {
	__asm__(".symbol_resolver _dbus_threads_init_default");
#if defined(__arm64__)
	return __elf_lazy_dbus_threads_init_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_threads_init_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_data = { 0, "dbus_timeout_get_data" };
extern void __elf_lazy_dbus_timeout_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_timeout_get_data\n___elf_lazy_dbus_timeout_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_timeout_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_timeout_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_data = { 0, "dbus_timeout_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_timeout_get_data\n_dbus_timeout_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_timeout_get_data$pb\nLdbus_timeout_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_timeout_get_data-Ldbus_timeout_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_timeout_get_data-Ldbus_timeout_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_timeout_get_data() {
	__asm__(".symbol_resolver _dbus_timeout_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_timeout_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_timeout_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_enabled = { 0, "dbus_timeout_get_enabled" };
extern void __elf_lazy_dbus_timeout_get_enabled(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_timeout_get_enabled\n___elf_lazy_dbus_timeout_get_enabled:\n\tadrp x16, ___elf_lazy_symbol_dbus_timeout_get_enabled@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_timeout_get_enabled@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_enabled = { 0, "dbus_timeout_get_enabled" };
__asm__(".text\n.align 2\n.globl _dbus_timeout_get_enabled\n_dbus_timeout_get_enabled:\n\tmflr r0\n\tbcl 20, 31, Ldbus_timeout_get_enabled$pb\nLdbus_timeout_get_enabled$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_timeout_get_enabled-Ldbus_timeout_get_enabled$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_timeout_get_enabled-Ldbus_timeout_get_enabled$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_timeout_get_enabled() {
	__asm__(".symbol_resolver _dbus_timeout_get_enabled");
#if defined(__arm64__)
	return __elf_lazy_dbus_timeout_get_enabled;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_timeout_get_enabled");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_interval = { 0, "dbus_timeout_get_interval" };
extern void __elf_lazy_dbus_timeout_get_interval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_timeout_get_interval\n___elf_lazy_dbus_timeout_get_interval:\n\tadrp x16, ___elf_lazy_symbol_dbus_timeout_get_interval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_timeout_get_interval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_get_interval = { 0, "dbus_timeout_get_interval" };
__asm__(".text\n.align 2\n.globl _dbus_timeout_get_interval\n_dbus_timeout_get_interval:\n\tmflr r0\n\tbcl 20, 31, Ldbus_timeout_get_interval$pb\nLdbus_timeout_get_interval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_timeout_get_interval-Ldbus_timeout_get_interval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_timeout_get_interval-Ldbus_timeout_get_interval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_timeout_get_interval() {
	__asm__(".symbol_resolver _dbus_timeout_get_interval");
#if defined(__arm64__)
	return __elf_lazy_dbus_timeout_get_interval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_timeout_get_interval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_handle = { 0, "dbus_timeout_handle" };
extern void __elf_lazy_dbus_timeout_handle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_timeout_handle\n___elf_lazy_dbus_timeout_handle:\n\tadrp x16, ___elf_lazy_symbol_dbus_timeout_handle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_timeout_handle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_handle = { 0, "dbus_timeout_handle" };
__asm__(".text\n.align 2\n.globl _dbus_timeout_handle\n_dbus_timeout_handle:\n\tmflr r0\n\tbcl 20, 31, Ldbus_timeout_handle$pb\nLdbus_timeout_handle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_timeout_handle-Ldbus_timeout_handle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_timeout_handle-Ldbus_timeout_handle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_timeout_handle() {
	__asm__(".symbol_resolver _dbus_timeout_handle");
#if defined(__arm64__)
	return __elf_lazy_dbus_timeout_handle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_timeout_handle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_set_data = { 0, "dbus_timeout_set_data" };
extern void __elf_lazy_dbus_timeout_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_timeout_set_data\n___elf_lazy_dbus_timeout_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_timeout_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_timeout_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_timeout_set_data = { 0, "dbus_timeout_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_timeout_set_data\n_dbus_timeout_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_timeout_set_data$pb\nLdbus_timeout_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_timeout_set_data-Ldbus_timeout_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_timeout_set_data-Ldbus_timeout_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_timeout_set_data() {
	__asm__(".symbol_resolver _dbus_timeout_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_timeout_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_timeout_set_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_try_get_local_machine_id = { 0, "dbus_try_get_local_machine_id" };
extern void __elf_lazy_dbus_try_get_local_machine_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_try_get_local_machine_id\n___elf_lazy_dbus_try_get_local_machine_id:\n\tadrp x16, ___elf_lazy_symbol_dbus_try_get_local_machine_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_try_get_local_machine_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_try_get_local_machine_id = { 0, "dbus_try_get_local_machine_id" };
__asm__(".text\n.align 2\n.globl _dbus_try_get_local_machine_id\n_dbus_try_get_local_machine_id:\n\tmflr r0\n\tbcl 20, 31, Ldbus_try_get_local_machine_id$pb\nLdbus_try_get_local_machine_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_try_get_local_machine_id-Ldbus_try_get_local_machine_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_try_get_local_machine_id-Ldbus_try_get_local_machine_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_try_get_local_machine_id() {
	__asm__(".symbol_resolver _dbus_try_get_local_machine_id");
#if defined(__arm64__)
	return __elf_lazy_dbus_try_get_local_machine_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_try_get_local_machine_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_basic = { 0, "dbus_type_is_basic" };
extern void __elf_lazy_dbus_type_is_basic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_type_is_basic\n___elf_lazy_dbus_type_is_basic:\n\tadrp x16, ___elf_lazy_symbol_dbus_type_is_basic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_type_is_basic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_basic = { 0, "dbus_type_is_basic" };
__asm__(".text\n.align 2\n.globl _dbus_type_is_basic\n_dbus_type_is_basic:\n\tmflr r0\n\tbcl 20, 31, Ldbus_type_is_basic$pb\nLdbus_type_is_basic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_type_is_basic-Ldbus_type_is_basic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_type_is_basic-Ldbus_type_is_basic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_type_is_basic() {
	__asm__(".symbol_resolver _dbus_type_is_basic");
#if defined(__arm64__)
	return __elf_lazy_dbus_type_is_basic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_type_is_basic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_container = { 0, "dbus_type_is_container" };
extern void __elf_lazy_dbus_type_is_container(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_type_is_container\n___elf_lazy_dbus_type_is_container:\n\tadrp x16, ___elf_lazy_symbol_dbus_type_is_container@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_type_is_container@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_container = { 0, "dbus_type_is_container" };
__asm__(".text\n.align 2\n.globl _dbus_type_is_container\n_dbus_type_is_container:\n\tmflr r0\n\tbcl 20, 31, Ldbus_type_is_container$pb\nLdbus_type_is_container$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_type_is_container-Ldbus_type_is_container$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_type_is_container-Ldbus_type_is_container$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_type_is_container() {
	__asm__(".symbol_resolver _dbus_type_is_container");
#if defined(__arm64__)
	return __elf_lazy_dbus_type_is_container;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_type_is_container");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_fixed = { 0, "dbus_type_is_fixed" };
extern void __elf_lazy_dbus_type_is_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_type_is_fixed\n___elf_lazy_dbus_type_is_fixed:\n\tadrp x16, ___elf_lazy_symbol_dbus_type_is_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_type_is_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_fixed = { 0, "dbus_type_is_fixed" };
__asm__(".text\n.align 2\n.globl _dbus_type_is_fixed\n_dbus_type_is_fixed:\n\tmflr r0\n\tbcl 20, 31, Ldbus_type_is_fixed$pb\nLdbus_type_is_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_type_is_fixed-Ldbus_type_is_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_type_is_fixed-Ldbus_type_is_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_type_is_fixed() {
	__asm__(".symbol_resolver _dbus_type_is_fixed");
#if defined(__arm64__)
	return __elf_lazy_dbus_type_is_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_type_is_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_valid = { 0, "dbus_type_is_valid" };
extern void __elf_lazy_dbus_type_is_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_type_is_valid\n___elf_lazy_dbus_type_is_valid:\n\tadrp x16, ___elf_lazy_symbol_dbus_type_is_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_type_is_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_type_is_valid = { 0, "dbus_type_is_valid" };
__asm__(".text\n.align 2\n.globl _dbus_type_is_valid\n_dbus_type_is_valid:\n\tmflr r0\n\tbcl 20, 31, Ldbus_type_is_valid$pb\nLdbus_type_is_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_type_is_valid-Ldbus_type_is_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_type_is_valid-Ldbus_type_is_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_type_is_valid() {
	__asm__(".symbol_resolver _dbus_type_is_valid");
#if defined(__arm64__)
	return __elf_lazy_dbus_type_is_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_type_is_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_bus_name = { 0, "dbus_validate_bus_name" };
extern void __elf_lazy_dbus_validate_bus_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_bus_name\n___elf_lazy_dbus_validate_bus_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_bus_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_bus_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_bus_name = { 0, "dbus_validate_bus_name" };
__asm__(".text\n.align 2\n.globl _dbus_validate_bus_name\n_dbus_validate_bus_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_bus_name$pb\nLdbus_validate_bus_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_bus_name-Ldbus_validate_bus_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_bus_name-Ldbus_validate_bus_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_bus_name() {
	__asm__(".symbol_resolver _dbus_validate_bus_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_bus_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_bus_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_error_name = { 0, "dbus_validate_error_name" };
extern void __elf_lazy_dbus_validate_error_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_error_name\n___elf_lazy_dbus_validate_error_name:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_error_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_error_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_error_name = { 0, "dbus_validate_error_name" };
__asm__(".text\n.align 2\n.globl _dbus_validate_error_name\n_dbus_validate_error_name:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_error_name$pb\nLdbus_validate_error_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_error_name-Ldbus_validate_error_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_error_name-Ldbus_validate_error_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_error_name() {
	__asm__(".symbol_resolver _dbus_validate_error_name");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_error_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_error_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_interface = { 0, "dbus_validate_interface" };
extern void __elf_lazy_dbus_validate_interface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_interface\n___elf_lazy_dbus_validate_interface:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_interface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_interface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_interface = { 0, "dbus_validate_interface" };
__asm__(".text\n.align 2\n.globl _dbus_validate_interface\n_dbus_validate_interface:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_interface$pb\nLdbus_validate_interface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_interface-Ldbus_validate_interface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_interface-Ldbus_validate_interface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_interface() {
	__asm__(".symbol_resolver _dbus_validate_interface");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_interface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_interface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_member = { 0, "dbus_validate_member" };
extern void __elf_lazy_dbus_validate_member(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_member\n___elf_lazy_dbus_validate_member:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_member@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_member@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_member = { 0, "dbus_validate_member" };
__asm__(".text\n.align 2\n.globl _dbus_validate_member\n_dbus_validate_member:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_member$pb\nLdbus_validate_member$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_member-Ldbus_validate_member$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_member-Ldbus_validate_member$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_member() {
	__asm__(".symbol_resolver _dbus_validate_member");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_member;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_member");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_path = { 0, "dbus_validate_path" };
extern void __elf_lazy_dbus_validate_path(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_path\n___elf_lazy_dbus_validate_path:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_path@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_path@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_path = { 0, "dbus_validate_path" };
__asm__(".text\n.align 2\n.globl _dbus_validate_path\n_dbus_validate_path:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_path$pb\nLdbus_validate_path$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_path-Ldbus_validate_path$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_path-Ldbus_validate_path$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_path() {
	__asm__(".symbol_resolver _dbus_validate_path");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_path;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_path");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_utf8 = { 0, "dbus_validate_utf8" };
extern void __elf_lazy_dbus_validate_utf8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_validate_utf8\n___elf_lazy_dbus_validate_utf8:\n\tadrp x16, ___elf_lazy_symbol_dbus_validate_utf8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_validate_utf8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_validate_utf8 = { 0, "dbus_validate_utf8" };
__asm__(".text\n.align 2\n.globl _dbus_validate_utf8\n_dbus_validate_utf8:\n\tmflr r0\n\tbcl 20, 31, Ldbus_validate_utf8$pb\nLdbus_validate_utf8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_validate_utf8-Ldbus_validate_utf8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_validate_utf8-Ldbus_validate_utf8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_validate_utf8() {
	__asm__(".symbol_resolver _dbus_validate_utf8");
#if defined(__arm64__)
	return __elf_lazy_dbus_validate_utf8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_validate_utf8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_data = { 0, "dbus_watch_get_data" };
extern void __elf_lazy_dbus_watch_get_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_data\n___elf_lazy_dbus_watch_get_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_data = { 0, "dbus_watch_get_data" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_data\n_dbus_watch_get_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_data$pb\nLdbus_watch_get_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_data-Ldbus_watch_get_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_data-Ldbus_watch_get_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_data() {
	__asm__(".symbol_resolver _dbus_watch_get_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_enabled = { 0, "dbus_watch_get_enabled" };
extern void __elf_lazy_dbus_watch_get_enabled(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_enabled\n___elf_lazy_dbus_watch_get_enabled:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_enabled@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_enabled@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_enabled = { 0, "dbus_watch_get_enabled" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_enabled\n_dbus_watch_get_enabled:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_enabled$pb\nLdbus_watch_get_enabled$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_enabled-Ldbus_watch_get_enabled$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_enabled-Ldbus_watch_get_enabled$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_enabled() {
	__asm__(".symbol_resolver _dbus_watch_get_enabled");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_enabled;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_enabled");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_fd = { 0, "dbus_watch_get_fd" };
extern void __elf_lazy_dbus_watch_get_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_fd\n___elf_lazy_dbus_watch_get_fd:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_fd = { 0, "dbus_watch_get_fd" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_fd\n_dbus_watch_get_fd:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_fd$pb\nLdbus_watch_get_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_fd-Ldbus_watch_get_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_fd-Ldbus_watch_get_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_fd() {
	__asm__(".symbol_resolver _dbus_watch_get_fd");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_flags = { 0, "dbus_watch_get_flags" };
extern void __elf_lazy_dbus_watch_get_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_flags\n___elf_lazy_dbus_watch_get_flags:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_flags = { 0, "dbus_watch_get_flags" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_flags\n_dbus_watch_get_flags:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_flags$pb\nLdbus_watch_get_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_flags-Ldbus_watch_get_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_flags-Ldbus_watch_get_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_flags() {
	__asm__(".symbol_resolver _dbus_watch_get_flags");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_socket = { 0, "dbus_watch_get_socket" };
extern void __elf_lazy_dbus_watch_get_socket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_socket\n___elf_lazy_dbus_watch_get_socket:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_socket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_socket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_socket = { 0, "dbus_watch_get_socket" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_socket\n_dbus_watch_get_socket:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_socket$pb\nLdbus_watch_get_socket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_socket-Ldbus_watch_get_socket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_socket-Ldbus_watch_get_socket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_socket() {
	__asm__(".symbol_resolver _dbus_watch_get_socket");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_socket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_socket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_unix_fd = { 0, "dbus_watch_get_unix_fd" };
extern void __elf_lazy_dbus_watch_get_unix_fd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_get_unix_fd\n___elf_lazy_dbus_watch_get_unix_fd:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_get_unix_fd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_get_unix_fd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_get_unix_fd = { 0, "dbus_watch_get_unix_fd" };
__asm__(".text\n.align 2\n.globl _dbus_watch_get_unix_fd\n_dbus_watch_get_unix_fd:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_get_unix_fd$pb\nLdbus_watch_get_unix_fd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_get_unix_fd-Ldbus_watch_get_unix_fd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_get_unix_fd-Ldbus_watch_get_unix_fd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_get_unix_fd() {
	__asm__(".symbol_resolver _dbus_watch_get_unix_fd");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_get_unix_fd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_get_unix_fd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_handle = { 0, "dbus_watch_handle" };
extern void __elf_lazy_dbus_watch_handle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_handle\n___elf_lazy_dbus_watch_handle:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_handle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_handle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_handle = { 0, "dbus_watch_handle" };
__asm__(".text\n.align 2\n.globl _dbus_watch_handle\n_dbus_watch_handle:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_handle$pb\nLdbus_watch_handle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_handle-Ldbus_watch_handle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_handle-Ldbus_watch_handle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_handle() {
	__asm__(".symbol_resolver _dbus_watch_handle");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_handle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_handle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_set_data = { 0, "dbus_watch_set_data" };
extern void __elf_lazy_dbus_watch_set_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_dbus_watch_set_data\n___elf_lazy_dbus_watch_set_data:\n\tadrp x16, ___elf_lazy_symbol_dbus_watch_set_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_dbus_watch_set_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_dbus_watch_set_data = { 0, "dbus_watch_set_data" };
__asm__(".text\n.align 2\n.globl _dbus_watch_set_data\n_dbus_watch_set_data:\n\tmflr r0\n\tbcl 20, 31, Ldbus_watch_set_data$pb\nLdbus_watch_set_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_dbus_watch_set_data-Ldbus_watch_set_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_dbus_watch_set_data-Ldbus_watch_set_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* dbus_watch_set_data() {
	__asm__(".symbol_resolver _dbus_watch_set_data");
#if defined(__arm64__)
	return __elf_lazy_dbus_watch_set_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "dbus_watch_set_data");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libdbus-1.so.3\"");
void* __elf_get__dbus_no_memory_message(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_dbus_no_memory_message");
}

