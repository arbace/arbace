#!/usr/bin/env bash
# bin/rv64i go-check [--tools] [--record] [--native-only] [NAME...]   (RV8; doc/asm/RISCV64-SURVEY.md "As built: RV8, the
# preparation"; a64i's go-check, AR19-AR23, the model; bin/rv64i dispatches here)
#
# Real Go programs (test/asm/rv64i-go/NAME/main.go, with its other .go and .s files) built for linux/riscv64 by TamaGo's go
# (no cgo) into .tmp/rv64i/go, each run on rv64i to its end and judged by its own output, NAME/want.txt, with status 0; each also
# built for linux/amd64 and run natively on this host, the same output required (a64i takes this from its own CPU: here it proves,
# per program, that the output does not depend on the architecture).
#
# --tools: Go tools (a directory with a file `tool`: gofmt, vet; compile, asm, link, pack) built from GOROOT for linux/riscv64 and
# run on rv64i over a fixed input set, and the same tools built for linux/amd64 and run natively on this host, with the same
# environment (GOOS=linux GOARCH=riscv64: cmd/compile, cmd/asm and cmd/link compile, assemble and link for riscv64 whatever they run
# on, and cmd/vet sizes by it): Go's toolchain is deterministic across host architectures, so their outputs and files are, byte for
# byte, the same. NAME/runs over NAME/inputs, judged by NAME/want/ (--record writes it from the native runs: they need no riscv64
# CPU). The files' formats are a64i's (bin/repr-asm's a64i_go_tool, AR21-AR23), with one more:
#   ref     RUNPATH PKG: the amd64 build of PKG the native side runs where a run names RUNPATH, an executable cmd/link made for riscv64
#
# --native-only: only the native side (no rv64i driver needed): the builds, the native runs, the wants. --record: the tools' want/
# written from the native runs. --record-results (RV9): rv64i's rows of the run (go/NAME, tools/TOOL/RUN) into
# test/asm/rv64i-go-results-riscv64.edn in place of the same programs' or tools' earlier rows (bin/reap reads them).
#
# The controls (test/asm/controls-rv64i-go-tools.txt: ID SUBJECT REFERENCE): SUBJECT's run judged by REFERENCE's want must fail (on rv64i's
# runs; under --native-only on the native's).
#
# The native side is linux/amd64's (the wants are its runs): on another host (queue 610: the arm64 VM) only rv64i's side runs, judged by
# the wants as recorded on amd64, and --record and --native-only are refused (as a64i's go-check needs an arm64 host for its own).
set -uo pipefail
. "$(dirname "$0")/env.bash"
tools= rec= nonly= rres= names=()
for a in "$@"; do case $a in --tools) tools=1 ;; --record) rec=1 ;; --native-only) nonly=1 ;; --record-results) rres=1 ;; --*) echo "rv64i go-check: unknown option $a" >&2; exit 2 ;; *) names+=("$a") ;; esac; done
native=; case $(uname -m) in x86_64|amd64) native=1 ;; esac
if [ -z "$native" ]; then
  [ -z "$rec" ] && [ -z "$nonly" ] || { echo "rv64i go-check: --record and --native-only need an amd64 host (the native side is linux/amd64's; this is $(uname -m))" >&2; exit 2; }
  [ -n "${RV64I_GO_LOCKED:-}" ] || echo "rv64i go-check: not an amd64 host ($(uname -m)): rv64i's side alone, judged by the wants recorded from the amd64 runs"
