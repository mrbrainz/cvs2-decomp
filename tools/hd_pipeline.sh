#!/bin/bash
# HD art pipeline: start, stop and check the coordinator and the LAN workers from the coordinator Mac.
# Protocol, recovery and what each part does: docs/hd-pipeline.md.
#
#   tools/hd_pipeline.sh start [all|coord|main|mini] [--local] [--background]
#       Opens one Terminal window per process, or with --background runs each as a background process logging to
#       <run dir>/<name>.log (the dashboard app does this: it holds the Local Network permission its processes need). all = coordinator, then the worker on this Mac and the worker on the
#       Mini. The coordinator listens on the LAN address (and 127.0.0.1); --local = 127.0.0.1 only (review, no Mini).
#       Before a worker starts: ComfyUI must answer on that Mac's loopback (Comfy Desktop is opened if it does not),
#       and before the Mini starts its worker code is copied over (tools/hd_worker.py, hd_post.py, hd_ocr.swift,
#       hd_recipes/).
#   tools/hd_pipeline.sh stop [all|coord|main|mini]
#       Ctrl-C for each (workers first, coordinator last). Unfinished jobs return to the queue when their lease
#       expires (about 2 minutes); finished results wait in the worker's spool and are sent on its next start.
#   tools/hd_pipeline.sh status        processes on both Macs, ComfyUI on both, queue counts
#   tools/hd_pipeline.sh status --json the same processes as one JSON line (the dashboard gallery reads it)
#   tools/hd_pipeline.sh report        hd_coord.py report (throughput, review counts and time per review)
#   tools/hd_pipeline.sh sync-mini     copy the worker code to the Mini only
#   tools/hd_pipeline.sh terminal start|stop [all|coord|main|mini] [--local]
#       The same start or stop, run in a new Terminal window. The dashboard uses it for anything that reaches the
#       Mini: macOS Local Network privacy can block SSH from the app, never from Terminal.
#   tools/hd_pipeline.sh run coord|main|mini [--local]
#       Run one process in this terminal (what each start window runs); stop it with Ctrl-C.
#
# Settings (environment or ~/.cvs2-hd/pipeline.env, shell syntax; machine details stay out of the repo):
#   HD_LAN_HOST   coordinator LAN address (default: this Mac's en0 address)   HD_PORT     coordinator port (8765)
#   HD_MINI_SSH   user@address of the Mini (Mini commands need it)            HD_MINI_KEY SSH key (~/.ssh/cvs2_mini)
#   HD_MINI_DIR   worker folder on the Mini (~/cvs2-hd-worker)               HD_MINI_TOKEN  token there (~/.cvs2-hd/mini.token)
#   HD_COMFY_PY   ComfyUI venv python on both Macs (~/ComfyUI-Installs/ComfyUI/ComfyUI/.venv/bin/python3)
#   HD_COMFY_APP  app that runs ComfyUI (Comfy Desktop)                       HD_COMFY_PORT  its loopback port (8188)
#   HD_WORKER_ARGS  extra hd_worker.py run arguments, e.g. "--max-jobs 20"    HD_DRY=1  print actions, change nothing
#   HD_HD         coordinator HD folder (assets/hd; a scratch copy for trials)
# macOS Local Network privacy: a process reaches the LAN only through an app allowed to (Terminal, or the dashboard
# app for the processes it starts), so a plain shell's detached process may be blocked. The worker on this Mac talks
# to the coordinator over 127.0.0.1, which the rule does not cover.
set -u

SELF="$(cd "$(dirname "$0")" && pwd)/$(basename "$0")"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CONF="${HD_CONF:-$HOME/.cvs2-hd/pipeline.env}"
[ -f "$CONF" ] && . "$CONF"
HD_PORT="${HD_PORT:-8765}"
HD_LAN_HOST="${HD_LAN_HOST:-$(ipconfig getifaddr en0 2>/dev/null || true)}"
HD_MINI_SSH="${HD_MINI_SSH:-}"
HD_MINI_KEY="${HD_MINI_KEY:-$HOME/.ssh/cvs2_mini}"
HD_MINI_DIR="${HD_MINI_DIR:-~/cvs2-hd-worker}"
HD_MINI_TOKEN="${HD_MINI_TOKEN:-~/.cvs2-hd/mini.token}"
HD_COMFY_PY="${HD_COMFY_PY:-$HOME/ComfyUI-Installs/ComfyUI/ComfyUI/.venv/bin/python3}"
HD_COMFY_REMOTE_PY="${HD_COMFY_REMOTE_PY:-~/ComfyUI-Installs/ComfyUI/ComfyUI/.venv/bin/python3}"
HD_COMFY_APP="${HD_COMFY_APP:-Comfy Desktop}"
HD_COMFY_PORT="${HD_COMFY_PORT:-8188}"
HD_WORKER_ARGS="${HD_WORKER_ARGS:-}"
HD_DRY="${HD_DRY:-}"
RUN="${HD_RUN_DIR:-$HOME/Library/Caches/cvs2-hd/run}"
HD_HD="${HD_HD:-$ROOT/assets/hd}"
MAIN_TOKEN="$HD_HD/pipeline/tokens/main.token"

