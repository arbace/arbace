# The frozen JVM Arbace (standalone S4, doc/STANDALONE-NOTES.md, "S4: the JVM removed"): what
# stays on a JVM after S4 runs on the jar of the frozen branch's last release, built from its
# tag and pinned by hash, never on a JVM build of the checkout (main has none). It is the
# oracle's reference (bin/oracle) and the host of the JVM-side tools: the edges' recordings
# (bin/j2g-edge, bin/javac-vendor edge: the JVM's reflection), the back end of bin/repr-java check
# --suite (the frozen jar's Java forms compiler, test/repr/java/build.ae), bin/jrt-convert's edge
# step (jrt.jrt-edge: javac's classes read by the JDK's class file API) and the data generators
# (bin/jrt testdata|manifest|standins, bin/jrt-coverage, bin/net-check). Not repr/java since JN6
# (doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN6"): its read runs on javac's tool executable
# alone (bin/repr-java), and its provenance helpers are bin/lib/repr-java/host.bash's. Sourced,
# with $root set to the repository root. Defines:
#
#   frozen_jar     prints the path of the frozen jar: FROZEN_JAR (or ARBACE_ORACLE_JAR) when
#                  set; else the jar of the tag FROZEN_TAG (or ARBACE_ORACLE_TAG,
#                  default arbace-for-java-26-v4), built once from the tag (the tag's own
#                  bin/build-arbace in a temporary git worktree, a few minutes) into
#                  .tmp/oracle-frozen/TAG.jar, or the main checkout's (a worktree's or a clone's: the
#                  jar is pinned, so any copy that matches serves; GG2, doc/GREAT-GREAT-SURVEY.md H3);
#                  the worktree of arbace-2026's history by pin (bin/lib/arbace2026.bash) for a
#                  pinned tag, a clone with no old tag building it too; another tag this repository's.
#                  .tmp/oracle-frozen/TAG.jar; since queue 656, before the build, fetched by its pin
#                  from the places test/oracle/frozen-jar.url lists (frozen_fetch: the jar a release
#                  asset, frozen-jar-ID, and the Mac's mirror's orphan branch frozen-jars; only the
#                  pin's bytes kept, no JVM; ARBACE_SEED_OFFLINE=1 fetches nothing: the build then).
#                  Either way the jar is checked against its pinned
#                  SHA-256 (its file name's line of test/oracle/frozen-jar.sha256, sha256sum's
#                  format, one line per tag, as bin/gate --pins checks FROZEN_JAR) and a mismatch
#                  fails, as does a name with no pin line; FROZEN_ALLOW_UNPINNED=1 only warns,
#                  for the paths that make a new pin (audit 041, finding 3; GTS112)
#   frozen_view K  prints a directory to put before the jar on the class path: the checkout's
#                  namespaces the frozen jar is to load from source, as .clj links (its loader
#                  reads .clj only, not .ae), .tmp/frozen-view/K:
#                    test   test/'s namespaces (the oracle's runner, jrt's generators, ...)
#                    tools  those, the tools' namespaces (arbace.repr.go, arbace.repr.clojure,
#                           arbace.build.go, arbace.j2g), the Java forms' front end
#                           (arbace.classes.types, env, parse, lower, analyze) and every namespace
#                           of the checkout the jar lacks (arbace.box, a JVM-only part of env, the
#                           access flags ...) but repr/java's (arbace.repr.java and below: since
#                           JN6 nothing runs it on the JVM)
#                  arbace.core, the runtime (the jar's Java forms: arbace.lang, arbace.asm)
#                  and every other namespace stay the jar's. The jar's sources and __init
#                  classes are dated 2000-01-01, the links take their target's date: RT.load
#                  loads a namespace from its source when the source is newer than its __init
#                  class, so a linked namespace loads from the checkout. Not linked:
#                  arbace.classes.native (the jar's Compiler hands Java forms in code to it,
#                  which needs the jar's own back end, emit and compiler: tools' code that
#                  uses Java forms compiles with the jar's compiler, front end included,
#                  unchanged) and the back end (boot, compiler, emit, shape, verify, build)
#   frozen_java    runs java on the frozen jar: frozen_java K [JVM-OPTION...] -- [ARG...] runs
#                  `java JVM-OPTION... -cp VIEW:JAR[:FROZEN_CP] arbace.lang.Main ARG...` with
#                  frozen_view K (K: jar for the jar alone, test, tools)

