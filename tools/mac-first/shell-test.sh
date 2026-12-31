#!/bin/bash
# shell-test.sh PACKAGE KEPT DIR: first.sh over stand-ins for macOS's commands and for the program, whose lines are those of the tests over a64i (KEPT).
set -uo pipefail
pack=$1 kept=$2 dir=$3 n=0
stub() { printf '#!/bin/bash\n%s\n' "$2" > "$dir/bin/$1"; chmod +x "$dir/bin/$1"; }
mkdir -p "$dir/bin"
stub sw_vers 'case $1 in -productVersion) echo 26.7;; -buildVersion) echo 25X1;; esac'
stub sysctl 'if [ "$1" = -n ]; then case $2 in kern.hv_support) echo ${T_HV:-1};; *) echo "Apple M2 Max";; esac; else for k; do echo "$k: 1"; done; fi'
stub uname 'echo ${T_CPU:-arm64}'
stub shasum 'shift 2; sha256sum "$@"'
stub xattr '[ -z "${T_MARK:-}" ] || echo "$1: com.apple.quarantine"'
stub codesign 'echo "codesign $*" >> "$T_LOG"; case "$1" in
  --sign) [ -z "${T_NOSIGN:-}" ] || { echo "no signing" >&2; exit 1; }; grep -q com.apple.security.hypervisor "$4" && sed -i "s/^# plain/# signed/" "$6";;
  --verify) [ -z "${T_NOVERIFY:-}" ] || { echo "$4: invalid signature" >&2; exit 1; }; echo "$4: valid on disk" >&2;;
  -d) echo "Executable=$PWD/first" >&2; echo "Identifier=first" >&2;; esac'

# case NAME STATUS WORD... with the environment of T
try() {
  local name=$1 want=$2 st d w; shift 2
  n=$((n + 1)); d=$dir/$n; mkdir "$d"; cp "$pack"/* "$d/"; echo log > "$d/log"
  cat > "$d/first" <<P
#!/bin/bash
# plain
echo "first \$1 \$(sed -n 2p "\$0")" >> "\$T_LOG"
[ "\$1" = sign-check ] && { echo "the framework takes the program's signature" >&2; exit 0; }
[ -z "\${T_HANG:-}" ] || exec sleep 60
[ -z "\${T_KILL:-}" ] || kill -9 \$\$
cat "$kept/\$1.out"; cat "$kept/\$1.err" >&2
[ -z "\${T_LINE:-}" ] || echo more
exit \${T_STATUS:-0}
P
  chmod 644 "$d/first"
  [ -z "${T_GONE:-}" ] || rm "$d/hello"
  (cd / && T_LOG=$d/log PATH=$dir/bin:$PATH ${SHELL_UNDER_TEST:-bash} "$d/first.sh") > "$d/screen" 2>&1; st=$?
  [ "$st" = "$want" ] || { cat "$d/screen"; echo "FAIL: first.sh, $name: status $st, not $want"; exit 1; }
  for w; do
    case $w in
      !*) grep -qF -- "${w#!}" "$d/screen" "$d/log" && { cat "$d/screen"; echo "FAIL: first.sh, $name: ${w#!}"; exit 1; } ;;
      *) grep -qF -- "$w" "$d/screen" "$d/log" || { cat "$d/screen"; echo "FAIL: first.sh, $name: no $w"; exit 1; } ;;
    esac
  done
  [ "$(head -n "$(wc -l < "$d/first.txt")" "$d/screen")" = "$(cat "$d/first.txt")" ] || { echo "FAIL: first.sh, $name: first.txt isn't the screen"; exit 1; }
  grep -qF -- "$d" "$d/first.txt" && { echo "FAIL: first.sh, $name: first.txt names the directory"; exit 1; }
  w=$(cd "$d" && ls | tr '\n' ' ')
  case $w in *wait.txt*) echo "FAIL: first.sh, $name: files left: $w"; exit 1 ;; esac
}
try good 0 "macOS 26.7 (25X1), arm64, Apple M2 Max" "PASS: hello, line for line" "PASS: idregs, 20 registers" "PASS: the whole test" "first hello # signed" "first idregs # signed" "first sign-check # plain" "INFO: the program with its own signature: status 0" "!Executable=" "!FAIL"
T_NOSIGN=1 try "no codesign" 0 "codesign failed; going on" "first hello # plain" "PASS: the whole test"
T_NOVERIFY=1 try "a signature refused" 0 "INFO: codesign does not take" "PASS: the whole test" "!first sign-check"
T_MARK=1 try "a marked file" 1 "xattr -dr com.apple.quarantine ." "!codesign" "!PASS"
T_HV=0 try "no hypervisor" 1 "FAIL: this needs a Mac" "!PASS"
T_CPU=x86_64 try "another processor" 1 "FAIL: this needs a Mac" "!PASS"
T_GONE=1 try "a file missing" 1 "FAIL: the file hello is missing" "!PASS"
T_LINE=1 try "another line" 1 "FAIL: hello: its lines" "FAIL: idregs: not" "FAIL: the whole test" "!PASS"
T_STATUS=1 try "the program's status" 1 "FAIL: hello: status 1" "FAIL: idregs: status 1" "!PASS"
T_KILL=1 try "the program killed" 1 "FAIL: hello: status 137" "FAIL: the whole test" "!PASS"
T_HANG=1 try "the program hangs" 1 "STOPPED: 20 seconds are over" "FAIL: hello: status 137" "!PASS"
echo "mac-first: first.sh: $n cases as they must be"
