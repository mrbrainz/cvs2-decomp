/* PSP live streaming ADX/VAG audio bridge (clang o32).
 *
 * When port_psp_fast_boot == 0 and psp_snd_bridge_init(1) has been called,
 * __wrap_sd*N intercepts game sound calls to stream ADX BGM from AFS00.AFS
 * via psp_disc_read_at (64 KB ring buffer, zero full-ADX RAM load) and
 * lazily parse/play TMSND/VAG sound effects and voices via psp_snd.
 *
 * When port_psp_fast_boot != 0 or uninitialized, every __wrap_sd*N is a
 * zero-overhead no-op for headless parity mode.
 */
#ifndef PSP_SND_BRIDGE_H
#define PSP_SND_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

int  psp_snd_bridge_init(int live_audio);
void psp_snd_bridge_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SND_BRIDGE_H */
