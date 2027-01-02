# Arbace's version (doc/VENDOR-NOTES.md, hand change 20), for bin/arbace-go (the Go program's
# arbaceVersion, set with go build -ldflags -X) and bin/seed --make (the seed's SEED.edn; until
# S4 also the JVM stages' resource arbace/version.edn). Sourced. Defines:
#
#   arbace_version ROOT  prints the version map, read by *arbace-version*:
#                          {:describe "arbace-for-go1.27.1-v1-6-ge2a9f6b" :commit "<40 hex>" :dirty false
#                           :runtime "<64 hex>"} (:runtime: arbace_runtime_key, below)
#                        In a git checkout whose top level is ROOT: git describe --tags --match 'arbace-*'
#                        --always --dirty, git rev-parse HEAD, and :dirty when describe ends -dirty
#                        (tracked files modified; the gitignored target/ and .tmp/ do not
#                        count). Otherwise (a tarball, possibly unpacked inside another git
#                        repository, as abuild's src/ in aports) ROOT/VERSION as git archive
#                        filled it (export-subst): :dirty false, :describe the short commit
#                        when no tag describes it. Neither: {:describe "unknown" :commit nil
#                        :dirty nil}.
#                        ARBACE_VERSION set (bin/seed --verify sets it to the seed's own :version): printed
#                        instead of the computed map, when its :commit is HEAD, the tree is clean and its
#                        :runtime the checkout's; else refused (status 1). The describe abbreviates to 12
#                        (queue 037, finding 1: git's automatic length grows with the repository).
#
# The describe takes the milestone and freeze tags alone, --match 'arbace-*' (GG1, doc/GREAT-GREAT-SURVEY.md, GGS7 (a)): a
# seed's release tag seed-ID is a git tag of the repository (GitHub's releases), and on main's history it would otherwise
# become every build's version; main descends from the freezes, so it reads <last milestone or freeze tag>-<commits
# since>-g<hash>; the frozen branches' later tags (v2, v3 on arbace-for-java-26) are not ancestors of main and never show.
# A clone with no such tag (the fresh repository before its first tag) describes the abbreviated commit. VERSION's
# export-subst takes the same match.

