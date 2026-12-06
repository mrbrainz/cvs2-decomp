/* sceAudio output thread (psp_audio_hw.c, EABI32 psp-gcc) for the o32 mixer
 * (psp_snd.c). Every cross-ABI call takes <= 4 int/pointer arguments. */
#ifndef PSP_AUDIO_HW_H
#define PSP_AUDIO_HW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_AUDIO_FRAMES      1024   /* 64-aligned; ~23.2 ms at 44.1 kHz */
#define PSP_AUDIO_SAMPLE_RATE 44100  /* native sceAudioChReserve hardware rate */

typedef void (*PspAudioFill)(int16_t *dst, int frames);

typedef struct PspAudioHwStats {
    uint32_t fills;
    uint32_t underruns;
    uint32_t worst_fill_us;
    uint32_t total_fill_us;
    uint32_t busy_us;
    int channel;
    int running;
    int paused;
} PspAudioHwStats;

int  psp_audio_hw_start(PspAudioFill fill);
void psp_audio_hw_stop(void);
void psp_audio_hw_pause(int paused);
int  psp_audio_hw_is_paused(void);
void psp_audio_hw_lock(void);
void psp_audio_hw_unlock(void);
void psp_audio_hw_set_volume(int left, int right);
void psp_audio_hw_get_stats(PspAudioHwStats *out);
void psp_audio_hw_report(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_AUDIO_HW_H */
