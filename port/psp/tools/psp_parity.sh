#!/bin/bash
# P22: PPSSPP state-hash parity suite for title, p68, and all 10 mode_sweep.sh modes
# against the frozen wasm32 baseline (try/parity_baseline/) via port/tools/parity.py.
#
# Usage: port/psp/tools/psp_parity.sh [--list] [target ...]
#   Default targets: title p68 training color_edit option option_then_vs vs
#                    vs_replay_save replay arcade survival groove_edit
#
# Env:
#   EBOOT          EBOOT.PBP path (default build/port-psp/EBOOT.PBP)
#   OUT            Output directory (default try/scratch/psp_parity)
#   PSP_GAME_NAME  PPSSPP GAME dir name (default cvs2)
#   PARITY_BASE    Baseline dir (default try/parity_baseline)
#   PARITY_STRICT  1 to fail on non-allowed trace differences (default 0)
#   NATIVE_ONLY    1 to run PPSSPP and collect trace.csv without parity.py check
#   TIMEOUT_S      Override per-run PPSSPP timeout in seconds
set -euo pipefail

R="$(cd "$(dirname "$0")/../../.." && pwd)"
EBOOT="${EBOOT:-$R/build/port-psp/EBOOT.PBP}"
OUT="${OUT:-$R/try/scratch/psp_parity}"
GAME_NAME="${PSP_GAME_NAME:-cvs2}"
BASE="${PARITY_BASE:-$R/try/parity_baseline}"
ALLOW="$R/port/tools/parity_allow.txt"
PPSSPP_GAME_DIR="$HOME/.config/ppsspp/PSP/GAME/$GAME_NAME"

ALL="title p68 training color_edit option option_then_vs vs vs_replay_save replay arcade survival groove_edit"
if [ "${1:-}" = "--list" ]; then
  echo "$ALL"
  exit 0
fi

# Table: target -> stop_flip past_title one_hp full_hp cards_from pad_rel entry
row() {
  case "$1" in
    title)          echo "701 0 - - empty - title" ;;
    p68)            echo "2600 1 - - - port/tests/pads/p68_fight.pad p68" ;;
    training)       echo "4300 1 - - - port/tests/pads/modes/training.pad modes/training" ;;
    color_edit)     echo "2200 1 - - - port/tests/pads/modes/color_edit.pad modes/color_edit" ;;
    option)         echo "3700 1 - - - port/tests/pads/modes/option.pad modes/option" ;;
    option_then_vs) echo "5500 1 - - - port/tests/pads/modes/option_then_vs.pad modes/option_then_vs" ;;
    vs)             echo "14400 1 p2 - - port/tests/pads/modes/vs.pad modes/vs" ;;
    vs_replay_save) echo "6200 1 p2 - - port/tests/pads/modes/vs_replay_save.pad modes/vs_replay_save" ;;
    replay)         echo "3000 1 - - vs_replay_save port/tests/pads/modes/replay.pad modes/replay" ;;
    arcade)         echo "37000 1 p2 p1 - port/tests/pads/modes/arcade.pad modes/arcade" ;;
    survival)       echo "54600 1 p2 - - port/tests/pads/modes/survival.pad modes/survival" ;;
    groove_edit)    echo "39000 1 p2 p1 - port/tests/pads/modes/groove_edit.pad modes/groove_edit" ;;
    *) echo "unknown target: $1" >&2; exit 2 ;;
  esac
}

if [ ! -f "$EBOOT" ]; then
  echo "psp_parity: missing EBOOT at $EBOOT" >&2
  exit 2
fi

mkdir -p "$OUT"
FAIL=0

