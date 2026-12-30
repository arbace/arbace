# bin/js page and bin/repr-js check page (doc/js/SPEC.md §10; JS3, queue 662): the page build and its check. Sourced by bin/js
# and bin/repr-js with their variables (root, main) and the verb's arguments; corpora.bash and build.bash sourced first.
#
# The build: jsi dumps the app's modules (its .ts in the TypeScript goal, its .js and .mjs in the Module goal), its .wgsl files
# in WGSL's grammar (JS7.6: one it rejects stops the build with the parser's message; the files are still copied byte for
# byte) and the panel's module (bin/lib/repr-js/page/panel.ts), then one stage-0 process, arbace.repr.js.page, strips, resolves, prints and writes
# the page into WORK/out, which then replaces OUT. Memory: jsi well under 100 MB, the stage-0 process under 1 GB.
#
# The check: each app of test/js/web/ (a directory with page.edn), or those named, built twice (another output directory,
# a copy of the app at another path, a second later, another TZ), the two trees equal; no host path, user, host name or the
# day's date in the output; the build against the app's expected.sha256 (every file's SHA-256; --record writes it); two
# negative controls (a constant of a .ts module and a byte of a .wgsl file changed), each of which must change the manifest's
# digest and fail the record; every printed .js read back by JS1's reader to the forms that printed it; the app's TypeScript
# stripped by jsi and by the mirror to the same forms; JS7.6: a third control, a .wgsl file the grammar rejects, must stop
# the build. Work in .tmp/repr-js/page-check/NAME, rewritten by each run.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

