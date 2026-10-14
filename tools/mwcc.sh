#!/bin/sh
# Run the original Metrowerks PS2 compiler (2.4.1.01) via wibo.
# macOS: wibo-macos (x86_64, runs under Rosetta). Linux x86_64: wibo-x86_64.
# Compiler binaries are user-supplied in tools/compilers/mwcps2-2.4-001213/ (gitignored).
ROOT=$(cd "$(dirname "$0")/.." && pwd)
case "$(uname -s)" in Darwin) W=wibo-macos ;; *) W=wibo-x86_64 ;; esac
MWCIncludes="${MWCIncludes:-.}" exec "$ROOT/tools/bin/$W" "$ROOT/tools/compilers/mwcps2-2.4-001213/mwccps2.exe" "$@"
