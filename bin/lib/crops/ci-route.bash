# ci_route: the route of the C crop's AOT (doc/core/SPEC.md §12.10; FL11 (a)): cf2g, the default, or flat (the unit's own
# functions through the flat dialect and its compiler, arbace.kernel.flataot). `--route R` among the arguments, else CI_AOT_ROUTE,
# else cf2g. Sourced by bin/ci with $root set; here in bin/lib/crops, in no key. Defines:
#
#   ci_route ARG...        sets ci_route to the route and ci_args to ARG... without --route; 1 on a route of no such name
#   ci_route_ns            the namespace that takes cf2g's verbs on the route
#   ci_route_host          on the flat route, ARBACE_HOST_EXE exported as a host that runs `-m arbace.c.cf2g` as `-m
#                          arbace.kernel.flataot` and all else unchanged: bin/lib/ci's scripts (in the javac tool's key) stay as they
#                          are and know no route
#   ci_route_check ARG...  check --aot's work directory (CI_AOT_WORK) holds one route's runs a corpus: CORPUS/flat.tsv, which the
#                          flat route's compile-list writes beside the runs it makes (each program's count of functions), and
#                          which goes with them, says they are the flat route's. --resume and --judge on another route's runs
#                          are refused, and so is --record on the flat route (the record is cf2g's until FL11's retirement)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1

ci_route() {
  ci_route=${CI_AOT_ROUTE:-cf2g} ci_args=()
  while [ $# -gt 0 ]; do
    case $1 in
      --route) [ $# -gt 1 ] || { echo "bin/ci: --route cf2g|flat" >&2; return 1; }; ci_route=$2; shift 2 ;;
      --route=*) ci_route=${1#*=}; shift ;;
      *) ci_args+=("$1"); shift ;;
    esac
  done
  case $ci_route in cf2g|flat) ;; *) echo "bin/ci: no AOT route $ci_route (cf2g, flat)" >&2; return 1 ;; esac
}

ci_route_ns() { if [ "$ci_route" = flat ]; then echo arbace.kernel.flataot; else echo arbace.c.cf2g; fi; }

ci_route_host() {
  [ "$ci_route" = flat ] || return 0
  if [ -n "${ARBACE_COVER_DIR:-}" ]; then
    # a covered run compiles on the cover build's own executable, not on ARBACE_HOST_EXE: cf2g's lines, not this route's
    echo "bin/ci check --aot --route flat: no coverage run (ARBACE_COVER_DIR covers cf2g's route)" >&2; return 1
  fi
  local exe d
  exe=$(. "$root/bin/lib/host.bash" && arbace_host_exe) || return 1
  d=$root/.tmp/ci; mkdir -p "$d"
  {
    printf '#!/bin/bash\n# written by bin/lib/crops/ci-route.bash: the host of the tools, cf2g on the flat route\n'
    printf 'args=()\nwhile [ $# -gt 0 ]; do\n'
    printf '  if [ "$1" = -m ] && [ "${2:-}" = arbace.c.cf2g ]; then args+=(-m arbace.kernel.flataot); shift 2; args+=("$@"); break; fi\n'
    printf '  args+=("$1"); shift\ndone\nexec %q "${args[@]}"\n' "$exe"
  } > "$d/flat-host.$$" && chmod +x "$d/flat-host.$$" && mv "$d/flat-host.$$" "$d/flat-host" || return 1
  export ARBACE_HOST_EXE=$d/flat-host
}

ci_route_check() {
  local w corpora= keep= c have rc=0
  w=$(arbace_work_dir CI_AOT_WORK "${CI_AOT_WORK:-$root/.tmp/ci-aot}") || return 1
  while [ $# -gt 0 ]; do
    case $1 in
      --corpus) corpora=${2:-}; shift ;;
      --resume|--judge) keep=$1 ;;
      --record) [ "$ci_route" = flat ] && { echo "bin/ci check --aot --route flat: --record records cf2g's route (doc/core/SPEC.md §12.10)" >&2; return 1; } ;;
    esac
    shift
  done
  [ -n "$keep" ] || return 0   # check-aot makes each corpus's directory anew
  # every corpus when none is named: bin/lib/ci/check-aot's own list
  [ -n "$corpora" ] || corpora=$(sed -n 's/^all=//p' "$root/bin/lib/ci/check-aot")
  [ -n "$corpora" ] || { echo "bin/ci check --aot: no list of corpora in bin/lib/ci/check-aot" >&2; return 1; }
  for c in ${corpora//,/ }; do
    if [ -f "$w/$c/flat.tsv" ]; then have=flat; elif [ -f "$w/$c/nodes.tsv" ]; then have=cf2g; else continue; fi
    [ "$have" = "$ci_route" ] || { echo "bin/ci check --aot: $keep: $w/$c holds runs of the $have route, not of $ci_route's" >&2; rc=1; }
  done
  return $rc
}
