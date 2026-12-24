# test/gate/planted.bash: for a test that runs scripts on a made-up checkout. A script sourcing a library its test did not copy
# fails like a finding, or goes on without the functions and passes (fail-open-4-1224). Sourced by the test after its $root or $here.
#
#   planted_missing ROOT FILE...  each FILE (a run's output, or a directory of them) is read for bash's own line about a file under
#                                 ROOT that is not there; each is said once, by name, with the script that sourced it. Status 1
#                                 when there is one, 0 when none.
planted_missing() {
  local r=${1%/} out; shift
  out=$(grep -rhE ': line [0-9]+: .*: No such file or directory$' "$@" 2>/dev/null |
    awk -v r="$r/" '{ by = $0; sub(/: line .*/, "", by); f = $0; sub(/: No such file or directory$/, "", f); sub(/.*: line [0-9]+: /, "", f)
                      if (index(f, r) != 1 || index(f, r ".tmp/")) next
                      f = substr(f, length(r) + 1); if (f !~ /^bin\//) next
                      if (index(by, r) == 1) by = substr(by, length(r) + 1)
                      print "     the planted root " substr(r, 1, length(r) - 1) " misses " f " (sourced or run by " by "): the test must copy it" }' | sort -u)
  [ -z "$out" ] || { printf '%s\n' "$out"; return 1; }
}
