#!/usr/bin/env python3
"""P184: CvS2 PRO rules in the native source port (docs/pro-rules.md). Edits build copies only, never src/.

The PRO patch changes 14 game functions. For each one this script takes the matched C in the build copy of its TU
(after live_args.py and wasm_fix.py), and adds to that TU:

  <name>_vanilla   the matched function, renamed
  <name>_pro       the same body with the decoded PRO change (CHANGES below; each `old` must occur exactly once in
                   the body, or the build stops: a change that no longer applies is stale)
  <name>           a dispatcher under the real name: port_rules_pro() ? <name>_pro(...) : <name>_vanilla(...)

So every caller, and every guest function pointer the start-up fix-ups (P152) resolve to <name>, goes through the
dispatcher; with no PRO plugin enabled the vanilla body runs unchanged. The cave code of the PRO ELF
(0x37D300-0x37D637) becomes plain C in the changes. Native source port only (no PS2Recomp).

The PRO data patches (data_patches.bin of the pack) are written over the guest image after port_guest_image_init;
--patches checks that none of them covers a word the start-up fix-ups write (a function pointer, P152).

Usage: pro_rules.py SNAPSHOT_DIR        rewrite the TUs in place
       pro_rules.py --check SRC_DIR     apply to copies in memory and report (test_pro_rules.py)
       pro_rules.py --patches GUEST_FIXUPS_C DATA_PATCHES_BIN   list patched fix-up words (exit 1 if any)"""
import re
import sys

# The roll-cancel cave 0x37D300 (called first by pl_special_set 0x27453C and pl_super_set 0x2745FC): after a roll
# (pl_escape_set sets unk_14F[0] = 0x1B) a special or super costs 18 guard meter, or is not a roll cancel under 15.
# The cave ends with a0 = s2 and the caller goes on with that a0 (UNVERIFIED that s2 holds wk at every caller); the
# C passes wk.
ROLL_CANCEL = '''
void ef_pgcancel2_set(u8 *arg0, s16 arg1, s16 arg2);
static void pro_roll_cancel(PLW *wk) {
    s8 g;
    if (wk->unk_14F[0] == 0) return;
    g = wk->guard_bar;
    if (g - 15 < 0) {
        wk->unk_14F[0] = 0;
        return;
    }
    wk->guard_bar = g - 18;
    if ((s8)(g - 18) < 0) wk->guard_bar = 0;
    wk->guard_delay = (s8)240;
    gc_ctr_set(wk);
    ef_pgcancel2_set((u8 *)wk, wk->pos_x, 56);
}
'''

