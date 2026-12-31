# The browser side's checks of the WebAssembly crop (doc/wasm/WEB.md; WA12; WAS15 (a)), sourced by bin/wai: the shim
# wasm/web/arbace.js checked against Go's side alone, and the demo scene's build for bin/wasm build. Since JS7.4 (doc/js/SPEC.md
# §16.2, the user's JSS66 (c), 2026-12-12) wai has no JavaScript world: its js/wasm corpus's runs (syscall/js's tests, Go's own
# programs of test/wasm/js-run.txt, the scene's frames) are the JavaScript crop's, run through the browser's own glue on jsi's page
# world (bin/jsi shim --check, test/js/shim-results.edn); what stays here are the two static rows:
#   - js/shim/imports: arbace.js's gojs import names equal to the pinned Go's //go:wasmimport gojs directives (with
#     wasm_exec.js's debug) and to wasm_exec.js's;
#   - js/shim/gpu-ops: arbace.js's WebGPU bridge's argument counts (nargs) equal to the Go side's, wasm/demo/webgpu's operations
#     (each op's number from its constant, its count from the arguments its Commands method writes; doc/wasm/WEB.md §2).
# Rows [js/shim/ID RESULT REASON] against test/wasm/js-results.edn (judge.ae, kind js), classes test/wasm/divergences-js.edn, the
# negative controls of test/wasm/controls-js.txt's static lines (shim-drop, ops-change; its program lines are bin/jsi shim
# --check's). Expects bin/wai's root, main, goroot, judge.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

web_dir=$main/.tmp/wai-go/js
web_results=$root/test/wasm/js-results.edn
web_classes=$root/test/wasm/divergences-js.edn
web_controls=$root/test/wasm/controls-js.txt

# web_build_scene: the demo (wasm/demo: the module arbace, packages arbace/webgpu and arbace/scene; Go text until repr/go reads
# js/wasm, WAS46) built by TamaGo's go for js/wasm; cached by its files' and the toolchain's hash; echoes the module's path
web_build_scene() {
  local key out new
  key=$( (cd "$root" && find wasm/demo -type f | LC_ALL=C sort | xargs sha256sum; head -1 "$goroot/VERSION") | sha256sum | cut -c1-24)
  out=$web_dir/scene-$key.wasm
  if [ ! -f "$out" ]; then
    mkdir -p "$web_dir"
    # built under a name of its own (two builds at once shared OUT.tmp), the files of builds since killed removed first
    # (bin/lib/atomic-build.bash's ab_sweep)
    . "$root/bin/lib/atomic-build.bash" && ab_sweep "$out" || return 1; new=$out.new.$BASHPID
    (cd "$root/wasm/demo" && env GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOPROXY=off GOEXPERIMENT= CGO_ENABLED=0 GOOS=js \
       GOARCH=wasm GOCACHE="$main/.tmp/wai-go/gocache-js" GOMAXPROCS=${GOMAXPROCS:-4} GOMEMLIMIT=${JS_GO_GOMEMLIMIT:-1200MiB} \
       GO111MODULE=on GOWORK=off "$goroot/bin/go" build -trimpath -o "$new" ./scene/) \
      > "$web_dir/scene-build.log" 2>&1 || { rm -f "$new"; echo "build failed: $(head -1 "$web_dir/scene-build.log" | cut -c1-200)"; return 1; }
    mv -f "$new" "$out"
  fi
  echo "$out"
}

# the import names of a glue file (arbace.js, wasm_exec.js or a copy): the keys of its gojs object (the keys spelled as quoted
# strings with a function of the stack pointer: only the gojs object's, in both files)
web_import_names() { sed -n 's/^[[:space:]]*"\([^"]*\)": (.*/\1/p' "$1" | LC_ALL=C sort -u; }

# web_imports [SHIM]: a row: the three lists of gojs's import names equal (Go's directives, wasm_exec.js's, the shim's)
web_imports() {
  local shim=${1:-$root/wasm/web/arbace.js} t=$web_dir/shim n x
  mkdir -p "$t"
  { grep -rh -A1 '^//go:wasmimport gojs ' "$goroot/src" --include='*.go' | sed -n 's|^//go:wasmimport gojs ||p'; echo debug; } | LC_ALL=C sort -u > "$t/go.txt"
  web_import_names "$goroot/lib/wasm/wasm_exec.js" > "$t/wasm_exec.txt"
  web_import_names "$shim" > "$t/shim.txt"
  n=$(wc -l < "$t/go.txt")
  if [ "$n" -lt 20 ]; then printf 'js/shim/imports\tfail\tonly %s names read from Go\n' "$n"; return; fi
  for x in wasm_exec shim; do
    cmp -s "$t/go.txt" "$t/$x.txt" || { printf 'js/shim/imports\tfail\t%s names differ from Go'"'"'s: %s\n' "$x" "$(diff "$t/go.txt" "$t/$x.txt" | grep '^[<>]' | head -3 | tr '\n' ' ')"; return; }
  done
  printf 'js/shim/imports\tpass\t\n'
}

