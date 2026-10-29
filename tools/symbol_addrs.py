"""Read splat symbol addresses, retaining entries without size annotations."""
import re


def iter_symbols(path='config/symbol_addrs.txt'):
    """Yield (name, address, optional size) in file order, including duplicates."""
    with open(path) as source:
        for line in source:
            symbol = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', line)
            if symbol:
                size = re.search(r'size:(0x[0-9A-Fa-f]+)', line[symbol.end():])
                yield (symbol.group(1), int(symbol.group(2), 16),
                       int(size.group(1), 16) if size else None)
