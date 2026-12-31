# bin/jsi shim (doc/js/SPEC.md §16.2-§16.3; JS7.3, queue 663; WAS17 (b)): Go's js/wasm programs run on jsi's page world through
# the browser's own glue, WebAssembly's JavaScript API over wai (go/arbace/js/page/wasm), by the shim's driver
# (go/arbace/jsi/shim): a build of its own, keyed by its forms, js's and wai's, so that jsi's own build (bin/jsi build) never
# compiles wai or syscall/js; and the check of wai's js corpus through it. Sourced by bin/jsi with its root and the verb's
# arguments; corpora.bash, build.bash and tools.bash sourced first.
#
#   shim node|page [OPTION...] ...   one run of the shim's driver (its usage: go/arbace/jsi/shim's header)
#   shim --check [--record | --essential LIST] [--work DIR]
#                                    wai's js corpus (test/wasm/js-run.txt; its runs here alone since JS7.4): syscall/js's tests
#                                    and Go's own programs (test/wasm/js/NAME) built for js/wasm by TamaGo's go and run through
#                                    Go's wasm_exec_node.js and wasm_exec.js, the scene (wasm/demo) through wasm/web/arbace.js
#                                    and wasm_exec's imports, none edited; each judged by wai's own statement (want.out,
#                                    want.status, want.err; the tests' --- lines; the scene's frames.edn and digests.edn by
#                                    test/wasm/frames.ae), the same IDs (js/...); the controls test/wasm/controls-js.txt's
#                                    program lines (vs, self, shift, input, scene-self) and test/js/controls-shim.txt's;
#                                    fs (Node's fs and process: the same program on the host its judge), node-api and node-rejection (Node's forms
#                                    Go never uses, a script) and wasm-api (WebAssembly's API and the other globals: the pinned
#                                    Chromium its judge), js-shim-cure-1222;
#                                    against test/js/shim-results.edn, classes test/js/divergences-shim.edn (arbace.js.shim)
#                                    --essential LIST (JS7.8): LIST's js/NAME rows alone (test/js/essential-page.txt, by bin/jsi
#                                    page --check --essential) with the controls whose subject is one of them, each held to its
#                                    record's rows
#   shim --record-fs                 test/wasm/js/fs/want.out from the host's run of the program
#   shim --record-api                test/js/web/wasm-api/want.out from the pinned Chromium's run of the page (the oracle tier)
#
# The work (default .tmp/jsi/shim/check): runs/ID (out, err, status, frames.edn), rows.tsv, controls.tsv, results.edn. The
# builds: .tmp/jsi/shim/{print,print-root,shim,key} (the driver), .tmp/jsi/shim/go (the programs, cached by their sources' and
# Go's hash). Memory: the print about 1.5 GB, go build about 1 GB, one at a time; a run under ulimit -v 4 GiB.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

shim_dir=$root/.tmp/jsi/shim

shim_exe() { echo "${JSI_SHIM_EXE:-$shim_dir/shim}"; }