# The crops' files out of every key (PYS30 (a), the user 2026-11-04; doc/GATE-SURVEY.md, "As built: GT9 (write-ahead)", the keys
# commit): one list, find's -path patterns, that gate_key and gate_rest_key (bin/arbace-go), arbace_runtime_key,
# arbace_embedded_sources (here), arbace_javac_key and arbace_javac_rest_key (bin/lib/javac-key.bash) all leave out, so that a
# crop's commit (its namespaces, its Go forms, its scripts' libraries) rebuilds no executable, no javac tool and no compiled
# namespaces, and reruns no step on :gate, :prog, :javac or :javac-prog. In step with arbace/j2g/embed.ae's excluded (the
# namespaces no executable embeds) and test/gate/audit.ae's hosts (test/gate/gate-key-crops-test.bash checks the three).
# A crop that is embedded (its re-seed window) leaves the list. Not here, as they are C's (embedded since C9) or the four's:
# bin/lib/ci, bin/lib/repr-c (gate_key's own), repr/java (javac's tool embeds it), go/arbace/{ci,cinterp,crt}.
# test/gate/go-packages-test.bash holds it to goi's table: no package that go/arbace/gotable.edn lists, or that one of those imports, is here.
arbace_crop_paths=(
  # the crops' Arbace namespaces (embed.ae's excluded): repr/haskell, rust, ocaml; rsi's and llvmi's tools (W-P5 (a), W-D4 (a))
  arbace/repr/haskell.ae 'arbace/repr/haskell/*' arbace/repr/rust.ae 'arbace/repr/rust/*' arbace/repr/ocaml.ae 'arbace/repr/ocaml/*'
  arbace/rust.ae 'arbace/rust/*' 'arbace/llvm/*'
  # repr/asm, the assembly crops' bridge (doc/asm/SPEC.md; AX1)
  arbace/repr/asm.ae 'arbace/repr/asm/*'
  # the assembler of the assembly crops: amd64's table generator, matcher, encoder and check (AX2)
  'arbace/asm/*'
  # the shared TableGen (arbace.tablegen, MLS6 (a), queue 633; arbace/asm/tablegen.ae before): the assembly crops' tables and
  # MLIR's (ODS, the intrinsics, bytecode's td tables, the directives), crop-only while only the crops require it
  arbace/tablegen.ae
  # riscv64's second decoder, Go's riscv64asm as Go forms (RV4's Go side, RVS8 (a), RVS20 (a)): built only into the light driver
  # rvgo (bin/repr-asm --arch riscv64 rvgo light); no key hashes asm/, listed as the crop's own Go forms
  'asm/riscv64/go/*'
  # repr/wasm, WebAssembly's bridge, and the Wasm crop's namespaces (arbace.wasm.*: the validator, w2g, the check; doc/wasm/WASM-SURVEY.md
  # §13.2, WAS24 (a), WA1)
  arbace/repr/wasm.ae 'arbace/repr/wasm/*' 'arbace/wasm/*'
  # repr/jvm, the JVM class file's bridge, and the JVM .class crop's namespaces (arbace.jvm.*: b2j, the eval driver; doc/jvm/SPEC.md,
  # doc/classes/CLASSFILE-CROP-SURVEY.md §12.2, JVS15 (a), JV0, JV1)
  arbace/repr/jvm.ae 'arbace/repr/jvm/*' 'arbace/jvm/*'
  # W2 (doc/W-WINDOW.md, the keys at W2): repr/scheme, arbace/scheme, repr/cpp, repr/llvm, arbace/cpp, repr/python and
  # arbace/python embedded (CP180 (a), SC230 (a), PYS28 (a), W-D1 (a)), so they leave the list; not C++'s check tools that
  # compare with an oracle's dump (W-P4 (a))
  arbace/repr/cpp/ncheck.ae arbace/repr/cpp/tcheck.ae arbace/repr/llvm/mutate.ae
  # and the mutants' own verdicts, which only mutate.ae requires (review 341, D341-1 (a), the user 2026-11-18)
  arbace/repr/llvm/expect.ae
  # their Go forms: OCaml's C API (oicapi), pyi's lazy XML parser (expat, pyexpat), hsi's (hs). W2: oi (W-D5 (a), oi alone), si's
  # scm and scminterp, pyi's py and the libm port it imports are copied into the program and listed in goi's table, so they
  # leave the list (gate_key's and the javac key's; out of the runtime key by arbace_runtime_not, W-P3 (a))
  go/arbace/oicapi.ae 'go/arbace/oicapi/*' go/arbace/expat.ae 'go/arbace/expat/*' go/arbace/pyexpat.ae 'go/arbace/pyexpat/*'
  go/arbace/hs.ae 'go/arbace/hs/*'
  # x86i's (the x86-64 integer machine, AX5) and the frame of the machine emulators it runs on, a light driver (AXS51 (a))
  go/arbace/x86i.ae 'go/arbace/x86i/*' go/arbace/emu.ae 'go/arbace/emu/*' go/arbace/a64i.ae 'go/arbace/a64i/*'
  # x86m's (x86i with a kernel's machine around it, ksim-1226), a light driver as x86i's
  go/arbace/x86m.ae 'go/arbace/x86m/*'
  # a64m's (a64i with a kernel's machine around it, ksim64-1226), a light driver as a64i's
  go/arbace/a64m.ae 'go/arbace/a64m/*'
  # what both use to compare two builds of one kernel
  go/arbace/twin.ae 'go/arbace/twin/*'
  # rv64i's (RISC-V's machine on the same frame, RV7; RVS20 (a))
  go/arbace/rv64i.ae 'go/arbace/rv64i/*'
  # ci's functions of machine code on x86i (queue 522c): imported by tools/cirun and cf2g's programs, not by the executable's ci, nor by
  # goi's table (which listed it from 2026-12-18 to 29: every build read the three and no key held them)
  go/arbace/cix86.ae 'go/arbace/cix86/*'
  # wai's (the Wasm engine, a light driver; WAS6 (a), WA4)
  go/arbace/wai.ae 'go/arbace/wai/*'
  # the core's evaluator over wai's machine (CR11 slice 2, doc/core/SPEC.md §22.6): built into wai's light driver alone
  go/arbace/corewasm.ae 'go/arbace/corewasm/*'
  # the core's evaluator over oi's machine (CR11's OCaml slice 2, doc/core/SPEC.md §23.7): built into oi's driver alone
  go/arbace/coreocaml.ae 'go/arbace/coreocaml/*'
  # the core's evaluator over pyi's machine (CR11's Python slice 2, doc/core/SPEC.md §26.9): built into its own driver alone
  go/arbace/corepy.ae 'go/arbace/corepy/*'
  # the core's evaluator over hsi's machine (CR11's Haskell slice 2, doc/core/SPEC.md §27.9): built into its own driver alone
  go/arbace/corehs.ae 'go/arbace/corehs/*'
  # what the core's compiled Haskell needs of hsi's machine (doc/core/SPEC.md §32.32, MC-32): built into its own driver alone
  go/arbace/hscompiled.ae 'go/arbace/hscompiled/*'
  # the managed worlds at the core's boundary (doc/core/SPEC.md §36): built into tools/boundrun alone
  go/arbace/coreworlds.ae 'go/arbace/coreworlds/*'
  # the boundary programs with a machine's side (§20, §36) and the native images' checks by the ISAs' decoders (BACKEND-PILOT.md
  # §9, §17): built into tools/boundrun and tools/flatrun alone, apart from corebound and coreflat, which pyi's _bz2 embeds
  go/arbace/coreunits.ae 'go/arbace/coreunits/*' go/arbace/corecheck.ae 'go/arbace/corecheck/*'
  # pyi's lazy modules (queue 208, 209, 215: _bz2's, _lzma's, _zstd's, _ssl's and _sqlite3's glue; W-P6 (a)). Queue 521
  # (DECISION 521-2 (b)): the C library host go/arbace/clib (its worlds and their compiled packages) and _ctypes's package
  # go/arbace/pyctypes are listed in goi's table, so they leave the list (out of the runtime key by arbace_runtime_not);
  # py-speed-1126: so do _bz2's, _lzma's and _zstd's glue, go/arbace/{pybz2,pylzma,pyzstd} (shutil imports them in every process)
  go/arbace/pyssl.ae 'go/arbace/pyssl/*' go/arbace/pysqlite3.ae 'go/arbace/pysqlite3/*'
  # OCaml's AOT runtime forms (o2j's Java, no executable's)
  'jdk/ocaml/*'
  # the crops' scripts' libraries
  'bin/lib/oi/*' 'bin/lib/repr-cpp/*' 'bin/lib/cppi/*' 'bin/lib/rsi/*' 'bin/lib/hsi/*' 'bin/lib/si/*' 'bin/lib/pyi/*'
  'bin/lib/repr-haskell/*' 'bin/lib/repr-rust/*' 'bin/lib/repr-ocaml/*' 'bin/lib/repr-scheme/*' 'bin/lib/repr-python/*'
  'bin/lib/repr-llvm/*' 'bin/lib/crops/*' 'bin/lib/repr-wasm/*' 'bin/lib/wai/*'
  # RV8 (RVS20 (a)): the riscv64 machine's script helpers (Go on rv64i: goroot-check, go-check)
  'bin/lib/rv64i/*'
  # RV7's torture packs (RVS20 (a)): bin/rv64i-torture's compiler wrapper, the oracle tier's (by hand)
  'bin/lib/rv64i-torture/*'
  # MLIR (doc/mlir/MLIR-SURVEY.md §12.2, MLS21 (a), queue 631): repr/mlir, the crop's namespaces (arbace.mlir.*: ODS, lit, later the
  # verifier and m2g), the shared FileCheck (arbace.filecheck, MLS8 (a): crop-only while only the crops require it), mliri's Go forms
  # (ML8) and the scripts' libraries; mlir/ and test/mlir/ are outside every key already
  arbace/repr/mlir.ae 'arbace/repr/mlir/*' 'arbace/mlir/*' arbace/filecheck.ae 'arbace/filecheck/*' go/arbace/mliri.ae 'go/arbace/mliri/*'
  'bin/lib/repr-mlir/*' 'bin/lib/mliri/*'
  # JavaScript (doc/js/JS-SURVEY.md §13.2, JS0, queue 658): repr/js, the crop's namespaces (arbace.js.*), the reader's and the later
  # interpreter's Go forms (go/arbace/js, go/arbace/jsi) and the scripts' libraries; js/, test/js/ and doc/js/ are outside every key already
  arbace/repr/js.ae 'arbace/repr/js/*' arbace/js.ae 'arbace/js/*' go/arbace/js.ae 'go/arbace/js/*' go/arbace/jsi.ae 'go/arbace/jsi/*'
  'bin/lib/repr-js/*' 'bin/lib/jsi/*'
  # the core's kernel (doc/core/SPEC.md, CR1): arbace.kernel and arbace.kernel.*, evaluated from the checkout by bin/core-kernel,
  # no executable's until a stage embeds them
  arbace/kernel.ae 'arbace/kernel/*'
  # and its tool among C's namespaces, a unit's BTF (it requires arbace.kernel's and arbace.asm's: embedded alone, it can't be loaded)
  arbace/c/btf.ae
  # and its scripts' libraries, as the crops' (proofs-1226): no build reads them (bin/goi's check --list takes named.bash, which every
  # step on the tools declares), each step of the core declares its own (test/bin/core-inputs-test.bash)
  'bin/lib/core/*'
  # CR10's attach layer (doc/core/SPEC.md §17.12, CR10-A28 (a), queue 807): the client, the server, the check and the crops'
  # adapters, which load the kernel and the crops' readers; no executable embeds them (a crop's compiled server program copies
  # them, keyed by arbace.attach/source-key), loaded from the checkout as the kernel is
  arbace/attach.ae 'arbace/attach/*'
  # and its scripts, and those that build a kernel with the core's back end (gate-speed-1231): run by hand and by the attach checks,
  # which declare theirs; the clean run's audit saw no build read one
  'bin/lib/attach/*' 'bin/lib/kernel-*'
)
# W-P3 (a) (doc/W-WINDOW.md, PYS30 (a)'s reason): the embedded crops' Go forms, which c2j's compilation of the namespaces never
# depends on (it analyzes the runtime's classes, not their Go natives), stay out of arbace_runtime_key alone
arbace_runtime_not=(! -path go/arbace/oi.ae ! -path 'go/arbace/oi/*' ! -path go/arbace/scm.ae ! -path 'go/arbace/scm/*'
                    ! -path go/arbace/scminterp.ae ! -path 'go/arbace/scminterp/*' ! -path go/arbace/py.ae ! -path 'go/arbace/py/*'
                    ! -path go/arbace/libm.ae ! -path 'go/arbace/libm/*' ! -path go/arbace/clib.ae ! -path 'go/arbace/clib/*'
                    ! -path go/arbace/pyctypes.ae ! -path 'go/arbace/pyctypes/*'
                    ! -path go/arbace/pybz2.ae ! -path 'go/arbace/pybz2/*' ! -path go/arbace/pylzma.ae ! -path 'go/arbace/pylzma/*'
                    ! -path go/arbace/pyzstd.ae ! -path 'go/arbace/pyzstd/*' ! -path go/arbace/pytls.ae ! -path 'go/arbace/pytls/*'
                    ! -path go/arbace/gomath.ae ! -path 'go/arbace/gomath/*')
