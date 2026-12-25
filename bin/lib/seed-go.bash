# The Go-source seed of the bootstrap (doc/STANDALONE-NOTES.md, "S4: the Go-source seed"; the
# standalone survey's D3): Arbace's Go program as j2g and repr/go print it, the module that
# bin/arbace-go --build compiles, packed into one deterministic archive pinned by its SHA-256.
# Sourced by bin/seed, with $root set to the repository root. Defines:
#
#   seed_go_make ARCHIVE [committed]
#                           pack the last bin/arbace-go --build of this checkout (its host
#                           architecture's work module, the patched runtime of bin/jrt overlay,
#                           j2g's list of namespaces, the version map) into ARCHIVE; committed: the
#                           seed to pin (bin/seed --make with no ARCHIVE), a G3 the fixpoint vouched for
#   seed_go_build ARCHIVE OUT ARCH...
#                           stage 0: unpack ARCHIVE into OUT/src and build OUT/<arch>/arbace with
#                           Go's toolchain ($ARBACE_GOROOT, the version the seed names), as
#                           bin/arbace-go --build links its executables
#   seed_go_scan EXE        gc's narrow spills read back wide in EXE (bin/narrowspill): status 1 on a shape that is a
#                           miscompile (shuffle, split) and when the scan cannot judge; shape sign is printed alone
#   seed_go_tar DIR         the deterministic tar of DIR's arbace-seed-go/ on standard output
#   seed_go_pin_file        the seed's pin (one sha256sum line): $ARBACE_SEED_PIN, else ARBACE_SEED_GO's .sha256 beside it
#                           when that is set and has one, else seed/arbace-seed-go.tar.xz.sha256
#   seed_go_url_file        where the seed is fetched from: $ARBACE_SEED_URLS, else seed/arbace-seed-go.tar.xz.url
#   seed_go_cache           the seeds fetched by pin: $ARBACE_SEED_CACHE, else the main checkout's .tmp/seeds (SHA256.tar.xz),
#                           shared by its worktrees and its clean runs' clones (as jdk26u's tree is)
#   seed_go_archive [--fetch]
#                           the seed's archive (GG1, doc/GREAT-GREAT-SURVEY.md, GGS3-GGS9): $ARBACE_SEED_GO when set, else
#                           the cache's SHA256.tar.xz of the pin; with --fetch, when the cache lacks it and ARBACE_SEED_OFFLINE
#                           is not 1, fetched from the .url file's places in order (a mirror line, the Mac's bare repository's
#                           orphan branch seeds; a URL line, a GitHub release asset), only bytes of the pinned SHA-256 kept
#   seed_go_exes_write, seed_go_exes_check, seed_go_exes_whole
#                           the digests of the executables a stage 0's or a gate build's directory holds, and of what else a
#                           gate build is used for (DIR/exes.sha256)
#   seed_go_host_whole EXE  the same, whole, of the directory EXE (DIR/ARCH/arbace) stands in, when it has them
#   seed_go_list DIR PREFIX [real]
#                           every directory and file of DIR with its kind, mode and SHA-256; a link or another kind refused by name
#   seed_go_archive_list DIR OVERLAY
#                           that list of all that bin/seed --make packs of the build DIR: the fixpoint writes it (DIR/seed.list)
#   seed_go_env_clear       env's words that take the caller's GO* and CGO_* variables from a call of the pinned toolchain
#   seed_go_tools_check GOROOT PIN
#                           the toolchain's own executables unchanged on this host since they were first seen under this pin
#
# The archive (SA2): a POSIX tar, its members sorted by name, mtime 0, owner and group 0,
# modes 0644 and 0755, no atime or ctime, compressed by xz -9e with one thread (one block).
# Inside, arbace-seed-go/:
#   SEED.edn         what the seed is: its format, the version map linked into the executable,
#                    Go's version, the build's settings, what made it (read with read)
#   mod/             the module arbace, as bin/build-go --line-file printed it: go.mod,
#                    arbace/cmd/arbace (main, the image's types, the embedded namespaces' sources
#                    res/), arbace/lang (j2g's translation of Clojure's runtime), arbace/jrt (jrt's
#                    hand-written Go and the JDK's classes j2g translated, with their data files),
#                    arbace/x509roots; cmd/arbace/image.bin empty (SA3: the image is prepared by
#                    the built executable, not carried)
#   overlay/runtime/ the Go runtime's files patched by overlay/go (bin/jrt overlay), and
#   overlay/reflect/ reflect's file added by it (goi's run-time named types, GR9a; seeds before it
#                    have none), given to go build through an overlay file written for the
#                    toolchain's GOROOT: overlay/PKG/F.go is GOROOT/src/PKG/F.go
#   namespaces.txt   the embedded namespaces the image prepares (j2g's prog/namespaces.txt)

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
seed_go_top=arbace-seed-go
seed_go_format=1

# the Go toolchain: TamaGo's Go distribution, the one bin/arbace-go builds with (ARBACE_GOROOT)
seed_go_goroot() { echo "${ARBACE_GOROOT:-/root/tamago-go}"; }

# seed_go_pins PIN ARCHS: the identity of a stage 0 built from the seed PIN pins (its .sha256 file) for ARCHS (A[,B]), the line
# bin/seed --build writes into DIR/pins and keeps DIR by (GT3, GTS12 (a), GTS53 (a)): the seed's SHA-256, seed/goroot.sha256's,
# the digest of the scripts that build it (bin/seed, this file, bin/lib/written-env.bash), the toolchain's root, the architectures. No archive is read:
# a kept stage 0 needs none (GG1, GGS6 (a))
seed_go_pins() {
  echo "$(seed_go_want "$1") $(sha256sum < "$root/seed/goroot.sha256" | cut -c1-64) $(cat "$root/bin/seed" "$root/bin/lib/seed-go.bash" "$root/bin/lib/written-env.bash" | sha256sum | cut -c1-64) $(seed_go_goroot) $2"
}