shim_usage() { sed -n '7,26p' "$root/bin/lib/jsi/shim.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# shim_key: the SHA-256 of the driver's forms, js's (the page world and WebAssembly's API among them), wai's, libm's (queue 675) and Go's VERSION
# (the Bun host, go/arbace/js/bun, left out: JS10.1, bin/lib/jsi/bun.bash)
# (the WHATWG classes, go/arbace/js/whatwg, left out too: JS10.6, installed by the Bun host alone so far)
shim_key() {
  local goroot; goroot=$(jscorp_goroot)
  { (cd "$root" && find go/arbace/js.ae go/arbace/js go/arbace/jsi/shim.ae go/arbace/jsi/shim go/arbace/wai.ae go/arbace/wai go/arbace/libm.ae go/arbace/libm \
       -type f -not -path "go/arbace/js/bun*" \
       -not -path "go/arbace/js/whatwg*" | LC_ALL=C sort | xargs sha256sum)
    (. "$root/bin/lib/repr-go-host.bash" && repr_go_printer_key); head -1 "$goroot/VERSION"; } | sha256sum | cut -c1-64
}

# shim_build: the driver built when its key changed ($JSI_SHIM_EXE: that executable instead); prints nothing
# one build at a time under .tmp/jsi/shim/shim.lock, the key read again once the lock is ours (queue 723: two unlocked builds, each
# beginning with rm -rf .tmp/jsi/shim/print, failed each other's, as rv64i's in GG5's fourth clean run)
shim_current() { [ -x "$shim_dir/shim" ] && [ -d "$shim_dir/print/mod" ] && [ "$(cat "$shim_dir/key" 2>/dev/null)" = "$1" ]; }
shim_build() {
  [ -z "${JSI_SHIM_EXE:-}" ] || return 0
  local key; key=$(shim_key)
  shim_current "$key" && return 0
  mkdir -p "$shim_dir"
  ( flock 9
    shim_current "$key" && exit 0
    rm -f "$shim_dir/key"
    shim_build_locked && echo "$key" > "$shim_dir/key" ) 9> "$shim_dir/shim.lock"
}
shim_build_locked() {
  local goroot out=$shim_dir/print src=$shim_dir/print-root exe=$shim_dir/shim
  goroot=$(jscorp_goroot)
  rm -rf "$out" "$src"; mkdir -p "$src/go/arbace/jsi"
  ln -s "$root/go/arbace/js.ae" "$root/go/arbace/wai.ae" "$root/go/arbace/wai" "$src/go/arbace/"
  ln -s "$root/go/arbace/libm.ae" "$root/go/arbace/libm" "$src/go/arbace/" # queue 675: arbace/js/jsmath's pow
  cp -rs "$root/go/arbace/js" "$src/go/arbace/"
  rm -rf "$src/go/arbace/js/bun" "$src/go/arbace/js/bun.ae"
  rm -rf "$src/go/arbace/js/whatwg" "$src/go/arbace/js/whatwg.ae"
  ln -s "$root/go/arbace/jsi/shim.ae" "$root/go/arbace/jsi/shim" "$src/go/arbace/jsi/"
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-1500MiB} "$root/bin/build-go" --print-only --module arbace --work "$out" "$src" >&2 || return 1
  (cd "$out/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_SHIM_GOCACHE:-$shim_dir/gocache}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath -o "$exe.new" ./jsi/shim/) &&
  mv -f "$exe.new" "$exe"
}

# the programs: built for js/wasm by TamaGo's go, cached by their sources' and Go's hash
shim_go_env() {
  echo GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOPROXY=off GOEXPERIMENT= CGO_ENABLED=0 GOOS=js GOARCH=wasm \
    GOCACHE="${JSI_SHIM_GOCACHE:-$shim_dir/gocache}" GOMAXPROCS=${GOMAXPROCS:-4} GOMEMLIMIT=${JS_GO_GOMEMLIMIT:-1200MiB}
}

shim_go_key() { { head -1 "$goroot/VERSION"; cat "$@"; } | sha256sum | cut -c1-24; }

# shim_build_own NAME: test/wasm/js/NAME/main.go built in GOPATH mode; echoes the module's path
shim_build_own() {
  local d=$root/test/wasm/js/$1 key out new
  key=$(shim_go_key "$d/main.go")
  out=$shim_dir/go/own/$1-$key.wasm
  if [ ! -f "$out" ]; then
    mkdir -p "$shim_dir/go/own"
    # built under a name of its own (two builds at once shared OUT.tmp), the files of builds since killed removed first
    # (bin/lib/atomic-build.bash's ab_sweep)
    . "$root/bin/lib/atomic-build.bash" && ab_sweep "$out" || return 1; new=$out.new.$BASHPID
    (cd "$d" && env $(shim_go_env) GO111MODULE=off "$goroot/bin/go" build -trimpath -o "$new" main.go) > "$shim_dir/go/own/$1.log" 2>&1 \
      || { rm -f "$new"; echo "build failed: $(head -1 "$shim_dir/go/own/$1.log" | cut -c1-200)"; return 1; }
    mv -f "$new" "$out"
  fi
  echo "$out"
}

# shim_build_test: syscall/js's test binary
shim_build_test() {
  local key out new
  key=$(shim_go_key "$goroot"/src/syscall/js/*.go "$goroot"/src/syscall/js/*.s)
  out=$shim_dir/go/syscall_js-$key.wasm
  if [ ! -f "$out" ]; then
    mkdir -p "$shim_dir/go"
    # built under a name of its own (two builds at once shared OUT.tmp), the files of builds since killed removed first
    # (bin/lib/atomic-build.bash's ab_sweep)
    . "$root/bin/lib/atomic-build.bash" && ab_sweep "$out" || return 1; new=$out.new.$BASHPID
    (cd "$goroot/src" && env $(shim_go_env) "$goroot/bin/go" test -c -trimpath -o "$new" syscall/js) > "$shim_dir/go/syscall_js.log" 2>&1 \
      || { rm -f "$new"; echo "build failed: $(head -1 "$shim_dir/go/syscall_js.log" | cut -c1-200)"; return 1; }
    mv -f "$new" "$out"
  fi
  echo "$out"
}

# shim_build_scene: the demo (wasm/demo's ./scene/) for js/wasm
shim_build_scene() {
  local key out new
  key=$( (cd "$root" && find wasm/demo -type f | LC_ALL=C sort | xargs sha256sum; head -1 "$goroot/VERSION") | sha256sum | cut -c1-24)
  out=$shim_dir/go/scene-$key.wasm
  if [ ! -f "$out" ]; then
    mkdir -p "$shim_dir/go"
    # built under a name of its own (two builds at once shared OUT.tmp), the files of builds since killed removed first
    # (bin/lib/atomic-build.bash's ab_sweep)
    . "$root/bin/lib/atomic-build.bash" && ab_sweep "$out" || return 1; new=$out.new.$BASHPID
    (cd "$root/wasm/demo" && env $(shim_go_env) GO111MODULE=on GOWORK=off "$goroot/bin/go" build -trimpath -o "$new" ./scene/) \
      > "$shim_dir/go/scene-build.log" 2>&1 || { rm -f "$new"; echo "build failed: $(head -1 "$shim_dir/go/scene-build.log" | cut -c1-200)"; return 1; }
    mv -f "$new" "$out"
  fi
  echo "$out"
}

# shim_run OUTDIR MODE ARGS...: one run of the driver: OUTDIR/{out,err,status}; with shim_aot set (the core's twin of the
# driver, bin/lib/core/js-shim: queue 881) its AOT counts' line (`jsi aot: ...`) is taken out of err (the whole in err.all) and
# its counts written to OUTDIR/counts (INTERP-STATIC<TAB>INTERP-DYNAMIC<TAB>UNIT); jsi's own driver prints no such line
shim_run() {
  local o=$1 st=0; shift
  mkdir -p "$o"
  (umask 022; ulimit -v 4194304; exec timeout "${JSI_SHIM_TIMEOUT:-600}" "$(shim_exe)" "$@") > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
  if [ -n "${shim_aot:-}" ]; then
    mv "$o/err" "$o/err.all"; grep -v '^jsi aot: ' "$o/err.all" > "$o/err" || true
    sed -n 's/^jsi aot: interp-static \([0-9]*\) interp-dynamic \([0-9]*\) unit \(.*\)$/\1\t\2\t\3/p' "$o/err.all" | tail -1 > "$o/counts"
  fi
}

shim_clean() { head -1 "$1" | cut -c1-160 | tr '\t"\\' '  /'; }

# shim_own_run NAME OUTDIR [EXTRA...]: a program built and run through wasm_exec_node.js with its args file's options and
# arguments (EXTRA: more of the driver's options), or NAME's main.js run as Node runs a script; 1 and the build's message on
# stdout when it does not build (also called by bin/lib/core/js-hosts for the core's twin). With shim_wrong set (a control:
# JavaScript that makes a member wrong) that runs first, in the same world: a script of its own requires the glue after it
shim_own_run() {
  local n=$1 o=$2 exe glue=$goroot/lib/wasm/wasm_exec_node.js a opts=() pre=() post=()
  shift 2
  if [ -f "$root/test/wasm/js/$n/main.js" ]; then glue=$root/test/wasm/js/$n/main.js exe=$glue
  else exe=$(shim_build_own "$n") || { echo "$exe"; return 1; }; fi
  rm -rf "$o"; mkdir -p "$o/scratch"
  if [ -n "${shim_wrong:-}" ]; then
    mkdir -p "$o/wrong"
    ln -s "$goroot/lib/wasm/wasm_exec.js" "$glue" "$o/wrong/"
    printf '%s\nrequire("./%s");\n' "$shim_wrong" "$(basename "$glue")" > "$o/wrong/wrong.js"
    glue=$o/wrong/wrong.js
  fi
  if [ -f "$root/test/wasm/js/$n/args" ]; then
    for a in $(cat "$root/test/wasm/js/$n/args"); do opts+=("${a//SCRATCH/$o/scratch}"); done
  fi
  while [ ${#opts[@]} -gt 0 ] && [ "${opts[0]#--}" != "${opts[0]}" ]; do pre+=("${opts[0]}" "${opts[1]}"); opts=("${opts[@]:2}"); done
  post=(${opts[@]+"${opts[@]}"})
  shim_run "$o" node ${pre[@]+"${pre[@]}"} "$@" "$glue" "$exe" ${post[@]+"${post[@]}"}
}

# shim_own NAME [WANT-NAME [EXTRA...]]: a program's run through wasm_exec_node.js, judged against its statement (WANT-NAME:
# another program's, for the controls; EXTRA: more of the driver's options); a row
shim_own() {
  local n=$1 wd=$root/test/wasm/js/${2:-$1} o msg
  shift; [ $# -gt 0 ] && shift
  o=$work/runs/$n${1:+-ctl}
  msg=$(shim_own_run "$n" "$o" "$@") || { printf 'js/%s\tfail\t%s\n' "$n" "$msg"; return; }
  shim_own_judge "$n" "$wd" "$o"
}

# shim_own_judge NAME WANT-DIR OUTDIR: the row of NAME's run in OUTDIR judged against WANT-DIR's statement (also called by
# bin/lib/core/js-shim for the core's twin)
shim_own_judge() {
  local n=$1 wd=$2 o=$3 st want
  st=$(cat "$o/status")
  want=0; [ -f "$wd/want.status" ] && want=$(cat "$wd/want.status")
  if [ "$st" != "$want" ]; then
    printf 'js/%s\tfail\tstatus %s, stated %s: %s\n' "$n" "$st" "$want" "$(grep -m1 . "$o/err" | cut -c1-160 | tr '\t"\\' '  /')"; return
  fi
  if ! cmp -s "$o/out" "$wd/want.out"; then
    printf 'js/%s\tfail\tstandard output differs from want.out at line %s\n' "$n" \
      "$(cmp "$o/out" "$wd/want.out" 2>&1 | sed -n 's/.*line \([0-9]*\).*/\1/p')"; return
  fi
  if [ -f "$wd/want.err" ]; then
    [ "$(head -1 "$o/err")" = "$(head -1 "$wd/want.err")" ] || { printf 'js/%s\tfail\tstandard error'"'"'s first line differs from want.err\n' "$n"; return; }
  elif [ -s "$o/err" ]; then
    printf 'js/%s\tfail\tstandard error not empty: %s\n' "$n" "$(shim_clean "$o/err")"; return
  fi
  printf 'js/%s\tpass\t\n' "$n"
}

# shim_test [EXTRA...]: syscall/js's tests through wasm_exec_node.js (EXTRA: more of the driver's options), a row each and one
# for the binary
shim_test() {
  local exe o st
  exe=$(shim_build_test) || { printf 'js/syscall_js\tfail\t%s\n' "$exe"; return; }
  o=$work/runs/syscall_js; rm -rf "$o"
  shim_run "$o" node "$@" "$goroot/lib/wasm/wasm_exec_node.js" "$exe" -test.v -test.count=1
  shim_test_judge "$o"
}

# shim_test_judge OUTDIR: the rows of syscall/js's run in OUTDIR, a row a test and one for the binary (also called by
# bin/lib/core/js-shim for the core's twin)
shim_test_judge() {
  local o=$1 st
  st=$(cat "$o/status")
  awk '/^--- PASS: Test/ { printf "js/syscall_js/%s\tpass\t\n", $3 }
       /^--- SKIP: Test/ { printf "js/syscall_js/%s\tskip\tskipped by the test\n", $3 }
       /^--- FAIL: Test/ { printf "js/syscall_js/%s\tfail\tthe test failed\n", $3 }' "$o/out"
  if [ "$st" = 0 ] && [ "$(tail -1 "$o/out")" = PASS ]; then
    printf 'js/syscall_js\tpass\t\n'
  else
    printf 'js/syscall_js\tfail\tstatus %s, last line %s; %s\n' "$st" "$(tail -1 "$o/out" | cut -c1-80 | tr '\t"\\' '  /')" "$(shim_clean "$o/err")"
  fi
}

# shim_scene [INPUT [SHIFT [GLUE [EXTRA...]]]]: the demo's frames through arbace.js (GLUE: another copy of it, a control's),
# judged by test/wasm/frames.ae against wai's statements; a row (the judge's lines in the run's directory); with
# shim_scene_record set (--check --record's scene row) expected/digests.edn rewritten from a run that meets its statements
shim_scene() {
  local input=${1:-input.txt} shift=${2:-0} glue=${3:-$root/wasm/web/arbace.js} d=$root/test/wasm/js/scene exe o pg frames st
  [ $# -gt 3 ] && shift 3 || set --
  exe=$(shim_build_scene) || { printf 'js/scene\tfail\t%s\n' "$exe"; return; }
  o=$work/runs/scene-${input%.txt}-$shift-$(echo "$glue $*" | sha256sum | cut -c1-8); rm -rf "$o"; mkdir -p "$o"
  pg=$o/page; mkdir -p "$pg"
  ln -s "$root/wasm/web/index.html" "$pg/index.html"; ln -s "$glue" "$pg/arbace.js"; ln -s "$exe" "$pg/arbace.wasm"
  frames=$(sed -n 's/^{:frames \([0-9]*\).*/\1/p' "$d/expected/frames.edn")
  shim_run "$o" page --frames "$frames" --input "$d/$input" --record "$o/frames.edn" "$@" "$pg"
  shim_scene_judge "$o" "$shift"
}

# shim_scene_judge OUTDIR SHIFT: the scene's row of the run in OUTDIR, its frames judged by test/wasm/frames.ae against wai's
# statements shifted by SHIFT (also called by bin/lib/core/js-shim for the core's twin)
shim_scene_judge() {
  local o=$1 shift=$2 d=$root/test/wasm/js/scene st
  st=$(cat "$o/status")
  [ "$st" = 0 ] || { printf 'js/scene\tfail\tstatus %s: %s\n' "$st" "$(grep -m1 . "$o/err" | cut -c1-160 | tr '\t"\\' '  /')"; return; }
  cmp -s "$o/out" "$d/want.out" || { printf 'js/scene\tfail\tstandard output differs from want.out\n'; return; }
  if (cd "$root" && arbace_tool -e "(do (load-file \"$root/test/wasm/frames.ae\") nil)" \
       -e "(wasm.frames/main \"$o/frames.edn\" \"$d/expected/frames.edn\" \"$d/expected/digests.edn\" \"$shift\" \"${shim_scene_record:-}\")") > "$o/judge" 2>&1; then
    printf 'js/scene\tpass\t\n'
  else
    printf 'js/scene\tfail\t%s\n' "$(grep -m1 'frames: ' "$o/judge" | cut -c1-200 | tr '\t"\\' '  /')"
  fi
}

# shim_host OUTDIR: the program fs built for this host by the pinned Go and run in a directory of its own, no other variable set:
# the judge of the row js/fs, Node's fs being the host's system calls (its want.out: shim_record_fs)
shim_host() {
  local o=$1 st=0
  rm -rf "$o"; mkdir -p "$o/scratch"
  (cd "$root/test/wasm/js/fs" && env $(shim_go_env) GOOS= GOARCH= GO111MODULE=off "$goroot/bin/go" build -trimpath -o "$o/fs" main.go) > "$o/build.log" 2>&1 \
    || { echo "build failed" > "$o/out"; : > "$o/err"; echo 1 > "$o/status"; return; }
  (umask 022; cd "$o/scratch" && exec env -i "$o/fs" "$o/scratch") > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
}

# shim_record_fs: test/wasm/js/fs/want.out and want.status written from the host's run (by hand, bin/jsi shim --record-fs)
shim_record_fs() {
  local o=$shim_dir/record-fs goroot
  goroot=$(jscorp_goroot)
  shim_host "$o"
  [ "$(cat "$o/status")" = 7 ] && [ ! -s "$o/err" ] || { echo "jsi shim: --record-fs: the host's run failed ($o)" >&2; return 1; }
  cp "$o/out" "$root/test/wasm/js/fs/want.out"; cp "$o/status" "$root/test/wasm/js/fs/want.status"
  echo "jsi shim: test/wasm/js/fs/want.out recorded from the host's run ($(wc -l < "$o/out") lines)"
}

# shim_api: the page of WebAssembly's JavaScript API (test/js/web/wasm-api) through the shim's page mode, its lines judged against
# want.out, the pinned Chromium's own (shim_record_api); a row (JS7.3; js-shim-cure-1222)
# (EXTRA: more of the driver's options; shim_wrong as shim_own_run's, before the page's own module)
shim_api() {
  local d=$root/test/js/web/wasm-api o=$work/runs/wasm-api pg
  rm -rf "$o"; pg=$d
  if [ -n "${shim_wrong:-}" ]; then
    pg=$o/page; mkdir -p "$pg"; cp "$d/index.html" "$d/add.wasm" "$pg/"
    { printf '%s\n' "$shim_wrong"; cat "$d/api.js"; } > "$pg/api.js"
  fi
  shim_run "$o" page --entry api.js "$@" "$pg"
  shim_own_judge wasm-api "$d" "$o"
}

# shim_record_api: want.out written from the pinned Chromium headless shell's run of the page, served on the loopback
# (tools/js/serve.go): the oracle tier's, by hand (bin/jsi shim --record-api), never at check time
shim_record_api() {
  local d=$root/test/js/web/wasm-api w=$shim_dir/record-api goroot url st=0
  goroot=$(jscorp_goroot)
  . "$root/bin/lib/jsi/chromium-pin.bash"
  chromium_pin_env
  chromium_pin_have || { echo "jsi shim: --record-api: no Chromium at the pin ($(chromium_pin_why))" >&2; return 1; }
  rm -rf "$w"; mkdir -p "$w/home"
  (cd "$w" && env $(shim_go_env) GOOS= GOARCH= GO111MODULE=off "$goroot/bin/go" build -trimpath -o serve "$root/tools/js/serve.go") || return 1
  coproc SERVE { "$w/serve" "$d"; }
  read -r url <&"${SERVE[0]}"
  HOME=$w/home timeout 120 "$ARBACE_CHROMIUM" --headless --no-sandbox --disable-gpu --no-first-run --virtual-time-budget=10000 --dump-dom "$url/" \
    > "$w/dom.html" 2> "$w/chromium.err" || st=$?
  eval "exec ${SERVE[1]}>&-"; wait "$SERVE_PID" 2>/dev/null || true
  [ "$st" = 0 ] || { echo "jsi shim: --record-api: Chromium failed ($st: $w/chromium.err)" >&2; return 1; }
  sed -n '/<pre id="console">/,/<\/pre>/p' "$w/dom.html" | sed -e 's/.*<pre id="console">//' -e 's/<\/pre>.*//' \
    -e 's/&lt;/</g' -e 's/&gt;/>/g' -e 's/&amp;/\&/g' | sed '/^$/d' > "$w/out"
  [ "$(tail -1 "$w/out")" = completed ] || { echo "jsi shim: --record-api: the page did not complete ($w/dom.html)" >&2; return 1; }
  cp "$w/out" "$d/want.out"
  echo "jsi shim: test/js/web/wasm-api/want.out recorded from Chromium $(chromium_pin_version)'s run ($(wc -l < "$w/out") lines)"
}

# shim_control ID VERDICT-ROW: a controls.tsv line: a _control/ must fail, a _check/ pass
shim_control() {
  local id=$1 v=$2
  case $id in
    _check/*) case $v in *"	pass	"*) printf '%s\theld\tpasses, as it must\n' "$id" ;;
                *) printf '%s\tBROKEN\tmust pass: %s\n' "$id" "$(echo "$v" | tr '\t' ' ')" ;; esac ;;
    *) case $v in *"	fail	"*) printf '%s\theld\tfails as it must: %s\n' "$id" "$(echo "$v" | cut -f3 | cut -c1-120)" ;;
         *) printf '%s\tBROKEN\tmust fail: %s\n' "$id" "$(echo "$v" | tr '\t' ' ')" ;; esac ;;
  esac
}

shim_check() {
  local record=check work=$shim_dir/check n cid subj mode other v goroot only=
  goroot=$(jscorp_goroot)
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --essential) only=" $(awk '$1 ~ /^js\// { sub(/^js\//, "", $1); printf "%s ", $1 }' "$2")"; shift ;;
      --work) work=$(realpath -m "$2"); shift ;;
      *) shim_usage ;;
    esac
    shift
  done
  if [ -n "$only" ]; then
    # JS7.8: the essential list's js/NAME rows alone (test/js/essential-page.txt), with the controls whose subject is one of them
    [ "$record" = check ] || { echo "jsi shim: --essential does not record" >&2; return 2; }
    [ "$work" != "$shim_dir/check" ] || work=$shim_dir/essential
    [ -n "${only// /}" ] || { echo "jsi shim: the essential list names no js/ row" >&2; return 1; }
  fi
  shim_build
  jsi_work_clear "$work" || return 2; mkdir -p "$work/runs"
  : > "$work/rows.tsv"; : > "$work/controls.tsv"
  while read -r n _; do
    case $n in ''|'#'*|shim) continue ;; esac
    [ -z "$only" ] || [[ $only == *" $n "* ]] || continue
    case $n in
      syscall_js) shim_test >> "$work/rows.tsv" ;;
      scene) shim_scene_record=${record#check} shim_scene >> "$work/rows.tsv" ;;
      wasm-api) shim_api >> "$work/rows.tsv" ;;
      *) shim_own "$n" >> "$work/rows.tsv" ;;
    esac
  done < "$root/test/wasm/js-run.txt"
  # wai's controls' program lines (its static lines, shim-drop and ops-change, are the shim's static rows', not run here)
  while read -r cid subj mode other; do
    case $cid in ''|'#'*) continue ;; esac
    [ -z "$only" ] || [[ $only == *" $subj "* ]] || continue
    case $mode in
      vs) v=$(shim_own "$subj" "$other") ;;
      self) v=$(shim_own "$subj") ;;
      shift) v=$(shim_scene input.txt "$other") ;;
      input) v=$(shim_scene "$other") ;;
      scene-self) v=$(shim_scene) ;;
      shim-drop|ops-change) continue ;;
      *) printf '%s\tBROKEN\tunknown mode %s\n' "$cid" "$mode" >> "$work/controls.tsv"; continue ;;
    esac
    shim_control "$cid" "$v" >> "$work/controls.tsv"
  done < "$root/test/wasm/controls-js.txt"
  controls_listed "jsi shim" "$root/test/wasm/controls-js.txt" || return 1
  # the shim's own: glue-drop NAME (arbace.js without the import NAME), stale-buffer (a memory's buffer not made again at a
  # grow), keep-glue-lines (the glue's own lines left in the scene's recording), wrong JAVASCRIPT (a member made wrong before the
  # row's own code runs), host (the judge of js/fs run again)
  while read -r cid subj mode other; do
    case $cid in ''|'#'*) continue ;; esac
    [ -z "$only" ] || [[ $only == *" $subj "* ]] || continue
    case $mode:$subj in
      glue-drop:scene)
        sed "s#\"$other\": #\"$other-dropped\": #" "$root/wasm/web/arbace.js" > "$work/arbace-drop.js"
        v=$(shim_scene input.txt 0 "$work/arbace-drop.js") ;;
      stale-buffer:scene) v=$(shim_scene input.txt 0 "$root/wasm/web/arbace.js" --stale-buffer) ;;
      keep-glue-lines:scene) v=$(shim_scene input.txt 0 "$root/wasm/web/arbace.js" --keep-glue-lines) ;;
      stale-buffer:syscall_js) v=$(work=$work/stale shim_test --stale-buffer | tail -1) ;;
      stale-buffer:*) v=$(shim_own "$subj" "$subj" --stale-buffer) ;;
      wrong:wasm-api) v=$(work=$work/wrong; shim_wrong=$other shim_api) ;;
      wrong:*) v=$(work=$work/wrong; shim_wrong=$other shim_own "$subj") ;;
      host:fs) shim_host "$work/runs/fs-host"; v=$(shim_own_judge fs "$root/test/wasm/js/fs" "$work/runs/fs-host") ;;
      *) printf '%s\tBROKEN\tunknown mode %s for %s\n' "$cid" "$mode" "$subj" >> "$work/controls.tsv"; continue ;;
    esac
    shim_control "$cid" "$v" >> "$work/controls.tsv"
  done < "$root/test/js/controls-shim.txt"
  controls_listed "jsi shim" "$root/test/js/controls-shim.txt" || return 1
  if [ -n "$only" ]; then
    for n in $only; do
      grep -q "^js/$n	" "$work/rows.tsv" || { echo "jsi shim: the essential row js/$n is not a run of test/wasm/js-run.txt" >&2; return 1; }
    done
    record=essential
  fi
  cd "$root"
  arbace_tool -m arbace.js.shim check "$work" test/js/shim-results.edn test/js/divergences-shim.edn "$record"
}

shim_main() {
  case ${1:-} in
    --check) shift; shim_check "$@"; return ;;
    --record-api) shim_record_api; return ;;
    --record-fs) shim_record_fs; return ;;
    node|page) ;;
    *) shim_usage ;;
  esac
  shim_build
  (ulimit -v 4194304; exec "$(shim_exe)" "$@")
}
