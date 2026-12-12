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

__attribute__((visibility("default"))) int darling_avformat_available(void) {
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
struct lazy_symbol __elf_lazy_symbol_av_add_index_entry = { 0, "av_add_index_entry" };
extern void __elf_lazy_av_add_index_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_add_index_entry\n___elf_lazy_av_add_index_entry:\n\tadrp x16, ___elf_lazy_symbol_av_add_index_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_add_index_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_index_entry = { 0, "av_add_index_entry" };
__asm__(".text\n.align 2\n.globl _av_add_index_entry\n_av_add_index_entry:\n\tmflr r0\n\tbcl 20, 31, Lav_add_index_entry$pb\nLav_add_index_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_add_index_entry-Lav_add_index_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_add_index_entry-Lav_add_index_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_add_index_entry() {
	__asm__(".symbol_resolver _av_add_index_entry");
#if defined(__arm64__)
	return __elf_lazy_av_add_index_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_add_index_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_append_packet = { 0, "av_append_packet" };
extern void __elf_lazy_av_append_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_append_packet\n___elf_lazy_av_append_packet:\n\tadrp x16, ___elf_lazy_symbol_av_append_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_append_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_append_packet = { 0, "av_append_packet" };
__asm__(".text\n.align 2\n.globl _av_append_packet\n_av_append_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_append_packet$pb\nLav_append_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_append_packet-Lav_append_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_append_packet-Lav_append_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_append_packet() {
	__asm__(".symbol_resolver _av_append_packet");
#if defined(__arm64__)
	return __elf_lazy_av_append_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_append_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_id = { 0, "av_codec_get_id" };
extern void __elf_lazy_av_codec_get_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_get_id\n___elf_lazy_av_codec_get_id:\n\tadrp x16, ___elf_lazy_symbol_av_codec_get_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_get_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_id = { 0, "av_codec_get_id" };
__asm__(".text\n.align 2\n.globl _av_codec_get_id\n_av_codec_get_id:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_get_id$pb\nLav_codec_get_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_get_id-Lav_codec_get_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_get_id-Lav_codec_get_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_get_id() {
	__asm__(".symbol_resolver _av_codec_get_id");
#if defined(__arm64__)
	return __elf_lazy_av_codec_get_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_get_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_tag = { 0, "av_codec_get_tag" };
extern void __elf_lazy_av_codec_get_tag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_get_tag\n___elf_lazy_av_codec_get_tag:\n\tadrp x16, ___elf_lazy_symbol_av_codec_get_tag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_get_tag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_tag = { 0, "av_codec_get_tag" };
__asm__(".text\n.align 2\n.globl _av_codec_get_tag\n_av_codec_get_tag:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_get_tag$pb\nLav_codec_get_tag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_get_tag-Lav_codec_get_tag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_get_tag-Lav_codec_get_tag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_get_tag() {
	__asm__(".symbol_resolver _av_codec_get_tag");
#if defined(__arm64__)
	return __elf_lazy_av_codec_get_tag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_get_tag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_tag2 = { 0, "av_codec_get_tag2" };
extern void __elf_lazy_av_codec_get_tag2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_get_tag2\n___elf_lazy_av_codec_get_tag2:\n\tadrp x16, ___elf_lazy_symbol_av_codec_get_tag2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_get_tag2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_get_tag2 = { 0, "av_codec_get_tag2" };
__asm__(".text\n.align 2\n.globl _av_codec_get_tag2\n_av_codec_get_tag2:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_get_tag2$pb\nLav_codec_get_tag2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_get_tag2-Lav_codec_get_tag2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_get_tag2-Lav_codec_get_tag2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_get_tag2() {
	__asm__(".symbol_resolver _av_codec_get_tag2");
#if defined(__arm64__)
	return __elf_lazy_av_codec_get_tag2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_get_tag2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_demuxer_iterate = { 0, "av_demuxer_iterate" };
extern void __elf_lazy_av_demuxer_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_demuxer_iterate\n___elf_lazy_av_demuxer_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_demuxer_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_demuxer_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_demuxer_iterate = { 0, "av_demuxer_iterate" };
__asm__(".text\n.align 2\n.globl _av_demuxer_iterate\n_av_demuxer_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_demuxer_iterate$pb\nLav_demuxer_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_demuxer_iterate-Lav_demuxer_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_demuxer_iterate-Lav_demuxer_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_demuxer_iterate() {
	__asm__(".symbol_resolver _av_demuxer_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_demuxer_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_demuxer_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_disposition_from_string = { 0, "av_disposition_from_string" };
extern void __elf_lazy_av_disposition_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_disposition_from_string\n___elf_lazy_av_disposition_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_disposition_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_disposition_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_disposition_from_string = { 0, "av_disposition_from_string" };
__asm__(".text\n.align 2\n.globl _av_disposition_from_string\n_av_disposition_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_disposition_from_string$pb\nLav_disposition_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_disposition_from_string-Lav_disposition_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_disposition_from_string-Lav_disposition_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_disposition_from_string() {
	__asm__(".symbol_resolver _av_disposition_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_disposition_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_disposition_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_disposition_to_string = { 0, "av_disposition_to_string" };
extern void __elf_lazy_av_disposition_to_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_disposition_to_string\n___elf_lazy_av_disposition_to_string:\n\tadrp x16, ___elf_lazy_symbol_av_disposition_to_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_disposition_to_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_disposition_to_string = { 0, "av_disposition_to_string" };
__asm__(".text\n.align 2\n.globl _av_disposition_to_string\n_av_disposition_to_string:\n\tmflr r0\n\tbcl 20, 31, Lav_disposition_to_string$pb\nLav_disposition_to_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_disposition_to_string-Lav_disposition_to_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_disposition_to_string-Lav_disposition_to_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_disposition_to_string() {
	__asm__(".symbol_resolver _av_disposition_to_string");
#if defined(__arm64__)
	return __elf_lazy_av_disposition_to_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_disposition_to_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dump_format = { 0, "av_dump_format" };
extern void __elf_lazy_av_dump_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dump_format\n___elf_lazy_av_dump_format:\n\tadrp x16, ___elf_lazy_symbol_av_dump_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dump_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dump_format = { 0, "av_dump_format" };
__asm__(".text\n.align 2\n.globl _av_dump_format\n_av_dump_format:\n\tmflr r0\n\tbcl 20, 31, Lav_dump_format$pb\nLav_dump_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dump_format-Lav_dump_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dump_format-Lav_dump_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dump_format() {
	__asm__(".symbol_resolver _av_dump_format");
#if defined(__arm64__)
	return __elf_lazy_av_dump_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dump_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_filename_number_test = { 0, "av_filename_number_test" };
extern void __elf_lazy_av_filename_number_test(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_filename_number_test\n___elf_lazy_av_filename_number_test:\n\tadrp x16, ___elf_lazy_symbol_av_filename_number_test@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_filename_number_test@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_filename_number_test = { 0, "av_filename_number_test" };
__asm__(".text\n.align 2\n.globl _av_filename_number_test\n_av_filename_number_test:\n\tmflr r0\n\tbcl 20, 31, Lav_filename_number_test$pb\nLav_filename_number_test$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_filename_number_test-Lav_filename_number_test$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_filename_number_test-Lav_filename_number_test$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_filename_number_test() {
	__asm__(".symbol_resolver _av_filename_number_test");
#if defined(__arm64__)
	return __elf_lazy_av_filename_number_test;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_filename_number_test");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_best_stream = { 0, "av_find_best_stream" };
extern void __elf_lazy_av_find_best_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_best_stream\n___elf_lazy_av_find_best_stream:\n\tadrp x16, ___elf_lazy_symbol_av_find_best_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_best_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_best_stream = { 0, "av_find_best_stream" };
__asm__(".text\n.align 2\n.globl _av_find_best_stream\n_av_find_best_stream:\n\tmflr r0\n\tbcl 20, 31, Lav_find_best_stream$pb\nLav_find_best_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_best_stream-Lav_find_best_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_best_stream-Lav_find_best_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_best_stream() {
	__asm__(".symbol_resolver _av_find_best_stream");
#if defined(__arm64__)
	return __elf_lazy_av_find_best_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_best_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_default_stream_index = { 0, "av_find_default_stream_index" };
extern void __elf_lazy_av_find_default_stream_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_default_stream_index\n___elf_lazy_av_find_default_stream_index:\n\tadrp x16, ___elf_lazy_symbol_av_find_default_stream_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_default_stream_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_default_stream_index = { 0, "av_find_default_stream_index" };
__asm__(".text\n.align 2\n.globl _av_find_default_stream_index\n_av_find_default_stream_index:\n\tmflr r0\n\tbcl 20, 31, Lav_find_default_stream_index$pb\nLav_find_default_stream_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_default_stream_index-Lav_find_default_stream_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_default_stream_index-Lav_find_default_stream_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_default_stream_index() {
	__asm__(".symbol_resolver _av_find_default_stream_index");
#if defined(__arm64__)
	return __elf_lazy_av_find_default_stream_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_default_stream_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_input_format = { 0, "av_find_input_format" };
extern void __elf_lazy_av_find_input_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_input_format\n___elf_lazy_av_find_input_format:\n\tadrp x16, ___elf_lazy_symbol_av_find_input_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_input_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_input_format = { 0, "av_find_input_format" };
__asm__(".text\n.align 2\n.globl _av_find_input_format\n_av_find_input_format:\n\tmflr r0\n\tbcl 20, 31, Lav_find_input_format$pb\nLav_find_input_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_input_format-Lav_find_input_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_input_format-Lav_find_input_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_input_format() {
	__asm__(".symbol_resolver _av_find_input_format");
#if defined(__arm64__)
	return __elf_lazy_av_find_input_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_input_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_program_from_stream = { 0, "av_find_program_from_stream" };
extern void __elf_lazy_av_find_program_from_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_program_from_stream\n___elf_lazy_av_find_program_from_stream:\n\tadrp x16, ___elf_lazy_symbol_av_find_program_from_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_program_from_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_program_from_stream = { 0, "av_find_program_from_stream" };
__asm__(".text\n.align 2\n.globl _av_find_program_from_stream\n_av_find_program_from_stream:\n\tmflr r0\n\tbcl 20, 31, Lav_find_program_from_stream$pb\nLav_find_program_from_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_program_from_stream-Lav_find_program_from_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_program_from_stream-Lav_find_program_from_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_program_from_stream() {
	__asm__(".symbol_resolver _av_find_program_from_stream");
#if defined(__arm64__)
	return __elf_lazy_av_find_program_from_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_program_from_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_frame_filename = { 0, "av_get_frame_filename" };
extern void __elf_lazy_av_get_frame_filename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_frame_filename\n___elf_lazy_av_get_frame_filename:\n\tadrp x16, ___elf_lazy_symbol_av_get_frame_filename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_frame_filename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_frame_filename = { 0, "av_get_frame_filename" };
__asm__(".text\n.align 2\n.globl _av_get_frame_filename\n_av_get_frame_filename:\n\tmflr r0\n\tbcl 20, 31, Lav_get_frame_filename$pb\nLav_get_frame_filename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_frame_filename-Lav_get_frame_filename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_frame_filename-Lav_get_frame_filename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_frame_filename() {
	__asm__(".symbol_resolver _av_get_frame_filename");
#if defined(__arm64__)
	return __elf_lazy_av_get_frame_filename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_frame_filename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_frame_filename2 = { 0, "av_get_frame_filename2" };
extern void __elf_lazy_av_get_frame_filename2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_frame_filename2\n___elf_lazy_av_get_frame_filename2:\n\tadrp x16, ___elf_lazy_symbol_av_get_frame_filename2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_frame_filename2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_frame_filename2 = { 0, "av_get_frame_filename2" };
__asm__(".text\n.align 2\n.globl _av_get_frame_filename2\n_av_get_frame_filename2:\n\tmflr r0\n\tbcl 20, 31, Lav_get_frame_filename2$pb\nLav_get_frame_filename2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_frame_filename2-Lav_get_frame_filename2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_frame_filename2-Lav_get_frame_filename2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_frame_filename2() {
	__asm__(".symbol_resolver _av_get_frame_filename2");
#if defined(__arm64__)
	return __elf_lazy_av_get_frame_filename2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_frame_filename2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_output_timestamp = { 0, "av_get_output_timestamp" };
extern void __elf_lazy_av_get_output_timestamp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_output_timestamp\n___elf_lazy_av_get_output_timestamp:\n\tadrp x16, ___elf_lazy_symbol_av_get_output_timestamp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_output_timestamp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_output_timestamp = { 0, "av_get_output_timestamp" };
__asm__(".text\n.align 2\n.globl _av_get_output_timestamp\n_av_get_output_timestamp:\n\tmflr r0\n\tbcl 20, 31, Lav_get_output_timestamp$pb\nLav_get_output_timestamp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_output_timestamp-Lav_get_output_timestamp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_output_timestamp-Lav_get_output_timestamp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_output_timestamp() {
	__asm__(".symbol_resolver _av_get_output_timestamp");
#if defined(__arm64__)
	return __elf_lazy_av_get_output_timestamp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_output_timestamp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_packet = { 0, "av_get_packet" };
extern void __elf_lazy_av_get_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_packet\n___elf_lazy_av_get_packet:\n\tadrp x16, ___elf_lazy_symbol_av_get_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_packet = { 0, "av_get_packet" };
__asm__(".text\n.align 2\n.globl _av_get_packet\n_av_get_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_get_packet$pb\nLav_get_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_packet-Lav_get_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_packet-Lav_get_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_packet() {
	__asm__(".symbol_resolver _av_get_packet");
#if defined(__arm64__)
	return __elf_lazy_av_get_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_codec = { 0, "av_guess_codec" };
extern void __elf_lazy_av_guess_codec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_guess_codec\n___elf_lazy_av_guess_codec:\n\tadrp x16, ___elf_lazy_symbol_av_guess_codec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_guess_codec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_codec = { 0, "av_guess_codec" };
__asm__(".text\n.align 2\n.globl _av_guess_codec\n_av_guess_codec:\n\tmflr r0\n\tbcl 20, 31, Lav_guess_codec$pb\nLav_guess_codec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_guess_codec-Lav_guess_codec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_guess_codec-Lav_guess_codec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_guess_codec() {
	__asm__(".symbol_resolver _av_guess_codec");
#if defined(__arm64__)
	return __elf_lazy_av_guess_codec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_guess_codec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_format = { 0, "av_guess_format" };
extern void __elf_lazy_av_guess_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_guess_format\n___elf_lazy_av_guess_format:\n\tadrp x16, ___elf_lazy_symbol_av_guess_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_guess_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_format = { 0, "av_guess_format" };
__asm__(".text\n.align 2\n.globl _av_guess_format\n_av_guess_format:\n\tmflr r0\n\tbcl 20, 31, Lav_guess_format$pb\nLav_guess_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_guess_format-Lav_guess_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_guess_format-Lav_guess_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_guess_format() {
	__asm__(".symbol_resolver _av_guess_format");
#if defined(__arm64__)
	return __elf_lazy_av_guess_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_guess_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_frame_rate = { 0, "av_guess_frame_rate" };
extern void __elf_lazy_av_guess_frame_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_guess_frame_rate\n___elf_lazy_av_guess_frame_rate:\n\tadrp x16, ___elf_lazy_symbol_av_guess_frame_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_guess_frame_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_frame_rate = { 0, "av_guess_frame_rate" };
__asm__(".text\n.align 2\n.globl _av_guess_frame_rate\n_av_guess_frame_rate:\n\tmflr r0\n\tbcl 20, 31, Lav_guess_frame_rate$pb\nLav_guess_frame_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_guess_frame_rate-Lav_guess_frame_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_guess_frame_rate-Lav_guess_frame_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_guess_frame_rate() {
	__asm__(".symbol_resolver _av_guess_frame_rate");
#if defined(__arm64__)
	return __elf_lazy_av_guess_frame_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_guess_frame_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_sample_aspect_ratio = { 0, "av_guess_sample_aspect_ratio" };
extern void __elf_lazy_av_guess_sample_aspect_ratio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_guess_sample_aspect_ratio\n___elf_lazy_av_guess_sample_aspect_ratio:\n\tadrp x16, ___elf_lazy_symbol_av_guess_sample_aspect_ratio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_guess_sample_aspect_ratio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_guess_sample_aspect_ratio = { 0, "av_guess_sample_aspect_ratio" };
__asm__(".text\n.align 2\n.globl _av_guess_sample_aspect_ratio\n_av_guess_sample_aspect_ratio:\n\tmflr r0\n\tbcl 20, 31, Lav_guess_sample_aspect_ratio$pb\nLav_guess_sample_aspect_ratio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_guess_sample_aspect_ratio-Lav_guess_sample_aspect_ratio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_guess_sample_aspect_ratio-Lav_guess_sample_aspect_ratio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_guess_sample_aspect_ratio() {
	__asm__(".symbol_resolver _av_guess_sample_aspect_ratio");
#if defined(__arm64__)
	return __elf_lazy_av_guess_sample_aspect_ratio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_guess_sample_aspect_ratio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hex_dump = { 0, "av_hex_dump" };
extern void __elf_lazy_av_hex_dump(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hex_dump\n___elf_lazy_av_hex_dump:\n\tadrp x16, ___elf_lazy_symbol_av_hex_dump@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hex_dump@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hex_dump = { 0, "av_hex_dump" };
__asm__(".text\n.align 2\n.globl _av_hex_dump\n_av_hex_dump:\n\tmflr r0\n\tbcl 20, 31, Lav_hex_dump$pb\nLav_hex_dump$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hex_dump-Lav_hex_dump$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hex_dump-Lav_hex_dump$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hex_dump() {
	__asm__(".symbol_resolver _av_hex_dump");
#if defined(__arm64__)
	return __elf_lazy_av_hex_dump;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hex_dump");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hex_dump_log = { 0, "av_hex_dump_log" };
extern void __elf_lazy_av_hex_dump_log(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hex_dump_log\n___elf_lazy_av_hex_dump_log:\n\tadrp x16, ___elf_lazy_symbol_av_hex_dump_log@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hex_dump_log@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hex_dump_log = { 0, "av_hex_dump_log" };
__asm__(".text\n.align 2\n.globl _av_hex_dump_log\n_av_hex_dump_log:\n\tmflr r0\n\tbcl 20, 31, Lav_hex_dump_log$pb\nLav_hex_dump_log$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hex_dump_log-Lav_hex_dump_log$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hex_dump_log-Lav_hex_dump_log$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hex_dump_log() {
	__asm__(".symbol_resolver _av_hex_dump_log");
#if defined(__arm64__)
	return __elf_lazy_av_hex_dump_log;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hex_dump_log");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_index_search_timestamp = { 0, "av_index_search_timestamp" };
extern void __elf_lazy_av_index_search_timestamp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_index_search_timestamp\n___elf_lazy_av_index_search_timestamp:\n\tadrp x16, ___elf_lazy_symbol_av_index_search_timestamp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_index_search_timestamp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_index_search_timestamp = { 0, "av_index_search_timestamp" };
__asm__(".text\n.align 2\n.globl _av_index_search_timestamp\n_av_index_search_timestamp:\n\tmflr r0\n\tbcl 20, 31, Lav_index_search_timestamp$pb\nLav_index_search_timestamp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_index_search_timestamp-Lav_index_search_timestamp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_index_search_timestamp-Lav_index_search_timestamp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_index_search_timestamp() {
	__asm__(".symbol_resolver _av_index_search_timestamp");
#if defined(__arm64__)
	return __elf_lazy_av_index_search_timestamp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_index_search_timestamp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_interleaved_write_frame = { 0, "av_interleaved_write_frame" };
extern void __elf_lazy_av_interleaved_write_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_interleaved_write_frame\n___elf_lazy_av_interleaved_write_frame:\n\tadrp x16, ___elf_lazy_symbol_av_interleaved_write_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_interleaved_write_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_interleaved_write_frame = { 0, "av_interleaved_write_frame" };
__asm__(".text\n.align 2\n.globl _av_interleaved_write_frame\n_av_interleaved_write_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_interleaved_write_frame$pb\nLav_interleaved_write_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_interleaved_write_frame-Lav_interleaved_write_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_interleaved_write_frame-Lav_interleaved_write_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_interleaved_write_frame() {
	__asm__(".symbol_resolver _av_interleaved_write_frame");
#if defined(__arm64__)
	return __elf_lazy_av_interleaved_write_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_interleaved_write_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_interleaved_write_uncoded_frame = { 0, "av_interleaved_write_uncoded_frame" };
extern void __elf_lazy_av_interleaved_write_uncoded_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_interleaved_write_uncoded_frame\n___elf_lazy_av_interleaved_write_uncoded_frame:\n\tadrp x16, ___elf_lazy_symbol_av_interleaved_write_uncoded_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_interleaved_write_uncoded_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_interleaved_write_uncoded_frame = { 0, "av_interleaved_write_uncoded_frame" };
__asm__(".text\n.align 2\n.globl _av_interleaved_write_uncoded_frame\n_av_interleaved_write_uncoded_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_interleaved_write_uncoded_frame$pb\nLav_interleaved_write_uncoded_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_interleaved_write_uncoded_frame-Lav_interleaved_write_uncoded_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_interleaved_write_uncoded_frame-Lav_interleaved_write_uncoded_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_interleaved_write_uncoded_frame() {
	__asm__(".symbol_resolver _av_interleaved_write_uncoded_frame");
#if defined(__arm64__)
	return __elf_lazy_av_interleaved_write_uncoded_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_interleaved_write_uncoded_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_ext = { 0, "av_match_ext" };
extern void __elf_lazy_av_match_ext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_match_ext\n___elf_lazy_av_match_ext:\n\tadrp x16, ___elf_lazy_symbol_av_match_ext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_match_ext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_ext = { 0, "av_match_ext" };
__asm__(".text\n.align 2\n.globl _av_match_ext\n_av_match_ext:\n\tmflr r0\n\tbcl 20, 31, Lav_match_ext$pb\nLav_match_ext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_match_ext-Lav_match_ext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_match_ext-Lav_match_ext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_match_ext() {
	__asm__(".symbol_resolver _av_match_ext");
#if defined(__arm64__)
	return __elf_lazy_av_match_ext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_match_ext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mime_codec_str = { 0, "av_mime_codec_str" };
extern void __elf_lazy_av_mime_codec_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mime_codec_str\n___elf_lazy_av_mime_codec_str:\n\tadrp x16, ___elf_lazy_symbol_av_mime_codec_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mime_codec_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mime_codec_str = { 0, "av_mime_codec_str" };
__asm__(".text\n.align 2\n.globl _av_mime_codec_str\n_av_mime_codec_str:\n\tmflr r0\n\tbcl 20, 31, Lav_mime_codec_str$pb\nLav_mime_codec_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mime_codec_str-Lav_mime_codec_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mime_codec_str-Lav_mime_codec_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mime_codec_str() {
	__asm__(".symbol_resolver _av_mime_codec_str");
#if defined(__arm64__)
	return __elf_lazy_av_mime_codec_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mime_codec_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_muxer_iterate = { 0, "av_muxer_iterate" };
extern void __elf_lazy_av_muxer_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_muxer_iterate\n___elf_lazy_av_muxer_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_muxer_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_muxer_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_muxer_iterate = { 0, "av_muxer_iterate" };
__asm__(".text\n.align 2\n.globl _av_muxer_iterate\n_av_muxer_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_muxer_iterate$pb\nLav_muxer_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_muxer_iterate-Lav_muxer_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_muxer_iterate-Lav_muxer_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_muxer_iterate() {
	__asm__(".symbol_resolver _av_muxer_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_muxer_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_muxer_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_new_program = { 0, "av_new_program" };
extern void __elf_lazy_av_new_program(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_new_program\n___elf_lazy_av_new_program:\n\tadrp x16, ___elf_lazy_symbol_av_new_program@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_new_program@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_new_program = { 0, "av_new_program" };
__asm__(".text\n.align 2\n.globl _av_new_program\n_av_new_program:\n\tmflr r0\n\tbcl 20, 31, Lav_new_program$pb\nLav_new_program$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_new_program-Lav_new_program$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_new_program-Lav_new_program$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_new_program() {
	__asm__(".symbol_resolver _av_new_program");
#if defined(__arm64__)
	return __elf_lazy_av_new_program;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_new_program");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pkt_dump2 = { 0, "av_pkt_dump2" };
extern void __elf_lazy_av_pkt_dump2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pkt_dump2\n___elf_lazy_av_pkt_dump2:\n\tadrp x16, ___elf_lazy_symbol_av_pkt_dump2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pkt_dump2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pkt_dump2 = { 0, "av_pkt_dump2" };
__asm__(".text\n.align 2\n.globl _av_pkt_dump2\n_av_pkt_dump2:\n\tmflr r0\n\tbcl 20, 31, Lav_pkt_dump2$pb\nLav_pkt_dump2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pkt_dump2-Lav_pkt_dump2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pkt_dump2-Lav_pkt_dump2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pkt_dump2() {
	__asm__(".symbol_resolver _av_pkt_dump2");
#if defined(__arm64__)
	return __elf_lazy_av_pkt_dump2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pkt_dump2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pkt_dump_log2 = { 0, "av_pkt_dump_log2" };
extern void __elf_lazy_av_pkt_dump_log2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pkt_dump_log2\n___elf_lazy_av_pkt_dump_log2:\n\tadrp x16, ___elf_lazy_symbol_av_pkt_dump_log2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pkt_dump_log2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pkt_dump_log2 = { 0, "av_pkt_dump_log2" };
__asm__(".text\n.align 2\n.globl _av_pkt_dump_log2\n_av_pkt_dump_log2:\n\tmflr r0\n\tbcl 20, 31, Lav_pkt_dump_log2$pb\nLav_pkt_dump_log2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pkt_dump_log2-Lav_pkt_dump_log2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pkt_dump_log2-Lav_pkt_dump_log2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pkt_dump_log2() {
	__asm__(".symbol_resolver _av_pkt_dump_log2");
#if defined(__arm64__)
	return __elf_lazy_av_pkt_dump_log2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pkt_dump_log2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_buffer = { 0, "av_probe_input_buffer" };
extern void __elf_lazy_av_probe_input_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_probe_input_buffer\n___elf_lazy_av_probe_input_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_probe_input_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_probe_input_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_buffer = { 0, "av_probe_input_buffer" };
__asm__(".text\n.align 2\n.globl _av_probe_input_buffer\n_av_probe_input_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_probe_input_buffer$pb\nLav_probe_input_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_probe_input_buffer-Lav_probe_input_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_probe_input_buffer-Lav_probe_input_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_probe_input_buffer() {
	__asm__(".symbol_resolver _av_probe_input_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_probe_input_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_probe_input_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_buffer2 = { 0, "av_probe_input_buffer2" };
extern void __elf_lazy_av_probe_input_buffer2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_probe_input_buffer2\n___elf_lazy_av_probe_input_buffer2:\n\tadrp x16, ___elf_lazy_symbol_av_probe_input_buffer2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_probe_input_buffer2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_buffer2 = { 0, "av_probe_input_buffer2" };
__asm__(".text\n.align 2\n.globl _av_probe_input_buffer2\n_av_probe_input_buffer2:\n\tmflr r0\n\tbcl 20, 31, Lav_probe_input_buffer2$pb\nLav_probe_input_buffer2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_probe_input_buffer2-Lav_probe_input_buffer2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_probe_input_buffer2-Lav_probe_input_buffer2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_probe_input_buffer2() {
	__asm__(".symbol_resolver _av_probe_input_buffer2");
#if defined(__arm64__)
	return __elf_lazy_av_probe_input_buffer2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_probe_input_buffer2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format = { 0, "av_probe_input_format" };
extern void __elf_lazy_av_probe_input_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_probe_input_format\n___elf_lazy_av_probe_input_format:\n\tadrp x16, ___elf_lazy_symbol_av_probe_input_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_probe_input_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format = { 0, "av_probe_input_format" };
__asm__(".text\n.align 2\n.globl _av_probe_input_format\n_av_probe_input_format:\n\tmflr r0\n\tbcl 20, 31, Lav_probe_input_format$pb\nLav_probe_input_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_probe_input_format-Lav_probe_input_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_probe_input_format-Lav_probe_input_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_probe_input_format() {
	__asm__(".symbol_resolver _av_probe_input_format");
#if defined(__arm64__)
	return __elf_lazy_av_probe_input_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_probe_input_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format2 = { 0, "av_probe_input_format2" };
extern void __elf_lazy_av_probe_input_format2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_probe_input_format2\n___elf_lazy_av_probe_input_format2:\n\tadrp x16, ___elf_lazy_symbol_av_probe_input_format2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_probe_input_format2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format2 = { 0, "av_probe_input_format2" };
__asm__(".text\n.align 2\n.globl _av_probe_input_format2\n_av_probe_input_format2:\n\tmflr r0\n\tbcl 20, 31, Lav_probe_input_format2$pb\nLav_probe_input_format2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_probe_input_format2-Lav_probe_input_format2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_probe_input_format2-Lav_probe_input_format2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_probe_input_format2() {
	__asm__(".symbol_resolver _av_probe_input_format2");
#if defined(__arm64__)
	return __elf_lazy_av_probe_input_format2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_probe_input_format2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format3 = { 0, "av_probe_input_format3" };
extern void __elf_lazy_av_probe_input_format3(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_probe_input_format3\n___elf_lazy_av_probe_input_format3:\n\tadrp x16, ___elf_lazy_symbol_av_probe_input_format3@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_probe_input_format3@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_probe_input_format3 = { 0, "av_probe_input_format3" };
__asm__(".text\n.align 2\n.globl _av_probe_input_format3\n_av_probe_input_format3:\n\tmflr r0\n\tbcl 20, 31, Lav_probe_input_format3$pb\nLav_probe_input_format3$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_probe_input_format3-Lav_probe_input_format3$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_probe_input_format3-Lav_probe_input_format3$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_probe_input_format3() {
	__asm__(".symbol_resolver _av_probe_input_format3");
#if defined(__arm64__)
	return __elf_lazy_av_probe_input_format3;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_probe_input_format3");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_program_add_stream_index = { 0, "av_program_add_stream_index" };
extern void __elf_lazy_av_program_add_stream_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_program_add_stream_index\n___elf_lazy_av_program_add_stream_index:\n\tadrp x16, ___elf_lazy_symbol_av_program_add_stream_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_program_add_stream_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_program_add_stream_index = { 0, "av_program_add_stream_index" };
__asm__(".text\n.align 2\n.globl _av_program_add_stream_index\n_av_program_add_stream_index:\n\tmflr r0\n\tbcl 20, 31, Lav_program_add_stream_index$pb\nLav_program_add_stream_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_program_add_stream_index-Lav_program_add_stream_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_program_add_stream_index-Lav_program_add_stream_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_program_add_stream_index() {
	__asm__(".symbol_resolver _av_program_add_stream_index");
#if defined(__arm64__)
	return __elf_lazy_av_program_add_stream_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_program_add_stream_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_frame = { 0, "av_read_frame" };
extern void __elf_lazy_av_read_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_read_frame\n___elf_lazy_av_read_frame:\n\tadrp x16, ___elf_lazy_symbol_av_read_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_read_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_frame = { 0, "av_read_frame" };
__asm__(".text\n.align 2\n.globl _av_read_frame\n_av_read_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_read_frame$pb\nLav_read_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_read_frame-Lav_read_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_read_frame-Lav_read_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_read_frame() {
	__asm__(".symbol_resolver _av_read_frame");
#if defined(__arm64__)
	return __elf_lazy_av_read_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_read_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_pause = { 0, "av_read_pause" };
extern void __elf_lazy_av_read_pause(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_read_pause\n___elf_lazy_av_read_pause:\n\tadrp x16, ___elf_lazy_symbol_av_read_pause@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_read_pause@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_pause = { 0, "av_read_pause" };
__asm__(".text\n.align 2\n.globl _av_read_pause\n_av_read_pause:\n\tmflr r0\n\tbcl 20, 31, Lav_read_pause$pb\nLav_read_pause$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_read_pause-Lav_read_pause$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_read_pause-Lav_read_pause$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_read_pause() {
	__asm__(".symbol_resolver _av_read_pause");
#if defined(__arm64__)
	return __elf_lazy_av_read_pause;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_read_pause");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_play = { 0, "av_read_play" };
extern void __elf_lazy_av_read_play(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_read_play\n___elf_lazy_av_read_play:\n\tadrp x16, ___elf_lazy_symbol_av_read_play@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_read_play@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_play = { 0, "av_read_play" };
__asm__(".text\n.align 2\n.globl _av_read_play\n_av_read_play:\n\tmflr r0\n\tbcl 20, 31, Lav_read_play$pb\nLav_read_play$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_read_play-Lav_read_play$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_read_play-Lav_read_play$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_read_play() {
	__asm__(".symbol_resolver _av_read_play");
#if defined(__arm64__)
	return __elf_lazy_av_read_play;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_read_play");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sdp_create = { 0, "av_sdp_create" };
extern void __elf_lazy_av_sdp_create(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sdp_create\n___elf_lazy_av_sdp_create:\n\tadrp x16, ___elf_lazy_symbol_av_sdp_create@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sdp_create@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sdp_create = { 0, "av_sdp_create" };
__asm__(".text\n.align 2\n.globl _av_sdp_create\n_av_sdp_create:\n\tmflr r0\n\tbcl 20, 31, Lav_sdp_create$pb\nLav_sdp_create$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sdp_create-Lav_sdp_create$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sdp_create-Lav_sdp_create$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sdp_create() {
	__asm__(".symbol_resolver _av_sdp_create");
#if defined(__arm64__)
	return __elf_lazy_av_sdp_create;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sdp_create");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_seek_frame = { 0, "av_seek_frame" };
extern void __elf_lazy_av_seek_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_seek_frame\n___elf_lazy_av_seek_frame:\n\tadrp x16, ___elf_lazy_symbol_av_seek_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_seek_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_seek_frame = { 0, "av_seek_frame" };
__asm__(".text\n.align 2\n.globl _av_seek_frame\n_av_seek_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_seek_frame$pb\nLav_seek_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_seek_frame-Lav_seek_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_seek_frame-Lav_seek_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_seek_frame() {
	__asm__(".symbol_resolver _av_seek_frame");
#if defined(__arm64__)
	return __elf_lazy_av_seek_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_seek_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_class = { 0, "av_stream_get_class" };
extern void __elf_lazy_av_stream_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stream_get_class\n___elf_lazy_av_stream_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_stream_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stream_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_class = { 0, "av_stream_get_class" };
__asm__(".text\n.align 2\n.globl _av_stream_get_class\n_av_stream_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_stream_get_class$pb\nLav_stream_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stream_get_class-Lav_stream_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stream_get_class-Lav_stream_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stream_get_class() {
	__asm__(".symbol_resolver _av_stream_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_stream_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stream_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_codec_timebase = { 0, "av_stream_get_codec_timebase" };
extern void __elf_lazy_av_stream_get_codec_timebase(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stream_get_codec_timebase\n___elf_lazy_av_stream_get_codec_timebase:\n\tadrp x16, ___elf_lazy_symbol_av_stream_get_codec_timebase@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stream_get_codec_timebase@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_codec_timebase = { 0, "av_stream_get_codec_timebase" };
__asm__(".text\n.align 2\n.globl _av_stream_get_codec_timebase\n_av_stream_get_codec_timebase:\n\tmflr r0\n\tbcl 20, 31, Lav_stream_get_codec_timebase$pb\nLav_stream_get_codec_timebase$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stream_get_codec_timebase-Lav_stream_get_codec_timebase$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stream_get_codec_timebase-Lav_stream_get_codec_timebase$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stream_get_codec_timebase() {
	__asm__(".symbol_resolver _av_stream_get_codec_timebase");
#if defined(__arm64__)
	return __elf_lazy_av_stream_get_codec_timebase;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stream_get_codec_timebase");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_first_dts = { 0, "av_stream_get_first_dts" };
extern void __elf_lazy_av_stream_get_first_dts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stream_get_first_dts\n___elf_lazy_av_stream_get_first_dts:\n\tadrp x16, ___elf_lazy_symbol_av_stream_get_first_dts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stream_get_first_dts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_first_dts = { 0, "av_stream_get_first_dts" };
__asm__(".text\n.align 2\n.globl _av_stream_get_first_dts\n_av_stream_get_first_dts:\n\tmflr r0\n\tbcl 20, 31, Lav_stream_get_first_dts$pb\nLav_stream_get_first_dts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stream_get_first_dts-Lav_stream_get_first_dts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stream_get_first_dts-Lav_stream_get_first_dts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stream_get_first_dts() {
	__asm__(".symbol_resolver _av_stream_get_first_dts");
#if defined(__arm64__)
	return __elf_lazy_av_stream_get_first_dts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stream_get_first_dts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_parser = { 0, "av_stream_get_parser" };
extern void __elf_lazy_av_stream_get_parser(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stream_get_parser\n___elf_lazy_av_stream_get_parser:\n\tadrp x16, ___elf_lazy_symbol_av_stream_get_parser@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stream_get_parser@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_get_parser = { 0, "av_stream_get_parser" };
__asm__(".text\n.align 2\n.globl _av_stream_get_parser\n_av_stream_get_parser:\n\tmflr r0\n\tbcl 20, 31, Lav_stream_get_parser$pb\nLav_stream_get_parser$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stream_get_parser-Lav_stream_get_parser$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stream_get_parser-Lav_stream_get_parser$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stream_get_parser() {
	__asm__(".symbol_resolver _av_stream_get_parser");
#if defined(__arm64__)
	return __elf_lazy_av_stream_get_parser;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stream_get_parser");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_group_get_class = { 0, "av_stream_group_get_class" };
extern void __elf_lazy_av_stream_group_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stream_group_get_class\n___elf_lazy_av_stream_group_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_stream_group_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stream_group_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stream_group_get_class = { 0, "av_stream_group_get_class" };
__asm__(".text\n.align 2\n.globl _av_stream_group_get_class\n_av_stream_group_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_stream_group_get_class$pb\nLav_stream_group_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stream_group_get_class-Lav_stream_group_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stream_group_get_class-Lav_stream_group_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stream_group_get_class() {
	__asm__(".symbol_resolver _av_stream_group_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_stream_group_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stream_group_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_url_split = { 0, "av_url_split" };
extern void __elf_lazy_av_url_split(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_url_split\n___elf_lazy_av_url_split:\n\tadrp x16, ___elf_lazy_symbol_av_url_split@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_url_split@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_url_split = { 0, "av_url_split" };
__asm__(".text\n.align 2\n.globl _av_url_split\n_av_url_split:\n\tmflr r0\n\tbcl 20, 31, Lav_url_split$pb\nLav_url_split$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_url_split-Lav_url_split$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_url_split-Lav_url_split$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_url_split() {
	__asm__(".symbol_resolver _av_url_split");
#if defined(__arm64__)
	return __elf_lazy_av_url_split;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_url_split");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_frame = { 0, "av_write_frame" };
extern void __elf_lazy_av_write_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_frame\n___elf_lazy_av_write_frame:\n\tadrp x16, ___elf_lazy_symbol_av_write_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_frame = { 0, "av_write_frame" };
__asm__(".text\n.align 2\n.globl _av_write_frame\n_av_write_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_write_frame$pb\nLav_write_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_frame-Lav_write_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_frame-Lav_write_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_frame() {
	__asm__(".symbol_resolver _av_write_frame");
#if defined(__arm64__)
	return __elf_lazy_av_write_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_trailer = { 0, "av_write_trailer" };
extern void __elf_lazy_av_write_trailer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_trailer\n___elf_lazy_av_write_trailer:\n\tadrp x16, ___elf_lazy_symbol_av_write_trailer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_trailer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_trailer = { 0, "av_write_trailer" };
__asm__(".text\n.align 2\n.globl _av_write_trailer\n_av_write_trailer:\n\tmflr r0\n\tbcl 20, 31, Lav_write_trailer$pb\nLav_write_trailer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_trailer-Lav_write_trailer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_trailer-Lav_write_trailer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_trailer() {
	__asm__(".symbol_resolver _av_write_trailer");
#if defined(__arm64__)
	return __elf_lazy_av_write_trailer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_trailer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_uncoded_frame = { 0, "av_write_uncoded_frame" };
extern void __elf_lazy_av_write_uncoded_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_uncoded_frame\n___elf_lazy_av_write_uncoded_frame:\n\tadrp x16, ___elf_lazy_symbol_av_write_uncoded_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_uncoded_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_uncoded_frame = { 0, "av_write_uncoded_frame" };
__asm__(".text\n.align 2\n.globl _av_write_uncoded_frame\n_av_write_uncoded_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_write_uncoded_frame$pb\nLav_write_uncoded_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_uncoded_frame-Lav_write_uncoded_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_uncoded_frame-Lav_write_uncoded_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_uncoded_frame() {
	__asm__(".symbol_resolver _av_write_uncoded_frame");
#if defined(__arm64__)
	return __elf_lazy_av_write_uncoded_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_uncoded_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_uncoded_frame_query = { 0, "av_write_uncoded_frame_query" };
extern void __elf_lazy_av_write_uncoded_frame_query(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_uncoded_frame_query\n___elf_lazy_av_write_uncoded_frame_query:\n\tadrp x16, ___elf_lazy_symbol_av_write_uncoded_frame_query@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_uncoded_frame_query@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_uncoded_frame_query = { 0, "av_write_uncoded_frame_query" };
__asm__(".text\n.align 2\n.globl _av_write_uncoded_frame_query\n_av_write_uncoded_frame_query:\n\tmflr r0\n\tbcl 20, 31, Lav_write_uncoded_frame_query$pb\nLav_write_uncoded_frame_query$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_uncoded_frame_query-Lav_write_uncoded_frame_query$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_uncoded_frame_query-Lav_write_uncoded_frame_query$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_uncoded_frame_query() {
	__asm__(".symbol_resolver _av_write_uncoded_frame_query");
#if defined(__arm64__)
	return __elf_lazy_av_write_uncoded_frame_query;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_uncoded_frame_query");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_alloc_context = { 0, "avformat_alloc_context" };
extern void __elf_lazy_avformat_alloc_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_alloc_context\n___elf_lazy_avformat_alloc_context:\n\tadrp x16, ___elf_lazy_symbol_avformat_alloc_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_alloc_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_alloc_context = { 0, "avformat_alloc_context" };
__asm__(".text\n.align 2\n.globl _avformat_alloc_context\n_avformat_alloc_context:\n\tmflr r0\n\tbcl 20, 31, Lavformat_alloc_context$pb\nLavformat_alloc_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_alloc_context-Lavformat_alloc_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_alloc_context-Lavformat_alloc_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_alloc_context() {
	__asm__(".symbol_resolver _avformat_alloc_context");
#if defined(__arm64__)
	return __elf_lazy_avformat_alloc_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_alloc_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_alloc_output_context2 = { 0, "avformat_alloc_output_context2" };
extern void __elf_lazy_avformat_alloc_output_context2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_alloc_output_context2\n___elf_lazy_avformat_alloc_output_context2:\n\tadrp x16, ___elf_lazy_symbol_avformat_alloc_output_context2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_alloc_output_context2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_alloc_output_context2 = { 0, "avformat_alloc_output_context2" };
__asm__(".text\n.align 2\n.globl _avformat_alloc_output_context2\n_avformat_alloc_output_context2:\n\tmflr r0\n\tbcl 20, 31, Lavformat_alloc_output_context2$pb\nLavformat_alloc_output_context2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_alloc_output_context2-Lavformat_alloc_output_context2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_alloc_output_context2-Lavformat_alloc_output_context2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_alloc_output_context2() {
	__asm__(".symbol_resolver _avformat_alloc_output_context2");
#if defined(__arm64__)
	return __elf_lazy_avformat_alloc_output_context2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_alloc_output_context2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_close_input = { 0, "avformat_close_input" };
extern void __elf_lazy_avformat_close_input(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_close_input\n___elf_lazy_avformat_close_input:\n\tadrp x16, ___elf_lazy_symbol_avformat_close_input@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_close_input@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_close_input = { 0, "avformat_close_input" };
__asm__(".text\n.align 2\n.globl _avformat_close_input\n_avformat_close_input:\n\tmflr r0\n\tbcl 20, 31, Lavformat_close_input$pb\nLavformat_close_input$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_close_input-Lavformat_close_input$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_close_input-Lavformat_close_input$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_close_input() {
	__asm__(".symbol_resolver _avformat_close_input");
#if defined(__arm64__)
	return __elf_lazy_avformat_close_input;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_close_input");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_configuration = { 0, "avformat_configuration" };
extern void __elf_lazy_avformat_configuration(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_configuration\n___elf_lazy_avformat_configuration:\n\tadrp x16, ___elf_lazy_symbol_avformat_configuration@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_configuration@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_configuration = { 0, "avformat_configuration" };
__asm__(".text\n.align 2\n.globl _avformat_configuration\n_avformat_configuration:\n\tmflr r0\n\tbcl 20, 31, Lavformat_configuration$pb\nLavformat_configuration$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_configuration-Lavformat_configuration$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_configuration-Lavformat_configuration$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_configuration() {
	__asm__(".symbol_resolver _avformat_configuration");
#if defined(__arm64__)
	return __elf_lazy_avformat_configuration;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_configuration");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_find_stream_info = { 0, "avformat_find_stream_info" };
extern void __elf_lazy_avformat_find_stream_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_find_stream_info\n___elf_lazy_avformat_find_stream_info:\n\tadrp x16, ___elf_lazy_symbol_avformat_find_stream_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_find_stream_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_find_stream_info = { 0, "avformat_find_stream_info" };
__asm__(".text\n.align 2\n.globl _avformat_find_stream_info\n_avformat_find_stream_info:\n\tmflr r0\n\tbcl 20, 31, Lavformat_find_stream_info$pb\nLavformat_find_stream_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_find_stream_info-Lavformat_find_stream_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_find_stream_info-Lavformat_find_stream_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_find_stream_info() {
	__asm__(".symbol_resolver _avformat_find_stream_info");
#if defined(__arm64__)
	return __elf_lazy_avformat_find_stream_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_find_stream_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_flush = { 0, "avformat_flush" };
extern void __elf_lazy_avformat_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_flush\n___elf_lazy_avformat_flush:\n\tadrp x16, ___elf_lazy_symbol_avformat_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_flush = { 0, "avformat_flush" };
__asm__(".text\n.align 2\n.globl _avformat_flush\n_avformat_flush:\n\tmflr r0\n\tbcl 20, 31, Lavformat_flush$pb\nLavformat_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_flush-Lavformat_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_flush-Lavformat_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_flush() {
	__asm__(".symbol_resolver _avformat_flush");
#if defined(__arm64__)
	return __elf_lazy_avformat_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_free_context = { 0, "avformat_free_context" };
extern void __elf_lazy_avformat_free_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_free_context\n___elf_lazy_avformat_free_context:\n\tadrp x16, ___elf_lazy_symbol_avformat_free_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_free_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_free_context = { 0, "avformat_free_context" };
__asm__(".text\n.align 2\n.globl _avformat_free_context\n_avformat_free_context:\n\tmflr r0\n\tbcl 20, 31, Lavformat_free_context$pb\nLavformat_free_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_free_context-Lavformat_free_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_free_context-Lavformat_free_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_free_context() {
	__asm__(".symbol_resolver _avformat_free_context");
#if defined(__arm64__)
	return __elf_lazy_avformat_free_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_free_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_class = { 0, "avformat_get_class" };
extern void __elf_lazy_avformat_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_get_class\n___elf_lazy_avformat_get_class:\n\tadrp x16, ___elf_lazy_symbol_avformat_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_class = { 0, "avformat_get_class" };
__asm__(".text\n.align 2\n.globl _avformat_get_class\n_avformat_get_class:\n\tmflr r0\n\tbcl 20, 31, Lavformat_get_class$pb\nLavformat_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_get_class-Lavformat_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_get_class-Lavformat_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_get_class() {
	__asm__(".symbol_resolver _avformat_get_class");
#if defined(__arm64__)
	return __elf_lazy_avformat_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_mov_audio_tags = { 0, "avformat_get_mov_audio_tags" };
extern void __elf_lazy_avformat_get_mov_audio_tags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_get_mov_audio_tags\n___elf_lazy_avformat_get_mov_audio_tags:\n\tadrp x16, ___elf_lazy_symbol_avformat_get_mov_audio_tags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_get_mov_audio_tags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_mov_audio_tags = { 0, "avformat_get_mov_audio_tags" };
__asm__(".text\n.align 2\n.globl _avformat_get_mov_audio_tags\n_avformat_get_mov_audio_tags:\n\tmflr r0\n\tbcl 20, 31, Lavformat_get_mov_audio_tags$pb\nLavformat_get_mov_audio_tags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_get_mov_audio_tags-Lavformat_get_mov_audio_tags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_get_mov_audio_tags-Lavformat_get_mov_audio_tags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_get_mov_audio_tags() {
	__asm__(".symbol_resolver _avformat_get_mov_audio_tags");
#if defined(__arm64__)
	return __elf_lazy_avformat_get_mov_audio_tags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_get_mov_audio_tags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_mov_video_tags = { 0, "avformat_get_mov_video_tags" };
extern void __elf_lazy_avformat_get_mov_video_tags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_get_mov_video_tags\n___elf_lazy_avformat_get_mov_video_tags:\n\tadrp x16, ___elf_lazy_symbol_avformat_get_mov_video_tags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_get_mov_video_tags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_mov_video_tags = { 0, "avformat_get_mov_video_tags" };
__asm__(".text\n.align 2\n.globl _avformat_get_mov_video_tags\n_avformat_get_mov_video_tags:\n\tmflr r0\n\tbcl 20, 31, Lavformat_get_mov_video_tags$pb\nLavformat_get_mov_video_tags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_get_mov_video_tags-Lavformat_get_mov_video_tags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_get_mov_video_tags-Lavformat_get_mov_video_tags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_get_mov_video_tags() {
	__asm__(".symbol_resolver _avformat_get_mov_video_tags");
#if defined(__arm64__)
	return __elf_lazy_avformat_get_mov_video_tags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_get_mov_video_tags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_riff_audio_tags = { 0, "avformat_get_riff_audio_tags" };
extern void __elf_lazy_avformat_get_riff_audio_tags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_get_riff_audio_tags\n___elf_lazy_avformat_get_riff_audio_tags:\n\tadrp x16, ___elf_lazy_symbol_avformat_get_riff_audio_tags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_get_riff_audio_tags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_riff_audio_tags = { 0, "avformat_get_riff_audio_tags" };
__asm__(".text\n.align 2\n.globl _avformat_get_riff_audio_tags\n_avformat_get_riff_audio_tags:\n\tmflr r0\n\tbcl 20, 31, Lavformat_get_riff_audio_tags$pb\nLavformat_get_riff_audio_tags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_get_riff_audio_tags-Lavformat_get_riff_audio_tags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_get_riff_audio_tags-Lavformat_get_riff_audio_tags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_get_riff_audio_tags() {
	__asm__(".symbol_resolver _avformat_get_riff_audio_tags");
#if defined(__arm64__)
	return __elf_lazy_avformat_get_riff_audio_tags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_get_riff_audio_tags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_riff_video_tags = { 0, "avformat_get_riff_video_tags" };
extern void __elf_lazy_avformat_get_riff_video_tags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_get_riff_video_tags\n___elf_lazy_avformat_get_riff_video_tags:\n\tadrp x16, ___elf_lazy_symbol_avformat_get_riff_video_tags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_get_riff_video_tags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_get_riff_video_tags = { 0, "avformat_get_riff_video_tags" };
__asm__(".text\n.align 2\n.globl _avformat_get_riff_video_tags\n_avformat_get_riff_video_tags:\n\tmflr r0\n\tbcl 20, 31, Lavformat_get_riff_video_tags$pb\nLavformat_get_riff_video_tags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_get_riff_video_tags-Lavformat_get_riff_video_tags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_get_riff_video_tags-Lavformat_get_riff_video_tags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_get_riff_video_tags() {
	__asm__(".symbol_resolver _avformat_get_riff_video_tags");
#if defined(__arm64__)
	return __elf_lazy_avformat_get_riff_video_tags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_get_riff_video_tags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entries_count = { 0, "avformat_index_get_entries_count" };
extern void __elf_lazy_avformat_index_get_entries_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_index_get_entries_count\n___elf_lazy_avformat_index_get_entries_count:\n\tadrp x16, ___elf_lazy_symbol_avformat_index_get_entries_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_index_get_entries_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entries_count = { 0, "avformat_index_get_entries_count" };
__asm__(".text\n.align 2\n.globl _avformat_index_get_entries_count\n_avformat_index_get_entries_count:\n\tmflr r0\n\tbcl 20, 31, Lavformat_index_get_entries_count$pb\nLavformat_index_get_entries_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_index_get_entries_count-Lavformat_index_get_entries_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_index_get_entries_count-Lavformat_index_get_entries_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_index_get_entries_count() {
	__asm__(".symbol_resolver _avformat_index_get_entries_count");
#if defined(__arm64__)
	return __elf_lazy_avformat_index_get_entries_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_index_get_entries_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entry = { 0, "avformat_index_get_entry" };
extern void __elf_lazy_avformat_index_get_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_index_get_entry\n___elf_lazy_avformat_index_get_entry:\n\tadrp x16, ___elf_lazy_symbol_avformat_index_get_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_index_get_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entry = { 0, "avformat_index_get_entry" };
__asm__(".text\n.align 2\n.globl _avformat_index_get_entry\n_avformat_index_get_entry:\n\tmflr r0\n\tbcl 20, 31, Lavformat_index_get_entry$pb\nLavformat_index_get_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_index_get_entry-Lavformat_index_get_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_index_get_entry-Lavformat_index_get_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_index_get_entry() {
	__asm__(".symbol_resolver _avformat_index_get_entry");
#if defined(__arm64__)
	return __elf_lazy_avformat_index_get_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_index_get_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entry_from_timestamp = { 0, "avformat_index_get_entry_from_timestamp" };
extern void __elf_lazy_avformat_index_get_entry_from_timestamp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_index_get_entry_from_timestamp\n___elf_lazy_avformat_index_get_entry_from_timestamp:\n\tadrp x16, ___elf_lazy_symbol_avformat_index_get_entry_from_timestamp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_index_get_entry_from_timestamp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_index_get_entry_from_timestamp = { 0, "avformat_index_get_entry_from_timestamp" };
__asm__(".text\n.align 2\n.globl _avformat_index_get_entry_from_timestamp\n_avformat_index_get_entry_from_timestamp:\n\tmflr r0\n\tbcl 20, 31, Lavformat_index_get_entry_from_timestamp$pb\nLavformat_index_get_entry_from_timestamp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_index_get_entry_from_timestamp-Lavformat_index_get_entry_from_timestamp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_index_get_entry_from_timestamp-Lavformat_index_get_entry_from_timestamp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_index_get_entry_from_timestamp() {
	__asm__(".symbol_resolver _avformat_index_get_entry_from_timestamp");
#if defined(__arm64__)
	return __elf_lazy_avformat_index_get_entry_from_timestamp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_index_get_entry_from_timestamp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_init_output = { 0, "avformat_init_output" };
extern void __elf_lazy_avformat_init_output(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_init_output\n___elf_lazy_avformat_init_output:\n\tadrp x16, ___elf_lazy_symbol_avformat_init_output@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_init_output@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_init_output = { 0, "avformat_init_output" };
__asm__(".text\n.align 2\n.globl _avformat_init_output\n_avformat_init_output:\n\tmflr r0\n\tbcl 20, 31, Lavformat_init_output$pb\nLavformat_init_output$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_init_output-Lavformat_init_output$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_init_output-Lavformat_init_output$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_init_output() {
	__asm__(".symbol_resolver _avformat_init_output");
#if defined(__arm64__)
	return __elf_lazy_avformat_init_output;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_init_output");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_license = { 0, "avformat_license" };
extern void __elf_lazy_avformat_license(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_license\n___elf_lazy_avformat_license:\n\tadrp x16, ___elf_lazy_symbol_avformat_license@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_license@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_license = { 0, "avformat_license" };
__asm__(".text\n.align 2\n.globl _avformat_license\n_avformat_license:\n\tmflr r0\n\tbcl 20, 31, Lavformat_license$pb\nLavformat_license$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_license-Lavformat_license$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_license-Lavformat_license$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_license() {
	__asm__(".symbol_resolver _avformat_license");
#if defined(__arm64__)
	return __elf_lazy_avformat_license;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_license");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_match_stream_specifier = { 0, "avformat_match_stream_specifier" };
extern void __elf_lazy_avformat_match_stream_specifier(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_match_stream_specifier\n___elf_lazy_avformat_match_stream_specifier:\n\tadrp x16, ___elf_lazy_symbol_avformat_match_stream_specifier@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_match_stream_specifier@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_match_stream_specifier = { 0, "avformat_match_stream_specifier" };
__asm__(".text\n.align 2\n.globl _avformat_match_stream_specifier\n_avformat_match_stream_specifier:\n\tmflr r0\n\tbcl 20, 31, Lavformat_match_stream_specifier$pb\nLavformat_match_stream_specifier$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_match_stream_specifier-Lavformat_match_stream_specifier$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_match_stream_specifier-Lavformat_match_stream_specifier$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_match_stream_specifier() {
	__asm__(".symbol_resolver _avformat_match_stream_specifier");
#if defined(__arm64__)
	return __elf_lazy_avformat_match_stream_specifier;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_match_stream_specifier");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_network_deinit = { 0, "avformat_network_deinit" };
extern void __elf_lazy_avformat_network_deinit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_network_deinit\n___elf_lazy_avformat_network_deinit:\n\tadrp x16, ___elf_lazy_symbol_avformat_network_deinit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_network_deinit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_network_deinit = { 0, "avformat_network_deinit" };
__asm__(".text\n.align 2\n.globl _avformat_network_deinit\n_avformat_network_deinit:\n\tmflr r0\n\tbcl 20, 31, Lavformat_network_deinit$pb\nLavformat_network_deinit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_network_deinit-Lavformat_network_deinit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_network_deinit-Lavformat_network_deinit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_network_deinit() {
	__asm__(".symbol_resolver _avformat_network_deinit");
#if defined(__arm64__)
	return __elf_lazy_avformat_network_deinit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_network_deinit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_network_init = { 0, "avformat_network_init" };
extern void __elf_lazy_avformat_network_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_network_init\n___elf_lazy_avformat_network_init:\n\tadrp x16, ___elf_lazy_symbol_avformat_network_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_network_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_network_init = { 0, "avformat_network_init" };
__asm__(".text\n.align 2\n.globl _avformat_network_init\n_avformat_network_init:\n\tmflr r0\n\tbcl 20, 31, Lavformat_network_init$pb\nLavformat_network_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_network_init-Lavformat_network_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_network_init-Lavformat_network_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_network_init() {
	__asm__(".symbol_resolver _avformat_network_init");
#if defined(__arm64__)
	return __elf_lazy_avformat_network_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_network_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_new_stream = { 0, "avformat_new_stream" };
extern void __elf_lazy_avformat_new_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_new_stream\n___elf_lazy_avformat_new_stream:\n\tadrp x16, ___elf_lazy_symbol_avformat_new_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_new_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_new_stream = { 0, "avformat_new_stream" };
__asm__(".text\n.align 2\n.globl _avformat_new_stream\n_avformat_new_stream:\n\tmflr r0\n\tbcl 20, 31, Lavformat_new_stream$pb\nLavformat_new_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_new_stream-Lavformat_new_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_new_stream-Lavformat_new_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_new_stream() {
	__asm__(".symbol_resolver _avformat_new_stream");
#if defined(__arm64__)
	return __elf_lazy_avformat_new_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_new_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_open_input = { 0, "avformat_open_input" };
extern void __elf_lazy_avformat_open_input(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_open_input\n___elf_lazy_avformat_open_input:\n\tadrp x16, ___elf_lazy_symbol_avformat_open_input@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_open_input@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_open_input = { 0, "avformat_open_input" };
__asm__(".text\n.align 2\n.globl _avformat_open_input\n_avformat_open_input:\n\tmflr r0\n\tbcl 20, 31, Lavformat_open_input$pb\nLavformat_open_input$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_open_input-Lavformat_open_input$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_open_input-Lavformat_open_input$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_open_input() {
	__asm__(".symbol_resolver _avformat_open_input");
#if defined(__arm64__)
	return __elf_lazy_avformat_open_input;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_open_input");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_query_codec = { 0, "avformat_query_codec" };
extern void __elf_lazy_avformat_query_codec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_query_codec\n___elf_lazy_avformat_query_codec:\n\tadrp x16, ___elf_lazy_symbol_avformat_query_codec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_query_codec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_query_codec = { 0, "avformat_query_codec" };
__asm__(".text\n.align 2\n.globl _avformat_query_codec\n_avformat_query_codec:\n\tmflr r0\n\tbcl 20, 31, Lavformat_query_codec$pb\nLavformat_query_codec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_query_codec-Lavformat_query_codec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_query_codec-Lavformat_query_codec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_query_codec() {
	__asm__(".symbol_resolver _avformat_query_codec");
#if defined(__arm64__)
	return __elf_lazy_avformat_query_codec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_query_codec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_queue_attached_pictures = { 0, "avformat_queue_attached_pictures" };
extern void __elf_lazy_avformat_queue_attached_pictures(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_queue_attached_pictures\n___elf_lazy_avformat_queue_attached_pictures:\n\tadrp x16, ___elf_lazy_symbol_avformat_queue_attached_pictures@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_queue_attached_pictures@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_queue_attached_pictures = { 0, "avformat_queue_attached_pictures" };
__asm__(".text\n.align 2\n.globl _avformat_queue_attached_pictures\n_avformat_queue_attached_pictures:\n\tmflr r0\n\tbcl 20, 31, Lavformat_queue_attached_pictures$pb\nLavformat_queue_attached_pictures$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_queue_attached_pictures-Lavformat_queue_attached_pictures$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_queue_attached_pictures-Lavformat_queue_attached_pictures$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_queue_attached_pictures() {
	__asm__(".symbol_resolver _avformat_queue_attached_pictures");
#if defined(__arm64__)
	return __elf_lazy_avformat_queue_attached_pictures;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_queue_attached_pictures");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_receive_command_reply = { 0, "avformat_receive_command_reply" };
extern void __elf_lazy_avformat_receive_command_reply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_receive_command_reply\n___elf_lazy_avformat_receive_command_reply:\n\tadrp x16, ___elf_lazy_symbol_avformat_receive_command_reply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_receive_command_reply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_receive_command_reply = { 0, "avformat_receive_command_reply" };
__asm__(".text\n.align 2\n.globl _avformat_receive_command_reply\n_avformat_receive_command_reply:\n\tmflr r0\n\tbcl 20, 31, Lavformat_receive_command_reply$pb\nLavformat_receive_command_reply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_receive_command_reply-Lavformat_receive_command_reply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_receive_command_reply-Lavformat_receive_command_reply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_receive_command_reply() {
	__asm__(".symbol_resolver _avformat_receive_command_reply");
#if defined(__arm64__)
	return __elf_lazy_avformat_receive_command_reply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_receive_command_reply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_seek_file = { 0, "avformat_seek_file" };
extern void __elf_lazy_avformat_seek_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_seek_file\n___elf_lazy_avformat_seek_file:\n\tadrp x16, ___elf_lazy_symbol_avformat_seek_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_seek_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_seek_file = { 0, "avformat_seek_file" };
__asm__(".text\n.align 2\n.globl _avformat_seek_file\n_avformat_seek_file:\n\tmflr r0\n\tbcl 20, 31, Lavformat_seek_file$pb\nLavformat_seek_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_seek_file-Lavformat_seek_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_seek_file-Lavformat_seek_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_seek_file() {
	__asm__(".symbol_resolver _avformat_seek_file");
#if defined(__arm64__)
	return __elf_lazy_avformat_seek_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_seek_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_send_command = { 0, "avformat_send_command" };
extern void __elf_lazy_avformat_send_command(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_send_command\n___elf_lazy_avformat_send_command:\n\tadrp x16, ___elf_lazy_symbol_avformat_send_command@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_send_command@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_send_command = { 0, "avformat_send_command" };
__asm__(".text\n.align 2\n.globl _avformat_send_command\n_avformat_send_command:\n\tmflr r0\n\tbcl 20, 31, Lavformat_send_command$pb\nLavformat_send_command$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_send_command-Lavformat_send_command$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_send_command-Lavformat_send_command$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_send_command() {
	__asm__(".symbol_resolver _avformat_send_command");
#if defined(__arm64__)
	return __elf_lazy_avformat_send_command;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_send_command");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_add_stream = { 0, "avformat_stream_group_add_stream" };
extern void __elf_lazy_avformat_stream_group_add_stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_stream_group_add_stream\n___elf_lazy_avformat_stream_group_add_stream:\n\tadrp x16, ___elf_lazy_symbol_avformat_stream_group_add_stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_stream_group_add_stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_add_stream = { 0, "avformat_stream_group_add_stream" };
__asm__(".text\n.align 2\n.globl _avformat_stream_group_add_stream\n_avformat_stream_group_add_stream:\n\tmflr r0\n\tbcl 20, 31, Lavformat_stream_group_add_stream$pb\nLavformat_stream_group_add_stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_stream_group_add_stream-Lavformat_stream_group_add_stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_stream_group_add_stream-Lavformat_stream_group_add_stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_stream_group_add_stream() {
	__asm__(".symbol_resolver _avformat_stream_group_add_stream");
#if defined(__arm64__)
	return __elf_lazy_avformat_stream_group_add_stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_stream_group_add_stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_create = { 0, "avformat_stream_group_create" };
extern void __elf_lazy_avformat_stream_group_create(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_stream_group_create\n___elf_lazy_avformat_stream_group_create:\n\tadrp x16, ___elf_lazy_symbol_avformat_stream_group_create@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_stream_group_create@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_create = { 0, "avformat_stream_group_create" };
__asm__(".text\n.align 2\n.globl _avformat_stream_group_create\n_avformat_stream_group_create:\n\tmflr r0\n\tbcl 20, 31, Lavformat_stream_group_create$pb\nLavformat_stream_group_create$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_stream_group_create-Lavformat_stream_group_create$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_stream_group_create-Lavformat_stream_group_create$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_stream_group_create() {
	__asm__(".symbol_resolver _avformat_stream_group_create");
#if defined(__arm64__)
	return __elf_lazy_avformat_stream_group_create;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_stream_group_create");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_name = { 0, "avformat_stream_group_name" };
extern void __elf_lazy_avformat_stream_group_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_stream_group_name\n___elf_lazy_avformat_stream_group_name:\n\tadrp x16, ___elf_lazy_symbol_avformat_stream_group_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_stream_group_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_stream_group_name = { 0, "avformat_stream_group_name" };
__asm__(".text\n.align 2\n.globl _avformat_stream_group_name\n_avformat_stream_group_name:\n\tmflr r0\n\tbcl 20, 31, Lavformat_stream_group_name$pb\nLavformat_stream_group_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_stream_group_name-Lavformat_stream_group_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_stream_group_name-Lavformat_stream_group_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_stream_group_name() {
	__asm__(".symbol_resolver _avformat_stream_group_name");
#if defined(__arm64__)
	return __elf_lazy_avformat_stream_group_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_stream_group_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_transfer_internal_stream_timing_info = { 0, "avformat_transfer_internal_stream_timing_info" };
extern void __elf_lazy_avformat_transfer_internal_stream_timing_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_transfer_internal_stream_timing_info\n___elf_lazy_avformat_transfer_internal_stream_timing_info:\n\tadrp x16, ___elf_lazy_symbol_avformat_transfer_internal_stream_timing_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_transfer_internal_stream_timing_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_transfer_internal_stream_timing_info = { 0, "avformat_transfer_internal_stream_timing_info" };
__asm__(".text\n.align 2\n.globl _avformat_transfer_internal_stream_timing_info\n_avformat_transfer_internal_stream_timing_info:\n\tmflr r0\n\tbcl 20, 31, Lavformat_transfer_internal_stream_timing_info$pb\nLavformat_transfer_internal_stream_timing_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_transfer_internal_stream_timing_info-Lavformat_transfer_internal_stream_timing_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_transfer_internal_stream_timing_info-Lavformat_transfer_internal_stream_timing_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_transfer_internal_stream_timing_info() {
	__asm__(".symbol_resolver _avformat_transfer_internal_stream_timing_info");
#if defined(__arm64__)
	return __elf_lazy_avformat_transfer_internal_stream_timing_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_transfer_internal_stream_timing_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_version = { 0, "avformat_version" };
extern void __elf_lazy_avformat_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_version\n___elf_lazy_avformat_version:\n\tadrp x16, ___elf_lazy_symbol_avformat_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_version = { 0, "avformat_version" };
__asm__(".text\n.align 2\n.globl _avformat_version\n_avformat_version:\n\tmflr r0\n\tbcl 20, 31, Lavformat_version$pb\nLavformat_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_version-Lavformat_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_version-Lavformat_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_version() {
	__asm__(".symbol_resolver _avformat_version");
#if defined(__arm64__)
	return __elf_lazy_avformat_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_write_header = { 0, "avformat_write_header" };
extern void __elf_lazy_avformat_write_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avformat_write_header\n___elf_lazy_avformat_write_header:\n\tadrp x16, ___elf_lazy_symbol_avformat_write_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avformat_write_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avformat_write_header = { 0, "avformat_write_header" };
__asm__(".text\n.align 2\n.globl _avformat_write_header\n_avformat_write_header:\n\tmflr r0\n\tbcl 20, 31, Lavformat_write_header$pb\nLavformat_write_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avformat_write_header-Lavformat_write_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avformat_write_header-Lavformat_write_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avformat_write_header() {
	__asm__(".symbol_resolver _avformat_write_header");
#if defined(__arm64__)
	return __elf_lazy_avformat_write_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avformat_write_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_accept = { 0, "avio_accept" };
extern void __elf_lazy_avio_accept(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_accept\n___elf_lazy_avio_accept:\n\tadrp x16, ___elf_lazy_symbol_avio_accept@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_accept@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_accept = { 0, "avio_accept" };
__asm__(".text\n.align 2\n.globl _avio_accept\n_avio_accept:\n\tmflr r0\n\tbcl 20, 31, Lavio_accept$pb\nLavio_accept$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_accept-Lavio_accept$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_accept-Lavio_accept$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_accept() {
	__asm__(".symbol_resolver _avio_accept");
#if defined(__arm64__)
	return __elf_lazy_avio_accept;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_accept");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_alloc_context = { 0, "avio_alloc_context" };
extern void __elf_lazy_avio_alloc_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_alloc_context\n___elf_lazy_avio_alloc_context:\n\tadrp x16, ___elf_lazy_symbol_avio_alloc_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_alloc_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_alloc_context = { 0, "avio_alloc_context" };
__asm__(".text\n.align 2\n.globl _avio_alloc_context\n_avio_alloc_context:\n\tmflr r0\n\tbcl 20, 31, Lavio_alloc_context$pb\nLavio_alloc_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_alloc_context-Lavio_alloc_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_alloc_context-Lavio_alloc_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_alloc_context() {
	__asm__(".symbol_resolver _avio_alloc_context");
#if defined(__arm64__)
	return __elf_lazy_avio_alloc_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_alloc_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_check = { 0, "avio_check" };
extern void __elf_lazy_avio_check(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_check\n___elf_lazy_avio_check:\n\tadrp x16, ___elf_lazy_symbol_avio_check@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_check@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_check = { 0, "avio_check" };
__asm__(".text\n.align 2\n.globl _avio_check\n_avio_check:\n\tmflr r0\n\tbcl 20, 31, Lavio_check$pb\nLavio_check$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_check-Lavio_check$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_check-Lavio_check$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_check() {
	__asm__(".symbol_resolver _avio_check");
#if defined(__arm64__)
	return __elf_lazy_avio_check;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_check");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close = { 0, "avio_close" };
extern void __elf_lazy_avio_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_close\n___elf_lazy_avio_close:\n\tadrp x16, ___elf_lazy_symbol_avio_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close = { 0, "avio_close" };
__asm__(".text\n.align 2\n.globl _avio_close\n_avio_close:\n\tmflr r0\n\tbcl 20, 31, Lavio_close$pb\nLavio_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_close-Lavio_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_close-Lavio_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_close() {
	__asm__(".symbol_resolver _avio_close");
#if defined(__arm64__)
	return __elf_lazy_avio_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close_dir = { 0, "avio_close_dir" };
extern void __elf_lazy_avio_close_dir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_close_dir\n___elf_lazy_avio_close_dir:\n\tadrp x16, ___elf_lazy_symbol_avio_close_dir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_close_dir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close_dir = { 0, "avio_close_dir" };
__asm__(".text\n.align 2\n.globl _avio_close_dir\n_avio_close_dir:\n\tmflr r0\n\tbcl 20, 31, Lavio_close_dir$pb\nLavio_close_dir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_close_dir-Lavio_close_dir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_close_dir-Lavio_close_dir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_close_dir() {
	__asm__(".symbol_resolver _avio_close_dir");
#if defined(__arm64__)
	return __elf_lazy_avio_close_dir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_close_dir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close_dyn_buf = { 0, "avio_close_dyn_buf" };
extern void __elf_lazy_avio_close_dyn_buf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_close_dyn_buf\n___elf_lazy_avio_close_dyn_buf:\n\tadrp x16, ___elf_lazy_symbol_avio_close_dyn_buf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_close_dyn_buf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_close_dyn_buf = { 0, "avio_close_dyn_buf" };
__asm__(".text\n.align 2\n.globl _avio_close_dyn_buf\n_avio_close_dyn_buf:\n\tmflr r0\n\tbcl 20, 31, Lavio_close_dyn_buf$pb\nLavio_close_dyn_buf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_close_dyn_buf-Lavio_close_dyn_buf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_close_dyn_buf-Lavio_close_dyn_buf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_close_dyn_buf() {
	__asm__(".symbol_resolver _avio_close_dyn_buf");
#if defined(__arm64__)
	return __elf_lazy_avio_close_dyn_buf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_close_dyn_buf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_closep = { 0, "avio_closep" };
extern void __elf_lazy_avio_closep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_closep\n___elf_lazy_avio_closep:\n\tadrp x16, ___elf_lazy_symbol_avio_closep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_closep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_closep = { 0, "avio_closep" };
__asm__(".text\n.align 2\n.globl _avio_closep\n_avio_closep:\n\tmflr r0\n\tbcl 20, 31, Lavio_closep$pb\nLavio_closep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_closep-Lavio_closep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_closep-Lavio_closep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_closep() {
	__asm__(".symbol_resolver _avio_closep");
#if defined(__arm64__)
	return __elf_lazy_avio_closep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_closep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_context_free = { 0, "avio_context_free" };
extern void __elf_lazy_avio_context_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_context_free\n___elf_lazy_avio_context_free:\n\tadrp x16, ___elf_lazy_symbol_avio_context_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_context_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_context_free = { 0, "avio_context_free" };
__asm__(".text\n.align 2\n.globl _avio_context_free\n_avio_context_free:\n\tmflr r0\n\tbcl 20, 31, Lavio_context_free$pb\nLavio_context_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_context_free-Lavio_context_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_context_free-Lavio_context_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_context_free() {
	__asm__(".symbol_resolver _avio_context_free");
#if defined(__arm64__)
	return __elf_lazy_avio_context_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_context_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_enum_protocols = { 0, "avio_enum_protocols" };
extern void __elf_lazy_avio_enum_protocols(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_enum_protocols\n___elf_lazy_avio_enum_protocols:\n\tadrp x16, ___elf_lazy_symbol_avio_enum_protocols@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_enum_protocols@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_enum_protocols = { 0, "avio_enum_protocols" };
__asm__(".text\n.align 2\n.globl _avio_enum_protocols\n_avio_enum_protocols:\n\tmflr r0\n\tbcl 20, 31, Lavio_enum_protocols$pb\nLavio_enum_protocols$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_enum_protocols-Lavio_enum_protocols$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_enum_protocols-Lavio_enum_protocols$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_enum_protocols() {
	__asm__(".symbol_resolver _avio_enum_protocols");
#if defined(__arm64__)
	return __elf_lazy_avio_enum_protocols;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_enum_protocols");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_feof = { 0, "avio_feof" };
extern void __elf_lazy_avio_feof(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_feof\n___elf_lazy_avio_feof:\n\tadrp x16, ___elf_lazy_symbol_avio_feof@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_feof@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_feof = { 0, "avio_feof" };
__asm__(".text\n.align 2\n.globl _avio_feof\n_avio_feof:\n\tmflr r0\n\tbcl 20, 31, Lavio_feof$pb\nLavio_feof$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_feof-Lavio_feof$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_feof-Lavio_feof$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_feof() {
	__asm__(".symbol_resolver _avio_feof");
#if defined(__arm64__)
	return __elf_lazy_avio_feof;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_feof");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_find_protocol_name = { 0, "avio_find_protocol_name" };
extern void __elf_lazy_avio_find_protocol_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_find_protocol_name\n___elf_lazy_avio_find_protocol_name:\n\tadrp x16, ___elf_lazy_symbol_avio_find_protocol_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_find_protocol_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_find_protocol_name = { 0, "avio_find_protocol_name" };
__asm__(".text\n.align 2\n.globl _avio_find_protocol_name\n_avio_find_protocol_name:\n\tmflr r0\n\tbcl 20, 31, Lavio_find_protocol_name$pb\nLavio_find_protocol_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_find_protocol_name-Lavio_find_protocol_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_find_protocol_name-Lavio_find_protocol_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_find_protocol_name() {
	__asm__(".symbol_resolver _avio_find_protocol_name");
#if defined(__arm64__)
	return __elf_lazy_avio_find_protocol_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_find_protocol_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_flush = { 0, "avio_flush" };
extern void __elf_lazy_avio_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_flush\n___elf_lazy_avio_flush:\n\tadrp x16, ___elf_lazy_symbol_avio_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_flush = { 0, "avio_flush" };
__asm__(".text\n.align 2\n.globl _avio_flush\n_avio_flush:\n\tmflr r0\n\tbcl 20, 31, Lavio_flush$pb\nLavio_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_flush-Lavio_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_flush-Lavio_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_flush() {
	__asm__(".symbol_resolver _avio_flush");
#if defined(__arm64__)
	return __elf_lazy_avio_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_free_directory_entry = { 0, "avio_free_directory_entry" };
extern void __elf_lazy_avio_free_directory_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_free_directory_entry\n___elf_lazy_avio_free_directory_entry:\n\tadrp x16, ___elf_lazy_symbol_avio_free_directory_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_free_directory_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_free_directory_entry = { 0, "avio_free_directory_entry" };
__asm__(".text\n.align 2\n.globl _avio_free_directory_entry\n_avio_free_directory_entry:\n\tmflr r0\n\tbcl 20, 31, Lavio_free_directory_entry$pb\nLavio_free_directory_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_free_directory_entry-Lavio_free_directory_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_free_directory_entry-Lavio_free_directory_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_free_directory_entry() {
	__asm__(".symbol_resolver _avio_free_directory_entry");
#if defined(__arm64__)
	return __elf_lazy_avio_free_directory_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_free_directory_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_dyn_buf = { 0, "avio_get_dyn_buf" };
extern void __elf_lazy_avio_get_dyn_buf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_get_dyn_buf\n___elf_lazy_avio_get_dyn_buf:\n\tadrp x16, ___elf_lazy_symbol_avio_get_dyn_buf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_get_dyn_buf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_dyn_buf = { 0, "avio_get_dyn_buf" };
__asm__(".text\n.align 2\n.globl _avio_get_dyn_buf\n_avio_get_dyn_buf:\n\tmflr r0\n\tbcl 20, 31, Lavio_get_dyn_buf$pb\nLavio_get_dyn_buf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_get_dyn_buf-Lavio_get_dyn_buf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_get_dyn_buf-Lavio_get_dyn_buf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_get_dyn_buf() {
	__asm__(".symbol_resolver _avio_get_dyn_buf");
#if defined(__arm64__)
	return __elf_lazy_avio_get_dyn_buf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_get_dyn_buf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str = { 0, "avio_get_str" };
extern void __elf_lazy_avio_get_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_get_str\n___elf_lazy_avio_get_str:\n\tadrp x16, ___elf_lazy_symbol_avio_get_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_get_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str = { 0, "avio_get_str" };
__asm__(".text\n.align 2\n.globl _avio_get_str\n_avio_get_str:\n\tmflr r0\n\tbcl 20, 31, Lavio_get_str$pb\nLavio_get_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_get_str-Lavio_get_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_get_str-Lavio_get_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_get_str() {
	__asm__(".symbol_resolver _avio_get_str");
#if defined(__arm64__)
	return __elf_lazy_avio_get_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_get_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str16be = { 0, "avio_get_str16be" };
extern void __elf_lazy_avio_get_str16be(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_get_str16be\n___elf_lazy_avio_get_str16be:\n\tadrp x16, ___elf_lazy_symbol_avio_get_str16be@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_get_str16be@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str16be = { 0, "avio_get_str16be" };
__asm__(".text\n.align 2\n.globl _avio_get_str16be\n_avio_get_str16be:\n\tmflr r0\n\tbcl 20, 31, Lavio_get_str16be$pb\nLavio_get_str16be$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_get_str16be-Lavio_get_str16be$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_get_str16be-Lavio_get_str16be$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_get_str16be() {
	__asm__(".symbol_resolver _avio_get_str16be");
#if defined(__arm64__)
	return __elf_lazy_avio_get_str16be;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_get_str16be");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str16le = { 0, "avio_get_str16le" };
extern void __elf_lazy_avio_get_str16le(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_get_str16le\n___elf_lazy_avio_get_str16le:\n\tadrp x16, ___elf_lazy_symbol_avio_get_str16le@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_get_str16le@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_get_str16le = { 0, "avio_get_str16le" };
__asm__(".text\n.align 2\n.globl _avio_get_str16le\n_avio_get_str16le:\n\tmflr r0\n\tbcl 20, 31, Lavio_get_str16le$pb\nLavio_get_str16le$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_get_str16le-Lavio_get_str16le$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_get_str16le-Lavio_get_str16le$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_get_str16le() {
	__asm__(".symbol_resolver _avio_get_str16le");
#if defined(__arm64__)
	return __elf_lazy_avio_get_str16le;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_get_str16le");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_handshake = { 0, "avio_handshake" };
extern void __elf_lazy_avio_handshake(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_handshake\n___elf_lazy_avio_handshake:\n\tadrp x16, ___elf_lazy_symbol_avio_handshake@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_handshake@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_handshake = { 0, "avio_handshake" };
__asm__(".text\n.align 2\n.globl _avio_handshake\n_avio_handshake:\n\tmflr r0\n\tbcl 20, 31, Lavio_handshake$pb\nLavio_handshake$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_handshake-Lavio_handshake$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_handshake-Lavio_handshake$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_handshake() {
	__asm__(".symbol_resolver _avio_handshake");
#if defined(__arm64__)
	return __elf_lazy_avio_handshake;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_handshake");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open = { 0, "avio_open" };
extern void __elf_lazy_avio_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_open\n___elf_lazy_avio_open:\n\tadrp x16, ___elf_lazy_symbol_avio_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open = { 0, "avio_open" };
__asm__(".text\n.align 2\n.globl _avio_open\n_avio_open:\n\tmflr r0\n\tbcl 20, 31, Lavio_open$pb\nLavio_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_open-Lavio_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_open-Lavio_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_open() {
	__asm__(".symbol_resolver _avio_open");
#if defined(__arm64__)
	return __elf_lazy_avio_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open2 = { 0, "avio_open2" };
extern void __elf_lazy_avio_open2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_open2\n___elf_lazy_avio_open2:\n\tadrp x16, ___elf_lazy_symbol_avio_open2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_open2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open2 = { 0, "avio_open2" };
__asm__(".text\n.align 2\n.globl _avio_open2\n_avio_open2:\n\tmflr r0\n\tbcl 20, 31, Lavio_open2$pb\nLavio_open2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_open2-Lavio_open2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_open2-Lavio_open2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_open2() {
	__asm__(".symbol_resolver _avio_open2");
#if defined(__arm64__)
	return __elf_lazy_avio_open2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_open2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open_dir = { 0, "avio_open_dir" };
extern void __elf_lazy_avio_open_dir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_open_dir\n___elf_lazy_avio_open_dir:\n\tadrp x16, ___elf_lazy_symbol_avio_open_dir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_open_dir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open_dir = { 0, "avio_open_dir" };
__asm__(".text\n.align 2\n.globl _avio_open_dir\n_avio_open_dir:\n\tmflr r0\n\tbcl 20, 31, Lavio_open_dir$pb\nLavio_open_dir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_open_dir-Lavio_open_dir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_open_dir-Lavio_open_dir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_open_dir() {
	__asm__(".symbol_resolver _avio_open_dir");
#if defined(__arm64__)
	return __elf_lazy_avio_open_dir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_open_dir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open_dyn_buf = { 0, "avio_open_dyn_buf" };
extern void __elf_lazy_avio_open_dyn_buf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_open_dyn_buf\n___elf_lazy_avio_open_dyn_buf:\n\tadrp x16, ___elf_lazy_symbol_avio_open_dyn_buf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_open_dyn_buf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_open_dyn_buf = { 0, "avio_open_dyn_buf" };
__asm__(".text\n.align 2\n.globl _avio_open_dyn_buf\n_avio_open_dyn_buf:\n\tmflr r0\n\tbcl 20, 31, Lavio_open_dyn_buf$pb\nLavio_open_dyn_buf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_open_dyn_buf-Lavio_open_dyn_buf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_open_dyn_buf-Lavio_open_dyn_buf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_open_dyn_buf() {
	__asm__(".symbol_resolver _avio_open_dyn_buf");
#if defined(__arm64__)
	return __elf_lazy_avio_open_dyn_buf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_open_dyn_buf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_pause = { 0, "avio_pause" };
extern void __elf_lazy_avio_pause(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_pause\n___elf_lazy_avio_pause:\n\tadrp x16, ___elf_lazy_symbol_avio_pause@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_pause@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_pause = { 0, "avio_pause" };
__asm__(".text\n.align 2\n.globl _avio_pause\n_avio_pause:\n\tmflr r0\n\tbcl 20, 31, Lavio_pause$pb\nLavio_pause$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_pause-Lavio_pause$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_pause-Lavio_pause$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_pause() {
	__asm__(".symbol_resolver _avio_pause");
#if defined(__arm64__)
	return __elf_lazy_avio_pause;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_pause");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_print_string_array = { 0, "avio_print_string_array" };
extern void __elf_lazy_avio_print_string_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_print_string_array\n___elf_lazy_avio_print_string_array:\n\tadrp x16, ___elf_lazy_symbol_avio_print_string_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_print_string_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_print_string_array = { 0, "avio_print_string_array" };
__asm__(".text\n.align 2\n.globl _avio_print_string_array\n_avio_print_string_array:\n\tmflr r0\n\tbcl 20, 31, Lavio_print_string_array$pb\nLavio_print_string_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_print_string_array-Lavio_print_string_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_print_string_array-Lavio_print_string_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_print_string_array() {
	__asm__(".symbol_resolver _avio_print_string_array");
#if defined(__arm64__)
	return __elf_lazy_avio_print_string_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_print_string_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_printf = { 0, "avio_printf" };
extern void __elf_lazy_avio_printf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_printf\n___elf_lazy_avio_printf:\n\tadrp x16, ___elf_lazy_symbol_avio_printf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_printf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_printf = { 0, "avio_printf" };
__asm__(".text\n.align 2\n.globl _avio_printf\n_avio_printf:\n\tmflr r0\n\tbcl 20, 31, Lavio_printf$pb\nLavio_printf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_printf-Lavio_printf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_printf-Lavio_printf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_printf() {
	__asm__(".symbol_resolver _avio_printf");
#if defined(__arm64__)
	return __elf_lazy_avio_printf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_printf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_protocol_get_class = { 0, "avio_protocol_get_class" };
extern void __elf_lazy_avio_protocol_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_protocol_get_class\n___elf_lazy_avio_protocol_get_class:\n\tadrp x16, ___elf_lazy_symbol_avio_protocol_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_protocol_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_protocol_get_class = { 0, "avio_protocol_get_class" };
__asm__(".text\n.align 2\n.globl _avio_protocol_get_class\n_avio_protocol_get_class:\n\tmflr r0\n\tbcl 20, 31, Lavio_protocol_get_class$pb\nLavio_protocol_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_protocol_get_class-Lavio_protocol_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_protocol_get_class-Lavio_protocol_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_protocol_get_class() {
	__asm__(".symbol_resolver _avio_protocol_get_class");
#if defined(__arm64__)
	return __elf_lazy_avio_protocol_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_protocol_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str = { 0, "avio_put_str" };
extern void __elf_lazy_avio_put_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_put_str\n___elf_lazy_avio_put_str:\n\tadrp x16, ___elf_lazy_symbol_avio_put_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_put_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str = { 0, "avio_put_str" };
__asm__(".text\n.align 2\n.globl _avio_put_str\n_avio_put_str:\n\tmflr r0\n\tbcl 20, 31, Lavio_put_str$pb\nLavio_put_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_put_str-Lavio_put_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_put_str-Lavio_put_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_put_str() {
	__asm__(".symbol_resolver _avio_put_str");
#if defined(__arm64__)
	return __elf_lazy_avio_put_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_put_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str16be = { 0, "avio_put_str16be" };
extern void __elf_lazy_avio_put_str16be(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_put_str16be\n___elf_lazy_avio_put_str16be:\n\tadrp x16, ___elf_lazy_symbol_avio_put_str16be@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_put_str16be@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str16be = { 0, "avio_put_str16be" };
__asm__(".text\n.align 2\n.globl _avio_put_str16be\n_avio_put_str16be:\n\tmflr r0\n\tbcl 20, 31, Lavio_put_str16be$pb\nLavio_put_str16be$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_put_str16be-Lavio_put_str16be$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_put_str16be-Lavio_put_str16be$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_put_str16be() {
	__asm__(".symbol_resolver _avio_put_str16be");
#if defined(__arm64__)
	return __elf_lazy_avio_put_str16be;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_put_str16be");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str16le = { 0, "avio_put_str16le" };
extern void __elf_lazy_avio_put_str16le(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_put_str16le\n___elf_lazy_avio_put_str16le:\n\tadrp x16, ___elf_lazy_symbol_avio_put_str16le@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_put_str16le@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_put_str16le = { 0, "avio_put_str16le" };
__asm__(".text\n.align 2\n.globl _avio_put_str16le\n_avio_put_str16le:\n\tmflr r0\n\tbcl 20, 31, Lavio_put_str16le$pb\nLavio_put_str16le$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_put_str16le-Lavio_put_str16le$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_put_str16le-Lavio_put_str16le$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_put_str16le() {
	__asm__(".symbol_resolver _avio_put_str16le");
#if defined(__arm64__)
	return __elf_lazy_avio_put_str16le;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_put_str16le");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_r8 = { 0, "avio_r8" };
extern void __elf_lazy_avio_r8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_r8\n___elf_lazy_avio_r8:\n\tadrp x16, ___elf_lazy_symbol_avio_r8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_r8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_r8 = { 0, "avio_r8" };
__asm__(".text\n.align 2\n.globl _avio_r8\n_avio_r8:\n\tmflr r0\n\tbcl 20, 31, Lavio_r8$pb\nLavio_r8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_r8-Lavio_r8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_r8-Lavio_r8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_r8() {
	__asm__(".symbol_resolver _avio_r8");
#if defined(__arm64__)
	return __elf_lazy_avio_r8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_r8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb16 = { 0, "avio_rb16" };
extern void __elf_lazy_avio_rb16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rb16\n___elf_lazy_avio_rb16:\n\tadrp x16, ___elf_lazy_symbol_avio_rb16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rb16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb16 = { 0, "avio_rb16" };
__asm__(".text\n.align 2\n.globl _avio_rb16\n_avio_rb16:\n\tmflr r0\n\tbcl 20, 31, Lavio_rb16$pb\nLavio_rb16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rb16-Lavio_rb16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rb16-Lavio_rb16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rb16() {
	__asm__(".symbol_resolver _avio_rb16");
#if defined(__arm64__)
	return __elf_lazy_avio_rb16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rb16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb24 = { 0, "avio_rb24" };
extern void __elf_lazy_avio_rb24(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rb24\n___elf_lazy_avio_rb24:\n\tadrp x16, ___elf_lazy_symbol_avio_rb24@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rb24@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb24 = { 0, "avio_rb24" };
__asm__(".text\n.align 2\n.globl _avio_rb24\n_avio_rb24:\n\tmflr r0\n\tbcl 20, 31, Lavio_rb24$pb\nLavio_rb24$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rb24-Lavio_rb24$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rb24-Lavio_rb24$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rb24() {
	__asm__(".symbol_resolver _avio_rb24");
#if defined(__arm64__)
	return __elf_lazy_avio_rb24;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rb24");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb32 = { 0, "avio_rb32" };
extern void __elf_lazy_avio_rb32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rb32\n___elf_lazy_avio_rb32:\n\tadrp x16, ___elf_lazy_symbol_avio_rb32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rb32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb32 = { 0, "avio_rb32" };
__asm__(".text\n.align 2\n.globl _avio_rb32\n_avio_rb32:\n\tmflr r0\n\tbcl 20, 31, Lavio_rb32$pb\nLavio_rb32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rb32-Lavio_rb32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rb32-Lavio_rb32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rb32() {
	__asm__(".symbol_resolver _avio_rb32");
#if defined(__arm64__)
	return __elf_lazy_avio_rb32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rb32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb64 = { 0, "avio_rb64" };
extern void __elf_lazy_avio_rb64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rb64\n___elf_lazy_avio_rb64:\n\tadrp x16, ___elf_lazy_symbol_avio_rb64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rb64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rb64 = { 0, "avio_rb64" };
__asm__(".text\n.align 2\n.globl _avio_rb64\n_avio_rb64:\n\tmflr r0\n\tbcl 20, 31, Lavio_rb64$pb\nLavio_rb64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rb64-Lavio_rb64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rb64-Lavio_rb64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rb64() {
	__asm__(".symbol_resolver _avio_rb64");
#if defined(__arm64__)
	return __elf_lazy_avio_rb64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rb64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read = { 0, "avio_read" };
extern void __elf_lazy_avio_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_read\n___elf_lazy_avio_read:\n\tadrp x16, ___elf_lazy_symbol_avio_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read = { 0, "avio_read" };
__asm__(".text\n.align 2\n.globl _avio_read\n_avio_read:\n\tmflr r0\n\tbcl 20, 31, Lavio_read$pb\nLavio_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_read-Lavio_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_read-Lavio_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_read() {
	__asm__(".symbol_resolver _avio_read");
#if defined(__arm64__)
	return __elf_lazy_avio_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_dir = { 0, "avio_read_dir" };
extern void __elf_lazy_avio_read_dir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_read_dir\n___elf_lazy_avio_read_dir:\n\tadrp x16, ___elf_lazy_symbol_avio_read_dir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_read_dir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_dir = { 0, "avio_read_dir" };
__asm__(".text\n.align 2\n.globl _avio_read_dir\n_avio_read_dir:\n\tmflr r0\n\tbcl 20, 31, Lavio_read_dir$pb\nLavio_read_dir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_read_dir-Lavio_read_dir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_read_dir-Lavio_read_dir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_read_dir() {
	__asm__(".symbol_resolver _avio_read_dir");
#if defined(__arm64__)
	return __elf_lazy_avio_read_dir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_read_dir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_partial = { 0, "avio_read_partial" };
extern void __elf_lazy_avio_read_partial(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_read_partial\n___elf_lazy_avio_read_partial:\n\tadrp x16, ___elf_lazy_symbol_avio_read_partial@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_read_partial@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_partial = { 0, "avio_read_partial" };
__asm__(".text\n.align 2\n.globl _avio_read_partial\n_avio_read_partial:\n\tmflr r0\n\tbcl 20, 31, Lavio_read_partial$pb\nLavio_read_partial$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_read_partial-Lavio_read_partial$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_read_partial-Lavio_read_partial$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_read_partial() {
	__asm__(".symbol_resolver _avio_read_partial");
#if defined(__arm64__)
	return __elf_lazy_avio_read_partial;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_read_partial");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_to_bprint = { 0, "avio_read_to_bprint" };
extern void __elf_lazy_avio_read_to_bprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_read_to_bprint\n___elf_lazy_avio_read_to_bprint:\n\tadrp x16, ___elf_lazy_symbol_avio_read_to_bprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_read_to_bprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_read_to_bprint = { 0, "avio_read_to_bprint" };
__asm__(".text\n.align 2\n.globl _avio_read_to_bprint\n_avio_read_to_bprint:\n\tmflr r0\n\tbcl 20, 31, Lavio_read_to_bprint$pb\nLavio_read_to_bprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_read_to_bprint-Lavio_read_to_bprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_read_to_bprint-Lavio_read_to_bprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_read_to_bprint() {
	__asm__(".symbol_resolver _avio_read_to_bprint");
#if defined(__arm64__)
	return __elf_lazy_avio_read_to_bprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_read_to_bprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl16 = { 0, "avio_rl16" };
extern void __elf_lazy_avio_rl16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rl16\n___elf_lazy_avio_rl16:\n\tadrp x16, ___elf_lazy_symbol_avio_rl16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rl16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl16 = { 0, "avio_rl16" };
__asm__(".text\n.align 2\n.globl _avio_rl16\n_avio_rl16:\n\tmflr r0\n\tbcl 20, 31, Lavio_rl16$pb\nLavio_rl16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rl16-Lavio_rl16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rl16-Lavio_rl16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rl16() {
	__asm__(".symbol_resolver _avio_rl16");
#if defined(__arm64__)
	return __elf_lazy_avio_rl16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rl16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl24 = { 0, "avio_rl24" };
extern void __elf_lazy_avio_rl24(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rl24\n___elf_lazy_avio_rl24:\n\tadrp x16, ___elf_lazy_symbol_avio_rl24@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rl24@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl24 = { 0, "avio_rl24" };
__asm__(".text\n.align 2\n.globl _avio_rl24\n_avio_rl24:\n\tmflr r0\n\tbcl 20, 31, Lavio_rl24$pb\nLavio_rl24$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rl24-Lavio_rl24$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rl24-Lavio_rl24$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rl24() {
	__asm__(".symbol_resolver _avio_rl24");
#if defined(__arm64__)
	return __elf_lazy_avio_rl24;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rl24");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl32 = { 0, "avio_rl32" };
extern void __elf_lazy_avio_rl32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rl32\n___elf_lazy_avio_rl32:\n\tadrp x16, ___elf_lazy_symbol_avio_rl32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rl32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl32 = { 0, "avio_rl32" };
__asm__(".text\n.align 2\n.globl _avio_rl32\n_avio_rl32:\n\tmflr r0\n\tbcl 20, 31, Lavio_rl32$pb\nLavio_rl32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rl32-Lavio_rl32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rl32-Lavio_rl32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rl32() {
	__asm__(".symbol_resolver _avio_rl32");
#if defined(__arm64__)
	return __elf_lazy_avio_rl32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rl32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl64 = { 0, "avio_rl64" };
extern void __elf_lazy_avio_rl64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_rl64\n___elf_lazy_avio_rl64:\n\tadrp x16, ___elf_lazy_symbol_avio_rl64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_rl64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_rl64 = { 0, "avio_rl64" };
__asm__(".text\n.align 2\n.globl _avio_rl64\n_avio_rl64:\n\tmflr r0\n\tbcl 20, 31, Lavio_rl64$pb\nLavio_rl64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_rl64-Lavio_rl64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_rl64-Lavio_rl64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_rl64() {
	__asm__(".symbol_resolver _avio_rl64");
#if defined(__arm64__)
	return __elf_lazy_avio_rl64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_rl64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_seek = { 0, "avio_seek" };
extern void __elf_lazy_avio_seek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_seek\n___elf_lazy_avio_seek:\n\tadrp x16, ___elf_lazy_symbol_avio_seek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_seek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_seek = { 0, "avio_seek" };
__asm__(".text\n.align 2\n.globl _avio_seek\n_avio_seek:\n\tmflr r0\n\tbcl 20, 31, Lavio_seek$pb\nLavio_seek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_seek-Lavio_seek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_seek-Lavio_seek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_seek() {
	__asm__(".symbol_resolver _avio_seek");
#if defined(__arm64__)
	return __elf_lazy_avio_seek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_seek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_seek_time = { 0, "avio_seek_time" };
extern void __elf_lazy_avio_seek_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_seek_time\n___elf_lazy_avio_seek_time:\n\tadrp x16, ___elf_lazy_symbol_avio_seek_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_seek_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_seek_time = { 0, "avio_seek_time" };
__asm__(".text\n.align 2\n.globl _avio_seek_time\n_avio_seek_time:\n\tmflr r0\n\tbcl 20, 31, Lavio_seek_time$pb\nLavio_seek_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_seek_time-Lavio_seek_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_seek_time-Lavio_seek_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_seek_time() {
	__asm__(".symbol_resolver _avio_seek_time");
#if defined(__arm64__)
	return __elf_lazy_avio_seek_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_seek_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_size = { 0, "avio_size" };
extern void __elf_lazy_avio_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_size\n___elf_lazy_avio_size:\n\tadrp x16, ___elf_lazy_symbol_avio_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_size = { 0, "avio_size" };
__asm__(".text\n.align 2\n.globl _avio_size\n_avio_size:\n\tmflr r0\n\tbcl 20, 31, Lavio_size$pb\nLavio_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_size-Lavio_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_size-Lavio_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_size() {
	__asm__(".symbol_resolver _avio_size");
#if defined(__arm64__)
	return __elf_lazy_avio_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_skip = { 0, "avio_skip" };
extern void __elf_lazy_avio_skip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_skip\n___elf_lazy_avio_skip:\n\tadrp x16, ___elf_lazy_symbol_avio_skip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_skip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_skip = { 0, "avio_skip" };
__asm__(".text\n.align 2\n.globl _avio_skip\n_avio_skip:\n\tmflr r0\n\tbcl 20, 31, Lavio_skip$pb\nLavio_skip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_skip-Lavio_skip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_skip-Lavio_skip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_skip() {
	__asm__(".symbol_resolver _avio_skip");
#if defined(__arm64__)
	return __elf_lazy_avio_skip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_skip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_vprintf = { 0, "avio_vprintf" };
extern void __elf_lazy_avio_vprintf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_vprintf\n___elf_lazy_avio_vprintf:\n\tadrp x16, ___elf_lazy_symbol_avio_vprintf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_vprintf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_vprintf = { 0, "avio_vprintf" };
__asm__(".text\n.align 2\n.globl _avio_vprintf\n_avio_vprintf:\n\tmflr r0\n\tbcl 20, 31, Lavio_vprintf$pb\nLavio_vprintf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_vprintf-Lavio_vprintf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_vprintf-Lavio_vprintf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_vprintf() {
	__asm__(".symbol_resolver _avio_vprintf");
#if defined(__arm64__)
	return __elf_lazy_avio_vprintf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_vprintf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_w8 = { 0, "avio_w8" };
extern void __elf_lazy_avio_w8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_w8\n___elf_lazy_avio_w8:\n\tadrp x16, ___elf_lazy_symbol_avio_w8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_w8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_w8 = { 0, "avio_w8" };
__asm__(".text\n.align 2\n.globl _avio_w8\n_avio_w8:\n\tmflr r0\n\tbcl 20, 31, Lavio_w8$pb\nLavio_w8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_w8-Lavio_w8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_w8-Lavio_w8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_w8() {
	__asm__(".symbol_resolver _avio_w8");
#if defined(__arm64__)
	return __elf_lazy_avio_w8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_w8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb16 = { 0, "avio_wb16" };
extern void __elf_lazy_avio_wb16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wb16\n___elf_lazy_avio_wb16:\n\tadrp x16, ___elf_lazy_symbol_avio_wb16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wb16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb16 = { 0, "avio_wb16" };
__asm__(".text\n.align 2\n.globl _avio_wb16\n_avio_wb16:\n\tmflr r0\n\tbcl 20, 31, Lavio_wb16$pb\nLavio_wb16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wb16-Lavio_wb16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wb16-Lavio_wb16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wb16() {
	__asm__(".symbol_resolver _avio_wb16");
#if defined(__arm64__)
	return __elf_lazy_avio_wb16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wb16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb24 = { 0, "avio_wb24" };
extern void __elf_lazy_avio_wb24(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wb24\n___elf_lazy_avio_wb24:\n\tadrp x16, ___elf_lazy_symbol_avio_wb24@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wb24@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb24 = { 0, "avio_wb24" };
__asm__(".text\n.align 2\n.globl _avio_wb24\n_avio_wb24:\n\tmflr r0\n\tbcl 20, 31, Lavio_wb24$pb\nLavio_wb24$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wb24-Lavio_wb24$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wb24-Lavio_wb24$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wb24() {
	__asm__(".symbol_resolver _avio_wb24");
#if defined(__arm64__)
	return __elf_lazy_avio_wb24;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wb24");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb32 = { 0, "avio_wb32" };
extern void __elf_lazy_avio_wb32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wb32\n___elf_lazy_avio_wb32:\n\tadrp x16, ___elf_lazy_symbol_avio_wb32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wb32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb32 = { 0, "avio_wb32" };
__asm__(".text\n.align 2\n.globl _avio_wb32\n_avio_wb32:\n\tmflr r0\n\tbcl 20, 31, Lavio_wb32$pb\nLavio_wb32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wb32-Lavio_wb32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wb32-Lavio_wb32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wb32() {
	__asm__(".symbol_resolver _avio_wb32");
#if defined(__arm64__)
	return __elf_lazy_avio_wb32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wb32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb64 = { 0, "avio_wb64" };
extern void __elf_lazy_avio_wb64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wb64\n___elf_lazy_avio_wb64:\n\tadrp x16, ___elf_lazy_symbol_avio_wb64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wb64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wb64 = { 0, "avio_wb64" };
__asm__(".text\n.align 2\n.globl _avio_wb64\n_avio_wb64:\n\tmflr r0\n\tbcl 20, 31, Lavio_wb64$pb\nLavio_wb64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wb64-Lavio_wb64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wb64-Lavio_wb64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wb64() {
	__asm__(".symbol_resolver _avio_wb64");
#if defined(__arm64__)
	return __elf_lazy_avio_wb64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wb64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl16 = { 0, "avio_wl16" };
extern void __elf_lazy_avio_wl16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wl16\n___elf_lazy_avio_wl16:\n\tadrp x16, ___elf_lazy_symbol_avio_wl16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wl16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl16 = { 0, "avio_wl16" };
__asm__(".text\n.align 2\n.globl _avio_wl16\n_avio_wl16:\n\tmflr r0\n\tbcl 20, 31, Lavio_wl16$pb\nLavio_wl16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wl16-Lavio_wl16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wl16-Lavio_wl16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wl16() {
	__asm__(".symbol_resolver _avio_wl16");
#if defined(__arm64__)
	return __elf_lazy_avio_wl16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wl16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl24 = { 0, "avio_wl24" };
extern void __elf_lazy_avio_wl24(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wl24\n___elf_lazy_avio_wl24:\n\tadrp x16, ___elf_lazy_symbol_avio_wl24@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wl24@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl24 = { 0, "avio_wl24" };
__asm__(".text\n.align 2\n.globl _avio_wl24\n_avio_wl24:\n\tmflr r0\n\tbcl 20, 31, Lavio_wl24$pb\nLavio_wl24$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wl24-Lavio_wl24$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wl24-Lavio_wl24$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wl24() {
	__asm__(".symbol_resolver _avio_wl24");
#if defined(__arm64__)
	return __elf_lazy_avio_wl24;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wl24");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl32 = { 0, "avio_wl32" };
extern void __elf_lazy_avio_wl32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wl32\n___elf_lazy_avio_wl32:\n\tadrp x16, ___elf_lazy_symbol_avio_wl32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wl32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl32 = { 0, "avio_wl32" };
__asm__(".text\n.align 2\n.globl _avio_wl32\n_avio_wl32:\n\tmflr r0\n\tbcl 20, 31, Lavio_wl32$pb\nLavio_wl32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wl32-Lavio_wl32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wl32-Lavio_wl32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wl32() {
	__asm__(".symbol_resolver _avio_wl32");
#if defined(__arm64__)
	return __elf_lazy_avio_wl32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wl32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl64 = { 0, "avio_wl64" };
extern void __elf_lazy_avio_wl64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_wl64\n___elf_lazy_avio_wl64:\n\tadrp x16, ___elf_lazy_symbol_avio_wl64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_wl64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_wl64 = { 0, "avio_wl64" };
__asm__(".text\n.align 2\n.globl _avio_wl64\n_avio_wl64:\n\tmflr r0\n\tbcl 20, 31, Lavio_wl64$pb\nLavio_wl64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_wl64-Lavio_wl64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_wl64-Lavio_wl64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_wl64() {
	__asm__(".symbol_resolver _avio_wl64");
#if defined(__arm64__)
	return __elf_lazy_avio_wl64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_wl64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_write = { 0, "avio_write" };
extern void __elf_lazy_avio_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_write\n___elf_lazy_avio_write:\n\tadrp x16, ___elf_lazy_symbol_avio_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_write = { 0, "avio_write" };
__asm__(".text\n.align 2\n.globl _avio_write\n_avio_write:\n\tmflr r0\n\tbcl 20, 31, Lavio_write$pb\nLavio_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_write-Lavio_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_write-Lavio_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_write() {
	__asm__(".symbol_resolver _avio_write");
#if defined(__arm64__)
	return __elf_lazy_avio_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_write_marker = { 0, "avio_write_marker" };
extern void __elf_lazy_avio_write_marker(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avio_write_marker\n___elf_lazy_avio_write_marker:\n\tadrp x16, ___elf_lazy_symbol_avio_write_marker@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avio_write_marker@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avio_write_marker = { 0, "avio_write_marker" };
__asm__(".text\n.align 2\n.globl _avio_write_marker\n_avio_write_marker:\n\tmflr r0\n\tbcl 20, 31, Lavio_write_marker$pb\nLavio_write_marker$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avio_write_marker-Lavio_write_marker$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avio_write_marker-Lavio_write_marker$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avio_write_marker() {
	__asm__(".symbol_resolver _avio_write_marker");
#if defined(__arm64__)
	return __elf_lazy_avio_write_marker;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avio_write_marker");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_get_packet = { 0, "avpriv_dv_get_packet" };
extern void __elf_lazy_avpriv_dv_get_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_dv_get_packet\n___elf_lazy_avpriv_dv_get_packet:\n\tadrp x16, ___elf_lazy_symbol_avpriv_dv_get_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_dv_get_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_get_packet = { 0, "avpriv_dv_get_packet" };
__asm__(".text\n.align 2\n.globl _avpriv_dv_get_packet\n_avpriv_dv_get_packet:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_dv_get_packet$pb\nLavpriv_dv_get_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_dv_get_packet-Lavpriv_dv_get_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_dv_get_packet-Lavpriv_dv_get_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_dv_get_packet() {
	__asm__(".symbol_resolver _avpriv_dv_get_packet");
#if defined(__arm64__)
	return __elf_lazy_avpriv_dv_get_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_dv_get_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_init_demux = { 0, "avpriv_dv_init_demux" };
extern void __elf_lazy_avpriv_dv_init_demux(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_dv_init_demux\n___elf_lazy_avpriv_dv_init_demux:\n\tadrp x16, ___elf_lazy_symbol_avpriv_dv_init_demux@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_dv_init_demux@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_init_demux = { 0, "avpriv_dv_init_demux" };
__asm__(".text\n.align 2\n.globl _avpriv_dv_init_demux\n_avpriv_dv_init_demux:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_dv_init_demux$pb\nLavpriv_dv_init_demux$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_dv_init_demux-Lavpriv_dv_init_demux$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_dv_init_demux-Lavpriv_dv_init_demux$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_dv_init_demux() {
	__asm__(".symbol_resolver _avpriv_dv_init_demux");
#if defined(__arm64__)
	return __elf_lazy_avpriv_dv_init_demux;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_dv_init_demux");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_produce_packet = { 0, "avpriv_dv_produce_packet" };
extern void __elf_lazy_avpriv_dv_produce_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_dv_produce_packet\n___elf_lazy_avpriv_dv_produce_packet:\n\tadrp x16, ___elf_lazy_symbol_avpriv_dv_produce_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_dv_produce_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dv_produce_packet = { 0, "avpriv_dv_produce_packet" };
__asm__(".text\n.align 2\n.globl _avpriv_dv_produce_packet\n_avpriv_dv_produce_packet:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_dv_produce_packet$pb\nLavpriv_dv_produce_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_dv_produce_packet-Lavpriv_dv_produce_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_dv_produce_packet-Lavpriv_dv_produce_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_dv_produce_packet() {
	__asm__(".symbol_resolver _avpriv_dv_produce_packet");
#if defined(__arm64__)
	return __elf_lazy_avpriv_dv_produce_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_dv_produce_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_close = { 0, "avpriv_mpegts_parse_close" };
extern void __elf_lazy_avpriv_mpegts_parse_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_mpegts_parse_close\n___elf_lazy_avpriv_mpegts_parse_close:\n\tadrp x16, ___elf_lazy_symbol_avpriv_mpegts_parse_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_mpegts_parse_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_close = { 0, "avpriv_mpegts_parse_close" };
__asm__(".text\n.align 2\n.globl _avpriv_mpegts_parse_close\n_avpriv_mpegts_parse_close:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_mpegts_parse_close$pb\nLavpriv_mpegts_parse_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_mpegts_parse_close-Lavpriv_mpegts_parse_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_mpegts_parse_close-Lavpriv_mpegts_parse_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_mpegts_parse_close() {
	__asm__(".symbol_resolver _avpriv_mpegts_parse_close");
#if defined(__arm64__)
	return __elf_lazy_avpriv_mpegts_parse_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_mpegts_parse_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_open = { 0, "avpriv_mpegts_parse_open" };
extern void __elf_lazy_avpriv_mpegts_parse_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_mpegts_parse_open\n___elf_lazy_avpriv_mpegts_parse_open:\n\tadrp x16, ___elf_lazy_symbol_avpriv_mpegts_parse_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_mpegts_parse_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_open = { 0, "avpriv_mpegts_parse_open" };
__asm__(".text\n.align 2\n.globl _avpriv_mpegts_parse_open\n_avpriv_mpegts_parse_open:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_mpegts_parse_open$pb\nLavpriv_mpegts_parse_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_mpegts_parse_open-Lavpriv_mpegts_parse_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_mpegts_parse_open-Lavpriv_mpegts_parse_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_mpegts_parse_open() {
	__asm__(".symbol_resolver _avpriv_mpegts_parse_open");
#if defined(__arm64__)
	return __elf_lazy_avpriv_mpegts_parse_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_mpegts_parse_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_packet = { 0, "avpriv_mpegts_parse_packet" };
extern void __elf_lazy_avpriv_mpegts_parse_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_mpegts_parse_packet\n___elf_lazy_avpriv_mpegts_parse_packet:\n\tadrp x16, ___elf_lazy_symbol_avpriv_mpegts_parse_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_mpegts_parse_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegts_parse_packet = { 0, "avpriv_mpegts_parse_packet" };
__asm__(".text\n.align 2\n.globl _avpriv_mpegts_parse_packet\n_avpriv_mpegts_parse_packet:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_mpegts_parse_packet$pb\nLavpriv_mpegts_parse_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_mpegts_parse_packet-Lavpriv_mpegts_parse_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_mpegts_parse_packet-Lavpriv_mpegts_parse_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_mpegts_parse_packet() {
	__asm__(".symbol_resolver _avpriv_mpegts_parse_packet");
#if defined(__arm64__)
	return __elf_lazy_avpriv_mpegts_parse_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_mpegts_parse_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_new_chapter = { 0, "avpriv_new_chapter" };
extern void __elf_lazy_avpriv_new_chapter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_new_chapter\n___elf_lazy_avpriv_new_chapter:\n\tadrp x16, ___elf_lazy_symbol_avpriv_new_chapter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_new_chapter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_new_chapter = { 0, "avpriv_new_chapter" };
__asm__(".text\n.align 2\n.globl _avpriv_new_chapter\n_avpriv_new_chapter:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_new_chapter$pb\nLavpriv_new_chapter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_new_chapter-Lavpriv_new_chapter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_new_chapter-Lavpriv_new_chapter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_new_chapter() {
	__asm__(".symbol_resolver _avpriv_new_chapter");
#if defined(__arm64__)
	return __elf_lazy_avpriv_new_chapter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_new_chapter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_register_devices = { 0, "avpriv_register_devices" };
extern void __elf_lazy_avpriv_register_devices(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_register_devices\n___elf_lazy_avpriv_register_devices:\n\tadrp x16, ___elf_lazy_symbol_avpriv_register_devices@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_register_devices@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_register_devices = { 0, "avpriv_register_devices" };
__asm__(".text\n.align 2\n.globl _avpriv_register_devices\n_avpriv_register_devices:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_register_devices$pb\nLavpriv_register_devices$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_register_devices-Lavpriv_register_devices$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_register_devices-Lavpriv_register_devices$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_register_devices() {
	__asm__(".symbol_resolver _avpriv_register_devices");
#if defined(__arm64__)
	return __elf_lazy_avpriv_register_devices;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_register_devices");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_set_pts_info = { 0, "avpriv_set_pts_info" };
extern void __elf_lazy_avpriv_set_pts_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_set_pts_info\n___elf_lazy_avpriv_set_pts_info:\n\tadrp x16, ___elf_lazy_symbol_avpriv_set_pts_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_set_pts_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_set_pts_info = { 0, "avpriv_set_pts_info" };
__asm__(".text\n.align 2\n.globl _avpriv_set_pts_info\n_avpriv_set_pts_info:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_set_pts_info$pb\nLavpriv_set_pts_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_set_pts_info-Lavpriv_set_pts_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_set_pts_info-Lavpriv_set_pts_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_set_pts_info() {
	__asm__(".symbol_resolver _avpriv_set_pts_info");
#if defined(__arm64__)
	return __elf_lazy_avpriv_set_pts_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_set_pts_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_stream_set_need_parsing = { 0, "avpriv_stream_set_need_parsing" };
extern void __elf_lazy_avpriv_stream_set_need_parsing(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_stream_set_need_parsing\n___elf_lazy_avpriv_stream_set_need_parsing:\n\tadrp x16, ___elf_lazy_symbol_avpriv_stream_set_need_parsing@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_stream_set_need_parsing@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_stream_set_need_parsing = { 0, "avpriv_stream_set_need_parsing" };
__asm__(".text\n.align 2\n.globl _avpriv_stream_set_need_parsing\n_avpriv_stream_set_need_parsing:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_stream_set_need_parsing$pb\nLavpriv_stream_set_need_parsing$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_stream_set_need_parsing-Lavpriv_stream_set_need_parsing$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_stream_set_need_parsing-Lavpriv_stream_set_need_parsing$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_stream_set_need_parsing() {
	__asm__(".symbol_resolver _avpriv_stream_set_need_parsing");
#if defined(__arm64__)
	return __elf_lazy_avpriv_stream_set_need_parsing;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_stream_set_need_parsing");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_update_cur_dts = { 0, "avpriv_update_cur_dts" };
extern void __elf_lazy_avpriv_update_cur_dts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_update_cur_dts\n___elf_lazy_avpriv_update_cur_dts:\n\tadrp x16, ___elf_lazy_symbol_avpriv_update_cur_dts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_update_cur_dts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_update_cur_dts = { 0, "avpriv_update_cur_dts" };
__asm__(".text\n.align 2\n.globl _avpriv_update_cur_dts\n_avpriv_update_cur_dts:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_update_cur_dts$pb\nLavpriv_update_cur_dts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_update_cur_dts-Lavpriv_update_cur_dts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_update_cur_dts-Lavpriv_update_cur_dts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_update_cur_dts() {
	__asm__(".symbol_resolver _avpriv_update_cur_dts");
#if defined(__arm64__)
	return __elf_lazy_avpriv_update_cur_dts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_update_cur_dts");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libavformat.so.62\"");
void* __elf_get_av_format_ffversion(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_format_ffversion");
}

