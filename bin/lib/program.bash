# The functions of a program's build (RPS97 (b), doc/FULL-SUPPORT-SURVEY.md, "As built: RPS97 (b)"):
# the base (the shipped build whose compiled namespaces a program reuses, and its key), the linker's
# flags, and the calls of bin/j2g --program and bin/build-go with the flags every program build
# shares. Sourced by bin/arbace-go (--build, --build-program), bin/clojure-tests (--aot) and
# bin/java-check (the compiled level); each keeps what is its own (the suite's hook, the shards, the
# refusals). The caller defines $root; the base's functions also use $dir (target/arbace-go),
# $programs, $discard, since and build, as bin/arbace-go defines them.

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "$root/bin/lib/version.bash"
. "$root/bin/lib/c2j-units.bash"
. "$root/bin/lib/code-stamp.bash"

# the linker's flags of the executables' final links (image, pgo_build), set in ldflags by
# link_flags: without the symbol table and DWARF (-s -w; amendment SZ1): Go's own tables
# (pclntab), which panics' traces, jrt's stack traces and profiles read, stay;
# ARBACE_GO_SYMBOLS=1 keeps them (go tool nm, debuggers). And Arbace's version
# (bin/lib/version.bash; J2G-SPEC §10.6): the main package's arbaceVersion, set with -X, read
# from the checkout (or VERSION in a tarball) at link time, so j2g's output and the image of
# prepared namespaces hold none. The first link (bin/build-go) leaves it empty: its executable
# only prepares the image
link_flags() {
  local v f
  v=$(arbace_version "$root") || return 1
  f="-X 'main.arbaceVersion=$v'"
  [ "${ARBACE_GO_SYMBOLS:-}" = 1 ] || f="-s -w $f"
  ldflags=("-ldflags=$f")
}

# aot_key: what the compiled namespaces' tree is a function of (standalone S6, SA144, SA157):
# the runtime key (bin/lib/version.bash; the program that compiles them has that runtime) and
# Arbace's sources (the namespaces compiled and the back end, arbace.c2j, which compiles them):
# bin/lib/version.bash's arbace_aot_key, the embedded ones since GT2 (doc/GATE-SURVEY.md, GTS5 (a)); and c2j's switches when one is set
aot_key() { local k; k=$(arbace_aot_key "$root") && arbace_switched "$k" aot; }

# aot_key_write DIR: records the key of the tree DIR just made, in DIR.key, and beside it the runtime
# key it was made with, in DIR.runtime (JCS76 (a): aot_key hashes the runtime with Arbace's
# sources, so it cannot be read back; a tree copied without its executable still names its
# runtime, which bin/java-check's compiled level reads)
aot_key_write() { { aot_key > "$1.key" && arbace_runtime_key "$root" > "$1.runtime"; } || { rm -f "$1.key" "$1.runtime"; return 1; }; }

# seed_aot HOST OUT: stage 0's compiled namespaces (RPS95 (b)): HOST, an executable of the
# checkout's runtime, compiles the checkout's namespaces into OUT/aot and records OUT/aot.key and
# OUT/aot.runtime, so that OUT, bin/seed --build's directory, serves --build-program as a base
# (program_base). Status 1: HOST's runtime is not the checkout's (nothing made); 2: the compiling
# failed. One at a time (the log is shared)
seed_aot() {
  local host=$1 out=$2 variant=-seed
  mkdir -p "$dir" "$root/.tmp"
  (
    flock 9
    host_compiles "$host" 2>&1 || exit 1
    host_compile "$host" "$out/aot" || exit 2
    aot_key_write "$out/aot"
  ) 9> "$root/.tmp/seed-aot.lock"
}

