#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(GifAsciiTable8x8)* __elf_get_GifAsciiTable8x8(void);
#define GifAsciiTable8x8 (*__elf_get_GifAsciiTable8x8())

extern __typeof(GifNoisyPrint)* __elf_get_GifNoisyPrint(void);
#define GifNoisyPrint (*__elf_get_GifNoisyPrint())



#ifdef __cplusplus
}
#endif

