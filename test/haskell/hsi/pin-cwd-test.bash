#!/bin/bash
# bin/hsi's relative paths under the taken GHC pin (queue 732, branch hsi-pin-cwd-1218): when the pinned GHC tree is taken,
# bin/hsi runs itself again in a mount namespace (bin/lib/repr-haskell/ghc-pin.bash's ghc_pin_ns); that run must start in the
# caller's directory, so that a verb's relative files (cmm's and cnodes': the files relative to the working directory) are the
# caller's. Before the fix the run started in $root (bin/hsi's `cd "$root"` came first) and a file of the caller's directory was
# looked for in the checkout's root. The control: `bin/hsi cmm` from a scratch directory, outside any namespace (ARBACE_GHC_NS and
# ARBACE_GHC unset, as bin/core-kernel calls it), on a Cmm file of its own (T9050.cmm's text, `// empty`): it must build. Without
# the pin taken, or where no mount namespace can be made (unshare -m, root), bin/hsi never runs itself again: skipped, and why.
# Never fetches. Seconds. Run by hand: bash test/haskell/hsi/pin-cwd-test.bash
set -u
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/repr-haskell/ghc-pin.bash"
. "$root/bin/lib/not-judged.bash"
ghc_pin_taken || { echo "pin-cwd-test: the pinned GHC tree is not taken ($(ghc_pin_home); bin/repr-haskell ghc take)"; not_judged hsi-pin-cwd "ghc-tree mount-namespace" ghc-tree; exit; }
unshare -m true 2> /dev/null || { echo "pin-cwd-test: no mount namespace here (unshare -m): bin/hsi never runs itself again"; not_judged hsi-pin-cwd "ghc-tree mount-namespace" mount-namespace; exit; }
d=$root/.tmp/tmp/hsi-pin-cwd-test
case $d in "$root"/.tmp/tmp/hsi-pin-cwd-test) rm -rf "$d" ;; *) echo "pin-cwd-test: FAIL: no scratch directory under .tmp ($d)"; exit 1 ;; esac
mkdir -p "$d/caller"
printf '// empty\n' > "$d/caller/pin_cwd_test.cmm"
# (the file is the caller's alone: the checkout's root has none of that name)
[ ! -e "$root/pin_cwd_test.cmm" ] || { echo "pin-cwd-test: FAIL: $root/pin_cwd_test.cmm exists"; exit 1; }
if (cd "$d/caller" && env -u ARBACE_GHC_NS -u ARBACE_GHC "$root/bin/hsi" cmm "$d/out.ae" pin_cwd_test.cmm) > "$d/log" 2>&1 && [ -f "$d/out.ae" ]; then
  echo "ok   bin/hsi cmm from the caller's directory under the taken pin: its relative file read, $d/out.ae written"
  echo "pin-cwd-test: ok"
else
  echo "FAIL bin/hsi cmm from the caller's directory under the taken pin: $(grep -v '^Reflection\|recur arg\|Auto-box' "$d/log" | grep . | tail -2 | tr '\n' ' ' | cut -c1-200)"
  exit 1
fi