arbace_not_crops=()
for _p in "${arbace_crop_paths[@]}"; do arbace_not_crops+=(! -path "$_p"); done
unset _p

# arbace_runtime_key ROOT: the SHA-256 of what a program's compilation of namespaces depends on
# in its runtime (standalone S6, doc/STANDALONE-NOTES.md, SA144, SA147): the runtime's class
# forms and their Go-build variants (the compiler, the classes it resolves members of), jrt
# (its classes and natives), the JDK's forms, data and jrt's own Java; not the namespaces'
# sources, nor j2g and the Java forms' front end (namespaces the compiling host loads from the
# checkout; their translation of the runtime shows in the next build, and the fixpoint's G2 =
# G3 proves it), nor j2g's edge (jdk/edge.edn: j2g's data, not the runtime's), nor javac's
# forms and the tool's own Java (jdk/javac, overlay/jdk/javac: the input of javac's tool build,
# not the program's, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN2"), Go's runtime
# patches, the roots and Go's pin; nor jdk/provenance.edn (since GT2: what repr/java wrote the forms
# with, its sources' hash and the tool, not the runtime; gate_key leaves it out likewise, so that
# a provenance rewritten keeps the gate's executables and their runtime the checkout's); nor jdk/platform/ (JN10
# part 2, the java.base pack of repr/java's shipped reader: no program embeds it until the read closure is
# embedded, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN10 (write-ahead)", JFS147); nor the crops' Go forms
# (go/arbace/{oi,scm,scminterp,py,libm,pytls,gomath}{.ae,/}: oi's, si's, pyi's, the libm port hsi and pyi import and the crypto/tls
# _ssl imports (queue 552), go1.27.1's math/cmplx vendored that scm imports (queue 675's slice 6) and goi's math
# gomath/gcamd64 that goi's table names (slice 9); the user, 2026-11-03,
# before the re-seed after the backlog: a crop's Go change reruns no compile of the runtime's namespaces; c2j analyzes
# the runtime's classes, not their Go natives; ci's, cinterp's and crt's stay, C's embedded runtime). Two programs of one runtime key
# analyze a checkout's namespaces alike, so a build's host of that key compiles them (one j2g
# run).
# A find or a sha256sum that fails is no key (gate-asked-0102; so in each key of this file): nothing printed, status 1, the tool's own
# message naming the file
arbace_runtime_key() {
  (set -o pipefail; cd "$1" && k=$(find arbace/lang go overlay/jdk jdk -type f ! -path jdk/edge.edn ! -path 'jdk/javac/*' ! -path jdk/provenance.edn \
       ! -path 'jdk/platform/*' "${arbace_not_crops[@]}" "${arbace_runtime_not[@]}" \
       ! -path 'overlay/jdk/javac/*' \
     | LC_ALL=C sort | xargs -d '\n' sha256sum | sha256sum | cut -c1-64) && echo "$k" \
     || { echo "arbace_runtime_key: what it hashes could not be read (named above): no key" >&2; exit 1; })
}

