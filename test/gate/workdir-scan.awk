# test/gate/workdir-scan.awk FILE...: the removals of a directory a caller names that the --work guard (bin/lib/workdir.bash)
# does not cover, one a line (FILE:LINE: TEXT); none prints nothing. Read by test/gate/workdir-test.bash (the places' `script` and
# `site` entries) and test/js/workdir-test.bash.
# A variable is caller-named in a FILE when it is `work`, or when the file sets it from an option's argument (`--X) V=$2`, also
# through realpath) or from the command's arguments (`V=${args[...]}`). A block is a function's body (from `NAME() {` to a `}`
# at a line's start, or one line) or a file's top level. For a caller-named V, flagged (REVIEW-tools-1217 W3; the coordinator,
# 2026-12-17: every --work, every --out):
# - `rm -r... "$V"`, V whole, unless the block set V from the guard (`V=$(arbace_work_resolve ...)`): else the guard alone
#   clears it (jsi_work_clear, arbace_work_clear);
# - `rm -r... "$V/...`, under V, unless the block calls the guard on "$V" (jsi_work_clear, jsi_work_take, arbace_work_clear,
#   arbace_work_take, or sets V from arbace_work_resolve) or takes its work as $1: `work=$1`, a helper given a directory its
#   caller guarded (trusted, not traced: the coordinator's ruling of 2026-12-17; only `work` is trusted so);
# - `rm -r... "$V.SUFFIX...`, a sibling of V, unless the block calls the guard on that sibling ("$V.SUFFIX").
# A removal on a line that sets V to a fixed place under the checkout (`V=$root/...`) is not judged: V is no longer the caller's.
function flush_block(   i, n, v, seg, s, rest, kind, suf) {
  for (i = bstart; i <= bend; i++) {
    seg = lines[i]; sub(/^[ \t]*#.*/, "", seg)
    while (match(seg, /rm -[a-z]*r[a-z]* [^;|&]*/)) {
      s = substr(seg, RSTART, RLENGTH); seg = substr(seg, RSTART + RLENGTH)
      for (v in callers) {
        # V set on the same line to a fixed place under the checkout (`work=$root/.tmp/repr-asm/X; rm -rf "$work"`): not the caller's
        if (lines[i] ~ ("(^|[ \t;])" v "=\\$root/")) continue
        rest = s
        while (match(rest, "\"?\\$\\{?" v "\\}?([\"/.]|[ \\t]|$)")) {
          kind = substr(rest, RSTART + RLENGTH - 1, 1); suf = ""
          if (kind == ".") { suf = substr(rest, RSTART + RLENGTH - 1); sub(/[\/" \t].*/, "", suf) }
          rest = substr(rest, RSTART + RLENGTH)
          if (kind == "/") { if (!(guarded[v] || (v == "work" && param))) out(i) }
          else if (kind == ".") { if (!((v SUBSEP suf) in sguard)) out(i) }
          else if (!resolved[v]) out(i)
        }
      }
    }
  }
  delete guarded; delete resolved; delete sguard; param = 0
}
function out(i) { if (!(i in said)) { said[i] = 1; print fname ":" i ": " lines[i] } }
function scan_line(i,   l, v, m) {
  l = lines[i]; sub(/^[ \t]*#.*/, "", l)
  for (v in callers) {
    if (l ~ ("(jsi|arbace)_work_(clear|take)( [a-z0-9-]+)? \"\\$" v "\"")) guarded[v] = 1
    if (l ~ ("(^|[^A-Za-z0-9_])" v "=\\$\\((arbace|jsi)_work_resolve")) { guarded[v] = 1; resolved[v] = 1 }
    if (match(l, ("(jsi|arbace)_work_(clear|take)( [a-z0-9-]+)? \"\\$" v "\\.[^\"]*\""))) {
      m = substr(l, RSTART, RLENGTH); sub(/^[^"]*"\$/, "", m); sub(/"$/, "", m); sub("^" v, "", m); sguard[v, m] = 1
    }
  }
  if (l ~ /(^|[ \t;])work=\$1([ \t;]|$)/) param = 1
}
function flush_file(   i, l, v, infn, start) {
  if (fname == "") return
  delete callers; callers["work"] = 1
  for (i = 1; i <= nl; i++) {
    l = lines[i]
    while (match(l, /--[A-Za-z0-9-]+\)[^;]*[A-Za-z_][A-Za-z0-9_]*=(\$2|"\$2"|\$\{2|\$\(realpath[^)]*\$2)/)) {
      v = substr(l, RSTART, RLENGTH); l = substr(l, RSTART + RLENGTH)
      sub(/=[^=]*$/, "", v); sub(/.*[^A-Za-z0-9_]/, "", v); callers[v] = 1
    }
    l = lines[i]
    while (match(l, /[A-Za-z_][A-Za-z0-9_]*=\$\{args\[/)) {
      v = substr(l, RSTART, RLENGTH); l = substr(l, RSTART + RLENGTH); sub(/=.*/, "", v); callers[v] = 1
    }
  }
  # blocks: the top level (every line outside a function) is one block, flushed last
  delete said; infn = 0
  for (i = 1; i <= nl; i++) {
    # a comment after the code (`} # ...`) does not hide a one-line function's end
    l = lines[i]; sub(/^[ \t]*#.*/, "", l); sub(/[ \t]+#[^"'$]*$/, "", l)
    start = (l ~ /^[ \t]*[A-Za-z_][A-Za-z0-9_:-]*[ \t]*\(\)[ \t]*\{/)
    if (start && !infn) { infn = 1; fs = i }
    if (infn && (l ~ /^\}/ || (start && l ~ /\}[ \t;]*$/))) {
      infn = 0; for (j = fs; j <= i; j++) { scan_line(j); intop[j] = 0 }
      bstart = fs; bend = i; flush_block_range(fs, i)
    } else if (!infn) intop[i] = 1
  }
  # a block still open at the file's end (its `}` indented, or none) is judged as one, never skipped
  if (infn) { for (j = fs; j <= nl; j++) { scan_line(j); intop[j] = 0 }; flush_block_range(fs, nl) }
  for (j = 1; j <= nl; j++) if (intop[j]) scan_line(j)
  for (j = 1; j <= nl; j++) if (intop[j]) { bstart = j; bend = j; flush_block_keep() }
  delete guarded; delete resolved; delete sguard; param = 0; delete intop
}
function flush_block_range(a, b) { bstart = a; bend = b; flush_block() }
function flush_block_keep(   g, r, s, p) {
  # one top-level line judged against the whole top level's guards, which flush_block would reset
  for (g in guarded) tg[g] = guarded[g]; for (r in resolved) tr[r] = resolved[r]; for (s in sguard) ts[s] = 1; p = param
  flush_block()
  for (g in tg) guarded[g] = tg[g]; for (r in tr) resolved[r] = tr[r]; for (s in ts) sguard[s] = 1; param = p
  delete tg; delete tr; delete ts
}
FNR == 1 { flush_file(); fname = FILENAME; nl = 0; delete lines }
{ lines[++nl] = $0 }
END { flush_file() }
