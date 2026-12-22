#!/bin/bash
# the review's one run: fixtures built and raised, the branch's passes, the review's mutants, then each unit on the evaluator
cd /root/arbace-mac/.tmp/worktrees/trial2
export root=$PWD ARBACE_PATH=$PWD TMPDIR=$PWD/.tmp/tmp \
  ARBACE_HOST_EXE=/root/arbace-mac/.tmp/worktrees/q620/target/seed/arm64/arbace ARBACE_GOROOT=/root/tamago-go \
  GOMODCACHE=/root/arbace-mac/.tmp/q409/gomod CGO_ENABLED=0 GOMAXPROCS=4 GOMEMLIMIT=6GiB ARBACE_MEM_GIB=8 \
  http_proxy=http://127.0.0.1:9 https_proxy=http://127.0.0.1:9 HTTP_PROXY=http://127.0.0.1:9 HTTPS_PROXY=http://127.0.0.1:9 \
  GOPROXY=off ARBACE_SEED_OFFLINE=1 CI_NO_MUSL=1
exe=$ARBACE_HOST_EXE
w=$root/.tmp/rv-passes2
date -u +"start %FT%TZ"
if [ "${SKIP_REAL:-}" != 1 ]; then
( ulimit -v 8388608; "$exe" -e "(load-file \"$w/driver-real.clj\")" ) > $w/real.log 2>&1; echo "real rc=$?"; cat $w/real.log | cut -c1-400
date -u +"real done %FT%TZ"
fi
( ulimit -v 8388608; "$exe" -e "(load-file \"$w/driver-mut.clj\")" ) > $w/mut.log 2>&1; echo "mut rc=$?"; cat $w/mut.log | cut -c1-400
date -u +"mut done %FT%TZ"
fr=$root/.tmp/core-flat/flatrun
one() { local f=$1; shift; local rd; rd=$(mktemp -d "$TMPDIR/rv.XXXXXX"); : > $rd/in
  (cd $rd && timeout 60 $fr "$f" "$@" < in > out 2> err); local st=$?
  printf '%s | st=%s | %s | %s\n' "$(basename $f) $*" "$st" "$(tr '\n' ';' < $rd/out)" "$(grep -m1 '^flatrun: \|^panic' $rd/err | cut -c1-160)"; rm -rf $rd; }
for c in $w/out/*.core; do one $c; done
for c in $root/test/core/kernel/pass2-sample.core $w/out/pass2-sample.fix-sret.core; do one $c; one $c n; done
for c in $root/test/core/kernel/pass-sample.core $w/out/pass-sample.fix-sret.core; do for a in "" d e l; do one $c $a; done; done
for c in $root/test/core/kernel/native-sample.core $w/out/native-sample.fix-sret.core; do for a in "" d o s l J V; do one $c $a; done; done
date -u +"end %FT%TZ"
