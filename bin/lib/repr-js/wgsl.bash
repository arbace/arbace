# bin/repr-js check wgsl (doc/js/SPEC.md §16, JS7.6; JSS67 (a)): WGSL read and printed, not executed. Sourced by bin/repr-js
# with its variables (root, main) and the verb's arguments; corpora.bash and build.bash sourced first.
#
# The cases: the crop's own WGSL (test/js/web/*/**.wgsl and test/js/wgsl/*.wgsl, grammar cases of its own), WA12's two shaders (wasm/demo/scene/main.go's raw strings
# `shader` and `compute`, written out byte for byte), and webgpu-samples' sample/**/*.wgsl at its pin (test/js/corpora.edn's
# :webgpu-samples, read in place); then the controls of test/js/controls-wgsl.txt. jsi dumps each in mode :full, one stage-0
# process (arbace.repr.js.wgsl) checks each read (the weave, the :full print byte for byte, the .ae text read back) and
# prints it in mode :lines, jsi dumps the prints, and the judgment holds each file's forms to its first read and the whole
# to test/js/wgsl-results.edn (--record: written) with the known rejections of test/js/wgsl-known.edn. Work in
# .tmp/repr-js/wgsl-check (--work DIR). Memory: jsi a few MB, the stage-0 process under 1 GB.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

wgsl_usage() {
  cat >&2 <<'USAGE'
bin/repr-js check wgsl [--record] [--work DIR]
                                the WGSL round trip (JS7.6): the crop's own .wgsl files, WA12's two shaders and
                                webgpu-samples' 70 at the pin, each read by jsi's front end (jsi dump --wgsl), its :full print
                                byte for byte, its .ae text read back, its :lines print read again to the same forms; with
                                test/js/controls-wgsl.txt's controls; against test/js/wgsl-results.edn (--record: written)
                                and test/js/wgsl-known.edn
USAGE
  exit 2
}

# wgsl_raw_string FILE NAME OUT: the Go raw string `const NAME = ` ... `` of FILE written to OUT byte for byte
wgsl_raw_string() {
  awk -v name="$2" '
    !on && index($0, "const " name " = `") == 1 { on = 1; rest = substr($0, length("const " name " = `") + 1)
      if ((i = index(rest, "`")) > 0) { printf "%s", substr(rest, 1, i - 1); exit } printf "%s\n", rest; next }
    on { if ((i = index($0, "`")) > 0) { printf "%s", substr($0, 1, i - 1); exit } printf "%s\n", $0 }' "$1" > "$3"
}

# wgsl_cases WORK: WORK/cases.tsv (N ID CORPUS PATH); the controls' copies and texts in WORK/src
wgsl_cases() {
  local w=$1 n=0 f d id subj path txt k=0
  mkdir -p "$w/src"; : > "$w/cases.tsv"
  add() { printf '%d\t%s\t%s\t%s\n' "$n" "$1" "$2" "$3" >> "$w/cases.tsv"; n=$((n + 1)); }
  while IFS= read -r f; do add "$f" own "$root/$f"; done < <(cd "$root" && find test/js/web test/js/wgsl -name '*.wgsl' | LC_ALL=C sort)
  for k in shader compute; do
    wgsl_raw_string "$root/wasm/demo/scene/main.go" "$k" "$w/src/wa12-$k.wgsl"
    [ -s "$w/src/wa12-$k.wgsl" ] || { echo "repr-js check wgsl: no raw string $k in wasm/demo/scene/main.go" >&2; return 1; }
    add "wasm/demo/scene/main.go#$k" wa12 "$w/src/wa12-$k.wgsl"
  done
  d=$(jscorp_root webgpu-samples) || return 1
  while IFS= read -r f; do add "webgpu-samples:$f" webgpu-samples "$d/$f"; done < <(cd "$d" && find sample -name '*.wgsl' | LC_ALL=C sort)
  # the controls: `token ID` (a copy of the case ID with its first number's first digit plus one modulo 10) and `reject TEXT`
  # (the text, \n for a line end, which the grammar must reject)
  k=0
  while IFS= read -r l; do
    case $l in ''|'#'*) continue ;; esac
    case $l in
      "token "*)
        subj=${l#token }
        path=$(awk -F'\t' -v id="$subj" '$2 == id { print $4 }' "$w/cases.tsv")
        [ -n "$path" ] || { echo "repr-js check wgsl: the control's subject $subj is not a case" >&2; return 1; }
        awk 'done != 1 && match($0, /[0-9]/) { d = substr($0, RSTART, 1); $0 = substr($0, 1, RSTART - 1) ((d + 1) % 10) substr($0, RSTART + 1); done = 1 } { print }' \
          "$path" > "$w/src/control-$k.wgsl"
        add "token:$subj" control "$w/src/control-$k.wgsl" ;;
      "reject "*)
        txt=${l#reject }
        printf '%b\n' "$txt" > "$w/src/control-$k.wgsl"
        add "reject:$k" control "$w/src/control-$k.wgsl" ;;
      *) echo "repr-js check wgsl: bad control line: $l" >&2; return 1 ;;
    esac
    k=$((k + 1))
  done < "$root/test/js/controls-wgsl.txt"
  controls_listed "repr-js check wgsl" "$root/test/js/controls-wgsl.txt" || return 1
}

wgsl_check() {
  local record= work=$root/.tmp/repr-js/wgsl-check exe t0 rc=0
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --work) work=$2; shift ;;
      -h|--help) wgsl_usage ;;
      *) echo "repr-js check wgsl: unknown argument $1" >&2; wgsl_usage ;;
    esac
    shift
  done
  t0=$(date -u +%s)
  jsi_build; exe=$(jsi_exe)
  jsi_work_clear "$work" || return 2; mkdir -p "$work/dump" "$work/lines" "$work/relines"
  wgsl_cases "$work" || return 1
  awk -F'\t' -v w="$work" '{ printf "wgsl\t%s\t%s/dump/%s.dump\n", $4, w, $1 }' "$work/cases.tsv" > "$work/dump.list"
  "$exe" dump --batch "$work/dump.list"
  export GOMEMLIMIT=${REPR_JS_GOMEMLIMIT:-1200MiB}
  (cd "$root" && arbace_tool -m arbace.repr.js.wgsl a "$work") || return 1
  awk -F'\t' -v w="$work" '$2 == "read" { printf "wgsl\t%s/lines/%s.wgsl\t%s/relines/%s.dump\tlines\n", w, $1, w, $1 }' "$work/a.tsv" > "$work/relines.list"
  [ ! -s "$work/relines.list" ] || "$exe" dump --batch "$work/relines.list"
  (cd "$root" && arbace_tool -m arbace.repr.js.wgsl judge "$work" "$root/test/js/wgsl-known.edn" "$root/test/js/wgsl-results.edn" "$record") || rc=$?
  echo "repr-js check wgsl: wall $(( $(date -u +%s) - t0 )) s ($work)"
  return $rc
}

. "$root/bin/lib/tools.bash"
wgsl_check "$@"