# web_go_nargs: the Go side's table, wasm/demo/webgpu/webgpu.go: each `opNAME = N` constant and the call `c.op(opNAME, ...)` that
# writes it, its count the call's arguments after the op (the nested calls' own arguments taken out first); index 0 is 0, as in
# arbace.js; printed as the counts by number, comma-separated (empty when an op has no call or two calls disagree)
web_go_nargs() {
  awk '
    /^[[:space:]]*op[A-Za-z]+[[:space:]]*=[[:space:]]*[0-9]+[[:space:]]*$/ { num[$1] = $3 + 0; if ($3 + 0 > max) max = $3 + 0 }
    match($0, /c\.op\(op[A-Za-z]+[^\n]*\)/) {
      s = substr($0, RSTART + 5); sub(/\)[[:space:]]*}?[[:space:]]*$/, "", s)
      while (gsub(/\([^()]*\)/, "", s)) {}
      name = s; sub(/,.*/, "", name); gsub(/[[:space:]]/, "", name)
      k = gsub(/,/, ",", s)
      if ((name in cnt) && cnt[name] != k) bad = 1
      cnt[name] = k
    }
    END {
      if (bad || max == 0) exit
      out = "0"
      for (i = 1; i <= max; i++) {
        f = ""
        for (c in num) if (num[c] == i) f = c
        if (f == "" || !(f in cnt)) exit
        out = out "," cnt[f]
      }
      print out
    }' "$root/wasm/demo/webgpu/webgpu.go"
}

# web_gpu_ops [SHIM]: a row: the bridge's operation table, arbace.js's nargs against the Go side's
web_gpu_ops() {
  local shim=${1:-$root/wasm/web/arbace.js} a b
  a=$(sed -n 's/^const nargs = \[\(.*\)\];$/\1/p' "$shim" | tr -d ' ')
  b=$(web_go_nargs)
  if [ -z "$a" ] || [ -z "$b" ] || [ "$a" != "$b" ]; then printf 'js/shim/gpu-ops\tfail\tarbace.js'"'"'s nargs %s, the Go side'"'"'s %s\n' "$a" "$b"; return; fi
  printf 'js/shim/gpu-ops\tpass\t\n'
}

# web_check [RECORD]: the two static rows, their controls, the judgment
web_check() {
  local record=${1:-} work=$web_dir/check fails=0 cid subj mode other v
  rm -rf "$work"; mkdir -p "$work"
  { web_imports; web_gpu_ops; } > "$work/rows.tsv"
  awk -F'\t' '{ r = ($2 == "pass") ? ":pass" : ($2 == "skip" ? ":skip" : ":fail"); gsub(/"/, "'"'"'", $3); printf "[\"%s\" %s \"%s\"]\n", $1, r, $3 }' \
    "$work/rows.tsv" > "$work/rows.edn"
  grep -v '	pass	' "$work/rows.tsv" | sed 's/^/wai shim-check: /' || true
  # the static lines of the controls (GTS81 (a)): each must fail; the program lines (vs, self, shift, input, scene-self) are
  # bin/jsi shim --check's, run through the browser's glue on jsi's page world
  while read -r cid subj mode other; do
    case $cid in ''|'#'*) continue ;; esac
    case $mode in
      shim-drop)
        sed "\#\"$other\": #d" "$root/wasm/web/arbace.js" > "$work/arbace-drop.js"; v=$(web_imports "$work/arbace-drop.js") ;;
      ops-change)
        sed 's/^const nargs = \[0, 1, 7,/const nargs = [0, 1, 6,/' "$root/wasm/web/arbace.js" > "$work/arbace-ops.js"; v=$(web_gpu_ops "$work/arbace-ops.js") ;;
      vs|self|shift|input|scene-self) continue ;;
      *) echo "FAIL: control $cid: unknown mode $mode"; fails=$((fails + 1)); continue ;;
    esac
    case $cid in
      _check/*) case $v in *"	pass	"*) echo "check $cid: passes, as it must" ;; *) echo "FAIL: check $cid: $v"; fails=$((fails + 1)) ;; esac ;;
      *) case $v in *"	fail	"*) echo "control $cid: fails as it must" ;; *) echo "FAIL: control $cid: $v"; fails=$((fails + 1)) ;; esac ;;
    esac
  done < "$web_controls"
  controls_listed "wai shim-check" "$web_controls" || fails=$((fails + 1))
  judge "$web_results" "$work/rows.edn" "$web_classes" "$record" "js" js || fails=$((fails + 1))
  [ $fails = 0 ]
}
