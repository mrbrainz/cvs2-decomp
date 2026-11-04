"""Hard bounds around MWCC (wibo) so a bad draft or a wedged process cannot hang the host.

- unresolved_calls: reject a draft that calls an identifier nothing declares, before MWCC starts.
- stuck_wibo / refuse_if_stuck: wibo processes in uninterruptible state U cannot be killed (only a
  restart clears them); refuse new compiles and name the PIDs instead of queueing another hang.
- run_bounded: run a command in its own process group; on timeout SIGTERM, then SIGKILL, the whole group.
"""
import os
import xplat
import re
import signal
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
_KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'else', 'do', 'case', 'defined', 'typeof',
             'void', 'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'struct',
             'union', 'enum', 'static', 'extern', 'const', 'volatile', 'goto', 'asm', '__asm', 'M2C_ERROR'}
_header_cache = {}


def _strip(code):
    code = re.sub(r'/\*.*?\*/', ' ', code, flags=re.S)
    code = re.sub(r'//[^\n]*', ' ', code)
    return re.sub(r'"(?:\\.|[^"\\])*"', '""', code)


def header_text(root=ROOT):
    """Concatenated include/**/*.h text (cached per root)."""
    root = Path(root)
    if root not in _header_cache:
        parts = []
        for h in sorted((root / 'include').rglob('*.h')):
            try:
                parts.append(h.read_text(errors='replace'))
            except OSError:
                pass
        _header_cache[root] = _strip('\n'.join(parts))
    return _header_cache[root]


_PRIMS = {'void', 'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'const', 'volatile',
          'static', 'extern', 'struct', 'union', 'enum', 'register', 'return', 'else', 'goto', 'case', 'default',
          'if', 'while', 'for', 'do', 'switch', 'sizeof', 'typedef', 'break', 'continue'}
_DATA = re.compile(r'(?<![\w.>])((?:D|jtbl|lbl)_[0-9A-Fa-f]{6,8})\b(?!\s*\()')
_DECL = re.compile(r'^[ \t]*(?:(?:const|volatile|static|extern|register)\s+)*([A-Z][A-Za-z0-9_]*)\b(?:\s+|\s*\*+\s*)[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=|;|,|\))', re.M)


_PARAM = re.compile(r'[(,]\s*(?:const\s+)?([A-Z][A-Za-z0-9_]*)\b\s*\*+\s*[A-Za-z_]\w*\s*[,)]')
_type_home = {}


def _type_header(t, root=ROOT):
    """Basename of the project header that typedefs/defines type t (None = not in a header)."""
    key = (Path(root), t)
    if key not in _type_home:
        home = None
        for h in sorted((Path(root) / 'include').rglob('*.h')):
            try:
                text = _strip(h.read_text(errors='replace'))
            except OSError:
                continue
            if re.search(rf'\}}\s*{t}\s*;|\btypedef\b[^;{{}}]*\b{t}\s*;|\b(?:struct|union|enum)\s+{t}\b', text):
                home = h.name
                break
        _type_home[key] = home
    return _type_home[key]


def _includes_reach(text, home, root=ROOT):
    """True if some #include "x.h" in text is, or transitively includes, header `home`."""
    seen, todo = set(), re.findall(r'#\s*include\s*"([^"]+)"', text)
    while todo:
        name = todo.pop()
        base = Path(name).name
        if base == home:
            return True
        if base in seen:
            continue
        seen.add(base)
        for h in (Path(root) / 'include').rglob(base):
            try:
                todo += re.findall(r'#\s*include\s*"([^"]+)"', h.read_text(errors='replace'))
            except OSError:
                pass
    return False


