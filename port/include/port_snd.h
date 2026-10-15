#ifndef PORT_SND_H
#define PORT_SND_H
/* Host audio (host_snd.c): ADX / PS-ADPCM decode + a software mixer, SDL2 output.
   Output: 48 kHz stereo s16. PORT_HEADLESS=1 (or no SDL) opens no device: call port_snd_render. */
#include <stdint.h>

#define PORT_SND_RATE   48000
#define PORT_SND_VOICES 16

typedef struct {
    int16_t *pcm;          /* interleaved, ch channels, owned by the voice once played */
    int ch, rate;
    long frames;           /* sample frames in pcm */
    long loop_start, loop_end; /* frames; loop_end <= 0 = no loop (loop_end exclusive) */
} PortPcm;

/* ADX (CRI type 3, 4-bit, 18-byte frames; loop from the v3 header). 0 ok, -1 bad header. */
int  port_adx_decode(const uint8_t *d, long len, PortPcm *out);
/* PS-ADPCM (16-byte frames) from off to end or the flag-1 frame. Returns frames decoded. */
long port_vag_decode(const uint8_t *bd, long off, long end, int16_t *out, long max);
/* Tamsoft pack (AFS01 entry): VAG i of the HD Vagi table -> mono PCM. 0 ok. */
int  port_pack_vag(const uint8_t *pack, long len, int i, PortPcm *out);

void port_snd_init(void);              /* opens the device once (no-op headless) */
int  port_snd_play(PortPcm *p, int db10); /* takes ownership of p->pcm; voice id or -1 */
void port_snd_stop(int voice);
void port_snd_pause(int voice, int on);
void port_snd_set_vol(int voice, int db10);   /* CRI units: 0.1 dB, 0 = full, <= -960 silent */
int  port_snd_active(int voice);
void port_snd_set_mono(int on);
void port_snd_render(int16_t *out, int frames); /* mix frames x 2 channels */
#endif
