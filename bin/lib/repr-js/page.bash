# bin/js page and bin/repr-js check page (doc/js/SPEC.md §10; JS3, queue 662): the page build and its check. Sourced by bin/js
# and bin/repr-js with their variables (root, main) and the verb's arguments; corpora.bash and build.bash sourced first.
#
# The build: jsi dumps the app's modules (its .ts in the TypeScript goal, its .js and .mjs in the Module goal) and the panel's
# module (bin/lib/repr-js/page/panel.ts), then one stage-0 process, arbace.repr.js.page, strips, resolves, prints and writes
# the page into WORK/out, which then replaces OUT. Memory: jsi well under 100 MB, the stage-0 process under 1 GB.
#
# The check: each app of test/js/web/ (a directory with page.edn), or those named, built twice (another output directory,
# a copy of the app at another path, a second later, another TZ), the two trees equal; no host path, user, host name or the
# day's date in the output; the build against the app's expected.sha256 (every file's SHA-256; --record writes it); two
# negative controls (a constant of a .ts module and a byte of a .wgsl file changed), each of which must change the manifest's
# digest and fail the record; every printed .js read back by JS1's reader to the forms that printed it; the app's TypeScript
# stripped by jsi and by the mirror to the same forms. Work in .tmp/repr-js/page-check/NAME, rewritten by each run.

