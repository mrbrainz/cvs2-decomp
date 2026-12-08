# Draft issues for m2c, decomp-permuter and objdiff (D50)

**Drafts only. None of these has been posted.** The maintainer decides on each one. Before posting, search the tracker
for duplicates, test against the tool's latest version, and say that the findings come from AI-assisted work.

Versions used: m2c 708d2d2, decomp-permuter 8556c81, objdiff-cli 3.8.2. Every example was run on 2026-12-08, unless marked
otherwise. Background: [mwcc-findings.md](mwcc-findings.md).

## 1. objdiff: some `.NON_MATCHING` functions count as matched (bug)

**Title:** MIPS: `.NON_MATCHING` is missed when the base object also has an undefined symbol with the same name

> On the base side, objdiff drops a function that has a `NAME.NON_MATCHING` marker, so included asm does not count as
> matched. `ArchMips::new` finds the function with `object.symbol_by_name(prefix)`, which returns the first symbol of that
> name.
>
> Objects made by mwccgap can hold two symbols with that name: an undefined one, from a C call earlier in the file, and
> the real one. If the undefined one comes first, it is dropped instead, and the asm function scores 100%.
>
> ```
> 21: 00000000     0 NOTYPE  GLOBAL DEFAULT  UND flSetRenderState
> 26: 00000000  1968 FUNC    GLOBAL DEFAULT   17 flSetRenderState
> 56: 00000000  1960 OBJECT  GLOBAL DEFAULT   17 flSetRenderState.NON_MATCHING
> ```
>
> In our project 81 asm functions have such a pair. The 45 with the undefined symbol first all score 100%. The 36 with the
> defined symbol first are all handled correctly.
>
> Suggested fix: ignore every symbol with that name, or skip undefined ones. I can test a patch.

## 2. decomp-permuter: old-style definitions break the candidate (bug)

**Title:** Functions with K&R definitions are reduced to invalid declarations

> When the permuter strips other functions from `base.c`, a K&R definition becomes a declaration that still has its
> parameter names. That is not valid C.
>
> Input, with `f` as the target:
>
> ```c
> int g(a, b) int *a; int b; { return *a + b; }
> int f(int *x) { return g(x, 2); }
> ```
>
> Output of `ast_util.normalize_ast` and `to_c`:
>
> ```c
> int g(a, b);
> int f(int *x)
> {
>   return g(x, 2);
> }
> ```
>
> `int g();` would be right. Our workaround is to rewrite those definitions by hand before each run.

## 3. decomp-permuter: a pass that adds and removes `return;` (idea)

**Title:** New pass: add or remove `return;` at the end of a block in void functions

> With MWCC for PS2 (2.4.1), a `return;` that does nothing, at the end of an inner block, can change delay slots in other
> parts of the function. Deleting one such `return;` from a matched 206-instruction function moves instructions in a loop
> far above it. `return;` against `break;` in `switch` cases also matters.
>
> I found no pass that adds a `return;`. A small script that only added or removed `return;` and reordered
> declarations solved 22 of our near misses. (From project notes; not re-run.)

## 4. m2c: let the user say which registers a call keeps (feature)

**Title:** Per-function clobber lists, for compilers that know what a static callee writes

> MWCC keeps values in caller-saved registers across a call to a `static` function it has already compiled. m2c assumes
> every call clobbers them all.
>
> ```
> glabel caller
> addiu $sp, $sp, -0x10
> paddub $t5, $a0, $zero
> sq $ra, 0x0($sp)
> jal helper
>  addiu $a0, $zero, 0x1
> jal use
>  paddub $a0, $t5, $zero
> lq $ra, 0x0($sp)
> jr $ra
>  addiu $sp, $sp, 0x10
> ```
>
> With `-t mipsee-mwcc-c` and the context `void helper(int); void use(void *);` the result is
> `use(M2C_ERROR(/* Read from unset register $t5 */))`. The right answer is `use(arg0)`.
>
> If the register is `$v0`, the result is worse. Without context m2c prints `use(helper(1))`, which looks fine and is
> wrong.
>
> We use a small patch that reads a JSON map from function name to the registers it writes. It fixes the `$t5` case. It
> does not fix `$v0`, which should also survive when the context says the callee returns `void`. Would you take a
> command-line option for this? The patch is `tools/m2c-call-clobbers.patch` in our repo.

## 5. m2c: keep the rest of the context after a syntax error (feature)

**Title:** Option to skip a context declaration that does not parse

> One declaration that m2c cannot parse in `--context` stops the run (`Syntax error when parsing C context`). With
> generated contexts this is common: it hit 79 of our 399 files. (From project notes; not re-run.)
>
> We drop the top-level statement at the reported line and try again, up to 25 times. An option to do that inside m2c,
> with a warning for each skipped statement, would help projects that build contexts by script.
