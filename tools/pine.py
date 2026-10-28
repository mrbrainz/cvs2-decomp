#!/usr/bin/env python3
"""Minimal PINE IPC client for a running PCSX2 (read-only by default).

Enable in PCSX2: Settings > Advanced > PINE (EnablePINE in PCSX2.ini).
macOS/Linux socket: $TMPDIR (macOS) or $XDG_RUNTIME_DIR, else /tmp;
name "pcsx2.sock" for slot 28011, else "pcsx2.sock.<slot>".
Windows: TCP 127.0.0.1:<slot>.

Wire format: request = u32 total_size LE + u8 opcode + args;
reply = u32 total_size + u8 result (0 ok, 0xFF fail) + data.

Usage:
  tools/pine.py info
  tools/pine.py r32 0x00123CEC [count]
  tools/pine.py dump 0x00400000 0x400 [out.bin]
  tools/pine.py w32 ADDR VALUE          (writes: needs --write)
"""
import os
import socket
import struct
import sys

OP_READ8, OP_READ16, OP_READ32, OP_READ64 = 0, 1, 2, 3
OP_WRITE8, OP_WRITE16, OP_WRITE32, OP_WRITE64 = 4, 5, 6, 7
OP_VERSION, OP_SAVESTATE, OP_LOADSTATE = 8, 9, 0xA
OP_TITLE, OP_ID, OP_UUID, OP_GAMEVERSION, OP_STATUS = 0xB, 0xC, 0xD, 0xE, 0xF
STATUS = {0: "running", 1: "paused", 2: "shutdown"}


class PineError(Exception):
    pass


class Pine:
    def __init__(self, slot=28011):
        if os.name == "nt":
            self.s = socket.create_connection(("127.0.0.1", slot))
        else:
            base = os.environ.get("TMPDIR") if sys.platform == "darwin" else None
            base = base or os.environ.get("XDG_RUNTIME_DIR") or "/tmp"
            name = "pcsx2.sock" if slot == 28011 else f"pcsx2.sock.{slot}"
            path = os.path.join(base, name)
            self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            try:
                self.s.connect(path)
            except OSError as e:
                raise PineError(f"cannot connect {path}: {e} (PINE enabled?)")

    def _recv(self, n):
        buf = b""
        while len(buf) < n:
            chunk = self.s.recv(n - len(buf))
            if not chunk:
                raise PineError("socket closed")
            buf += chunk
        return buf

    def call(self, op, args=b""):
        self.s.sendall(struct.pack("<IB", 5 + len(args), op) + args)
        size, res = struct.unpack("<IB", self._recv(5))
        data = self._recv(size - 5)
        if res != 0:
            raise PineError(f"opcode {op:#x} failed")
        return data

    def _str(self, op):
        d = self.call(op)
        (n,) = struct.unpack_from("<I", d)
        return d[4:4 + n].rstrip(b"\0").decode("utf-8", "replace")

    def read(self, addr, width=4):
        op, fmt = {1: (OP_READ8, "<B"), 2: (OP_READ16, "<H"),
                   4: (OP_READ32, "<I"), 8: (OP_READ64, "<Q")}[width]
        return struct.unpack(fmt, self.call(op, struct.pack("<I", addr)))[0]

    def write(self, addr, value, width=4):
        op, fmt = {1: (OP_WRITE8, "<B"), 2: (OP_WRITE16, "<H"),
                   4: (OP_WRITE32, "<I"), 8: (OP_WRITE64, "<Q")}[width]
        self.call(op, struct.pack("<I", addr) + struct.pack(fmt, value))

    def read_block(self, addr, size):
        """Read size bytes via READ64 (aligned) plus byte reads for edges."""
        out = bytearray()
        a, end = addr, addr + size
        while a < end:
            if a % 8 == 0 and end - a >= 8:
                out += struct.pack("<Q", self.read(a, 8))
                a += 8
            else:
                out.append(self.read(a, 1))
                a += 1
        return bytes(out)

    def version(self):
        return self._str(OP_VERSION)

    def status(self):
        (st,) = struct.unpack("<I", self.call(OP_STATUS))
        return STATUS.get(st, st)

    def info(self):
        r = {"version": self.version(), "status": self.status()}
        for k, op in (("title", OP_TITLE), ("id", OP_ID), ("uuid", OP_UUID),
                      ("game_version", OP_GAMEVERSION)):
            try:
                r[k] = self._str(op)
            except PineError:
                r[k] = None  # fails when no game is running
        return r


def main(argv):
    write_ok = "--write" in argv
    argv = [a for a in argv if a != "--write"]
    if not argv:
        print(__doc__)
        return 1
    p, cmd, rest = Pine(), argv[0], [int(x, 0) for x in argv[1:3]]
    if cmd == "info":
        for k, v in p.info().items():
            print(f"{k}: {v}")
    elif cmd in ("r8", "r16", "r32", "r64"):
        w = int(cmd[1:]) // 8
        count = rest[1] if len(rest) > 1 else 1
        for i in range(count):
            a = rest[0] + i * w
            print(f"{a:08X}: {p.read(a, w):0{w * 2}X}")
    elif cmd == "dump":
        data = p.read_block(rest[0], rest[1])
        if len(argv) > 3:
            open(argv[3], "wb").write(data)
            print(f"wrote {len(data)} bytes to {argv[3]}")
        else:
            for off in range(0, len(data), 16):
                print(f"{rest[0] + off:08X}: {data[off:off + 16].hex(' ')}")
    elif cmd in ("w8", "w16", "w32", "w64"):
        if not write_ok:
            print("refusing to write without --write")
            return 1
        p.write(rest[0], rest[1], int(cmd[1:]) // 8)
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