page_usage() {
  cat >&2 <<'USAGE'
bin/js page DIR [OUT] [--work W]   the page of the app in DIR (its page.edn: :entry, :title, :imports, :assets, :panel,
                                   :slider, :npm; doc/js/SPEC.md §10) written into OUT (default .tmp/repr-js/page/NAME, NAME DIR's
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

# page_engine DIR: true when the app's page.edn asks for the engine switch (JS8.3: `:engine true`)
page_engine() { grep -qE '^[^;]*:engine +true' "$1/page.edn"; }

# page_files OUT: the page's files, sorted, as the record holds them: all but the two the build names by jsi's key (JS8.3,
# doc/js/SPEC.md §16.4: engine/jsi.wasm and engine/engine.edn, which would move the record with every jsi commit), and the
# guard's mark .jsi-work (OUT is guarded as a --work: outside .tmp/jsi and .tmp/repr-js it must be absent, empty or a page
# bin/js page wrote; the coordinator, 2026-12-17)
page_files() { (cd "$1" && find . -type f | sed 's|^\./||' | grep -vxE 'engine/(jsi\.wasm|engine\.edn)|\.jsi-work' | LC_ALL=C sort); }

# page_build DIR OUT WORK: the page of DIR into OUT (replaced); the summary on stdout
page_build() {
  local dir work=$3 out=$2 exe list=$3/modules.tsv dumps=$3/dumps.list n=0 f goal panel=$root/bin/lib/repr-js/page/panel.ts
  dir=$(page_abs "$1") || return 2
  [ -f "$dir/page.edn" ] || { echo "bin/js page: no page.edn in $1" >&2; return 2; }
  case "$(realpath -m "$out")/" in "$dir"/*|"$root"/) echo "bin/js page: OUT $out is inside the app or the checkout's root" >&2; return 2 ;; esac
  # OUT is replaced whole: guarded as a --work is (the coordinator, 2026-12-17), before anything is built; marked when written
  out=$(arbace_work_resolve jsi "$out") || return 2
  jsi_build; exe=$(jsi_exe)
  jsi_work_clear "$work" || return 2; mkdir -p "$work/dump" "$work/out"
  : > "$list"; : > "$dumps"
  while IFS= read -r f; do
    case $f in *.d.ts) continue ;; *.ts) goal=ts ;; *.js|*.mjs) goal=module ;; *.wgsl) goal=wgsl ;; *) continue ;; esac
    printf '%s\t%s\t%s/dump/%d.dump\tlines\n' "$goal" "$dir/$f" "$work" "$n" >> "$dumps"
    printf '%s\t%s/dump/%d.dump\n' "$f" "$work" "$n" >> "$list"
    n=$((n + 1))
  done < <(cd "$dir" && find . -type f ! -name '.*' | sed 's|^\./||' | LC_ALL=C sort)
  # JS7.7: page.edn's :npm ["NAME" ...], the npm packages its bare specifiers name, each resolved to its pinned package's entry
  # module (bin/lib/repr-js/corpora.bash's jscorp_npm_entry: package.json's module, else main) read from the store, verified
  # (a package not stamped refused), as the app's module npm/NAME/ENTRY, its kind esm or cjs
  local pkg pdir pent pk
  for pkg in $(sed -n 's/^ *:npm *\[\([^]]*\)\].*/\1/p' "$dir/page.edn" | tr -d '"'); do
    pdir=$(jscorp_npm_dir "$pkg") || return 1
    read -r pent pk < <(jscorp_npm_entry "$pkg") || return 1
    [ -f "$pdir/$pent" ] || { echo "bin/js page: npm package $pkg: no entry module $pent" >&2; return 1; }
    printf 'module\t%s\t%s/dump/%d.dump\tlines\n' "$pdir/$pent" "$work" "$n" >> "$dumps"
    printf 'npm/%s/%s\t%s/dump/%d.dump\t%s\t%s\t%s\n' "$pkg" "$pent" "$work" "$n" "$pdir/$pent" "$pk" "$pkg" >> "$list"
    n=$((n + 1))
  done
  printf 'ts\t%s\t%s/dump/panel.dump\tlines\n' "$panel" "$work" >> "$dumps"
  "$exe" dump --batch "$dumps"
  # JS7.6: each .wgsl file read by WGSL's grammar (jsi dump --wgsl); one it rejects stops the build with the parser's message
  while IFS=$'\t' read -r f d; do
    case $f in *.wgsl) ;; *) continue ;; esac
    if grep -q '^(wgsl/error' <<< "$(head -c 12 "$d")"; then
      echo "bin/js page: $f: $(sed -n 's/^(wgsl\/error "\(.*\)" :pos \[\([0-9]*\) \([0-9]*\)\])$/\1 at [\2 \3]/p' "$d")" >&2
      return 1
    fi
  done < "$list"
  # JS8.3: page.edn's `:engine true`, the page's two engines: the switch (js/web/boot.js), jsi's loader (js/web/loader.js) and
  # Go's wasm_exec.js written by the build into engine/ with engine.json; then jsi.wasm (built at jsi's key) and engine.edn
  # naming that key, which are neither in the manifest nor in the page's record (page_files)
  local engine=
  if page_engine "$dir"; then
    jsi_wasm_build || return 1
    engine=$work/engine-src; mkdir -p "$engine"
    cp "$root/js/web/boot.js" "$root/js/web/loader.js" "$engine/" || return 1
    cp "$(jscorp_goroot)/lib/wasm/wasm_exec.js" "$engine/" || return 1
  fi
  GOMEMLIMIT=${REPR_JS_GOMEMLIMIT:-1200MiB} \
    arbace_tool -m arbace.repr.js.page build "$dir" "$list" "$work/out" "$work" "$panel" "$work/dump/panel.dump" \
      ${engine:+"$engine"} || return 1
  if [ -n "$engine" ]; then
    local wasm key; wasm=$(readlink -f "$(jsi_wasm)"); key=$(jsi_key)
    cp "$wasm" "$work/out/engine/jsi.wasm" || return 1
    { echo ";; the page's engine (bin/js page, doc/js/SPEC.md §16.2, §16.4; JS8.3): jsi.wasm, Arbace's JavaScript engine for js/wasm,"
      echo ";; named by jsi's key, which the loader passes to jsi.wasm (it refuses another). Neither this file nor jsi.wasm is in"
      echo ";; the manifest or the page's record (expected.sha256). Read with the Clojure reader."
      printf '{:key "%s"\n :wasm "jsi.wasm"\n :bytes %s\n :sha256 "%s"}\n' "$key" "$(stat -c %s "$wasm")" "$(sha256sum < "$wasm" | cut -c1-64)"
    } > "$work/out/engine/engine.edn"
    echo "page: the engine: jsi.wasm, $(stat -c %s "$wasm") bytes at jsi's key $(cut -c1-12 <<< "$key")"
  fi
  rm -rf "$out"; mkdir -p "$(dirname "$out")"; mv "$work/out" "$out"; : > "$out/.jsi-work"
}

# page_judge OUT EXPECTED: the build's files against the record (the same paths, each its SHA-256); the differences on stdout
page_judge() {
  local out=$1 rec=$2
  [ -f "$rec" ] || { echo "no record $rec"; return 1; }
  diff <(cd "$out" && page_files . | xargs -d '\n' sha256sum) "$rec" > "$out.judge" && return 0
  head -5 "$out.judge"; return 1
}

