#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_snd.h"

int ps2TamsndModuleInit(void);
int ps2CriadxModuleInit(void);
int ps2TamsndInit(void);
int ps2TamsndControll(void);
int Adx_init(void);
void *adxf_open_ck(void);
int sdSoundModeSetN(int mode);
int sdStageVoiceOffN(void);
int sdPortSoundOffN(int port);
int sdAllSoundOffN(void);

static void put32(uint8_t *p, uint32_t v) {
    int i;
    for (i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (8 * i));
}

static void fixture(uint8_t *p) {
    memset(p, 0, 192);
    put32(p, 32); put32(p + 4, 128);
    put32(p + 8, 160); put32(p + 12, 32);
    memcpy(p + 32, "IECSdaeH", 8); put32(p + 64, 48);
    memcpy(p + 80, "IECSigaV", 8); put32(p + 92, 1);
    put32(p + 96, 24); put32(p + 100, 32);
    put32(p + 104, 0); put32(p + 112, 16);
    p[108] = p[116] = 0x44; p[109] = p[117] = 0xAC; /* 44100 Hz */
}

int main(void) {
    uint8_t p[192]; PortPcm pcm; int idx, i;
    const unsigned positions[] = {4, 64, 92, 96, 100, 104, 112};
    const uint32_t invalid[] = {8, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 127, 32, 33};
    for (idx = 0; idx <= 1; idx++) {
        fixture(p);
        assert(port_pack_vag(p, sizeof p, idx, &pcm) == 0);
        assert(pcm.rate == 44100 && pcm.frames == 28);
        free(pcm.pcm);
    }
    fixture(p);
    assert(port_pack_vag(p, sizeof p, 2, &pcm) == -1);
    assert(port_pack_vag(p, sizeof p, -1, &pcm) == -1);
    assert(port_pack_vag(NULL, 32, 0, &pcm) == -1);
    for (i = 0; i < 192; i++) assert(port_pack_vag(p, i, 0, &pcm) == -1);
    for (i = 0; i < (int)(sizeof positions / sizeof positions[0]); i++) {
        fixture(p); put32(p + positions[i], invalid[i]);
        assert(port_pack_vag(p, sizeof p, 0, &pcm) == -1);
    }
    puts("host_snd: malformed Vagi bounds and inclusive max index OK");

    /* P05: test sound driver control functions */
    assert(ps2TamsndModuleInit() == 1);
    assert(ps2CriadxModuleInit() == 1);
    assert(ps2TamsndInit() == 1);
    assert(ps2TamsndControll() == 1);
    assert(Adx_init() == 1);
    assert(adxf_open_ck() != NULL);
    assert(sdSoundModeSetN(0) == 0);
    assert(sdSoundModeSetN(1) == 0);
    assert(sdStageVoiceOffN() == 0);
    assert(sdPortSoundOffN(1) == 0);
    assert(sdAllSoundOffN() == 0);
    puts("host_snd: driver wrappers and sound mode OK");
    /* P196: headless (no device) keeps the flip's exact share; at the target the correction is 0; a device that has
       drained is refilled in one push and the target rises two flips' worth, up to 4,800. */
    {
        int tg = 2400, q, n, dry = 0;
        assert(port_snd_pump_frames(801, -1, &tg) == 801 && port_snd_pump_frames(800, -1, &tg) == 800 && tg == 2400);
        assert(port_snd_pump_frames(801, 2400, &tg) == 801 && tg == 2400);
        assert(port_snd_pump_frames(801, 2400 + 32 * 16, &tg) == 801 - 32 && port_snd_pump_frames(801, 1300, &tg) == 801 + 40);
        assert(port_snd_pump_frames(801, 800, &tg) == 4000 - 800 && tg == 4000);
        tg = 4800; assert(port_snd_pump_frames(801, 0, &tg) == 4096 && tg == 4800);
        /* 30 flips a second, the device pulling 1,024 frames at a time (the stream sees 576 or 2,624 go between pushes) */
        tg = 2400; q = 2400;
        for (n = 0; n < 600; n++) { q += port_snd_pump_frames(801, q, &tg); q -= n & 1 ? 576 : 2624; if (q <= 0) { ++dry; q = 0; } }
        assert(dry <= 1 && tg > 2400 && tg <= 4800);
        /* back at 60 flips a second the target falls back to 2,400 */
        for (n = 0; n < 4000; n++) { q += port_snd_pump_frames(801, q, &tg); q -= 801; assert(q > 0); }
        assert(tg == 2400);
    }
    puts("host_snd: pump keeps the device fed at 30 flips a second and falls back at 60 OK");
    return 0;
}