arbace_version() {
  local r top d c rt dirty=false discard=${TMPDIR:-$1/.tmp/tmp}/version.discard
  r=$(cd "$1" && pwd -P) || return 1
  mkdir -p "${discard%/*}"
  top=$(git -C "$r" rev-parse --show-toplevel 2>"$discard") && top=$(cd "$top" && pwd -P)
  if [ -n "$top" ] && [ "$top" = "$r" ] && c=$(git -C "$r" rev-parse HEAD 2>"$discard"); then
    # --abbrev=12 (queue 037, finding 1): git's automatic length grows with the repository's objects
    d=$(git -C "$r" describe --tags --match 'arbace-*' --always --dirty --abbrev=12) || return 1
    case $d in *-dirty) dirty=true ;; esac
    if [ -n "${ARBACE_VERSION:-}" ]; then
      # a version map given (bin/seed --verify: the seed's own, so that a clone with other tags prints the
      # same seed; queue 037, finding 1, CS255 (a)): honoured only for this commit, clean, of this runtime
      local want="{:describe \"[^\"]*\" :commit \"$c\" :dirty false :runtime \"$(arbace_runtime_key "$r")\"}"
      if [ "$dirty" = true ] || ! grep -qx -- "$want" <<< "$ARBACE_VERSION"; then
        echo "arbace_version: ARBACE_VERSION $ARBACE_VERSION is not a version map of $r (commit $c, dirty $dirty, its runtime key)" >&2
        return 1
      fi
      printf '%s\n' "$ARBACE_VERSION"
      return 0
    fi
  elif [ -f "$r/VERSION" ] && ! grep -q '\$Format:' "$r/VERSION"; then
    c=$(sed -n 's/^commit //p' "$r/VERSION")
    d=$(sed -n 's/^describe //p' "$r/VERSION")
    [ -n "$d" ] || d=${c:0:7}
  else
    printf '{:describe "unknown" :commit nil :dirty nil}\n'
    return 0
  fi
  rt=$(arbace_runtime_key "$r") || return 1
  printf '{:describe "%s" :commit "%s" :dirty %s :runtime "%s"}\n' "$d" "$c" "$dirty" "$rt"
}