die() { echo "hd_pipeline: $*" >&2; exit 1; }
say() { echo "$*"; }
act() { if [ -n "$HD_DRY" ]; then echo "would run: $*"; else "$@"; fi; }   # anything that changes state
q() { printf "'%s'" "$(printf %s "$1" | sed "s/'/'\\\\''/g")"; }            # single-quote for a shell string

mini_ssh() {
    [ -n "$HD_MINI_SSH" ] || die "set HD_MINI_SSH=user@address in $CONF (Mini commands need it)"
    ssh -i "$HD_MINI_KEY" -o IdentitiesOnly=yes -o BatchMode=yes -o ConnectTimeout=8 "$HD_MINI_SSH" "$@"
}

# pid from a pidfile when that process is still the expected program (pids get reused), else empty
live_pid() {
    local f="$RUN/$1.pid" pid
    [ -f "$f" ] || return 0
    pid="$(cat "$f")"
    alive "$pid" || return 0
    case "$(ps -p "$pid" -o command= 2>/dev/null)" in *"$2"*) echo "$pid" ;; esac
}

alive() { case "$(ps -p "$1" -o stat= 2>/dev/null)" in "" | Z*) return 1 ;; esac; }   # exited (zombie = exited)

coord_up() { curl -s -m 2 -o /dev/null "http://127.0.0.1:$HD_PORT/api/status"; }
comfy_probe="curl -s -m 2 -o /dev/null http://127.0.0.1:$HD_COMFY_PORT/system_stats"

wait_for() {   # wait_for SECONDS DESCRIPTION COMMAND...
    local n="$1" what="$2"; shift 2
    [ -n "$HD_DRY" ] && { echo "would wait for $what"; return 0; }
    while [ "$n" -gt 0 ]; do "$@" && return 0; sleep 1; n=$((n - 1)); done
    die "$what did not come up"
}

ensure_comfy() {   # ensure_comfy local|mini
    if [ "$1" = local ]; then
        [ -z "$HD_DRY" ] && $comfy_probe && { say "ComfyUI on this Mac: up"; return 0; }
        say "ComfyUI on this Mac: opening $HD_COMFY_APP"
        act open -a "$HD_COMFY_APP"
        wait_for 180 "ComfyUI on this Mac (127.0.0.1:$HD_COMFY_PORT)" $comfy_probe
    else
        [ -z "$HD_DRY" ] && mini_ssh "$comfy_probe" && { say "ComfyUI on the Mini: up"; return 0; }
        say "ComfyUI on the Mini: opening $HD_COMFY_APP"
        act mini_ssh "open -a $(q "$HD_COMFY_APP")"
        wait_for 180 "ComfyUI on the Mini (127.0.0.1:$HD_COMFY_PORT there)" mini_ssh "$comfy_probe"
    fi
}

sync_mini() {
    [ -n "$HD_MINI_SSH" ] || die "set HD_MINI_SSH=user@address in $CONF"
    act mini_ssh "mkdir -p $HD_MINI_DIR/tools"
    act rsync -a --delete --exclude __pycache__ -e "ssh -i $(q "$HD_MINI_KEY") -o IdentitiesOnly=yes -o BatchMode=yes" \
        "$ROOT/tools/hd_worker.py" "$ROOT/tools/hd_post.py" "$ROOT/tools/hd_ocr.swift" "$ROOT/tools/hd_recipes" "$HD_MINI_SSH:$HD_MINI_DIR/tools/"
    say "worker code copied to the Mini ($HD_MINI_DIR/tools)"
}

