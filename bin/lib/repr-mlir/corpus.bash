# bin/repr-mlir corpus ...: ML1's verbs (doc/mlir/CORPUS.md), sourced by bin/repr-mlir with its variables (root, main, src,
# llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
corpora_edn=$root/test/mlir/corpora.edn

corpus_usage() {
  cat >&2 <<'USAGE'
bin/repr-mlir corpus src [--verify|--force]   the parts of the pinned tarball (test/mlir/corpora.edn's :extract) extracted into
                                              $REPR_MLIR_SRC (default MAIN/.tmp/mlir/src) after its SHA-256 is checked; nothing
                                              done when the extraction is current (a stamp, or every :extract path there);
                                              --verify: the tarball's member list against the files there, size for size
bin/repr-mlir corpus check                    the pin's SHA-256 and SHA-512 against the tarball's bytes (and against test/cpp/corpora.edn's
                                              entry), nothing extracted
bin/repr-mlir corpus passes [--record]        the registered passes and options scanned from the pinned sources, against
                                              test/mlir/corpus-passes.edn (--record rewrites it)
bin/repr-mlir corpus list [CORPUS] [--sections]  CORPUS's (default core-tier) files and kinds; --sections: a row a section
bin/repr-mlir corpus classify [--record] [--table] [--no-controls] [CORPUS...]
                                              every corpus's files split into sections and classified, judged against
                                              test/mlir/corpus-{tier.tsv,files.tsv,counts.edn} and the controls of
                                              test/mlir/controls-corpus.edn (--record rewrites the records)
USAGE
  exit 2
}

corpus_edn() { arbace_tool -e "(let [c (read-string (slurp \"$corpora_edn\"))] $1)"; }

corpus_pin() { # KEY: a field of the pin
  corpus_edn "(println (get-in c [:pins :llvmorg-23.1.5 $1]))"
}

corpus_tarball() { echo "$main/$(corpus_pin :fetched-into)"; }

corpus_check() {
  local tb s256 s512 want256 want512 cpp256
  tb=$(corpus_tarball); want256=$(corpus_pin :sha256); want512=$(corpus_pin :sha512)
  [ -f "$tb" ] || { echo "repr-mlir corpus: $tb is not on this host (the tarball is the C++ crop's pin too, fetched into .tmp/llvm/: bin/repr-cpp pins check)" >&2; return 1; }
  s256=$(sha256sum "$tb" | cut -d' ' -f1); s512=$(sha512sum "$tb" | cut -d' ' -f1)
  [ "$s256" = "$want256" ] && [ "$s512" = "$want512" ] ||
    { echo "repr-mlir corpus: $tb's digests are not its pin's (SHA-256 $s256, pin $want256)" >&2; return 1; }
  cpp256=$(arbace_tool -e "(let [c (read-string (slurp \"$root/test/cpp/corpora.edn\"))] (println (get-in c [:pins :llvmorg-23.1.5 :sha256])))")
  [ "$cpp256" = "$want256" ] ||
    { echo "repr-mlir corpus: test/cpp/corpora.edn's :llvmorg-23.1.5 pin ($cpp256) is not this crop's ($want256)" >&2; return 1; }
  echo "repr-mlir corpus: pin :llvmorg-23.1.5 ok ($(stat -c %s "$tb") bytes, SHA-256 and SHA-512 as pinned, test/cpp/corpora.edn's entry the same)"
}

# the :extract paths, a line each, under the pin's :top
corpus_extract_paths() { corpus_edn '(doseq [p (:extract c)] (println p))'; }

corpus_src_current() { # 0 when every :extract path is there (and the stamp, when there is one, names this pin and list)
  local top=$llvm_project p stamp=$src/.corpus-src.stamp key
  key=$( { corpus_pin :sha256; corpus_extract_paths; } | sha256sum | cut -c1-64)
  if [ -f "$stamp" ]; then [ "$(cat "$stamp")" = "$key" ] || return 1; fi
  while read -r p; do [ -e "$top/$p" ] || return 1; done < <(corpus_extract_paths)
  return 0
}

corpus_src() {
  local mode=${1:-} tb top key stamp=$src/.corpus-src.stamp paths=()
  tb=$(corpus_tarball); top=$(corpus_pin :top)
  case $mode in
    --verify)
      corpus_check || return 1
      # the member list of the tarball under the extracted paths against the extraction: every file, its size
      mapfile -t paths < <(corpus_extract_paths | sed "s|^|$top|")
      tar -tvJf "$tb" "${paths[@]}" 2>/dev/null | awk '$1 ~ /^-/ { n=$3; $1=$2=$3=$4=$5=""; sub(/^ +/,""); print n "\t" $0 }' | LC_ALL=C sort -k2 > "$TMPDIR/corpus-members.tsv"
      ( cd "$src" && awk -F'\t' '{ print $2 }' "$TMPDIR/corpus-members.tsv" | while read -r f; do stat -c '%s	%n' "$f" 2>/dev/null || echo "-	$f"; done ) | LC_ALL=C sort -k2 > "$TMPDIR/corpus-present.tsv"
      if cmp -s "$TMPDIR/corpus-members.tsv" "$TMPDIR/corpus-present.tsv"; then
        echo "repr-mlir corpus: the extraction under $src matches the tarball ($(wc -l < "$TMPDIR/corpus-members.tsv") files, sizes equal)"
      else
        echo "repr-mlir corpus: the extraction under $src differs from the tarball's members:" >&2
        diff "$TMPDIR/corpus-members.tsv" "$TMPDIR/corpus-present.tsv" | head -20 >&2; return 1
      fi ;;
    --force|"")
      # the stamp is written last: without it an extraction under way is not current (its paths exist before its files are whole)
      if [ "$mode" != --force ] && [ -f "$stamp" ] && corpus_src_current; then echo "repr-mlir corpus: the extraction under $src is current, nothing done"; return 0; fi
      corpus_check || return 1
      mkdir -p "$src"
      # GG5 (2026-12-16): one extraction at a time (every mlir chain's first command is corpus src, together in a clean run,
      # into the main checkout's one tree), the stamp checked again once the lock is ours; the stamp is written last
      (
        flock 9
        if [ "$mode" != --force ] && [ -f "$stamp" ] && corpus_src_current; then echo "repr-mlir corpus: the extraction under $src is current, nothing done"; exit 0; fi
        mapfile -t paths < <(corpus_extract_paths | sed "s|^|$top|")
        echo "repr-mlir corpus: extracting ${#paths[@]} paths of $(basename "$tb") into $src"
        tar -xJf "$tb" -C "$src" "${paths[@]}" || exit 1
        key=$( { corpus_pin :sha256; corpus_extract_paths; } | sha256sum | cut -c1-64)
        echo "$key" > "$stamp.$$" && mv "$stamp.$$" "$stamp"
      ) 9> "$src.lock" ;;
    *) corpus_usage ;;
  esac
}

corpus_run() { # VERB ARGS...: arbace.mlir.corpus's -main
  arbace_tool -m arbace.mlir.corpus "$@" --root "$root" --src "$src"
}

case ${1:-} in
  src) shift; corpus_src "$@" ;;
  check) corpus_check ;;
  passes|list|classify) corpus_run "$@" ;;
  *) corpus_usage ;;
esac
