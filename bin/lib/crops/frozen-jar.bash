# The frozen v4 jar's bytes by its pin, for the JVM .class crop (queue 650; queue 649's Low): bin/repr-jvm's frozen-jar corpus and
# bin/jvmi's frozen corpus read the jar's class files (unzip, the executable's loader), never run it, so they need its bytes, not a
# JVM. This resolver finds them by the pin test/oracle/frozen-jar.sha256 and never starts a JDK; making the jar is the oracle tier's,
# by hand (bin/lib/frozen.bash's frozen_jar builds it from its tag with the JVM; it is in the keys, this file is not: bin/lib/crops/
# is in bin/lib/version.bash's arbace_crop_paths). Sourced after $root is set.
#
#   crop_frozen_jar_pin NAME   the pinned SHA-256 of NAME (test/oracle/frozen-jar.sha256's "SHA256  NAME" line), or status 1
#   crop_frozen_jar [NAME]     the jar NAME's path (default arbace-for-java-26-v4.jar), the first of:
#                                FROZEN_JAR when set (the override, taken whatever its file name, never passed over);
#                                $root/.tmp/oracle-frozen/NAME;
#                                the main checkout's .tmp/oracle-frozen/NAME (bin/lib/crops/take.bash's crop_main: a linked
#                                worktree's, the clean run's clone's), as the Scheme corpora are read from the main checkout's .tmp;
#                              the first that exists decides: its SHA-256 the pin's, else a refusal (a stale or damaged copy is never
#                              passed over for another). None: a refusal naming the places and the maker. A refusal is one line on
#                              stderr: status 1 when no copy is there (absent), 2 when a copy or NAME is not the pin's; the callers
#                              fail with it.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1
. "$root/bin/lib/crops/take.bash"

crop_frozen_jar_pin() {
  sed -n "s/^\([0-9a-f]\{64\}\)  $1\$/\1/p" "$root/test/oracle/frozen-jar.sha256" | grep -m1 .
}

crop_frozen_jar() {
  local name=${1:-arbace-for-java-26-v4.jar} want got f m places=()
  want=$(crop_frozen_jar_pin "$name") || {
    echo "frozen jar: refused: test/oracle/frozen-jar.sha256 pins no $name" >&2; return 2; }
  if [ -n "${FROZEN_JAR:-}" ]; then places=("$FROZEN_JAR")
  else
    places=("$root/.tmp/oracle-frozen/$name")
    m=$(crop_main); [ "$m" = "$root" ] || places+=("$m/.tmp/oracle-frozen/$name")
  fi
  for f in "${places[@]}"; do
    [ -f "$f" ] || continue
    got=$(sha256sum < "$f" | cut -c1-64)
    if [ "$got" = "$want" ]; then echo "$f"; return 0; fi
    echo "frozen jar: refused: $f is $got, test/oracle/frozen-jar.sha256 pins $want for $name (a stale or damaged copy:" \
         "remove it, or make the jar again by hand, the oracle tier's bin/lib/frozen.bash frozen_jar)" >&2
    return 2
  done
  echo "frozen jar: refused: $name is not on this host (looked at ${places[*]}); it is made by" \
       "hand in the main checkout, the oracle tier's bin/lib/frozen.bash frozen_jar (its tag built on a JDK), or named by FROZEN_JAR;" \
       "this crop's steps only read its bytes and never start a JVM" >&2
  return 1
}
