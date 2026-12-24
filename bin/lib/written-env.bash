# An environment written out: what a script that makes something others trust starts from (seed-audit-1223, review
# seed-audit-review-1223). Sourced with $root set, before anything else is done. Defines
#
#   written_env WHAT PASS REFUSE SCRIPT ARG...
#
# which returns when the environment holds nothing but the names below and PASS's, and else runs SCRIPT ARG... again under `env -i`
# with those alone, so that no variable has to be thought of for it not to reach a build: TAR_OPTIONS, XZ_OPT, BASH_ENV, exported
# functions, LC_ALL, GO* and every switch still to be written are gone. PASS and REFUSE are shell patterns of names, separated by
# blanks: PASS, the switches SCRIPT documents for this verb, each for a reason (where things are kept, how much is used, what is
# built from); REFUSE, those documented for work by hand that change what is made: one that is set and not empty ends the script
# with status 2 rather than going unheard. Any other is dropped, those of Arbace's own families with a line on standard error.
#
# Not closed, nor meant to be: PATH and HOME are the caller's (a tar of its own first on PATH, a ~/.gitconfig), and so is
# whatever BASH_ENV did to this first shell, exec included. This is against accidents, not against who runs the script.
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

# who and where; the places, the network's way out (bytes fetched are held to their pins); the big lock's; how much is used
written_env_base="HOME PATH PWD OLDPWD SHLVL _ USER LOGNAME SHELL TERM TMPDIR LANG TZ CGO_ENABLED
  http_proxy https_proxy no_proxy all_proxy HTTP_PROXY HTTPS_PROXY NO_PROXY ALL_PROXY SSL_CERT_FILE SSL_CERT_DIR SSH_AUTH_SOCK
  HEAVY_* ARBACE_HEAVY_* ARBACE_MEM_FLOOR_GIB ARBACE_DISK_POLICY ARBACE_CPU_LOG ARBACE_TIMEOUT_LOG GATE_STEP_MEM_GIB
  GOCACHE GOMAXPROCS GOMEMLIMIT GOGC"

# the switches of Arbace's own build for work by hand (bin/arbace-go's header, bin/j2g, bin/lib/program.bash, c2j, goi, jrt): they
# change what is built, or by what. By family, less those that say how much is used or where a report goes; what is missing here is
# dropped, not heard
written_env_build_switches="J2G_GO_EXE J2G_SOURCES J2G_SPLIT* J2G_MISSING J2G_DEFAULT_SUID* J2G_JAVA_ARGS JRT_* REPR_GO_* GOI_* HOST_COMPILE_* PREPARE_NSS
  ARBACE_PATH ARBACE_PATH_FIRST ARBACE_NO_AOT ARBACE_AOT* ARBACE_GO_SYMBOLS ARBACE_BUILD_CHUNKS ARBACE_C2J_* ARBACE_J2G_CLASSES ARBACE_ROOT"

written_env_match() { # NAME PATTERN...: NAME is one of the patterns
  local n=$1 p; shift
  for p in "$@"; do [[ $n == $p ]] && return 0; done
  return 1
}

written_env() {
  local what=$1 pass refuse script=$4 e n keep=() bad=() drop=() again=
  local IFS=$' \t\n'
  read -r -d '' -a pass <<< "$written_env_base $2" || :; read -r -d '' -a refuse <<< "$3" || :; shift 4
  # (the process's own environment, not the shell's variables: exported functions and names bash does not take are in it)
  while IFS= read -r -d '' e; do
    n=${e%%=*}; [ "$n" != WRITTEN_ENV_PID ] || continue
    if written_env_match "$n" "${pass[@]}"; then keep+=("$e"); continue; fi
    again=1
    if [ "$n" != "${n//[^A-Za-z0-9_]/}" ] || [ -z "${e#*=}" ]; then continue
    elif written_env_match "$n" "${refuse[@]}"; then bad+=("$n")
    else case $n in ARBACE_*|GATE_*|J2G_*|JRT_*|REPR_*|GOI_*|SEED_*|GO*|CGO_*|TAR_OPTIONS|XZ_*) drop+=("$n") ;; esac; fi
  done < "/proc/$$/environ" || { echo "$what: /proc/$$/environ cannot be read: the environment is not known" >&2; exit 2; }
  if [ ${#bad[@]} -gt 0 ]; then
    echo "$what: ${bad[*]} set, for work by hand: it changes what is made, and what is made here is kept, pinned or vouched for: nothing done (unset it)" >&2; exit 2
  fi
  # (WRITTEN_ENV_PID, this process's, which exec keeps: started again once, never twice)
  if [ -n "$again" ] || [ "${LANG:-}" != C.UTF-8 ] || [ "${TZ:-}" != UTC ] || [ "${CGO_ENABLED:-}" != 0 ]; then
    [ ${#drop[@]} = 0 ] || echo "$what: from an environment written out: the caller's ${drop[*]} dropped" >&2
    [ "${WRITTEN_ENV_PID:-}" != $$ ] || { echo "$what: the environment could not be written out" >&2; exit 2; }
    exec env -i "${keep[@]}" WRITTEN_ENV_PID=$$ LANG=C.UTF-8 TZ=UTC CGO_ENABLED=0 "$BASH" "$script" "$@"
    exit 2 # (exec failed)
  fi
  unset WRITTEN_ENV_PID
}
