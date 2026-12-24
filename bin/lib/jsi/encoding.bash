# bin/jsi encoding fetch|pins|gen|check (JS11.4's encoding bucket; the user's go-ahead of 2026-12-12): the WHATWG Encoding
# Standard's labels and the indexes its decoders read, go/arbace/js/whatwg/encoding-indexes.txt, written by tools/whatwgenc
# (built by TamaGo's go alone) from github.com/whatwg/encoding at the commit tools/js/whatwg-encoding.sha256 pins, its files
# fetched into the main checkout's .tmp/whatwg-encoding/COMMIT (a worktree's and the clean clone's too; ARBACE_WHATWG_ENCODING
# names another directory). Sourced by bin/jsi with its root and the verb's arguments; corpora.bash sourced first.
#
#   fetch   (by hand: the network) the commit fetched shallow (git) into a scratch repository beside the directory, each pinned
#           file written into it and checked against its SHA-256; a file that holds is kept, the scratch repository removed
#   pins    the pinned files in the directory checked against the pin (no network)
#   gen     the pins checked, then the file written
#   check   [--work DIR] the pins checked, the file written into the work (default .tmp/jsi/encoding) and compared with the
#           committed one byte for byte, with the generator's negative control (index jis0208's first entry changed must change
#           the file)
#
# Memory: the generator a few tens of MB.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

enc_pin=$root/tools/js/whatwg-encoding.sha256
enc_out=$root/go/arbace/js/whatwg/encoding-indexes.txt

enc_commit() { sed -n 's/^# commit: \([0-9a-f]\{40\}\)$/\1/p' "$enc_pin"; }
enc_repo() { sed -n 's/^# repo: \(.*\)$/\1/p' "$enc_pin"; }