# page_mutate KIND DIR: one control's change in the copy DIR (ts: the first `const NAME = DIGITS;` of the first .ts module that
# has one, the slider's const aside, its number plus one; wgsl: the first digit of the first .wgsl file, plus one modulo 10); what it changed on stdout
page_mutate() {
  local kind=$1 dir=$2 f
  case $kind in
    ts) # the slider's const (page.edn's :const) is not the control's: its values are the slider's
        local own; own=$(sed -n 's/.*:const *"\([^"]*\)".*/\1/p' "$dir/page.edn" | sed -n 1p)
        for f in $(cd "$dir" && find . -name '*.ts' ! -name '*.d.ts' | LC_ALL=C sort); do
          if [ "$(grep -E '^(export )?const [A-Za-z_$][A-Za-z0-9_$]* *(: *number *)?= *[0-9]+;' "$dir/$f" | grep -cvE "const ${own:-^} ")" -gt 0 ]; then
            awk -v own="${own:-^}" 'done != 1 && $0 !~ ("const " own " ") && match($0, /^(export )?const [A-Za-z_$][A-Za-z0-9_$]* *(: *number *)?= *[0-9]+;/) {
                   s = substr($0, RSTART, RLENGTH); if (match(s, /[0-9]+;$/)) {
                     n = substr(s, RSTART, RLENGTH - 1); print "ts: " FILENAME ": " substr(s, 1, RSTART - 1) n " -> " n + 1 > "/dev/stderr"
                     sub(/[0-9]+;/, (n + 1) ";") } done = 1 } { print }' "$dir/$f" > "$dir/$f.new" 2> "$dir.what"
            mv "$dir/$f.new" "$dir/$f"; sed "s|$dir/||" "$dir.what"; return 0
          fi
        done ;;
    wgsl) f=$(cd "$dir" && find . -name '*.wgsl' | LC_ALL=C sort | sed -n 1p)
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
  # JS8.3: engine/jsi.wasm left out: jsi's build, named by jsi's key and in no record (Go's runtime says "root"; its build
  # information, vcs.time, the commit's date)
  if grep -rlF --exclude=jsi.wasm -e "$root" -e "$main" -e "$w" -e "$HOME/" -e "$TMPDIR" -e "$day" -e "$yday" "$w/a" > "$w/host.hits" \
     || grep -rlw --exclude=jsi.wasm -e "$user" -e "$host" "$w/a" >> "$w/host.hits"; then
    bad "the output names the host: $(head -3 "$w/host.hits" | tr '\n' ' ')"
  else ok "no host path, user ($user), host name or date ($day) in the output"; fi
  # 3. the record
  if [ "$2" = 1 ]; then
    (cd "$w/a" && page_files . | xargs -d '\n' sha256sum) > "$dir/expected.sha256"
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
  # JS7.6: a .wgsl file the grammar rejects (its first file with a stray '@' at its end) stops the build with the parser's message
  f=$(cd "$dir" && find . -name '*.wgsl' | LC_ALL=C sort | sed -n 1p)
  if [ -n "$f" ]; then
    ctl=$w/control-wgsl-reject; mkdir -p "$ctl"; cp -r "$dir" "$ctl/$name"; printf '@\n' >> "$ctl/$name/$f"
    if page_build "$ctl/$name" "$ctl/out" "$ctl/work" > "$ctl.log" 2>&1; then bad "control wgsl-reject (${f#./}): the build did not stop"
    elif grep -q "bin/js page: ${f#./}: " "$ctl.log"; then ok "control wgsl-reject stops the build as it must ($(grep -m1 "bin/js page: " "$ctl.log" | sed "s|^bin/js page: ||"))"
    else bad "control wgsl-reject (${f#./}): the build stopped without the parser's message: $(tail -2 "$ctl.log" | tr '\n' ' ')"; fi
  fi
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
  # fail-open-3-1222: with no TypeScript module (an empty sc.list) the strips' control judged nothing and said it failed as it
  # must; now it says it was not judged, as the ts mutation's control does for an app with no .ts input
  if [ ! -s "$w/sc.list" ]; then echo "n/a  $name: the strips' control: the app has no TypeScript module to strip"
  elif (cd "$root" && arbace_tool -m arbace.repr.js.page strip-check "$w/judge-control" "$w/sc") > /dev/null 2>&1; then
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
