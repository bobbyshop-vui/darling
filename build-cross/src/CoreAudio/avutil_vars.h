#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(av_aes_size)* __elf_get_av_aes_size(void);
#define av_aes_size (*__elf_get_av_aes_size())

extern __typeof(av_camellia_size)* __elf_get_av_camellia_size(void);
#define av_camellia_size (*__elf_get_av_camellia_size())

extern __typeof(av_cast5_size)* __elf_get_av_cast5_size(void);
#define av_cast5_size (*__elf_get_av_cast5_size())

extern __typeof(av_md5_size)* __elf_get_av_md5_size(void);
#define av_md5_size (*__elf_get_av_md5_size())

extern __typeof(av_ripemd_size)* __elf_get_av_ripemd_size(void);
#define av_ripemd_size (*__elf_get_av_ripemd_size())

extern __typeof(av_sha512_size)* __elf_get_av_sha512_size(void);
#define av_sha512_size (*__elf_get_av_sha512_size())

extern __typeof(av_sha_size)* __elf_get_av_sha_size(void);
#define av_sha_size (*__elf_get_av_sha_size())

extern __typeof(av_tea_size)* __elf_get_av_tea_size(void);
#define av_tea_size (*__elf_get_av_tea_size())

extern __typeof(av_tree_node_size)* __elf_get_av_tree_node_size(void);
#define av_tree_node_size (*__elf_get_av_tree_node_size())

extern __typeof(av_twofish_size)* __elf_get_av_twofish_size(void);
#define av_twofish_size (*__elf_get_av_twofish_size())

extern __typeof(av_util_ffversion)* __elf_get_av_util_ffversion(void);
#define av_util_ffversion (*__elf_get_av_util_ffversion())

extern __typeof(avpriv_cga_font)* __elf_get_avpriv_cga_font(void);
#define avpriv_cga_font (*__elf_get_avpriv_cga_font())

extern __typeof(avpriv_vga16_font)* __elf_get_avpriv_vga16_font(void);
#define avpriv_vga16_font (*__elf_get_avpriv_vga16_font())



#ifdef __cplusplus
}
#endif