# frozen_pin JAR: JAR's SHA-256 against the pin line of its file name; fails on a mismatch and on
# a name with no pin line (FROZEN_ALLOW_UNPINNED=1: a warning)
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
frozen_pin() {
  local jar=$1 name want got
  name=$(basename "$jar")
  want=
  [ -f "$root/test/oracle/frozen-jar.sha256" ] &&
    want=$(sed -n "s/^\([0-9a-f]\{64\}\)  $name\$/\1/p" "$root/test/oracle/frozen-jar.sha256")
  got=$(sha256sum "$jar" | cut -d' ' -f1)
  if [ -z "$want" ]; then
    if [ "${FROZEN_ALLOW_UNPINNED:-}" = 1 ] && [ -n "${GATE_EXE:-}" ]; then
      echo "frozen_jar: FROZEN_ALLOW_UNPINNED is refused inside the gate (a pass would be recorded at the pinned key on $name)" >&2
      return 1
    elif [ "${FROZEN_ALLOW_UNPINNED:-}" = 1 ]; then
      echo "frozen_jar: warning: no pinned hash for $name in test/oracle/frozen-jar.sha256 (it is $got)" >&2
    else
      echo "frozen_jar: no pinned hash for $name in test/oracle/frozen-jar.sha256 (it is $got; FROZEN_ALLOW_UNPINNED=1 to use it)" >&2
      return 1
    fi
  elif [ "$want" != "$got" ]; then
    echo "frozen_jar: $jar: SHA-256 $got, pinned $want" >&2; return 1
  fi
}

