# Local matching dashboard

Double-click **Matching Dashboard.command** in the checkout root in Finder.
It opens Terminal and opens your default browser once the dashboard responds.
Paths with spaces are supported. Equivalent command from any directory:

```sh
"/absolute/path/to/Capcom vs SNK 2/Matching Dashboard.command"
```

Python 3.9 or newer is required, with standard library only. Missing or
unsupported Python prints installation instructions and waits for Return in
an interactive terminal. Nothing is installed automatically. Viewing existing
telemetry needs no compiler, game build, model account or paid calls.

Keep the launcher Terminal open; Ctrl-C stops the dashboard. Closing the browser
tab does not stop it. Repeated launches currently report an occupied port;
server reuse and stop controls belong to R27. Append `--port 8766` to choose a
different port. Browser failure prints the actual URL for manual opening.
The listener binds before checking readiness, so occupied ports cannot cause
this launcher to open an unrelated service.

For diagnostics, `python3 tools/match_dashboard.py` serves without opening a
browser. `--snapshot` prints sanitized JSON without starting a server. The HTML
must be served by this command, not opened as a file or generic static server.

The dashboard polls every three seconds. Search filters target/owner names;
the state selector filters queue status. Click a target (or press Enter/Space
on its row) to inspect its recorded history. Pause holds the current snapshot.
A failed refresh leaves the previous display with a disconnected warning.

## What the numbers mean

- The queue landscape covers `try/matching/queue.json`, not every game function.
- Active means claimed, running, integrating, or verified awaiting commit.
  A heartbeat older than 120 seconds is labelled stale only for active tasks;
  age does not establish whether a process is alive or allow recovery.
- Candidate matches are submitted tasks whose current result is `MATCH`.
  Verified means build gates passed; integrated means the queue recorded the
  final commit. The dashboard does not independently recheck commit ancestry.
- Near misses have a current `diff=1` through `diff=8` result and are neither
  integrated nor excluded. This is a display band, not model routing approval.
- Attempt stream shows the newest 200 records in append order, including call
  and summary records. Older work predating logging may have no attempt rows.
- Tier performance uses the same call/summary exclusions as
  `match_daemon.report`. MATCH counts are candidate scores, not integrations.
  Known recorded costs are summed; null remains unknown. These figures are
  telemetry, not a provider billing statement. No tokens or costs are inferred.
- At most the latest 4 MiB of attempts are read per refresh. When capped, the UI
  explicitly labels totals as windowed. Incomplete/malformed lines are skipped
  with a warning; missing queue/log files show an empty state with a warning.

The server binds only to 127.0.0.1 and serves exactly the page and sanitized JSON.
It does not import the queue's mutation helpers, acquire locks, execute commands,
launch models, or serve source/assembly files, manifests, claim tokens, or raw
nested recovery history. State is read independently from the queue and attempt
log, so a refresh during a transition can briefly show different stages.

## Validation

```sh
python3 -m unittest discover -s tools -p test_match_dashboard.py
```

Offline tests simulate Finder executable invocation, paths with spaces, alternate
working directories, missing/unsupported Python and delayed HTTP readiness.
Actual Finder/default-browser GUI interaction is not automated. Tests also cover missing state, token removal including nested history, unchanged
queue bytes/no new lock, partial JSONL writes, duplicate-summary exclusions,
unknown costs, and HTTP routes refusing arbitrary repository files.

Inspired by the local live-view approach in
[decomp.wtf](https://github.com/i12bp8/decomp.wtf); implemented independently
against this project's existing queue and attempt schema.
