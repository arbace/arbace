# bin/jsi fma-check [--record] (queue 675; 674-Q4 (b)): jsi's floating point V8's on every host, as si's, pyi's and oi's fma-check
# hold theirs. Math's functions and ** are arbace/js/jsmath's (the pinned V8's: llvm-libc's correctly rounded functions, its atan
# and atan2, V8's fdlibm acosh, asinh and atanh, musl's pow behind V8's math::pow, Math.hypot's Torque builtin), and no product
# of jsi's own Go fuses with a sum:
#   - tools/fmacheck over every package of jsi's print (go/arbace/js, jsi and libm as bin/jsi build prints them): every
#     floating-point product a conversion of itself;
#   - its negative control: NumberBinary's float64(x * y) (go/arbace/js/rt/ops_oper.ae, JavaScript's *) unconverted in a copy,
#     which fmacheck must find;
#   - jsi's executable disassembled: no FMA instruction in a function of arbace/js, arbace/jsi or arbace/libm (JavaScript has
#     no fma; on amd64 at GOAMD64=v1 there is none to find, the count is arm64's);
#   - the Bun driver's (bin/lib/jsi/bun.bash, built when its key changed; slice 5's coverage widened to js/bun, the user's ruling
#     of 2026-12-17): tools/fmacheck over its print's arbace/js/bun packages and arbace/jsi/bun, its negative control (the
#     Getrusage time conversion of js/bun's process.go unconverted in a copy, which fmacheck must find), and the driver's
#     executable disassembled as jsi's;
#   - test/js/fma/math-bits.js run by jsi (--zone utc) equal to math-bits.out, and math-bits-derive.go.txt's output over
#     arbace/js/jsmath equal to it too.
# --record (the oracle tier, x86-64 only: Chromium's arm64 build fuses llvm-libc's atan and atan2) first writes math-bits.out
# from the pinned Chromium headless shell's run of the fixture (bin/lib/jsi/chromium-pin.bash), the page's print lines.
# Sourced by bin/jsi after corpora.bash, build.bash, tools.bash and jsi/bun.bash.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_fma_die() { echo "fma-check: $*" >&2; exit 1; }

# jsi_fma_record OUT: the fixture run by the pinned Chromium headless shell, its print lines (and "completed") into OUT
jsi_fma_record() {
  local out=$1 d=$jsi_dir/fma/record fx=$root/test/js/fma/math-bits.js
  [ "$(uname -m)" = x86_64 ] || jsi_fma_die "--record: the reference is Chromium's x86-64 build (this host is $(uname -m))"
  . "$root/bin/lib/jsi/chromium-pin.bash"
  chromium_pin_env
  chromium_pin_have || jsi_fma_die "--record: no Chromium at the pin ($(chromium_pin_why); bin/jsi chromium fetch, take)"
  rm -rf "$d"; mkdir -p "$d/home"
  { printf '<!DOCTYPE html><html><body><pre id="o"></pre><script>\n'
    printf 'function print(s) { document.getElementById("o").textContent += s + "\\n"; }\n'
    cat "$fx"; printf '\nprint("completed");\n</script></body></html>\n'; } > "$d/page.html"
  HOME=$d/home "$ARBACE_CHROMIUM" --headless --no-sandbox --disable-gpu --no-first-run --dump-dom "file://$d/page.html" > "$d/dom.html" 2> "$d/chromium.err" \
    || jsi_fma_die "--record: Chromium failed ($d/chromium.err)"
  sed -n '/<pre id="o">/,/<\/pre>/p' "$d/dom.html" | sed -e 's/.*<pre id="o">//' -e 's/<\/pre>.*//' \
    | sed -e 's/&lt;/</g' -e 's/&gt;/>/g' -e 's/&amp;/\&/g' | sed '/^$/d' > "$out.new"
  [ "$(tail -1 "$out.new")" = completed ] || jsi_fma_die "--record: the page did not complete ($d/dom.html)"
  mv "$out.new" "$out"
  echo "fma-check: $out recorded from Chromium $(chromium_pin_version)'s run ($(wc -l < "$out") lines)"
}

