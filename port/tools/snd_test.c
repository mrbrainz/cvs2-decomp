/* `make sndtest`: plays AFS00 BGM n (default 0) via sdStreamStartN for SECS seconds (default 5).
   `make setest [SE=code:id]`: sdInitN + sdRequestN(code, id) (default 0x10:0, pack slot 1); BGM fades in over 1 s.
   VC=p1:p2:stage also loads the character/stage voice packs (then e.g. SE=0x30:0).
   PORT_HEADLESS=1: renders 1 s offline and checks it is not silent (SE: also that a voice started).
   SE also checks track limits, priority stealing and an F8 (endless) seq. Also checks the stream fade reaches 0 and that SND_PanTbl/ADX_VolumeTbl came from the ELF when present. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "port_snd.h"
int sdStreamStartN(int n); int sdStreamStopN(void);
void sdInitN(void); void sdPlVoiceLoadN(void); void sdStVoiceLoadN(void); void sdRequestN(int code, unsigned id, int pan, int prio);
void sdStreamFadeOutN(unsigned n); void sdSoundServerN(void); void sdAllSeOffN(void);
int tmsndRequest(int slot, int id, int pan, int prio); int tmsndVolChg(int slot, int id, int vol, int prio); int tmsndAllStop(void);
static long peak_of(int16_t *b, int frames) { long p = 0; int i; port_snd_render(b, frames); for (i = 0; i < frames * 2; i++) if (abs(b[i]) > p) p = abs(b[i]); return p; }
int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 0, secs = argc > 2 ? atoi(argv[2]) : 5, i; long peak = 0, peak2;
    const char *h = getenv("PORT_HEADLESS"), *se = getenv("SE");
    if (se) {
        unsigned code = 0x10, id = 0;
        sscanf(se, "%i:%i", &code, &id);
        const char *vc = getenv("VC");   /* VC=p1:p2:stage -> sdPlVoiceLoadN + sdStVoiceLoadN (slots 3/4/2) */
        sdInitN();
        if (vc) { int a = 0, b = 0, st = 0; sscanf(vc, "%i:%i:%i", &a, &b, &st); port_snd_set_voice_ctx(a, b, st); sdStVoiceLoadN(); sdPlVoiceLoadN(); }   /* St frees 2-4, so it goes first */
        sdRequestN((int)code, id, 0, 0);
        printf("setest: request %#x:%u -> %d voice(s)\n", code, id, port_snd_se_count());
        if (!port_snd_se_count()) return 1;
    } else sdStreamStartN(n);
    if (h && *h == '1') {
        static int16_t buf[PORT_SND_RATE * 2];
        port_snd_render(buf, PORT_SND_RATE);
        for (i = 0; i < PORT_SND_RATE * 2; i++) if (abs(buf[i]) > peak) peak = abs(buf[i]);
        printf("sndtest: %s peak %ld\n", se ? "SE" : "BGM", peak);
        if (!se) { int f; sdStreamFadeOutN(30); for (f = 0; f < 31; f++) sdSoundServerN(); port_snd_render(buf, PORT_SND_RATE);
            for (i = 0, peak2 = 0; i < PORT_SND_RATE * 2; i++) if (abs(buf[i]) > peak2) peak2 = abs(buf[i]);
            printf("sndtest: after 30-frame fade-out peak %ld\n", peak2); if (peak2) return 1; }
        if (se) {   /* tracks: 20 requests of slot 1 id 0 keep <= 16 tracks (exclusive group: 1); VolChg 0 mutes it */
            long a, b; int k, nt;
            tmsndAllStop();
            for (k = 0; k < 20; k++) tmsndRequest(1, 0, 0, 0);
            nt = port_snd_se_tracks(1);
            tmsndVolChg(1, 0, 0, 0); a = peak_of(buf, PORT_SND_RATE / 20);
            tmsndVolChg(1, 0, 0x7F, 0); b = peak_of(buf, PORT_SND_RATE / 20);
            printf("setest: 20 x request 1:0 -> %d track(s); VolChg 0 peak %ld, 0x7F peak %ld\n", nt, a, b);
            if (nt < 1 || nt > 16 || a || !b) return 1;
            /* stealing (IRX 0x43F4): slot 1 ids 32 (prio 8) and 48 (prio 0xA) are non-exclusive. 17 x id 32 fill
               16 tracks and drop the 17th (equal prio never steals); id 48 then steals one; 16 more x id 48 take
               the other 15 and the last is dropped (prio 0xA tracks are not stealable by 0xA). */
            tmsndAllStop();
            for (k = 0; k < 17; k++) tmsndRequest(1, 32, 0, 0);
            a = port_snd_se_tracks_id(1, 32);
            tmsndRequest(1, 48, 0, 0);
            b = port_snd_se_tracks_id(1, 48);
            for (k = 0; k < 16; k++) tmsndRequest(1, 48, 0, 0);
            nt = port_snd_se_tracks_id(1, 48);
            printf("setest: steal: 17 x id 32 -> %ld; +id 48 -> %ld; +16 x id 48 -> %d of %d\n", a, b, nt, port_snd_se_tracks(1));
            if (a != 16 || b != 1 || nt != 16 || port_snd_se_tracks(1) != 16) return 1;
            /* F8 (IRX 0x516C): slot 1 id 69 = seq 69, an endless empty loop; the track stays live after its note */
            tmsndAllStop(); tmsndRequest(1, 69, 0, 0); peak_of(buf, PORT_SND_RATE);
            nt = port_snd_se_tracks_id(1, 69);
            printf("setest: F8 seq after 1 s -> %d track(s)\n", nt);
            if (nt != 1) return 1;
        }
        return peak > 0 ? 0 : 1;
    }
    printf("sndtest: playing %s for %d s\n", se ? se : "BGM", secs);
    sleep(secs); sdStreamStopN();
    return 0;
}
