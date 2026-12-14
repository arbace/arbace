# The frozen v4 jar's bytes by its pin, for the JVM .class crop (queue 650; queue 649's Low): bin/repr-jvm's frozen-jar corpus and
# bin/jvmi's frozen corpus read the jar's class files (unzip, the executable's loader), never run it, so they need its bytes, not a
# JVM. This resolver finds them by the pin test/oracle/frozen-jar.sha256 and never starts a JDK; since queue 656 it fetches them from
# the places test/oracle/frozen-jar.url lists (the jar a release asset of GitHub, release frozen-jar-ID, ID the pin's first 8 digits,
# and the Mac's bare repository's orphan branch frozen-jars: bin/seed's places, GG1, "a place is a hint, never the trust"). Making
# the jar is the oracle tier's, by hand (bin/lib/frozen.bash's frozen_jar builds it from its tag with the JVM; it is in the keys,
# this file is not: bin/lib/crops/ is in bin/lib/version.bash's arbace_crop_paths). Sourced after $root is set.
#
#   crop_frozen_jar_pin NAME   the pinned SHA-256 of NAME (test/oracle/frozen-jar.sha256's "SHA256  NAME" line), or status 1
#   crop_frozen_jar [--no-fetch] [NAME]
#                              the jar NAME's path (default arbace-for-java-26-v4.jar), the first of:
#                                FROZEN_JAR when set (the override, taken whatever its file name, never passed over, never fetched);
#                                $root/.tmp/oracle-frozen/NAME;
#                                the cache, the main checkout's .tmp/oracle-frozen/NAME (bin/lib/crops/take.bash's crop_main: a
#                                linked worktree's, the clean run's clone's; ARBACE_FROZEN_JAR_CACHE names another directory), as
#                                the Scheme corpora are read from the main checkout's .tmp;
#                              the first that exists decides: its SHA-256 the pin's, else a refusal (a stale or damaged copy is never
#                              passed over for another). None: fetched into the cache (crop_frozen_jar_fetch; --no-fetch: not), else
#                              a refusal naming the places and the maker. A refusal is one line on stderr: status 1 when no copy is
#                              there (absent, offline, or in none of its places), 2 when a copy or NAME is not the pin's; the
#                              callers fail with it.
#   crop_frozen_jar_fetch NAME the places of NAME's pin tried in order (a line applies when it names the pin's SHA-256 or its
#                              release tag frozen-jar-ID), each place's bytes into a temporary name in the cache, kept (renamed to
#                              the cache's NAME) only when their SHA-256 is the pin's, else discarded and the next place tried; under
#                              the cache's .lock (bin/lib/frozen.bash's lock too); the path printed; never a JDK.
#                              ARBACE_SEED_OFFLINE=1 (the host's one switch for "no fetch from a place", bin/seed's): refused, the
#                              switch named
#   crop_frozen_jar_mirror [--push] NAME
#                              the jar (resolved as above) committed on the mirror line's orphan branch (its PATH) in the cache's
#                              mirror.git, after the remote's branch; --push pushes it to the mirror line's remote (never a
#                              github.com URL), else the push command printed (bin/seed --mirror's shape)
#   crop_frozen_jar_published NAME
#                              every mirror line's branch holds the pin's bytes and at least one URL serves them (fetched whole, a
#                              URL serving other bytes a failure); a verdict line a place, then the summary; status 0 when published
# Environment: ARBACE_FROZEN_JAR_URLS (another places file), ARBACE_FROZEN_JAR_CACHE (the cache), ARBACE_FROZEN_JAR_MIRROR (the
# mirror lines' repository: a path or URL in place of the remote), ARBACE_SEED_OFFLINE=1 (fetch nothing).

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1
. "$root/bin/lib/crops/take.bash"

crop_frozen_jar_pin() {
  sed -n "s/^\([0-9a-f]\{64\}\)  $1\$/\1/p" "$root/test/oracle/frozen-jar.sha256" | grep -m1 .
}

