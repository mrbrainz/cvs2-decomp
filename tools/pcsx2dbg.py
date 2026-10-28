#!/usr/bin/env python3
"""Client for the patched PCSX2 DebugServer (tools/pcsx2-debugserver/).

Protocol: one JSON object per line over TCP 127.0.0.1:21512, one JSON reply
per line. Addresses may be ints or "0x..." strings. Commands include status,
read_registers, read_memory, disassemble, set_breakpoint, remove_breakpoint,
set_memcheck, list_breakpoints, clear_breakpoints, pause, resume, step,
step_over, get_backtrace, get_threads (see DebugServer.cpp handleCommand).
status.pc is only meaningful while paused.

Usage:
  tools/pcsx2dbg.py status
  tools/pcsx2dbg.py bp 0x001359D4        set breakpoint, resume, wait for hit
  tools/pcsx2dbg.py regs                 GPRs (low 64 bits) + pc
  tools/pcsx2dbg.py step [n]
  tools/pcsx2dbg.py dis ADDR [count]
  tools/pcsx2dbg.py raw '{"cmd":"get_backtrace"}'
"""
import json
import socket
import sys
import time


class DebugServer:
    def __init__(self, host="127.0.0.1", port=21512):
        self.f = socket.create_connection((host, port)).makefile("rw")

    def call(self, cmd, **args):
        args["cmd"] = cmd
        self.f.write(json.dumps(args) + "\n")
        self.f.flush()
        line = self.f.readline()
        if not line:
            raise ConnectionError("debug server closed the connection")
        r = json.loads(line)
        if not r.get("ok"):
            raise RuntimeError(r.get("error", r))
        return r

    def status(self):
        return self.call("status")["data"]

    def wait_paused(self, timeout=10.0):
        end = time.time() + timeout
        while time.time() < end:
            st = self.status()
            if st["paused"]:
                return st
            time.sleep(0.05)
        return None

    def gprs(self):
        regs = self.call("read_registers", category="gpr")["data"]["GPR"]["regs"]
        return {r["name"]: int(r["value"], 16) & 0xFFFFFFFFFFFFFFFF for r in regs}


def main(argv):
    if not argv:
        print(__doc__)
        return 1
    d, cmd, rest = DebugServer(), argv[0], argv[1:]
    if cmd == "status":
        print(d.status())
    elif cmd == "bp":
        d.call("set_breakpoint", address=rest[0])
        d.call("resume")
        st = d.wait_paused()
        print(f"hit pc={st['pc']}" if st else "no hit within 10 s (breakpoint left set)")
    elif cmd == "regs":
        for name, v in d.gprs().items():
            print(f"{name:>5} {v:016X}")
    elif cmd == "step":
        for _ in range(int(rest[0]) if rest else 1):
            r = d.call("step")
            print(f"{r['old_pc']} -> {r['new_pc']}  {r['disasm']}")
    elif cmd == "dis":
        r = d.call("disassemble", address=rest[0], count=int(rest[1]) if len(rest) > 1 else 8)
        for i in r["instructions"]:
            print(f"{i['address']}: {i['opcode']}  {i['disasm']}")
    elif cmd == "raw":
        print(json.dumps(d.call(**json.loads(rest[0]))))
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