# (TU, function, [(old, new)], text added before the PRO bodies of that TU)
CHANGES = [
    # 0x271764: roll cancel window 3 -> 9
    ('pl_266FC0', 'pl_escape_set', [
        ('arg0->unk_1AA[1] = 3;\n        arg0->unk_1DA[0] = 3;',
         'arg0->unk_1AA[1] = 9;\n        arg0->unk_1DA[0] = 9;')], ROLL_CANCEL),
    # 0x27453C: cave 0x37D300 first
    ('pl_266FC0', 'pl_special_set', [
        ('    temp_a2 = arg0->slot;', '    pro_roll_cancel(arg0);\n    temp_a2 = arg0->slot;')], ''),
    # 0x2745FC: cave 0x37D300 first
    ('pl_266FC0', 'pl_super_set', [
        ('    temp_a2 = wk->slot;', '    pro_roll_cancel(wk);\n    temp_a2 = wk->slot;')], ''),
    # 0x2741C0, 0x27428C: tap-parry window + 7 (was + 5)
    ('pl_266FC0', 'blocking_ck', [
        ('wk->unk_1B9[4] = temp_a3 + 5;', 'wk->unk_1B9[4] = temp_a3 + 7;'),
        ('wk->unk_1B9[5] = temp_a3_2 + 5;', 'wk->unk_1B9[5] = temp_a3_2 + 7;')], ''),
    # 0x26799C, 0x2679E4: the flags swap, so P (unk_1EA[1]) gets x90 and K (unk_1EA[2]) x80
    ('pl_266FC0', 'gc_init', [
        ('if (wk->unk_1EA[1] == 1) {', 'if (wk->unk_1EA[2] == 1) {'),
        ('if (wk->unk_1EA[2] == 1) {', 'if (wk->unk_1EA[1] == 1) {')], ''),
    # jump table anon_4403 0x3D0068: GROOVE_P of the unk_1EE[2] switch takes the "= 1" arm (0x273C04)
    ('pl_266FC0', 'pl_ism_set', [
        ('    case GROOVE_P:\n        wk->unk_1EE[2] = 0;', '    case GROOVE_P:\n        wk->unk_1EE[2] = 1;')], ''),
    # 0x2987BC: after an air attack (routine_2 3) refused only while unk_1CD is 0 (was: while step is 3)
    ('pl_2960A0', 'pl_oricom_ok_ck', [
        ('((temp_a1 == 3) && (M2C_FIELD(arg0, s8 *, 7) == 3))',
         '((temp_a1 == 3) && (M2C_FIELD(arg0, u8 *, 0x1CD) == 0))')], ''),
    # 0x14BA10 -> cave 0x37D380: -5% for BAL SAG BLA CAM, +5% for KSK ZAN MAK EAG VIC. The +5% path returns with
    # a0 = sign bit and v1 = the result, so the caller's `bne a0, v1` skips the -5% (Vice too; PCSX2 2026-12-04:
    # 350 -> 367). The two only meet when the result is 0, where -5% changes nothing.
    ('dm', 'atck_calc', [
        ('    if (wk->char_id == CHAR_BAL) dm_buff = dm_buff * 95 / 100;',
         '    switch (wk->char_id) {\n'
         '    case CHAR_BAL: case CHAR_SAG: case CHAR_BLA: case CHAR_CAM:\n'
         '        dm_buff = dm_buff * 95 / 100;\n'
         '        break;\n'
         '    case CHAR_KSK: case CHAR_ZAN: case CHAR_MAK: case CHAR_EAG: case CHAR_VIC:\n'
         '        dm_buff = dm_buff * 105 / 100;\n'
         '        break;\n'
         '    }')], ''),
    # 0x14ADCC: last case, equal pos_x takes the attacker's dir (vanilla: 1)
    ('dm', 'shock_set', [
        ('    var_v1 = 1;\n    if (atk->pos_x > def->pos_x) {',
         '    if (atk->pos_x == def->pos_x) {\n'
         '        def->hit_dir = (u8)atk->dir;\n'
         '        return;\n'
         '    }\n'
         '    var_v1 = 1;\n    if (atk->pos_x > def->pos_x) {')], ''),
    # 0x14C970 -> cave 0x37D5B0, 0x14C9B8 -> cave 0x37D5E0: P1 in the corner keeps it while down (step 4/5, >= 4)
    ('dm', 'oshi_move', [
        ('if (player_work[0].dir == 1) {',
         'if (player_work[0].dir == 1 || player_work[0].step == 4 || player_work[0].step == 5) {'),
        ('if (player_work[0].dir == 0) {',
         'if (player_work[0].dir == 0 || (u32)player_work[0].step >= 4) {')], ''),
    # 0x14DC64 -> cave 0x37D580: K defence cut also with no MAX and sp_gauge > 14
    ('dm', 'dm_die_ck', [
        ('if (def->groove == GROOVE_K && def->max_timer) {',
         'if (def->groove == GROOVE_K && (def->max_timer || (u32)def->sp_gauge > 14)) {')], ''),
    # 0x16F31C: the FINEST KO voices swap
    ('dm09_16EC20', 'dm09_spko_set', [
        ('CpSnd_na_vo_Req(0x86, 8);', 'CpSnd_na_vo_Req(0x85, 8);'),
        ('CpSnd_na_vo_Req(0x85, 8);', 'CpSnd_na_vo_Req(0x86, 8);')], ''),
    # 0x2BD488, 0x2BD4AC, 0x2BD4D0: Sagat, Rugal and God Rugal keep their move-name calls
    ('pl_2BD270', 'CpSnd_pl_vo_Req', [
        ('        if (wk->char_id == CHAR_SAG && (arg1 & 0x3F) == 0x1E) {\n            arg1 = 10;\n        }\n', ''),
        ('        if (wk->char_id == CHAR_RUG && (arg1 & 0x3F) == 0x1A) {\n            arg1 = 10;\n        }\n', ''),
        ('        if (wk->char_id == CHAR_GOD && (arg1 & 0x3F) == 0x1A) {\n            arg1 = 10;\n        }\n', '')], ''),
]


class Stale(Exception):
    pass


