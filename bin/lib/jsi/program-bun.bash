# jsi's single executable with the Bun layer (doc/js/SPEC.md §17.2's JS11.3, queue 663): `bin/jsi program --bun DIR`, JS9.5's
# build (program.bash) for a program that runs on jsi's Bun host. Sourced by program.bash's callers after bun.bash.
#
#   program --bun DIR [--out FILE]       DIR/program.edn ({:entry "FILE" :goal :module :bun true [:page "PAGE"]}) and DIR/js/'s
#                                        files (TypeScript stripped by jsi's strip into .js and .mjs: a .ts imports its sibling
#                                        as "./NAME.js", which Bun resolves to the .ts when the sources run on the driver), the
#                                        units the entry reaches compiled by js2g (their shapes, JS9.4) and built with rt, the
#                                        Bun host (go/arbace/js/bun with the Node layer, js/bun) and bun:sqlite with clib's
#                                        SQLite (JS10.8), as the Bun driver links them, into one static executable; the files
#                                        embedded under /app (the app's .js, its .json; PAGE's page build, `bin/js page PAGE`,
#                                        the files its expected.sha256 names, digests checked, and DIR/public/'s, under
#                                        /app/public). Its run (the program's main, below): the embedded files written into a
#                                        new directory of TMPDIR, mounted read-only at /app (removed at the end, and on SIGINT
#                                        and SIGTERM), the entry run as `bun run` runs it, the program's arguments
#                                        --mount GUEST=HOST[:ro]|GUEST=:tmp and --env NAME=VALUE as the driver's, the rest
#                                        process.argv's; the network the sandbox's, the loopback alone (JSS75 (a): no option
#                                        opens it). JSI_PROGRAM_AOT=1: the AOT rule's counts on stderr at the end, as JS9.5's
#
# The guestbook's check (`bin/jsi program --check`'s row for each test/js/bun-apps/NAME whose program.edn has :bun true): the
# program built, then started twice on one database directory (mounted at /data, DIR/check/args its other arguments), each
# time on a free loopback port read off its first line, DIR/check/client.ts run on the Bun driver against it (phase first,
# then second; PAGE mounted at /scene), its output against check/want-PHASE.out, the program's status 0 and the AOT rule (no
# function of a known unit on the machine). The controls' modes (test/js/controls-programs.txt): bun-page-byte (the first
# start with a copy of the page's files, one byte of app/main.js changed, mounted over /app/public), bun-fresh-db (the
# second start on a new database directory), bun-external (one start, the client's external phase: the app's fetch of a host
# beyond the loopback, judged against check/want-external-open.out; held only when the fetch was refused with
# ERR_ACCESS_DENIED).
#
# The work: .tmp/jsi/programs/bun-NAME (the app's tree), .tmp/jsi/programs/bun-mod (the build's module: the Bun driver's
# print linked, bun.bash's, and p/prog-NAME). Memory: js2g and the runs under ulimit -v 4 GiB; go build as the driver's. Out
# of every key: bin/lib/jsi/ is the crop's script library.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_pbun_mod=$jsi_program_dir/bun-mod

