#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(default_langs)* __elf_get_default_langs(void);
#define default_langs (*__elf_get_default_langs())

extern __typeof(other_types)* __elf_get_other_types(void);
#define other_types (*__elf_get_other_types())



#ifdef __cplusplus
}
#endif