def find_definition(text, name):
    """(start, brace, end) of the one definition of name: header start, its opening `{`, after the closing `}`."""
    hits = []
    for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b%s\s*\(' % re.escape(name), text, re.M):
        brace = text.find('{', m.end())
        semi = text.find(';', m.end())
        close = text.find(')', m.end())
        header_end = text.find('\n', close)
        # prototype: `;` right after the parameter list; K&R definitions put their `;` declarations before `{`
        if semi != -1 and semi < brace and text[close + 1:semi].strip() == '':
            continue
        end = text.find('\n}', brace)
        if brace == -1 or end == -1 or header_end == -1:
            continue
        hits.append((m.start(), brace, end + 2))
    if len(hits) != 1:
        raise Stale('%s: %d definitions' % (name, len(hits)))
    return hits[0]


def param_names(header, name):
    params = header[header.index(name + '(') + len(name) + 1:header.index(')')].strip()
    if not params or params == 'void':
        return []
    out = []
    for p in params.split(','):
        m = re.search(r'(\w+)\s*(\[[^\]]*\])?\s*$', p.strip())
        out.append(m.group(1))
    return out


def replace_all(body, changes, where):
    """Apply every (old, new) to body at once; each old must occur exactly once and none may overlap."""
    spans = []
    for old, new in changes:
        n = body.count(old)
        if n != 1:
            raise Stale('%s: %r found %d times' % (where, old, n))
        i = body.index(old)
        spans.append((i, i + len(old), new))
    spans.sort()
    for a, b in zip(spans, spans[1:]):
        if a[1] > b[0]:
            raise Stale('%s: changes overlap' % where)
    out, pos = [], 0
    for i, j, new in spans:
        out.append(body[pos:i])
        out.append(new)
        pos = j
    out.append(body[pos:])
    return ''.join(out)


def rewrite_tu(tu, text):
    """The TU with every PRO function of CHANGES split into vanilla, pro and dispatcher; text unchanged if none."""
    tail = []
    for t, name, changes, prelude in CHANGES:
        if t != tu:
            continue
        start, brace, end = find_definition(text, name)
        header, body = text[start:brace], text[brace:end]
        ret = header[:header.index(name)].strip()
        args = param_names(header, name)
        plist = header[header.index(name + '(') + len(name) + 1:header.index(')')]
        knr = bool(args) and all(re.fullmatch(r'\s*\w+\s*', p) for p in plist.split(','))   # identifier list
        proto = (ret + ' ' + name + '();') if knr else header[:header.index(')') + 1].strip() + ';'
        pro_body = replace_all(body, changes, '%s.%s' % (tu, name))
        call = '%%s(%s)' % ', '.join(args)
        if ret == 'void':
            disp = ' {\n    if (port_rules_pro()) {\n        %s;\n        return;\n    }\n    %s;\n}\n' % (
                call % (name + '_pro'), call % (name + '_vanilla'))
        else:
            disp = ' {\n    if (port_rules_pro()) return %s;\n    return %s;\n}\n' % (
                call % (name + '_pro'), call % (name + '_vanilla'))
        rename = lambda suffix: header.replace(name + '(', name + suffix + '(', 1)
        text = text[:start] + proto + '\n' + rename('_vanilla') + body + text[end:]
        tail.append(prelude + rename('_pro') + pro_body + '\n' + header.rstrip() + disp)
    if not tail:
        return text
    return (text + '\n/* P184: PRO rules (port/tools/pro_rules.py, docs/pro-rules.md) */\nint port_rules_pro(void);\n'
            + '\n'.join(tail))


def patch_overlaps(fixups_c, patches):
    """Fix-up words (calls[] and moved[] of guest_fixups.c) that any (address, length) patch touches."""
    words = {int(a, 16) for a in re.findall(r'^\s+\{0x([0-9A-F]+), [A-Za-z_]', fixups_c, re.M)}
    return sorted({w for a, n in patches for w in range(a & ~3, a + n, 4) if w in words})


def read_patches(path):
    """(address, length) of each patch in a data_patches.bin (docs/pro-rules.md)."""
    import struct
    data = open(path, 'rb').read()
    if data[:8] != b'CVS2DP\x01\x00':
        raise SystemExit('pro_rules: %s: not a data_patches.bin' % path)
    count, = struct.unpack_from('<I', data, 8)
    out, pos = [], 12
    for _ in range(count):
        addr, n = struct.unpack_from('<II', data, pos)
        out.append((addr, n))
        pos += 8 + ((n + 3) & ~3)
    return out


def tus():
    return sorted({t for t, *_ in CHANGES})


def main(argv):
    import pathlib
    if argv[0] == '--patches':
        patches = read_patches(argv[2])
        hits = patch_overlaps(open(argv[1]).read(), patches)
        print('pro_rules: %d data patches, %d bytes; %d cover a fix-up word%s' % (
            len(patches), sum(n for _, n in patches), len(hits), ''.join(' 0x%X' % w for w in hits)))
        return 1 if hits else 0
    check = argv[0] == '--check'
    directory = pathlib.Path(argv[1] if check else argv[0])
    done = 0
    for tu in tus():
        path = directory / (tu + '.c')
        old = path.read_text(errors='surrogateescape')
        try:
            new = rewrite_tu(tu, old)
        except Stale as e:
            raise SystemExit('pro_rules: %s (stale change)' % e)
        n = sum(1 for t, *_ in CHANGES if t == tu)
        done += n
        if not check:
            path.write_text(new, errors='surrogateescape')
        print('pro_rules: %s: %d functions' % (tu, n))
    print('pro_rules: %d functions with PRO variants' % done)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