# jsi_pbun_go ARGS...: TamaGo's go in the build's module, the Bun driver's environment and cache
jsi_pbun_go() {
  local goroot; goroot=$(jscorp_goroot)
  (cd "$jsi_pbun_mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_BUN_GOCACHE:-${GOCACHE:-$bun_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} && "$goroot/bin/go" "$@")
}

# jsi_pbun_module: the build's module made again over the Bun driver's print (built first when its key changed)
jsi_pbun_module() {
  local pm=$bun_dir/print/mod d
  bun_build || return 1
  [ -d "$pm/js/bun" ] && [ -d "$pm/js/bunts" ] || { echo "jsi program --bun: no print of the Bun driver at $pm" >&2; return 1; }
  rm -rf "$jsi_pbun_mod"; mkdir -p "$jsi_pbun_mod/p"
  printf 'module arbace\n\ngo 1.27\n' > "$jsi_pbun_mod/go.mod"
  for d in "$pm"/*/; do
    d=$(basename "$d"); [ "$d" = jsi ] || [ "$d" = p ] || ln -s "$pm/$d" "$jsi_pbun_mod/$d"
  done
}

# jsi_pbun_main_go NAME ENTRY: the program's main
jsi_pbun_main_go() {
  sed -e "s|@NAME@|$1|g" -e "s|@ENTRY@|$2|g" <<'EOF'
// The program's main (bin/lib/jsi/program-bun.bash, doc/js/SPEC.md §17.2's JS11.3): the embedded app run on jsi's Bun host.
package main

import (
	"embed"
	"fmt"
	"io/fs"
	"os"
	"os/signal"
	"path/filepath"
	"strings"
	"syscall"

	"arbace/js/bun"
	_ "arbace/js/bun/ccomp"
	_ "arbace/js/bun/sqlite"
	"arbace/js/bunts"
	"arbace/js/rt"

	_ "arbace/p/prog-@NAME@/units"
)

//go:embed all:app
var files embed.FS

func usage() {
	fmt.Fprintln(os.Stderr, "usage: @NAME@ [--mount GUEST=HOST[:ro]|GUEST=:tmp]... [--env NAME=VALUE]... [ARG...]")
	os.Exit(2)
}

func main() { os.Exit(run()) }

func run() int {
	var mounts []bun.Mount
	var proc bun.Process
	var temps []string
	defer func() {
		for _, d := range temps {
			os.RemoveAll(d)
		}
	}()
	fail := func(err error) int {
		fmt.Fprintln(os.Stderr, "@NAME@:", err)
		return 2
	}
	tmp, err := os.MkdirTemp("", "arbace-program-")
	if err != nil {
		return fail(err)
	}
	temps = append(temps, tmp)
	sig := make(chan os.Signal, 1)
	signal.Notify(sig, syscall.SIGINT, syscall.SIGTERM)
	go func() {
		s := <-sig
		for _, d := range temps {
			os.RemoveAll(d)
		}
		os.Exit(128 + int(s.(syscall.Signal)))
	}()
	app := filepath.Join(tmp, "app")
	err = fs.WalkDir(files, "app", func(p string, d fs.DirEntry, err error) error {
		if err != nil {
			return err
		}
		dst := filepath.Join(tmp, filepath.FromSlash(p))
		if d.IsDir() {
			return os.MkdirAll(dst, 0o755)
		}
		b, err := files.ReadFile(p)
		if err != nil {
			return err
		}
		return os.WriteFile(dst, b, 0o444)
	})
	if err != nil {
		return fail(err)
	}
	mounts = append(mounts, bun.Mount{Guest: "/app", Host: app, RO: true})
	args := os.Args[1:]
	for len(args) > 0 && strings.HasPrefix(args[0], "--") {
		if args[0] == "--" {
			args = args[1:]
			break
		}
		if len(args) < 2 {
			usage()
		}
		a, v := args[0], args[1]
		args = args[2:]
		switch a {
		case "--mount":
			g, hp, ok := strings.Cut(v, "=")
			if !ok {
				usage()
			}
			m := bun.Mount{Guest: g, Host: hp}
			if hp == ":tmp" {
				d, err := os.MkdirTemp("", "bun-mount-")
				if err != nil {
					return fail(err)
				}
				temps = append(temps, d)
				m.Host = d
			} else if strings.HasSuffix(hp, ":ro") {
				m.Host, m.RO = strings.TrimSuffix(hp, ":ro"), true
			}
			mounts = append(mounts, m)
		case "--env":
			proc.Env = append(proc.Env, v)
		default:
			usage()
		}
	}
	proc.Argv = args
	h := bun.New(mounts, "/app", os.Stdout, os.Stderr)
	h.Proc = proc
	h.Sources = bunts.Sources()
	rt.SetDefaultTimeZone("utc")
	ag := rt.NewAgent()
	ag.M.Units = &rt.UnitCache{}
	ag.M.StepLimit = 0
	ag.M.DepthLimit = rt.DefaultDepthLimit
	r := rt.NewRealm(ag)
	ag.Realm = r
	if err := h.Install(ag, r); err != nil {
		return fail(err)
	}
	code := h.Run("/app/@ENTRY@")
	if os.Getenv("JSI_PROGRAM_AOT") == "1" {
		c := ag.AOTCountsOf()
		fmt.Fprintf(os.Stderr, "jsi aot: interp-static %d interp-dynamic %d unit %s\n", c.Static, c.Dynamic, c.Unit)
	}
	return code
}
EOF
}

# jsi_pbun_build DIR OUT: DIR's Bun program built into OUT; 1 when it does not build (the reason on stderr)
jsi_pbun_build() {
  local dir=$1 out=$2 name entry ejs goal page work rel to p js2gout pg f
  dir=$(cd "$dir" && pwd); name=$(basename "$dir")
  entry=$(jsi_program_edn "$dir" entry); goal=$(jsi_program_edn "$dir" goal); page=$(jsi_program_edn "$dir" page)
  [ -n "$entry" ] && [ -f "$dir/js/$entry" ] || { echo "jsi program --bun: $name: no entry (program.edn's :entry, below js/)" >&2; return 1; }
  [ "$goal" = module ] || { echo "jsi program --bun: $name: :goal :module (the Bun host runs the entry as a module)" >&2; return 1; }
  case $entry in *.ts) ejs=${entry%.ts}.js ;; *.mts) ejs=${entry%.mts}.mjs ;; *) ejs=$entry ;; esac
  work=$jsi_program_dir/bun-$name
  jsi_work_clear "$work" || return 2; mkdir -p "$work/app"
  # the sources: JavaScript and JSON copied, TypeScript stripped into its JavaScript name
  while IFS= read -r rel; do
    case $rel in *.ts) to=${rel%.ts}.js ;; *.mts) to=${rel%.mts}.mjs ;; *) to=$rel ;; esac
    [ ! -e "$work/app/$to" ] || { echo "jsi program --bun: $name: js/$rel and another file both make app/$to" >&2; return 1; }
    mkdir -p "$(dirname "$work/app/$to")"
    case $rel in
      *.ts|*.mts) (ulimit -v 4194304; "$root/bin/repr-js" strip "$dir/js/$rel") > "$work/app/$to" 2> "$work/strip.err" ||
                    { echo "jsi program --bun: $name: the strip of js/$rel failed: $(head -2 "$work/strip.err" | tr '\n' ' ')" >&2; return 1; } ;;
      *) cp "$dir/js/$rel" "$work/app/$to" ;;
    esac
  done < <(cd "$dir/js" && find . -type f \( -name '*.js' -o -name '*.mjs' -o -name '*.ts' -o -name '*.mts' -o -name '*.json' \) | sed 's|^\./||' | LC_ALL=C sort)
  # the page build's files (those its expected.sha256 names, each checked) and DIR/public/'s, under app/public
  if [ -n "$page" ]; then
    [ -f "$root/$page/expected.sha256" ] || { echo "jsi program --bun: $name: no page $page (its expected.sha256)" >&2; return 1; }
    (ulimit -v 8388608; "$root/bin/js" page "$root/$page") > "$work/page.log" 2>&1 ||
      { echo "jsi program --bun: $name: bin/js page $page failed: $(tail -1 "$work/page.log")" >&2; return 1; }
    pg=$root/.tmp/repr-js/page/$(basename "$page")
    (cd "$pg" && sha256sum -c --quiet "$root/$page/expected.sha256") > "$work/page.sum" 2>&1 ||
      { echo "jsi program --bun: $name: the page build differs from $page/expected.sha256: $(head -1 "$work/page.sum")" >&2; return 1; }
    while read -r _ f; do mkdir -p "$(dirname "$work/app/public/$f")"; cp "$pg/$f" "$work/app/public/$f"; done < "$root/$page/expected.sha256"
  fi
  if [ -d "$dir/public" ]; then
    while IFS= read -r rel; do
      [ ! -e "$work/app/public/$rel" ] || { echo "jsi program --bun: $name: public/$rel is a file of the page" >&2; return 1; }
      mkdir -p "$(dirname "$work/app/public/$rel")"; cp "$dir/public/$rel" "$work/app/public/$rel"
    done < <(cd "$dir/public" && find . -type f | sed 's|^\./||' | LC_ALL=C sort)
  fi
  printf 'program:%s\tmodule\t%s\t-\n' "$name" "$work/app/$ejs" > "$work/list.tsv"
  jsi_pbun_module || return 1
  p=$jsi_pbun_mod/p/prog-$name
  rm -rf "$p"; mkdir -p "$p/units" "$p/main"
  js2gout=$( (ulimit -v 4194304; "$(jsi_exe)" js2g --no-harness --pkg units --root "$work" --pkg-ops "${JSI_AOT_PKG_OPS:-12000}" \
               --import "arbace/p/prog-$name/units" ${JSI_PROGRAM_NO_SHAPES:+--no-shapes} "$work/list.tsv" "$p/units") ) ||
    { echo "jsi program --bun: $name: js2g failed" >&2; return 1; }
  printf '%s\n' "$js2gout" > "$work/js2g.out"
  printf '%s\n' "$js2gout" | awk -F'\t' -v e="app/$ejs" '$2 == e { f = 1 } END { exit !f }' ||
    { echo "jsi program --bun: $name: js/$entry has no unit (it does not parse, or lower refuses it): not built" >&2; return 1; }
  cp -r "$work/app" "$p/main/app"
  jsi_pbun_main_go "$name" "$ejs" > "$p/main/main.go"
  jsi_pbun_go build -p 2 -trimpath -buildvcs=false "$(bun_go_overlay)" -o "$out" "./p/prog-$name/main" > "$work/build.log" 2>&1 ||
    { echo "jsi program --bun: $name: the build failed: $(head -3 "$work/build.log" | tr '\n' ' ')" >&2; return 1; }
  rm -rf "$p"
}

# jsi_pbun_start PROG LOG DATA [OPTION...]: PROG started in the background on DATA (mounted at /data) with its check's
# arguments; sets jsi_pbun_pid and jsi_pbun_url (empty when it did not print its address within 60 s)
jsi_pbun_start() {
  local prog=$1 log=$2 data=$3 dir=$jsi_pbun_dir i
  shift 3
  # shellcheck disable=SC2046
  (ulimit -v 4194304; JSI_PROGRAM_AOT=1 exec "$prog" --mount "/data=$data" "$@" $(cat "$dir/check/args")) \
    > "$log.out" 2> "$log.err" < /dev/null &
  jsi_pbun_pid=$!; jsi_pbun_url=
  for i in $(seq 600); do
    jsi_pbun_url=$(sed -n '1s|.*listening on \(http://127\.0\.0\.1:[0-9]*/\)$|\1|p' "$log.out")
    [ -n "$jsi_pbun_url" ] && return 0
    kill -0 "$jsi_pbun_pid" 2>/dev/null || return 0
    sleep 0.1
  done
}

