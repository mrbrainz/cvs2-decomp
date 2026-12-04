#ifndef PORT_SND_H
#define PORT_SND_H
/* Host audio (host_snd.c): ADX / PS-ADPCM decode + a software mixer, SDL2 output.
   Output: 48 kHz stereo s16. PORT_HEADLESS=1 (or no SDL) opens no device: call port_snd_render. */
#include <stdint.h>

#define PORT_SND_RATE   48000
#define PORT_SND_VOICES 48   /* SPU2: 2 cores x 24 */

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
void port_snd_pump(void);              /* P155: native slice, once per flip: render and push to the host */
int  port_snd_pump_frames(int nominal, int queued, int *target);   /* P196: frames one pump renders (queued -1 = no device) */
int  port_snd_play(PortPcm *p, int db10); /* takes ownership of p->pcm; voice id or -1 */
/* gain linear, pan 0..0x7F (0x40 centre, -1 none), delay = output frames of silence first,
   max_frames > 0 cuts the voice after that many output frames, se = stopped by port_snd_stop_se. */
int  port_snd_play_ex(PortPcm *p, float gain, int pan, long delay, long max_frames, int se);
void port_snd_stop_se(void);
/* Test observer for sdRequestN(code, id, pan, prio); NULL (default) = none. */
extern void (*port_sd_request_hook)(int code, unsigned id, int pan, int prio);
/* Tamsoft SE (tmsnd*): pack = AFS01 entry image, slot 0..7. Request = record id -> seq -> tone -> VAG. */
void port_snd_set_voice_ctx(int p1_char, int p2_char, int stage_type); /* player_work/stage_type stand-in for sd*VoiceLoadN */
int  port_snd_pack_load_afs(int slot, int afs01_entry);   /* 0 ok */
int  port_snd_se_count(void);                             /* SE voices started since init (tests) */
int  port_snd_se_tracks(int slot);                        /* live SE tracks of a slot (tests) */
int  port_snd_se_tracks_id(int slot, int id);              /* live SE tracks of a slot playing record id (tests) */
void port_snd_set_cs_pause(int on);                       /* CS_Pause_Work stand-in: sdSoundServerN skips while set */
/* Read n bytes at EE vaddr from the game ELF ($PORT_ELF, else $PORT_DISC_DIR/../SLUS_202.46). 0 ok. */
int  port_elf_read(uint32_t vaddr, void *out, long n);
void port_snd_stop(int voice);
void port_snd_pause(int voice, int on);
void port_snd_set_vol(int voice, int db10);   /* CRI units: 0.1 dB, 0 = full, <= -960 silent */
int  port_snd_active(int voice);
void port_snd_set_mono(int on);
void port_snd_render(int16_t *out, int frames); /* mix frames x 2 channels */
#endif
