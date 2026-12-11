# bin/repr-js build|read|print (doc/js/SPEC.md §4, §7; JS1, queue 658): one file at a time. Sourced by bin/repr-js with its
# variables (root, main) and the verb's arguments; corpora.bash and build.bash sourced first.

read_usage() {
  cat >&2 <<'USAGE'
bin/repr-js build               jsi built from its forms (.tmp/repr-js/jsi/jsi, kept by the forms' key); prints its path
bin/repr-js read [--module|--strict] [--full] FILE.js [-o OUT.ae]
                                the file as JS forms in .ae text (mode :lines; --full: :full, the positions and the layer in the
                                metadata); a rejected file: its error on stderr, status 1
bin/repr-js print [--full] FILE.ae [-o OUT.js]
                                JS forms as JavaScript (mode :lines; --full: the layer's text, the original byte for byte)
USAGE
  exit 2
}

read_main() {
  local verb=$1; shift
  local goal=() full= out=() files=()
  while [ $# -gt 0 ]; do
    case $1 in
      --module) goal=(--module) ;;
      --strict) goal=(--strict) ;;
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
      jsi_build
      local d; d=$(mktemp "$TMPDIR/repr-js-read.XXXXXX")
      "$(jsi_exe)" dump "${goal[@]}" ${full:+} $([ -n "$full" ] || echo --lines) "${files[0]}" > "$d"
      local rc=0
      (cd "$root" && arbace_tool -m arbace.repr.js ae "$d" $full "${out[@]}") || rc=$?
      rm -f "$d"; return $rc ;;
    print)
      [ ${#files[@]} -eq 1 ] || read_usage
      (cd "$root" && arbace_tool -m arbace.repr.js print $full "${files[0]}" "${out[@]}") ;;
  esac
}

. "$root/bin/lib/tools.bash"
read_main "$@"
