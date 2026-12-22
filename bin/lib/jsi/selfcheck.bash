# bin/jsi selfcheck (doc/js/SPEC.md §11.8's JS4.1): rt's cases run by jsi, judged by arbace.js.check on stage 0. Sourced by bin/jsi
# with its root and the verb's arguments; corpora.bash, build.bash and tools.bash sourced first.
#
# The work (default .tmp/jsi/selfcheck): out.tsv (jsi's outcome a case), share.tsv (the `share` controls' runs: each intrinsic
# a control names shared between every case's realms, INTRINSIC<TAB>GROUP:ID<TAB>OUTCOME), results.edn (the rows).

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

selfcheck_main() {
  local record=- mode=check work=$root/.tmp/jsi/selfcheck exe name
  local cases=(test/js/jsi/values.txt test/js/jsi/realm.txt test/js/jsi/proxy.txt test/js/jsi/numbers.txt test/js/jsi/json.txt test/js/jsi/symbols.txt test/js/jsi/arrays.txt test/js/jsi/strings.txt test/js/jsi/regexps.txt test/js/jsi/regexp.txt test/js/jsi/uprops.txt test/js/jsi/date.txt test/js/jsi/objects.txt test/js/jsi/sloppy.txt test/js/jsi/exceptions.txt test/js/jsi/host.txt test/js/jsi/generators.txt test/js/jsi/promise.txt test/js/jsi/async.txt test/js/jsi/asyncgen.txt test/js/jsi/private.txt test/js/jsi/collections.txt test/js/jsi/weak.txt test/js/jsi/bigint.txt test/js/jsi/buffers.txt test/js/jsi/typedarrays.txt test/js/jsi/base64.txt test/js/jsi/shared.txt test/js/jsi/atomics.txt test/js/jsi/modules.txt test/js/jsi/iterhelpers.txt test/js/jsi/erm.txt test/js/jsi/temporal.txt test/js/jsi/temporal-plain.txt test/js/jsi/temporal-duration.txt test/js/jsi/temporal-zoned.txt test/js/jsi/temporal-now.txt) controls=test/js/controls-selfcheck.txt
  while [ $# -gt 0 ]; do
    case $1 in
      --record) mode=record ;;
      --work) work=$2; shift ;;
      *) echo "jsi selfcheck: unknown argument $1" >&2; exit 2 ;;
    esac
    shift
  done
  record=test/js/check-selfcheck.edn
  jsi_build; exe=$(jsi_exe)
  jsi_work_clear "$work" || return 2; mkdir -p "$work"
  cd "$root"
  (ulimit -v 4194304; "$exe" selfcheck "${cases[@]}") > "$work/out.tsv"
  : > "$work/share.tsv"
  for name in $(awk '!/^#/ && $3 == "share" { print $4 }' "$controls" | LC_ALL=C sort -u); do
    (ulimit -v 4194304; "$exe" selfcheck --share "$name" "${cases[@]}") | awk -v n="$name" '{ print n "\t" $0 }' >> "$work/share.tsv"
  done
  arbace_tool -m arbace.js.check selfcheck "$work" "$controls" "$record" "$mode" "${cases[@]}"
}

selfcheck_main "$@"
