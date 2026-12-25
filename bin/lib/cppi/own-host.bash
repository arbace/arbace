# The checkout's own program as the host of the C++ runtime's build (runtime-compiled-1224): stage 0 evaluates the code generator, the
# lowering and the C reader where the checkout's sources differ from the seed's; a program built from the checkout holds them compiled.
# Sourced by bin/cppi with $root set and bin/lib/tools.bash sourced. Defines:
#
#   cppi_own_host        prints the path of a program proved to be the checkout's, else nothing and why on stderr, status 1. The
#                        candidates: CPPI_OWN_HOST (none: no program of its own is looked for), else ARBACE_HOST_EXE where the caller
#                        set it (that one alone), else the gate's build of this checkout (ARBACE_GATE_CACHE), then the gate's kept
#                        builds, the newest first (bin/lib/gate-cache.bash)
#   cppi_own_proof EXE   the proof, asked of the program itself, never by its path, its date or its commit: its runtime is the checkout's
#                        (*arbace-version*'s :runtime against arbace_runtime_key) and each of arbace_embedded_sources that it embeds is
#                        the checkout's file by SHA-256 (the copy its compiled code was made from, which RT.load
#                        holds against the checkout's likewise). Status 0, or 1 and the first differences; on stderr too how many it
#                        embeds, 200 at least (the others, which no executable embeds, are read from the checkout)
#   cppi_own_made        two digests of what the program ran that no key names: its runtime (arbace_runtime_key: jrt, the JDK's forms, the class
#                        forms) and the core, arbace/'s embedded files that RT.toolSource does not reload. OUT/host.made keeps them
#   cppi_guard_exe       the guard's program: stage 0 (arbace_host_exe with no ARBACE_HOST_EXE), never the one that made the runtime, whose
#                        jrt, JDK classes and core would be on both sides; CPPI_GUARD_HOST names another
#   cppi_evaluated OUT CMD...  CMD, a tool's arguments, on cppi_guard_exe with its tools' namespaces evaluated: copies of them under
#                        OUT/src (cppi_evaluated_src OUT makes them, of the namespaces the generator, the lowering and ci's reader load),
#                        a comment at the end of each, so that no compiled one is taken (RT.load compares the bytes). A namespace of
#                        arbace/c, arbace/cpp or arbace/repr loaded from elsewhere fails it
# The checkout's side is read by sha256sum alone, which the gate's audit takes for a build's own key (gate.audit, op H).
. "$root/bin/lib/host.bash"
# (read where a build needs them, not by each step that sources bin/cppi: the gate's audit takes a file read for an input of the step)
cppi_own_libs() { . "$root/bin/lib/version.bash"; . "$root/bin/lib/gate-cache.bash"; }

