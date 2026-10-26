#!/usr/bin/env python3
"""Inventory direct init edges in local PS2Recomp output; never copies guest code.

Stops at fl* boundaries and includes main's pre-loop callees only. Indirect
edges are intentionally not guessed: execution must stop on a missing target.
"""
import argparse
import json
import pathlib
import re

ROOTS = [0x134D00, 0x126A10, 0x144F00, 0x13C410, 0x13C050, 0x2D7C80,
         0x2D7A30,  # s79r: Main_Loop, JAL main 0x145138
         # s79r: main frame loop JALs 0x145140..0x145184 (flClear/flFlip stay boundaries)
         0x304AE0, 0x1451A0, 0x2D7BE0, 0x2D7CD0, 0x142630, 0x1451E0, 0x13C820]
# flInitialize's IOP/GS callees from its JALs 0x1350EC..0x1356F4 (the init thunk
# calls them synchronously). fl* names here are guest bodies, not host shims.
FLINIT_CALLEES = [0x106648, 0x10AC30, 0x10CD88, 0x10D260, 0x10BE30, 0x10BDF8,
                  0x107E68, 0x124020, 0x2D9680, 0x2EA090, 0x2EA190, 0x100348,
                  0x1021A0, 0x102178, 0x1038F0, 0x123750, 0x1001A8, 0x101DF8,
                  0x134460,
                  # 0x135700..0x135784: memcard/sound/ADX/pad init, VRAM clear,
                  # sceGsSyncV, sceGsSyncVCallback, flPS2InitRenderState.
                  0x2D96D0, 0x2EA120, 0x2EA1C0, 0x2D8CC0, 0x135C00, 0x100B80,
                  0x101A68, 0x1269A0]
