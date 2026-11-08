#!/bin/sh
# Fetch/verify the gitignored upstream clones at pinned commits (tools/README.md "Vendored").
# Idempotent; never resets or discards local changes.
set -e
cd "$(dirname "$0")"
M2C_URL=https://github.com/matt-kempster/m2c;           M2C_SHA=708d2d2cb2698f091a92492b328f73b24209f72d
PERM_URL=https://github.com/simonlindholm/decomp-permuter; PERM_SHA=8556c81d80d1c1af98a858c8f4dc951357f29139
fetch() {  # dir url sha
  [ -d "$1/.git" ] || git clone -q "$2" "$1"
  cur=$(git -C "$1" rev-parse HEAD)
  if [ "$cur" != "$3" ]; then
    if [ -n "$(git -C "$1" status --porcelain)" ]; then echo "$1: at ${cur%"${cur#???????}"}, pin is $3, but tree is dirty; not moving" >&2; return 1; fi
    git -C "$1" checkout -q "$3"
  fi
  echo "$1 @ $3"
}
fetch m2c "$M2C_URL" "$M2C_SHA"
if git -C m2c apply --check ../m2c-call-clobbers.patch 2>/dev/null; then
  git -C m2c apply ../m2c-call-clobbers.patch && echo "m2c: applied m2c-call-clobbers.patch"
elif git -C m2c apply --check -R ../m2c-call-clobbers.patch 2>/dev/null; then
  echo "m2c: m2c-call-clobbers.patch already applied"
else
  echo "m2c: m2c-call-clobbers.patch neither applies nor is applied; check tools/m2c" >&2; exit 1
fi
fetch decomp-permuter "$PERM_URL" "$PERM_SHA"
# PS2Recomp (port runtime under compilers/ps2recomp) is used unmodified: never patch it (CONTEXT Hard rules).