# arbace_embedded_sources ROOT: Arbace's sources a shipped build reads, one path a line, sorted
# (doc/GATE-SURVEY.md, GTS5 (a), "As built: GT1-GT3"): arbace/ less the namespaces no executable
# embeds and nothing of the build reads: repr/java (javac's tool embeds it itself: bin/arbace-go's reader_key names it) and the
# crops' namespaces of arbace_crop_paths (repr/haskell, rust, ocaml, rsi's arbace/rust, llvmi's arbace/llvm, C++'s oracle check tools;
# arbace/j2g/embed.ae's excluded; repr/c and ci's arbace/c are embedded since C9; repr/scheme and arbace/scheme, repr/cpp, repr/llvm
# and arbace/cpp, repr/python and arbace/python since W2, doc/W-WINDOW.md)
arbace_embedded_sources() {
  (cd "$1" && find arbace -type f ! -path arbace/repr/java.ae ! -path 'arbace/repr/java/*' "${arbace_not_crops[@]}" | LC_ALL=C sort)
}

# arbace_embedded_resources ROOT: the checkout's files a shipped build's generated resources are made from, one path a line,
# sorted (arbace/j2g/embed.ae's generated: si's psyntax.pp as Scheme text, arbace.scheme.resource, from
# scheme/psyntax/psyntax.pp.ae; doc/scheme/SCHEME-SURVEY.md, SC240, "As built: the embedding's gaps"): gate_key hashes them
# beside the sources (the generators are embedded sources), arbace_aot_key not (no namespace is compiled from them)
arbace_embedded_resources() {
  (cd "$1" && find scheme/psyntax/psyntax.pp.ae -type f | LC_ALL=C sort)
}

