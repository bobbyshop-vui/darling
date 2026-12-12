#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(jpeg_aritab)* __elf_get_jpeg_aritab(void);
#define jpeg_aritab (*__elf_get_jpeg_aritab())

extern __typeof(jpeg_natural_order)* __elf_get_jpeg_natural_order(void);
#define jpeg_natural_order (*__elf_get_jpeg_natural_order())



#ifdef __cplusplus
}
#endif