for m in ${*:-$ALL}; do
  r=$(row "$m") || exit 2
  read -r stop past_title one full from pad_rel entry <<<"$r"
  [ "$one" = - ] && one=""
  [ "$full" = - ] && full=""

  REF="$BASE/$entry/trace.csv"
  if [ "${NATIVE_ONLY:-0}" != 1 ] && [ ! -s "$REF" ]; then
    echo "psp_parity: no reference trace $REF (port/tools/parity_baseline.py)" >&2
    exit 2
  fi

  RUN_DIR="$OUT/$m"
  rm -rf "$RUN_DIR"
  mkdir -p "$RUN_DIR"

  if [ "$from" = - ]; then
    CARDS_SRC="$R/port/tests/cards"
  elif [ "$from" = empty ]; then
    mkdir -p "$RUN_DIR/empty_cards/mc0" "$RUN_DIR/empty_cards/mc1"
    CARDS_SRC="$RUN_DIR/empty_cards"
  else
    CARDS_SRC="$OUT/$from/save"
    if [ ! -d "$CARDS_SRC/mc0" ] || [ ! -d "$CARDS_SRC/mc1" ]; then
      echo "psp_parity: $m requires saved cards from $from at $CARDS_SRC" >&2
      exit 2
    fi
  fi

  ENV_FILE="$RUN_DIR/env.txt"
  {
    echo "NO_FRAME_SKIP=1"
    echo "FRAMES=$stop"
    echo "PORT_BOOT_FRAMES=$stop"
    echo "PORT_BOOT_PAST_TITLE=$past_title"
    echo "PORT_BOOT_STATE_HASH=ms0:/PSP/GAME/$GAME_NAME/trace.csv"
    [ -n "$one" ] && echo "PORT_BOOT_ONE_HP=$one"
    [ -n "$full" ] && echo "PORT_BOOT_FULL_HP=$full"
    [ "$m" = title ] && echo "PORT_BOOT_PAD=150:4000:4,700:0008:6"
  } > "$ENV_FILE"

  if [ -n "${TIMEOUT_S:-}" ]; then
    LIM="$TIMEOUT_S"
  else
    LIM=$(( stop / 20 ))
    [ "$LIM" -lt 180 ] && LIM=180
  fi

  rm -f "$PPSSPP_GAME_DIR/trace.csv"

  echo "== psp_parity: $m (stop=$stop past_title=$past_title one=${one:--} full=${full:--} cards=$from) =="
  if [ "$pad_rel" = - ]; then
    CARDS_DIR="$CARDS_SRC" \
      "$R/port/psp/tools/run_ppsspp.sh" "$GAME_NAME" "$EBOOT" "$ENV_FILE" \
      cvs2_psp.log "$RUN_DIR/run.log" '\[host\] done rc=' "$LIM"
  else
    PAD_FILE="$R/$pad_rel" CARDS_DIR="$CARDS_SRC" \
      "$R/port/psp/tools/run_ppsspp.sh" "$GAME_NAME" "$EBOOT" "$ENV_FILE" \
      cvs2_psp.log "$RUN_DIR/run.log" '\[host\] done rc=' "$LIM"
  fi

  if [ ! -s "$PPSSPP_GAME_DIR/trace.csv" ]; then
    echo "psp_parity: $m produced no trace.csv at $PPSSPP_GAME_DIR/trace.csv" >&2
    FAIL=1
    continue
  fi
  cp "$PPSSPP_GAME_DIR/trace.csv" "$RUN_DIR/trace.csv"

  if [ -d "$PPSSPP_GAME_DIR/save/mc0" ]; then
    mkdir -p "$RUN_DIR/save"
    cp -R "$PPSSPP_GAME_DIR/save/mc0" "$PPSSPP_GAME_DIR/save/mc1" "$RUN_DIR/save/"
  fi

  if [ "${NATIVE_ONLY:-0}" != 1 ]; then
    CHECK=(--allow "$ALLOW" --entry "$entry")
    [ "${PARITY_STRICT:-0}" = 1 ] && CHECK+=(--strict)
    if ! python3 "$R/port/tools/parity.py" trace "$RUN_DIR/trace.csv" "$REF" --window 0 "${CHECK[@]}" > "$RUN_DIR/parity.txt" 2>&1; then
      FAIL=1
    fi
    tail -n 10 "$RUN_DIR/parity.txt"
  fi
done

exit "$FAIL"