# arbace_aot_key ROOT: the key of a build's compiled namespaces (bin/arbace-go's aot_key, the
# shipped build's aot.key; bin/java-check's --essential-compiled compares it): the runtime key
# and the embedded sources (the namespaces compiled and c2j, which compiles them)
arbace_aot_key() {
  (set -o pipefail; cd "$1" \
     && k=$({ arbace_runtime_key "$1" && arbace_embedded_sources "$1" | xargs -d '\n' sha256sum && arbace_core_key "$1"; } \
     | sha256sum | cut -c1-64) && echo "$k" \
     || { echo "arbace_aot_key: what it hashes could not be read (named above): no key" >&2; exit 1; })
}

# arbace_core_key ROOT: what the namespaces compiled from the core (ARBACE_C2J_CORE: doc/core/SPEC.md §33.9) depend on beside the
# keys above, which leave the kernel out: the switch, whether the units go through their text (ARBACE_C2J_CORE_TEXT), the
# kernel's sources, the list of the units known to be c2j's (its bytes, or that there is none), without which a unit fails the build. Nothing when it is off, so that no key moves
arbace_core_key() {
  case ${ARBACE_C2J_CORE:-0} in 0) return 0 ;; esac
  echo "core $ARBACE_C2J_CORE${ARBACE_C2J_CORE_TEXT:+ text}"
  (set -o pipefail; cd "$1" && find arbace/kernel.ae arbace/kernel -type f | LC_ALL=C sort | xargs -d '\n' sha256sum || exit 1
   k=${ARBACE_C2J_CORE_KNOWN:-test/core/c2j-core.edn}
   if [ -f "$k" ]; then h=$(sha256sum < "$k") && echo "known $h"; else echo "known none"; fi)
}

