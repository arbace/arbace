#!/bin/bash
# The test frameworks as Java forms (JB6, doc/go/JAVA-BASE-SURVEY.md §6; JC7; doc/classes/JAVA-CONFORMANCE-SURVEY.md,
# "As built: JB6 (light)"): each world of test/java/frameworks/frameworks.edn (TestNG 7.3.0 with JCommander 1.82; JUnit 5:
# Jupiter 5.13.4 on the platform 1.13.4 with opentest4j and apiguardian) made from the pinned sources jars
# (test/java/project/maven-pins.edn, bin/java-project fetch into the main checkout's .tmp/maven), less its :cut files, plus its
# :stubs (test/java/frameworks/stubs/), and read without javac (bin/repr-java read --no-javac, JN9f).
#
#   test/java/frameworks.bash sources [WORLD...]   the source trees, .tmp/java-frameworks/src/WORLD
#   test/java/frameworks.bash read [WORLD...]      then the forms, .tmp/java-frameworks/forms/WORLD, each file's first line
#                                                  naming its origin (JAR!PATH, or test/java/frameworks/stubs/PATH); the
#                                                  read's fallbacks by reason in WORLD/repr-java-nojavac.edn
#   test/java/frameworks.bash update [WORLD...]    then test/java/frameworks/forms/WORLD written, with provenance.edn
#   test/java/frameworks.bash verify [WORLD...]    read afresh and compared with the committed forms, byte for byte (the
#                                                  provenance by repr_java_provenance_same: its :host apart)
#
# The read runs on javac's tool executable (bin/repr-java; REPR_JAVA_EXE), whose javac reads a file the native read declines
# (the fallback; on javac's tool every file is read, the forms javac's). FRAMEWORKS_READ_EXE=EXE instead runs the native read
# alone on EXE (stage 0: no javac's half, a declined file a failure, listed by reason; its platform the java.base pack alone,
# so a class of another module is a decline there, not on the tool): what a host without javac's tool reads. Exit 1 when a
# read fails (FRAMEWORKS_READ_EXE: when a file is declined) or the forms differ. Scratch in .tmp/java-frameworks.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
fw=$root/test/java/frameworks
t=$root/.tmp/java-frameworks
edn=$fw/frameworks.edn
usage() { sed -n '2,/^set -/p' "$0" | sed '$d; s/^# \{0,1\}//' >&2; exit 2; }
verb=${1:-}; [ $# -gt 0 ] && shift || usage
case $verb in sources|read|update|verify) ;; *) usage ;; esac
store() {
  local m=$root
  case $root in */.tmp/worktrees/*|*/.tmp/gate-clean/*) m=${root%%/.tmp/*} ;; esac
  echo "${JAVA_PROJECT_MAVEN_PINS:-$m/.tmp/maven}"
}
worlds_all=$(sed -n 's/^ *\[\?{:id "\([a-z0-9]*\)".*/\1/p' "$edn")
worlds=("$@"); [ ${#worlds[@]} -gt 0 ] || read -r -a worlds <<< "$(echo $worlds_all)"
# world_lines W: the lines of world W's map in frameworks.edn
world_lines() { awk -v w="{:id \"$1\"" 'index($0, w) {on=1} on && /[{]:id "/ && !index($0, w) {on=0} on' "$edn"; }

sources() {
  local w=$1 s d j src rel
  s=$(store); d=$t/src/$w
  rm -rf "$d" "$t/jars/$w"; mkdir -p "$d" "$t/jars/$w"
  : > "$t/origins-$w.tsv"
  world_lines "$w" | sed -n 's/.*{:file "\([^"]*\)".*/\1/p' > "$t/cut-$w.txt"
  for j in $(world_lines "$w" | grep -o '"[^"]*-sources\.jar"' | tr -d '"'); do
    [ -f "$s/$j" ] || { echo "frameworks: $s/$j absent: bin/java-project fetch" >&2; return 2; }
    mkdir -p "$t/jars/$w/$(basename "$j")"
    (cd "$t/jars/$w/$(basename "$j")" && unzip -q -o "$s/$j" '*.java') || return 2
    (cd "$t/jars/$w/$(basename "$j")" && find . -name '*.java' ! -name module-info.java | sed 's|^\./||' | LC_ALL=C sort) |
      while IFS= read -r rel; do
        if grep -qxF "$rel" "$t/cut-$w.txt"; then continue; fi
        [ ! -e "$d/$rel" ] || { echo "frameworks: $rel in two jars of $w" >&2; exit 2; }
        mkdir -p "$(dirname "$d/$rel")"; cp "$t/jars/$w/$(basename "$j")/$rel" "$d/$rel"
        printf '%s\t%s!%s\n' "$rel" "$(basename "$j")" "$rel" >> "$t/origins-$w.tsv"
      done || return 2
  done
  for src in $(world_lines "$w" | sed -n 's/.*:stubs \[\(.*\)\].*/\1/p' | tr -d '"'); do
    (cd "$fw/stubs" && find "$src" -name '*.java' | LC_ALL=C sort) | while IFS= read -r rel; do
      [ ! -e "$d/$rel" ] || { echo "frameworks: the stub $rel is in a jar of $w" >&2; exit 2; }
      mkdir -p "$(dirname "$d/$rel")"; cp "$fw/stubs/$rel" "$d/$rel"
      printf '%s\ttest/java/frameworks/stubs/%s\n' "$rel" "$rel" >> "$t/origins-$w.tsv"
    done || return 2
  done
  # a :cut file no jar holds is the table's error
  world_lines "$w" | sed -n 's/.*{:file "\([^"]*\)".*/\1/p' | while IFS= read -r rel; do
    ls "$t/jars/$w"/*/"$rel" > /dev/null 2>&1 || { echo "frameworks: :cut $rel is in no jar of $w" >&2; exit 2; }
  done || return 2
  echo "frameworks: $w: $(wc -l < "$t/origins-$w.tsv") files in $d"
}

read_world() {
  local w=$1 out=$t/forms/$w st=0 f rel o
  rm -rf "$out"; mkdir -p "$t/forms"
  if [ -n "${FRAMEWORKS_READ_EXE:-}" ]; then
    (cd "$root" && ARBACE_PATH=$root${ARBACE_PATH:+:$ARBACE_PATH} "$FRAMEWORKS_READ_EXE" -m arbace.repr.java read --no-javac "$out" "$t/src/$w") > "$t/read-$w.log" 2>&1 || st=$?
  else
    (cd "$root" && bin/repr-java read --no-javac "$out" "$t/src/$w") > "$t/read-$w.log" 2>&1 || st=$?
  fi
  grep '^no javac: \|Java files, ' "$t/read-$w.log" | sed "s|$t/||g"
  # each file's first line: its origin (the source it was read from, a file of the scratch tree, which may be named
  # apart from its package: JCommander's com/beust/jcommander/A.java is package com.beust.ah), not the scratch tree
  local -A org=()
  while IFS=$'\t' read -r rel o; do org[$rel]=$o; done < "$t/origins-$w.tsv"
  while IFS= read -r f; do
    rel=$(sed -n "1s|^;; Converted from $t/src/$w/\(.*\) by arbace\.repr\.java\..*|\1|p" "$f")
    [ -n "$rel" ] && [ -n "${org[$rel]:-}" ] || continue
    sed -i "1s|^;; Converted from .* by arbace\.repr\.java\.|;; Converted from ${org[$rel]} by arbace.repr.java.|" "$f"
  done < <(find "$out" -name '*.ae' | LC_ALL=C sort)
  [ ! -f "$out/repr-java-nojavac.edn" ] || sed -i -e "s|$t/src/$w/||g" -e '/:peak-rss/d; /:ms /d; /:native-ms /d' "$out/repr-java-nojavac.edn"
  # the names captured first, then cut (734: grep -rl | head -3 | grep . under pipefail missed ~400 or more such files);
  # judged by the names, not grep's status, which is 2 with names printed when a file could not be read (746)
  local named
  named=$(grep -rlF -e "$root" -e "$t" "$out") || :; if [ -n "$named" ]; then head -3 <<< "$named"; echo "frameworks: the forms above name the checkout" >&2; return 2; fi
  return $st
}

provenance() {
  local w=$1 j s
  s=$(store)
  . "$root/bin/lib/repr-java/host.bash"
  {
    echo ";; The provenance of test/java/frameworks/forms/$w (test/java/frameworks.bash update): read without javac by repr/java"
    echo ";; (JB6), from test/java/frameworks/frameworks.edn's world $w."
    if [ -n "${FRAMEWORKS_READ_EXE:-}" ]; then echo "{:jdk \"java.base pack $(sha256sum < "$root/jdk/platform/java.base.decls" | cut -c1-64)\""
    else echo "{:jdk \"$(repr_java_platform)\""; fi
    echo " :converter {:repr-java \"$(repr_java_reader_hash)\""
    echo "             :host \"$(if [ -n "${FRAMEWORKS_READ_EXE:-}" ]; then echo "native read on $(sha256sum < "$FRAMEWORKS_READ_EXE" | cut -c1-16)"; else repr_java_host; fi)\"}"
    echo " :jars ["
    for j in $(world_lines "$w" | grep -o '"[^"]*-sources\.jar"' | tr -d '"'); do
      echo "  {:path \"$j\" :sha256 \"$(sha256sum < "$s/$j" | cut -c1-64)\"}"
    done
    echo " ]"
    echo " :stubs \"$(cd "$fw/stubs" && find . -name '*.java' | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-64)\""
    echo " :table \"$(sha256sum < "$edn" | cut -c1-64)\""
    echo " :files $(find "$t/forms/$w" -name '*.ae' | wc -l)}"
  } > "$t/forms/$w/provenance.edn"
}

st=0
for w in "${worlds[@]}"; do
  grep -qx "$w" <<< "$worlds_all" || { echo "frameworks: no world $w ($worlds_all)" >&2; exit 2; }
  sources "$w" || exit 2
  [ "$verb" = sources ] && continue
  read_world "$w" || { echo "frameworks: $w: the read failed or declined files ($t/read-$w.log)"; st=1; }
  [ "$verb" = read ] && continue
  provenance "$w" || exit 2
  case $verb in
    update) rm -rf "$fw/forms/$w"; mkdir -p "$fw/forms"; cp -r "$t/forms/$w" "$fw/forms/$w"
            echo "frameworks update: $fw/forms/$w written ($(find "$fw/forms/$w" -name '*.ae' | wc -l) files): commit it" ;;
    verify) . "$root/bin/lib/repr-java/host.bash"
            if diff -r -x provenance.edn "$fw/forms/$w" "$t/forms/$w" > "$t/verify-$w.diff" 2>&1 \
               && repr_java_provenance_same "$fw/forms/$w/provenance.edn" "$t/forms/$w/provenance.edn"; then
              echo "frameworks verify: $w: the forms are the committed ones"
            else echo "frameworks verify: $w: the forms differ ($t/verify-$w.diff)"; st=1; fi ;;
  esac
done
exit $st
