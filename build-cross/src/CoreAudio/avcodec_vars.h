#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern __typeof(av_codec_ffversion)* __elf_get_av_codec_ffversion(void);
#define av_codec_ffversion (*__elf_get_av_codec_ffversion())



#ifdef __cplusplus
}
#endif

