#!/bin/bash
# cr10-compiled-1224's control (doc/core/SPEC.md §17.13): every crop's program directory (attach_prog) made, and its server run by
# a stand-in for the compiled program, the tools' host given on ARBACE_PATH the program's src/ and what a base embeds, and nothing
# else of the checkout: a namespace the program lacks, or a table looked for outside ARBACE_ROOT, fails here in minutes and not
# after a build of 41 GiB. It does not show that j2g and Go take the program. A script of its own, which `bin/core-kernel attach standin`
# runs: no step does (a step that would, names it and what it sources in its inputs).
#
#   standin.bash [--no-refusal] [CROP...]  all fifteen crops, or those named: the program made, its samples (test/core/attach_standin.ae)
#                                read in process and by the stand-in, the values equal; from a directory with no checkout, but C's,
#                                C++'s and Python's from the checkout, whose readers take their tables from there (CR10-A25).
#                                The refusal's control first: Haskell's program without attach_lazy's namespaces is refused, naming them

set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
. "$root/bin/lib/host.bash"
. "$root/bin/lib/version.bash"
. "$root/bin/lib/attach/program.bash"

# attach_base_tree DIR: what a base embeds of arbace/ (arbace.j2g.embed/excluded left out), copied into DIR
attach_base_tree() {
  arbace_tool -e "(require 'arbace.j2g.embed 'arbace.java.io)
(let [r (java.io.File. \"$root\") n (inc (count (.getPath r)))]
  (doseq [^java.io.File f (file-seq (java.io.File. r \"arbace\")) :let [p (subs (.getPath f) n)]
          :when (and (.isFile f) (.endsWith p \".ae\") (not-any? (fn [^String x] (.startsWith p x)) arbace.j2g.embed/excluded))]
    (let [o (java.io.File. \"$1\" p)] (.mkdirs (.getParentFile o)) (arbace.java.io/copy f o))))
(shutdown-agents)" >&2 && [ -f "$1/arbace/core.ae" ]
}

attach_standin() {
  local refusal=1 w c exe key st=0 out dir n=0 bad=0
  [ "${1:-}" != --no-refusal ] || { refusal=; shift; }
  [ $# -gt 0 ] || set -- c mlir scheme asm wasm llvm jvm cpp python haskell ocaml go rust java js
  exe=$(arbace_host_exe) || return 1
  w=$(mktemp -d "${TMPDIR:-$root/.tmp/tmp}/attach-standin.XXXXXX") && mkdir -p "$w/empty" "$w/work" || return 1
  attach_base_tree "$w/base" || { rm -rf "$w"; echo "attach stand-in: the base's sources were not copied" >&2; return 1; }
  if [ -n "$refusal" ]; then
    key=$(attach_key haskell) || { rm -rf "$w"; return 1; }
    out=$(attach_lazy() { :; }; attach_prog haskell "$w/refused" "$key" 2>&1); st=$?
    if [ $st != 0 ] && grep -q 'names arbace.repr.haskell.haddock,' <<< "$out" && grep -q 'names arbace.repr.haskell.fileargs,' <<< "$out" \
       && grep -q 'names arbace.repr.haskell.errors,' <<< "$out"; then
      echo "   ok   control unlisted: Haskell's program without attach_lazy's namespaces is refused, naming fileargs, errors and haddock"
    else echo "   FAIL control unlisted: Haskell's program without attach_lazy's namespaces: status $st"; tail -5 <<< "$out"; bad=$((bad + 1)); fi
    n=$((n + 1)); rm -rf "$w/refused"
  fi
  for c; do
    n=$((n + 1))
    if ! { key=$(attach_key "$c") && attach_prog "$c" "$w/$c" "$key"; } 2> "$w/$c.log"; then
      echo "   FAIL $c: no program directory"; grep '^attach' "$w/$c.log" | tail -5; bad=$((bad + 1)); continue; fi
    printf '#!/bin/bash\nexport ARBACE_PATH=%q\nexec %q "$@"\n' "$w/$c/src:$w/base" "$exe" > "$w/$c.exe"; chmod +x "$w/$c.exe"
    dir=$w/empty; case $c in c|cpp|python) dir=$root ;; esac
    (cd "$dir" && ARBACE_ROOT=$root ARBACE_PATH=$root ARBACE_ATTACH_START_MS=${ARBACE_ATTACH_START_MS:-120000} \
       "$exe" "$root/test/core/attach_standin.ae" "$c" "$w/$c.exe" "$w/work") 2> "$w/$c.err" > "$w/$c.out"; st=$?
    cat "$w/$c.out"
    [ $st = 0 ] && grep -q '^   ok ' "$w/$c.out" || { [ $st = 0 ] || tail -3 "$w/$c.err"; echo "   FAIL $c: the stand-in's reads: status $st"; bad=$((bad + 1)); }
    rm -rf "${w:?}/$c"
  done
  rm -rf "$w"
  echo "attach stand-in: $n judged, $bad failed"
  [ $bad = 0 ]
}

attach_standin "$@"