# Run one process in the current terminal (exec: the pidfile holds that process's pid).
run_one() {
    mkdir -p "$RUN"
    local local_only="$2" host="$HD_LAN_HOST"
    [ -n "$host" ] || die "no LAN address (set HD_LAN_HOST in $CONF)"
    cd "$ROOT" || exit 1
    case "$1" in
    coord)
        [ "$local_only" = 1 ] && host=127.0.0.1
        echo $$ > "$RUN/coord.pid"
        exec python3 tools/hd_coord.py --hd "$HD_HD" serve --host "$host" --port "$HD_PORT" ;;
    main)
        [ -f "$MAIN_TOKEN" ] || die "no worker token $MAIN_TOKEN (python3 tools/hd_coord.py add-worker main)"
        echo $$ > "$RUN/main.pid"
        # shellcheck disable=SC2086
        # same Mac as the coordinator, which always listens on 127.0.0.1 too: no LAN needed
        exec "$HD_COMFY_PY" -u tools/hd_worker.py run --coordinator "http://127.0.0.1:$HD_PORT" --token-file "$MAIN_TOKEN" --name main $HD_WORKER_ARGS ;;
    mini)
        [ -n "$HD_MINI_SSH" ] || die "set HD_MINI_SSH=user@address in $CONF"
        echo $$ > "$RUN/mini.pid"
        exec ssh -i "$HD_MINI_KEY" -o IdentitiesOnly=yes -o BatchMode=yes -o ConnectTimeout=8 -o ServerAliveInterval=30 "$HD_MINI_SSH" \
            "cd $HD_MINI_DIR && echo \$\$ > worker.pid && exec $HD_COMFY_REMOTE_PY -u tools/hd_worker.py run --coordinator http://$host:$HD_PORT --token-file $HD_MINI_TOKEN --name mini $HD_WORKER_ARGS" ;;
    *) die "run coord|main|mini" ;;
    esac
}

window() {   # window TITLE ARGS...: a new Terminal window running this script with ARGS
    local title="$1" cmd="exec env" a v
    shift
    # A new Terminal window does not inherit this shell's environment: hand it the resolved settings.
    for v in HD_CONF HD_PORT HD_LAN_HOST HD_HD HD_RUN_DIR HD_WORKER_ARGS HD_MINI_SSH HD_MINI_KEY HD_MINI_DIR HD_MINI_TOKEN \
             HD_COMFY_PY HD_COMFY_REMOTE_PY HD_COMFY_PORT; do
        case "$v" in HD_CONF) a="$CONF" ;; HD_RUN_DIR) a="$RUN" ;; *) eval "a=\"\${$v}\"" ;; esac
        cmd="$cmd $(q "$v=$a")"
    done
    cmd="$cmd $(q "$SELF")"
    for a in "$@"; do cmd="$cmd $(q "$a")"; done
    [ -n "$HD_DRY" ] && { echo "would open Terminal window: $cmd"; return 0; }
    cmd="$(printf %s "$cmd" | sed 's/\\/\\\\/g; s/"/\\"/g')"
    osascript -e "tell application \"Terminal\" to do script \"$cmd\"" >/dev/null || die "could not open a Terminal window"
    say "started $title in a new Terminal window"
}

background() {   # background NAME ARGS...: this script with ARGS as a detached process, output appended to <run>/NAME.log
    local name="$1"; shift
    mkdir -p "$RUN"
    [ -n "$HD_DRY" ] && { echo "would run in the background: $SELF $* (log $RUN/$name.log)"; return 0; }
    printf '=== %s start %s\n' "$(date '+%Y-%m-%d %H:%M:%S')" "$*" >> "$RUN/$name.log"
    # job control on: a background job of a non-interactive shell would otherwise ignore SIGINT, so stop's Ctrl-C
    # (a clean shutdown) would not reach it and stop would wait for its SIGTERM fallback
    set -m
    nohup "$SELF" "$@" >> "$RUN/$name.log" 2>&1 < /dev/null &
    set +m
    say "started $name in the background (log $RUN/$name.log)"
}

launch() {   # launch NAME ARGS...: a Terminal window, or a background process with --background
    if [ "$bg" = 1 ]; then background "$@"; else local n="$1"; shift; window "$n" "$@"; fi
}