# arbace_switched KEY WHAT: the key a build keeps what it makes under: KEY itself (so that no key moves) unless the caller set a
# switch that changes what is made, then a hash of KEY and each switch with its value (J2G_CORE and J2G_SOURCES also with the
# kernel's sources, which the keys leave out; ARBACE_PATH and HOST_COMPILE_PATH with the namespaces under their directories). WHAT is aot, the compiled
# namespaces (c2j's switches), program, an executable (those, and j2g's and the build's), or javac, its tool (and arbace_core_key, which gate_key holds and arbace_javac_key not). The one who looks an executable up asks for the plain key and so
# never takes one built under a switch: until gate-steps-1223 `J2G_CORE=all bin/arbace-go --gate-build` kept its executable at the key the
# next gate takes. test/bin/switches-test.bash holds the two lists to what the build's code reads
arbace_aot_switches="ARBACE_AOT_FILE_CHARS ARBACE_AOT_ONEPASS ARBACE_C2J_ABSOLUTE_LINES HOST_COMPILE_NSS HOST_COMPILE_PATH JAVA_TOOL_OPTIONS"
arbace_program_switches="ARBACE_AOT ARBACE_BUILD_CHUNKS ARBACE_CORE_CONTROL ARBACE_GO_SYMBOLS ARBACE_NO_AOT ARBACE_PATH ARBACE_PATH_FIRST ARBACE_PROGRAM_JAVA_ARGS
 J2G_CORE J2G_CORE_MARK J2G_CORE_RECORDS J2G_DEFAULT_SUID J2G_JAVA_ARGS J2G_MISSING J2G_SOURCES J2G_SPLIT J2G_SPLIT_BYTES J2G_SPLIT_PKG_BYTES J2G_SPLIT_SHARD_METHODS
 JRT_CONV PREPARE_NSS REPR_GO_READER"
arbace_switched() {
  local v s= names=$arbace_aot_switches
  [ "$2" = aot ] || names="$names $arbace_program_switches"
  for v in $names; do [ -z "${!v:-}" ] || s="$s$v=${!v}"$'\n'; done
  [ "$2" != javac ] || s="$s$(arbace_core_key "$root")"
  [ -n "$s" ] || { printf '%s\n' "$1"; return 0; }
  { printf '%s\n%s' "$1" "$s"
    [ -z "${J2G_CORE:-}${J2G_SOURCES:-}" ] || (cd "$root" && find arbace/kernel.ae arbace/kernel -type f | LC_ALL=C sort | xargs -d '\n' sha256sum)
    for v in ${ARBACE_PATH:-} ${HOST_COMPILE_PATH:-}; do
      (IFS=:; for d in $v; do [ "$d" -ef "$root" ] || find -L "$d" -type f \( -name '*.ae' -o -name '*.clj' -o -name '*.cljc' \) -print0 2>&1 | LC_ALL=C sort -z | xargs -0 -r sha256sum 2>&1; done)
    done; } | sha256sum | cut -c1-64
}

# arbace_reader_runtime_key ROOT: the part of the runtime the compilation of repr/java's reader depends on (bin/arbace-go's
# reader_key, round 54, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built / proposed: the reader's key by its load closure"):
# arbace_runtime_key's files less the Go natives that compilation never runs: C's (ci, cinterp, crt: CInterp's), goi's
# back end (goi: GoInterp's, for go/ namespaces alone), repr/go's Go packages (go/arbace/repr: goi's table's), goi's
# table itself, and the Markdown notes. c2j analyzes the runtime's classes; the natives it runs are jrt's and the
# program's own (go/arbace.ae, go/arbace/jrt, std, api, cmd), which stay
arbace_reader_runtime_key() {
  (set -o pipefail; cd "$1" && k=$(find arbace/lang go overlay/jdk jdk -type f ! -path jdk/edge.edn ! -path 'jdk/javac/*' ! -path jdk/provenance.edn \
       ! -path 'jdk/platform/*' "${arbace_not_crops[@]}" "${arbace_runtime_not[@]}" ! -path 'overlay/jdk/javac/*' \
       ! -path go/arbace/ci.ae ! -path 'go/arbace/ci/*' ! -path go/arbace/cinterp.ae ! -path 'go/arbace/cinterp/*' \
       ! -path go/arbace/crt.ae ! -path 'go/arbace/crt/*' ! -path go/arbace/goi.ae ! -path 'go/arbace/goi/*' \
       ! -path 'go/arbace/repr/*' ! -path go/arbace/gotable.edn ! -name '*.md' \
     | LC_ALL=C sort | xargs -d '\n' sha256sum | sha256sum | cut -c1-64) && echo "$k" \
     || { echo "arbace_reader_runtime_key: what it hashes could not be read (named above): no key" >&2; exit 1; })
}