# ---- the executables' digests (seed-audit-1223): DIR/exes.sha256, written when DIR's executables are made, beside the line DIR is
# kept by (a stage 0's pins, a gate build's key): "of LINE", then a line per file, "SHA-256 SIZE FILE", and "end N", their number.
# Until then a cut or overwritten executable under a right pins line was kept, and everything built by it. FILE may be a directory,
# "NAME/": the SHA-256 of its list (seed_go_list) and its files' bytes (a gate build's compiled namespaces and j2g's program)
seed_go_exe_size() { # DIR/FILE: its bytes
  case $1 in */) [ -d "$1" ] && find "$1" -type f -printf '%s\n' | awk '{s += $1} END {print s + 0}' ;; *) stat -L -c %s "$1" 2>&1 ;; esac
}
seed_go_exe_hash() { # DIR/FILE: its SHA-256
  local h
  case $1 in */) h=$(seed_go_list "${1%/}" .) && h=$(sha256sum <<< "$h") ;; *) h=$(sha256sum < "$1") ;; esac && echo "${h%% *}"
}
# seed_go_exes_write DIR LINE FILE...: FILE relative to DIR; through a temporary name; status 1 when one is not there to hash
seed_go_exes_write() {
  local d=$1 of=$2 f h; shift 2
  { echo "of $of"
    for f in "$@"; do h=$(seed_go_exe_hash "$d/$f") && echo "$h $(seed_go_exe_size "$d/$f") $f" || { rm -f "$d/exes.sha256.new"; return 1; }; done
    echo "end $#"
  } > "$d/exes.sha256.new" && mv -f "$d/exes.sha256.new" "$d/exes.sha256" || { echo "bin/seed: $d/exes.sha256 could not be written" >&2; return 1; }
}

# seed_go_exes_check DIR LINE FILE...: the cheap part, for each use (no executable is read): the digests are LINE's, and each FILE
# has the size recorded, which a cut one has not; else prints why, status 1
seed_go_exes_check() {
  local d=$1 of=$2 f size line have; shift 2
  [ -f "$d/exes.sha256" ] || { echo "$d has no exes.sha256 (its executables' digests)"; return 1; }
  IFS= read -r line < "$d/exes.sha256"
  [ "$line" = "of $of" ] || { echo "$d/exes.sha256 belongs to another build (${line#of })"; return 1; }
  for f in "$@"; do
    size=$(awk -v f="$f" 'NR > 1 && $3 == f {print $2}' "$d/exes.sha256")
    [ -n "$size" ] || { echo "$d/exes.sha256 does not name $f"; return 1; }
    have=$(seed_go_exe_size "$d/$f")
    [ "$have" = "$size" ] || { echo "$d/$f is $have bytes, $size when it was made"; return 1; }
  done
}

# seed_go_exes_whole DIR [FILE...]: every file DIR/exes.sha256 names hashed (about 1 s a GB), each FILE among them: once at the start
# of what its result vouches for (bin/arbace-go --gate-build and --fixpoint, bin/seed --make and --verify, a gate run), not at a
# tool's; prints why, 1. A list cut short (its last line, or a byte of it) names fewer files than it says: refused
seed_go_exes_whole() {
  local d=$1 h size f n=0 got end= names=" "; shift
  [ -f "$d/exes.sha256" ] || { echo "$d has no exes.sha256 (its executables' digests)"; return 1; }
  while read -r h size f || [ -n "$h" ]; do
    case $h in of) continue ;; end) end=$size; continue ;; esac
    n=$((n + 1)); names+="$f "; got=$(seed_go_exe_hash "$d/$f") || { echo "$d/$f cannot be read"; return 1; }
    [ "$got" = "$h" ] || { echo "$d/$f is not the $(case $f in */arbace|*/arbace-tests) echo executable ;; *) echo one ;; esac) that was made there: SHA-256 $got, $h when it was made"; return 1; }
  done < "$d/exes.sha256"
  [ $n -gt 0 ] || { echo "$d/exes.sha256 names no executable"; return 1; }
  [ "$end" = $n ] || { echo "$d/exes.sha256 is cut: $n files, ${end:-no number at its end}"; return 1; }
  for f in "$@"; do case $names in *" $f "*) ;; *) echo "$d/exes.sha256 does not name $f"; return 1 ;; esac; done
}

# seed_go_host_whole EXE: a tools' host about to build what is vouched for: DIR/ARCH/arbace of a directory with exes.sha256 hashed
# whole; one that has none (an executable named by hand, ARBACE_HOST_EXE) is said to be taken as it is
seed_go_host_whole() {
  local d why; d=$(dirname "$(dirname "$1")")
  [ -f "$d/exes.sha256" ] || { echo "bin/seed: $1 has no digest beside it: taken as it is" >&2; return 0; }
  why=$(seed_go_exes_whole "$d" "$(basename "$(dirname "$1")")/$(basename "$1")") || { echo "bin/seed: $why; make it again (bin/seed --build --force for a stage 0)" >&2; return 1; }
}

# seed_go_stage0_usable DIR ARCH WANT: bin/lib/host.bash's question in the main checkout, for each tool's start: DIR is a stage 0 of
# the seed WANT and of this checkout's Go pin, its executable whole by the cheap check; else prints why, 1. (Another digest of
# the scripts that built it is no reason here, as before: bin/seed --kept and the gate ask for the whole line)
seed_go_stage0_usable() {
  local d=$1 a=$2 want=$3 line
  [ -x "$d/$a/arbace" ] || { echo "$d has no $a/arbace"; return 1; }
  [ -n "$want" ] && [ "$(cat "$d/seed.sha256" 2>&1)" = "$want" ] || { echo "$d's seed.sha256 is not this seed's"; return 1; }
  line=$(cat "$d/pins" 2>&1) || { echo "$d has no pins"; return 1; }
  set -- $line
  [ "${2:-}" = "$(sha256sum < "$root/seed/goroot.sha256" | cut -c1-64)" ] || { echo "$d was built with another Go toolchain's pin than seed/goroot.sha256"; return 1; }
  seed_go_exes_check "$d" "$line" "$a/arbace"
}

# ---- GG1 (doc/GREAT-GREAT-SURVEY.md §2.2; GGS3-GGS9 (a), the user 2026-12-09): the seed out of git, by its pin. Git keeps the pin
# (seed/arbace-seed-go.tar.xz.sha256, one sha256sum line) and the places to fetch it from (seed/arbace-seed-go.tar.xz.url); the
# bytes are a release asset of GitHub (one release a seed, tag seed-ID, ID the first 8 digits of its SHA-256, asset
# arbace-seed-go.tar.xz), mirrored on the Mac's bare repository's orphan branch seeds (as bin/oracle-records mirrors the oracle
# packs), and cached by SHA-256 in the main checkout's .tmp/seeds.
seed_go_q() { local q=${TMPDIR:-$root/.tmp/tmp}; [ -d "$q" ] || mkdir -p "$q"; echo "$q"; }

