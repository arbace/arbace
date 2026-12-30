# unit_list_ok WHO LIST: whether LIST, a unit a line, its ID before the first tab, names any and none twice (the second's files would replace the first's); else a word on stderr. UNIT_LIST_FAULT=any: whatever it holds
unit_list_ok() {
  local w; [ "${UNIT_LIST_FAULT:-}" != any ] || return 0
  grep -q '[^[:space:]]' "$2" || { echo "$1: no unit in $2" >&2; return 1; }
  w=$(grep '[^[:space:]]' "$2" | cut -f1 | LC_ALL=C sort | uniq -d | head -1)
  [ -z "$w" ] || { echo "$1: two units of the ID $w in $2" >&2; return 1; }
}
