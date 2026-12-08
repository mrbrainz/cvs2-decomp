# What we learned matching MWCC for PS2

For anyone matching code from the Metrowerks PS2 compiler. The game is Capcom vs. SNK 2: 11,424 game functions, all built
from C to the same bytes as the disc. Much of the matching was done with AI models; the full build was always the check.

- **Compiler:** MW MIPS C Compiler 2.4.1.01, package `mwcps2-2.4-001213`, flags `-O3,p`, run with wibo. Other versions were
  not tested.
- **Reproduced** means the small C on this page was compiled on 2026-12-08 and gave the result shown. The asm below comes from that C,
  not from the game.
- **Seen** means it was found while matching the named function. The general rule may be narrower than we state.
- **UNVERIFIED** means we have no clean test.

A matching spelling shows what the compiler accepts. It does not prove what the original source said.

## Quick lookup

| You see | Try |
|---|---|
| Same code, registers swapped | [Order of local declarations](#declaration-order-changes-registers) |
| Temporaries start at `a2`, yours at `a0`, near a float-to-int cast | [Seeded compile](#one-file-can-change-the-next-files-registers) |
| Float arguments loaded in an odd order | [Look at the function before it](#the-previous-function-can-reorder-float-arguments) |
| `bnez; div; break 0,7` | [`divbyzerocheck`](#divide-by-zero-checks-are-read-at-the-closing-brace) |
| A value kept in `v0` or `t5` across a call | [Make the callee `static`, above the caller](#a-static-callee-above-its-caller-frees-registers) |
| A dead copy of an instruction after a branch, or a move in the wrong delay slot | [Add or remove `return;`](#one-return-can-move-delay-slots-elsewhere) |
| `slti at` where you get `slti v1` | [`> N-1` instead of `>= N`](#small-spellings-that-change-code) |

## Basics

- **`paddub rd, rs, zero` is a plain register move.** It does not mean 64-bit or 128-bit types. Reproduced:
  `int f(int a) { return a; }` gives `jr ra; paddub v0,a0,zero`.
- **`-O4` turns on intrinsics.** `abs(x)` becomes `slt/neg/movz`; at `-O3,p` it stays a call. Reproduced. A real
  `jal abs` in the target rules out plain `-O4` (`atck_dist_calc`, `tools/flagtests/`).
- **The `,p` matters.** It gives the `blez` loop guard and the short-loop `nop`s (seen: `count_byte_kana_buf`).

## One file can change the next file's registers

The compiler keeps a mask of the registers used by its own runtime-helper calls and never clears it. If several files are
compiled by one `mwccps2.exe` process, a `double` operation in one file leaves `a0` and `a1` marked as used for every
file after it. Later float-to-int casts then keep temporaries out of `a0` and `a1`.

Reproduced with these two files:

```c
/* seed.c */
double seed(double a, double b) { return a + b; }

/* v.c */
struct S { float f; int a, b, c, d; };
void nxt(void);
extern struct S s, t, u;
int conv(void) {
    struct S *p = &s;
    nxt();
    p->a = t.a + u.a * t.b + (u.b ^ t.c) * (u.c - t.d);
    p->b = u.c * t.a - u.b;
    return (int)p->f;
}
```

| Command | Temporaries in `conv` |
|---|---|
| `mwccps2 -O3,p -c v.c` | `v0 v1 a0 a1 a2 a3 t0` |
| `mwccps2 -O3,p -c -o out/ seed.c v.c` | `v0 v1 a2 a3 t0 t1 t2` |

- The original build behaved like the second line. We compile 402 files that way, each after a one-line seed file
  (`tools/mwcc_seeded.py`). 60 of 61 stuck functions then matched with ordinary casts.
- Write `(s32)x`. An explicit `fptosi(x)` call does not get the same treatment (seen).
- The mask is at VA `0x5355C8` in this `mwccps2.exe`. Details: NOTES.md, "`helper_use_regs[0]` leak".

## The previous function can reorder float arguments

The parser does not clear one byte (`hascall`) in the node of a float literal, so it holds whatever the heap had there
before. Arguments whose byte is not zero are loaded first. So an unrelated function earlier in the file can change the
load order in the next one.

Reproduced. Delete the empty function and the order changes:

```c
void z(float, float, float, float);
void a(void) {}                                  /* delete this line */
void f(void) { z(1.5f, 2.5f, 3.5f, 4.5f); }
```

| File | Order of loads in `f` |
|---|---|
| with `a` | `f14 f12 f13 f15` |
| without `a` | `f12 f13 f14 f15` |

- When matching one function breaks the next one, change the spelling of the neighbour. An extra cast or a `double`
  literal moves the nodes (seen: `CS_PauseInit`, fixed in `draw_mado`).
- A decomp.me scratch has no real preceding function, so it can show a false mismatch or a false match.
- Details, with compiler addresses: NOTES.md, "float-literal `hascall` garbage".

## Declaration order changes registers

Moving local declarations around, with no other change, can change many instructions. Reproduced on matched functions,
trying up to 12 random orders each:

| Function | Locals | Instructions | Changed diff lines per order |
|---|---:|---:|---|
| `CS_IORead` | 10 | 210 | 46 to 250 |
| `cpChangePaletteFromMemory` | 5 | 78 | 14 to 30 |
| `pls07_move` | 2 | 64 | 28 (the only other order) |
| `stg_tblrevs_calc` | 5 | 39 | 0 or 22 |
| `esel_init_sub` | 6 | 206 | 0 to 54 |

So if only registers differ, permute the declarations by script before anything else. If that fails, look at which values
share a variable:

- `x = x + y` can leave the result in a new temporary. `x += y` keeps x's register (seen in a register trace of
  `oshi_check`).
- Reusing one variable for two values, or splitting one variable in two, moves registers (seen in many functions).
- Colouring takes the lowest free register. Small functions colour later temporaries first and declared variables last
  (seen in register traces of a few functions; UNVERIFIED as a general rule).

## A `static` callee above its caller frees registers

For a `static` function already compiled in the same file, the compiler knows which registers it writes. A caller can
then keep a value in `v0` or a `t` register across the call. Reproduced:

```c
extern int cnt;
void use(void *p);
static void helper(int n) { cnt += n; }
void caller(void *p) { helper(1); use(p); }
```

| `helper` is | `p` is kept in | Stack frame |
|---|---|---|
| `static`, defined above | `v0` | 16 bytes |
| not `static`, defined above | `s0` | 32 bytes |
| `static`, defined below | `s0` | 32 bytes |

- Match callees first. A callee that is still included asm gives the compiler nothing to work with.
- If the symbol table says LOCAL, make the function `static`.
- Decompilers misread this. m2c takes the saved `v0` for a return value: `use(helper(1))`. Three functions were stuck
  one instruction away for that reason (`es_read7`, `if_read7`, `sw_read7`, commit 52d81788).

## Divide-by-zero checks are read at the closing brace

`#pragma divbyzerocheck on` adds `bnez; div; break 0,7`. The setting that counts is the one in force at the end of the
function, not at the division. Reproduced:

| Where the pragmas are | Check emitted |
|---|---|
| `on` before the function, `off` after it | yes |
| `on` inside the body, `off` after the function | yes |
| `on` before the division, `off` after it, both inside the body | **no** |
| `on` before the function, `off` inside the body | **no** |

So one function has it for all its divisions or for none. Our sources put `on` inside the body only because our splice
tool drops lines above the function header. The compiler does not need that.

## One `return;` can move delay slots elsewhere

An explicit `return;` at the end of an inner block can change how delay slots are filled across the whole function. In
`esel_init_sub` (commit b4bbfcc8) the last statement of the innermost block is a `return;` that does nothing. Reproduced
by deleting it:

- a compare far above it gains a dead duplicate instruction;
- in a loop, a `paddub a0,s2,zero` moves from a branch delay slot to the call's delay slot.

Two sessions had treated those as two separate problems. If you see either, try a `return;` at the end of each inner
block, one at a time, and try removing the ones you have. When it applies is UNVERIFIED: a `return;` as the very last
statement of the function changes nothing in `esel_init_sub`, but it has helped in other functions.

The opposite also happens. A `return 0;` inside an inner block just before the function's own `return 0;` adds an extra
exit path. Reproduced, and it was the fix for three functions (commit 23268300).

## Old-style definitions for callers that pass nothing

Some original callers pass fewer arguments than the function takes. With a prototype in scope that is an error
(`function call 'f()' does not match`). An old-style definition makes no prototype, so the caller compiles unchanged.
Reproduced:

```c
int f(p) int *p; { return *p; }
void caller(void) { f(); }
```

In the sources: `atck_reset` in `src/em_184520.c`. This beats adding an argument the caller never set. `int f();` above
the caller and a normal definition below it also compiles.

## Small spellings that change code

| C | Code | Status |
|---|---|---|
| `if (a >= 0x29)` / `if (a > 0x28)` | `slti v1,a0,41` / `slti at,a0,41` | Reproduced; `pl01_sp30` |
| `a != 1` / `(a == 1) ^ 1` | `xori; sltu` / `xori; sltiu; xori` | Reproduced; `ratio_sel_team_check` |
| `*a = *b` (three floats) / field by field | loads `f2 f1 f0`, then stores / one register, in pairs | Reproduced; `efct03_mov` |
| `break;` / `return;` in `switch` cases | changes delay slots in the compare chain | Seen: `win_2000`, `dm08_id04` |
| `(u8 *)p + i * 2` / `(s32)p + i * 2` | swaps the operands of `addu` | Seen |
| `u16` cast / `& 0xFFFF` | the mask loads `0xFFFF` and uses `and` | Seen: `Sjis2Jis` |

## A method for near misses

1. Fix the facts first: argument counts, callee prototypes, signedness, table strides. Most "register" problems in old
   drafts were really one of these.
2. Compile inside the real file. A function on its own has no static callees, no seed and no previous function.
3. Let a script try small changes: add or remove each `return;`, and permute declarations. Such passes over stored
   drafts found 22 matches (2026-11-05).
4. Then use decomp-permuter. It solved 5 of our last 10. Treat a zero score as a hint: find the smallest real change in
   it and drop the junk.
5. Reject fakes: empty `if` blocks, invented arguments, reads past a variable.
6. Trust only the full build. Our function-level diff called wrong code a match when a relocation named another symbol,
   when a jump table differed, and four times when one branch byte differed.

Tool changes that would have helped are described in [mwcc-upstream-issues.md](mwcc-upstream-issues.md).