# frozen_fetch NAME OUT: the jar NAME fetched by its pin (test/oracle/frozen-jar.sha256's line of NAME) from the places
# test/oracle/frozen-jar.url lists (ARBACE_FROZEN_JAR_URLS another file), in order, each line that names the pin's SHA-256 or
# its release tag frozen-jar-ID (ID its first 8 digits): "mirror REMOTE BRANCH PATH" (the checkout's remote, its orphan
# branch, the file on it, fetched into OUT's directory's mirror.git; ARBACE_FROZEN_JAR_MIRROR names another repository) or a
# URL (curl). Each place's bytes into OUT.part.PID, renamed to OUT only when their SHA-256 is the pin's, else discarded and
# the next place tried (bin/seed's places, GG1: a place is a hint, the pin the trust; bin/lib/crops/frozen-jar.bash's rules);
# never a JDK. Status 1 with the reasons on stderr when no place gives the pin's bytes, when NAME has no pin or no place,
# and with ARBACE_SEED_OFFLINE=1 (the host's one switch for "no fetch from a place"). The caller holds the directory's lock.
frozen_fetch() {
  local name=$1 out=$2 want urls l p got why= q=${TMPDIR:-$root/.tmp/tmp} m url
  mkdir -p "$q"
  [ -f "$root/test/oracle/frozen-jar.sha256" ] &&
    want=$(sed -n "s/^\([0-9a-f]\{64\}\)  $name\$/\1/p" "$root/test/oracle/frozen-jar.sha256" | head -1)
  [ -n "${want:-}" ] || return 1
  urls=${ARBACE_FROZEN_JAR_URLS:-$root/test/oracle/frozen-jar.url}
  [ -f "$urls" ] || return 1
  if [ "${ARBACE_SEED_OFFLINE:-}" = 1 ]; then
    echo "frozen_jar: $name: ARBACE_SEED_OFFLINE=1 fetches nothing from its places ($urls)" >&2; return 1
  fi
  p=$out.part.$BASHPID
  while IFS= read -r l; do
    rm -f "$p"
    set -- $l
    case $1 in
      mirror)
        url=${ARBACE_FROZEN_JAR_MIRROR:-}
        [ -n "$url" ] || case $2 in */*|*:*) url=$2 ;; *) url=$(git -C "$root" remote get-url "$2" 2>"$q/frozen-mirror.err") ;; esac
        [ -n "$url" ] || { why="$why; $l: no remote $2"; continue; }
        m=$(dirname "$out")/mirror.git
        [ -d "$m" ] || git init -q --bare "$m" || { why="$why; $l: no mirror repository"; continue; }
        GIT_TERMINAL_PROMPT=0 git -C "$m" fetch -q --no-tags "$url" "+refs/heads/$3:refs/heads/$3" 2>"$q/frozen-mirror.err" \
          || { why="$why; $l: $url: no branch $3"; continue; }
        git -C "$m" cat-file blob "$3:$4" > "$p" 2>"$q/frozen-mirror.err" || { why="$why; $l: no $4"; continue; } ;;
      *) curl -fsSL --retry 2 --connect-timeout 30 -o "$p" "$1" 2>"$q/frozen-curl.err" \
           || { why="$why; $l: $(tail -1 "$q/frozen-curl.err")"; continue; } ;;
    esac
    got=$(sha256sum < "$p" | cut -c1-64)
    if [ "$got" = "$want" ]; then
      mv -f "$p" "$out" || return 1
      echo "frozen_jar: $name ($want) fetched from $l into $out" >&2; return 0
    fi
    rm -f "$p"; why="$why; $l: SHA-256 $got, not the pin's: discarded"
    echo "frozen_jar: $l: SHA-256 $got, not the pin's: discarded" >&2
  done < <(grep -v '^ *#' "$urls" | awk 'NF' | grep -F -e "$want" -e "/frozen-jar-${want:0:8}/")
  rm -f "$p"
  echo "frozen_jar: $name ($want) is in none of its places ($urls)${why:+: ${why#; }}" >&2
  return 1
}

# Java 26 explicitly (bin/lib/java26.bash): ARBACE_FROZEN_JAVA_HOME, else jdk26u's own image, ${JDK:-/root/jdk26u}/build/linux-x86_64-server-release/images/jdk
. "$(dirname "${BASH_SOURCE[0]}")/java26.bash"
arbace_use_java26 || exit 1

frozen_jar() {
  if [ -n "${FROZEN_JAR:-${ARBACE_ORACLE_JAR:-}}" ]; then
    local j=${FROZEN_JAR:-$ARBACE_ORACLE_JAR}
    case $j in /*) ;; *) j=$root/$j ;; esac
    [ -f "$j" ] || { echo "no frozen jar $j (FROZEN_JAR)" >&2; return 1; }
    frozen_pin "$j" || return 1
    echo "$j"; return
  fi
  local tag=${FROZEN_TAG:-${ARBACE_ORACLE_TAG:-arbace-for-java-26-v4}} dir=$root/.tmp/oracle-frozen wt st
  local jar=$dir/$tag.jar main
  mkdir -p "$dir"
  # GG2 (H3): the main checkout's jar, pinned, when this checkout has none (a worktree's, the fresh clone's)
  . "$root/bin/lib/arbace2026.bash"
  main=$(arbace2026_main)/.tmp/oracle-frozen/$tag.jar
  if [ ! -f "$jar" ] && [ -f "$main" ] && [ "$main" != "$jar" ] && frozen_pin "$main" 2> "$dir/discard"; then echo "$main"; return; fi
  (
    flock 9
    # queue 656: the places first (only the pin's bytes kept), the build from the tag when none gives them
    if [ ! -f "$jar" ] && frozen_fetch "$tag.jar" "$jar"; then :
    elif [ ! -f "$jar" ]; then
      wt=$dir/wt
      git -C "$root" worktree remove --force "$wt" 2> "$dir/discard"; rm -rf "$wt"
      # GG2 (GGS10 (a)): a pinned tag from arbace-2026's history by pin; another from this repository
      if arbace2026_pin "$tag" > "$dir/discard"; then
        arbace2026_worktree "$tag" "$wt" 2> "$dir/discard" || { echo "frozen_jar: no worktree of $tag ($(tail -1 "$dir/discard"))" >&2; exit 1; }
        wt_remove() { arbace2026_worktree_remove "$wt"; }
      else
        git -C "$root" worktree add --detach "$wt" "$tag" > "$dir/discard" 2>&1 || { echo "frozen_jar: no worktree of $tag" >&2; exit 1; }
        wt_remove() { git -C "$root" worktree remove --force "$wt"; }
      fi
      find "$wt/clojure" -name '*.class' -exec touch {} +
      echo "frozen_jar: building the frozen jar of $tag (log $dir/$tag.log)" >&2
      "$wt/bin/build-arbace" > "$dir/$tag.log" 2>&1; st=$?
      [ $st = 0 ] && cp "$wt/target/arbace.jar" "$jar.new" && mv "$jar.new" "$jar"
      wt_remove
      [ $st = 0 ] || { echo "frozen_jar: the build of $tag failed, see $dir/$tag.log" >&2; exit 1; }
    fi
  ) 9> "$dir/.lock" || return 1
  frozen_pin "$jar" || return 1
  echo "$jar"
}

# frozen_link DIR FILE: DIR/FILE's .clj link to the checkout's FILE (.ae), unless there
frozen_link() {
  local l=$1/${2%.ae}.clj
  [ "$([ -L "$l" ] && readlink "$l")" = "$3/$2" ] && return
  mkdir -p "$(dirname "$l")"
  ln -sfn "$3/$2" "$l"
}

frozen_view() {
  local kind=$1 jar view list f
  view=$root/.tmp/frozen-view/$kind
  mkdir -p "$view"
  [ "$kind" = jar ] && { echo "$view"; return; }
  jar=$(frozen_jar) || return 1
  (
    # one refresh at a time; links are added and stale ones removed, never the whole view, so
    # that a tool running on it meanwhile keeps its files
    flock 9
    list=$root/.tmp/frozen-view/jar.list
    if [ ! -s "$list" ] || [ "$jar" -nt "$list" ]; then
      # each kind's refresh holds its own lock, and two kinds may write the list at once: each its
      # own new file, renamed into place (2026-10-24: one's mv found the other's moved)
      f=$list.new.$BASHPID   # named before the fork: a redirection expands in the child
      unzip -Z1 "$jar" > "$f" && mv "$f" "$list" || exit 1
    fi
    find -L "$view" -type l -delete 2> "$root/.tmp/frozen-view/discard"   # links whose target is gone
    (cd "$root/test" && find . -name '*.ae' -printf '%P\n') | while read -r f; do
      frozen_link "$view" "$f" "$root/test"
    done
    if [ "$kind" = tools ]; then
      # repr/java's links of a view made before JN6
      rm -rf "$view/arbace/repr/java" "$view/arbace/repr/java.clj"
      (cd "$root" && find arbace -name '*.ae' ! -path 'arbace/lang/go/*' | LC_ALL=C sort) | awk -v list="$list" '
        BEGIN { while ((getline l < list) > 0) jar[l] = 1 }
        { b = substr($0, 1, length($0) - 3) }
        b ~ /^arbace\/repr\/java(\/|$)/ { next }
        b ~ /^arbace\/(repr\/go|repr\/clojure|build|j2g)(\/|$)/ { print; next }
        b ~ /^arbace\/classes\/(types|env|parse|lower|analyze)$/ { print; next }
        b ~ /^arbace\/classes\/(native|boot|compiler|emit|shape|verify|build)$/ { next }
        !((b ".clj") in jar) && !((b "__init.class") in jar) { print }' |
        while read -r f; do frozen_link "$view" "$f" "$root"; done
    fi
  ) 9> "$root/.tmp/frozen-view/$kind.lock" || return 1
  echo "$view"
}

# The JVM's java.io.tmpdir is $TMPDIR (bin/lib/tmpdir.bash's .tmp/tmp), so the jar's error reports
# (arbace-*.edn) stay out of /tmp; a caller's own -Djava.io.tmpdir, later, wins.
frozen_java() {
  local kind=$1 jar view opts=()
  shift
  jar=$(frozen_jar) || return 1
  view=$(frozen_view "$kind") || return 1
  while [ $# -gt 0 ] && [ "$1" != -- ]; do opts+=("$1"); shift; done
  [ $# -gt 0 ] && shift
  "$ARBACE_FROZEN_JAVA_HOME/bin/java" ${TMPDIR:+-Djava.io.tmpdir="$TMPDIR"} "${opts[@]}" -cp "$view:$jar${FROZEN_CP:+:$FROZEN_CP}" arbace.lang.Main "$@"
}

