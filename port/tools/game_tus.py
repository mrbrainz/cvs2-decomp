#!/usr/bin/env python3
"""P161: the TUs of the wasm32 build, one per line: every tracked src/ TU that tools/candidates.py LIB does not
class as library, plus the library-classed TUs whose matched C the program needs (docs/native-port.md section 5).
Usage: game_tus.py"""
import pathlib
import sys

here = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(here.parent.parent / 'tools'))
import candidates  # noqa: E402
import live_args  # noqa: E402

# library-classed TUs holding game code the program already runs (the rest is P162)
EXTRA = ('flcreatetexturefrommemory',)


def game_tus(names, extra=EXTRA):
    return sorted(n for n in names if n in extra or not candidates.LIB.match(n))


def main():
    src = here.parent.parent / 'src'
    print('\n'.join(game_tus([f[:-2] for f in live_args.source_files(str(src))])))
    return 0


if __name__ == '__main__':
    sys.exit(main())