# seed_go_main: the main checkout (a worktree's or the clean run's clone's stripped; else git's common directory's)
seed_go_main() {
  local r=$root common
  case $r in
    */.tmp/worktrees/*|*/.tmp/gate-clean/*) echo "${r%%/.tmp/*}" ;;
    *) common=$(cd "$r" && git rev-parse --path-format=absolute --git-common-dir 2>"$(seed_go_q)/seed-main.err")          && [ -d "$common" ] && [ "$(basename "$common")" = .git ] && r=$(dirname "$common")
       echo "$r" ;;
  esac
}
seed_go_cache() { echo "${ARBACE_SEED_CACHE:-$(seed_go_main)/.tmp/seeds}"; }
seed_go_abs() { case $1 in /*) echo "$1" ;; *) echo "$root/$1" ;; esac; }
seed_go_pin_file() {
  if [ -n "${ARBACE_SEED_PIN:-}" ]; then seed_go_abs "$ARBACE_SEED_PIN"; return; fi
  if [ -n "${ARBACE_SEED_GO:-}" ] && [ -f "$(seed_go_abs "$ARBACE_SEED_GO").sha256" ]; then echo "$(seed_go_abs "$ARBACE_SEED_GO").sha256"; return; fi
  echo "$root/seed/arbace-seed-go.tar.xz.sha256"
}
seed_go_url_file() { seed_go_abs "${ARBACE_SEED_URLS:-seed/arbace-seed-go.tar.xz.url}"; }

# seed_go_want PIN: the pin's SHA-256 (its first line not a comment: "<64 hex>  NAME"); status 1 and why on another form
seed_go_want() {
  local l
  [ -f "$1" ] || { echo "bin/seed: no seed pin $1" >&2; return 1; }
  l=$(grep -v '^#' "$1" | awk 'NF {print; exit}')
  printf '%s\n' "$l" | grep -qx '[0-9a-f]\{64\}  [^ ]*' || { echo "bin/seed: $1 is not one sha256sum line (<SHA-256>  <name>): ${l:-empty}" >&2; return 1; }
  echo "${l%% *}"
}

# seed_go_places URLFILE: the places' lines, comments and blanks left out
seed_go_places() { grep -v '^ *#' "$1" | awk 'NF'; }

# seed_go_url_check URLFILE SHA: the .url file's form, each line a place of the seed SHA: "mirror REMOTE BRANCH PATH", PATH naming
# the SHA, or a URL (https, http, file) naming the SHA or its release's tag seed-ID; prints each problem, status 1 on one
seed_go_url_check() {
  local f=$1 sha=$2 st=0 n=0 l
  [ -f "$f" ] || { echo "bin/seed: no places file $f"; return 1; }
  while IFS= read -r l; do
    n=$((n + 1))
    set -- $l
    case $1 in
      mirror) [ $# = 4 ] || { echo "bin/seed: $f: a mirror line is 'mirror REMOTE BRANCH PATH': $l"; st=1; continue; }
              case $4 in *"$sha"*) ;; *) echo "bin/seed: $f: the mirror's $4 is not the seed $sha's"; st=1 ;; esac ;;
      https://*|http://*|file://*)
              [ $# = 1 ] || { echo "bin/seed: $f: a URL line is the URL alone: $l"; st=1; continue; }
              case $1 in *"$sha"*|*"/seed-${sha:0:8}/"*) ;; *) echo "bin/seed: $f: $1 names neither the seed $sha nor its release seed-${sha:0:8}"; st=1 ;; esac ;;
      *) echo "bin/seed: $f: not a place (mirror REMOTE BRANCH PATH, or a URL): $l"; st=1 ;;
    esac
  done < <(seed_go_places "$f")
  [ $n -gt 0 ] || { echo "bin/seed: $f lists no place"; st=1; }
  return $st
}

# seed_go_mirror_url REMOTE: the mirror's repository, ARBACE_SEED_MIRROR when set, else REMOTE as a path or URL, else the main
# checkout's remote of that name (mac: the Mac's bare repository); status 1 for none
seed_go_mirror_url() {
  if [ -n "${ARBACE_SEED_MIRROR:-}" ]; then echo "$ARBACE_SEED_MIRROR"; return 0; fi
  case $1 in */*|*:*) echo "$1" ;; *) git -C "$(seed_go_main)" remote get-url "$1" 2>"$(seed_go_q)/seed-mirror.err" ;; esac
}

# seed_go_mirror_repo: the cache's mirror repository (a bare repository, its branch the place's), made when missing
seed_go_mirror_repo() {
  local m; m=$(seed_go_cache)/mirror.git
  [ -d "$m" ] || { mkdir -p "$(dirname "$m")" && git init -q --bare "$m"; } || return 1
  echo "$m"
}

# seed_go_mirror_get REMOTE BRANCH PATH OUT: the mirror's branch fetched into the cache's mirror repository, PATH's bytes into OUT
seed_go_mirror_get() {
  local url m q; q=$(seed_go_q)
  url=$(seed_go_mirror_url "$1") || { echo "no remote $1 in $(seed_go_main) (ARBACE_SEED_MIRROR names one)"; return 1; }
  m=$(seed_go_mirror_repo) || { echo "no mirror repository"; return 1; }
  GIT_TERMINAL_PROMPT=0 git -C "$m" fetch -q --no-tags "$url" "+refs/heads/$2:refs/heads/$2" 2>"$q/seed-mirror.err" \
    || { echo "$url: no branch $2 ($(tail -1 "$q/seed-mirror.err"))"; return 1; }
  git -C "$m" cat-file blob "$2:$3" > "$4" 2>"$q/seed-mirror.err" || { echo "$url's $2 has no $3"; return 1; }
}