crop_frozen_jar_q() { local q=${TMPDIR:-$root/.tmp/tmp}; [ -d "$q" ] || mkdir -p "$q"; echo "$q"; }
crop_frozen_jar_cache() { echo "${ARBACE_FROZEN_JAR_CACHE:-$(crop_main)/.tmp/oracle-frozen}"; }
crop_frozen_jar_urls() { local u=${ARBACE_FROZEN_JAR_URLS:-test/oracle/frozen-jar.url}; case $u in /*) echo "$u" ;; *) echo "$root/$u" ;; esac; }

# crop_frozen_jar_places SHA: the places file's lines that apply to the pin SHA (comments and blanks left out)
crop_frozen_jar_places() {
  local f; f=$(crop_frozen_jar_urls)
  [ -f "$f" ] || return 0
  grep -v '^ *#' "$f" | awk 'NF' | grep -F -e "$1" -e "/frozen-jar-${1:0:8}/"
}

# crop_frozen_jar_mirror_url REMOTE: ARBACE_FROZEN_JAR_MIRROR when set, else REMOTE as a path or URL, else the main checkout's remote
crop_frozen_jar_mirror_url() {
  if [ -n "${ARBACE_FROZEN_JAR_MIRROR:-}" ]; then echo "$ARBACE_FROZEN_JAR_MIRROR"; return 0; fi
  case $1 in */*|*:*) echo "$1" ;; *) git -C "$(crop_main)" remote get-url "$1" 2>"$(crop_frozen_jar_q)/frozen-jar-mirror.err" ;; esac
}
crop_frozen_jar_mirror_repo() {
  local m; m=$(crop_frozen_jar_cache)/mirror.git
  [ -d "$m" ] || { mkdir -p "${m%/*}" && git init -q --bare "$m"; } || return 1
  echo "$m"
}
# crop_frozen_jar_mirror_get REMOTE BRANCH PATH OUT: the branch fetched into the cache's mirror.git, PATH's bytes into OUT; else why
crop_frozen_jar_mirror_get() {
  local url m q; q=$(crop_frozen_jar_q)
  url=$(crop_frozen_jar_mirror_url "$1") || { echo "no remote $1 in $(crop_main) (ARBACE_FROZEN_JAR_MIRROR names one)"; return 1; }
  m=$(crop_frozen_jar_mirror_repo) || { echo "no mirror repository"; return 1; }
  GIT_TERMINAL_PROMPT=0 git -C "$m" fetch -q --no-tags "$url" "+refs/heads/$2:refs/heads/$2" 2>"$q/frozen-jar-mirror.err" \
    || { echo "$url: no branch $2 ($(tail -1 "$q/frozen-jar-mirror.err"))"; return 1; }
  git -C "$m" cat-file blob "$2:$3" > "$4" 2>"$q/frozen-jar-mirror.err" || { echo "$url's $2 has no $3"; return 1; }
}
# crop_frozen_jar_get PLACE OUT: one place's bytes into OUT (nothing checked here); else why on stdout, status 1
crop_frozen_jar_get() {
  local q; q=$(crop_frozen_jar_q)
  set -- $1 "$2"
  case $1 in
    mirror) [ $# = 5 ] || { echo "not a mirror line (mirror REMOTE BRANCH PATH)"; return 1; }
            crop_frozen_jar_mirror_get "$2" "$3" "$4" "$5" ;;
    https://*|http://*|file://*)
            curl -fsSL --retry 2 --connect-timeout 30 -o "$2" "$1" 2>"$q/frozen-jar-curl.err" \
              || { echo "$(tail -1 "$q/frozen-jar-curl.err")"; return 1; } ;;
    *) echo "not a place (mirror REMOTE BRANCH PATH, or a URL)"; return 1 ;;
  esac
}