cppi_own_proof() {
  local exe=$1 q r key
  cppi_own_libs
  q=$(mktemp "$TMPDIR/own-host.XXXXXX") || return 1
  (cd "$root" && arbace_embedded_sources "$root" | tr '\n' '\0' | xargs -0 sha256sum) > "$q"
  key=$(arbace_runtime_key "$root")
  r=$(cd "$TMPDIR" && env -u ARBACE_PATH_FIRST -u ARBACE_NO_AOT -u ARBACE_NO_IMAGE -u ARBACE_LOADED_LOG ARBACE_PATH= GOMEMLIMIT=1GiB "$exe" -e "
(let [fs (with-open [r (java.io.BufferedReader. (java.io.FileReader. \"$q\"))] (vec (line-seq r)))
      own (fn [f] (let [s (arbace.lang.RT/resourceAsStream nil f)] (when (instance? java.io.ByteArrayInputStream s) (.readAllBytes ^java.io.InputStream s))))
      sha (fn [b] (.formatHex (java.util.HexFormat/of) (.digest (java.security.MessageDigest/getInstance \"SHA-256\") b)))
      held (vec (keep (fn [l] (let [f (subs l 66)] (when-let [b (own f)] [f (= (sha b) (subs l 0 64))]))) fs))
      bad (keep (fn [[f same]] (when-not same f)) held)
      bad (concat (when (not= \"$key\" (:runtime *arbace-version*)) [\"its runtime (jrt, the JDK's forms, the class forms)\"])
                  (when (nil? (own \"arbace/cpp/codegen.ae\")) [\"arbace/cpp/codegen.ae, which it does not embed\"])
                  (when (< (count held) 200) [(str \"only \" (count held) \" of the checkout's \" (count fs) \" sources in it\")])
                  bad)]
  (println (if (seq bad) (str \"differs: \" (apply str (interpose \", \" (take 4 bad))) (when (next bad) (str \" (\" (count bad) \" in all)\"))) (str \"proved: \" (count held) \" of \" (count fs) \" sources in it, each the checkout's\"))))" 2>&1 | tail -n 1)
  rm -f "$q"
  case $r in "proved: "*) echo "$exe: $r" >&2 ;; *) echo "$exe: ${r:-no answer}" >&2; return 1 ;; esac
}

cppi_own_host() {
  local c cs=() a key
  cppi_own_libs
  a=$(arbace_host_arch)
  case ${CPPI_OWN_HOST:-} in
    none) echo "CPPI_OWN_HOST=none" >&2; return 1 ;;
    ?*) cs=("$CPPI_OWN_HOST") ;;
    *) if [ -n "${ARBACE_HOST_EXE:-}" ]; then cs=("$ARBACE_HOST_EXE")
       else
         [ -z "${ARBACE_GATE_CACHE:-}" ] || cs=("$ARBACE_GATE_CACHE/$a/arbace")
         # (the version beside a build only leaves out those that cannot be it: the program itself answers for the rest)
         key=$(arbace_runtime_key "$root")
         while read -r c; do cs+=("${c%/version.edn}/$a/arbace"); done < <(
           for c in "$(arbace_gate_exes "$root")"/*/version.edn; do
             if [ -f "$c" ] && grep -q ":runtime \"$key\"" "$c"; then echo "$c"; fi; done | xargs -r ls -t)
       fi ;;
  esac
  for c in "${cs[@]}"; do
    if [ -x "$c" ] && cppi_own_proof "$c"; then echo "$c"; return 0; fi
  done
  [ ${#cs[@]} -gt 0 ] || echo "no program built from this checkout's runtime in $(arbace_gate_exes "$root")" >&2
  return 1
}

cppi_own_made() {
  local tsp e p pats=()
  cppi_own_libs
  tsp=$(sed -n '/method ^:static toolSource/,/^ *$/p' "$root/arbace/lang/RT.ae" | grep -o '\.\(startsWith\|equals\) scriptbase "[^"]*"' \
    | sed 's/^\.\([a-zA-Z]*\) scriptbase "\(.*\)"$/\1 \2/' || true)
  while read -r e p; do case $e in startsWith) pats+=(-e "^$p") ;; equals) pats+=(-e "^$p\\.ae\$") ;; esac; done <<< "$tsp"
  echo "runtime $(arbace_runtime_key "$root")"
  # (no prefix read: every embedded source, a line that differs for nothing, never one the same for a change)
  echo "core $(cd "$root" && arbace_embedded_sources "$root" | if [ ${#pats[@]} -gt 0 ]; then grep -v "${pats[@]}"; else cat; fi \
    | tr '\n' '\0' | xargs -0 sha256sum | sha256sum | cut -d' ' -f1)"
}

cppi_guard_exe() { if [ -n "${CPPI_GUARD_HOST:-}" ]; then echo "$CPPI_GUARD_HOST"; else (unset ARBACE_HOST_EXE; arbace_host_exe); fi; }

cppi_evaluated_src() {
  local out=$1 f
  [ ! -d "$out/src" ] || return 0
  # whole or not there: a copy cut short would let compiled code answer for the evaluated
  rm -rf "$out/src.new"; mkdir -p "$out/src.new"; rm -f "$out/ns.log"
  (cd "$TMPDIR" && ARBACE_PATH=$root ARBACE_LOADED_LOG=$out/ns.log "${ARBACE_HOST_EXE:-$(cppi_guard_exe)}" \
     -e "(require 'arbace.cpp.codegen 'arbace.cpp.lower 'arbace.cpp.run)") > "$out/ns.out" 2>&1 || { tail -n 3 "$out/ns.out" >&2; return 1; }
  cppi_tools_of "$out/ns.log" | while read -r f; do
    mkdir -p "$out/src.new/${f%/*}" && { cat "$root/$f" && printf '\n;; evaluated (cppi_evaluated)\n'; } > "$out/src.new/$f" || exit 1
  done || return 1
  [ -f "$out/src.new/arbace/cpp/codegen.ae" ] || { echo "cppi_evaluated_src: $out/ns.log names no codegen" >&2; return 1; }
  mv -T "$out/src.new" "$out/src"
}

cppi_tools_of() { LC_ALL=C sort -u "$1" | sed -n 's/^arbace\/\(c\|cpp\|repr\)\(\/.*\)*$/&.ae/p'; } # LOG's namespaces that make the runtime, as files

cppi_evaluated() {
  local out=$1 exe log st=0 f bad=""; shift
  cppi_evaluated_src "$out" || return 1
  exe=$(cppi_guard_exe) || return 1
  log=$(mktemp "$out/loaded.XXXXXX") || return 1
  ARBACE_LOADED_LOG=$log ARBACE_PATH=$out/src:$root "$exe" "$@" || st=$?
  while read -r f; do [ -f "$out/src/$f" ] || bad="$bad $f"; done < <(cppi_tools_of "$log")
  [ -z "${ARBACE_LOADED_LOG:-}" ] || cat "$log" >> "$ARBACE_LOADED_LOG" # the caller's: the build's closure, the gate's audit
  rm -f "$log"
  [ -z "$bad" ] || { echo "cppi_evaluated: loaded, but not from the evaluated copies:$bad" >&2; return 1; }
  return $st
}