start() {
    local what="${1:-all}" local_only="${2:-0}"
    case "$what" in all|coord|main|mini) ;; *) die "start all|coord|main|mini [--local]" ;; esac
    if [ "$what" = all ] || [ "$what" = coord ]; then
        if [ -n "$(live_pid coord hd_coord.py)" ] || { [ -z "$HD_DRY" ] && coord_up; }; then
            say "coordinator: already running"
        else
            if [ "$local_only" = 1 ]; then launch coord run coord --local; else launch coord run coord; fi
            wait_for 20 "the coordinator (127.0.0.1:$HD_PORT)" coord_up
        fi
    fi
    if [ "$what" = all ] || [ "$what" = main ]; then
        if [ -n "$(live_pid main hd_worker.py)" ]; then say "worker main: already running"; else
            ensure_comfy local && launch main run main; fi
    fi
    if [ "$what" = mini ] || { [ "$what" = all ] && [ "$local_only" != 1 ]; }; then
        if [ -z "$HD_MINI_SSH" ]; then
            [ "$what" = mini ] && die "set HD_MINI_SSH=user@address in $CONF"
            say "worker mini: skipped (HD_MINI_SSH not set in $CONF)"
        elif [ -n "$(live_pid mini ssh)" ]; then say "worker mini: already running"
        else sync_mini && ensure_comfy mini && launch mini run mini; fi
    fi
}

stop_local() {   # stop_local NAME MARKER
    local pid; pid="$(live_pid "$1" "$2")"
    [ -n "$pid" ] || { say "$1: not running"; return 0; }
    # Ctrl-C first; a process started without a terminal ignores it, so SIGTERM after 10 s (state is in coord.db
    # and the worker spool, both safe against a kill).
    act kill -INT "$pid"
    if [ -z "$HD_DRY" ]; then
        local n=10 sig
        for sig in TERM ""; do
            while [ $n -gt 0 ] && alive "$pid"; do sleep 1; n=$((n - 1)); done
            alive "$pid" || break
            [ -n "$sig" ] && { kill -"$sig" "$pid" 2>/dev/null; n=10; }
        done
        alive "$pid" && { say "$1: still running after 20 s (pid $pid)"; return 0; }
    fi
    rm -f "$RUN/$1.pid"; say "$1: stopped"
}

stop_mini() {
    [ -n "$HD_MINI_SSH" ] || { say "mini: not configured"; return 0; }
    [ -n "$HD_DRY" ] && { echo "would run: mini_ssh kill -INT <hd_worker.py pid from $HD_MINI_DIR/worker.pid>"; return 0; }
    local r
    r="$(mini_ssh "pid=\$(cat $HD_MINI_DIR/worker.pid 2>/dev/null); if [ -n \"\$pid\" ] && ps -p \$pid -o command= | grep -q hd_worker.py; then kill -INT \$pid; for i in 1 2 3 4 5 6 7 8 9 10; do ps -p \$pid >/dev/null || break; sleep 1; done; ps -p \$pid >/dev/null && kill -TERM \$pid; for i in 1 2 3 4 5 6 7 8 9 10; do ps -p \$pid >/dev/null || break; sleep 1; done; ps -p \$pid >/dev/null && echo still || echo stopped; else echo none; fi")"
    case "$r" in
        *stopped*) say "mini: stopped" ;; *still*) say "mini: still running after 20 s" ;;
        *none*) say "mini: not running" ;; *) say "${r:-mini: no answer over SSH}" ;;
    esac
}

stop() {
    case "${1:-all}" in
    all) stop_mini; stop_local main hd_worker.py; stop_local coord hd_coord.py ;;
    mini) stop_mini ;; main) stop_local main hd_worker.py ;; coord) stop_local coord hd_coord.py ;;
    *) die "stop all|coord|main|mini" ;;
    esac
}

