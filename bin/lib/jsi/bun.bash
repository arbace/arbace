# bin/jsi bun (doc/js/SPEC.md §17.2's JS10.1, queue 663): JavaScript and TypeScript run as Bun runs them, on jsi's Bun host
# (go/arbace/js/bun: Bun's resolution, CommonJS and ES modules, TypeScript stripped as it loads, JSON, TOML and text
# imports, the builtins' registry, files only through mounts) by the Bun driver (go/arbace/jsi/bun): a build of its own,
# keyed by its forms and js's, so that jsi's own build (bin/jsi build) never compiles the Bun host; and the check of the Bun
# samples. Sourced by bin/jsi with its root and the verb's arguments; corpora.bash and tools.bash sourced first.
#
#   bun build                        the driver built when its key changed (bun_build), its path printed (the gate's
#                                    jsi-bun-build: the checks that run the driver find it built, 2026-12-17)
#   bun run [--mount GUEST=HOST[:ro]|GUEST=:tmp]... [--cwd GUEST] [--conditions NAME]... [--layer DIR] FILE [ARG...]
#                                    one run of the driver (its usage: go/arbace/jsi/bun's header); without --mount FILE's
#                                    directory is mounted at /app
#   bun test [--mount GUEST=HOST[:ro]|GUEST=:tmp]... [--cwd GUEST] [--conditions NAME]... [--layer DIR] [--report FILE] [--timeout MS] [--limits shared] FILE...
#                                    the test files run by bun:test (JS10.2, js/bun/test.ts), a report line a test (PATH >
#                                    describe > name, pass|fail|skip|todo, the reason); without --mount the working directory
#                                    is mounted at /app; --limits shared: tests that run at once share what they compute, one that
#                                    passes only so reported past Bun's limit (SPEC, "a test's limit among others")
#   bun --check [--record] [--work DIR]
#                                    the Bun samples: test/js/bun-apps/NAME (rows app/NAME) and jsi's own Bun cases
#                                    test/js/own/bun-NAME (rows own/bun-NAME), each run from its directory with its args file
#                                    and judged by its own statement (want.out byte for byte, want.status, default 0, want.err's
#                                    first line, else an empty standard error); the controls test/js/controls-bun.txt's; against
#                                    test/js/bun-results.edn, classes test/js/divergences-bun.edn (arbace.js.bun)
#                                    and bun:test's own suite test/js/bun-apps/tests (JS10.2; rows test/PATH > describe > name,
#                                    each test against its line in want.report; its controls the file's tab-separated lines);
#                                    JS10.7: also the serve samples test/js/bun-serve/NAME (rows serve/NAME), and the control
#                                    mode fault NAME (the sample run with the driver's --fault NAME, its deliberate faults)
#                                    JS10.4: also Node's modules' samples, test/js/bun-node/NAME (rows node/NAME), and the
#                                    controls' modes replace FILE FROM TO (a copy of the sample) and layer-replace FILE FROM TO
#                                    (a copy of js/bun, the Node layer, run by --layer); %20 a space in FROM and TO
#                                    (JS10.6: the WHATWG classes' samples test/js/whatwg/NAME too, rows web/NAME)
#                                    JS10.9: also the child bun's samples, test/js/bun-spawn/NAME (rows spawn/NAME), and the
#                                    control mode statement FILE FROM TO (the sample as it is, judged against a copy of its
#                                    statement whose FILE has FROM replaced by TO)
#                                    JS10.5: also Bun's files, streams, Glob, hashers and utilities' samples, test/js/bun-io/NAME
#                                    (rows io/NAME)
#                                    JS10.10: the control mode classed (the subject's row judged with a class naming it added:
#                                    nothing passing is classed, must fail)
#   bun --check --essential [--work DIR]
#                                    JS10.10: test/js/essential-bun.txt's rows alone (an ID a line; test/* the bun:test suite's
#                                    rows) with the controls whose subject is one of them, each row held to its record's row;
#                                    records nothing (work default .tmp/jsi/bun/essential)
#   bun --check --only LIST [--work DIR]
#                                    as --essential, LIST's rows alone (an ID a line, as essential-bun.txt's) with the controls
#                                    whose subject is one of them, each held to its record's row (work default .tmp/jsi/bun/only)
#   bun --go-test                    the HTTP engine's own Go tests (go/arbace/js/bun/http, JS10.7), the package printed alone
#
#   Every case's driver starts with SIGHUP and SIGINT ignored (bun_sig_ignored), as the gate's steps start theirs: each runs as
#   a background job of a non-interactive shell (SIGINT, SIGQUIT ignored), the clean run under nohup (SIGHUP too); so a run by
#   hand sees the gate's dispositions, and spawn/caps' killSignal rows prove that a child resets them as Bun's does (spawn.go's
#   ResetChildSignals, doc/js/SPEC.md §17.4) in every run
#
# The work (default .tmp/jsi/bun/check): runs/ID (out, err, status), rows.tsv, controls.tsv, results.edn. The build:
# .tmp/jsi/bun/{print,print-root,bun,key}. Memory: the print about 1 GB, go build about 1 GB, one at a time; a run under
# ulimit -v 4 GiB.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

