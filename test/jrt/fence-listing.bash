#!/bin/bash
# jrt's fences as gc compiles them (vh-fence-1224, doc/core/BACKEND-PILOT.md §31.6 and AOR-2 of §31.7): Unsafe's four fences and
# VarHandle's (VhFence) are one function, fullFence (go/arbace/jrt/unsafe.ae), an atomic store of a word then an atomic load of it.
# The rows:
#   - every fence of unsafe.ae and varhandle.ae calls fullFence, and no atomic Add of fence is left;
#   - fullFence's own form, taken from unsafe.ae into a package of its own, printed by repr/go and built by TamaGo's gc
#     (ARBACE_GOROOT, CGO_ENABLED=0), listed by `go tool objdump`: on arm64 its memory instructions are STLRW then LDARW, on
#     amd64 XCHGL then MOVL, both as its own function (taken as a value, ff) and inlined into its caller (main); never LDADDAL, LDAXR, STLXR or
#     LOCK XADD, whose loop without LSE lets a later load pass an earlier store;
#   - the mutant add (fullFence's body the old `(.Add fence 0)`) fails the listing's rows.
# Usage: test/jrt/fence-listing.bash. Works in a directory of its own under $TMPDIR (mktemp -d), Go's build cache inside it,
# removed at the end, kept and named when a row fails. Light: two small builds for each architecture, one print.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/core/ask.bash" # out_has
cd "$root" || exit 1
goroot=${ARBACE_GOROOT:-}
[ -n "$goroot" ] && [ -x "$goroot/bin/go" ] || { echo "fence-listing: ARBACE_GOROOT names no Go toolchain (TamaGo's)" >&2; exit 2; }
w=$(mktemp -d "$TMPDIR/fence-listing.XXXXXX") || exit 1; n=0 bad=0
trap 'if [ "$bad" = 0 ]; then rm -rf "${w:?}"; else echo "fence-listing: kept $w" >&2; fi' EXIT
row() { n=$((n + 1)); if [ "$1" = ok ]; then echo "   ok   $2"; else echo "   FAIL $2"; bad=$((bad + 1)); fi; }

u=go/arbace/jrt/unsafe.ae v=go/arbace/jrt/varhandle.ae
if grep -q '(\.Add fence 0)' "$u" "$v"; then row bad "an atomic Add of fence is left: $(grep -n '(\.Add fence 0)' "$u" "$v" | head -1)"
else row ok "no atomic Add of fence in unsafe.ae and varhandle.ae"; fi
for m in StoreFence__V LoadFence__V StoreStoreFence__V FullFence__V; do
  if grep -q "^(go/method $m .*(fullFence))\$" "$u"; then row ok "Unsafe's $m is fullFence"; else row bad "Unsafe's $m is not (fullFence)"; fi
done
if out_has '^  (fullFence))$' -- sed -n '/^(go\/func VhFence$/,/^$/p' "$v"; then row ok "VhFence is fullFence"; else row bad "VhFence is not (fullFence)"; fi

# fullFence's form: from its head to the blank line after it
form=$(sed -n '/^(go\/func fullFence$/,/^$/p' "$u")
[ -n "$form" ] || { row bad "no (go/func fullFence in $u"; echo "fence-listing: $n rows, $bad failed"; exit 1; }

# listing MUTANT: the package built and listed for both architectures, its rows (the mutant's expected to fail)
listing() {
  local mut=$1 d=$w/$1 f=$form
  [ "$mut" = add ] && f=$(printf '%s\n' "$form" | sed -e '/^  (\.Store fence 0)$/d' -e 's/^  (\.Load fence))$/  (.Add fence 0))/')
  mkdir -p "$d/forms/go/fence" "$d/src"
  cat > "$d/forms/go/fence.ae" << 'EOF'
(ns go.fence
  (:require [arbace.go :as go]))

(go/package main
  :path "fence"
  :files ["fence.go"]
  :positions :lines)

(load "fence/fence")
EOF
  {
    printf '%s\n' "(in-ns 'go.fence) (go/file \"fence.go\" :imports [[atomic \"sync/atomic\"]])" ""
    printf '%s\n' "(go/var ^{:tag atomic/Int32} fence)" ""
    printf '%s\n' "$f" ""
    printf '%s\n' "(go/var ff fullFence)" "" "(go/func main [] (fullFence) (ff))"
  } > "$d/forms/go/fence/fence.ae"
  if ! bin/repr-go print "$d/forms/go/fence.ae" "$d/src" > "$d/print.log" 2>&1; then
    row bad "$mut: repr/go's print: $(tail -1 "$d/print.log")"; return
  fi
  printf 'module fence\n\ngo 1.27\n' > "$d/src/go.mod"
  local arch inl
  for arch in arm64 amd64; do
    local b=$d/$arch
    if ! ( cd "$d/src" && GOROOT=$goroot GOTOOLCHAIN=local GOFLAGS= GOARCH=$arch GOOS=linux CGO_ENABLED=0 GOCACHE=$w/cache \
             "$goroot/bin/go" build -o "$b" . ) > "$b.build.log" 2>&1; then
      row bad "$mut $arch: gc's build: $(tail -1 "$b.build.log")"; continue
    fi
    for inl in own inlined; do
      local o=$b-$inl sym='main\.fullFence$'
      [ "$inl" = inlined ] && sym='main\.main$'
      GOROOT=$goroot "$goroot/bin/go" tool objdump -s "$sym" "$b" > "$o.list" 2>&1
      # the memory instructions of the listing, in order
      local got
      got=$(awk '{print $4, $5}' "$o.list" | grep -E '^(STLRW|LDARW|LDADDALW|LDAXRW|STLXRW|XCHGL|LOCK|MOVL) ' | grep -v '^MOVL \$' | awk '{print $1}' | tr '\n' ' ')
      local want="STLRW LDARW "
      [ "$arch" = amd64 ] && want="XCHGL MOVL "
      if [ "$mut" = - ]; then
        if [ "$got" = "$want" ]; then row ok "$arch $inl: fullFence is ${want% }"; else row bad "$arch $inl: fullFence is ${got:-nothing}, not ${want% }"; fi
      elif [ "$got" != "$want" ] && [ -n "$got" ]; then row ok "mutant $mut: caught, $arch $inl ${got% }"
      else row bad "mutant $mut: $arch $inl ${got:-nothing}"; fi
    done
  done
}
listing -
listing add
echo "fence-listing: $n rows, $bad failed ($w)"
[ "$bad" = 0 ]
