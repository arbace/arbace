# needs-host
# CP130 (c): the oracle's failures in the round trip. g++.dg's run had two files clang cannot dump (one over our 300 s, one a segmentation
# fault of clang's) that made the round trip exit 1 for good, and its 745 rejections were taken on trust. Now the oracle's rejections and
# failures are recorded per corpus by name and kind (test/repr/cpp/roundtrip-oracle.edn, REPR_CPP_ROUNDTRIP_ORACLE): recorded ones do
# not fail the round trip, a new rejection, a new failure or a failure of another kind does.
. "$(dirname "$0")/lib.bash"
export REPR_CPP_JUDGE=clang   # clang's dumps are what this test is about; since CP243 (a) the round trip's own judge, which makes none, is the default
"$root/bin/repr-cpp" cxxdump-build > "$t/build.log" 2>&1 || die "cxxdump-build"
real=$root/.tmp/repr-cpp/cxxdump
mkdir -p "$t/src"
for n in min rej slow crash filt st1; do cp "$root/test/cpp/selftest/min.cpp" "$t/src/$n.cpp"; done
# a cxxdump that rejects rej.cpp as clang does (status 1, a diagnostic), times out on slow.cpp (124) and crashes on crash.cpp (3)
cat > "$t/cx" <<X
#!/bin/sh
for a; do f=\$a; done
case "\$f" in
  rej.cpp) echo "rej.cpp:1:1: error: rejected" >&2; exit 1 ;;
  slow.cpp) exit 124 ;;
  crash.cpp) echo "clang failed (not a rejection)" >&2; exit 3 ;;
  filt.cpp) echo "cxxdump: filter: bad node" >&2; exit 3 ;;
  st1.cpp) echo "driver trouble" >&2; exit 1 ;;
esac
exec $real "\$@"
X
chmod +x "$t/cx"
mkdir -p "$t/res"; echo '#{"tc" "tc2"}' > "$t/res/pending.edn"; export REPR_CPP_ROUNDTRIP_RESULTS=$t/res   # report 043's F6: the corpus has an oracle record, its results are still to be made
: > "$t/list.tsv"
for n in min rej slow crash; do printf '%s.cpp\tc++23\t-std=c++23\t%s\t-std=c++23\n' "$n" "$t/src/$n.cpp" >> "$t/list.tsv"; done
echo '{:files {}}' > "$t/known.edn"
rt() { # rt WORKNAME ORACLE-FILE [options]: the exit status; the verdicts in one line
  local n=$1 w=$t/$1 o=$2; shift 2
  # pending.edn lists the corpora the oracle file has, and the one a --record-oracle run writes into it (report 052's N2: a key it
  # does not have is stale)
  { [ ! -f "$o" ] || grep -o '"tc2\?"' "$o"; case " $* " in *" --record-oracle "*) case " $* " in *" tc2 "*) echo '"tc2"' ;; *) echo '"tc"' ;; esac ;; esac; } | sort -u | tr '\n' ' ' | sed 's/^/#{/; s/$/}/' > "$t/res/pending.edn"
  REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$o \
    "$root/bin/repr-cpp" roundtrip "$t/list.tsv" "$w" --no-objects "$@" > "$t/$n.log" 2>&1
}
vs() { awk -F'\t' '{printf "%s=%s ", $1, $2}' "$t/$1/results.tsv"; }
good='{:corpora {"tc" {:rejected ["rej.cpp"] :fails {"slow.cpp" :timeout "crash.cpp" :crash}}}}'
echo "$good" > "$t/good.edn"
rt w1 "$t/good.edn" --corpus tc; st=$?
[ $st = 0 ] && ok "the recorded rejection and failures do not fail: $(vs w1)" || bad "recorded: exit $st, $(vs w1)"
echo '{:corpora {"tc" {:rejected [] :fails {"slow.cpp" :timeout "crash.cpp" :crash}}}}' > "$t/newrej.edn"
rt w2 "$t/newrej.edn" --corpus tc; st=$?
[ $st = 1 ] && grep -q 'rej.cpp	fail' "$t/w2/results.tsv" && ok "a rejection not recorded fails" || bad "new rejection: exit $st, $(vs w2)"
echo '{:corpora {"tc" {:rejected ["rej.cpp"] :fails {"slow.cpp" :crash "crash.cpp" :crash}}}}' > "$t/kind.edn"
rt w3 "$t/kind.edn" --corpus tc; st=$?
[ $st = 1 ] && grep -q 'slow.cpp	fail' "$t/w3/results.tsv" && ok "a failure of another kind than recorded fails" || bad "kind: exit $st, $(vs w3)"
echo '{:corpora {"tc" {:rejected ["rej.cpp"] :fails {"slow.cpp" :timeout}}}}' > "$t/newfail.edn"
rt w4 "$t/newfail.edn" --corpus tc; st=$?
[ $st = 1 ] && grep -q 'crash.cpp	fail' "$t/w4/results.tsv" && ok "a new failure fails" || bad "new failure: exit $st, $(vs w4)"
# the header line names the corpus as --corpus does
{ echo "#list tc"; cat "$t/list.tsv"; } > "$t/hdr.tsv"
REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$t/good.edn \
  "$root/bin/repr-cpp" roundtrip "$t/hdr.tsv" "$t/w5" --no-objects > "$t/w5.log" 2>&1; st=$?