# flPS2GetSystemMemoryHandle 0x1243B0 (JAL 0x123788) allocates via guest mflRegister.
# Indirect (JALR) targets observed by the s74r probe, source -> target. Evidence only
# for this init path; not a complete indirect closure.
INDIRECT = {
    0x2D62D0: 0x2D5CD4,  # demo_adx (s80r2, MainDemo state 9)
    0x2D62B0: 0x2D5CD4,  # demo_acc
    0x2D6290: 0x2D5CD4,  # demo_flush
    0x2D6270: 0x2D5CD4,  # ngp_check
    0x345AC0: 0x344B7C,  # auto_load10
    0x2F0750: 0x2FFBDC,  # adxm_unlock_002F0750
    0x2F06D0: 0x2FFBB4,  # adxm_lock_002F06D0
    0x2F9710: 0x2F6700,  # dvCiEntryErrFunc
    0x2F9568: 0x2F6740,  # dvCiGetInterface
    0x2FAAD0: 0x2F6700,  # htCiEntryErrFunc
    0x2FA770: 0x2F6740,  # htCiGetInterface via addDevice
    0x2FEF48: 0x2FCE24,  # SJUNI_PutChunk via ps2rna_init_psj (s77r)
    0x2FE640: 0x2FD63C,  # SJRBF_GetNumData from PS2RNA_Create+0x2d4 (s77r)
    0x2F97A0: 0x2F72C4,  # dvCiGetFileSize from cvFsGetFileSize+0x94 (s77r)
    0x2F9890: 0x2F6C84,  # dvCiOpen from cvFsOpen+0xcc (s77r)
    0x2F9A28: 0x2F700C,  # dvCiSeek from cvFsSeek+0x34 (s77r)
    0x2F9AC0: 0x2F6FA4,  # dvCiTell from cvFsTell+0x34 (s77r)
    # s77r: CreateThread entry pointers (ee_thread_t +4), not JALR edges.
    0x2F08B0: 0x2F0C98,  # adxm_safe_proc, adxm_SetupSafeThrd
    0x2F0960: 0x2F0DA8,  # adxm_vsync_proc, adxm_SetupVsyncThrd
    0x2F09E8: 0x2F0E20,  # adxm_mwidle_proc, adxm_SetupMwIdleThrd
    0x1357C0: 0x13576C,  # interrupt, sceGsSyncVCallback handler (flInitialize, s77r)
    0x2F1580: 0x3001F8,  # ADXPS2_ExecServerEx from SVM_ExecSvrFunc+0x60 (s77r)
    0x2FAA50: 0x2F71A0,  # htCiExecServer from cvFsExecServer+0x38 (s77r)
    0x2F96B0: 0x2F71A0,  # dvCiExecServer from cvFsExecServer+0x38 (s77r)
    0x2FE690: 0x2F3084,  # SJRBF_GetChunk from adxstmf_stat_exec+0x1cc (s77r)
    0x2F9AF8: 0x2F7074,  # dvCiReqRd from cvFsReqRd+0x34 (s77r)
    0x2FF7C8: 0x2F923C,  # sjx_sndcbf from DTX_ExecHndl+0x94 (s77r)
    0x2FEE18: 0x2FF87C,  # SJUNI_GetChunk from sjx_sndcbf+0xb4 (s77r)
    0x2FD090: 0x2F923C,  # ps2rna_sndcbf from DTX_ExecHndl+0x94 (s77r)
    0x2F9CE8: 0x2F7200,  # dvCiGetStat from cvFsGetStat+0x38 (s77r)
    0x2FE7D8: 0x2F2F30,  # SJRBF_PutChunk from adxstmf_stat_exec+0x78 (s77r)
    0x2FE910: 0x2F2F48,  # SJRBF_UngetChunk from adxstmf_stat_exec+0x90 (s77r)
    0x2FF728: 0x2F920C,  # sjx_rcvcbf from DTX_ExecHndl+0x64 (s77r)
    0x2FD038: 0x2F920C,  # ps2rna_rcvcbf from DTX_ExecHndl+0x64 (s77r)
    0x2FE5D0: 0x2EF8D4,  # SJRBF_Destroy from adxf_CloseSjStm+0x54 (s77r)
    0x2F99D0: 0x2F6F3C,  # dvCiClose from cvFsClose+0x3c (s77r)
    0x1238C0: 0x1237B8,  # flPS2DmaInterrupt: AddDmacHandler handler from flPS2DmaInitControl+0x68 (s79r3)
    0x2D78C0: 0x2D7AB8,  # MainInit: main_loop_jmp__50[0] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D5CB0: 0x2D7AB8,  # MainDemo: main_loop_jmp__50[1] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D6C20: 0x2D7AB8,  # MainGame: main_loop_jmp__50[2] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x151DB0: 0x2D7AB8,  # MainMenu: main_loop_jmp__50[3] 0x39A580 from main_loop_sub+0x38 (s79r3)
    0x2D78E0: 0x2D78D8,  # init_system: IndirectJump from MainInit+0x18 (s79r3)
    0x2D7900: 0x2D78D8,  # init_exit: IndirectJump from MainInit+0x18 (s79r3)
    0x2D5DB0: 0x2D5CD4,  # demo_init: IndirectCall from MainDemo+0x24 (s79r3)
    0x2D6260: 0x2D5CD4,  # demo_auto: IndirectCall from MainDemo+0x24 (s79r3)
    0x345380: 0x344B7C,  # auto_load00: IndirectJump from auto_load+0x1c (s79r3)
    0x345C50: 0x344B7C,  # auto_load14: IndirectJump from auto_load+0x1c (s79r3)
    0x3453D0: 0x344B7C,  # auto_load01: IndirectJump from auto_load+0x1c (s79r3)
    0x345450: 0x344B7C,  # auto_load02: IndirectJump from auto_load+0x1c (s79r3)
    0x345500: 0x344B7C,  # auto_load03: IndirectJump from auto_load+0x1c (s79r3)
    0x345790: 0x344B7C,  # auto_load07: IndirectJump from auto_load+0x1c (s79r3)
}
# Reached from flInitialize's tail (s74r): leaf/guest-RAM flib bodies.
GUEST_FLIB = {0x124020, 0x123750, 0x134460, 0x1243B0, 0x135C00, 0x1269A0,
              0x124290, 0x124420, 0x124430, 0x127320, 0x127790, 0x135ED0,
              0x135EE0, 0x2D8BE0, 0x2D8D30,
              # s76r: flPS2GetSystemTmpBuff, bump over state+0x3E0/0x3E4 (guest RAM).
              0x124570,
              # s76r: flPS2DmaAddQueue, guest DMA queue under DI/EI (flPS2SendRenderState_ALPHA 0x127B9C).
              0x1237F0,
              # s76r: flSetRenderState (JAL main 0x145108) and its leaf math / GS packet callees.
              0x126A10, 0x1248F0, 0x1255F0, 0x125A60, 0x1275E0, 0x127BC0, 0x127C70,
              0x127300,  # flPS2SetClearColor: one store to 0x45F150
              # s76r: flmatrMakeProjection (JAL flSetRenderState) and leaf matrix/trig
              # callees over the guest matrix tables at 0x4553F0..0x455D30.
              0x1246E0, 0x124760, 0x124840, 0x124660, 0x125C30, 0x125CB0, 0x125830,
              0x1249E0, 0x124D50,  # flmatMakeViewport / flmatMakeClipViewport (flmatrMakeViewport)
              0x12A2B0,  # flCompactClay: `return 1` (JAL AR_free_model_all 0x143F50)
              # s79r: flCreateTextureFromTIM2_2 (JAL CS_InitLoad 0x13C42C, a1=4) and its fl
              # callees: flTexture/flPalette tables, guest VRAM list (flVramControl), VIF1
              # load-image packets queued via flPS2DmaAddQueue; mode 4 returns before VRAM/DMA
              # (flPS2CreateTextureHandle 0x131A70 -> 0x131B78). flLogOut stays a boundary.
              0x2DFFE0, 0x131BA0, 0x131860, 0x133640, 0x133540, 0x1335F0, 0x133DE0,
              0x131F30, 0x131CD0, 0x133710, 0x1245E0, 0x131E10, 0x131A20,
              0x123290, 0x122F00, 0x122FA0, 0x123230, 0x134890, 0x1349E0, 0x1345A0,
              0x1345E0, 0x1344C0, 0x134570,
              # s79r: mlPADGetALL pad helpers over flpad_adr/flpad_io_map/flpad_config (guest
              # RAM): VBlankInIrq 0x13C050 -> CS_IORead JAL 0x13BCE0 -> mlPADGetALL JAL
              # 0x2D8F08/0x2D8F14/0x2D8F54. flupdate_pad_stick_dir 0x2D9500 via flPADACRConf.
              0x2D95A0, 0x2D95F0, 0x2D8F80, 0x2D9500,
              # s79r: frame loop: flBeginRender/flEndRender store flPs2State+0x3D4 (1/2);
              # flClear 0x135DC0 queues flClear_prim via flpsAddQueue 0x1260B0 (guest DMA queue).
              0x126970, 0x126980, 0x135DC0, 0x1260B0,
              # s79r: leaf vector/matrix math over guest stack/tables: flmatMakeLookAt (JAL
              # 0x143764) + flvecOuter/InnerProduct; flvecrRotTransPers, flvecApplyMat(Trans), flRoundOff.
              0x1253B0, 0x125AF0, 0x125AC0, 0x125BB0, 0x1259B0, 0x125900, 0x125CA0,
              # s79r2: flFlip 0x1358F0 (JAL main 0x14518C) and its DMA callees from asm:
              # flPS2DmaSend 0x123C70 / flPS2GIFSetDma 0x123110 end in SDK sceDmaSend;
              # flPS2DmaWait spins on flPs2GIF/VIF1Control+0x14; TmpBuffFlush; SetMaterialDmaData.
              0x1358F0, 0x123C70, 0x123110, 0x123EA0, 0x1244D0, 0x1293A0,
              # s79r3: flPS2DmaInterrupt (DMAC handler, INDIRECT): clears the busy flags
              # flPS2DmaWait spins on and sends the next queued chain via sceDmaSend.
              0x1238C0,
              # s79r3: flCreateTextureFromMemory (auto_load path): same guest-RAM callees as
              # flCreateTextureFromTIM2_2 plus PaletteConvertRECtoNATIVE.
              0x1448D0,
              # s79r3: flLock/UnlockTexture/Palette (nfReload_Texture JAL 0x13CB6C): guest
              # tables + VIF1 packets; flPS2StoreImage 0x123690 reads VRAM back through SDK
              # sceGsExecStoreImage, i.e. PS2Recomp's GS VRAM (UNVERIFIED contents).
              0x132100, 0x132160, 0x132C30, 0x132C90, 0x132220, 0x132CF0, 0x123690,
              0x134860, 0x134520, 0x123000, 0x123280, 0x1230F0, 0x123630,
              # s79r3: flReloadTexture (JAL 0x13D130): guest VRAM list + queued VIF1 upload.
              0x133230, 0x134AB0, 0x134780,
              # s79r3: flps0F00 sprite draw (JAL 0x13D144) -> flpsAddQueue; TEX0/CLAMP, colour conv.
              0x126650, 0x127ED0, 0x127DD0,
              # s79r3: rest of the flps* draw family (flps0D00 JAL 0x13FA00): queue packets only.
              0x126180, 0x1264B0, 0x127D40, 0x127D60, 0x127DA0,
              0x124300}  # s79r3: flMemcpy body for the host copy's non-RAM fallback (scratchpad)


