#!/bin/bash
# bash first.sh: runs two small guests in a virtual processor of Hypervisor.framework and writes all it prints to first.txt.
# It needs no root, opens no connection, reads no file but those beside it and writes none outside this directory. For macOS's bash 3.2.
cd "$(dirname "$0")" || exit 1
[ "$0" = first.sh ] || exec bash first.sh # bash's own messages name the script as it was called: no directory's name is to stand in first.txt

# limited OUT ERR COMMAND...: COMMAND's lines into two files, and its end after 20 seconds (the program itself ends after 10)
limited() {
  local out=$1 err=$2 pid n=0 st
  shift 2
  "$@" > "$out" 2> "$err" &
  pid=$!
  while kill -0 "$pid" 2> wait.txt; do
    if [ "$n" -ge 100 ]; then echo "STOPPED: 20 seconds are over, first.sh ends the program" >> "$err"; kill -9 "$pid"; break; fi
    n=$((n + 1)); sleep 0.2
  done
  wait "$pid"; st=$?
  rm -f wait.txt
  return "$st"
}

verdict() { echo "$1: $2"; [ "$1" = PASS ] || bad=1; }

main() {
  local f g st prog=./first-signed bad=0
  echo "macOS $(sw_vers -productVersion) ($(sw_vers -buildVersion)), $(uname -m), $(sysctl -n machdep.cpu.brand_string)"
  sysctl kern.hv_support hw.ncpu hw.memsize hw.pagesize
  for f in first hello idregs hello.want entitlements.plist; do
    [ -s "$f" ] || { echo "FAIL: the file $f is missing here"; return 1; }
  done
  shasum -a 256 first hello idregs
  if [ "$(uname -m)" != arm64 ] || [ "$(sysctl -n kern.hv_support)" != 1 ]; then
    echo "FAIL: this needs a Mac with an Apple processor, and kern.hv_support 1"; return 1
  fi
  case $(xattr first hello idregs) in *com.apple.quarantine*)
    echo "FAIL: macOS has marked these files as downloaded and would not start the program. Type these two lines:"
    echo "    xattr -dr com.apple.quarantine ."
    echo "    bash first.sh"
    return 1 ;;
  esac
  chmod u+x first || { echo "FAIL: chmod"; return 1; }

  echo "== signing a copy of the program with codesign"
  rm -f first-signed
  if ! cp first first-signed || ! codesign --sign - --entitlements entitlements.plist --force first-signed; then
    echo "codesign failed; going on with the signature that the program came with"
    prog=./first
  fi

  for g in hello idregs; do
    echo "== $g"
    limited "$g.out" "$g.err" "$prog" "$g"; st=$?
    cat "$g.out"; echo "-- the monitor (status $st)"; cat "$g.err"
    if [ "$st" != 0 ]; then verdict FAIL "$g: status $st"
    elif [ "$g" = hello ]; then
      if cmp hello.out hello.want; then verdict PASS "hello, line for line"; else verdict FAIL "hello: its lines are not the expected ones"; fi
    elif [ "$(tail -n 1 idregs.out)" = end ] && [ "$(grep -c '^[a-z0-9_]* [0-9a-f]\{16\}$' idregs.out)" = 20 ]; then verdict PASS "idregs, 20 registers"
    else verdict FAIL "idregs: not 20 registers and the end"; fi
  done

  # Only a question for later: does the signature that was written without a Mac hold too? The program runs with it only if codesign finds it right.
  echo "== the signature that the program came with"
  codesign -d --verbose=2 --entitlements - first 2>&1 | grep -v '^Executable='
  if codesign --verify --strict --verbose=2 first; then
    limited sign.out sign.err ./first sign-check; st=$?
    cat sign.out sign.err; echo "INFO: the program with its own signature: status $st"
  else
    echo "INFO: codesign does not take that signature; the program did not run with it"
  fi

  echo "=="
  if [ "$bad" = 0 ]; then echo "PASS: the whole test"; else echo "FAIL: the whole test"; fi
  return "$bad"
}

main 2>&1 | tee first.txt
st=${PIPESTATUS[0]}
echo
echo "The file to send back is first.txt in this directory."
exit "$st"