[ $st = 0 ] && ok "the #list header names the corpus" || bad "header: exit $st, $(vs w5)"
# another corpus (no entry): unrecorded, the failures fail as before
rt w6 "$t/good.edn" --corpus other; st=$?
[ $st = 1 ] && ok "a corpus with no record: the dump failures fail" || bad "other corpus: exit $st, $(vs w6)"
# --record-oracle writes the entry, and the run then passes against it
rt w7 "$t/rec.edn" --corpus tc --record-oracle; st=$?
[ $st = 0 ] && grep -q '"rej.cpp"' "$t/rec.edn" && grep -q ':timeout' "$t/rec.edn" && ok "--record-oracle records this run" || bad "record: exit $st, $(cat "$t/rec.edn" 2>&1 | head -5)"
rt w8 "$t/rec.edn" --corpus tc; st=$?
[ $st = 0 ] && ok "a run against its own record passes" || bad "against the record: exit $st, $(vs w8)"
# a second corpus recorded into the same file keeps the first (g++.dg's record aborted on sorting two entries)
rt w9 "$t/rec.edn" --corpus tc2 --record-oracle; st=$?
[ $st = 0 ] && grep -q '"tc"' "$t/rec.edn" && grep -q '"tc2"' "$t/rec.edn" && ok "a second corpus is recorded beside the first" || bad "second corpus: exit $st, $(tail -3 "$t/w9.log")"
# re-review 032 F3: cxxdump's own filter error (status 3) and a status 1 without clang's diagnostic are not clang's crash: never a kind,
# so a record naming them as :crash does not hold, and a record of the run leaves them out
: > "$t/list3.tsv"
for n in min filt st1; do printf '%s.cpp\tc++23\t-std=c++23\t%s\t-std=c++23\n' "$n" "$t/src/$n.cpp" >> "$t/list3.tsv"; done
echo '{:corpora {"tc" {:rejected [] :fails {"filt.cpp" :crash "st1.cpp" :crash}}}}' > "$t/own.edn"
REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$t/own.edn \
  "$root/bin/repr-cpp" roundtrip "$t/list3.tsv" "$t/w10" --no-objects --corpus tc > "$t/w10.log" 2>&1; st=$?
