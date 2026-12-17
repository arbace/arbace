# jsi_work_clear DIR: a check's work directory emptied for a new run. --work names any directory, so one that holds something a
# check did not put there is refused, not removed (2026-12-13: a check run from the main checkout with --work .tmp/c1 removed
# the C crop's fetched tarballs): DIR must be absent, empty, or marked by an earlier run's .jsi-work (or, from before the mark,
# hold a check's files.tsv or rows.tsv), or under .tmp/jsi or .tmp/repr-js, the checks' own places. Sourced by bin/jsi, bin/repr-js and
# bin/js; every check of the JavaScript crop that takes --work (or a work it is given) clears it here (2026-12-17, the user's ruling:
# the bun checks alone did before; test/js/workdir-test.bash its control)

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_work_clear() {
  local d=$1
  if [ "${d#"$root/.tmp/jsi/"}" = "$d" ] && [ "${d#"$root/.tmp/repr-js/"}" = "$d" ] && [ -d "$d" ] && [ -n "$(ls -A "$d")" ] && [ ! -e "$d/.jsi-work" ] && [ ! -e "$d/files.tsv" ] && [ ! -e "$d/rows.tsv" ]; then
    echo "jsi: $d is not a check's work directory (no .jsi-work in it): not cleared; name another --work" >&2; return 2
  fi
  rm -rf "$d" && mkdir -p "$d" && : > "$d/.jsi-work"
}
