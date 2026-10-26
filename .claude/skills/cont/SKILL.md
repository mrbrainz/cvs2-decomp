---
name: cont
description: Decide whether to continue here or hand off (continue, or give a copy/paste handoff prompt). Use when the user types /cont or asks "continue or hand off?".
---
Should we continue here or hand off? Decide using CONTEXT.md "Token budget": run get_usage first (5-hour limit and this session's context).

- If you continue: say so in one line and just continue with the next step of the current task. Don't ask.
- If you hand off: finish and commit the current step (files added by name), append the docs/HISTORY.md handoff entry, update CONTEXT Status, release your claim, then give me one copy/paste prompt in a fenced code block. It must follow CONTEXT.md's prompt format: title line `Category: topic`, exact docs/sections to read, claim protocol, state with numbers/addresses, one milestone (plus a stretch only if usage < 60%), files allowed to touch, Verify, token budget, end steps.

$ARGUMENTS