def unresolved_names(code, context='', root=ROOT):
    """Sorted undeclared names that make MWCC report errors (it accepts implicit function calls, so
    calls are not checked): raw data symbols (D_XXXXXXXX, jtbl_*, lbl_*) and type names in
    declarations. A name resolves if the draft itself, context (the TU source) or the project
    headers mention it as a whole word anywhere other than the use being checked."""
    clean = _strip(code)
    known = _strip(context) + '\n' + header_text(root)
    out = set()
    for m in _DATA.finditer(clean):
        name = m.group(1)
        decl = re.search(rf'(?:\b(?:extern|static)\b[^;\n]*\b{name}\b|^[\w *]+\b{name}\s*(?:\[[^\]]*\])?\s*(?:=|;))', clean, re.M)
        if not decl and not re.search(rf'\b{name}\b', known):
            out.add(name)
    for m in sorted([*_DECL.finditer(clean), *_PARAM.finditer(clean)], key=lambda m: m.start()):
        t = m.group(1)
        if t in _PRIMS or t in out:
            continue
        # a capitalised type name (PLW, ClayWorkPt) must be mentioned elsewhere: before this line or in context/headers
        home = _type_header(t, root)
        if home:  # defined in a project header: the draft or its TU must include something that reaches it
            if not re.search(rf'#\s*include\s*"[^"]*{re.escape(home)}"', code + context) and not re.search(rf'\b{t}\b', _strip(code + context)[:0]):
                if not _includes_reach(code + context, home, root):
                    out.add(t)
        elif not re.search(rf'\b{t}\b', clean[:m.start()] + known):
            out.add(t)
    return sorted(out)


def precheck_message(code, context='', root=ROOT):
    """Message for a draft with unresolved calls (None = ok). MWCC_PRECHECK=0 disables."""
    if os.environ.get('MWCC_PRECHECK') == '0':
        return None
    missing = unresolved_names(code, context, root)
    return ('draft uses undeclared name(s): ' + ', '.join(missing[:8]) +
            ' (add prototypes/includes; compile skipped)') if missing else None


def stuck_wibo(ps_text=None):
    """[(pid, stat)] of wibo processes in uninterruptible state (kill -9 has no effect)."""
    if ps_text is None:
        ps_text = subprocess.run(['ps', '-axo', 'pid=,stat=,comm='], capture_output=True, text=True,
                                 stdin=subprocess.DEVNULL).stdout
    out = []
    for line in ps_text.splitlines():
        parts = line.split(None, 2)
        if len(parts) == 3 and parts[1].startswith('U') and 'wibo' in parts[2] and parts[0].isdigit():
            out.append((int(parts[0]), parts[1]))
    return out


def stuck_message(ps_text=None):
    stuck = stuck_wibo(ps_text)
    if not stuck:
        return None
    return ('Refusing to start MWCC: wibo process(es) stuck in state U (' + ', '.join(str(p) for p, _ in stuck) +
            ') cannot be killed; restart the Mac. Do not use pkill -f wibo.')


def refuse_if_stuck(ps_text=None):
    msg = stuck_message(ps_text)
    if msg:
        print(msg)
        print('compile')
        sys.exit(2)


def run_bounded(cmd, timeout, grace=3.0, **kw):
    """Popen(cmd) in a new session; returns (returncode, output, timed_out). On timeout the whole
    process group gets SIGTERM, then SIGKILL after grace seconds."""
    kw.setdefault('stdout', subprocess.PIPE)
    kw.setdefault('stderr', subprocess.STDOUT)
    kw.setdefault('text', True)
    p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, **xplat.group_kwargs(), **kw)
    try:
        out, _ = p.communicate(timeout=timeout)
        return p.returncode, out or '', False
    except subprocess.TimeoutExpired:
        for sig, wait in ((signal.SIGTERM, grace), (xplat.SIGKILL, grace)):
            try:
                xplat.killpg(p.pid, sig)
            except ProcessLookupError:
                break
            try:
                p.wait(timeout=wait)
                break
            except subprocess.TimeoutExpired:
                continue
        try:
            xplat.killpg(p.pid, xplat.SIGKILL)  # stragglers that ignored SIGTERM after the leader exited
        except ProcessLookupError:
            pass
        out, _ = p.communicate()
        return p.returncode, out or '', True