[ $st = 1 ] && grep -q 'filt.cpp	fail' "$t/w10/results.tsv" && grep -q 'st1.cpp	fail' "$t/w10/results.tsv" && ok "a filter error and a status 1 without a diagnostic fail, though recorded as :crash" || bad "own errors: exit $st, $(vs w10)"
REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$t/own2.edn \
  "$root/bin/repr-cpp" roundtrip "$t/list3.tsv" "$t/w11" --no-objects --corpus tc --record-oracle > "$t/w11.log" 2>&1
! grep -q 'filt.cpp\|st1.cpp' "$t/own2.edn" && ok "--record-oracle does not record them" || bad "recorded: $(cat "$t/own2.edn")"
# re-review 032 F2: recorded names missing from the run are stale as those that now read ok (a count, not a failure)
echo '{:corpora {"tc" {:rejected ["rej.cpp" "gone.cpp" "min.cpp"] :fails {"slow.cpp" :timeout "crash.cpp" :crash "gone2.cpp" :crash}}}}' > "$t/stale.edn"
rt w12 "$t/stale.edn" --corpus tc; st=$?
sm=$(cat "$t/w12/summary.edn")
[ $st = 0 ] && grep -q ':oracle-stale 3' <<< "$sm" && grep -q ':oracle-stale-ok 1' <<< "$sm" && grep -q ':oracle-stale-missing 2' <<< "$sm" && ok "stale: one reads ok, two are missing from the run" || bad "stale: exit $st, $(echo "$sm" | grep -o ':oracle-stale[a-z-]* [0-9nil]*' | tr '\n' ' ')"
# re-review 032 F5: a partial run updates the names it has and keeps the others; --replace-oracle writes the run alone
printf '%s.cpp\tc++23\t-std=c++23\t%s\t-std=c++23\n' min "$t/src/min.cpp" > "$t/part.tsv"
printf '%s.cpp\tc++23\t-std=c++23\t%s\t-std=c++23\n' rej "$t/src/rej.cpp" >> "$t/part.tsv"
cp "$t/good.edn" "$t/part.edn"
REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$t/part.edn \
  "$root/bin/repr-cpp" roundtrip "$t/part.tsv" "$t/w13" --no-objects --corpus tc --record-oracle > "$t/w13.log" 2>&1; st=$?
[ $st = 0 ] && grep -q '"slow.cpp" :timeout' "$t/part.edn" && grep -q '"crash.cpp" :crash' "$t/part.edn" && grep -q '"rej.cpp"' "$t/part.edn" \
  && ok "a partial --record-oracle keeps the names the run does not have" || bad "partial record: exit $st, $(cat "$t/part.edn")"
REPR_CPP_CXXDUMP_EXE=$t/cx REPR_CPP_CXXDUMP_CACHE=$t/cache REPR_CPP_ROUNDTRIP_KNOWN=$t/known.edn REPR_CPP_ROUNDTRIP_ORACLE=$t/part.edn \
  "$root/bin/repr-cpp" roundtrip "$t/part.tsv" "$t/w14" --no-objects --corpus tc --record-oracle --replace-oracle > "$t/w14.log" 2>&1; st=$?
[ $st = 0 ] && ! grep -q 'slow.cpp' "$t/part.edn" && grep -q '"rej.cpp"' "$t/part.edn" && ok "--replace-oracle writes the run alone" || bad "replace: exit $st, $(cat "$t/part.edn")"
# re-review 032 F4: no corpus key, or a key with no record, is said on stderr and in the summary
rt w15 "$t/good.edn"; grep -q 'no corpus key' "$t/w15.log" && grep -q ':oracle-record "none (no corpus key)"' "$t/w15/summary.edn" && ok "no corpus key: said" || bad "no key: $(head -3 "$t/w15.log")"
rt w16 "$t/good.edn" --corpus nowhere; grep -q 'no record for the corpus nowhere' "$t/w16.log" && grep -q ':oracle-record "none for nowhere"' "$t/w16/summary.edn" && ok "a key with no record: said" || bad "no record: $(head -3 "$t/w16.log")"
finish