seed_go_archive() {
  local fetch= pin want cache f
  [ "${1:-}" = --fetch ] && fetch=1
  if [ -n "${ARBACE_SEED_GO:-}" ]; then
    f=$(seed_go_abs "$ARBACE_SEED_GO")
    [ -f "$f" ] || { echo "bin/seed: no Go-source seed $f (ARBACE_SEED_GO)" >&2; return 1; }
    echo "$f"; return 0
  fi
  pin=$(seed_go_pin_file); want=$(seed_go_want "$pin") || return 1
  cache=$(seed_go_cache); f=$cache/$want.tar.xz
  [ -f "$f" ] && { echo "$f"; return 0; }
  if [ -z "$fetch" ]; then
    echo "bin/seed: the seed $want is not in the cache $f (bin/seed --fetch fetches it by its pin)" >&2; return 1
  fi
  local urls first; urls=$(seed_go_url_file)
  first=$(seed_go_places "$urls" 2>"$(seed_go_q)/seed-urls.err" | grep -m1 '://')
  if [ "${ARBACE_SEED_OFFLINE:-}" = 1 ]; then
    echo "bin/seed: the seed $want is not in the cache $f, and ARBACE_SEED_OFFLINE=1 fetches nothing (its places: $urls; ${first:-no URL})" >&2
    return 1
  fi
  mkdir -p "$cache" || return 1
  (
    flock 7
    [ -f "$f" ] && exit 0
    local l p why= got
    p=$f.part.$BASHPID
    while IFS= read -r l; do
      set -- $l
      rm -f "$p"
      case $1 in
        mirror) got=$(seed_go_mirror_get "$2" "$3" "$4" "$p") || { why="$why; mirror $2 $3: $got"; continue; } ;;
        *) curl -fsSL --retry 2 --connect-timeout 30 -o "$p" "$1" 2>"$(seed_go_q)/seed-curl.err" \
             || { why="$why; $1: $(tail -1 "$(seed_go_q)/seed-curl.err")"; continue; } ;;
      esac
      got=$(sha256sum < "$p" | cut -c1-64)
      if [ "$got" = "$want" ]; then
        mv -f "$p" "$f" || exit 1
        echo "bin/seed: the seed $want fetched from $l into $f" >&2; exit 0
      fi
      rm -f "$p"; why="$why; $l: SHA-256 $got, not the pin's: discarded"
      echo "bin/seed: $l: SHA-256 $got, not the pin's: discarded" >&2
    done < <(seed_go_places "$urls")
    echo "bin/seed: the seed $want is in none of its places ($urls)${why:+: ${why#; }}" >&2
    exit 1
  ) 7> "$cache/.lock" || return 1
  echo "$f"
}

# the toolchain's pin (SA4): seed/goroot.sha256 names Go's version and the SHA-256 of GOROOT's
# sources, defined as sha256sum's lines (SHA-256, two spaces, the path relative to GOROOT) of
# VERSION and every file under src/, in the C locale's byte order of their paths, hashed again
# (pkg/, bin/, caches and the rest of GOROOT do not count; src/ must hold only regular files and
# directories). The pin file's line: "<sha256>  <version>"
seed_go_pin=$root/seed/goroot.sha256

# seed_go_goroot_hash GOROOT: that hash (about 1-4 s for TamaGo's 12,175 files)
seed_go_goroot_hash() {
  local g=$1 odd
  [ -f "$g/VERSION" ] && [ -d "$g/src" ] || { echo "bin/seed: $g is not a GOROOT" >&2; return 1; }
  odd=$(cd "$g" && find src ! -type f ! -type d -print -quit)
  [ -z "$odd" ] || { echo "bin/seed: $g/$odd is neither a file nor a directory" >&2; return 1; }
  (cd "$g" && find VERSION src -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-64)
}

# seed_go_test_hash GOROOT: the hash of GOROOT/test seed/goroot-test.sha256 pins (GTS50 (a)): sha256sum's lines
# of every file under test/, in the C locale's byte order of their paths, hashed again (about 1 s for 3,516 files)
seed_go_test_hash() {
  local g=$1
  [ -d "$g/test" ] || { echo "bin/seed: $g has no test/" >&2; return 1; }
  (cd "$g" && find test -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-64)
}

# seed_go_tools_list GOROOT: sha256sum's lines of what the toolchain runs and reads beside its sources: bin/, pkg/tool/ and
# pkg/include/ (the assembler's headers), files and directories alone (a link's target is in no record), and go.env
seed_go_tools_list() {
  (set -o pipefail; cd "$1" && [ -x bin/go ] || exit 1
   d=$(ls -d bin pkg/tool pkg/include go.env 2>"$(seed_go_q)/go-tools.err")
   for f in $d; do seed_go_odd "$f" "$1" || exit 1; done
   find $d -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum)
}

# seed_go_env_file_check GOROOT: GOROOT/go.env says nothing a build of ours does not say itself. The go command reads it whatever
# GOENV is, and an empty variable (GOFLAGS=, GOEXPERIMENT=) leaves its value standing; Go's own has the three names below, of which
# our builds set GOPROXY and GOTOOLCHAIN and need no GOSUMDB (nothing is fetched)
seed_go_env_file_check() {
  [ -e "$1/go.env" ] || return 0
  local more; more=$(sed 's/^[[:space:]]*//' "$1/go.env" | grep -v '^#' | grep . | grep -vE '^(GOPROXY|GOSUMDB|GOTOOLCHAIN)=')
  [ -z "$more" ] || { echo "bin/seed: $1/go.env sets what our builds do not take from it: $(tr '\n' ' ' <<< "$more")" >&2; return 1; }
}

# seed_go_tools_check GOROOT PIN: GOROOT's own executables (seed_go_tools_list) are those first seen on this host under this pin
# (seed/goroot.sha256's hash). Git pins the toolchain's sources; its bin/go, compiler and linker are built here, so no pin in git can
# name them: they are recorded in the seeds' store (the main checkout's .tmp/seeds, or ARBACE_SEED_CACHE) at the first check, and a
# change without a change of the pin refused, naming the record to remove when the rebuild was meant. This vouches for "unchanged on
# this host", not for "what the sources give" (doc/go/BUILD.md, "Toolchain")
seed_go_tools_check() {
  local g=$1 pin=$2 rec new cache
  cache=$(seed_go_cache); g=$(cd "$g" && pwd -P) || return 1
  rec=$cache/toolchain-${pin:0:16}-$(printf '%s' "$g" | sha256sum | cut -c1-8).sha256
  mkdir -p "$cache" && new=$(mktemp "$cache/.toolchain.XXXXXX") || { echo "bin/seed: the toolchain's executables cannot be recorded in $cache" >&2; return 1; }
  seed_go_env_file_check "$g" || { rm -f "$new"; return 1; }
  seed_go_tools_list "$g" > "$new" && [ -s "$new" ] || { rm -f "$new"; echo "bin/seed: $g's own executables cannot be listed (bin/go not there, a link, or a file that cannot be read)" >&2; return 1; }
  # (ln, not mv: of two first checks at once one records, the other compares)
  if [ ! -e "$rec" ] && ln "$new" "$rec" 2>"$(seed_go_q)/go-tools.err"; then
    echo "bin/seed: $g's own executables ($(wc -l < "$rec") files) recorded for this host: $rec (as they are now: nothing vouches for what they were before)" >&2
  fi
  if ! cmp -s "$rec" "$new"; then
    echo "bin/seed: $g's own executables changed on this host with the pin seed/goroot.sha256 unchanged: $(diff "$rec" "$new" | sed -n 's/^[<>] [0-9a-f]*  //p' | sort -u | head -4 | tr '\n' ' ')(recorded: $rec; remove it when the toolchain was rebuilt on purpose)" >&2
    rm -f "$new"; return 1
  fi
  rm -f "$new"
}