page_usage() {
  cat >&2 <<'USAGE'
bin/js page DIR [OUT] [--work W]   the page of the app in DIR (its page.edn: :entry, :title, :imports, :assets, :panel,
                                   :slider; doc/js/SPEC.md §10) written into OUT (default .tmp/repr-js/page/NAME, NAME DIR's
                                   name): index.html, app/ (the printed modules and the assets), the panel's files when asked,
                                   manifest.edn (each file's bytes, SHA-256 and MIME type); serve it with bin/wasm serve OUT
bin/repr-js check page [DIR...] [--record]
                                   the page build's check over test/js/web/*/ (or DIR...): two builds equal, no host name or
                                   time in them, the record expected.sha256 (--record: written), two negative controls, the
                                   printed modules read back by JS1, the strips of jsi and the mirror equal
USAGE
  exit 2
}

page_abs() { (cd "$1" && pwd); }

# page_build DIR OUT WORK: the page of DIR into OUT (replaced); the summary on stdout
page_build() {
  local dir work=$3 out=$2 exe list=$3/modules.tsv dumps=$3/dumps.list n=0 f goal panel=$root/bin/lib/repr-js/page/panel.ts
  dir=$(page_abs "$1") || return 2
  [ -f "$dir/page.edn" ] || { echo "bin/js page: no page.edn in $1" >&2; return 2; }
  case "$(realpath -m "$out")/" in "$dir"/*|"$root"/) echo "bin/js page: OUT $out is inside the app or the checkout's root" >&2; return 2 ;; esac
  jsi_build; exe=$(jsi_exe)
  rm -rf "$work"; mkdir -p "$work/dump" "$work/out"
  : > "$list"; : > "$dumps"
  while IFS= read -r f; do
    case $f in *.d.ts) continue ;; *.ts) goal=ts ;; *.js|*.mjs) goal=module ;; *) continue ;; esac
    printf '%s\t%s\t%s/dump/%d.dump\tlines\n' "$goal" "$dir/$f" "$work" "$n" >> "$dumps"
    printf '%s\t%s/dump/%d.dump\n' "$f" "$work" "$n" >> "$list"
    n=$((n + 1))
  done < <(cd "$dir" && find . -type f ! -name '.*' | sed 's|^\./||' | LC_ALL=C sort)
  printf 'ts\t%s\t%s/dump/panel.dump\tlines\n' "$panel" "$work" >> "$dumps"
  "$exe" dump --batch "$dumps"
  GOMEMLIMIT=${REPR_JS_GOMEMLIMIT:-1200MiB} \
    arbace_tool -m arbace.repr.js.page build "$dir" "$list" "$work/out" "$work" "$panel" "$work/dump/panel.dump" || return 1
  rm -rf "$out"; mkdir -p "$(dirname "$out")"; mv "$work/out" "$out"
}

# page_judge OUT EXPECTED: the build's files against the record (the same paths, each its SHA-256); the differences on stdout
page_judge() {
  local out=$1 rec=$2
  [ -f "$rec" ] || { echo "no record $rec"; return 1; }
  diff <(cd "$out" && find . -type f | sed 's|^\./||' | LC_ALL=C sort | xargs -d '\n' sha256sum) "$rec" > "$out.judge" && return 0
  head -5 "$out.judge"; return 1
}

# page_mutate KIND DIR: one control's change in the copy DIR (ts: the first `const NAME = DIGITS;` of the first .ts module that
# has one, the slider's const aside, its number plus one; wgsl: the first digit of the first .wgsl file, plus one modulo 10); what it changed on stdout
page_mutate() {
  local kind=$1 dir=$2 f
  case $kind in
    ts) # the slider's const (page.edn's :const) is not the control's: its values are the slider's
        local own; own=$(sed -n 's/.*:const *"\([^"]*\)".*/\1/p' "$dir/page.edn" | head -1)
        for f in $(cd "$dir" && find . -name '*.ts' ! -name '*.d.ts' | LC_ALL=C sort); do
          if grep -E '^(export )?const [A-Za-z_$][A-Za-z0-9_$]* *(: *number *)?= *[0-9]+;' "$dir/$f" | grep -qvE "const ${own:-^} "; then
            awk -v own="${own:-^}" 'done != 1 && $0 !~ ("const " own " ") && match($0, /^(export )?const [A-Za-z_$][A-Za-z0-9_$]* *(: *number *)?= *[0-9]+;/) {
                   s = substr($0, RSTART, RLENGTH); if (match(s, /[0-9]+;$/)) {
                     n = substr(s, RSTART, RLENGTH - 1); print "ts: " FILENAME ": " substr(s, 1, RSTART - 1) n " -> " n + 1 > "/dev/stderr"
                     sub(/[0-9]+;/, (n + 1) ";") } done = 1 } { print }' "$dir/$f" > "$dir/$f.new" 2> "$dir.what"
            mv "$dir/$f.new" "$dir/$f"; sed "s|$dir/||" "$dir.what"; return 0
          fi
        done ;;
    wgsl) f=$(cd "$dir" && find . -name '*.wgsl' | LC_ALL=C sort | head -1)
          if [ -n "$f" ]; then
            awk 'done != 1 && match($0, /[0-9]/) { d = substr($0, RSTART, 1); e = (d + 1) % 10
                   print "wgsl: " FILENAME ": line " NR ": " d " -> " e > "/dev/stderr"
                   $0 = substr($0, 1, RSTART - 1) e substr($0, RSTART + 1); done = 1 } { print }' "$dir/$f" > "$dir/$f.new" 2> "$dir.what"
            mv "$dir/$f.new" "$dir/$f"; sed "s|$dir/||" "$dir.what"; return 0
          fi ;;
  esac
  return 1
}

