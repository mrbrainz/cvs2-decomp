"""Synthetic fixtures for sized and unsized symbol consumers."""
import pathlib
import tempfile
import unittest
from unittest.mock import patch

import charset_calls
from symbol_addrs import iter_symbols


class SymbolTests(unittest.TestCase):
    def test_preserves_unsized_zero_size_and_duplicate_order(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = pathlib.Path(tmp) / 'symbols.txt'
            path.write_text('sized = 0x100; // type:func size:0x10\n'
                            'unsized = 0x200; // type:func\n'
                            'zero = 0x300; // size:0x0\n'
                            'sized = 0x400;\n'
                            'invalid = nope;\n')
            records = list(iter_symbols(path))
        self.assertEqual(records, [('sized', 0x100, 0x10), ('unsized', 0x200, None),
                                   ('zero', 0x300, 0), ('sized', 0x400, None)])
        addresses = {name: address for name, address, _ in records}
        self.assertEqual(addresses, {'sized': 0x400, 'unsized': 0x200, 'zero': 0x300})
        charset_calls._syms.cache_clear()
        try:
            with patch.object(charset_calls, 'iter_symbols', return_value=iter(records)):
                self.assertEqual(charset_calls._syms(), {'sized': (0x100, 0x10), 'zero': (0x300, 0)})
        finally:
            charset_calls._syms.cache_clear()


if __name__ == '__main__':
    unittest.main()
