# PCSX2 DebugServer (scripted breakpoints)

**Maintained in [mrbrainz/PCSX2-MCP-macOS](https://github.com/mrbrainz/PCSX2-MCP-macOS)**
(local checkout `~/Sites/PCSX2-MCP-macOS`): same patches plus `build-macos.sh`,
`setup-macos.sh` and the `pcsx2` MCP server. Use that for new builds; the copies
here are a snapshot (2026-10-28). RE usage notes: top of docs/mechanics.md.

Patched PCSX2 v2.8.2 exposing its debugger as JSON over TCP 127.0.0.1:21512.
Client: `tools/pcsx2dbg.py`. Live RAM without the patch: `tools/pine.py`.

Source: `DebugServer.cpp/.h` from hkmodd/PCSX2-MCP (8f9bf45, 2026-03-25; repo
GPL-3.0, file header MIT), adapted to v2.8.2:
- `read8/write8/read32` → `Read8/Write8/Read32`, `valid` passed by pointer.
- `MipsStackWalk::Walk` lost its stack-top argument (backtraces less precise).
- All `CBreakPoints` mutations run via `Host::RunOnCPUThread(..., true)`, as
  pcsx2-qt's debugger does. Unpatched, `set_breakpoint` with no VM segfaulted
  (`CBreakPoints::Update` → null `Cpu->Reset()`).
- VM-only commands return `{"ok":false,"error":"no VM running"}` without a VM.
- Hooks: `DebugServer::Start()` after `ReloadPINE()` in
  `VMManager::Internal::CPUThreadInitialize`, `Stop()` in `CPUThreadShutdown`.

## Build (macOS arm64, Xcode 27.1; ~1-2 h first time)
Needs full Xcode selected (`xcode-select -p` → Xcode.app) and `nasm` (FFmpeg).
PCSX2 on macOS is x86_64 only (runs under Rosetta).

```bash
mkdir -p ~/Sites/pcsx2-dbg && cd ~/Sites/pcsx2-dbg
git clone --depth 1 --branch v2.8.2 https://github.com/PCSX2/pcsx2.git src
cd src && git apply "$REPO"/tools/pcsx2-debugserver/*.patch
mkdir -p ../work && cd ../work
bash ../src/.github/workflows/scripts/macos/build-dependencies.sh ~/Sites/pcsx2-dbg/deps
cd ../src && cmake -G Ninja -DCMAKE_PREFIX_PATH=$HOME/Sites/pcsx2-dbg/deps \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=x86_64 \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 -DDISABLE_ADVANCE_SIMD=ON \
  -DUSE_LINKED_FFMPEG=ON -DCMAKE_DISABLE_PRECOMPILE_HEADERS=ON -B build .
ninja -C build
codesign --force --deep -s - build/pcsx2-qt/PCSX2.app   # macdeployqt signing fails
```

`build-deps-xcode27.patch` (Xcode 27 vs v2.8.2's script): deployment target
11.0 → 12.0 (also passed to MoltenVK's xcodebuild), Qt `FEATURE_dup3/accept4`
off (macOS 27 SDK declares them; unusable at a 12.0 target).

## Use
- Boot the game in the patched app (not /Applications/PCSX2.app). Decline its
  update prompt: that offers v2.9.x nightly and would drop the patch.
- Breakpoints verified 2026-10-28: `0x001359D4` (in `flFlip`) hits each frame;
  step, GPR read, memory read (matches ELF/PINE) OK. `sceGsSyncV` was not hit
  in 2 s at that point in the game.
- Memory reads race the CPU thread (PCSX2/pcsx2#14589): read while paused.
