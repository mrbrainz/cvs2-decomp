#!/usr/bin/env python3
"""List unmatched functions (INCLUDE_ASM in src/*.c) ranked by instruction count.

Usage: candidates.py [--max N] [--tu GLOB] [--game]
  --game  only game-code TUs (skips CRI/ADX, sce*, libc/libm, kernel, network/modem libs)
Output: <instrs> <tu> <function>"""
import argparse, fnmatch, glob, re, os

LIB = re.compile(r"^(adx|adxb|adxf|adxt|adxps2|adxsjd|adxstm|adxcrs|adxerr|adxm|adxpd|adxrna|adxamp|sj|sjcrs|sjmem|"
                 r"sjrbf|sjrmt|sjuni|sjx|sce|ps2|rna|rnacrs|lsc|htci|dvci|cvfs|ad_|ieee754|kernel|rfu000|setresult|divdi3|moddi3|muldi3|"
                 r"udivdi3|umoddi3|fixunsdfdi|floatdidf|fp|str|mem|malloc|free_1|free_3|calloc|printf|vf|vs|fi|sf|sw|"
                 r"fclose|fflush|fopen|fputc|fputs|fseek|fstat|fwalk|lseek|open|read|write|close|sbrk|kill|abort|abs|"
                 r"atan|cos|sin|tan|sqrt|pow|floor|fabs|copysign|scalbn|rint|isinf|isnan|finitef|matherr|errno|"
                 r"setlocale|mbtowc|quorem|smakebuf|swbuf|swsetup|sread|lflush|makebuff|balloc|tcp|sock|ppp|modem|"
                 r"comsif|tm|tmsnd|usbkb|fl|pl[abmv]|flps2|convert|queueinit|topthread|dintr|disableintc|crt0|assert|"
                 r"cleanup|here|dic|api|svm|lobby|send|request|lf|srd|dtr|dtx|supplement|init_11A580|pack|sprintf|kputchar|sprint)")


def instrs(path):
    return sum(1 for l in open(path) if re.match(r"\s+/\*.*\*/\s+\S", l))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--max", type=int, default=1 << 30)
    ap.add_argument("--tu", default="*")
    ap.add_argument("--game", action="store_true")
    a = ap.parse_args()
    rows = []
    for src in glob.glob("src/*.c"):
        tu = os.path.basename(src)[:-2]
        if not fnmatch.fnmatch(tu, a.tu) or (a.game and LIB.match(tu)):
            continue
        for m in re.finditer(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)", (\w+)\);', open(src).read()):
            s = f"asm/nonmatchings/{m.group(1)}/{m.group(2)}.s"
            if os.path.exists(s):
                n = instrs(s)
                if n <= a.max:
                    rows.append((n, tu, m.group(2)))
    for n, tu, fn in sorted(rows):
        print(n, tu, fn)


if __name__ == "__main__":
    main()
