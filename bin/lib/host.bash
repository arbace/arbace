# The host of Arbace's tools (standalone S4, doc/STANDALONE-NOTES.md, "S4: the JVM removed"):
# the Go executable that runs j2g, repr/go, repr/clojure and the other tools' namespaces, loaded from the
# checkout's sources (ARBACE_PATH), as the JVM's target/stage2 did until S4. Sourced, with $root
# set to the repository root. Defines:
#
#   arbace_host_exe   prints the path of the host executable: ARBACE_HOST_EXE when set, else
#                     stage 0, the executable built from the Go-source seed (bin/seed --build,
#                     target/seed/<host arch>/arbace), built first when missing or when the seed
#                     changed (target/seed/seed.sha256 names the seed it was built from), when it
#                     was built with another Go pin than seed/goroot.sha256 or is not of the size
#                     it was made (bin/lib/seed-go.bash's seed_go_stage0_usable); in a
#                     linked worktree (git's common dir not the checkout's own .git), its own
#                     target/seed when bin/seed --kept keeps it (the whole pins line, as
#                     bin/gate's stage0 step), else the main checkout's linked into it (bin/seed
#                     --link: hard links of its executable, seed.sha256, exes.sha256 and pins, when --kept
#                     accepts it), else a refusal naming ARBACE_HOST_EXE and ARBACE_SEED_BUILD=1
#                     (GTS82 (a), review 001's fixes, doc/GATE-SURVEY.md); ARBACE_SEED_BUILD=1
#                     builds the worktree's own as in the main checkout
#   arbace_host_arch  amd64 or arm64, the host's architecture
#   arbace_host_link  EXE FILE: FILE made EXE by a hard link, a copy where a link fails (another filesystem); put there by a rename
#   arbace_host_held  EXE DIR: DIR/arbace is EXE, for a tool that runs it while EXE may be built again (host-link-1224)

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
arbace_host_arch() { case $(uname -m) in aarch64) echo arm64 ;; *) echo amd64 ;; esac; }

# host-link-1224: a tool's host in a directory of its own was a copy of 0.85 GB in each worktree (bin/lib/repr-go-host.bash, bin/j2g:
# eleven of them filled the disk on 2026-12-24). A link is the same: bin/seed removes its directory before it builds and `go build`
# renames, so a new executable is another file and a link keeps the old one, whole, under the program that runs it; and Linux refuses
# to write a file that runs. A file that is another's place by a link must never be written: it is replaced, by the rename here.
# Not for a file handed out (bin/arbace-go's -o) nor for the gate's store of builds: these are copies.
arbace_host_link() {
  local exe new=$2.new.$BASHPID
  exe=$(readlink -f "$1") && [ -f "$exe" ] || { echo "arbace_host_link: no file $1" >&2; return 1; }
  [ "$exe" -ef "$2" ] && return
  rm -f "$new"
  if ! ln "$exe" "$new" 2> "$new.err"; then
    rm -f "$new.err"
    cmp -s "$exe" "$2" && return # no link can be here, and the copy is EXE's
    cp "$exe" "$new" || { rm -f "$new"; return 1; }
  fi
  rm -f "$new.err"
  mv -f "$new" "$2"
}
arbace_host_held() {
  # one refresh at a time; a running file is replaced by the rename, never written in place
  mkdir -p "$2" && ( flock 9; arbace_host_link "$1" "$2/arbace" ) 9> "$2/lock"
}

