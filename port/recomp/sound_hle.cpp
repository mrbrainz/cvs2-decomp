// P05: game sound driver (sd*N mid-layer, asm TU sceusbkbsetreadmode) routed into host_snd
// (port/shims/host_snd.c), replacing the guest bodies that talk to the unbound TSNDDRV/CRI IOP RPCs.
// The guest still runs its own ps2Tamsnd*/ps2Criadx*/Adx_init init (harmless, no RPC server).
// CVS2_SOUND=0 leaves every guest body in place. PORT_HEADLESS=1 mixes without opening a device.
#include "override_abi.h"
#include "disc_image.h"
#include "../tools/override_log.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>

extern "C" {
#include "port_snd.h"
void sdInitN(void);
void sdRequestN(int code, unsigned id, int pan, int prio);
void sdVolumeSet2N(int code, unsigned id, int vol);
void sdPanSetN(int code, unsigned id, int pan, int prio);
void sdRequestEnableN(void);
void sdRequestDisableN(void);
void sdAllSeOffN(void);
void sdPlVoiceLoadN(void);
void sdStVoiceLoadN(void);
void sdDemoVoiceLoadN(int n);
void sdSelVoiceLoadN(void);
void sdContVoiceLoadN(void);
void sdOpenVoiceLoadN(void);
int sdStrVolumeSetN(int v);
int sdStreamStopN(void);
int sdStreamStartN(int n);
int sdStreamPauseN(int sw);
void sdStreamFadeOutN(unsigned n);
void sdStreamFadeInN(unsigned n);
int sdVolumeSetN(int port, int vol, int n);
void sdSoundServerN(void);
int sdAllSoundOffN(void);
int sdPortSoundOffN(int port);
int sdStageVoiceOffN(void);
int sdSoundModeSetN(int mode);
void *adxf_open_ck(void);
}

