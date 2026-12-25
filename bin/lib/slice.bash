# The slice K/N of a list of ids, for the essential gate's rotation (gate-budget-2-1224; the user, 2026-12-24): a step with :spread N
# (test/gate/plan.ae's spread-choice) runs its command with "$GATE_SLICE", K/N with K from 0 to N-1. An id's slice is the first 8 hex
# digits of its SHA-256, mod N (the planner's slice-of): a list that grows moves no other id, and the N slices are the list, each id
# once. Sourced; needs $root.
#
#   slice_check WHO K/N              K/N read, or a line naming WHO on stderr and status 2
#   slice_ids WHO K/N LIST ALWAYS    on stdout LIST's ids (a line each) of the slice, and those named in the file ALWAYS (a control's
#                                    subjects: in every slice), in LIST's order; status 2, by name, when none of LIST is in the slice
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1

slice_check() {
  [[ $2 =~ ^([0-9]{1,3})/([0-9]{1,3})$ ]] && [ "$((10#${BASH_REMATCH[2]}))" -gt 1 ] && [ "$((10#${BASH_REMATCH[1]}))" -lt "$((10#${BASH_REMATCH[2]}))" ] \
    || { echo "$1: --slice K/N, K from 0 to N-1 and N of 2 or more, not '$2'" >&2; return 2; }
}
slice_ids() {
  slice_check "$1" "$2" || return 2
  local k=$((10#${2%/*})) n=$((10#${2#*/})) id h any=
  local -A always=()
  while IFS= read -r id; do [ -z "$id" ] || always[$id]=1; done < "$4"
  while IFS= read -r id; do
    [ -n "$id" ] || continue
    h=$(printf '%s' "$id" | sha256sum); h=$((16#${h:0:8} % n))
    if [ $h = $k ]; then any=1; printf '%s\n' "$id"; elif [ -n "${always[$id]:-}" ]; then printf '%s\n' "$id"; fi
  done < "$3"
  [ -n "$any" ] || { echo "$1: slice $2 of $3 has no id" >&2; return 2; }
}