# seed_go_toolchain_check [SEED.EDN]: GOROOT is the pinned toolchain (seed/goroot.sha256), and
# the one SEED.edn names when given, and its own executables are unchanged on this host (seed_go_tools_check); prints the hash
seed_go_toolchain_check() {
  local goroot have hv pv ph sv sh
  goroot=$(seed_go_goroot)
  [ -f "$seed_go_pin" ] || { echo "bin/seed: no toolchain pin $seed_go_pin" >&2; return 1; }
  ph=$(grep -v '^#' "$seed_go_pin" | awk 'NF {print $1; exit}'); pv=$(grep -v '^#' "$seed_go_pin" | awk 'NF {print $2; exit}')
  hv=$(head -1 "$goroot/VERSION"); have=$(seed_go_goroot_hash "$goroot") || return 1
  if [ "$hv" != "$pv" ] || [ "$have" != "$ph" ]; then
    echo "bin/seed: $goroot is $hv with sources $have; pinned $pv, $ph (seed/goroot.sha256)" >&2; return 1
  fi
  seed_go_tools_check "$goroot" "$ph" || return 1
  if [ -n "${1:-}" ]; then
    sv=$(seed_go_field "$1" go | tr -d '"'); sh=$(seed_go_field "$1" goroot-sha256 | tr -d '"')
    if [ "$sv" != "$hv" ] || [ "$sh" != "$have" ]; then
      echo "bin/seed: the seed wants Go $sv with sources ${sh:-(none recorded)}; $goroot is $hv, $have" >&2; return 1
    fi
  fi
  echo "$have"
}

# seed_go_env_clear: "-u NAME" for each GO* and CGO_* variable of the caller's that no build of ours sets on purpose, the words
# `env` takes before the build's own: GOFIPS140 (another crypto in the executable), GOCACHEPROG (a program that hands the compiler's
# results over), GODEBUG, GOTMPDIR, GO_EXTLINK_ENABLED and whatever a later Go adds (seed-audit-1223: until then all of them passed
# through, the fixed ones alone being set). Ours: where the caches are and how much a process may use, which change no byte
seed_go_env_clear() {
  local v
  for v in $(compgen -e); do
    case $v in
      GOCACHE|GOMODCACHE|GOPATH|GOMAXPROCS|GOMEMLIMIT|GOGC|GOI_*) ;;
      GO*|CGO_*) printf -- '-u %s ' "$v" ;;
    esac
  done
}

# go_env ARCH: the build's environment for linux/ARCH (bin/arbace-go's go_env, GOOS linux)
seed_go_env() {
  local a=$1
  echo $(seed_go_env_clear) GOROOT="$(seed_go_goroot)" GOENV=off GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off \
    GOEXPERIMENT= CGO_ENABLED=0 GOOS=linux GOARCH="$a" \
    "$( [ "$a" = amd64 ] && echo GOAMD64=v1 || echo GOARM64=v8.0 )"
}

seed_go_host_arch() { case $(uname -m) in aarch64) echo arm64 ;; *) echo amd64 ;; esac; }

# go-scan-seed-1223: EXE scanned before it is pinned (bin/seed --build's executables) or packed (--make's G3); about a minute
seed_go_scan() {
  local st=0
  echo "== the scan for gc's narrow spills: $1" >&2
  "$root/bin/narrowspill" "$1" >&2 || st=$?
  [ $st = 0 ] || { echo "bin/seed: $1 refused: $([ $st = 1 ] && echo "a narrow spill read back wide (above, by function)" || echo "the scan did not judge it") (bin/narrowspill, status $st)" >&2; return 1; }
}

seed_go_tar() {
  local d=$1
  # the setgid, setuid and sticky bits cleared too (queue 037, finding 5): chmod 0755 keeps a directory's setgid,
  # which a setgid .tmp gives every directory made under it
  find "$d/$seed_go_top" -type d -exec chmod 0755 {} + -exec chmod u-s,g-s,o-t {} + \
    && find "$d/$seed_go_top" -type f -exec chmod 0644 {} + || return 1
  LC_ALL=C tar -C "$d" --sort=name --format=posix \
    --pax-option=exthdr.name=%d/PaxHeaders/%f,delete=atime,delete=ctime \
    --mtime=@0 --owner=0 --group=0 --numeric-owner -cf - "$seed_go_top"
}

# seed_go_odd PATH NAME: PATH and what is under it are files and directories, their names plain; else says which is not, status 1.
# (Until the review of seed-audit-1223 every digest was of `find -type f`: a link was in the archive and in no digest)
seed_go_odd() {
  local o
  o=$(find "$1" ! -type f ! -type d -print -quit) && [ -z "$o" ] || { echo "bin/seed: $2: ${o:-it} is neither a file nor a directory, or cannot be read" >&2; return 1; }
  o=$(LC_ALL=C find "$1" -name '*[[:cntrl:]\\]*' -print -quit) && [ -z "$o" ] || { echo "bin/seed: $2: a name with a control character or a backslash: $(printf %q "$o")" >&2; return 1; }
}

# seed_go_list DIR PREFIX [real]: DIR's directories and files, each PREFIX/path: "d MODE PATH", "f MODE PATH" and "sha256 HASH PATH",
# sorted; the modes those seed_go_tar gives (755, 644), or with real the ones they have (what an archive unpacked to)
seed_go_list() {
  local d=$1 p=$2 dm=755 fm=644
  [ "${3:-}" = real ] && dm=%m fm=%m
  [ -d "$d" ] || { echo "bin/seed: no directory $d" >&2; return 1; }
  seed_go_odd "$d" "$d" || return 1
  (set -o pipefail; cd "$d" \
     && { find . -mindepth 1 -type d -printf "d $dm %P\n" && find . -type f -printf "f $fm %P\n" \
          && find . -type f -print0 | xargs -0 -r sha256sum | sed 's/^\([0-9a-f]*\)  \.\//sha256 \1 /'; } \
     | awk -v p="$p/" '{h = $1 " " $2 " "; print h p substr($0, length(h) + 1)}' | LC_ALL=C sort)
}

