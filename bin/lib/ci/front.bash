# Which arbace/c the ci commands run (after-tag item 137): the tools' host reloads a ci namespace of the checkout (arbace/c.ae,
# arbace/c/) that differs from its embedded copy only when its RT.toolSource lists arbace/c (since W2's re-seed); a stage 0 of an
# older seed runs its embedded copy, and a change in the checkout's arbace/c is then not what a plain `bin/ci nodes` tests, without
# a word. ci_front_say probes the host itself, not a list: a scratch tree on ARBACE_PATH holding a one-line arbace/c.ae the host's
# embedded copy lacks, and says on stderr, in one line, which of the two the host loads. Sourced by bin/ci after $root,
# bin/lib/tmpdir.bash and bin/lib/tools.bash:
#   ci_front_say   one line on stderr: "ci: arbace/c: the checkout's (...)" or "ci: arbace/c: the host's embedded copy (...)";
#                  status 0 either way (a probe that cannot run says so, in the same line's place)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
ci_front_say() {
  local exe d got
  . "$root/bin/lib/host.bash"
  exe=$(arbace_host_exe 2>/dev/null) || { echo "ci: arbace/c: not known (no tools' host to probe)" >&2; return 0; }
  mkdir -p "${TMPDIR:-$root/.tmp/tmp}"
  d=$(mktemp -d "${TMPDIR:-$root/.tmp/tmp}/ci-front.XXXXXX") || { echo "ci: arbace/c: not known (no scratch directory)" >&2; return 0; }
  mkdir -p "$d/arbace"
  printf '(ns arbace.c)\n(def front-probe :checkout)\n' > "$d/arbace/c.ae"
  got=$(ARBACE_PATH=$d "$exe" -e "(require 'arbace.c) (println (if (resolve 'arbace.c/front-probe) :checkout :embedded))" 2>/dev/null | tail -1)
  rm -rf "$d"
  case $got in
    :checkout) echo "ci: arbace/c: the checkout's ($root/arbace/c; the host $exe reloads it where it differs from its embedded copy)" >&2 ;;
    :embedded) echo "ci: arbace/c: the host's embedded copy, not the checkout's ($root/arbace/c): $exe does not reload it, so a change there is not what runs here; use a current stage 0 (ARBACE_HOST_EXE)" >&2 ;;
    *) echo "ci: arbace/c: not known (the probe of $exe printed '$got')" >&2 ;;
  esac
  return 0
}
