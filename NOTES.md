# NOTES.md — verified findings

## Disc (NTSC-U SLUS-20246, VER 1.01)
- Boot ELF: `SLUS_202.46` (4.85 MB), entry 0x100008. IOP modules in `MODULES/` (CRI ADX, Tamsoft sound, modem/HDD for network play).

## ELF
- **Not stripped**: .symtab has 13,902 functions + 10,172 data symbols with original names (e.g. `pl22_appear`, `pl22_win1`). No STT_FILE entries, so no per-object file list.
- Single loadable segment `main` 0x100000–0x3F1F00 (filesz), memsz to 0x56B300 (bss). `heap` starts 0x56B300.
- Extra sections: `.relmain` (relocations, 0xD6710 bytes), `.mwcats` (Metrowerks), `.reginfo`.
- Mostly plain C (only ~55 names contain `__`, mostly runtime/libs).

## Compiler
- `.comment`: **"MW MIPS C Compiler (2.4.1.01)"** = Metrowerks CodeWarrior for PS2, *not* EE-GCC.
- Libraries seen: sce libs (libcdvd etc.), CRI ADX (`ADXT_*`), GCC-built libc/fdlib pieces (`__gnu_compiled_c`).
- Flags: unknown (TBD).

## Arcade-port check
- Native EE code, not an emulator wrapper (character code e.g. `pl22_*` is compiled MIPS). Original is NAOMI (SH-4).

### Compiler binaries (user-supplied, gitignored)
- `mwcps2-2.4-001213` (decomp.me naming), extracted to `tools/compilers/mwcps2-2.4-001213/`.
- `mwccps2.exe` and `mwldps2.exe` embed **"MW MIPS C Compiler (2.4.1.01)"**, which matches the ELF `.comment` exactly.
- 32-bit Windows PE binaries; need wibo or Wine (x86) to run.
- SHA-256: mwccps2.exe 98d3fb6f…6c06294, mwldps2.exe 9d161412…40e2737, asm_r5900_elf.exe 6f215bcc…6683b3, LMGR326B.DLL bd9415ab…737e8

### Running the compiler
- `tools/mwcc.sh` → wibo 1.2.0 (`tools/bin/wibo-macos`, x86_64 Mach-O under Rosetta). **Runs natively on macOS, no Docker needed.**
- Smoke test OK: `-c -O4` on a trivial function emits an ELF32 MIPS-III relocatable. Codegen not yet compared to the game.
- Colima (vz + Rosetta) + Docker CLI also set up as a fallback (`linux/amd64` verified).
