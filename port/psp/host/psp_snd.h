/* PSP audio engine wiring psp_adx_stream + psp_vag_mix + psp_audio_hw (clang o32). */
#ifndef PSP_SND_H
#define PSP_SND_H

#include <stdint.h>
#include "psp_adx_stream.h"
#include "psp_vag_mix.h"

#ifdef __cplusplus
extern "C" {
#endif

int  psp_snd_init(int open_device);
void psp_snd_shutdown(void);

int  psp_snd_bgm_start(const char *path, int loop);
int  psp_snd_bgm_start_mem(const uint8_t *adx, uint32_t size, int loop);
int  psp_snd_bgm_start_stream(PspAdxReadFn read_fn, void *ctx, uint32_t size, int loop);
void psp_snd_bgm_stop(void);
void psp_snd_bgm_pause(int paused);
void psp_snd_bgm_set_vol(int db10);
int  psp_snd_bgm_loops(void);

int  psp_snd_vag_play(const PspVagSample *sample, int db10, int pan);
void psp_snd_vag_stop(int voice);
void psp_snd_vag_stop_all(void);

void psp_snd_set_master_vol(float gain);
void psp_snd_set_bgm_vol(float gain);
void psp_snd_set_sfx_vol(float gain);
void psp_snd_set_mono(int mono);

void psp_snd_mix_block(int16_t *dst, int frames);
void psp_snd_pcm_stats(PspPcmStats *out);
void psp_snd_pcm_stats_reset(void);
void psp_snd_report(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SND_H */
