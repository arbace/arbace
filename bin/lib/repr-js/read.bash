# bin/repr-js build|read|print|strip (doc/js/SPEC.md §4, §7, §9; JS1, JS2, queue 658): one file at a time. Sourced by bin/repr-js with its
# variables (root, main) and the verb's arguments; corpora.bash and build.bash sourced first.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

read_usage() {
  cat >&2 <<'USAGE'
bin/repr-js build               jsi built from its forms (.tmp/repr-js/jsi/jsi, kept by the forms' key); prints its path
bin/repr-js read [--module|--strict|--ts|--dts] [--full] FILE [-o OUT.ae]
                                the file as JS forms in .ae text (mode :lines; --full: :full, the positions and the layer in the
                                metadata); --ts: TypeScript, --dts: a declaration file (JS2, §9); a rejected file: its error on
                                stderr (with its TypeScript code), status 1
bin/repr-js print [--full] FILE.ae [-o OUT.js]
                                JS forms (TypeScript's too) as text (mode :lines; --full: the layer's text, the original byte for byte)
bin/repr-js read|print --wgsl ...
                                WGSL (JS7.6, doc/js/SPEC.md §16): the file as WGSL forms (jsi dump --wgsl), and back
bin/repr-js strip [--mirror] FILE.ts [-o OUT.js]
                                the TypeScript file stripped to JavaScript (§9.5): jsi's strip, printed in mode :lines; --mirror:
                                arbace.repr.js.strip's on jsi's read; what the strip does not lower: its StripError, status 1
USAGE
  exit 2
}

read_main() {
  local verb=$1; shift
  local goal=() full= out=() files=() mirror=
  while [ $# -gt 0 ]; do
    case $1 in
      --module) goal=(--module) ;;
      --strict) goal=(--strict) ;;
      --ts) goal=(--ts) ;;
      --dts) goal=(--dts) ;;
      --wgsl) goal=(--wgsl) ;;
      --mirror) mirror=1 ;;
      --full) full=--full ;;
      -o) out=(-o "$2"); shift ;;
      -h|--help) read_usage ;;
      -*) echo "repr-js $verb: unknown option $1" >&2; read_usage ;;
      *) files+=("$1") ;;
    esac
    shift
  done
  case $verb in
    build) jsi_build; jsi_exe ;;
    read)
      [ ${#files[@]} -eq 1 ] || read_usage
      local ns=arbace.repr.js; [ "${goal[*]:-}" != --wgsl ] || ns=arbace.repr.js.wgsl
      jsi_build
      local d; d=$(mktemp "$TMPDIR/repr-js-read.XXXXXX")
      "$(jsi_exe)" dump "${goal[@]}" ${full:+} $([ -n "$full" ] || echo --lines) "${files[0]}" > "$d"
      local rc=0
      (cd "$root" && arbace_tool -m "$ns" ae "$d" $full "${out[@]}") || rc=$?
      rm -f "$d"; return $rc ;;
    print)
      [ ${#files[@]} -eq 1 ] || read_usage
      (cd "$root" && arbace_tool -m "$([ "${goal[*]:-}" = --wgsl ] && echo arbace.repr.js.wgsl || echo arbace.repr.js)" print $full "${files[0]}" "${out[@]}") ;;
    strip)
      [ ${#files[@]} -eq 1 ] || read_usage
      jsi_build
      local d; d=$(mktemp "$TMPDIR/repr-js-strip.XXXXXX")
      if [ -n "$mirror" ]; then "$(jsi_exe)" dump --ts --lines "${files[0]}" > "$d"; else "$(jsi_exe)" strip "${files[0]}" > "$d"; fi
      local rc=0
      (cd "$root" && arbace_tool -m arbace.repr.js.strip "$([ -n "$mirror" ] && echo strip || echo print)" "$d" --name "${files[0]}" "${out[@]}") || rc=$?
      rm -f "$d"; return $rc ;;
  esac
}

. "$root/bin/lib/tools.bash"
read_main "$@"
