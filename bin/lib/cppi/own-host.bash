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
#                        holds against the checkout's likewise). Status 0, or 1 and the first differences on stderr
#   cppi_own_core        the sources the program runs whatever the checkout says, a line: arbace/'s embedded files that RT.toolSource does not
#                        reload (the core, the runtime's class forms), which RT.load's log need not name: the runtime's key holds them
#                        in the place of the host's digest. jrt and the JDK's forms, the program's runtime as stage 0's is stage 0's, are
#                        not in it, but the program that runs has the checkout's (the proof's first half)
#   cppi_evaluated OUT CMD...  CMD, a tool's arguments, on ARBACE_HOST_EXE with its tools' namespaces evaluated: copies of them under
#                        OUT/src, a comment at the end of each, so that no compiled one is taken (RT.load compares the bytes)
# The checkout's side is read by sha256sum alone, which the gate's audit takes for a build's own key (gate.audit, op H).
. "$root/bin/lib/host.bash"
. "$root/bin/lib/version.bash"
. "$root/bin/lib/gate-cache.bash"

cppi_own_proof() {
  local exe=$1 q r key
  q=$(mktemp "$TMPDIR/own-host.XXXXXX") || return 1
  (cd "$root" && arbace_embedded_sources "$root" | tr '\n' '\0' | xargs -0 sha256sum) > "$q"
  key=$(arbace_runtime_key "$root")
  r=$(cd "$TMPDIR" && env -u ARBACE_PATH_FIRST -u ARBACE_NO_AOT -u ARBACE_NO_IMAGE -u ARBACE_LOADED_LOG ARBACE_PATH= GOMEMLIMIT=1GiB "$exe" -e "
(let [fs (with-open [r (java.io.BufferedReader. (java.io.FileReader. \"$q\"))] (vec (line-seq r)))
      own (fn [f] (let [s (arbace.lang.RT/resourceAsStream nil f)] (when (instance? java.io.ByteArrayInputStream s) (.readAllBytes ^java.io.InputStream s))))
      sha (fn [b] (.formatHex (java.util.HexFormat/of) (.digest (java.security.MessageDigest/getInstance \"SHA-256\") b)))
      bad (keep (fn [l] (let [f (subs l 66)] (when-let [b (own f)] (when (not= (sha b) (subs l 0 64)) f)))) fs)
      bad (concat (when (not= \"$key\" (:runtime *arbace-version*)) [\"its runtime (jrt, the JDK's forms, the class forms)\"])
                  (when (nil? (own \"arbace/cpp/codegen.ae\")) [\"arbace/cpp/codegen.ae, which it does not embed\"])
                  (when (< (count fs) 100) [\"the checkout's sources, not listed\"])
                  bad)]
  (println (if (seq bad) (str \"differs: \" (apply str (interpose \", \" (take 4 bad))) (when (next bad) (str \" (\" (count bad) \" in all)\"))) \"proved\")))" 2>&1 | tail -n 1)
  rm -f "$q"
  [ "$r" = proved ] || { echo "$exe: ${r:-no answer}" >&2; return 1; }
}

cppi_own_host() {
  local c cs=() a key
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

cppi_own_core() {
  local tsp e p pats=()
  tsp=$(sed -n '/method ^:static toolSource/,/^ *$/p' "$root/arbace/lang/RT.ae" | grep -o '\.\(startsWith\|equals\) scriptbase "[^"]*"' \
    | sed 's/^\.\([a-zA-Z]*\) scriptbase "\(.*\)"$/\1 \2/' || true)
  while read -r e p; do case $e in startsWith) pats+=(-e "^$p") ;; equals) pats+=(-e "^$p\\.ae\$") ;; esac; done <<< "$tsp"
  # (no prefix read: every embedded source, a key moved for nothing, never one kept for a change)
  (cd "$root" && arbace_embedded_sources "$root" | if [ ${#pats[@]} -gt 0 ]; then grep -v "${pats[@]}"; else cat; fi \
    | tr '\n' '\0' | xargs -0 sha256sum | sha256sum | cut -d' ' -f1)
}

cppi_evaluated() {
  local out=$1; shift
  if [ ! -d "$out/src" ]; then
    mkdir -p "$out/src"
    (cd "$root" && find arbace/c.ae arbace/c arbace/cpp arbace/repr -name '*.ae' "${arbace_not_crops[@]}" -print0 | tar cf - --null -T -) | tar xf - -C "$out/src" || return 1
    find "$out/src" -name '*.ae' -exec sh -c 'for f; do printf "\n;; evaluated (cppi_evaluated)\n" >> "$f"; done' _ {} + || return 1
  fi
  ARBACE_PATH=$out/src:$root "${ARBACE_HOST_EXE:?cppi_evaluated}" "$@"
}