status() {
    local pid
    pid="$(live_pid coord hd_coord.py)"
    if [ -n "$pid" ]; then say "coordinator: running (pid $pid)"; elif coord_up; then say "coordinator: answering on 127.0.0.1:$HD_PORT (not started by this script)"; else say "coordinator: not running"; fi
    pid="$(live_pid main hd_worker.py)"
    if [ -n "$pid" ]; then say "worker main: running (pid $pid)"; else say "worker main: not running"; fi
    if $comfy_probe; then say "ComfyUI on this Mac: up"; else say "ComfyUI on this Mac: not answering"; fi
    if [ -n "$HD_MINI_SSH" ]; then
        say "worker mini: $(mini_ssh "pid=\$(cat $HD_MINI_DIR/worker.pid 2>/dev/null); if [ -n \"\$pid\" ] && ps -p \$pid -o command= | grep -q hd_worker.py; then echo running pid \$pid; else echo not running; fi; if $comfy_probe; then echo '| ComfyUI on the Mini: up'; else echo '| ComfyUI on the Mini: not answering'; fi" 2>/dev/null | tr '\n' ' ' || echo 'no answer over SSH')"
    else
        say "worker mini: not configured (HD_MINI_SSH)"
    fi
    if coord_up; then
        curl -s -m 5 "http://127.0.0.1:$HD_PORT/api/status" | python3 -c 'import json,sys
d=json.load(sys.stdin); f=lambda m: ", ".join(f"{k} {v}" for k, v in sorted(m.items())) or "none"
print("items:", f(d["items"])); print("jobs:", f(d["jobs"])); print("candidates:", f(d["candidates"]))
for l in d["leases"]: print("  lease: job %(id)s %(key)s (%(recipe)s) -> %(owner)s" % l)'
    fi
}

# One JSON line: coord/main/mini state (running, stopped; coord also "foreign" = answering but not started here; mini
# "unreachable" when SSH does not answer) with pids, ComfyUI on each Mac, the port and LAN address.
status_json() {
    local pid cst cpid mst mpid comfy r ms=null mp=null mc=null mcfg=false
    cpid="$(live_pid coord hd_coord.py)"
    if [ -n "$cpid" ]; then cst=running; elif coord_up; then cst=foreign; else cst=stopped; fi
    mpid="$(live_pid main hd_worker.py)"
    if [ -n "$mpid" ]; then mst=running; else mst=stopped; fi
    if $comfy_probe; then comfy=true; else comfy=false; fi
    if [ -n "$HD_MINI_SSH" ]; then
        mcfg=true
        r="$(mini_ssh "pid=\$(cat $HD_MINI_DIR/worker.pid 2>/dev/null); if [ -n \"\$pid\" ] && ps -p \$pid -o command= | grep -q hd_worker.py; then echo run \$pid; else echo stop; fi; if $comfy_probe; then echo comfy; else echo nocomfy; fi" 2>/dev/null)"
        case "$r" in
            run\ *) ms='"running"'; mp="$(printf %s "$r" | head -1 | cut -d' ' -f2 | tr -cd 0-9)"; [ -n "$mp" ] || mp=null ;;
            stop*) ms='"stopped"' ;;
            *) ms='"unreachable"' ;;
        esac
        case "$r" in *nocomfy*) mc=false ;; *comfy*) mc=true ;; esac
    fi
    printf '{"coord":{"state":"%s","pid":%s},"main":{"state":"%s","pid":%s},"comfy_local":%s,' \
        "$cst" "${cpid:-null}" "$mst" "${mpid:-null}" "$comfy"
    printf '"mini":{"configured":%s,"state":%s,"pid":%s,"comfy":%s},"port":%s,"lan_host":"%s","run_dir":"%s"}\n' \
        "$mcfg" "$ms" "$mp" "$mc" "$HD_PORT" "$HD_LAN_HOST" "$RUN"
}

cmd="${1:-help}"; [ $# -gt 0 ] && shift
local_only=0 bg=0
args=()
for a in "$@"; do
    case "$a" in --local) local_only=1 ;; --background) bg=1 ;; *) args+=("$a") ;; esac
done
case "$cmd" in
start) start "${args[0]:-all}" "$local_only" ;;
stop) stop "${args[0]:-all}" ;;
status) if [ "${args[0]:-}" = --json ]; then status_json; else status; fi ;;
report) cd "$ROOT" && exec python3 tools/hd_coord.py --hd "$HD_HD" report ;;
sync-mini) sync_mini ;;
run) run_one "${args[0]:-}" "$local_only" ;;
terminal)
    case "${args[0]:-}" in start|stop) ;; *) die "terminal start|stop [all|coord|main|mini] [--local]" ;; esac
    if [ "$local_only" = 1 ]; then window "hd_pipeline ${args[*]}" "${args[@]}" --local; else window "hd_pipeline ${args[*]}" "${args[@]}"; fi ;;
help|-h|--help) sed -n '2,28p' "$SELF" | sed 's/^# \{0,1\}//' ;;
*) echo "hd_pipeline: unknown command $cmd (try help)" >&2; exit 2 ;;
esac
