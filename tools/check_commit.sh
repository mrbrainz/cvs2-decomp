#!/bin/sh
# Refuse staged files that may be derived from the disc (CONTEXT.md "Hard rules").
# Usage: tools/check_commit.sh  (runs on the git index; also the pre-commit hook)
bad=$(git diff --cached --name-only --diff-filter=ACMR | grep -E \
  '^(asm|build|disc|assets|expected|ghidra|tools/compilers)/|\.(s|S|bin|elf|iso|o|gpr|rep|adx|vag|afs|ss|tm2|png)$|SLUS_202\.46')
if [ -n "$bad" ]; then
  echo "check_commit: refusing possibly disc-derived files:" >&2
  echo "$bad" | sed 's/^/  /' >&2
  echo "Unstage them (git restore --staged FILE). If one is genuinely hand-written, rename or ask the user." >&2
  exit 1
fi
# Size guard: disc data under an unlisted extension. Tracked text tops out near 300 KB
# (2026-10-27); large hand-written files go in the allow-list below.
LIMIT=524288
ALLOW='^config/symbol_addrs\.txt$'
big=$(git diff --cached --name-only --diff-filter=ACMR | grep -Ev "$ALLOW" | while IFS= read -r f; do
  n=$(git cat-file -s ":$f" 2>/dev/null) && [ "$n" -gt "$LIMIT" ] && echo "$f ($n bytes)"
done)
if [ -n "$big" ]; then
  echo "check_commit: refusing staged files over $LIMIT bytes (possible disc data):" >&2
  echo "$big" | sed 's/^/  /' >&2
  echo "If one is genuinely hand-written, add it to ALLOW in tools/check_commit.sh." >&2
  exit 1
fi
exit 0