crop_frozen_jar_fetch() {
  local name=$1 want cache f urls
  want=$(crop_frozen_jar_pin "$name") || { echo "frozen jar: refused: test/oracle/frozen-jar.sha256 pins no $name" >&2; return 2; }
  cache=$(crop_frozen_jar_cache); f=$cache/$name; urls=$(crop_frozen_jar_urls)
  if [ "${ARBACE_SEED_OFFLINE:-}" = 1 ]; then
    echo "frozen jar: refused: $name ($want) is not on this host, and ARBACE_SEED_OFFLINE=1 fetches nothing (its places: $urls)" >&2
    return 1
  fi
  [ -n "$(crop_frozen_jar_places "$want")" ] || { echo "frozen jar: refused: $urls lists no place of $name ($want)" >&2; return 1; }
  mkdir -p "$cache" || return 1
  (
    flock 9
    if [ -f "$f" ]; then
      [ "$(sha256sum < "$f" | cut -c1-64)" = "$want" ] && exit 0
      echo "frozen jar: refused: $f is not the pin's $want (a stale or damaged copy: remove it)" >&2; exit 2
    fi
    p=$f.part.$BASHPID why=
    while IFS= read -r l; do
      rm -f "$p"
      got=$(crop_frozen_jar_get "$l" "$p") || { why="$why; $l: $got"; echo "frozen jar: $l: $got" >&2; continue; }
      got=$(sha256sum < "$p" | cut -c1-64)
      if [ "$got" = "$want" ]; then
        mv -f "$p" "$f" || exit 1
        echo "frozen jar: $name ($want) fetched from $l into $f" >&2; exit 0
      fi
      rm -f "$p"; why="$why; $l: SHA-256 $got, not the pin's: discarded"
      echo "frozen jar: $l: SHA-256 $got, not the pin's: discarded" >&2
    done < <(crop_frozen_jar_places "$want")
    rm -f "$p"
    echo "frozen jar: refused: $name ($want) is in none of its places ($urls)${why:+: ${why#; }}" >&2
    exit 1
  ) 9> "$cache/.lock" || return $?
  echo "$f"
}

crop_frozen_jar() {
  local fetch=1; [ "${1:-}" = --no-fetch ] && { fetch=; shift; }
  local name=${1:-arbace-for-java-26-v4.jar} want got f c places=()
  want=$(crop_frozen_jar_pin "$name") || {
    echo "frozen jar: refused: test/oracle/frozen-jar.sha256 pins no $name" >&2; return 2; }
  if [ -n "${FROZEN_JAR:-}" ]; then places=("$FROZEN_JAR"); fetch=
  else
    places=("$root/.tmp/oracle-frozen/$name")
    c=$(crop_frozen_jar_cache)/$name; [ "$c" = "${places[0]}" ] || places+=("$c")
  fi
  for f in "${places[@]}"; do
    [ -f "$f" ] || continue
    got=$(sha256sum < "$f" | cut -c1-64)
    if [ "$got" = "$want" ]; then echo "$f"; return 0; fi
    echo "frozen jar: refused: $f is $got, test/oracle/frozen-jar.sha256 pins $want for $name (a stale or damaged copy:" \
         "remove it, or fetch it again, bin/repr-jvm frozen-jar fetch)" >&2
    return 2
  done
  [ -z "$fetch" ] || { crop_frozen_jar_fetch "$name"; return $?; }
  echo "frozen jar: refused: $name is not on this host (looked at ${places[*]}); it is fetched by its pin from" \
       "test/oracle/frozen-jar.url's places (bin/repr-jvm frozen-jar fetch), else made by hand in the main checkout, the oracle" \
       "tier's bin/lib/frozen.bash frozen_jar (its tag built on a JDK), or named by FROZEN_JAR; this crop's steps only read its bytes" \
       "and never start a JVM" >&2
  return 1
}

