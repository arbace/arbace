#!/bin/bash
# review-1206's failing fixture for af856379e (repr/java's nil renaming): src/rv/Canon.java read by repr/java,
# printed back and compiled by the JDK's javac. Fails while an explicit canonical constructor's parameter named
# nil is renamed nil_ (JLS 8.10.4). Needs REPR_JAVA_EXE (javac's tool) and ARBACE_HOST_EXE; JDK: the jdk26u build.
set -u
root=$(cd "$(dirname "$0")/../../../.." && pwd)
here=$root/test/repr/java/review-1206
work=$root/.tmp/review-1206-nil-canonical
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}
mkdir -p "$TMPDIR"
rm -rf "$work" && mkdir -p "$work/cls"
jdk=${JDK:-/root/jdk26u}/build/linux-x86_64-server-release/images/jdk/bin
"$root/bin/repr-java" read "$work/forms" "$here/src" > "$work/read.log" 2>&1 || { cat "$work/read.log"; exit 2; }
"$root/bin/repr-java" print "$work/forms" "$work/java" > "$work/print.log" 2>&1 || { cat "$work/print.log"; exit 2; }
if "$jdk/javac" -d "$work/cls" "$work/java/rv/Canon.java"; then
  echo "nil-canonical: PASS (the printed Java compiles)"
else
  echo "nil-canonical: FAIL: the printed Java does not compile ($work/java/rv/Canon.java)"; exit 1
fi
