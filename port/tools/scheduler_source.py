#!/usr/bin/env python3
"""Extract matched game_move_sub verbatim for the orchestration-only harness.

Avoid linking unrelated body.c functions or maintaining a copied scheduler.
Only source C is copied; src/ remains read-only. Fail if the matched body disappears.
Optional argv[3]: comma list of callees left unredirected (verified real bodies);
an entry name=alias is real but renamed (the slice also links the src copy);
argv[4]: new name for the scheduler copy so the all-doubles harness stays intact.
"""
import pathlib
import sys

source = pathlib.Path(sys.argv[1]).read_text()
start = source.index('void game_move_sub(void) {')
opening = source.index('{', start)
depth = 1
end = opening + 1
while depth:
    if source[end] == '{':
        depth += 1
    elif source[end] == '}':
        depth -= 1
    end += 1
preamble = '''/* Generated matched scheduler; direct callees are explicit test doubles. */
#include "common.h"
#include "plw.h"
void player_move(void), oshi_move(void), check(void), plt_move(void);
void ScrollMainMove(void), camera_move(s32), fog_move(void);
void stage_set_move(void), Hitck_move(s32), Work_move(s32);
void suv_disp_timer(void), SerifuMove(void);
'''
# Keep contract doubles isolated if Match supplies new real bodies concurrently.
names = ['player_move', 'oshi_move', 'check', 'plt_move', 'ScrollMainMove', 'camera_move', 'fog_move', 'stage_set_move', 'Hitck_move', 'suv_disp_timer', 'SerifuMove']
entries = list(filter(None, sys.argv[3].split(','))) if len(sys.argv) > 3 else []
aliases = dict(e.split('=', 1) for e in entries if '=' in e)
real = set(e.split('=', 1)[0] for e in entries)
if real - set(names):
    sys.exit('unknown real callee: %s' % ', '.join(sorted(real - set(names))))
redirects = ''.join('#define %s contract_%s\n' % (name, name) for name in names if name not in real)
redirects += ''.join('#define %s %s\n' % kv for kv in sorted(aliases.items()))
if len(sys.argv) > 4:
    redirects += '#define game_move_sub %s\n' % sys.argv[4]
pathlib.Path(sys.argv[2]).write_text(redirects + preamble + source[start:end] + '\n')