crop_frozen_jar_mirror() {
  local push=; [ "${1:-}" = --push ] && { push=1; shift; }
  local name=${1:-arbace-for-java-26-v4.jar} want jar remote branch path url m q blob idx parent tree c
  q=$(crop_frozen_jar_q)
  want=$(crop_frozen_jar_pin "$name") || { echo "frozen jar: --mirror: test/oracle/frozen-jar.sha256 pins no $name" >&2; return 2; }
  read -r _ remote branch path < <(crop_frozen_jar_places "$want" | grep -m1 '^mirror ') \
    || { echo "frozen jar: --mirror: no mirror line of $want in $(crop_frozen_jar_urls)" >&2; return 1; }
  url=$(crop_frozen_jar_mirror_url "$remote") || { echo "frozen jar: --mirror: no remote $remote in $(crop_main) (ARBACE_FROZEN_JAR_MIRROR)" >&2; return 1; }
  case $url in *github.com*) echo "frozen jar: --mirror never writes to GitHub ($url)" >&2; return 1 ;; esac
  jar=$(crop_frozen_jar "$name") || return $?
  m=$(crop_frozen_jar_mirror_repo) || return 1
  GIT_TERMINAL_PROMPT=0 git -C "$m" fetch -q --no-tags "$url" "+refs/heads/$branch:refs/heads/$branch" 2>"$q/frozen-jar-mirror.err" \
    || echo "frozen jar: $url has no branch $branch yet: it starts here"
  if git -C "$m" cat-file -e "$branch:$path" 2>"$q/frozen-jar-mirror.err"; then
    echo "frozen jar: $branch already holds $path"
  else
    blob=$(git -C "$m" hash-object -w "$jar") || return 1
    idx=$q/frozen-jar-mirror.index.$$; rm -f "$idx"
    parent=$(git -C "$m" rev-parse -q --verify "refs/heads/$branch" 2>"$q/frozen-jar-mirror.err") || parent=
    [ -z "$parent" ] || GIT_INDEX_FILE=$idx git -C "$m" read-tree "$parent" || return 1
    GIT_INDEX_FILE=$idx git -C "$m" update-index --add --cacheinfo "100644,$blob,$path" || return 1
    tree=$(GIT_INDEX_FILE=$idx git -C "$m" write-tree) || return 1; rm -f "$idx"
    c=$(git -C "$m" -c user.name=arbace -c user.email=arbace@localhost commit-tree "$tree" ${parent:+-p "$parent"} \
        -m "frozen jar ${want:0:8}: $path (bin/repr-jvm frozen-jar mirror; the pin test/oracle/frozen-jar.sha256)") || return 1
    git -C "$m" update-ref "refs/heads/$branch" "$c" || return 1
    echo "frozen jar: $path committed on $branch ($c) in $m"
  fi
  if [ -n "$push" ]; then git -C "$m" push -q "$url" "refs/heads/$branch:refs/heads/$branch" && echo "frozen jar: $branch pushed to $url ($remote)"
  else echo "frozen jar: the push (--push runs it): git -C $m push $url refs/heads/$branch:refs/heads/$branch"; fi
}

crop_frozen_jar_published() {
  local name=${1:-arbace-for-java-26-v4.jar} want l got st=0 n=0 urls_n=0 urls_ok=0 t
  want=$(crop_frozen_jar_pin "$name") || { echo "published: test/oracle/frozen-jar.sha256 pins no $name"; return 2; }
  [ "${ARBACE_SEED_OFFLINE:-}" = 1 ] && { echo "published: asks the places: not with ARBACE_SEED_OFFLINE=1"; return 1; }
  t=$(crop_frozen_jar_q)/frozen-jar-published.$$
  while IFS= read -r l; do
    n=$((n + 1)); rm -f "$t"
    case $l in mirror\ *) ;; *) urls_n=$((urls_n + 1)) ;; esac
    if got=$(crop_frozen_jar_get "$l" "$t"); then
      got=$(sha256sum < "$t" | cut -c1-64)
      if [ "$got" = "$want" ]; then
        echo "published: $l: the pin's bytes"
        case $l in mirror\ *) ;; *) urls_ok=$((urls_ok + 1)) ;; esac
      else echo "published: $l: SHA-256 $got, NOT the pin's"; st=1; fi
    else
      echo "published: $l: does not answer ($got)"
      case $l in mirror\ *) st=1 ;; esac
    fi
  done < <(crop_frozen_jar_places "$want")
  rm -f "$t"
  [ $n -gt 0 ] || { echo "published: $(crop_frozen_jar_urls) lists no place of $want"; st=1; }
  [ $urls_n = 0 ] || [ $urls_ok -gt 0 ] || { echo "published: no URL serves $want"; st=1; }
  [ $st = 0 ] && echo "published: the frozen jar $name ($want) can be fetched ($urls_ok of $urls_n URLs)" \
    || echo "published: FAILED: the frozen jar $name ($want) is not published at every mirror and one URL"
  return $st
}