namespace cvs2::recomp {
namespace {
using Fn = PS2Runtime::RecompiledFunction;
// Guest globals read by the original bodies (lb, sign-extended):
// CS_Pause_Work 0x517AD0 (sdSoundServerN 0x304AEC), player_work+0x1 / +0x5D1 0x481781 / 0x481D51
// (sdPlVoiceLoadN 0x304C84 / 0x304CD4), stage_type 0x3F2564 (sdStVoiceLoadN).
int s8(uint8_t *ram, uint32_t a) { return static_cast<int8_t>(*span(ram, a, 1)); }
void voice_ctx(uint8_t *ram) { port_snd_set_voice_ctx(s8(ram, 0x481781), s8(ram, 0x481D51), s8(ram, 0x3F2564)); }
int a(const R5900Context *c, unsigned i) { return static_cast<int32_t>(word(*c, 4 + i)); }
void ret(R5900Context *c, uint32_t v) { result(*c, v); }  // result() sets v0 and returns to ra
void note(const char *what, int v) { std::fprintf(stderr, "[snd] %s %d flip %llu se %d\n", what, v, (unsigned long long)flip_count(), port_snd_se_count()); }

#define VOID0(name, call) void h_##name(uint8_t *, R5900Context *c, PS2Runtime *) { call; ret(c, 0); }
VOID0(sdInitN, (sdInitN(), note("init", 0)))
void h_sdRequestN(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    static const bool log = [] { const char *e = std::getenv("CVS2_SOUND_LOG"); return e && *e == '1'; }();
    // P53: ra = the CpSnd_* caller; up = word at sp+0x30, CpSnd_pl_vo_Req's saved ra (0x2BD3F4); other callers' frames differ.
    if (log) { uint32_t up = 0; std::memcpy(&up, span(ram, word(*c, 29) + 0x30, 4), 4);
        std::fprintf(stderr, "[snd] req code %#x id %#x pan %d prio %d flip %llu ra %#x up %#x\n", a(c,0), a(c,1), a(c,2), a(c,3), (unsigned long long)flip_count(), word(*c, 31), up); }
    sdRequestN(a(c,0), static_cast<unsigned>(a(c,1)), a(c,2), a(c,3)); ret(c, 0);
}
VOID0(sdVolumeSet2N, sdVolumeSet2N(a(c,0), static_cast<unsigned>(a(c,1)), a(c,2)))
VOID0(sdPanSetN, sdPanSetN(a(c,0), static_cast<unsigned>(a(c,1)), a(c,2), a(c,3)))
VOID0(sdRequestEnableN, sdRequestEnableN())
VOID0(sdRequestDisableN, sdRequestDisableN())
VOID0(sdAllSeOffN, sdAllSeOffN())
VOID0(sdSelVoiceLoadN, (sdSelVoiceLoadN(), note("voice sel", 0)))
VOID0(sdContVoiceLoadN, sdContVoiceLoadN())
VOID0(sdOpenVoiceLoadN, sdOpenVoiceLoadN())
VOID0(sdDemoVoiceLoadN, sdDemoVoiceLoadN(a(c,0)))
VOID0(sdStreamFadeOutN, sdStreamFadeOutN(static_cast<unsigned>(a(c,0))))
VOID0(sdStreamFadeInN, sdStreamFadeInN(static_cast<unsigned>(a(c,0))))
#undef VOID0
#define INT(name, call) void h_##name(uint8_t *, R5900Context *c, PS2Runtime *) { ret(c, static_cast<uint32_t>(call)); }
INT(sdStrVolumeSetN, sdStrVolumeSetN(a(c,0)))
INT(sdStreamStopN, sdStreamStopN())
INT(sdStreamStartN, (note("bgm start", a(c,0)), sdStreamStartN(a(c,0))))
INT(sdStreamPauseN, sdStreamPauseN(a(c,0)))
INT(sdVolumeSetN, sdVolumeSetN(a(c,0), a(c,1), a(c,2)))
INT(sdAllSoundOffN, sdAllSoundOffN())
INT(sdPortSoundOffN, sdPortSoundOffN(a(c,0)))
INT(sdStageVoiceOffN, sdStageVoiceOffN())
INT(sdSoundModeSetN, sdSoundModeSetN(a(c,0)))
INT(adxf_open_ck, adxf_open_ck() ? 1u : 0u)
#undef INT
void h_sdPlVoiceLoadN(uint8_t *ram, R5900Context *c, PS2Runtime *) { voice_ctx(ram); sdPlVoiceLoadN(); note("voice pl", s8(ram, 0x481781) * 256 + s8(ram, 0x481D51)); ret(c, 0); }
void h_sdStVoiceLoadN(uint8_t *ram, R5900Context *c, PS2Runtime *) { voice_ctx(ram); sdStVoiceLoadN(); note("voice st", s8(ram, 0x3F2564)); ret(c, 0); }
void h_sdSoundServerN(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    port_snd_set_cs_pause(s8(ram, 0x517AD0));
    sdSoundServerN(); ret(c, 0);
}
struct Binding { uint32_t address; Fn fn; };
const Binding bindings[] = {   // addresses: config/symbol_addrs.txt
    CVS2_OVR(0x003045B0, h_sdInitN),          CVS2_OVR(0x00304640, h_sdRequestDisableN), CVS2_OVR(0x00304650, h_sdRequestEnableN),
    CVS2_OVR(0x00304660, h_sdRequestN),       CVS2_OVR(0x003046E0, h_sdStreamStartN),    CVS2_OVR(0x00304780, h_sdStreamPauseN),
    CVS2_OVR(0x003047B0, h_sdAllSoundOffN),   CVS2_OVR(0x003047C0, h_sdPortSoundOffN),   CVS2_OVR(0x00304800, h_sdAllSeOffN),
    CVS2_OVR(0x00304810, h_sdStreamStopN),    CVS2_OVR(0x00304850, h_sdVolumeSetN),      CVS2_OVR(0x003048D0, h_sdVolumeSet2N),
    CVS2_OVR(0x00304950, h_sdStageVoiceOffN), CVS2_OVR(0x00304980, h_sdStrVolumeSetN),   CVS2_OVR(0x00304A20, h_sdSoundModeSetN),
    CVS2_OVR(0x00304A60, h_sdPanSetN),        CVS2_OVR(0x00304AE0, h_sdSoundServerN),    CVS2_OVR(0x00304B30, h_sdStreamFadeOutN),
    CVS2_OVR(0x00304BB0, h_sdStreamFadeInN),  CVS2_OVR(0x00304C60, h_sdPlVoiceLoadN),    CVS2_OVR(0x00304D30, h_sdStVoiceLoadN),
    CVS2_OVR(0x00304DC0, h_sdSelVoiceLoadN),  CVS2_OVR(0x00304E30, h_sdContVoiceLoadN),  CVS2_OVR(0x00304EA0, h_sdOpenVoiceLoadN),
    CVS2_OVR(0x00304F10, h_sdDemoVoiceLoadN), CVS2_OVR(0x00305AC0, h_adxf_open_ck),
};
}
// disc_root: the probe's CD root (contains PS2/AFS0x.AFS and SLUS_202.46). Returns bindings installed.
int install_sound(PS2Runtime &runtime, const char *disc_root) {
    const char *e = std::getenv("CVS2_SOUND");
    if (e && *e == '0') return 0;
    // P97: from a disc image the shims default to iso:/PS2 and iso:/SLUS_202.46 (PORT_DISC_IMAGE, port_iso.h).
    const bool image = disc_root && is_disc_image(disc_root);
    if (disc_root && !image && !std::getenv("PORT_DISC_DIR")) setenv("PORT_DISC_DIR", (std::string(disc_root) + "/PS2").c_str(), 1);
    if (disc_root && !image && !std::getenv("PORT_ELF")) setenv("PORT_ELF", (std::string(disc_root) + "/SLUS_202.46").c_str(), 1);
    int n = 0;
    for (auto &b : bindings) n += runtime.replaceFunction(b.address, b.fn) ? 1 : 0;
    set_sound_hle(n > 0);
    return n;
}
}