# jsi_fma_objdump GO EXE MOD OUT: EXE's FMA instructions (objdump's FILE:LINE, counted into OUT) in its arbace/js, arbace/jsi
# and arbace/libm functions, none allowed but at a line of MOD's print that calls math.FMA (those in $fma_allowed); else dies
jsi_fma_objdump() {
  local go=$1 exe=$2 mod=$3 out=$4 n e f file line src bad=0
  fma_allowed=""
  "$go/bin/go" tool objdump -s '^arbace/(js|jsi|libm)[./]' "$exe" | grep -iE '\b(V?FN?M(ADD|SUB)[0-9A-Z]*)\b' | awk '{print $1}' \
    | sort | uniq -c > "$out" || true
  while read -r n e; do
    file=${e%:*}; line=${e##*:}; src=""
    # objdump names the file alone: its line in whichever of the print's files of that name calls math.FMA
    for f in $(find "$mod" -name "$(basename "$file")"); do
      [ -n "$src" ] && [[ $src == *math.FMA\(* ]] || src=$(sed -n "${line}p" "$f")
    done
    if [[ $src == *math.FMA\(* ]]; then fma_allowed+=" $e ($n)"; else echo "fma-check: $n fused instructions at $e: $src" >&2; bad=1; fi
  done < "$out"
  [ $bad = 0 ] || jsi_fma_die "fused multiply-adds in $exe's arbace/js, arbace/jsi and arbace/libm functions ($out)"
}

# jsi_fma_bun GO D: the Bun driver's own packages (js/bun's, whose time conversions slice 5 left fused, and the driver's):
# fmacheck over the print of bin/lib/jsi/bun.bash's build, its control, and the driver's FMA instructions
jsi_fma_bun() {
  local go=$1 d=$2/bun bmod=$bun_dir/print/mod bexe p n bpkgs
  bun_build || jsi_fma_die "building the Bun driver (bin/lib/jsi/bun.bash)"
  bexe=$(bun_exe)
  [ -d "$bmod/js/bun" ] && [ -d "$bmod/jsi/bun" ] || jsi_fma_die "the Bun driver's print ($bmod) lacks arbace/js/bun or arbace/jsi/bun"
  rm -rf "$d"; mkdir -p "$d/control/js"
  bpkgs=$(cd "$bmod" && GOROOT=$go GOOS=linux GOARCH=amd64 CGO_ENABLED=0 GOTOOLCHAIN=local GOFLAGS= GOWORK=off GOPROXY=off \
    "$go/bin/go" list ./js/bun/... ./jsi/bun/...) || jsi_fma_die "go list in $bmod"
  n=0
  for p in $bpkgs; do
    (cd "$bmod" && GOROOT=$go GOFLAGS= GOWORK=off GOPROXY=off "$2/fmacheck" "./${p#arbace/}") > "$d/fmacheck.log" 2>&1 \
      || { cat "$d/fmacheck.log" >&2; jsi_fma_die "a product of $p may fuse (tools/fmacheck -w on the printed Go, read back)"; }
    n=$((n + 1))
  done
  # the control: process.go's Getrusage conversion, float64(t.Sec)*1000000.0 + float64(t.Usec), unconverted must be found
  printf 'module arbace\n\ngo 1.27\n' > "$d/control/go.mod"
  for p in "$bmod"/*/; do p=$(basename "$p"); [ "$p" = js ] || ln -s "$bmod/$p" "$d/control/$p"; done
  for p in "$bmod"/js/*; do [ "$(basename "$p")" = bun ] || ln -s "$p" "$d/control/js/"; done
  mkdir -p "$d/control/js/bun"
  for p in "$bmod"/js/bun/*; do ln -s "$p" "$d/control/js/bun/"; done
  rm "$d/control/js/bun/process.go"
  sed 's/^\(\t*return \)float64(float64(t\.Sec)\*1000000\.0) + float64(t\.Usec)$/\1float64(t.Sec)*1000000.0 + float64(t.Usec)/' \
    "$bmod/js/bun/process.go" > "$d/control/js/bun/process.go"
  cmp -s "$d/control/js/bun/process.go" "$bmod/js/bun/process.go" && jsi_fma_die "the Bun control's change was not made (process.go)"
  if (cd "$d/control" && GOROOT=$go GOFLAGS= GOWORK=off GOPROXY=off "$2/fmacheck" ./js/bun > "$d/control.log" 2>&1); then
    jsi_fma_die "the Bun control passed: fmacheck did not find process.go's unconverted product"; fi
  grep -q 'process.go:.*float64(t\.Sec)\*1000000\.0$' "$d/control.log" || jsi_fma_die "the Bun control failed otherwise ($d/control.log)"
  echo "fma-check: the Bun control (process.go's time conversion unconverted) found by fmacheck, as it must"
  jsi_fma_objdump "$go" "$bexe" "$bmod" "$d/fma.txt"
  echo "fma-check: tools/fmacheck finds every product of the Bun driver's $n packages (js/bun's, jsi/bun) converted; $(basename "$bexe") has no FMA instruction in arbace/js, arbace/jsi and arbace/libm functions${fma_allowed:+ but at math.FMA lines:$fma_allowed}"
}

jsi_fma_check() {
  local go mod=$jsi_dir/print/mod d=$jsi_dir/fma p n
  local want=$root/test/js/fma/math-bits.out
  go=$(jscorp_goroot)
  case "${1:-}" in
    --record) jsi_fma_record "$want" ;;
    "") ;;
    *) echo "usage: bin/jsi fma-check [--record]" >&2; exit 2 ;;
  esac
  jsi_build
  local exe; exe=$(jsi_exe)
  [ -d "$mod/js/jsmath" ] && [ -d "$mod/libm" ] || jsi_fma_die "jsi's print ($mod) lacks arbace/js/jsmath or arbace/libm"
  rm -rf "$d"; mkdir -p "$d/control" "$d/derive/js"
  (cd "$root/tools/fmacheck" && GOROOT=$go GOCACHE=${JSI_GOCACHE:-${GOCACHE:-$jsi_dir/gocache}} CGO_ENABLED=0 GOTOOLCHAIN=local \
     GOENV=off GOFLAGS= GOWORK=off "$go/bin/go" build -o "$d/fmacheck" .) || jsi_fma_die "building tools/fmacheck"
  # every package of the print: products converted
  local pkgs; pkgs=$(cd "$mod" && GOROOT=$go GOOS=linux GOARCH=amd64 CGO_ENABLED=0 GOTOOLCHAIN=local GOFLAGS= GOWORK=off GOPROXY=off \
    "$go/bin/go" list ./...) || jsi_fma_die "go list in $mod"
  n=0
  for p in $pkgs; do
    (cd "$mod" && GOROOT=$go GOFLAGS= GOWORK=off GOPROXY=off "$d/fmacheck" "./${p#arbace/}") > "$d/fmacheck.log" 2>&1 \
      || { cat "$d/fmacheck.log" >&2; jsi_fma_die "a product of $p may fuse (tools/fmacheck -w on the printed Go, read back)"; }
    n=$((n + 1))
  done
  # the control: NumberBinary's float64(x * y) as x * y must be found
  printf 'module arbace\n\ngo 1.27\n' > "$d/control/go.mod"
  for p in "$mod"/*/; do p=$(basename "$p"); [ "$p" = js ] || ln -s "$mod/$p" "$d/control/$p"; done
  mkdir -p "$d/control/js"
  for p in "$mod"/js/*; do [ "$(basename "$p")" = rt ] || ln -s "$p" "$d/control/js/"; done
  cp -r "$mod/js/rt" "$d/control/js/rt"
  sed -i 's/^\t\treturn float64(x \* y)$/\t\treturn x * y/' "$d/control/js/rt/ops_oper.go"
  cmp -s "$d/control/js/rt/ops_oper.go" "$mod/js/rt/ops_oper.go" && jsi_fma_die "the control's change was not made (ops_oper.go)"
  if (cd "$d/control" && GOROOT=$go GOFLAGS= GOWORK=off GOPROXY=off "$d/fmacheck" ./js/rt > "$d/control.log" 2>&1); then
    jsi_fma_die "the control passed: fmacheck did not find NumberBinary's unconverted product"; fi
  grep -q 'ops_oper.go:.*x \* y$' "$d/control.log" || jsi_fma_die "the control failed otherwise ($d/control.log)"
  echo "fma-check: the control (NumberBinary's product unconverted) found by fmacheck, as it must"
  jsi_fma_objdump "$go" "$exe" "$mod" "$d/fma.txt"
  echo "fma-check: tools/fmacheck finds every product of jsi's $(echo $pkgs | wc -w) packages converted; $(basename "$exe") has no FMA instruction in their functions${fma_allowed:+ but at math.FMA lines:$fma_allowed}"
  jsi_fma_bun "$go" "$d"
  # the fixture: the derivation and jsi's run each equal to math-bits.out
  printf 'module arbace\n\ngo 1.27\n' > "$d/derive/go.mod"
  ln -s "$mod/js/jsmath" "$d/derive/js/jsmath"; ln -s "$mod/libm" "$d/derive/libm"
  cp "$root/test/js/fma/math-bits-derive.go.txt" "$d/derive/main.go"
  (cd "$d/derive" && GOROOT=$go GOCACHE=${JSI_GOCACHE:-${GOCACHE:-$jsi_dir/gocache}} CGO_ENABLED=0 GOTOOLCHAIN=local GOENV=off GOFLAGS= \
     GOWORK=off GOPROXY=off "$go/bin/go" run .) > "$d/derived.out" || jsi_fma_die "the derivation did not run"
  cmp -s "$want" "$d/derived.out" || { diff "$want" "$d/derived.out" | head -10 >&2; jsi_fma_die "math-bits-derive.go.txt's output differs from math-bits.out"; }
  (cd "$root" && ulimit -v 4194304 && "$exe" run --zone utc test/js/fma/math-bits.js) > "$d/run.out" 2>&1 || true
  if ! cmp -s "$want" "$d/run.out"; then
    diff "$want" "$d/run.out" | head -20 >&2
    jsi_fma_die "test/js/fma/math-bits.js on jsi differs from math-bits.out in $(diff "$want" "$d/run.out" | grep -c '^>') lines"
  fi
  echo "fma-check: test/js/fma/math-bits.js on jsi prints math-bits.out, $(wc -l < "$want") lines, as the derivation does"
}
