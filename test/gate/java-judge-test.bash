#!/bin/bash
# bin/gate-tests' registration of test/java/judge-test.bash (the judges census's P4, doc/JUDGES-CENSUS.md, "P4 built"; the
# user's ruling of 2026-12-21): bin/java-check's judge of stdout with its varying parts masked, on planted plans and stdouts,
# and java.check's gather and plan over a fabricated record. Seconds, no JVM, no jtreg run.
# needs: exe (stage 0, java.check's gather and plan)
root=$(cd "$(dirname "$0")/../.." && pwd)
exec bash "$root/test/java/judge-test.bash" "$root"