# seed_go_archive_list DIR OVERLAY: seed_go_list of all that --make packs of the build DIR (its host architecture's module, but the
# image, which --make empties; OVERLAY/runtime and OVERLAY/reflect; the list of namespaces) and, for SEED.edn, of DIR/printed-by
# (a "note" line). The fixpoint writes it as G3/seed.list, its SHA-256 in fixpoint.edn; --make takes it again and holds the archive
# it made, unpacked, to it: what is not in this list is in no seed
seed_go_archive_list() {
  local d=$1 ovl=$2 mod l
  mod=$d/work-$(seed_go_host_arch)/mod
  l=$(set -o pipefail
    { echo "d 755 mod" && seed_go_list "$mod" mod | awk -v i=mod/cmd/arbace/image.bin '$3 != i' \
      && echo "f 644 mod/cmd/arbace/image.bin" && echo "sha256 $(sha256sum < /dev/null | cut -c1-64) mod/cmd/arbace/image.bin" \
      && echo "d 755 overlay" && echo "d 755 overlay/runtime" && echo "d 755 overlay/reflect" \
      && seed_go_list "$ovl/runtime" overlay/runtime && seed_go_list "$ovl/reflect" overlay/reflect \
      && seed_go_odd "$d/j2g/prog/namespaces.txt" "$d" && echo "f 644 namespaces.txt" \
      && echo "sha256 $(sha256sum < "$d/j2g/prog/namespaces.txt" | cut -c1-64) namespaces.txt"; } | LC_ALL=C sort) || return 1
  printf '%s\n' "$l"
  [ ! -e "$d/printed-by" ] || echo "note $(sha256sum < "$d/printed-by" | cut -c1-64) printed-by"
}

seed_go_make() {
  local archive=$1 committed=${2:-} host dir mod ovl nss version goversion goroothash t files bytes printedby want
  host=$(seed_go_host_arch)
  # the build packed: the last bin/arbace-go --build, or ARBACE_SEED_GO_BUILD (the Go-hosted
  # fixpoint's G3, target/arbace-go/fixpoint/g3: bin/arbace-go --fixpoint, S3), whose file
  # printed-by, when present, says what printed it
  dir=${ARBACE_SEED_GO_BUILD:-$root/target/arbace-go}
  mod=$dir/work-$host/mod
  nss=$dir/j2g/prog/namespaces.txt
  [ -f "$mod/go.mod" ] && [ -f "$nss" ] && [ -x "$dir/$host/arbace" ] \
    || { echo "bin/seed: no build in $dir: run bin/arbace-go --build first" >&2; return 1; }
  [ -z "${ARBACE_HOST_EXE:-}" ] || seed_go_host_whole "$ARBACE_HOST_EXE" || return 1
  # the overlay the build was compiled with, as the fixpoint keeps it beside G3 (review of seed-audit-1223: printed here again, by
  # whatever host was named, another one was packed); a build that keeps none: printed by repr/go, on the build's own executable when
  # no host is named
  ovl=$dir/overlay
  if [ ! -d "$ovl" ]; then
    ovl=$(cd "$root" && ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$dir/$host/arbace} bin/jrt overlay | tail -1) || return 1
    ovl=$(dirname "$ovl")
  fi
  [ -d "$ovl/runtime" ] || { echo "bin/seed: no patched runtime in $ovl/runtime" >&2; return 1; }
  [ -d "$ovl/reflect" ] || { echo "bin/seed: no reflect overlay in $ovl/reflect" >&2; return 1; }
  . "$root/bin/lib/version.bash"
  version=$(arbace_version "$root") || return 1
  # a seed names the commit it was printed from (queue 037, findings 2 and 7, CS257 (a)): refused outside git, and
  # on a tree with any change, staged, unstaged or untracked (describe --dirty sees no untracked file, which the
  # runtime key and the build's directory scans take in): a dirty seed's --verify cannot print it again
  case $version in *':commit nil'*) echo "bin/seed: --make: no commit (not a git checkout): a seed must name the commit it is printed from" >&2; return 1 ;; esac
  local changes
  changes=$(git -C "$root" status --porcelain --untracked-files=all 2>&1) || { echo "bin/seed: --make: git status failed: $changes" >&2; return 1; }
  if [ -n "$changes" ] || case $version in *':dirty true'*) true ;; *) false ;; esac; then
    echo "bin/seed: --make: the checkout is not clean (commit the notes and records first; git status --porcelain):" >&2
    printf '%s\n' "$changes" | head -10 >&2
    return 1
  fi
  # the fixpoint's word for G3 (queue 037, finding 2, CS256 (a)): bin/arbace-go --fixpoint writes fixpoint.edn into
  # g3 only when G2 = G3; a seed to commit (ARCHIVE the committed seed's path) must be such a G3, built at this
  # checkout's version, its executable the one the fixpoint hashed and all that is packed the list it wrote (seed.list, by its
  # SHA-256; until the review of seed-audit-1223 the module alone, its links unseen) (COMMITTED: the seed bin/seed --make caches and
  # pins, GG1); another ARCHIVE packs any build, with a warning
  local vouch=$dir/fixpoint.edn why=
  want=$(seed_go_archive_list "$dir" "$ovl") || { echo "bin/seed: --make: $dir cannot be packed: nothing packed" >&2; return 1; }
  if [ ! -f "$vouch" ]; then why="$dir has no fixpoint.edn (not a G3 of a fixpoint that held: bin/arbace-go --fixpoint)"
  elif ! grep -qF ":version $version}" "$vouch"; then why="$vouch is of another version: $(sed -n 's/.*:version //p' "$vouch"), this checkout's $version"
  elif ! grep -qF ":g3-sha256 \"$(sha256sum < "$dir/$host/arbace" | cut -c1-64)\"" "$vouch"; then why="$dir/$host/arbace is not the executable $vouch names"
  elif ! grep -qF ":list-sha256 \"$(sha256sum <<< "$want" | cut -c1-64)\"" "$vouch"; then
    why="what is to be packed changed after the fixpoint (not $vouch's :list-sha256): $(diff "$dir/seed.list" - <<< "$want" 2>&1 | sed -n 's/^[<>] //p' | awk '{sub(/^[^ ]* [^ ]* /, ""); if (!s[$0]++ && n++ < 4) printf "%s ", $0}')"
  fi
  if [ -n "$why" ]; then
    if [ -n "$committed" ]; then
      echo "bin/seed: --make: refused for the committed seed: $why" >&2; return 1
    fi
    echo "bin/seed: warning: $why; packed into $archive anyway (not the committed seed)" >&2
  fi
  goversion=$(head -1 "$(seed_go_goroot)/VERSION")
  goroothash=$(seed_go_toolchain_check) || return 1
  seed_go_scan "$dir/$host/arbace" || return 1
  printedby="bin/arbace-go --build: j2g and repr/go on the host executable"
  [ -s "$dir/printed-by" ] && printedby=$(cat "$dir/printed-by")
  t=$(mktemp -d "$root/.tmp/seed-go-make.XXXXXX") || return 1
  # every copy is checked (seed-audit-1223): SEED.edn counts the files of the copy, so a cut one was packed and pinned as whole.
  # The image is not carried (SA3): the executable built from the seed prepares it
  { mkdir -p "$t/$seed_go_top/overlay" && cp -r "$mod" "$t/$seed_go_top/mod" && : > "$t/$seed_go_top/mod/cmd/arbace/image.bin" \
      && cp -r "$ovl/runtime" "$t/$seed_go_top/overlay/runtime" && cp -r "$ovl/reflect" "$t/$seed_go_top/overlay/reflect" \
      && cp "$nss" "$t/$seed_go_top/namespaces.txt"; } \
    || { rm -rf "$t"; echo "bin/seed: --make: the build could not be copied whole: nothing packed" >&2; return 1; }
  files=$(find "$t/$seed_go_top" -type f | wc -l)
  bytes=$(find "$t/$seed_go_top" -type f -printf '%s\n' | awk '{s+=$1} END {print s}')
  [ "$files" = "$(grep -c '^f ' <<< "$want")" ] || { rm -rf "$t"; echo "bin/seed: --make: $files files copied, not those to be packed: nothing packed" >&2; return 1; }
  cat > "$t/$seed_go_top/SEED.edn" <<EOF
