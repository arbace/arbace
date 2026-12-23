# C's target and sysroot (c/README.md; doc/C23-SURVEY.md, "As built: C's own target"): sourced by bin/repr-c, bin/ci and
# bin/lib/ci/musl after $root and bin/lib/tmpdir.bash. ARBACE_C_TARGET=arbace (unset) reads Arbace's own description c/target
# and headers c/include with musl 1.2.6's from its release tarball, no file of a toolchain; ARBACE_C_TARGET=gcc reads gcc's
# recorded answers test/c/host and gcc's installed headers as the pack c-headers-gcc15 (doc/ORACLE-RECORDS-SURVEY.md, ORS9 (a),
# "As built: the tooling and C"; the oracle tier's), ARBACE_C_SYSROOT=/ the host's own files in place, as before the pack.
#   c_target_host     exports ARBACE_C_HOST, the description every reader reads (arbace.repr.c.host/load-host)
#   c_sysroot         exports it and, under Arbace's target, ARBACE_C_SYSROOT: the sysroot c_arbace_sysroot assembles, which
#                     repr/c's preprocessor (arbace.repr.c.pp's sysroot-file) and tools/ccdump (sysroot.go) read a file under
#                     its roots.txt from, never from the host, each keeping its own name in every output
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
c_target_host() {
  [ -n "${ARBACE_C_HOST:-}" ] && return 0
  case ${ARBACE_C_TARGET:-arbace} in
    arbace) export ARBACE_C_HOST=$root/c/target ;;
    gcc) export ARBACE_C_HOST=$root/test/c/host ;;
    *) echo "c: ARBACE_C_TARGET is arbace or gcc, not $ARBACE_C_TARGET" >&2; return 1 ;;
  esac
}

