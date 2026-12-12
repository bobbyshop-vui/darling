#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(swr_ffversion)* __elf_get_swr_ffversion(void);
#define swr_ffversion (*__elf_get_swr_ffversion())



#ifdef __cplusplus
}
#endif