;; The Go-source seed of Arbace's bootstrap (doc/STANDALONE-NOTES.md, "S4: the Go-source seed"),
;; made by bin/seed --make, built into stage 0 by bin/seed --build.
{:format $seed_go_format
 ;; the version map of the commit the seed was printed from, linked as main.arbaceVersion
 :version $version
 ;; the toolchain: TamaGo's Go distribution (github.com/usbarmory/tamago-go), GOROOT's VERSION
 :go "$goversion"
 ;; the SHA-256 of GOROOT's sources: VERSION and src/ (seed/goroot.sha256, bin/lib/seed-go.bash)
 :goroot-sha256 "$goroothash"
 :module "arbace"
 :main "arbace/cmd/arbace"
 :goos "linux"
 :goarch ["amd64" "arm64"]
 :env {"CGO_ENABLED" "0" "GOAMD64" "v1" "GOARM64" "v8.0" "GOEXPERIMENT" ""}
 :build ["-trimpath" "-buildvcs=false"]
 :ldflags "-s -w -X 'main.arbaceVersion=<:version>'"
 :overlay "overlay/PKG/*.go replace or add GOROOT/src/PKG/*.go (runtime, reflect)"
 :image "prepared by the executable built without it: ARBACE_PREPARE, requiring namespaces.txt"
 :printed-by "$printedby"
 :files $files
 :bytes $bytes}
EOF
  mkdir -p "$(dirname "$archive")"
  seed_go_tar "$t" | xz -9e -T1 -c > "$archive.new" || { rm -rf "$t"; return 1; }
  # the archive made, unpacked and listed with the modes it gives: what was to be packed, neither more nor less, whatever cp, tar and
  # xz were told (review of seed-audit-1223: TAR_OPTIONS=--exclude=main.go packed and pinned a seed without it)
  local s0; s0=$(sha256sum < "$t/$seed_go_top/SEED.edn")
  rm -rf "${t:?}/$seed_go_top"
  if ! { xz -dc "$archive.new" | tar -C "$t" -xpf - && [ "$(sha256sum < "$t/$seed_go_top/SEED.edn")" = "$s0" ] && rm "$t/$seed_go_top/SEED.edn" \
         && diff <(grep -v '^note ' <<< "$want" | LC_ALL=C sort) <(seed_go_list "$t/$seed_go_top" . real | sed 's| \./| |') > "$TMPDIR/seed-make.diff"; }; then
    echo "bin/seed: --make: the archive does not hold what was to be packed: nothing kept: $(grep '^[<>]' "$TMPDIR/seed-make.diff" | head -3 | tr '\n' ' ')" >&2
    rm -rf "$t"; rm -f "$archive.new"; return 1
  fi
  mv -f "$archive.new" "$archive" || { rm -rf "$t"; return 1; }
  rm -rf "$t"
  echo "bin/seed: $archive ($(stat -c %s "$archive") bytes, $((files + 1)) files, $bytes bytes unpacked; SHA-256 $(sha256sum "$archive" | cut -d' ' -f1))"
}

# seed_go_field SEED.EDN KEY: a top-level field's text (the line ' :KEY value')
seed_go_field() { sed -n "s/^[{ ]:$2 //p" "$1" | head -1; }