fi
[ -n "$nonly" ] || [ -n "${RV64I_GO_LOCKED:-}" ] || rv64i_ensure || exit 1
gw=$root/.tmp/rv64i/go gocache=${RV64I_GOCACHE:-$root/.tmp/rv64i/gocache} td=$root/test/asm/rv64i-go
mkdir -p "$gw" "$gocache"
# one run at a time in .tmp/rv64i/go (queue 723): a run rm -rf's and rebuilds each NAME's directory and truncates rows.txt, and
# its controls read them after; on amd64 the essential gate's rv64i-go-essential and rv64i-go-native (two chains) run it at once.
# The lock is held by this process alone, which runs the check again as its child with the lock's fd closed and waits for it
# (queue 751, 742's review L1): no process the check starts (go builds, rv64i's and the native runs under timeout, the controls,
# procs's guard) inherits it, so an orphan left by a run cannot keep the lock once the check has exited. Not `flock -o`: this
# VM's flock is busybox's, which has no -o and hands its own fd to the command it runs (util-linux's does too without -o).
if [ -z "${RV64I_GO_LOCKED:-}" ]; then
  exec {gwlock}> "$gw.lock" && flock "$gwlock" || { echo "rv64i go-check: cannot lock $gw.lock" >&2; exit 1; }
  RV64I_GO_LOCKED=1 "${BASH_SOURCE[0]}" "$@" {gwlock}>&-
  exit $?
fi
sides=(); [ -n "$nonly" ] || sides+=(rv64i); [ -z "$native" ] || sides+=(native)
csi=${sides[0]} # the side the controls are judged on
[ -n "$nonly" ] && csi=native
# the environment every tool run gets, on both sides: the target is riscv64's whatever the tool is built for
runenv="GOOS=linux GOARCH=riscv64 GOFLAGS= GOENV=off"

# goenv ARCH CMD...: Go's environment for a build or a go command for linux/ARCH (GOAMD64=v1: the toolchain's baseline)
goenv() { local arch=$1 x=(); shift; [ "$arch" = amd64 ] && x=(GOAMD64=v1)
  env GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOOS=linux GOARCH="$arch" \
    ${x[@]+"${x[@]}"} GOCACHE="$gocache" "$@"; }
archof() { case $1 in rv64i) echo riscv64 ;; *) echo amd64 ;; esac; }

bad=0 n_ok=0 ran=" "
# the rows of rv64i's runs (RV9, the REAP cells): go/NAME a program, tools/NAME/RUN a tool's run, pass or fail
: > "$gw/rows.txt"
row() { [ -n "$nonly" ] || printf '%s\t%s\n' "$1" "$2" >> "$gw/rows.txt"; }