arbace_host_exe() {
  if [ -n "${ARBACE_HOST_EXE:-}" ]; then
    [ -x "$ARBACE_HOST_EXE" ] || { echo "ARBACE_HOST_EXE: no executable $ARBACE_HOST_EXE" >&2; return 1; }
    # (cut, by the size recorded beside a stage 0 or a gate build: seed_go_exes_check's cheap part; a stage 0 or a gate build, its
    # pins, seed.sha256 or key beside it, whose record is gone or does not name it: said, and used)
    local hd hs= hn=${ARBACE_HOST_EXE##*/}
    hd=$(cd "$(dirname "$ARBACE_HOST_EXE")" && pwd) || return 1
    [ ! -f "$hd/../exes.sha256" ] || hs=$(awk -v f="${hd##*/}/$hn" '$3 == f {print $2}' "$hd/../exes.sha256")
    if [ -n "$hs" ] && [ "$(stat -L -c %s "$ARBACE_HOST_EXE")" != "$hs" ]; then
      echo "ARBACE_HOST_EXE: $ARBACE_HOST_EXE is not of the $hs bytes it was made with" >&2; return 1
    elif [ -z "$hs" ] && { [ -f "$hd/../pins" ] || [ -f "$hd/../seed.sha256" ] || [ -f "$hd/../key" ]; }; then
      echo "ARBACE_HOST_EXE: no digest of $ARBACE_HOST_EXE beside it (exes.sha256): whether it is whole is not known" >&2
    fi
    echo "$ARBACE_HOST_EXE"; return
  fi
  local a seed want exe
  a=$(arbace_host_arch)
  exe=$root/target/seed/$a/arbace
  # the seed's pin, as bin/seed's seed_go_pin_file (GG1: the archive is out of git, fetched by bin/seed --build when it builds):
  # ARBACE_SEED_PIN, else ARBACE_SEED_GO's .sha256 beside it when it has one, else seed/arbace-seed-go.tar.xz.sha256
  local pin=$root/seed/arbace-seed-go.tar.xz.sha256
  seed=${ARBACE_SEED_GO:-}
  [ -n "$seed" ] && case $seed in /*) ;; *) seed=$root/$seed ;; esac
  [ -n "$seed" ] && [ -f "$seed.sha256" ] && pin=$seed.sha256
  [ -n "${ARBACE_SEED_PIN:-}" ] && case $ARBACE_SEED_PIN in /*) pin=$ARBACE_SEED_PIN ;; *) pin=$root/$ARBACE_SEED_PIN ;; esac
  want=$([ -f "$pin" ] && grep -v '^#' "$pin" | awk 'NF {print $1; exit}')
  # GTS82 (a), review 001's fixes: in a linked worktree (git's common dir another checkout's .git) the
  # stage 0 is the one bin/seed --kept accepts (the gate's identity: the whole pins line), its own, else the
  # main checkout's linked into its own target/seed (bin/seed --link: hard links, checked again after
  # linking), rather than a build of its own (10 minutes, 8 GB); else a refusal
  local common main why sv log
  mkdir -p "$root/.tmp"
  if [ "${ARBACE_SEED_BUILD:-}" != 1 ] \
     && common=$(git -C "$root" rev-parse --path-format=absolute --git-common-dir 2>"$root/.tmp/host-git.err") \
     && [ "$(basename "$common")" = .git ] && main=$(dirname "$common") \
     && [ "$(cd "$main" && pwd -P)" != "$(cd "$root" && pwd -P)" ]; then
    sv=(env ${seed:+ARBACE_SEED_GO="$seed"}) log=$root/.tmp/host-seed.$BASHPID.log
    if "${sv[@]}" "$root/bin/seed" --kept "$root/target/seed" --arch "$a" > "$log" 2>&1; then
      rm -f "$log"; echo "$exe"; return
    fi
    # queue 063: --link waits for a stage 0 build in the main checkout (re-review 020, finding 2: up to
    # ARBACE_SEED_LINK_WAIT s, default 1200), its "waiting" line in the log read only after; said here as it
    # begins, as bin/gate's stage0_choose does (GTS101 (b)), so that a tool call does not sit silent
    if [ -f "$main/.tmp/seed-build.lock" ] && ! flock -n -s "$main/.tmp/seed-build.lock" true 2> "$root/.tmp/host-flock.err"; then
      echo "arbace_host_exe: waiting for $main's stage 0 build to link it (at most ${ARBACE_SEED_LINK_WAIT:-1200} s)" >&2
    fi
    if "${sv[@]}" "$root/bin/seed" --link "$main/target/seed" --arch "$a" > "$log" 2>&1; then
      rm -f "$log"; echo "$exe"; return
    fi
    why=$(sed 's/^bin\/seed: //; s/^not linked: //' "$log" | tail -1); rm -f "$log"
    echo "arbace_host_exe: $root is a linked worktree with no stage 0 of its own that bin/seed --kept keeps, and the" >&2
    echo "arbace_host_exe: main checkout's ($main/target/seed) is not linked: ${why:-bin/seed failed}; not building one here." >&2
    echo "arbace_host_exe: set ARBACE_HOST_EXE=/path/to/arbace (a stage 0 of this seed), or ARBACE_SEED_BUILD=1 to build" >&2
    echo "arbace_host_exe: this worktree's own (bin/seed --build: about 10 minutes, 8 GB)" >&2
    return 1
  fi
  # seed-audit-1223: of this seed, of this checkout's Go pin (until then a stage 0 another toolchain built went on here) and not cut
  if ! why=$( . "$root/bin/lib/seed-go.bash" && seed_go_stage0_usable "$root/target/seed" "$a" "$want"); then
    mkdir -p "$root/.tmp"
    (
      # one stage 0 build at a time (concurrent tools share target/seed)
      flock 9
      if ! why=$( . "$root/bin/lib/seed-go.bash" && seed_go_stage0_usable "$root/target/seed" "$a" "$want"); then
        echo "== stage 0: bin/seed --build --arch $a (the host of Arbace's tools): $why" >&2
        SEED_BUILD_LOCKED=1 "$root/bin/seed" --build --arch "$a" >&2 || exit 1
      fi
    ) 9> "$root/.tmp/seed-build.lock" || { echo "no stage 0: bin/seed --build failed" >&2; return 1; }
  fi
  echo "$exe"
}
