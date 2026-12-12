#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(av_format_ffversion)* __elf_get_av_format_ffversion(void);
#define av_format_ffversion (*__elf_get_av_format_ffversion())



#ifdef __cplusplus
}
#endif

