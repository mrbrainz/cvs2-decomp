/* P155: the host side of the module's audio import (port/shims/host_snd.c port_snd_pump): once per flip the module
 * pushes 48 kHz stereo S16 frames rendered by its mixer; this queues them on an SDL3 device stream (compiled in with
 * -DPORT_HAVE_SDL3_GPU, i.e. when SDL3 is installed; no callback, so the module is never entered from the audio
 * thread) and answers with the frames still queued, which paces the module's next push. PORT_HEADLESS=1 or no SDL3:
 * no device, answer -1. PORT_SND_PCM_OUT=FILE also appends every pushed frame (raw s16le stereo 48 kHz) for tests. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"

#ifdef PORT_HAVE_SDL3_GPU
#include <SDL3/SDL.h>
static SDL_AudioStream *stream;

/* P196 PORT_SND_STATS=1: every 5 s of host time, on stderr: pushes, frames pushed, the fewest frames still queued when
   a push arrived, the pushes that found the queue empty (the device ran dry before it: an audible gap) and the
   longest time between pushes. */
static void snd_stats(uint32_t frames) {
    static int on = -1;
    static Uint64 t0, last;
    static long pushes, pushed, dry, total_dry;
    static int qmin = 1 << 30;
    static double gap_max;
    Uint64 now;
    int q;
    if (on < 0) { const char *v = getenv("PORT_SND_STATS"); on = v && *v == '1'; }
    if (!on) return;
    now = SDL_GetTicksNS();
    q = SDL_GetAudioStreamQueued(stream) / 4;
    if (!t0) t0 = last = now;
    else {
        double gap = (now - last) / 1e6;
        if (gap > gap_max) gap_max = gap;
        if (q == 0) { ++dry; ++total_dry; }
    }
    if (q < qmin) qmin = q;
    last = now; ++pushes; pushed += frames;
    if (now - t0 >= 5000000000ull) {
        fprintf(stderr, "[snd-host] %ld pushes, %ld frames, queued min %d, dry %ld (total %ld), longest gap %.1f ms\n",
                pushes, pushed, qmin, dry, total_dry, gap_max);
        t0 = now; pushes = pushed = dry = 0; qmin = 1 << 30; gap_max = 0;
    }
}
#endif

int32_t nh_snd_push(uint32_t pcm, uint32_t frames) {
    static int init;
    static FILE *capture;
    const uint8_t *p;
    if ((uint64_t)pcm + (uint64_t)frames * 4 > nh_mem_size()) { fprintf(stderr, "[snd-host] push outside memory\n"); abort(); }
    p = nh_mem() + pcm;
    if (!init) {
        const char *out = getenv("PORT_SND_PCM_OUT"), *h = getenv("PORT_HEADLESS");
        init = 1;
        if (out && *out && !(capture = fopen(out, "wb"))) fprintf(stderr, "[snd-host] cannot write %s\n", out);
#ifdef PORT_HAVE_SDL3_GPU
        if (!(h && *h == '1')) {
            SDL_AudioSpec want = { SDL_AUDIO_S16, 2, 48000 };
            if (!SDL_InitSubSystem(SDL_INIT_AUDIO) ||
                !(stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &want, NULL, NULL)))
                fprintf(stderr, "[snd-host] SDL audio: %s\n", SDL_GetError());
            else SDL_ResumeAudioStreamDevice(stream);
        }
#else
        (void)h;
#endif
    }
    if (capture && frames) fwrite(p, 4, frames, capture);
#ifdef PORT_HAVE_SDL3_GPU
    if (stream) {
        snd_stats(frames);
        if (frames) SDL_PutAudioStreamData(stream, p, (int)frames * 4);
        return SDL_GetAudioStreamQueued(stream) / 4;
    }
#endif
    return -1;
}