bun_dir=$root/.tmp/jsi/bun

bun_exe() { echo "${JSI_BUN_EXE:-$bun_dir/bun}"; }

bun_usage() { sed -n '7,45p' "$root/bin/lib/jsi/bun.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# bun_key: the SHA-256 of the driver's forms, js's (the Bun host among them, and since JS11.4i the page world's WebAssembly API
# with wai, arbace/wai, which it links) and Go's VERSION; and js/bun, the TypeScript the driver embeds: bun:test's (JS10.2)
# and the Node layer's (JS10.4)
bun_key() {
  local goroot; goroot=$(jscorp_goroot)
  { (cd "$root" && find go/arbace/js.ae go/arbace/js go/arbace/jsi/bun.ae go/arbace/jsi/bun js/bun go/arbace/wai.ae go/arbace/wai bin/lib/jsi/go-overlay go/arbace/libm.ae go/arbace/libm \
       -type f | LC_ALL=C sort | xargs sha256sum)
    (cd "$root" && find $bun_sqlite_links -type f | LC_ALL=C sort | xargs sha256sum)
    (cd "$root" && find $bun_tls_links -type f | LC_ALL=C sort | xargs sha256sum)
    (. "$root/bin/lib/repr-go-host.bash" && repr_go_printer_key); head -1 "$goroot/VERSION"; } | sha256sum | cut -c1-64
}

# bun_go_overlay: the -overlay option of the Bun driver's go builds (the driver, its AOT programs, a Bun program's): bin/lib/jsi
# go-overlay's files over TamaGo's GOROOT/src (JSS93 (a), the user, 2026-12-13: crypto/tls's ClientHello offering the signature
# algorithms node:tls's sigalgs names, a one-file patch of go1.27.1's handshake_client.go; JSS100 (a), the user, 2026-12-13:
# crypto/x509's parser.go loading an IPv4-mapped IPv6 or malformed iPAddress SAN as BoringSSL does, and handshake_client.go's
# SNI sent for a zoned host whose zone id is not Node's; queue 695's DECISION 695-5 (a), not ruled: crypto/rsa's fips.go
# giving SignPSS an empty salt, WebCrypto's and node:crypto's saltLength 0, fips140/rsa's constant-time signature), each file
# applied only over the
# GOROOT file its .base.sha256 names (else a refusal); the JSON in .tmp/jsi/bun/overlay.json. No other build takes it (never
# overlay/go, never anything in gate_key: bin/lib/jsi is among arbace_crop_paths' libraries)
bun_go_overlay() {
  local goroot ov=$root/bin/lib/jsi/go-overlay f rel want have json=$bun_dir/overlay.json first=1
  goroot=$(jscorp_goroot) || return 1
  mkdir -p "$bun_dir"
  { printf '{"Replace":{'
    while IFS= read -r f; do
      rel=${f#"$ov/"}
      want=$(cat "$f.base.sha256" 2>/dev/null) have=$(sha256sum "$goroot/src/$rel" 2>/dev/null | cut -c1-64)
      [ -n "$want" ] && [ "$want" = "$have" ] || { echo "jsi bun: the go overlay's $rel is a patch of another GOROOT/src/$rel (want $want, have $have)" >&2; return 1; }
      [ $first = 1 ] || printf ','
      first=0
      printf '"%s":"%s"' "$goroot/src/$rel" "$f"
    done < <(cd "$ov" && find . -name '*.go' | LC_ALL=C sort | sed "s|^\\.|$ov|")
    printf '}}\n'; } > "$json.new.$$" || return 1
  mv -f "$json.new.$$" "$json"   # (queue 723: a file of its own, two callers at once wrote one json.new)
  echo "-overlay=$json"
}

# bun_sqlite_links (JS10.8): what bun:sqlite's glue (go/arbace/js/bun/sqlite) links beside js's: ci's back end, crt and
# arbace/clib with SQLite's node program (arbace/clib/sqlite, shared with pyi), paths under the root (node:zlib's brotli and zstd,
# JS11.4 round 2 and 3, are compiled packages under go/arbace/js/bun: brotli/aot and zstdc/aot); in the driver's key
# and print, never in jsi's own
bun_sqlite_links="go/arbace/ci.ae go/arbace/ci go/arbace/crt.ae go/arbace/crt go/arbace/clib.ae go/arbace/clib/clib.ae
  go/arbace/clib/clib_test.ae go/arbace/clib/sqlite.ae go/arbace/clib/sqlite"

# bun_tls_links (JS10.11): node:tls's rootCertificates, Mozilla's roots as Go's x509roots bundle carries them (x509roots/,
# arbace/x509roots/fallback/bundle), paths under the root; in the driver's key and print, never in jsi's own
bun_tls_links="x509roots/go/arbace/x509roots/fallback/bundle.ae x509roots/go/arbace/x509roots/fallback/bundle"

# bun_build: the driver built when its key changed ($JSI_BUN_EXE: that executable instead); prints nothing
# one build at a time under .tmp/jsi/bun/bun.lock, the key read again once the lock is ours (queue 723: two unlocked builds, each
# beginning with rm -rf .tmp/jsi/bun/print, failed each other's, as rv64i's in GG5's fourth clean run; js-full's jsi-bun and
# js-bun's chain both build it)
bun_current() { [ -x "$bun_dir/bun" ] && [ -d "$bun_dir/print/mod" ] && [ "$(cat "$bun_dir/key" 2>/dev/null)" = "$1" ]; }
bun_build() {
  [ -z "${JSI_BUN_EXE:-}" ] || return 0
  local key; key=$(bun_key)
  bun_current "$key" && return 0
  mkdir -p "$bun_dir"
  ( flock 9
    bun_current "$key" && exit 0
    rm -f "$bun_dir/key"
    bun_build_locked && echo "$key" > "$bun_dir/key" ) 9> "$bun_dir/bun.lock"
}
bun_build_locked() {
  local goroot out=$bun_dir/print src=$bun_dir/print-root exe=$bun_dir/bun ovl
  goroot=$(jscorp_goroot)
  rm -rf "$out" "$src"; mkdir -p "$src/go/arbace/jsi"
  ln -s "$root/go/arbace/js.ae" "$root/go/arbace/wai.ae" "$root/go/arbace/wai" "$src/go/arbace/"
  ln -s "$root/go/arbace/libm.ae" "$root/go/arbace/libm" "$src/go/arbace/" # queue 675: arbace/js/jsmath's pow
  cp -rs "$root/go/arbace/js" "$src/go/arbace/"
  ln -s "$root/go/arbace/jsi/bun.ae" "$root/go/arbace/jsi/bun" "$src/go/arbace/jsi/"
  # bun:test (JS10.2): js/bun/test.ts embedded as the Bun host's lib/test.ts (its digest in go/arbace/js/bun.ae's :embed-files)
  mkdir -p "$src/go/arbace/js/bun/lib"; ln -s "$root/js/bun/test.ts" "$src/go/arbace/js/bun/lib/test.ts"
  local f; mkdir -p "$src/go/arbace/clib"
  for f in $bun_sqlite_links; do ln -s "$root/$f" "$src/$(dirname "$f")/"; done
  mkdir -p "$src/go/arbace/x509roots/fallback"
  for f in $bun_tls_links; do ln -s "$root/$f" "$src/go/arbace/x509roots/fallback/"; done
  ovl=$(bun_go_overlay) || return 1
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-1500MiB} "$root/bin/build-go" --print-only --module arbace --work "$out" "$src" >&2 || return 1
  # the Node layer (JS10.4): js/bun embedded as the package arbace/js/bunts, made here (not forms: go:embed's files)
  mkdir -p "$out/mod/js/bunts" && cp -r "$root/js/bun" "$out/mod/js/bunts/src" || return 1
  printf '%s\n' "// Package bunts is the Node layer's TypeScript (js/bun), embedded: made by bin/lib/jsi/bun.bash." "package bunts" "" \
    "import (" "  \"embed\"" "  \"io/fs\"" ")" "" "//go:embed src" "var src embed.FS" "" \
    "// Sources is js/bun's tree." "func Sources() fs.FS { s, _ := fs.Sub(src, \"src\"); return s }" > "$out/mod/js/bunts/bunts.go"
  (cd "$out/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_BUN_GOCACHE:-${GOCACHE:-$bun_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath "$ovl" -o "$exe.new" ./jsi/bun/) &&
  mv -f "$exe.new" "$exe"
}

# bun_gotest: the HTTP engine's own Go tests (go/arbace/js/bun/http's _test files, JS10.7), the package printed alone with them
bun_gotest() {
  local goroot w=$bun_dir/gotest
  goroot=$(jscorp_goroot)
  rm -rf "$w"; mkdir -p "$w/src/go/arbace/js/bun"
  ln -s "$root/go/arbace/js/bun/http.ae" "$root/go/arbace/js/bun/http" "$w/src/go/arbace/js/bun/"
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-1500MiB} "$root/bin/build-go" --print-only --tests --module arbace \
    --work "$w/print" "$w/src" >&2
  (cd "$w/print/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off \
     CGO_ENABLED=0 GOCACHE="${JSI_BUN_GOCACHE:-${GOCACHE:-$bun_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" test -count=1 -p 2 -v ./js/bun/http/)
}

# bun_sig_ignored (in a case's subshell, before its exec): SIGHUP and SIGINT ignored, the dispositions the gate's background
# steps give their processes (an ignored disposition survives exec and timeout(1); a child the driver starts inherits it unless
# the driver resets it: spawn.go's ResetChildSignals, the control _control/spawn-child-signals-kept)
bun_sig_ignored() { trap '' HUP INT; }

bun_clean() { grep -m1 . "$1" | cut -c1-160 | tr '\t"\\' '  /'; }

# bun_row ID DIR [WANT-DIR [EXTRA...]]: DIR's sample run from DIR with its args (EXTRA: more of the driver's options, before
# them), judged against WANT-DIR's statement (default DIR's; another's for a control); a rows.tsv line
bun_row() {
  local id=$1 d=$2 wd=${3:-$2} o st want
  bun_listed "$id" || return 0
  shift 2; [ $# -gt 0 ] && shift
  o=$work/runs/$(echo "$id" | tr '/' '_'); rm -rf "$o"; mkdir -p "$o"
  [ -f "$d/args" ] || { printf '%s\tfail\tno args file\n' "$id"; return; }
  st=0
  (bun_sig_ignored; cd "$d" && ulimit -v 4194304 && exec timeout "${JSI_BUN_TIMEOUT:-300}" "$(bun_exe)" run "$@" $(cat args)) \
    > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
  want=0; [ -f "$wd/want.status" ] && want=$(cat "$wd/want.status")
  if [ "$st" != "$want" ]; then
    printf '%s\tfail\tstatus %s, stated %s: %s\n' "$id" "$st" "$want" "$(bun_clean "$o/err")"; return
  fi
  if ! cmp -s "$o/out" "$wd/want.out"; then
    printf '%s\tfail\tstandard output differs from want.out at line %s\n' "$id" \
      "$(cmp "$o/out" "$wd/want.out" 2>&1 | sed -n 's/.*line \([0-9]*\).*/\1/p')"; return
  fi
  if [ -f "$wd/want.err" ]; then
    [ "$(head -1 "$o/err")" = "$(head -1 "$wd/want.err")" ] || { printf '%s\tfail\tstandard error'"'"'s first line differs from want.err: %s\n' "$id" "$(bun_clean "$o/err")"; return; }
  elif [ -s "$o/err" ]; then
    printf '%s\tfail\tstandard error not empty: %s\n' "$id" "$(bun_clean "$o/err")"; return
  fi
  printf '%s\tpass\t\n' "$id"
}

# bun_sqlite_row ID DIR (JS10.8): a bun:sqlite sample (test/js/bun-sqlite/NAME, rows sqlite/NAME) run by bun_row from a copy
# whose args have @scratch, a fresh empty directory of the run's (its writable mount), put in; judged by DIR's statement
bun_sqlite_row() {
  local id=$1 d=$2 cp sc
  bun_listed "$id" || return 0
  cp=$work/copies/$(echo "$id" | tr / _); sc=$work/scratch/$(echo "$id" | tr / _)
  rm -rf "$cp" "$sc"; mkdir -p "$(dirname "$cp")" "$sc"; cp -r "$d" "$cp"
  sed -i "s|@scratch|$sc|g" "$cp/args"
  bun_row "$id" "$cp" "$d"
}

# bun_subject ID: a row's directory
# bun_tree is Bun's tree at the pin bun-v1.4.5 (a7733435cf40), read in place: $JSI_BUN_TREE, else the store's (JS10.3's harness sample)
bun_tree() { echo "${JSI_BUN_TREE:-$(jscorp_store)/bun/a7733435cf40429e3b35c36072769df2052b80f1}"; }
# BUN_TREE_AT: where the sandbox mounts Bun's tree, the runs' working directory: a path no test path holds, since Bun's
# harness (normalizeBunSnapshot) replaces the working directory in its output, and /bun is inside test/js/bun/... (C2's finding,
# 2026-12-13; Bun's CI runs from a checkout whose path no test path holds)
BUN_TREE_AT=/work/bun; export BUN_TREE_AT
bun_subject() {
  case $1 in
    app/*) echo "$root/test/js/bun-apps/${1#app/}" ;;
    own/*) echo "$root/test/js/own/${1#own/}" ;;
    sqlite/*) echo "$root/test/js/bun-sqlite/${1#sqlite/}" ;;
    serve/*) echo "$root/test/js/bun-serve/${1#serve/}" ;;
    proc/*) echo "$root/test/js/bun-proc/${1#proc/}" ;;
    node/*) echo "$root/test/js/bun-node/${1#node/}" ;;
    web/*) echo "$root/test/js/whatwg/${1#web/}" ;;
    spawn/*) echo "$root/test/js/bun-spawn/${1#spawn/}" ;;
    io/*) echo "$root/test/js/bun-io/${1#io/}" ;;
  esac
}

# bun_control ID VERDICT-ROW: a controls.tsv line: a _control/ must fail, a _check/ pass
bun_control() {
  local id=$1 v=$2
  case $id in
    _check/*) case $v in *"	pass	"*) printf '%s\theld\tpasses, as it must\n' "$id" ;;
                *) printf '%s\tBROKEN\tmust pass: %s\n' "$id" "$(echo "$v" | tr '\t' ' ')" ;; esac ;;
    *) case $v in *"	fail	"*) printf '%s\theld\tfails as it must: %s\n' "$id" "$(echo "$v" | cut -f3 | cut -c1-120)" ;;
         *) printf '%s\tBROKEN\tmust fail: %s\n' "$id" "$(echo "$v" | tr '\t' ' ')" ;; esac ;;
  esac
}

# bun:test's own suite (JS10.2): test/js/bun-apps/tests, its *.test.ts run by `bun test` in one run from their directory (mounted
# at /app), the report against want.report's statement (a line a test, as the report gives it: PATH > describe > name, the
# verdict, the reason; a failing test stated with its reason): rows test/PATH > describe > name, each test's verdict a row of its
# own, a reported test not stated and a stated one not reported failing

# bun_tests_run DIR OUT [OPTION...]: DIR's test files run (with more of the driver's options), OUT/{report,out,err,status}
bun_tests_run() {
  local d=$1 o=$2 st=0
  shift 2
  rm -rf "$o"; mkdir -p "$o"
  (bun_sig_ignored; cd "$d" && ulimit -v 4194304 && exec timeout "${JSI_BUN_TIMEOUT:-300}" "$(bun_exe)" test --limits shared --report "$o/report" \
     "$@" $(ls *.test.ts | LC_ALL=C sort)) > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
  [ -f "$o/report" ] || : > "$o/report"
}

# bun_tests_rows REPORT WANT [ID OTHER]: rows.tsv lines, each reported test against its statement (with ID and OTHER: the
# row ID alone, judged against OTHER's statement)
bun_tests_rows() {
  awk -F'\t' -v only="${3:-}" -v other="${4:-}" '
    function cut(s) { sub(/\t/, ": ", s); return length(s) > 300 ? substr(s, 1, 300) "..." : s }
    # a test past the limit of Bun'"'"'s accounting (limitshare.test.ts) is stated without the two times it took
    NR == FNR { if ($3 ~ /^past Bun.s limit: /) { sub(/ passed in [0-9]+ ms/, " passed in N ms", $3); sub(/ ms, [0-9]+ ms its own/, " ms, N ms its own", $3) }
      got[$1] = $2 "\t" $3; order[++n] = $1; next }
    { want[$1] = $2 "\t" $3; if (!($1 in stated)) { stated[$1] = 1; worder[++m] = $1 } }
    END {
      if (only != "") {
        if (!(other in want)) { printf "test/%s\tfail\tno statement %s\n", only, other; exit }
        if (!(only in got)) { printf "test/%s\tfail\tnot reported\n", only; exit }
        if (got[only] == want[other]) printf "test/%s\tpass\t\n", only
        else printf "test/%s\tfail\treported %s, stated %s\n", only, cut(got[only]), cut(want[other])
        exit
      }
      for (i = 1; i <= m; i++) {
        id = worder[i]
        if (!(id in got)) printf "test/%s\tfail\tnot reported\n", id
        else if (got[id] == want[id]) printf "test/%s\tpass\t\n", id
        else printf "test/%s\tfail\treported %s, stated %s\n", id, cut(got[id]), cut(want[id])
      }
      for (i = 1; i <= n; i++) if (!(order[i] in stated)) printf "test/%s\tfail\treported, not stated in want.report\n", order[i]
    }' "$1" "$2"
}

# bun_tests_control ID MODE ARG...: a controls.tsv line for a control of the suite: replace-text FILE OLD NEW ROW (a copy of the
# suite whose FILE has its first OLD replaced by NEW, ROW's verdict judged against its statement), fault NAME ROW (the suite run
# with the driver's --fault NAME), other-report ROW OTHER (ROW's report judged against OTHER's statement), self ROW
bun_tests_control() {
  local cid=$1 mode=$2 sd=$root/test/js/bun-apps/tests cp o v
  o=$work/runs/$(echo "$cid" | tr '/ >' '___')
  case $mode in
    replace-text)
      cp=$work/copies/$(echo "$cid" | tr '/' '_'); rm -rf "$cp"; mkdir -p "$(dirname "$cp")"; cp -r "$sd" "$cp"
      [ -f "$cp/$3" ] || { printf '%s\tBROKEN\tno file %s in the suite\n' "$cid" "$3"; return; }
      OLD=$4 NEW=$5 perl -0pi -e 's/\Q$ENV{OLD}\E/$ENV{NEW}/ or die "no text\n"' "$cp/$3" \
        || { printf '%s\tBROKEN\tthe text %s not found in %s\n' "$cid" "$4" "$3"; return; }
      bun_tests_run "$cp" "$o"; v=$(bun_tests_rows "$o/report" "$sd/want.report" "$6" "$6") ;;
    fault) bun_tests_run "$sd" "$o" --fault "$3"; v=$(bun_tests_rows "$o/report" "$sd/want.report" "$4" "$4") ;;
    other-report) v=$(bun_tests_rows "$work/runs/tests/report" "$sd/want.report" "$3" "$4") ;;
    self) v=$(bun_tests_rows "$work/runs/tests/report" "$sd/want.report" "$3" "$3") ;;
    *) printf '%s\tBROKEN\tunknown mode %s\n' "$cid" "$mode"; return ;;
  esac
  bun_control "$cid" "$v"
}

# JS10.10: the essential subset (test/js/essential-bun.txt, bin/jsi bun --check --essential). bun_only is the list's file when
# essential, else empty. bun_listed ID: every ID when not essential, a control's (_control/, _check/) always, else the list's IDs
# and prefixes (a line ending in *)
bun_only=
bun_listed() {
  [ -n "$bun_only" ] || return 0
  case $1 in _control/*|_check/*) return 0 ;; esac
  awk -v id="$1" '/^#/ || NF == 0 { next } $1 == id || ($1 ~ /\*$/ && index(id, substr($1, 1, length($1) - 1)) == 1) { f = 1 } END { exit !f }' "$bun_only"
}

# bun_essential_controls LIST CONTROLS: CONTROLS' lines whose subject LIST names (bun:test's tab-separated lines when LIST names
# a test/ row)
bun_essential_controls() {
  local cid subj rest l
  while IFS= read -r l; do
    case $l in ''|'#'*) continue ;; esac
    case $l in _control/test-*|_check/test-*) if grep -q '^test/' "$1"; then printf '%s\n' "$l"; fi; continue ;; esac
    read -r cid subj rest <<< "$l"
    if bun_listed "$subj"; then printf '%s\n' "$l"; fi
  done < "$2"
}

bun_check() {
  local record=check work=$bun_dir/check d n cid subj mode a b c sd cp v
  local essential= only= controls=$root/test/js/controls-bun.txt
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --essential) essential=1 ;;
      --only) [ -f "${2:-}" ] || bun_usage; only=$(realpath "$2"); shift ;;
      --work) work=$(realpath -m "$2"); shift ;;
      *) bun_usage ;;
    esac
    shift
  done
  if [ -n "$essential" ] && [ -n "$only" ]; then echo "jsi bun: --essential or --only, not both" >&2; return 2; fi
  if [ -n "$only" ]; then
    [ "$record" = check ] || { echo "jsi bun: --only does not record" >&2; return 2; }
    [ "$work" != "$bun_dir/check" ] || work=$bun_dir/only
  fi
  if [ -n "$essential" ]; then
    [ "$record" = check ] || { echo "jsi bun: --essential does not record" >&2; return 2; }
    [ "$work" != "$bun_dir/check" ] || work=$bun_dir/essential
  fi
  bun_build
  jsi_work_clear "$work" || return 2; mkdir -p "$work/runs"
  if [ -n "$essential" ] || [ -n "$only" ]; then
    bun_only=${only:-$root/test/js/essential-bun.txt}
    record=essential
    bun_essential_controls "$bun_only" "$controls" > "$work/controls.txt"; controls=$work/controls.txt
  fi
  : > "$work/rows.tsv"; : > "$work/controls.tsv"
  for d in "$root"/test/js/bun-apps/*/; do
    n=$(basename "$d"); [ "$n" = tests ] && continue; bun_row "app/$n" "${d%/}" >> "$work/rows.tsv"
  done
  for d in "$root"/test/js/own/bun-*/; do
    n=$(basename "$d"); bun_row "own/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # bun:test's own suite (JS10.2)
  if [ -z "$bun_only" ] || grep -q '^test/' "$bun_only"; then
  bun_tests_run "$root/test/js/bun-apps/tests" "$work/runs/tests"
  bun_tests_rows "$work/runs/tests/report" "$root/test/js/bun-apps/tests/want.report" >> "$work/rows.tsv"
  fi
  for d in "$root"/test/js/bun-sqlite/*/; do
    n=$(basename "$d"); bun_sqlite_row "sqlite/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # the serve samples (JS10.7)
  for d in "$root"/test/js/bun-serve/*/; do
    n=$(basename "$d"); bun_row "serve/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # JS10.3's process and Bun samples, rows proc/NAME; a sample with a bun-tree file has Bun's pinned tree mounted read-only at $BUN_TREE_AT
  for d in "$root"/test/js/bun-proc/*/; do
    n=$(basename "$d"); bun_row "proc/$n" "${d%/}" "${d%/}" $([ -f "$d/bun-tree" ] && echo --mount "$BUN_TREE_AT=$(bun_tree):ro") >> "$work/rows.tsv"
  done
  # JS10.4's Node module samples, rows node/NAME
  for d in "$root"/test/js/bun-node/*/; do
    n=$(basename "$d"); bun_row "node/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # the WHATWG classes' samples (JS10.6): test/js/whatwg/NAME, rows web/NAME
  for d in "$root"/test/js/whatwg/*/; do
    n=$(basename "$d"); bun_row "web/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # the child bun's samples (JS10.9): test/js/bun-spawn/NAME, rows spawn/NAME
  for d in "$root"/test/js/bun-spawn/*/; do
    n=$(basename "$d"); bun_row "spawn/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # Bun's files, streams, Glob, hashers and utilities (JS10.5): test/js/bun-io/NAME, rows io/NAME
  for d in "$root"/test/js/bun-io/*/; do
    n=$(basename "$d"); bun_row "io/$n" "${d%/}" >> "$work/rows.tsv"
  done
  # the controls (each run under its own ID, judged by the rows' judge against its subject's statement): swap-condition FILE A
  # B (a copy of the sample whose FILE, a package.json, has the targets of its first conditions A and B swapped: the other
  # file loads), mount-parent (the sample with its own directory mounted at / beside its mounts: what the sandbox refuses is
  # reachable), self (the sample as it is), fault NAME (the sample run with the driver's --fault NAME:
  # the WHATWG classes' deliberate faults, JS10.6, and the network's, JS10.7)
  while read -r cid subj mode a b c; do
    case $cid in ''|'#'*) continue ;; esac
    case $cid in _control/test-*|_check/test-*) continue ;; esac
    # JS11.1's controls (bin/jsi bun check, bin/lib/jsi/bun-check.bash), not the samples'
    case $cid in _control/corpus-*|_check/corpus-*) continue ;; esac
    sd=$(bun_subject "$subj")
    [ -n "$sd" ] && [ -d "$sd" ] || { printf '%s\tBROKEN\tno subject %s\n' "$cid" "$subj" >> "$work/controls.tsv"; continue; }
    case $mode in
      swap-condition)
        cp=$work/copies/$(echo "$cid" | tr '/' '_'); rm -rf "$cp"; mkdir -p "$(dirname "$cp")"; cp -r "$sd" "$cp"
        [ -f "$cp/$a" ] || { printf '%s\tBROKEN\tno file %s in %s\n' "$cid" "$a" "$subj" >> "$work/controls.tsv"; continue; }
        B=$b C=$c perl -0pi -e 's/("\Q$ENV{B}\E"\s*:\s*)("[^"]*")(.*?"\Q$ENV{C}\E"\s*:\s*)("[^"]*")/$1$4$3$2/s or die "no swap\n"' "$cp/$a" \
          || { printf '%s\tBROKEN\tthe conditions %s and %s not found in %s\n' "$cid" "$b" "$c" "$a" >> "$work/controls.tsv"; continue; }
        v=$(bun_row "$cid" "$cp" "$sd") ;;
      mount-parent) v=$(bun_row "$cid" "$sd" "$sd" --cwd /app --mount "/=$sd") ;;
      self) v=$(bun_row "$cid" "$sd") ;;
      sqlite-self) v=$(bun_sqlite_row "$cid" "$sd") ;;
      sqlite-fault) v=$(JSI_BUN_SQLITE_FAULT=$a bun_sqlite_row "$cid" "$sd") ;;
      options) v=$(bun_row "$cid" "$sd" "$sd" $a $b $c) ;;
      delete-line)
        cp=$work/copies/$(echo "$cid" | tr '/' '_'); rm -rf "$cp"; mkdir -p "$(dirname "$cp")"; cp -r "$sd" "$cp"
        L=$b perl -ni -e 'print unless /\Q$ENV{L}\E/' "$cp/$a" 2>/dev/null && ! cmp -s "$cp/$a" "$sd/$a" \
          || { printf '%s\tBROKEN\tno line with %s in %s\n' "$cid" "$b" "$a" >> "$work/controls.tsv"; continue; }
        v=$(bun_row "$cid" "$cp" "$sd") ;;
      replace|layer-replace)
        cp=$work/copies/$(echo "$cid" | tr '/' '_'); rm -rf "$cp"; mkdir -p "$(dirname "$cp")"
        if [ "$mode" = replace ]; then cp -r "$sd" "$cp"; else cp -r "$root/js/bun" "$cp"; fi
        [ -f "$cp/$a" ] || { printf '%s\tBROKEN\tno file %s\n' "$cid" "$a" >> "$work/controls.tsv"; continue; }
        F=${b//%20/ } T=${c//%20/ } perl -0pi -e 's/\Q$ENV{F}\E/$ENV{T}/ or die "no match\n"' "$cp/$a" \
          || { printf '%s\tBROKEN\t%s not found in %s\n' "$cid" "$b" "$a" >> "$work/controls.tsv"; continue; }
        if [ "$mode" = replace ]; then v=$(bun_row "$cid" "$cp" "$sd"); else v=$(bun_row "$cid" "$sd" "$sd" --layer "$cp"); fi ;;
      fault) v=$(bun_row "$cid" "$sd" "$sd" --fault "$a") ;;
      classed) printf '%s\tclassed\t%s\n' "$cid" "$subj" >> "$work/controls.tsv"; continue ;;
      statement)
        cp=$work/copies/$(echo "$cid" | tr '/' '_'); rm -rf "$cp"; mkdir -p "$(dirname "$cp")"; cp -r "$sd" "$cp"
        [ -f "$cp/$a" ] || { printf '%s\tBROKEN\tno file %s\n' "$cid" "$a" >> "$work/controls.tsv"; continue; }
        F=${b//%20/ } T=${c//%20/ } perl -0pi -e 's/\Q$ENV{F}\E/$ENV{T}/ or die "no match\n"' "$cp/$a" \
          || { printf '%s\tBROKEN\t%s not found in %s\n' "$cid" "$b" "$a" >> "$work/controls.tsv"; continue; }
        v=$(bun_row "$cid" "$sd" "$cp") ;;
      *) printf '%s\tBROKEN\tunknown mode %s\n' "$cid" "$mode" >> "$work/controls.tsv"; continue ;;
    esac
    bun_control "$cid" "$v" >> "$work/controls.tsv"
  done < "$controls"
  controls_listed "jsi bun --check" "$controls" || return 1
  # bun:test's controls (JS10.2): their lines tab-separated, the rows' IDs holding spaces
  { grep -P '^_(control|check)/test-' "$controls" || true; } | while IFS=$'\t' read -r cid mode a b c d; do
    bun_tests_control "$cid" "$mode" "$a" "$b" "$c" "$d"
  done >> "$work/controls.tsv"
  # JS10.10: every ID the essential list names has a row
  if [ -n "$bun_only" ]; then
    awk '/^#/ || NF == 0 || $1 ~ /\*$/ { next } { print $1 }' "$bun_only" | while read -r n; do
      grep -q "^$n	" "$work/rows.tsv" || printf '%s\tfail\tthe essential list names it; no such row\n' "$n" >> "$work/rows.tsv"
    done
  fi
  cd "$root"
  arbace_tool -m arbace.js.bun check "$work" test/js/bun-results.edn test/js/divergences-bun.edn "$record"
}

bun_main() {
  case ${1:-} in
    --check) shift; bun_check "$@"; return ;;
    --go-test) shift; bun_gotest; return ;;
    build) shift; [ $# = 0 ] || bun_usage; bun_build && bun_exe; return ;;
    run|test) ;;
    *) bun_usage ;;
  esac
  bun_build
  (ulimit -v 4194304; exec "$(bun_exe)" "$@")
}