# enc_dir: ARBACE_WHATWG_ENCODING, else the main checkout's .tmp/whatwg-encoding/COMMIT
enc_dir() {
  if [ -n "${ARBACE_WHATWG_ENCODING:-}" ]; then echo "$ARBACE_WHATWG_ENCODING"; return; fi
  case $root in
    */.tmp/worktrees/*|*/.tmp/gate-clean/*) echo "${root%%/.tmp/*}/.tmp/whatwg-encoding/$(enc_commit)" ;;
    *) echo "$root/.tmp/whatwg-encoding/$(enc_commit)" ;;
  esac
}

# enc_pins_check DIR: every pinned file in DIR with its SHA-256
enc_pins_check() {
  local d=$1 h p got n=0 bad=0
  while read -r h p; do
    n=$((n + 1))
    if [ ! -f "$d/$p" ]; then echo "jsi encoding: $d/$p is missing (bin/jsi encoding fetch)" >&2; bad=1; continue; fi
    got=$(sha256sum < "$d/$p" | cut -c1-64)
    [ "$got" = "$h" ] || { echo "jsi encoding: $d/$p is not the pin's (sha256 $got, pinned $h)" >&2; bad=1; }
  done < <(grep -v '^#' "$enc_pin")
  [ "$n" -gt 0 ] || { echo "jsi encoding: $enc_pin pins no file" >&2; return 1; }
  return $bad
}

enc_fetch() {
  local d=$1 c g h p got status=0
  c=$(enc_commit); [ -n "$c" ] || { echo "jsi encoding: no commit in $enc_pin" >&2; return 1; }
  mkdir -p "$d" || return 1
  if enc_pins_check "$d" 2> /dev/null; then echo "jsi encoding fetch: $d holds the pin"; return 0; fi
  g=$d.git.part; rm -rf "$g"
  git init -q --bare "$g" && git -C "$g" fetch -q --depth 1 "$(enc_repo)" "$c" || { echo "jsi encoding fetch: git fetch of $c failed" >&2; rm -rf "$g"; return 1; }
  while read -r h p; do
    git -C "$g" show "$c:$p" > "$d/$p.part" || { rm -f "$d/$p.part"; status=1; continue; }
    got=$(sha256sum < "$d/$p.part" | cut -c1-64)
    if [ "$got" = "$h" ]; then mv "$d/$p.part" "$d/$p"; else
      echo "jsi encoding fetch: $p at $c is not the pin (sha256 $got, pinned $h): not kept" >&2; rm -f "$d/$p.part"; status=1
    fi
  done < <(grep -v '^#' "$enc_pin")
  rm -rf "$g"
  [ $status = 0 ] && echo "jsi encoding fetch: $(grep -vc '^#' "$enc_pin") files in $d, as pinned" || echo "jsi encoding fetch: FAILED" >&2
  return $status
}

# enc_tool: tools/whatwgenc built when its sources changed; prints its path
enc_tool() {
  local goroot dir=$root/.tmp/jsi/whatwgenc key
  goroot=$(jscorp_goroot)
  key=$(cat "$root"/tools/whatwgenc/*.go "$root/tools/whatwgenc/go.mod" "$goroot/VERSION" | sha256sum | cut -c1-64)
  mkdir -p "$dir"
  if [ ! -x "$dir/whatwgenc" ] || [ "$(cat "$dir/key" 2> /dev/null)" != "$key" ]; then
    # built under a name of this build's own and moved into place by one rename (bin/lib/atomic-build.bash: two builds at once
    # shared whatwgenc.new); the key removed first, written last
    . "$root/bin/lib/atomic-build.bash" || return 1
    enc_go() { (cd "$root/tools/whatwgenc" && env -u GOOS -u GOARCH GOROOT="$goroot" GOFLAGS= GOTOOLCHAIN=local GOWORK=off CGO_ENABLED=0 \
       GOCACHE="${GOCACHE:-$dir/gocache}" "$goroot/bin/go" build -trimpath -o "$1" .) >&2; }
    rm -f "$dir/key"; ab_build "$dir/whatwgenc" enc_go || return 1; echo "$key" > "$dir/key"
  fi
  echo "$dir/whatwgenc"
}

enc_main() {
  local verb=${1:-} work=$root/.tmp/jsi/encoding d tool status=0
  [ $# -gt 0 ] && shift
  while [ $# -gt 0 ]; do
    case $1 in
      --work) work=$2; shift ;;
      *) echo "jsi encoding: unknown argument $1" >&2; exit 2 ;;
    esac
    shift
  done
  d=$(enc_dir)
  case $verb in
    fetch) enc_fetch "$d"; return ;;
    pins) enc_pins_check "$d" && echo "jsi encoding pins: $d holds $enc_pin's files"; return ;;
    gen|check) ;;
    *) echo "jsi encoding: fetch, pins, gen or check" >&2; exit 2 ;;
  esac
  enc_pins_check "$d" || exit 1
  tool=$(enc_tool) || exit 1
  case $verb in
    gen) "$tool" "$d" "$(enc_commit)" "$enc_out" && echo "jsi encoding gen: $enc_out ($(wc -c < "$enc_out") bytes)" ;;
    check)
      jsi_work_clear "$work" || return 2; mkdir -p "$work"
      "$tool" "$d" "$(enc_commit)" "$work/encoding-indexes.txt" || exit 1
      if cmp -s "$work/encoding-indexes.txt" "$enc_out"; then echo "jsi encoding check: $enc_out is the generation, byte for byte"
      else echo "jsi encoding check: $enc_out differs from the generation ($work/encoding-indexes.txt)"; status=1; fi
      "$tool" "$d" "$(enc_commit)" "$work/control.txt" control || exit 1
      if cmp -s "$work/control.txt" "$enc_out"; then
        echo "jsi encoding check: the control (index jis0208's first entry changed) generated the committed file: the check does not see the indexes"
        status=1
      else echo "jsi encoding check: the control (index jis0208's first entry changed) differs, as it must"; fi
      [ $status = 0 ] && echo "jsi encoding check: held" || echo "jsi encoding check: FAILED"
      return $status ;;
  esac
}

enc_main "$@"
