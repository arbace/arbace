# The key of javac's tool executable (bin/arbace-go --build-java; doc/classes/JAVA-FRONTEND-SURVEY.md,
# JFS30 (b), "As built: JN5"): what the tool is built from, so that the provenance files repr/java
# writes on it (jdk/provenance.edn, jdk/javac/provenance.edn, test/java-fixtures/provenance.edn)
# name it alike for two builds of one commit, which its bytes (the version map: the commit) do
# not. Sourced, after setting root (the checkout). Defines:
#
#   arbace_javac_key ROOT  prints the SHA-256 of the sources the tool is built from: those of
#                          bin/arbace-go's gate_key (Arbace's sources, go/, overlay/ with javac's
#                          variants and jrt's own Java, jdk/ with javac's forms and edge and the
#                          platform's pin, x509roots/, the build's scripts, the seed's and Go's
#                          pins, Go's version), and bin/javac-vendor, the tool build's own
#                          command (GTS72 (a), doc/GATE-SURVEY.md), without what repr/java writes (the provenance
#                          files above: the tool's output, which names the key; the suite's
#                          fixtures, the test build's input) and the check scripts of
#                          bin/lib/repr-* and bin/lib/frozen.bash (they run the tool, they do not
#                          build it), and since PYS30 (a) every path of bin/lib/version.bash's
#                          arbace_crop_paths (the crops' namespaces too: the tool embeds repr/java alone).
#                          From the user's 2026-11-03 decision until W2 the crops' Go forms
#                          go/arbace/{oi,scm,scminterp,py,libm}{.ae,/} were left out too; since W2 (doc/W-WINDOW.md)
#                          j2g --program copies them into every program, javac's tool included
#                          (arbace/j2g/main.ae), so the key hashes them (review 341, I1)
#   arbace_javac_fresh WHO EXE
#                          prints EXE's key, recorded beside it by the tool build (EXE.key), when
#                          it is the checkout's; else stops (status 1) with a message naming the
#                          build, or with REPR_JAVA_STALE_OK=1 (experiments) warns and prints it.
#                          The checkout's key is the one bin/gate computed and hands its steps
#                          (GATE_JAVAC_KEY, when GATE_JAVAC_KEY_ROOT is this checkout: GTS71 (c),
#                          GTS87 (a), doc/GATE-SURVEY.md), so that a step hashes none of the tool's
#                          sources; else arbace_javac_key's, hashed here

# the crops' paths, one list for every key (bin/lib/version.bash's arbace_crop_paths, PYS30 (a))
[ -n "${arbace_crop_paths+x}" ] || . "$(dirname "${BASH_SOURCE[0]}")/version.bash"

# (a find or a sha256sum that fails is no key, as version.bash's: nothing printed, status 1)
arbace_javac_key() {
  (set -o pipefail; cd "$1" && k=$({ {
    find arbace go overlay jdk x509roots bin/lib tamago/goroot tools/godump -type f ! -path jdk/provenance.edn ! -path jdk/javac/provenance.edn \
         ! -path 'bin/lib/repr-java/*' ! -path 'bin/lib/repr-go/*' ! -path 'bin/lib/repr-clojure/*' \
         ! -path 'bin/lib/repr-haskell/*' ! -path 'bin/lib/repr-rust/*' ! -path bin/lib/frozen.bash ! -path bin/lib/java26.bash ! -path bin/lib/jdk26u.bash ! -path bin/lib/arbace2026.bash \
         ! -path bin/lib/gate-run.bash "${arbace_not_crops[@]}" | LC_ALL=C sort \
    && printf '%s\n' seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256 bin/arbace-go bin/j2g bin/repr-go bin/build-go bin/jrt bin/seed bin/goi bin/javac-vendor
  } | xargs -d '\n' sha256sum \
    && cat "${ARBACE_GOROOT:-/root/tamago-go}/VERSION"; } | sha256sum | cut -c1-64) && echo "$k" \
     || { echo "arbace_javac_key: what it hashes could not be read (named above): no key" >&2; exit 1; })
}

# arbace_javac_rest_key ROOT: arbace_javac_key's files less those that reach the tool only as the
# program j2g makes (arbace/, go/, jdk/, overlay/jdk/; doc/GATE-SURVEY.md, GT5): with the tool's units
# (DIR/units.tsv, bin/javac-vendor tool) bin/gate's program host :javac-prog
arbace_javac_rest_key() {
  (set -o pipefail; cd "$1" && k=$({ {
    find overlay x509roots bin/lib -type f ! -path 'overlay/jdk/*' \
         ! -path 'bin/lib/repr-java/*' ! -path 'bin/lib/repr-go/*' ! -path 'bin/lib/repr-clojure/*' \
         ! -path 'bin/lib/repr-haskell/*' ! -path 'bin/lib/repr-rust/*' ! -path bin/lib/frozen.bash ! -path bin/lib/java26.bash ! -path bin/lib/jdk26u.bash ! -path bin/lib/arbace2026.bash \
         ! -path bin/lib/gate-run.bash "${arbace_not_crops[@]}" | LC_ALL=C sort \
    && printf '%s\n' seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256 bin/arbace-go bin/j2g bin/repr-go bin/build-go bin/jrt bin/seed bin/goi bin/javac-vendor
  } | xargs -d '\n' sha256sum \
    && cat "${ARBACE_GOROOT:-/root/tamago-go}/VERSION"; } | sha256sum | cut -c1-64) && echo "$k" \
     || { echo "arbace_javac_rest_key: what it hashes could not be read (named above): no key" >&2; exit 1; })
}

arbace_javac_fresh() {
  local who=$1 e=$2 k want
  k=$([ ! -f "$e.key" ] || cat "$e.key")
  # GTS87 (a): the gate's key of this checkout, handed to its steps (gate_env), else hashed
  if [ -n "${GATE_JAVAC_KEY:-}" ] && [ "${GATE_JAVAC_KEY_ROOT:-}" = "$(cd "$root" && pwd -P)" ]; then
    want=$GATE_JAVAC_KEY
  else
    want=$(arbace_javac_key "$root") || { echo "$who: no key of the checkout's: $e not judged, not used" >&2; return 1; }
  fi
  if [ -z "$k" ] || [ "$k" != "$want" ]; then
    if [ "${REPR_JAVA_STALE_OK:-}" = 1 ]; then
      echo "$who: warning: $e is not built from the checkout's sources (key ${k:-none}, the checkout's $want); used anyway (REPR_JAVA_STALE_OK=1)" >&2
      [ -n "$k" ] || k=unknown
    else
      echo "$who: $e is not built from the checkout's sources (its key ${k:-none, no $e.key}, the checkout's $want)" >&2
      echo "$who: rebuild it: bin/javac-vendor build (or REPR_JAVA_STALE_OK=1 to use it anyway)" >&2
      return 1
    fi
  fi
  echo "$k"
}