# go_tool NAME: one tool directory (test/asm/rv64i-go/NAME/{tool,inputs,runs[,vet,build,ref]}, want/)
go_tool() {
  local n=$1 d=$td/$1 g=$gw/$1 pkg tool dest srcp vn vdir vpat work b id files fpaths args x o side st nrun=0 t0=$SECONDS ins tot=0 exe
  local tl=() bn bdir bpkg bover kind spec file rp rpkg
  rm -rf "$g"; mkdir -p "$g/r0"
  # both builds on an amd64 host: the riscv64 tools are what rv64i runs (pinned by want/tools.sha256: Go's builds are deterministic,
  # also under --native-only), the amd64 ones the native reference (on another host none: no native side)
  for side in rv64i ${native:+native}; do mkdir -p "$g/bin-$side"; done
  while read -r pkg; do
    case $pkg in ''|'#'*) continue ;; esac
    tool=${pkg##*/}; tl+=("$tool")
    for side in rv64i ${native:+native}; do
      goenv "$(archof $side)" "$goroot/bin/go" build -trimpath -o "$g/bin-$side/$tool" "$pkg" > "$g/build.log" 2>&1 \
        || { echo "FAIL: rv64i go-check: $n: go build $pkg ($side): $(head -c 300 "$g/build.log")"; return 1; }
    done
  done < "$d/tool"
  # the riscv64 tools' digests: recorded with the wants, held to them after
  (cd "$g/bin-rv64i" && sha256sum -- * | sed 's/^\([0-9a-f]*\)  /\1  riscv64\//') > "$g/tools.sha256"
  if [ -n "$rec" ]; then mkdir -p "$d/want"; cp "$g/tools.sha256" "$d/want/tools.sha256"; fi
  if ! cmp -s "$g/tools.sha256" "$d/want/tools.sha256"; then
    echo "FAIL: rv64i go-check: $n: the riscv64 tools built differ from want/tools.sha256: $(diff "$d/want/tools.sha256" "$g/tools.sha256" 2>&1 | head -4 | tr '\n' ' ' | head -c 300)"; return 1
  fi
  # the control g8-t: the pinned list with one digest changed differs from the builds
  if sed '1s/^./0/;1s/^00/01/' "$d/want/tools.sha256" | cmp -s - "$g/tools.sha256"; then echo "FAIL: control g8-t: $n: a changed tool digest passes"; return 1; fi
  ln -s "$goroot" "$g/r0/goroot"
  while read -r dest srcp; do
    case $dest in ''|'#'*) continue ;; esac
    case $srcp in goroot:*) srcp=$goroot/${srcp#goroot:} ;; test:*) srcp=$td/${srcp#test:} ;;
      *) echo "FAIL: rv64i go-check: $n: input $srcp"; return 1 ;; esac
    mkdir -p "$(dirname "$g/r0/$dest")"; cp -r "$srcp" "$g/r0/$dest" || return 1
  done < "$d/inputs"
  if [ -f "$d/vet" ]; then
    while read -r vn vdir vpat; do
      case $vn in ''|'#'*) continue ;; esac
      # -a: go vet keeps no configuration for a vet it finds in its cache; a cross vet (the host's go, GOARCH=riscv64)
      (cd "$g/r0/$vdir" && goenv riscv64 "$goroot/bin/go" vet -a -work $vpat) > "$g/vet-$vn.log" 2>&1
      work=$(sed -n 's/^WORK=//p' "$g/vet-$vn.log" | head -1)
      [ -n "$work" ] && [ -f "$work/b001/vet.cfg" ] || { echo "FAIL: rv64i go-check: $n: go vet $vpat: $(head -c 300 "$g/vet-$vn.log")"; return 1; }
      mkdir -p "$g/r0/work"; mv "$work" "$g/r0/work/$vn"
      for b in "$g/r0/work/$vn"/b*/vet.cfg; do
        sed -i -e "s|$work/|work/$vn/|g" -e "s|$g/r0/||g" -e "s|\"$goroot/|\"goroot/|g" -e 's|"Stdout": ".*"|"Stdout": ""|' "$b"
        id=$(sed -n 's/^\t"ID": "\(.*\)",$/\1/p' "$b"); b=${b%/vet.cfg}; echo "$id ${b##*/}" >> "$g/r0/work/$vn/ids"
      done
    done < "$d/vet"
  fi
  if [ -f "$d/build" ]; then
    while read -r bn bdir bpkg bover; do
      case $bn in ''|'#'*) continue ;; esac
      mkdir -p "$g/r0/work/$bn/pkg"
      (cd "$g/r0/$bdir" && goenv riscv64 "$goroot/bin/go" list -trimpath -export -deps -f '{{if .Export}}{{.ImportPath}} {{.Export}}{{end}}' "$bpkg" &&
         goenv riscv64 "$goroot/bin/go" list -trimpath -f '{{range $k, $v := .ImportMap}}{{if ne $k $v}}importmap {{$k}}={{$v}}{{"\n"}}{{end}}{{end}}{{range .Imports}}packagefile {{.}}{{"\n"}}{{end}}' "$bpkg" \
           > "$g/build-$bn.imports") > "$g/build-$bn.exports" 2> "$g/build-$bn.log" \
        || { echo "FAIL: rv64i go-check: $n: go list $bpkg: $(head -c 300 "$g/build-$bn.log")"; return 1; }
      { echo '# import config'
        case " $bover " in
          *" -link "*) awk '{ print "packagefile", $1 }' "$g/build-$bn.exports" ;;
          *) cat "$g/build-$bn.imports" ;;
        esac > "$g/build-$bn.lines"
        while read -r kind spec; do
          [ -n "$kind" ] || continue
          if [ "$kind" = importmap ]; then echo "importmap $spec"; continue; fi
          file=
          for o in $bover; do [ "${o%%=*}" = "$spec" ] && file=${o#*=}; done
          if [ -z "$file" ]; then
            x=$(awk -v i="$spec" '$1 == i { print $2 }' "$g/build-$bn.exports")
            [ -n "$x" ] || continue   # no export data (unsafe): go build lists it not
            file=work/$bn/pkg/$spec.a; mkdir -p "$(dirname "$g/r0/$file")"; cp "$x" "$g/r0/$file" || return 1
          fi
          echo "packagefile $spec=$file"
        done < "$g/build-$bn.lines"; } > "$g/r0/work/$bn/importcfg"
    done < "$d/build"
  fi
  # the amd64 builds of the packages the native side runs in place of a riscv64 executable (ref)
  if [ -f "$d/ref" ] && [ -n "$native" ]; then
    mkdir -p "$g/ref"
    while read -r rp rpkg; do
      case $rp in ''|'#'*) continue ;; esac
      (cd "$g/r0" && goenv amd64 "$goroot/bin/go" build -trimpath -o "$g/ref/${rp#./}" "$rpkg") > "$g/ref.log" 2>&1 \
        || { echo "FAIL: rv64i go-check: $n: go build $rpkg (ref): $(head -c 300 "$g/ref.log")"; return 1; }
      mkdir -p "$g/ref/$(dirname "${rp#./}")"
    done < "$d/ref"
  fi
  for side in "${sides[@]}"; do cp -a "$g/r0" "$g/$side" || return 1; mkdir -p "$g/$side/.out"; done
  [ -n "$rec" ] && { cp "$d/want/tools.sha256" "$g/keep.sha256"; rm -rf "$d/want"; mkdir -p "$d/want"; cp "$g/keep.sha256" "$d/want/tools.sha256"; }
  while read -r id files args; do
    case $id in ''|'#'*) continue ;; esac
    nrun=$((nrun + 1))
    # @N:ID: the configuration vet made for ID in work/N
    args=$(printf '%s' "$args" | sed -E 's|@([A-Za-z0-9_-]+):([^ ]+)|@\1:\2@|g')
    while [[ $args =~ @([A-Za-z0-9_-]+):([^@ ]+)@ ]]; do
      b=$(awk -v i="${BASH_REMATCH[2]}" '$1 == i { print $2 }' "$g/r0/work/${BASH_REMATCH[1]}/ids" 2>/dev/null)
      [ -n "$b" ] || { echo "FAIL: rv64i go-check: $n/$id: no configuration ${BASH_REMATCH[0]}"; bad=1; continue 2; }
      args=${args/"${BASH_REMATCH[0]}"/work/${BASH_REMATCH[1]}/$b/vet.cfg}
    done
    # in FILES, @N:ID is that configuration's facts (vet.out), named so in the digests (go's action numbers are not)
    fpaths=()
    if [ "$files" != - ]; then
      for x in ${files//,/ }; do
        if [[ $x =~ ^@([A-Za-z0-9_-]+):(.+)$ ]]; then
          b=$(awk -v i="${BASH_REMATCH[2]}" '$1 == i { print $2 }' "$g/r0/work/${BASH_REMATCH[1]}/ids" 2>/dev/null)
          [ -n "$b" ] || { echo "FAIL: rv64i go-check: $n/$id: no configuration $x"; bad=1; continue 2; }
          fpaths+=("$x=work/${BASH_REMATCH[1]}/$b/vet.out")
        else fpaths+=("$x=$x"); fi
      done
    fi
    tool=${tl[0]}
    if [ ${#tl[@]} -gt 1 ]; then
      tool=${args%% *}; args=${args#"$tool"}
      case $tool in ./*) ;; *) case " ${tl[*]} " in *" $tool "*) ;; *) echo "FAIL: rv64i go-check: $n/$id: no tool $tool"; bad=1; continue ;; esac ;; esac
    fi
    for side in "${sides[@]}"; do
      o=$g/$side/.out/$id; st=0 exe=$g/bin-$side/$tool
      case $tool in
        ./*) # a run's own executable: rv64i's, this side's riscv64 one; natively its amd64 build (ref)
          if [ $side = rv64i ]; then exe=$g/$side/${tool#./}
          elif [ -f "$g/ref/${tool#./}" ]; then exe=$g/ref/${tool#./}
          else echo "FAIL: rv64i go-check: $n/$id: $tool cannot run natively (no ref line)"; bad=1; continue 2; fi ;;
      esac
      if [ $side = rv64i ]; then
        (cd "$g/$side" && unset GOROOT && eval "env $runenv timeout 300 \"$rv64i_exe\" run --stats \"$exe\" $args" < /dev/null > "$o.out" 2> "$o.err.raw") || st=$?
        ins=$(sed -n 's/^rv64i: \([0-9]*\) instructions in .*/\1/p' "$o.err.raw" | tail -1); tot=$((tot + ${ins:-0}))
        grep -Ev '^rv64i: [0-9]+ instructions in ' "$o.err.raw" > "$o.err"
      else
        (cd "$g/$side" && unset GOROOT && eval "env $runenv timeout 60 \"$exe\" $args" < /dev/null > "$o.out" 2> "$o.err") || st=$?
      fi
      echo $st > "$o.status"; : > "$o.files"
      for x in "${fpaths[@]}"; do
        printf '%s  %s\n' "$( (sha256sum < "$g/$side/${x#*=}" || echo missing) 2>/dev/null | cut -c1-64)" "${x%%=*}" >> "$o.files"
      done
    done
    if [ -n "$rec" ]; then for x in out err status files; do cp "$g/native/.out/$id.$x" "$d/want/$id.$x"; done; fi
    for side in "${sides[@]}"; do
      for x in out err status files; do
        cmp -s "$g/$side/.out/$id.$x" "$d/want/$id.$x" \
          || { echo "FAIL: rv64i go-check: $n/$id: $side's $x differs from want/$id.$x: $(diff "$d/want/$id.$x" "$g/$side/.out/$id.$x" 2>&1 | head -5 | tr '\n' ' ' | head -c 400)"; bad=1; row "tools/$n/$id" fail; continue 3; }
      done
    done
    if [ -n "$nonly" ]; then x="native only"; else x="${ins:-?} instructions on rv64i"; fi
    echo "rv64i go-check: $n/$id: as wanted (status $(cat "$g/$csi/.out/$id.status"); $x)"; row "tools/$n/$id" pass
  done < "$d/runs"
  echo "control g8-t: $n: fails as it must (the pinned tool digests with one changed differ from the builds)"
  [ $nrun != 0 ] || { echo "FAIL: rv64i go-check: $n: no run in its runs: nothing is judged"; return 1; }
  echo "rv64i go-check: $n: $nrun runs, $tot instructions on rv64i, $((SECONDS - t0)) s"
  return $bad
}

# go_prog NAME: one program (test/asm/rv64i-go/NAME/main.go, want.txt)
go_prog() {
  local n=$1 d=$td/$1 g=$gw/$1 st side x
  rm -rf "$g"; mkdir -p "$g"; cp "$d"/*.go "$g/"; for x in "$d"/*.s; do [ ! -e "$x" ] || cp "$x" "$g/"; done
  printf 'module rv64igo%s\ngo 1.27\n' "$n" > "$g/go.mod"
  # the sides a program is built for: the amd64 build of a program in riscv64 machine code (riscv64-only: its assembly is another
  # architecture's) is not made; riscv64's is, under --native-only too (the build proves the assembly)
  bs=("${sides[@]}"); if [ -f "$d/riscv64-only" ]; then bs=(rv64i); fi
  for side in "${bs[@]}"; do
    (cd "$g" && goenv "$(archof $side)" "$goroot/bin/go" build -trimpath -o "$n.$side" .) > "$g/build-$side.log" 2>&1 \
      || { echo "FAIL: rv64i go-check: $n: go build ($side): $(head -c 300 "$g/build-$side.log")"; return 1; }
  done
  # a riscv64-only program under --native-only is built for riscv64 (the build proves its assembly) and not run
  [ -n "$nonly" ] && [ -f "$d/riscv64-only" ] && { echo "rv64i go-check: $n: built for riscv64 (riscv64 machine code: not run natively, rv64i not asked)"; return 0; }
  for side in "${sides[@]}"; do
    [ $side = native ] && [ -f "$d/riscv64-only" ] && continue
    st=0
    # --record: want.txt written from the native run (the programs print nothing that depends on the architecture)
    if [ $side = native ] && [ -n "$rec" ]; then (cd "$g" && timeout 60 "./$n.native" > want.new 2> native.err) && cp "$g/want.new" "$d/want.txt"; fi
    if [ $side = rv64i ]; then (cd "$g" && timeout 120 "$rv64i_exe" run --stats "./$n.rv64i" > rv64i.out 2> rv64i.err) || st=$?
    else (cd "$g" && timeout 60 "./$n.native" > native.out 2> native.err) || st=$?; fi
    if [ $st != 0 ] || ! cmp -s "$g/$side.out" "$d/want.txt"; then
      echo "FAIL: rv64i go-check: $n: $side: status $st: $(head -c 300 "$g/$side.out") $(tail -2 "$g/$side.err")"; row "go/$n" fail; return 1
    fi
  done
  row "go/$n" pass
  echo "rv64i go-check: $n: to its end, its output as wanted ($(for side in "${sides[@]}"; do [ -f "$g/$side.out" ] && printf '%s ' $side; done)$([ -f "$g/rv64i.err" ] && tail -1 "$g/rv64i.err" | sed 's/^rv64i: /; /'))"
}

if [ ${#names[@]} = 0 ]; then
  for x in "$td"/*/; do x=${x%/}
    if [ -n "$tools" ]; then [ -f "$x/tool" ] && names+=("${x##*/}"); else [ -f "$x/main.go" ] && names+=("${x##*/}"); fi
  done
fi
for n in "${names[@]}"; do
  ran=" ${ran}$n "
  if [ -f "$td/$n/tool" ]; then
    if go_tool "$n"; then n_ok=$((n_ok + 1)); else bad=1; fi
  elif [ -f "$td/$n/main.go" ]; then
    if go_prog "$n"; then n_ok=$((n_ok + 1)); else bad=1; fi
  else echo "FAIL: rv64i go-check: no $td/$n/main.go or tool"; bad=1; fi
done
echo "rv64i go-check: $n_ok of ${#names[@]} Go programs${tools:+ (the tools)}"
[ ${#names[@]} != 0 ] || { echo "FAIL: rv64i go-check: no program${tools:+ (tool)} in $td: nothing is judged"; bad=1; }
# the negative controls (test/asm/controls-rv64i-go-tools.txt, and rv7-emu's controls-rv64i-go.txt: ID SUBJECT REFERENCE [INJECT]):
# SUBJECT's run judged by REFERENCE's want must fail; one whose subject did not run here is not judged; with INJECT (linux:nodeliver,
# RV64I_LINUX_INJECT: rv64i's injected fault) SUBJECT is run again under it on rv64i and that run is the one judged
# a control's stated outcome (fail-open-2-1222, the sweep's item 4): STATUS taken by OUTCOME's `timeout` (124) or `exit:N`, joined by `|`
control_outcome() { local o; for o in ${2//|/ }; do case $o in timeout) [ "$1" = 124 ] && return 0 ;; exit:[0-9]*) [ "$1" = "${o#exit:}" ] && return 0 ;; esac; done; return 1; }
for cf in "$root/test/asm/controls-rv64i-go-tools.txt" "$root/test/asm/controls-rv64i-go.txt"; do
  [ -f "$cf" ] || continue
  while read -r id subj ref inj out; do
    case $id in ''|'#'*) continue ;; esac
    case $ran in *" ${subj%%/*} "*) ;; *) continue ;; esac
    case $subj in
      */*) # a tool's run: NAME/RUN's out, err, status and files' digests (their names aside) judged by REF's (NAME/RUN) want
        sf=$gw/${subj%%/*}/$csi/.out/${subj#*/} rf=$td/${ref%%/*}/want/${ref#*/}
        [ -f "$rf.status" ] || { echo "FAIL: control $id: its reference $ref has no recorded run: nothing is judged"; bad=1; continue; }
        [ -f "$sf.status" ] || { echo "FAIL: control $id: $subj did not run"; bad=1; continue; }
        if cmp -s "$sf.out" "$rf.out" && cmp -s "$sf.err" "$rf.err" && cmp -s "$sf.status" "$rf.status" &&
           [ "$(cut -c1-64 "$sf.files")" = "$(cut -c1-64 "$rf.files")" ]; then
          echo "FAIL: control $id: $subj's run passes as $ref"; bad=1
        else echo "control $id: fails as it must ($subj's $csi run judged by $ref's output)"; fi
        continue ;;
    esac
    [ -f "$td/$ref/want.txt" ] || { echo "FAIL: control $id: its reference $ref has no want.txt: nothing is judged"; bad=1; continue; }
    so=$gw/$subj/$csi.out
    if [ -n "${inj:-}" ]; then
      [ -n "$nonly" ] && continue
      so=$gw/$subj/rv64i.inject.out ist=0
      (cd "$gw/$subj" && RV64I_LINUX_INJECT=${inj#linux:} timeout "${RV64I_CONTROL_TIMEOUT:-60}" "$rv64i_exe" run "./$subj.rv64i" > rv64i.inject.out 2> rv64i.inject.err) || ist=$?
      if ! control_outcome "$ist" "${out:-}"; then
        echo "FAIL: control $id: $subj's run under $inj ended with status $ist, not its stated outcome ${out:-(none stated)}"; bad=1; continue
      fi
    fi
    [ -f "$so" ] || continue   # (not built: failed by name above; or riscv64 machine code under --native-only)
    if cmp -s "$so" "$td/$ref/want.txt"; then echo "FAIL: control $id: $subj's $csi run${inj:+ under $inj} passes as $ref"; bad=1
    else echo "control $id: fails as it must ($subj's $csi run${inj:+ under $inj} judged by $ref's output${inj:+, status $ist as stated: $out})"; fi
  done < "$cf"
done
# RV9+'s safety rule (doc/asm/RISCV64-SURVEY.md, "As built: RV9+, processes and speed"): a guest never runs a host binary. procs's
# guard mode executes a path: an x86-64 executable of the host, a #! script and a file of no format must each be ENOEXEC, never run
# (the script's marker file stays absent); its negative control, procs itself, a riscv64 executable, must run (its child's exit 7)
case $ran in *" procs "*)
  if [ -z "$nonly" ] && [ -x "$gw/procs/procs.rv64i" ]; then
    g=$gw/procs; rm -f "$g/guard-ran"; printf '#!/bin/sh\necho ran > %s/guard-ran\n' "$g" > "$g/guard.sh"; chmod +x "$g/guard.sh"
    printf 'not an executable\n' > "$g/guard.txt"; chmod +x "$g/guard.txt"
    for p in /bin/true "$g/guard.sh" "$g/guard.txt"; do
      o=$(cd "$g" && timeout 60 "$rv64i_exe" run ./procs.rv64i guard "$p" 2>&1) || true
      if [ "$o" = "guard: fork/exec $p: exec format error" ] && [ ! -e "$g/guard-ran" ]; then echo "rv64i go-check: safety: $p is ENOEXEC, not run"
      else echo "FAIL: rv64i go-check: safety: $p: $o"; bad=1; fi
    done
    o=$(cd "$g" && timeout 60 "$rv64i_exe" run ./procs.rv64i guard ./procs.rv64i 2>&1) || true
    if [ "$o" = "guard: exit status 7" ]; then echo "control safety: fails as it must (./procs.rv64i, a riscv64 executable, runs: $o)"
    else echo "FAIL: control safety: ./procs.rv64i: $o"; bad=1; fi
  fi ;;
esac
# --record-results (RV9): test/asm/rv64i-go-results-riscv64.edn, the rows of this run's programs or tools in place of their earlier
# rows (the programs and the tools are recorded by two runs), from a run on rv64i with no fault
if [ -n "$rres" ]; then
  res=$root/test/asm/rv64i-go-results-riscv64.edn
  if [ $bad != 0 ] || [ -n "$nonly" ]; then echo "FAIL: rv64i go-check: --record-results needs a run on rv64i with no fault"; bad=1
  else
    { [ -f "$res" ] && sed -n 's/^\["\([^"]*\)" :\([a-z-]*\) .*$/\1\t\2/p' "$res" | while IFS=$'\t' read -r id r; do
        x=${id#*/}; x=${x%%/*}; case $ran in *" $x "*) ;; *) printf '%s\t%s\n' "$id" "$r" ;; esac; done
      cat "$gw/rows.txt"; } | LC_ALL=C sort -u > "$gw/rows.all"
    { echo ";; rv64i's Go programs and Go's tools (bin/rv64i go-check --record-results, go-check --tools --record-results;"
      echo ";; bin/lib/rv64i/go-check.bash; doc/asm/RISCV64-SURVEY.md, \"As built: RV7, the Linux layer\", \"As built: RV8, the preparation\","
      echo ";; \"As built: RV9\"): each program of test/asm/rv64i-go/ built for linux/riscv64 by TamaGo's go and run on rv64i to its end,"
      echo ";; judged by its own output (go/NAME: NAME/want.txt, status 0), and each run of Go's tools built for linux/riscv64 on rv64i"
      echo ";; (tools/TOOL/RUN: its output, errors, status and files' digests byte for byte NAME/want/'s, the amd64 builds' native runs):"
      echo ";; :pass, else a class of test/asm/divergences-rv64i.edn. Written by the check, never by hand. Read with the Clojure reader."
      echo "["
      awk -F'\t' '{printf "[\"%s\" :%s \"\"]\n", $1, $2}' "$gw/rows.all"
      echo "]"; } > "$res"
    echo "rv64i go-check: recorded test/asm/rv64i-go-results-riscv64.edn ($(wc -l < "$gw/rows.txt" | tr -d ' ') rows of this run)"
  fi
fi
# what this host or --native-only leaves is said for the gate to show (2027-01-01)
unjudged=; [ -n "$native" ] || unjudged=native-side
if [ -n "$nonly" ]; then for n in "${names[@]}"; do if [ -f "$td/$n/riscv64-only" ]; then unjudged+="${unjudged:+ }riscv64-code"; break; fi; done; fi
if [ -n "$unjudged" ]; then . "$root/bin/lib/not-judged.bash" && not_judged rv64i-go-check "native-side riscv64-code" "$unjudged" || bad=1; fi
[ $bad = 0 ] || { echo "FAIL: rv64i go-check"; exit 1; }
echo "rv64i go-check: ok"