# c_place_headers MUSL ST: Arbace's and musl's own headers under ST, from one list "FROM<TAB>TO" (arch/generic's bits/ under arch/x86_64's
# of the same name under obj/include's), every copy checked, then the set held to its sources by count and digest: a copy cut short
# or left out (a full disk) is an error, never a sysroot marked done (sysroot-libraries-1223's review, 4)
c_place_headers() {
  local m=$1 st=$2 l=$2.list f t
  ( set -o pipefail
    { (cd "$root/c/include" && find . -type f) | sed "s#^\./\(.*\)#$root/c/include/\1\t/usr/lib/arbace/include/\1#" \
      && (cd "$m/include" && find . -name '*.h' -type f) | sed "s#^\./\(.*\)#$m/include/\1\t/usr/include/\1#" || exit 1
    for f in "$m"/arch/generic/bits/*.h "$m"/arch/x86_64/bits/*.h "$m"/obj/include/bits/alltypes.h "$m"/obj/include/bits/syscall.h; do
      printf '%s\t/usr/include/bits/%s\n' "$f" "${f##*/}"; done; } | awk -F'\t' '{from[$2] = $1} END {for (t in from) print from[t] "\t" t}' | LC_ALL=C sort > "$l" ) || return 1
  while IFS=$'\t' read -r f t; do mkdir -p "$st$(dirname "$t")" && cp "$f" "$st$t" || return 1; done < "$l"
  cut -f1 "$l" | tr '\n' '\0' | xargs -0 sha256sum | cut -c1-64 | paste - "$l" | awk -F'\t' '{print $1 "  ." $3}' | LC_ALL=C sort > "$l.want"
  (cd "$st" && find ./usr -type f -exec sha256sum {} +) | LC_ALL=C sort > "$l.got"
  if ! [ -s "$l" ] || [ "$(wc -l < "$l.want")" != "$(wc -l < "$l")" ] || ! cmp -s "$l.want" "$l.got"; then
    echo "c: the sysroot's headers are not their sources' ($(wc -l < "$l.got") of $(wc -l < "$l")): $(diff "$l.want" "$l.got" | sed -n 's/^[<>] [0-9a-f]*  //p' | head -3 | tr '\n' ' ')" >&2; return 1
  fi
  rm -f "$l" "$l.want" "$l.got"
}

# c_arbace_sysroot: Arbace's sysroot in .tmp/c-target/KEY (KEY: c/include, c/target's search list and libraries, musl's
# prepared tree's headers): roots.txt (c/target/search.txt), /usr/lib/arbace/include (c/include), /usr/include as musl's
# `make install-headers` lays it out (include/*.h and include/*/*.h, then bits/ from arch/generic, arch/x86_64 over it and
# obj/include/bits' generated alltypes.h and syscall.h), and the libraries' headers of c/target/libraries.txt, each at its
# digest from the store (below; one that is nowhere refuses the program that reaches it)
c_arbace_sysroot() {
  local m=$root/.tmp/ci-musl/musl-1.2.6 k d st f id held
  "$root/bin/ci" musl prepare > "$TMPDIR/c-target-musl.out" 2>&1 || { cat "$TMPDIR/c-target-musl.out" >&2; return 1; }
  held=$TMPDIR/c-target-held.$BASHPID
  c_lib_held "$root/c/target/libraries.txt" > "$held" || return 1
  k=$( { (cd "$root" && find c/include c/target/search.txt c/target/libraries.txt -type f | LC_ALL=C sort | xargs sha256sum); cat "$held"
         (cd "$m" && find include arch/generic/bits arch/x86_64/bits obj/include/bits -type f -name '*.h' | LC_ALL=C sort | xargs sha256sum); } \
       | sha256sum | cut -c1-16)
  d=$root/.tmp/c-target/$k
  mkdir -p "$root/.tmp/c-target"
  # GG5 (2026-12-16): one assembly at a time (a function of long-running processes: a subshell holds the lock, not the process), the
  # sysroot checked again once the lock is ours; a sysroot is replaced only while no one has it
  [ -f "$d.ok" ] || (
  flock 9
  if [ ! -f "$d.ok" ]; then
    st=$d.$$; rm -rf "$st"; mkdir -p "$st/usr/lib/arbace/include" "$st/usr/include/bits"
    awk 'NF' "$root/c/target/search.txt" > "$st/roots.txt" && c_place_headers "$m" "$st" && c_lib_place "$held" "$st" || { rm -rf "$st"; exit 1; }
    rm -rf "$d" && mv "$st" "$d" && : > "$d.ok" || exit 1
  fi
  ) 9> "$root/.tmp/c-target/lock.${d##*/}" || return 1
  rm -f "$held"
  export ARBACE_C_SYSROOT=$d
}

# The libraries' headers (sysroot-libraries-1223): C's (c/target/libraries.txt) and C++'s
# (cpp/target/libraries.sha256) are pins, "SHA256  /usr/include/NAME", and the sysroots take each from a store by digest in the main
# checkout's .tmp/library-headers/SHA256, never from the host by its name: the host's packages move (fortify-headers, linux-headers
# and pcre2-dev did by 2026-12-23), the pins do not. What the store lacks is taken from any place that holds the pinned bytes: a
# place is a hint, the pin the trust. A header that is nowhere becomes a file at its name holding only an #error that names it and
# its digest: a program that reaches it is refused by every reader, one that does not is read as ever (an arm64 host has no x86_64
# asm/), and __has_include answers as with the header. What a sysroot holds is in its name, so one with such a hole is not taken
# again once the header is found. The pack library-headers (test/c/records/) holds them all, for a host with no other place.
#   c_lib_store            the store's directory
#   c_lib_places ID        the files here that may be ID, one a line
#   c_lib_held PINS        "SHA<TAB>ID" for each pin the store holds, the store filled first, "nowhere-SHA<TAB>ID" for one no place has
#   c_lib_holes PINS...    each pin of the lists that is nowhere here, "nowhere-SHA<TAB>ID" (a key's lines: what is built with a hole)
#   c_lib_refused FILE     whether the refusal in FILE is one of these #error's: then nothing may stand in for what was refused
#   c_lib_place HELD DIR   HELD's headers under DIR at their names, the #error's file for one that is nowhere (said on stderr)
c_lib_main() { local m=${root%%/.tmp/gate-clean/*}; echo "${m%%/.tmp/worktrees/*}"; }
c_lib_store() { echo "$(c_lib_main)/.tmp/library-headers"; }
c_lib_places() {
  local m f id=$1; m=$(c_lib_main)
  for f in "$id" "$m/.tmp/gcc-15.2.0/root$id" "$m"/.tmp/oracle-packs/unpacked/*/*"$id" "$m"/.tmp/c-target/*"$id" "$m"/.tmp/cpp-target/*"$id" \
           "$root"/.tmp/c-target/*"$id" "$root"/.tmp/cpp-target/*"$id"; do
    [ ! -f "$f" ] || printf '%s\n' "$f"
  done
}
c_lib_pack() { # the pack library-headers unpacked, when the store of packs holds it (then one of c_lib_places)
  local pin=$root/test/c/records/library-headers.sha256
  [ -f "$pin" ] && [ -f "$(c_lib_main)/.tmp/oracle-packs/library-headers/$(awk '{print $1; exit}' "$pin").tar.xz" ] || return 1
  ( . "$root/test/oracle-records/oracle.bash"; oracle_unpack "$pin" ) > "$TMPDIR/c-lib-pack.out" 2>&1 || { cat "$TMPDIR/c-lib-pack.out" >&2; return 1; }
}
c_lib_take() { # SHA ID: ID's bytes into the store from a place that has them; 1 when none has
  local want=$1 s f n; s=$(c_lib_store); n=$s/.$want.$BASHPID
  while IFS= read -r f; do
    [ "$(sha256sum < "$f" | cut -c1-64)" = "$want" ] || continue
    mkdir -p "$s" && cp "$f" "$n" && [ "$(sha256sum < "$n" | cut -c1-64)" = "$want" ] && chmod 644 "$n" && mv -f "$n" "$s/$want" && return 0
    rm -f "$n"
  done < <(c_lib_places "$2")
  return 1
}
c_lib_held() {
  local pins=$1 s have want id at pack= n=0; s=$(c_lib_store)
  # the store's files whose bytes are their names (a file cut short or altered is taken again)
  have=$([ ! -d "$s" ] || find "$s" -maxdepth 1 -type f -name '[0-9a-f]*' -exec sha256sum {} + | awk '{f = $2; sub(/.*\//, "", f); if (f == $1) print $1}')
  while read -r want id || [ -n "$want" ]; do # (the last line with no newline too)
    case $want in ''|'#'*) continue ;; esac
    [ -n "$id" ] || { echo "c: $pins: no name beside $want" >&2; return 1; }
    n=$((n + 1)); at=$want
    case $'\n'$have$'\n' in *$'\n'$want$'\n'*) ;; *)
      if ! c_lib_take "$want" "$id"; then
        [ -n "$pack" ] || { pack=1; c_lib_pack || :; }
        c_lib_take "$want" "$id" || at=nowhere-$want
      fi ;;
    esac
    # (a short list would be a sysroot without those headers and without their #error)
    printf '%s\t%s\n' "$at" "$id" || return 1
  done < "$pins"
  [ "$n" -gt 0 ] || { echo "c: no library's header pinned in $pins" >&2; return 1; }
}
c_lib_holes() {
  local p h
  for p in "$@"; do h=$(c_lib_held "$p") || return 1; case $h in *nowhere-*) printf '%s\n' "$h" | sed -n '/^nowhere-/p' ;; esac; done
}
c_lib_refused() { [ -f "$1" ] && grep -q 'arbace: the pinned header .* is nowhere on this host' "$1"; }
c_lib_place() {
  local held=$1 dir=$2 s want id; s=$(c_lib_store)
  while IFS=$'\t' read -r want id; do
    mkdir -p "$dir$(dirname "$id")" || return 1
    case $want in
      nowhere-*) echo "sysroot: the pinned header $id (sha256 ${want#nowhere-}) is nowhere here: a program that reaches it is refused (bin/oracle-records fetch library-headers)" >&2
                 printf '#error "arbace: the pinned header %s (sha256 %s) is nowhere on this host: bin/oracle-records fetch library-headers"\n' "$id" "${want#nowhere-}" > "$dir$id" || return 1 ;;
      *) cp "$s/$want" "$dir$id" && [ "$(sha256sum < "$dir$id" | cut -c1-64)" = "$want" ] || { echo "sysroot: $id's copy from the store is not at its pin $want" >&2; return 1; } ;;
    esac
  done < "$held"
  cp "$held" "$dir/libraries.held"
}

# c_gcc_sysroot (ORS9 (a), from mac/oracle-records-c): the headers C's checks read at the paths of test/c/host/search.txt under
# gcc's target (gcc's include directory, /usr/include/fortify, /usr/include: gcc's, musl-dev's, fortify-headers' and the few
# other packages' test/c/host/headers.sha256 names) are the pack c-headers-gcc15 (test/c/records/c-headers-gcc15.sha256, its
# manifest .tsv beside it; bin/repr-c host pack makes it on the host with gcc), unpacked from the store; when the store lacks
# it, the same members staged from the host's files when each has the manifest's digest (.tmp/c-sysroot/MANIFEST-SHA); else 1
# with the reason
c_gcc_sysroot() {
  declare -F oracle_unpack > "$TMPDIR/c-sysroot.fn" || . "$root/test/oracle-records/oracle.bash"
  local pin=$root/test/c/records/c-headers-gcc15.sha256 man d rc st id
  man=$(oracle_manifest "$pin")
  [ -f "$pin" ] && [ -f "$man" ] || { echo "c: no headers pack pinned ($pin): ARBACE_C_SYSROOT=/ reads the host's" >&2; return 1; }
  if d=$(oracle_unpack "$pin" 2>"$TMPDIR/c-sysroot.err"); then export ARBACE_C_SYSROOT=$d/c-headers-gcc15; return 0; else rc=$?; fi
  [ $rc = 2 ] || { cat "$TMPDIR/c-sysroot.err" >&2; return 1; }
  # the store lacks the pack: the host's files, when each is the manifest's, staged as the pack would unpack
  d=$root/.tmp/c-sysroot/$(sha256sum < "$man" | cut -c1-16)
  mkdir -p "$root/.tmp/c-sysroot"
  [ -f "$d.ok" ] || (
  flock 9
  if [ ! -f "$d.ok" ]; then
    st=$d.$$; rm -rf "$st"; mkdir -p "$st"
    while IFS=$'\t' read -r id _; do
      case $id in '#'*|'') continue ;; roots.txt) awk 'NF' "$root/test/c/host/search.txt" > "$st/roots.txt"; continue ;; esac
      [ -f "$id" ] || { echo "c: no headers pack in $(oracle_store) and the host lacks $id (bin/oracle-records fetch c-headers-gcc15; ARBACE_C_SYSROOT=/ the host's)" >&2; rm -rf "$st"; return 1; }
      mkdir -p "$st$(dirname "$id")"; cp "$id" "$st$id"
    done < "$man"
    oracle_check_members "$st" "$man" 2>"$TMPDIR/c-sysroot.err" \
      || { echo "c: no headers pack in $(oracle_store), and the host's headers are not the pack's ($(head -1 "$TMPDIR/c-sysroot.err")): bin/oracle-records fetch c-headers-gcc15" >&2; rm -rf "$st"; return 1; }
    rm -rf "$d"; mv "$st" "$d"; : > "$d.ok"
  fi
  ) 9> "$root/.tmp/c-sysroot/lock.${d##*/}" || return 1
  export ARBACE_C_SYSROOT=$d
}

c_sysroot() {
  c_target_host || return 1
  [ -n "${ARBACE_C_SYSROOT:-}" ] && return 0
  if [ "${ARBACE_C_TARGET:-arbace}" = arbace ]; then c_arbace_sysroot; else c_gcc_sysroot; fi
}
