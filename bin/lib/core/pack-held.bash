# A pack another host wrote, held by its list alone (arm64-random-1224; crt-diff's list road the model): a host that runs no
# generator and no compiler (arm64's VM: no python3, gcc, clang or rustc) runs the programs and their answers a host that has them
# wrote, and runs them only as listed. Sourced by bin/lib/core/c-diff (CDIFF_FROM) and bin/lib/core/llvm-native (--from), never run.
# Built as recommended (2026-12-24), not ruled by the user.
#
#   pack_held DIR GEN PART...  status 0 when DIR/lawful.sha256 (sha256sum's form, paths DIR's) holds DIR's files: its line of
#                              GEN's base name (gen.py, gen_cpp.py) the sum of GEN (the checkout's generator: the programs are the
#                              checkout's), every file under
#                              DIR/PART... listed and as listed, every file listed there, one file at least; else one line why
#   pack_controls DIR GEN FILE... [-- PART...]: the list's own controls on copies of FILE... (paths DIR's) in $PACK_CONTROL_DIR:
#                              held as listed; a byte changed, a file's line gone, a list of another generator, a listed file gone, an unlisted link to one:
#                              each not held. Prints "   ok   control list C: ..." or "   FAIL ..."; status 1 when one fails
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1

pack_held() {
  local d=$1 gen=$2 l=$1/lawful.sha256 h t f n=0 g; shift 2; g=${gen##*/}
  [ -f "$l" ] || { echo "no list $l"; return 1; }
  h=$(awk -v g="$g" '$2 == g { print $1; exit }' "$l"); t=$(sha256sum < "$gen"); t=${t%% *}
  [ "$h" = "$t" ] || { echo "$l names $g ${h:-nowhere}, the checkout's ${gen#"$root/"} is $t"; return 1; }
  # (a link is no file of the list's: find -type f passes it by, ls and -f do not, so an unlisted one would run)
  f=$(cd "$d" && for p in "$@"; do [ ! -e "$p" ] && [ ! -L "$p" ] || find "$p" ! -type f ! -type d; done | head -1)
  [ -z "$f" ] || { echo "$f: not a regular file"; return 1; }
  while IFS= read -r f; do
    grep -qxF "$(cd "$d" && sha256sum "$f")" "$l" || { echo "$f: not as $l lists it"; return 1; }
    n=$((n + 1))
  done < <(cd "$d" && for p in "$@"; do [ ! -d "$p" ] || find "$p" -type f; done | LC_ALL=C sort)
  [ "$n" -gt 0 ] || { echo "no file in $d"; return 1; }
  while read -r f; do [ -f "$d/$f" ] || { echo "$f: listed, not in $d"; return 1; }; done < <(awk -v g="$g" '$2 != g { print $2 }' "$l")
}

pack_controls() {
  local from=$1 gen=$2 c d=$PACK_CONTROL_DIR f fs=() ps=() why st bad=0; shift 2
  while [ $# -gt 0 ] && [ "$1" != -- ]; do fs+=("$1"); shift; done; [ $# = 0 ] || shift; ps=("$@")
  [ ${#ps[@]} -gt 0 ] || ps=($(for f in "${fs[@]}"; do echo "${f%%/*}"; done | LC_ALL=C sort -u))
  rm -rf "${d:?}"
  for c in listed byte unlisted gen gone link; do
    for f in "${fs[@]}"; do mkdir -p "$d/$c/$(dirname "$f")"; cp "$from/$f" "$d/$c/$f"; done
    awk -v g="${gen##*/}" 'FILENAME == ARGV[1] { w[$0] = 1; next } $2 == g || ($2 in w)' <(printf '%s\n' "${fs[@]}") "$from/lawful.sha256" > "$d/$c/lawful.sha256"
    case $c in
      byte) printf ' ' >> "$d/$c/${fs[0]}" ;;
      unlisted) awk -v f="${fs[${#fs[@]}-1]}" '$2 != f' "$d/$c/lawful.sha256" > "$d/$c/l" && mv "$d/$c/l" "$d/$c/lawful.sha256" ;;
      gen) awk -v g="${gen##*/}" '$2 == g { $1 = ($1 ~ /^0/ ? "1" : "0") substr($1, 2); print $1 "  " $2; next } { print }' "$d/$c/lawful.sha256" > "$d/$c/l" && mv "$d/$c/l" "$d/$c/lawful.sha256" ;;
      gone) rm "$d/$c/${fs[${#fs[@]}-1]}" ;;
      link) f=${fs[0]}; ln -s "$d/$c/$f" "$d/$c/${f%/*}/unlisted-link.${f##*.}" ;;
    esac
    why=$(pack_held "$d/$c" "$gen" "${ps[@]}"); st=$?
    if [ $st = "$([ $c = listed ] && echo 0 || echo 1)" ]; then echo "   ok   control list $c: ${why:-held}"
    else echo "   FAIL control list $c: status $st, ${why:-held}"; bad=1; fi
  done
  return $bad
}