def inventory(directory):
    files = {}
    for f in pathlib.Path(directory).glob('*_0x*.cpp'):
        name, address = f.stem.rsplit('_0x', 1)
        files[int(address, 16)] = (name, f)
    seen, boundary, pending = set(), {}, ROOTS + FLINIT_CALLEES + list(INDIRECT)
    while pending:
        address = pending.pop()
        if address in seen:
            continue
        seen.add(address)
        if address not in files:
            continue
        name, path = files[address]
        if name.startswith('fl') and address not in GUEST_FLIB:
            boundary[address] = name
            continue
        pending.extend(int(a, 16) for a in re.findall(
            r'dispatchGuestBranch\(rdram, ctx, 0x([0-9a-fA-F]+)u', path.read_text()))
        pending.extend(int(a, 16) for a in re.findall(
            r'\b\w+_0x([0-9a-fA-F]+)\(rdram, ctx, runtime\)', path.read_text()))
    return files, seen, boundary


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('generated')
    ap.add_argument('--json', action='store_true')
    args = ap.parse_args()
    _, seen, boundary = inventory(args.generated)
    if args.json:
        print(json.dumps({f'0x{a:08X}': n for a, n in sorted(boundary.items())}, indent=2))
    else:
        print(f'direct init closure: {len(seen)} addresses; {len(boundary)} flib boundaries')
        for a, name in sorted(boundary.items()):
            print(f'{name} 0x{a:08X}')


if __name__ == '__main__':
    main()
