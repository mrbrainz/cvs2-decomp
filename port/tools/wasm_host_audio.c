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
        if (frames) SDL_PutAudioStreamData(stream, p, (int)frames * 4);
        return SDL_GetAudioStreamQueued(stream) / 4;
    }
#endif
    return -1;
}