# page_check_app DIR RECORD: one app's check; its verdicts on stdout, status 1 on a failure
page_check_app() {
  local dir name w fail=0 da db d k i exe what host user day yday ctl
  dir=$(page_abs "$1"); name=$(basename "$dir"); w=$root/.tmp/repr-js/page-check/$name
  rm -rf "$w"; mkdir -p "$w"
  ok() { echo "ok   $name: $*"; }
  bad() { echo "FAIL $name: $*"; fail=1; }
  # 1. two builds: other output directories, the app copied to another path, a second later, another time zone
  page_build "$dir" "$w/a" "$w/a.work" > "$w/a.log" 2>&1 || { bad "the build: $(tail -3 "$w/a.log" | tr '\n' ' ')"; return 1; }
  sed "s/^/       /" "$w/a.log" | grep 'page:' || true
  sleep 1
  mkdir -p "$w/elsewhere/src"; cp -r "$dir" "$w/elsewhere/src/$name"
  TZ=Pacific/Kiritimati LC_ALL=C page_build "$w/elsewhere/src/$name" "$w/elsewhere/b" "$w/elsewhere/b.work" > "$w/b.log" 2>&1 \
    || { bad "the second build: $(tail -3 "$w/b.log" | tr '\n' ' ')"; return 1; }
  da=$(tree_digest "$w/a"); db=$(tree_digest "$w/elsewhere/b")
  if diff -r "$w/a" "$w/elsewhere/b" > "$w/ab.diff" && [ "$da" = "$db" ]; then
    ok "two builds equal: $(find "$w/a" -type f | wc -l) files, tree $da, manifest $(sha256sum < "$w/a/manifest.edn" | cut -c1-16)"
  else bad "the two builds differ: $(head -3 "$w/ab.diff" | tr '\n' ' ')"; fi
  # 2. nothing of the host: its paths, the user, the host's name, the day
  user=$(id -un); host=$(hostname); day=$(date -u +%Y-%m-%d); yday=$(date -u -d @$(( $(date -u +%s) - 86400 )) +%Y-%m-%d)
  if grep -rlF -e "$root" -e "$main" -e "$w" -e "$HOME/" -e "$TMPDIR" -e "$day" -e "$yday" "$w/a" > "$w/host.hits" \
     || grep -rlw -e "$user" -e "$host" "$w/a" >> "$w/host.hits"; then
    bad "the output names the host: $(head -3 "$w/host.hits" | tr '\n' ' ')"
  else ok "no host path, user ($user), host name or date ($day) in the output"; fi
  # 3. the record
  if [ "$2" = 1 ]; then
    (cd "$w/a" && find . -type f | sed 's|^\./||' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$dir/expected.sha256"
    ok "recorded $(wc -l < "$dir/expected.sha256") files into ${dir#$root/}/expected.sha256"
  fi
  if d=$(page_judge "$w/a" "$dir/expected.sha256"); then ok "the build equals ${dir#$root/}/expected.sha256"
  else bad "the build differs from ${dir#$root/}/expected.sha256: $(echo "$d" | tr '\n' ' ')"; fi
  # 4. the negative controls: a changed input changes the digest and fails the record
  for k in ts wgsl; do
    ctl=$w/control-$k; mkdir -p "$ctl"; cp -r "$dir" "$ctl/$name"
    if ! what=$(page_mutate $k "$ctl/$name" 2>&1); then echo "n/a  $name: control $k: the app has no $k input to change"; continue; fi
    if ! page_build "$ctl/$name" "$ctl/out" "$ctl/work" > "$ctl.log" 2>&1; then bad "control $k: its build failed: $(tail -2 "$ctl.log" | tr '\n' ' ')"; continue; fi
    if cmp -s "$w/a/manifest.edn" "$ctl/out/manifest.edn"; then bad "control $k ($what): the manifest's digest did not change"
    elif page_judge "$ctl/out" "$dir/expected.sha256" > /dev/null; then bad "control $k ($what): the record did not catch it"
    else ok "control $k fails as it must ($what; $(diff <(sed -n 's/.*:path "\([^"]*\)".*:sha256 "\([^"]*\)".*/\1 \2/p' "$w/a/manifest.edn") \
                <(sed -n 's/.*:path "\([^"]*\)".*:sha256 "\([^"]*\)".*/\1 \2/p' "$ctl/out/manifest.edn") | grep -c '^>') files changed)"; fi
  done
  # 5. every printed module read back by JS1's reader to the forms that printed it; jsi's strips against the mirror's
  exe=$(jsi_exe); mkdir -p "$w/rb" "$w/sc"
  awk -F'\t' -v o="$w/a" -v r="$w/rb" '{ printf "module\t%s/%s\t%s/%d.dump\tlines\n", o, $1, r, NR - 1 }' "$w/a.work/canon.tsv" > "$w/rb.list"
  awk -F'\t' -v s="$dir" -v r="$w/sc" '{ printf "ts\t%s\t%s/%d.dump\n", ($1 ~ /^\//) ? $1 : s "/" $1, r, NR - 1 }' "$w/a.work/strip.tsv" > "$w/sc.list"
  "$exe" dump --batch "$w/rb.list"; [ ! -s "$w/sc.list" ] || "$exe" strip --batch "$w/sc.list"
  if (cd "$root" && arbace_tool -m arbace.repr.js.page readback "$w/a.work" "$w/rb") > "$w/rb.out" 2>&1; then
    ok "$(wc -l < "$w/rb.list") printed modules read back by JS1 to the forms that printed them"
  else bad "the read-back: $(head -3 "$w/rb.out" | tr '\n' ' ')"; fi
  if (cd "$root" && arbace_tool -m arbace.repr.js.page strip-check "$w/a.work" "$w/sc") > "$w/sc.out" 2>&1; then
    ok "$(wc -l < "$w/sc.list") TypeScript modules (the panel's among them when it has one): jsi's strip equals the mirror's"
  else bad "the strips: $(head -3 "$w/sc.out" | tr '\n' ' ')"; fi
  # their controls: the first module's recorded forms perturbed (another digest) must fail each judge
  mkdir -p "$w/judge-control"
  sed '1s/\t[0-9a-f]*$/\t0000000000000000000000000000000000000000000000000000000000000000/' "$w/a.work/canon.tsv" > "$w/judge-control/canon.tsv"
  sed '1s/\t[0-9a-f]*$/\t0000000000000000000000000000000000000000000000000000000000000000/' "$w/a.work/strip.tsv" > "$w/judge-control/strip.tsv"
  if (cd "$root" && arbace_tool -m arbace.repr.js.page readback "$w/judge-control" "$w/rb") > /dev/null 2>&1; then
    bad "the read-back's control (a perturbed digest) passes"
  else ok "the read-back's control fails as it must"; fi
  if [ -s "$w/sc.list" ] && (cd "$root" && arbace_tool -m arbace.repr.js.page strip-check "$w/judge-control" "$w/sc") > /dev/null 2>&1; then
    bad "the strips' control (a perturbed digest) passes"
  else ok "the strips' control fails as it must"; fi
  return $fail
}

page_check() {
  local record=0 apps=() a rc=0 t0
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=1 ;;
      -h|--help) page_usage ;;
      -*) echo "repr-js check page: unknown option $1" >&2; page_usage ;;
      *) apps+=("$1") ;;
    esac
    shift
  done
  if [ ${#apps[@]} -eq 0 ]; then
    for a in "$root"/test/js/web/*/page.edn; do apps+=("$(dirname "$a")"); done
  fi
  t0=$(date -u +%s)
  for a in "${apps[@]}"; do page_check_app "$a" $record || rc=1; done
  echo "check page: ${#apps[@]} apps, $(( $(date -u +%s) - t0 )) s: $([ $rc = 0 ] && echo pass || echo FAIL)"
  return $rc
}

page_main() {
  local verb=$1; shift
  case $verb in
    page)
      local dir= out= work= args=()
      while [ $# -gt 0 ]; do
        case $1 in
          --work) work=$2; shift ;;
          -h|--help) page_usage ;;
          -*) echo "bin/js page: unknown option $1" >&2; page_usage ;;
          *) args+=("$1") ;;
        esac
        shift
      done
      [ ${#args[@]} -ge 1 ] && [ ${#args[@]} -le 2 ] || page_usage
      dir=${args[0]}
      [ -d "$dir" ] || { echo "bin/js page: no directory $dir" >&2; exit 2; }
      local name; name=$(basename "$(page_abs "$dir")")
      out=${args[1]:-$root/.tmp/repr-js/page/$name}
      work=${work:-$root/.tmp/repr-js/page/$name.work}
      page_build "$dir" "$out" "$work"
      echo "bin/js page: wrote $out (serve it: bin/wasm serve $out [PORT])" ;;
    check) page_check "$@" ;;
  esac
}

. "$root/bin/lib/tools.bash"
page_main "$@"