seed_go_build() {
  local archive=$1 out=$2; shift 2
  local src=$out/src chk s goroot want have version ovl f a exe0 image nss t0
  goroot=$(seed_go_goroot)
  rm -rf "$out"; mkdir -p "$out"
  xz -dc "$archive" | tar -C "$out" -xf - || { echo "bin/seed: cannot unpack $archive" >&2; return 1; }
  mv "$out/$seed_go_top" "$src"
  s=$src/SEED.edn
  # all of it unpacked, and files alone: as many, and of as many bytes, as SEED.edn says
  seed_go_odd "$src" "$archive" || return 1
  have=$(find "$src" -type f ! -path "$s" -printf '%s\n' | awk '{n++; b += $1} END {printf "%d files, %d bytes", n, b}')
  want="$(seed_go_field "$s" files) files, $(seed_go_field "$s" bytes | tr -d '}') bytes"
  [ "$have" = "$want" ] || { echo "bin/seed: $archive unpacked to $have; its SEED.edn says $want" >&2; return 1; }
  [ "$(seed_go_field "$s" format)" = "$seed_go_format" ] || { echo "bin/seed: $archive: format $(seed_go_field "$s" format), not $seed_go_format" >&2; return 1; }
  chk=$(seed_go_toolchain_check "$s") || return 1
  version=$(seed_go_field "$s" version)
  # the overlay file for this GOROOT (bin/jrt overlay's, with the seed's files: overlay/PKG/F.go
  # for GOROOT/src/PKG/F.go; a seed before GR9a has overlay/runtime/ only)
  ovl=$src/overlay/overlay.json
  {
    printf '{"Replace": {'
    local sep= pd
    for pd in "$src"/overlay/*/; do
      for f in "$pd"*.go; do
        [ -f "$f" ] || continue
        printf '%s\n "%s": "%s"' "$sep" "$goroot/src/$(basename "$pd")/$(basename "$f")" "$f"
        sep=,
      done
    done
    printf '}}\n'
  } > "$ovl"
  # without the image first (SA3): the host's executable prepares it, then each architecture's
  # executable is linked with it, as bin/arbace-go --build does
  image=$src/mod/cmd/arbace/image.bin
  exe0=$out/prepare/arbace
  t0=$(date +%s)
  if [ ! -s "$image" ]; then
    echo "== stage 0: go build $(seed_go_host_arch), without the image" >&2
    mkdir -p "$out/prepare"
    (cd "$src/mod" && env $(seed_go_env "$(seed_go_host_arch)") "$goroot/bin/go" build -trimpath -buildvcs=false \
       -overlay "$ovl" -o "$exe0" arbace/cmd/arbace) > "$out/build-prepare.log" 2>&1 \
      || { tail -20 "$out/build-prepare.log" >&2; echo "bin/seed: the build failed" >&2; return 1; }
    echo "== stage 0: prepare the namespaces (the image)" >&2
    nss=$(tr '\n' ' ' < "$src/namespaces.txt")
    printf '(doseq [n (quote [%s])]\n  (try (require n) (catch Throwable e (println "image: not prepared:" n (.getMessage e)))))\n' "$nss" \
      > "$out/prepare.ae"
    GOGC=${GOGC:-400} ARBACE_PREPARE=$image "$exe0" "$out/prepare.ae" > "$out/prepare.log" 2>&1 \
      || { tail -20 "$out/prepare.log" >&2; echo "bin/seed: prepare failed ($out/prepare.log)" >&2; return 1; }
    [ -s "$image" ] || { echo "bin/seed: prepare wrote no image ($out/prepare.log)" >&2; return 1; }
    # a namespace not prepared is an incomplete stage 0 (seed-audit-1223, as bin/arbace-go's prepare refuses it): never pinned
    ! grep '^image:' "$out/prepare.log" >&2 || { echo "bin/seed: prepare failed: a namespace not prepared ($out/prepare.log)" >&2; return 1; }
    rm -rf "$out/prepare"
  fi
  for a in "$@"; do
    echo "== stage 0: go build $a" >&2
    mkdir -p "$out/$a"
    (cd "$src/mod" && env $(seed_go_env "$a") "$goroot/bin/go" build -trimpath -buildvcs=false \
       "-ldflags=-s -w -X 'main.arbaceVersion=$version'" -overlay "$ovl" -o "$out/$a/arbace" arbace/cmd/arbace) \
       > "$out/build-$a.log" 2>&1 \
      || { tail -20 "$out/build-$a.log" >&2; echo "bin/seed: $a: the build failed" >&2; return 1; }
    echo "bin/seed: $out/$a/arbace ($(stat -c %s "$out/$a/arbace") bytes; SHA-256 $(sha256sum "$out/$a/arbace" | cut -d' ' -f1))" >&2
  done
  echo "   stage 0 in $(( $(date +%s) - t0 )) s" >&2
}

# seed_go_url_write SHA FILE: FILE's places made the seed SHA's: each line of FILE's (when it has one) with its seed's SHA-256 and
# release tag replaced by SHA's, else the default places (the Mac's mirror, the release of arbace/arbace, of arbace-2026)
seed_go_url_write() {
  local sha=$1 f=$2 old
  if [ -f "$f" ] && old=$(seed_go_places "$f" | grep -o '[0-9a-f]\{64\}' | head -1) && [ -n "$old" ]; then
    sed -e "s/$old/$sha/g" -e "s|/seed-${old:0:8}/|/seed-${sha:0:8}/|g" "$f" > "$f.new" && mv "$f.new" "$f"; return
  fi
  cat > "$f" <<EOT
# The seed's places (bin/seed --fetch; GG1, doc/GREAT-GREAT-SURVEY.md §2.2, GGS4 (a), GGS5 (a)), tried in order after
# ARBACE_SEED_GO and the main checkout's cache .tmp/seeds/ (SHA256.tar.xz); the pin is seed/arbace-seed-go.tar.xz.sha256 beside
# this file, and only bytes of its SHA-256 are kept: a place is a hint, never the trust. A line is "mirror REMOTE BRANCH PATH" (the
# main checkout's remote, its orphan branch, the file on it; ARBACE_SEED_MIRROR names another repository) or a URL (curl).
# ARBACE_SEED_OFFLINE=1 fetches from none. bin/seed --make writes the lines of a new seed; bin/seed --published checks them.
mirror mac seeds arbace-seed-go/$sha.tar.xz
https://github.com/arbace/arbace/releases/download/seed-${sha:0:8}/arbace-seed-go.tar.xz
https://github.com/arbace/arbace-2026/releases/download/seed-${sha:0:8}/arbace-seed-go.tar.xz
EOT
}

# seed_go_publish_commands SHA ARCHIVE: the commands that publish the seed SHA (GGS9 (a)): printed, never run by a script (a write
# to GitHub is the user's: each upload asked of the user first): the release seed-ID of the first GitHub URL line's repository
# with its one asset arbace-seed-go.tar.xz, the Mac's mirror, then the check
seed_go_publish_commands() {
  local sha=$1 archive=$2 id=${1:0:8} urls repo edn printed desc pinned target rel q
  q=$(seed_go_q); urls=$(seed_go_url_file)
  repo=$(seed_go_places "$urls" 2>"$q/seed-pub.err" | sed -n 's|^https://github.com/\([^/]*/[^/]*\)/releases/download/.*|\1|p' | head -1)
  edn=$q/seed-pub.$$.edn
  xz -dc "$archive" | tar -xOf - "$seed_go_top/SEED.edn" > "$edn" 2>"$q/seed-pub.err"
  printed=$(sed -n 's/.*:commit "\([0-9a-f]*\)".*/\1/p' "$edn" | head -1)
  desc=$(sed -n 's/.*:describe "\([^"]*\)".*/\1/p' "$edn" | head -1)
  rm -f "$edn"
  # the commit that pinned it: the first that wrote this SHA-256 into the pin (none yet right after --make)
  pinned=$(git -C "$root" log --format=%H -S"$sha" -- seed/arbace-seed-go.tar.xz.sha256 2>"$q/seed-pub.err" | tail -1)
  target=${pinned:-$printed}
  rel=$(seed_go_main)/.tmp/seed-release/seed-$id
  echo "# the seed $sha: publish it (GGS9 (a): by hand, on the user's word; no script runs these)"
  echo "mkdir -p $rel && ln -f $archive $rel/arbace-seed-go.tar.xz"
  echo "gh release create seed-$id $rel/arbace-seed-go.tar.xz --repo ${repo:-arbace/arbace} --target $target --title 'seed $id' \\"
  echo "  --notes 'Arbace'\"'\"'s Go-source seed (bin/seed): arbace-seed-go.tar.xz, SHA-256 $sha (seed/arbace-seed-go.tar.xz.sha256). Printed from $printed ($desc, SEED.edn'\"'\"'s :version); pinned by ${pinned:-the commit that pins it}.'"
  echo "bin/seed --mirror --push   # the Mac's bare repository's orphan branch seeds (never origin)"
  echo "bin/seed --published       # every mirror line holds it, a release URL answers"
}
