# repr/go's host: what runs repr/go's namespaces (arbace.repr.go, .print, .read) and the build's
# (arbace.build.go) for bin/repr-go and bin/build-go. Sourced, with $root set to the repository
# root. Defines:
#
#   repr_go_exec NS ARG...  replaces the shell by -m NS ARG... on Arbace's Go executable (standalone
#                   S3 and S4, doc/STANDALONE-NOTES.md), the checkout first on ARBACE_PATH:
#                   arbace.repr.go and arbace.build.go are embedded in the executable and
#                   compiled since S6 (SA133; until 2026-10-17 as arbace.g2a), and a
#                   source of it in the checkout that differs from the embedded copy is loaded
#                   from the checkout instead, evaluated (RT.toolSource; until S6 all of it loaded
#                   from the checkout). The executable is REPR_GO_EXE, else the tools' host
#                   (bin/lib/host.bash: ARBACE_HOST_EXE, else stage 0 built from the Go seed), run from
#                   .tmp/repr-go-host/: a hard link to a stage 0, a copy of any other, refreshed when it differs: a build of the executable
#                   (bin/arbace-go --build, REPR_GO_EXE=target/arbace-go/<arch>/arbace) may
#                   replace it while the copy runs. The collector's settings are the
#                   executable's (GOGC 200 unless set: GOGC=400 saves about 13% of the CPU
#                   time, not of the wall time, for a third more memory; doc/STANDALONE-NOTES.md).
#   repr_go_run NS ARG...   the same, as a command of the shell (not replacing it)
#   build_key_held NAME KEY NOW [PROGRAM]   for the builds of printed Go that keep their program by a key (bin/lib/core/*-build,
#                   bin/lib/ci/cirun-build): status 0 when NOW, the key asked again after the build, is KEY, the one asked before
#                   the sources were printed. Else a source was written meanwhile, and the program may be of the new text under the
#                   older one's key: PROGRAM is removed, said, status 1; the caller then writes no key
#   repr_go_printer_key     what the Go printed from forms depends on beside the forms (memo-sweep-2-1224): the SHA-256 of
#                   repr/go's sources and the build's in the checkout (arbace/repr/go.ae, arbace/repr/go/, arbace/build/:
#                   all that arbace.repr.go.print and arbace.build.go load of the checkout, test/gate/printer-key-test.bash),
#                   and of this script. A driver built from printed forms has it in its key: without it a
#                   driver printed by an older printer was kept, and judged as today's. Not in it: the executable that
#                   evaluates the printer, and bin/repr-go and bin/build-go, which only pass their arguments on to it.
#                   A key function sources this script itself, in its subshell: a run that asks no such key does not read it

# repr_go_host_exe: prints the path of the copy of the Go executable to run (made or refreshed)
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
repr_go_host_exe() {
  local exe dir=$root/.tmp/repr-go-host
  . "$root/bin/lib/host.bash"
  exe=${REPR_GO_EXE:-$(arbace_host_exe)} || return 1
  if [ ! -x "$exe" ]; then
    echo "repr/go: no executable $exe (REPR_GO_EXE)" >&2
    return 1
  fi
  mkdir -p "$dir"
  (
    # one refresh at a time (concurrent printings share the copy); a running copy is replaced
    # by a rename, never written in place
    flock 9
    # already this very file: nothing compared (849 MB, 1.4 s a call until gate-steps-1223)
    if [ "$exe" -ef "$dir/arbace" ]; then exit 0; fi
    new=$dir/arbace.new.$$
    rm -f "$new" # a stopped run's of this PID may be a link to stage 0: cp would write into it
    case $exe in
      # a stage 0 is made as a new file and put in place by a rename (bin/seed --build, --link), never written in place: linked, so
      # that a checkout holds no 849 MB of its own; copied where a link cannot be made (another file system, a symbolic link)
      */target/seed/*/arbace) if [ ! -L "$exe" ] && ln "$exe" "$new" 2> "$dir/link.err"; then mv -f "$new" "$dir/arbace"; exit; fi ;;
    esac
    # a built executable may be written in place while the copy runs: a copy, never a link
    if ! cmp -s "$exe" "$dir/arbace"; then cp "$exe" "$new" && mv -f "$new" "$dir/arbace"; fi
  ) 9> "$dir/lock" || return 1
  echo "$dir/arbace"
}

repr_go_printer_key() {
  (cd "$root" && find arbace/repr/go.ae arbace/repr/go arbace/build bin/lib/repr-go-host.bash -type f | LC_ALL=C sort |
     xargs -d '\n' sha256sum) | sha256sum | cut -c1-64
}

repr_go_run() {
  local ns=$1 exe a
  shift
  exe=$(repr_go_host_exe) || return 1
  # build --print-cache (standalone S6): the host's identity keys the cache of printed
  # packages, the executable's hash and that of repr/go's and the build's sources in the checkout (a tool source
  # there that differs from the executable's own is loaded from it)
  for a in "$@"; do
    if [ "$a" = --print-cache ]; then
      REPR_GO_HOST_ID=$( (sha256sum < "$exe"; cat "$root"/arbace/repr/go.ae "$root"/arbace/repr/go/*.ae "$root"/arbace/build/*.ae | sha256sum) | sha256sum | cut -c1-64)
      export REPR_GO_HOST_ID
      break
    fi
  done
  # repr_go_heavy set (the native reader's and the converter's runs, bin/repr-go): under the host's
  # big-job lock when the gate asks for it (GTS31 (b), bin/lib/heavy.bash)
  if [ -n "${repr_go_heavy:-}" ]; then
    . "$root/bin/lib/heavy.bash"
    ARBACE_PATH=$root${ARBACE_PATH:+:$ARBACE_PATH} heavy_run "$exe" -m "$ns" "$@"
    return
  fi
  ARBACE_PATH=$root${ARBACE_PATH:+:$ARBACE_PATH} "$exe" -m "$ns" "$@"
}

repr_go_exec() {
  local s=0
  repr_go_run "$@" || s=$?
  exit $s
}

build_key_held() {
  [ "$2" = "$3" ] && return 0
  [ -z "${4:-}" ] || rm -f "$4"
  echo "$1: a source changed during the build: nothing kept, build again" >&2
  return 1
}