# jsi_pbun_stop LOG: waits for jsi_pbun_pid (30 s, then killed); its status into LOG.status
jsi_pbun_stop() {
  local i st=0
  for i in $(seq 300); do kill -0 "$jsi_pbun_pid" 2>/dev/null || break; sleep 0.1; done
  if kill -0 "$jsi_pbun_pid" 2>/dev/null; then kill "$jsi_pbun_pid" 2>/dev/null; wait "$jsi_pbun_pid" 2>/dev/null; echo "killed" > "$1.status"; return; fi
  wait "$jsi_pbun_pid" || st=$?
  echo "$st" > "$1.status"
}

# jsi_pbun_phase PROG LOG DATA PHASE WANT [OPTION...]: one start and one client phase: empty when it holds, else the reason
jsi_pbun_phase() {
  local prog=$1 log=$2 data=$3 phase=$4 want=$5 dir=$jsi_pbun_dir page sta
  shift 5
  page=$(jsi_program_edn "$dir" page)
  jsi_pbun_start "$prog" "$log" "$data" "$@"
  if [ -z "$jsi_pbun_url" ]; then
    kill "$jsi_pbun_pid" 2>/dev/null; wait "$jsi_pbun_pid" 2>/dev/null
    echo "$phase: did not start: $(head -1 "$log.err" | cut -c1-100)"; return
  fi
  (cd "$dir/check" && ulimit -v 4194304 && exec timeout 120 "$(bun_exe)" run --mount /c=.:ro ${page:+--mount "/scene=$root/$page:ro"} \
     --cwd /c client.ts "$phase" "$jsi_pbun_url") > "$log.client" 2> "$log.client-err" < /dev/null
  jsi_pbun_stop "$log"
  if ! cmp -s "$log.client" "$dir/check/$want"; then
    echo "$phase: the client's output differs from check/$want: $(diff "$dir/check/$want" "$log.client" | grep '^[<>]' | head -2 | tr '\n\t' '  ' | cut -c1-160)"
  elif [ "$(cat "$log.status")" != 0 ]; then echo "$phase: status $(cat "$log.status"): $(grep -v '^jsi aot:' "$log.err" | head -1 | cut -c1-100)"
  else
    sta=$(sed -n 's/^jsi aot: interp-static \([0-9]*\) .*/\1/p' "$log.err")
    [ "${sta:-x}" = 0 ] || echo "$phase: interpreted: ${sta:-?} functions of $(sed -n 's/^jsi aot: .* unit \(.*\)/\1/p' "$log.err")"
  fi
}

