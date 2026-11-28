#!/usr/bin/env python3
"""P161: the function symbols of a wasm relocatable object with their signatures, so wasm_link.py can find every
signature clash before linking (wasm-ld names one clash per symbol and link).
Usage: wasm_sig.py OBJ..."""
import sys

TYPES = {0x7F: 'i32', 0x7E: 'i64', 0x7D: 'f32', 0x7C: 'f64'}


class Reader:
    def __init__(self, data):
        self.data, self.at = data, 0

    def byte(self):
        self.at += 1
        return self.data[self.at - 1]

    def uint(self):
        value = shift = 0
        while True:
            b = self.byte()
            value |= (b & 127) << shift
            shift += 7
            if not b & 128:
                return value

    def take(self, n):
        self.at += n
        return self.data[self.at - n:self.at]

    def name(self):
        return self.take(self.uint()).decode()

    def limits(self):
        flags = self.uint()
        self.uint()
        if flags & 1:
            self.uint()

    def done(self):
        return self.at >= len(self.data)


def signature(r):
    """((parameter types), result) in wasm_link.py's form. Raises on a multi-value or unknown type."""
    if r.byte() != 0x60:
        raise ValueError('not a function type')
    params = tuple(TYPES[r.byte()] for _ in range(r.uint()))
    results = [TYPES[r.byte()] for _ in range(r.uint())]
    if len(results) > 1:
        raise ValueError('multi-value result')
    return params, results[0] if results else 'void'


# relocation types that carry an addend (the memory address and section offset kinds)
ADDEND = {3, 4, 5, 8, 9, 11, 14, 15, 16, 17, 21, 22, 23, 25}


def functions(data):
    """{name: (signature, defined)} for the non-local function symbols one object defines or calls directly.
    A function whose address is only taken does not count, as for wasm-ld: its signature is not checked."""
    if data[:4] != b'\0asm':
        raise ValueError('not a wasm object')
    r = Reader(data)
    r.at = 8
    types, imports, local, symbols, called = [], [], [], [], set()
    while not r.done():
        section = r.byte()
        s = Reader(r.take(r.uint()))
        if section == 1:
            types = [signature(s) for _ in range(s.uint())]
        elif section == 2:
            for _ in range(s.uint()):
                s.name()
                field = s.name()
                kind = s.byte()
                if kind == 0:
                    imports.append((field, s.uint()))
                elif kind == 1:         # table: element type, limits
                    s.byte()
                    s.limits()
                elif kind == 2:         # memory
                    s.limits()
                elif kind == 3:         # global: type, mutability
                    s.take(2)
                elif kind == 4:         # tag: attribute, type
                    s.byte()
                    s.uint()
                else:
                    raise ValueError('unknown import kind %d' % kind)
        elif section == 3:
            local = [s.uint() for _ in range(s.uint())]
        elif section == 0:
            custom = s.name()
            if custom.startswith('reloc.'):
                s.uint()                # target section
                for _ in range(s.uint()):
                    kind, _, index = s.byte(), s.uint(), s.uint()
                    if kind == 0:       # R_WASM_FUNCTION_INDEX_LEB: a direct call
                        called.add(index)
                    if kind in ADDEND:
                        s.uint()
            if custom != 'linking':
                continue
            s.uint()                    # version
            while not s.done():
                kind = s.byte()
                sub = Reader(s.take(s.uint()))
                if kind != 8:           # symbol table
                    continue
                for _ in range(sub.uint()):
                    what, flags = sub.byte(), sub.uint()
                    if what != 0:
                        symbols.append(None)
                    undefined, explicit = flags & 0x10, flags & 0x40
                    if what in (0, 2, 4, 5):    # function, global, tag, table
                        index = sub.uint()
                        name = sub.name() if not undefined or explicit else None
                        if what == 0:
                            symbols.append((flags, index, name))
                    elif what == 1:             # data
                        sub.name()
                        if flags & 3 == 3:      # common (-fcommon tentative definition): size, alignment
                            sub.uint()
                            sub.uint()
                        elif not undefined:     # segment, offset, size
                            sub.uint()
                            sub.uint()
                            sub.uint()
                    else:                       # section
                        sub.uint()
    out = {}
    for number, symbol in enumerate(symbols):
        if symbol is None or symbol[0] & 2:     # not a function, or local binding
            continue
        flags, index, name = symbol
        undefined = bool(flags & 0x10)
        if undefined and number not in called:
            continue
        if undefined:
            field, type_index = imports[index]
            name = name or field
        else:
            type_index = local[index - len(imports)]
        if name not in out or not undefined:
            out[name] = (types[type_index], not undefined)
    return out


def clashes(objects):
    """objects = {path: functions(...)}. [(name, defined signature, caller signature, caller path)] for every
    reference whose signature differs from the one definition's; names defined with differing or no signatures
    are left to the linker."""
    defined = {}
    for found in objects.values():
        for name, (sig, is_defined) in found.items():
            if is_defined:
                defined.setdefault(name, set()).add(sig)
    out = []
    for path, found in sorted(objects.items()):
        for name, (sig, is_defined) in sorted(found.items()):
            have = defined.get(name, ())
            if not is_defined and len(have) == 1 and sig not in have:
                out.append((name, next(iter(have)), sig, path))
    return out


def main(argv):
    for path in argv:
        with open(path, 'rb') as f:
            for name, (sig, is_defined) in sorted(functions(f.read()).items()):
                print(path, name, '(%s) -> %s' % (', '.join(sig[0]), sig[1]), 'defined' if is_defined else 'used')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
