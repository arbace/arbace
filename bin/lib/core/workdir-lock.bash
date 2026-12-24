# One run at a time in a work directory (workdir-lock-1224; wasm-diff's lock since its round 2, 2026-12-24, made a helper; built as
# recommended, not ruled by the user). Two runs sharing a work directory broke each other silently: the second removed what the
# first was writing (wasm-diff's kept check and a flat run, 2026-12-24 01:35).
#
#   wl_hold DIR [WHO]  takes DIR.lock, a file beside DIR (the run removes DIR and makes it again; never inside it), by flock -n on a
#                      descriptor the shell keeps open, and writes the holder's PID in it. The lock ends when the holder and every
#                      child that inherited the descriptor have ended: a holder killed by SIGKILL leaves the file and its PID, and
#                      the next run takes the lock once the children are gone (flock's lock is the open file's, never a stale
#                      file's). Status 0 held; 1 refused, one line on stdout:
#                        "   FAIL WHO: DIR is in use by PID P or its children (its lock DIR.lock)"
#                      (WHO default workdir-lock); 2 no directory.
#
# - A shell holds a directory once: a second wl_hold of it from the same shell or a subshell of it returns 0 (a second open of the
#   file would be refused by its own holder's lock).
# - A child of the holder passes: a verb that runs another verb, or itself, over its parent's directory. The holder exports
#   WL_HELD, its DIR=PID entries one a line, and a process that finds DIR=P there, P the PID the lock file names, is the holder's
#   descendant (only they inherit the variable). A stranger fails by name. A control that starts a stranger from inside a holder
#   starts it with `env -u WL_HELD` (wasm-diff's kept check), else it would pass as a child.
# - Each verb keeps its own meaning of CORE_KERNEL_WORK: the directory itself for most (c-diff, cpp-diff, go-diff, c-real, mach-real
#   (asm-flat-real), mach-diff (asm-flat-diff), llvm-composed, llvm-rust, java-diff, llvm-native, passes-diff), the
#   parent of the verb's directory for flat-diff, llvm-diff and wasm-diff (bin/core-kernel's $work), and wasm-run and wasm-flat
#   hold theirs under bin/core-kernel's $work; class-diff reads none, and holds .tmp/core-kernel/class-diff/kept and /planted each
#   on its own (the gate's two steps may run at once). The helper holds what it is given.
# - bin/lib/core/workdir-lock-check reads the scripts: a removal of a fixed work directory that no wl_hold comes before fails,
#   naming the script and the line, unless test/gate/workdir-lock-frozen.tsv lists it (the scripts not moved yet; that list only
#   shrinks). test/gate/workdir-lock-test.bash holds the helper's controls and the judge's.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1
declare -gA wl_held
wl_hold() {
  local d=${1%/} who=${2:-workdir-lock} fd p
  [ -n "$d" ] || { echo "   FAIL $who: wl_hold: no directory"; return 2; }
  [ -z "${wl_held[$d]:-}" ] || return 0
  mkdir -p "$(dirname "$d")" && exec {fd}>>"$d.lock" || { echo "   FAIL $who: no lock file $d.lock"; return 1; }
  if ! flock -n "$fd"; then
    exec {fd}>&-; p=$(cat "$d.lock" 2>/dev/null)
    # the holder's own descendant: its entry for this very directory and the PID that holds it
    if [ -n "$p" ] && grep -qxF "$d=$p" <<< "${WL_HELD:-}"; then wl_held[$d]=child; return 0; fi
    echo "   FAIL $who: $d is in use by PID ${p:-?} or its children (its lock $d.lock)"; return 1
  fi
  : > "$d.lock"; echo "$BASHPID" >> "$d.lock"; wl_held[$d]=$fd
  export WL_HELD="${WL_HELD:+$WL_HELD
}$d=$BASHPID"
}