# jsi_pbun_run PROG DIR WORK [MODE]: the check's row (MODE: a control's), pass or fail with the reason
jsi_pbun_run() {
  local prog=$1 w=$3 mode=${4:-self} data r copy
  jsi_pbun_dir=$2
  rm -rf "$w"; mkdir -p "$w"
  data=$w/data; mkdir -p "$data"
  case $mode in
    bun-external)
      r=$(jsi_pbun_phase "$prog" "$w/x" "$data" external want-external-open.out)
      if [ -z "$r" ]; then printf 'pass\t\n'
      elif grep -q '^external: refused, TypeError ERR_ACCESS_DENIED$' "$w/x.client"; then printf 'fail\tthe fetch beyond the loopback refused: %s\n' "$r"
      else printf 'none\tnot refused as the sandbox refuses: %s\n' "$r"; fi
      return ;;
    bun-page-byte)
      copy=$w/public; cp -r "$jsi_program_dir/bun-$(basename "$jsi_pbun_dir")/app/public" "$copy"
      perl -0pi -e 'substr($_, 0, 1) = substr($_, 0, 1) eq "/" ? "#" : "/"' "$copy/app/main.js"
      r=$(jsi_pbun_phase "$prog" "$w/1" "$data" first want-first.out --mount "/app/public=$copy:ro") ;;
    *) r=$(jsi_pbun_phase "$prog" "$w/1" "$data" first want-first.out) ;;
  esac
  if [ -z "$r" ]; then
    if [ "$mode" = bun-fresh-db ]; then data=$w/data-fresh; mkdir -p "$data"; fi
    r=$(jsi_pbun_phase "$prog" "$w/2" "$data" second want-second.out)
  fi
  if [ -z "$r" ]; then printf 'pass\t\n'; else printf 'fail\t%s\n' "$r"; fi
}