# host_compile HOST OUT: the checkout's namespaces compiled to Java forms into OUT by HOST, when
# HOST's runtime is the checkout's (the :runtime of its version map, SA144): HOST prepares them
# from the checkout's sources (ARBACE_PATH_FIRST, as embedded ones, analyzed afresh: no compiled
# loader, no image), in the order the program's namespaces.txt lists them, then arbace.c2j
# compiles the units (host_compiles first: status 1 when HOST's runtime differs); status 2 when
# the compiling failed. Its log's aot: lines say the prepare's and the emission's milliseconds apart (DH1's first
# measurement, doc/DEFINITION-HASH-SURVEY.md §2.1, §11: the prepare the namespaces' loads and the units' analysis, the
# emission c2j's load and run)
host_compiles() {
  local host=$1 key hkey
  . "$root/bin/lib/version.bash"
  key=$(arbace_runtime_key "$root") || return 1
  hkey=$(env -u ARBACE_NO_AOT "$host" -e '(print (:runtime *arbace-version*))' 2>"$discard")
  # ARBACE_AOT_ONEPASS=force: one run whatever the host (measurements; not for a fixpoint)
  if [ "$key" != "$hkey" ] && [ "${ARBACE_AOT_ONEPASS:-}" != force ]; then
    echo "== the namespaces compiled after a first build (the host's runtime is not the checkout's)" >&2
    return 1
  fi
}
# embedded_nss HOST: the embedded namespaces as j2g lists them (namespaces.txt), one a line, in their order: arbace/'s
# namespaces of arbace.j2g.embed/sources (the files embed.ae's excluded leaves in), as HOST reads the checkout. host_compile
# requires each, and c2j compiles every unit that loads; bin/lib/attach/program.bash's attach_embedded (queue 807, doc/core/SPEC.md
# §17.12, CR10-A28) loads them as host_compile does and refuses a namespace of arbace_crop_paths among those they load
embedded_nss() {
  (cd "$root" && ARBACE_PATH=$root "$1" -e '(require (quote arbace.j2g.embed) (quote arbace.string))
(doseq [[p text] (sort (arbace.j2g.embed/sources "."))
        :when (and (arbace.string/starts-with? p "arbace/") (arbace.string/ends-with? p ".ae") (re-find #"(?m)^\(ns( |$)" text))]
  (println (-> (subs p 0 (- (count p) 3)) (arbace.string/replace "/" ".") (arbace.string/replace "_" "-"))))')
}
host_compile() {
  local host=$1 out=$2 nss t0
  t0=$(date +%s)
  echo "== the namespaces compiled by the host (arbace.c2j; its runtime is the checkout's)" >&2
  mkdir -p "$dir"
  # the embedded namespaces as j2g lists them (namespaces.txt)
  # HOST_COMPILE_NSS, HOST_COMPILE_PATH: other namespaces and a source root before the checkout (bin/arbace-go --host-compile-check)
  nss=${HOST_COMPILE_NSS:-}
  [ -n "$nss" ] || nss=$(embedded_nss "$host" | tr '
' ' ') || return 1
  rm -rf "$out"
  # a namespace that does not load, or a source c2j does not compile, fails the compiling (status 2): jcs127's day test (2026-11-15),
  # a syntax error at arbace/classes/interp.ae:537 left arbace.classes.interp and arbace.classes.native out ("159 sources compiled
  # ... 0 failed") of a build that exited 0
  printf '(def prepare-bad (atom []))
(def prepare-t0 (System/currentTimeMillis))
(doseq [n (quote [%s])]
  (try (require n) (catch Throwable e (println "image: not prepared:" n (.getMessage e)) (swap! prepare-bad conj n))))
(when (seq @prepare-bad) (println "image:" (count @prepare-bad) "namespaces not prepared") (shutdown-agents) (System/exit 1))
(def prepare-t1 (System/currentTimeMillis))
(require (quote arbace.c2j.main))
(let [r (arbace.c2j.main/run "%s" nil)]
  (println "aot: the prepare" (- prepare-t1 prepare-t0) "ms, the emission" (- (System/currentTimeMillis) prepare-t1) "ms (c2j loaded and run)")
  (println "aot:" (count (:compiled r)) "sources compiled," (:classes r) "classes;" (count (:failed r)) "failed")
  (doseq [[s m] (:failed r)] (println "aot: not compiled:" s m))
  (when (seq (:failed r)) (shutdown-agents) (System/exit 1)))
' "$nss" "$out"     > "$dir/host-compile$variant.ae"
  local mem units stamp= path unsourced st=0; mem=$(compile_memlimit); units=$(c2j_units_dir)
  path=${HOST_COMPILE_PATH:+$HOST_COMPILE_PATH:}$root
  [ -z "$units" ] || stamp=$(arbace_code_stamp "$path" "$root/go/arbace/jrt") || return 2 # before the sources load: what the units' key names
  rm -f "$dir/host-compile$variant.loads"
  (cd "$root" && { [ -z "$mem" ] || export "$mem"; } && GOGC=${GOGC:-400} ARBACE_C2J_UNITS=$units ARBACE_CODE_STAMP=$stamp ARBACE_COMPILE=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 \
     ARBACE_PATH=$path ARBACE_AOT_ROOT=$root ARBACE_PREPARE=$dir/host-compile$variant.image \
     ARBACE_LOADED_LOG=$dir/host-compile$variant.loads "$host" "$dir/host-compile$variant.ae") > "$dir/host-compile$variant.log" 2>&1 || st=$?
  # the caller's own log of loads (the gate's audit: a step's :never-loads, test/gate/loads.edn) has this compile's too
  if [ -n "${ARBACE_LOADED_LOG:-}" ] && [ -f "$dir/host-compile$variant.loads" ]; then cat "$dir/host-compile$variant.loads" >> "$ARBACE_LOADED_LOG" || return 2; fi
  [ "$st" = 0 ] || { tail -20 "$dir/host-compile$variant.log" >&2; echo "arbace-go: the host's compilation failed" >&2; return 2; }
  # every namespace loaded from a source of ARBACE_PATH (review dh4-1220, M2's sibling): one the checkout has no source of was
  # read from the host's embedded copy, which a first build kept by its key (DH4) may hold from older sources, where a
  # build from scratch fails
  unsourced=$(host_compile_unsourced "$dir/host-compile$variant.loads" ${HOST_COMPILE_PATH:+"$HOST_COMPILE_PATH"} "$root")
  if [ -n "$unsourced" ]; then
    echo "arbace-go: the host's compilation loaded namespaces no source of ARBACE_PATH has (the host's embedded copies): $(echo $unsourced)" >&2
    return 2
  fi
  grep '^aot:' "$dir/host-compile$variant.log" >&2
  if grep -q '^image: not prepared:\|^aot: not compiled:' "$dir/host-compile$variant.log"; then
    echo "arbace-go: the host's compilation failed: a namespace not prepared or not compiled ($dir/host-compile$variant.log)" >&2; return 2
  fi
  c2j_units_trim "$units" >&2
  [ -f "$out/packages.edn" ] || { echo "arbace-go: the host compiled nothing ($dir/host-compile$variant.log)" >&2; return 2; }
  echo "   compiled: $(since "$t0")" >&2
}

# host_compile_unsourced LOG DIR...: the scriptbases RT.load logged in LOG (ARBACE_LOADED_LOG) that none of the directories DIR
# has a source of (.ae, .clj or .cljc), one a line
host_compile_unsourced() {
  local log=$1 s d e found; shift
  [ -f "$log" ] || return 0
  LC_ALL=C sort -u "$log" | while IFS= read -r s; do
    [ -n "$s" ] || continue
    found=
    for d in "$@"; do for e in .ae .clj .cljc; do [ -f "$d/$s$e" ] && { found=1; break 2; }; done; done
    [ -n "$found" ] || echo "$s"
  done
}

# compile_memlimit: GOMEMLIMIT=... for the build's Arbace processes that prepare and compile the namespaces
# (host_compile, bin/arbace-go's prepare and reader_compile): under GOGC 400 alone the host's compilation of
# javac's tool's namespaces reached 29.9 GiB (2026-11-20), whose live heap is at most about a fifth of that
# (GOGC 400: a heap goal five times the live heap; not measured apart). In bounded steps (doc/go/BUILD.md,
# "The build in bounded steps") ARBACE_COMPILE_GOMEMLIMIT, default 16GiB capped by the gate's admission
# (bin/gate-policy mem); nothing with ARBACE_BUILD_CHUNKS=0 (the environment's, as before). Printed as an env
# word (empty: none)
compile_memlimit() {
  [ "${ARBACE_BUILD_CHUNKS:-1}" != 0 ] || return 0
  echo "GOMEMLIMIT=${ARBACE_COMPILE_GOMEMLIMIT:-$("$root/bin/gate-policy" mem 16GiB)}"
}

host_arch() { case $(uname -m) in aarch64) echo arm64 ;; *) echo amd64 ;; esac; }

# program_base: the shipped build whose compiled namespaces the program reuses (sets base_exe,
# base_aot): ARBACE_PROGRAM_BASE (a --build's directory, or a directory holding arbace, aot/ and
# aot.key, as the gate's cache), else target/arbace-go, else the gate's build at the checkout's key,
# ARBACE_GATE_EXES/KEY20/amd64 (arbace_gate_cache, bin/lib/gate-cache.bash; ARBACE_GATE_CACHE overrides),
# then stage 0, target/seed (bin/seed --build keeps its compiled namespaces, RPS95 (b)), the
# first whose compiled namespaces' key is the checkout's (aot_key: the runtime and Arbace's
# sources) and whose executable's runtime is the checkout's; else stage 0's compiled again when its
# runtime is the checkout's (seed_aot), else a --build for the host's architecture first
# (the build made when there is none is the sourcing script's own function build; bin/arbace-go's, which builds in this process, under
# the lock of target/arbace-go: the others start bin/arbace-go --build, which takes it)
program_build=build
program_base() {
  local k rk c e
  k=$(aot_key) && rk=$(arbace_runtime_key "$root") || return 1
  for c in ${ARBACE_PROGRAM_BASE:-} "$dir" "$(arbace_gate_cache "$root")/amd64" "$root/target/seed"; do
    e=$c/$(host_arch)/arbace; [ -x "$e" ] || e=$c/arbace
    [ -x "$e" ] && program_aot_current "$c/aot" || continue
    mkdir -p "$programs"
    [ "$(env -u ARBACE_NO_AOT "$e" -e '(print (:runtime *arbace-version*))' 2> "$programs/.runtime.err")" = "$rk" ] || continue
    base_exe=$e base_aot=$c/aot
    echo "== the shipped build's compiled namespaces: $base_aot (key ${k:0:12}; $base_exe)" >&2
    return 0
  done
  # stage 0 (bin/seed --build) of the checkout's runtime, its compiled namespaces made before the
  # sources of arbace/ changed or never (RPS95 (b)): compiled again by it, no --build first
  e=$root/target/seed/$(host_arch)/arbace
  if [ -x "$e" ] && [ "$(env -u ARBACE_NO_AOT "$e" -e '(print (:runtime *arbace-version*))' 2> "$programs/.runtime.err")" = "$rk" ]; then
    echo "== stage 0's compiled namespaces made (its runtime is the checkout's; $root/target/seed/aot)" >&2
    if (seed_aot "$e" "$root/target/seed") >&2; then
      base_exe=$e base_aot=$root/target/seed/aot
      return 0
    fi
  fi
  echo "== no shipped build of the checkout's compiled namespaces (key ${k:0:12}): --build for $(host_arch) first" >&2
  (arches=$(host_arch) $program_build) || return 1
  base_exe=$dir/$(host_arch)/arbace base_aot=$dir/aot
}

# program_aot_current AOTDIR: AOTDIR holds compiled namespaces (packages.edn) whose key, AOTDIR.key,
# is the checkout's (aot_key: the runtime and Arbace's sources). The base's test, in one place
program_aot_current() {
  local k
  [ -f "$1/packages.edn" ] && [ -f "$1.key" ] && k=$(aot_key) && [ "$(cat "$1.key")" = "$k" ]
}

# program_overlay: the patched Go runtime's overlay file (bin/jrt overlay), printed
program_overlay() { (cd "$root" && bin/jrt overlay | tail -1); }

# program_j2g EXE LOG OUT ARG...: bin/j2g --program ARG... --out OUT on the executable EXE (the tools'
# host of the run), output in LOG; the status is j2g's. $program_heavy, when set, prefixes the
# command (a heavy slot, bin/java-check's)
program_j2g() {
  local exe=$1 log=$2 out=$3
  shift 3
  (cd "$root" && J2G_GO_EXE=$exe REPR_GO_EXE=$exe ${program_heavy:-} bin/j2g --program "$@" --out "$out") > "$log" 2>&1
}

# program_refused EXE REPORT AOT...: the classes of ours that j2g refused (REPORT, its OUT/report.edn), one a line with the reason,
# read by EXE; status 1 when there is one, 2 when they cannot be told. Ours are the classes c2j wrote (each AOT's packages.edn: the
# namespaces' and the Java forms compiler's) and the runtime's (arbace/lang/). j2g ends well with a refused class: its uses throw
# UnsupportedOperationException when they run, a fn's where it is made (c2j-recur-1231). A program's own Java classes and the JDK's
# may be refused (GH6 (iv): a type outside the world; the report's :refused), and a method alone (j2g-method-refuse-1201: it names
# such a class); those are said on stderr, a method of ours by name, and stop nothing. One class of ours is refused in every build and
# is let through by its name and that reason alone: arbace.lang.XMLHandler, for java.xml is not in the world (clojure.xml's reader)
program_refused() {
  local exe=$1 report=$2 out st=0; shift 2
  [ -f "$report" ] || { echo "arbace-go: no report of j2g's: $report" >&2; return 2; }
  out=$(env -u ARBACE_NO_AOT PROGRAM_REFUSED_REPORT="$report" PROGRAM_REFUSED_AOT="$(printf '%s\n' "$@")" "$exe" -e '
(let [r (read-string (slurp (System/getenv "PROGRAM_REFUSED_REPORT")))
      ours (set (mapcat (fn [d] (keys (read-string (slurp (str d "/packages.edn"))))) (remove empty? (.split (System/getenv "PROGRAM_REFUSED_AOT") "\n"))))
      ours? (fn [^String n] (or (.startsWith n "arbace/lang/") (ours n)
                                (some (fn [i] (and (= \$ (.charAt n i)) (ours (subs n 0 i)))) (range (count n)))))
      known {"arbace/lang/XMLHandler" "superclass org/xml/sax/helpers/DefaultHandler unavailable"}
      failed (into (sorted-map) (map (fn [[n why]] [n why]) (concat (:analysis-failures r) (:stubbed (:refused r)) (:dropped (:refused r)))))
      line (fn [n why] (str "class " (.replace ^String n "/" ".") ": " (.replaceAll (str why) "\\s+" " ")))
      [left failed] ((juxt filter remove) (fn [[n why]] (= why (known n))) failed)
      [bad others] ((juxt filter remove) (comp ours? key) failed)]
  (when-not (and (map? r) (contains? r :analysis-failures)) (println "no :analysis-failures in" (System/getenv "PROGRAM_REFUSED_REPORT")) (System/exit 2))
  (doseq [[n why] left] (binding [*out* *err*] (println (str "   left out as known: " (line n why)))))
  (when (or (seq others) (seq (:refused-methods r)))
    (binding [*out* *err*]
      (println (str "   j2g refused " (count others) " classes not of ours and " (count (:refused-methods r)) " methods alone (their uses throw; " (System/getenv "PROGRAM_REFUSED_REPORT") ")"))
      (doseq [[n mn md why] (:refused-methods r) :when (ours? n)] (println (str "   a method of ours refused alone: " (.replace ^String n "/" ".") "." mn md ": " (.replaceAll (str why) "\\s+" " "))))))
  (doseq [[n why] bad] (println (line n why)))
  (System/exit (if (seq bad) 1 0)))') || st=$?
  [ -z "$out" ] || printf '%s\n' "$out"
  [ "$st" = 0 ] || [ -n "$out" ] || st=2
  return $st
}

# program_dwarf_flags: bin/arbace-go --build-program's go flags beside program_build_go's (the user's decision of
# 2026-12-02: DWARF off in program builds only; J2G-SPEC §4.2, "As built: the program's packages"): no DWARF for the
# packages j2g makes for the program (jrt, lang, a split program's arbace/jp and arbace/jpdyn...), a quarter of their
# objects (Go's object format keeps block offsets as uint32: no object may reach 4 GiB). The link drops DWARF anyway
# (-s -w). Only those packages: their Go is the program's own (its world), compiled for it whatever the flags, while
# std, goi's, pyi's, ci's and the compiled namespaces' packages are the gate build's and keep hitting Go's cache
# (gcflags are in the action ID). bin/java-check's and bin/clojure-tests' program builds keep DWARF (their builds
# unchanged)
program_dwarf_flags=(--go-flag "-gcflags=arbace/jrt=-dwarf=false" --go-flag "-gcflags=arbace/lang=-dwarf=false"
                     --go-flag "-gcflags=arbace/jp...=-dwarf=false")

# program_build_go EXE ARCH WORK OUT LOG PROG [ARG...]: bin/build-go of j2g's program PROG (its out/prog)
# into the executable OUT, for ARCH, in the work module WORK, output in LOG: the flags every
# program build shares (the lines layout, repr/go's print cache, the overlay, x509roots), ARG... (a
# go flag, a root) beside them; the status is build-go's
program_build_go() {
  local exe=$1 arch=$2 work=$3 out=$4 log=$5 prog=$6 overlay
  shift 6
  overlay=$(program_overlay) || return 1
  (cd "$root" && REPR_GO_EXE=$exe ${program_heavy:-} bin/build-go --line-file --arch "$arch" --work "$work" -o "$out" \
     --print-cache "$root/.tmp/repr-go-print-cache" --overlay "$overlay" --root "$root/x509roots" "$@" "$prog") > "$log" 2>&1
}
