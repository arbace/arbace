# Journal

An append-only log of important decisions and actions, oldest first. Never edit past entries; add
a new entry to correct or supersede one. The goal is that the progress could be recreated from this
log.

This journal starts over after the milestone `arbace-reaps-15-crops-v1`, by the user's decision (2026-12-07: "the journal
reset is important as it is huge now"). It started over the same way at the two freezes and after the milestones
`arbace-inside-itself-v1`, `arbace-interprets-go1.27.1-v1`, `arbace-reaps-3-crops-v1`, `arbace-reaps-3-crops-v2` and
`arbace-reaps-4-crops-v1`. The history before it is on the frozen branches, at six tags, and in git history:

- 2026-10-06 to 2026-10-08 (the class forms, j2c, the vendored and self-hosting Clojure, the work
  for Java 26, the g2c survey): on
  [`arbace-for-java-26`](https://github.com/arbace/arbace/blob/arbace-for-java-26/doc/JOURNAL.md),
  tag `arbace-for-java-26-v1`;
- 2026-10-08 to 2026-10-11 (milestone B1a: g2c, c2g, jrt, the evaluator, the Go executable and
  its feature completion, the freeze of the Go build): on
  [`arbace-for-golang`](https://github.com/arbace/arbace/blob/arbace-for-golang/doc/JOURNAL.md),
  tag `arbace-for-go1.27.1-v1`;
- 2026-10-11 to 2026-10-15 (the `.ae` sources, c2a, B1b the box and its milestones
  `arbace-box-amd64-v1`, `arbace-box-arm64-v1`; the standalone Arbace S1-S8 and the milestones
  `arbace-seed-is-go-v1`, `arbace-inside-itself-v1`): at the tag
  [`arbace-inside-itself-v1`](https://github.com/arbace/arbace/blob/arbace-inside-itself-v1/doc/JOURNAL.md)
  (main's `e0ad476`);
- 2026-10-15 to 2026-10-20 (S9, Go's toolchain as forms; the docs' audit; the build's speed; the
  renames to repr/java, repr/go, repr/clojure, c2j and j2g; Futamura's F2-F7; repr/java print;
  repr/haskell R1-R6 and HR25; repr/rust RR1-RR6; goi GR0-GR10, the arm64 box check, GC81, and
  the milestone `arbace-interprets-go1.27.1-v1`): at the tag
  [`arbace-interprets-go1.27.1-v1`](https://github.com/arbace/arbace/blob/arbace-interprets-go1.27.1-v1/doc/JOURNAL.md)
  (main's `965cbed3`).
- 2026-10-20 to 2026-10-27 (the Go parser GP1-GP8 and its surveys; the Java front end's native parser,
  converter and attribution JN8-JN9d; Java's conformance check JC1-JC6b; goi after v1; the REAP survey and
  REAP1-REAP9, the three crops' matrix; three batched re-seeds; the parked sub-projects; the milestone
  `arbace-reaps-3-crops-v1`): at the tag
  [`arbace-reaps-3-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v1/doc/JOURNAL.md)
  (main's `83538e0b`).
- 2026-10-27 to 2026-11-01 (the scripts' sweep; the efficient gate GT1-GT7 and its clean run; REAP's small and medium
  leftovers: JC4b, JC4c, Clojure's deferred cases, JN9e, JN9f and JFS133, RPS150, RPS97 and RPS161; bin/java-check's
  shadowed judge and the Java levels re-recorded; two re-seeds; C23's survey and C1-C3; the net/http survey, NH0 and
  NH1; the OCaml, Scheme and C++23 surveys; the milestone `arbace-reaps-3-crops-v2`): at the tag
  [`arbace-reaps-3-crops-v2`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v2/doc/JOURNAL.md)
  (main's `c4f85ace`).
- 2026-11-01 to 2026-11-07 (the merge window after v2; C8 and C9, C the fourth row, and its re-seed window; the test
  budget, GT8's compressed corpora and tiers, the staging branch `next`; the crops unparked and surveyed, OCaml, Scheme,
  C++, LLVM IR, Haskell, Rust and Python on branches; the re-seed `d5548e72`; the clean run of the four crops and its two
  reruns; the milestone `arbace-reaps-4-crops-v1`): at the tag
  [`arbace-reaps-4-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-4-crops-v1/doc/JOURNAL.md)
  (main's `a4a84533`).
- 2026-11-07 to 2026-12-08:
  - the merge batches 1 to 4 and eleven new REAP rows: C++, Scheme, OCaml, Python, LLVM IR, Rust, Haskell, x86-64, arm64 and
    RISC-V assembly, and WebAssembly;
  - `bin/crops-score`, with each crop's completeness, maturity and independence brought to 100;
  - the gate's diet GD1-GD4, the crops tier and the cover, the oracle tier and its records, and the heavy lock's slots;
  - the JVM-free essential gate, java.base's completion JB0-JB5, and the seeds `3c48859d` and `c8aea390`;
  - the Ghidra demo, the kernel demo's K1, the alliin harvest and the core survey;
  - the milestone `arbace-reaps-15-crops-v1`.

  It is at the tag
  [`arbace-reaps-15-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-15-crops-v1/doc/JOURNAL.md)
  (main's `cc380a1e`).

## 2026-12-08: the milestone's essential gate, the tag `arbace-reaps-15-crops-v1`, and the journal starting over

The first run of the milestone's essential gate failed on two RISC-V steps, and nothing was pushed. After the shared corpus was
extracted again, the gate was run again on the same commit and passed. Then main was pushed, the tag was pushed, and the journal
started over.

### The first run: two steps failed (the shared corpus)

- The gate: `bin/gate` in the worktree `next` at `cc380a1e7` (gate_key be3d7933e0b62a1d2e18, the build cached), 19:57-22:28 UTC,
  150m04s, rc 1. 55 steps run, 3 skipped, 5 crop subsets deferred to the night (cpp, ocaml, llvm: their crops' paths unchanged),
  arm64-host absent. 53 ran and passed, among them java-compiled (428 of 428 tests, 1,950 s), diffcheck, suite-go, oracle-go,
  goi-check, reap, crops-score, records-check, claude-md and every RISC-V step but two. The gate's processes peaked at 39.5 GiB and
  MemAvailable stayed at or above 21.5 GiB. pyi-aot-runtime went over its declared :mem-gib 6 (peak 6.6 GiB), a nit for later.
- The two failures: asm-riscv64-essential and asm-riscv64-obj-essential, each in a few seconds: "repr-asm:
  /root/arbace/.tmp/asm/src/llvm-project-23.1.5.src/llvm/test/MC/RISCV missing: bin/repr-asm corpus extract".
  - The main checkout's shared extract `.tmp/asm/src` had no llvm RISC-V members (`lib/Target/RISCV`, `test/MC/RISCV`,
    `test/MC/Disassembler/RISCV`, `lld/test/ELF`), but its stamp `.corpora.sha256` (2026-12-02) equalled `test/asm/corpora.edn`'s
    SHA-256. So `bin/repr-asm corpus ensure` answered "current" and extracted nothing.
  - The journal had noted it (2026-12-07, queue 623 and RV9): the RISC-V line's checks ran on extracts of their own
    (`REPR_ASM_SRC`), and the shared copy was left untouched. Before this gate the two steps had never run against the shared copy
    and had no pass in the store. My slip: I did not re-extract before starting the milestone gate.
- Not a fault of the line's code or records: the gate's other RISC-V steps (rv64i-essential, rv64i-synth-essential,
  rv64i-go-essential, rv64i-go-native, asm-riscv64-decode-essential, ...) passed.
- After the gate (no build running): `bin/gate --prune --cheap` trimmed Go's cache (50.7 GiB, 7,817 entries, 23.1 GiB removed; 12
  GB free then 35 GB). `bin/repr-asm corpus extract` took 7 s, rc 0, and extracted musl's 6 members, llvm's 18 and gcc's 3; the
  RISC-V directories are now present. Then the two steps' commands by hand, not a gate (`.tmp/rv-steps-byhand.sh`), both rc 0:
  - asm-riscv64-essential (78 s): the round trips rv-musl 12/12, mc-riscv 606/606, mc-riscv-dis 17/17, lld-riscv 122/122 and
    rv-go 47/47; encode-check, relax-check and go-encode-check ok (encode 5,559, error 3,090, print 5,565); every control fails as
    it must.
  - asm-riscv64-obj-essential (63 s): 19 files, 1,127 of 1,127 CHECK lines met; its six controls fail as they must.
- Nothing was pushed after the first run: main, origin and the tag were left untouched, and next stayed at cc380a1e7.
- The fault in the code, fixed on the local branch `asm-ensure-1208` (64857dacf, from cc380a1e7, not pushed), for after the tag:
  - `bin/repr-asm`'s `ensure` trusts the stamp alone; it should also check that each pin's `:extract` members exist and
    re-extract when one is missing.
  - `extract`'s loop returns only the last pin's (gcc's) status, so a failed tar of musl or llvm is masked and the stamp is still
    written; it should fail on any tar.
- Considered, after the first run:
  - (a) stopping there, with a summary for the user;
  - (b) running the gate again on the same commit, which the store limits to the two failed steps and the canary.

  Taken: (b), and see "The rerun" below for why.

### The rerun on cc380a1e7: passed

- The rerun (`bin/gate --plan` first: 3 to run, 49 skip): `bin/gate` in `next` at `cc380a1e7`, ended 22:38 UTC, 1m55s (137 s with
  the launcher), rc 0. It ran asm-riscv64-essential (58 s), asm-riscv64-obj-essential (63 s) and claude-md (the canary), all ok.
  49 steps were skipped at their passes from the first run, 5 crop subsets were deferred to the night as before, and arm64-host
  was absent.
- Why the session started the rerun without the user's word:
  - the user's goal check (the /goal "100% for rust and riscv") reported that the goal needs a passing gate;
  - the user had ruled "one essential gate, run without asking" for this milestone;
  - the commit was the same, the fault was the host's shared corpus and not the commit, and the store runs only what has no pass.

  The session read the rerun as that one gate completed, not as a second gate. On a failure nothing would have been pushed.
  The user may read it otherwise; the tag and main stand on the rerun's pass.

### main, the tag and the journal

- main: fast-forwarded from `24aeb29ac` to `cc380a1e7` (331 commits; no blob over 50 MB) and pushed to origin.
- The tag `arbace-reaps-15-crops-v1`: annotated, on `cc380a1e7`, pushed to origin. Its message holds the crops and versions,
  `bin/reap`'s passes by cell, crops-score, and the gate's two runs.
  - No re-seed: the seed stays `c8aea390`.
  - No clean run, by the user's decision of 2026-12-07.
- This journal starts over (the user, 2026-12-07 and 2026-12-08: on a pass, the tag pushed and main's journal reset without
  waiting for the user).
  - The earlier one is at the tag: 38,893 lines and 1,321 entries, from 2026-11-07 to the milestone's last records.
  - CLAUDE.md's Records paragraph, README's list of documents and the agenda's history name the tag's journal.

### Where things stand, and next

- Where things stand (doc/AGENDA.md):
  - fifteen crops, the REAP matrix's 60 of 60 cells at 100% completeness;
  - every crop at 100/100/100 (`test/crops/scores.edn`);
  - doc/FULL-SUPPORT-SURVEY.md, "REAP v4's divergences".
- Next (doc/AGENDA.md, "Next, in rough order"):
  - `asm-ensure-1208` (`64857dacf`) into next;
  - MLIR's row (ML11);
  - the kernel demo's K1 fixes (`mac/kernel-k1-1207`);
  - JO5's masked gate, the Ghidra re-judge, D628-2 and MLS6;
  - RF14a phase 3;
  - the class-file and JavaScript crops, and the nine jdk26slim modules.
- The user can retire /root/alliin and /root/jdk26slim now: main is pushed with the harvest (the user's own action).

## 2026-12-09: `.tmp/` and the branches cleaned up (the user)

The user: "clean up .tmp/ seriously: delete all the mess that are obsolete and useless ... let's approximate a clean state", then
"then clean up the branches too". Nothing was running. The rule applied is the user's of 2026-12-06 for `.tmp/kept` (delete what
nothing cites, compress what something cites), with the memory's checks: every path grepped in the journals at the tags, the
agenda, the handoff, the memory, committed files and the live worktrees' scripts and caches; symlinks into each path looked for.

- **`.tmp/`: 104 GB to 72 GB, the disk 46 to 78 GB free; 33.7 GiB removed.** Every path removed, with its size and date, is listed
  in `.tmp/keep/deleted-1209.txt`. The text of what was removed (logs, scripts, reports, records under 1 MiB: 85,428 files) is in
  `.tmp/keep/archive-1209.tar.zst` (106 MB), so the scratch the committed surveys cite (`.tmp/gt7`, `.tmp/jn9e`, `.tmp/goal`,
  `.tmp/indep-audit`, the nights' directories, ...) can still be read. Removed:
  - one-off scratch at `.tmp/`'s top (1.5 GiB; October to 2026-12-07: survey scratch, nights' logs, old handoffs but the newest,
    `HANDOFF-1124.md`, old copies of `bin/heavy-lock`, `.tmp/runs`' finished scripts but `rejudge-main-1207.sh`, the Ghidra re-judge's);
  - the main checkout's own tool caches untouched since 2026-11-10 at the latest (4.1 GiB: repr/java's checks, j2g's host, goi's
    check, the C checks, `gocache`, the parked box's scratch; the tools remake them). The caches the worktrees share through the
    main checkout (`gate-exe`, `gate-pass`, `gate-clean`, `c1`, `llvm`, `asm`, `jdk26u`, `scheme`, `wasm`, `repr-python`,
    `rust-1.99.1`, `oracle-packs`, `ppref`, `java-check`, `shared`, ...) were left alone;
  - `.tmp/keep`'s directories (11.4 GiB; their text in the archive) and the archives nothing cites; the cited archives and
    `.tmp/kept`'s three of 2026-12-06 (now `.tmp/keep/kept-1206/`) stay;
  - Ghidra's superseded rounds in `.tmp/ghidra/work` (4.2 GiB: the dated runs of November and the rounds `test-g1-job4-1203-6`
    and `test-g2-n2-1205-4`, whose results are committed in the demo's repositories); the canonical work directories the
    re-judge uses stay;
  - seven merged, clean worktrees (`alliin-harvest-1208`, `asm-rv-1207`, `c6-rec-c084e662a`, `core-survey-1208`,
    `ghidra-main-1207`, which `rejudge-main-1207.sh` makes again at main, `jb5-host-1208`, `rust-record-vectors-1207`) and four
    Ghidra worktrees (`ghidra-g3t-wt`, `ghidra-status-wt`, `ghidra-pub-wt`, the leftover `ghidra-rec-wt`), 12.5 GiB;
  - next's own one-off scratch older than 2026-12-08.
- **Kept on purpose:** `rust-threads-1207`'s worktree, though merged: RF14a's Rust front caches (`rf14a-compiled-front/.tmp/
  rust-front`, `c2kit`) name its `.tmp/rust-front` and `.tmp/repr-rust/apks` over a thousand times (two of them symlinks, replaced
  by copies). It goes when RF14a is done. The unmerged worktrees (`asm-ensure-1208`, `kernel-k1-1207`, `rf14a-compiled-front`,
  `rust-host-1203c` with its two modified records), `next`, `queue-wt`, `.tmp/kernel-demo` and `kernel-demo-wt`, and
  `ghidra-g2h-wt` stay.
- **Branches: mac 208 to 34, local 82 to 16.** Deleted: every branch merged into main (but main, next, queue, oracle-packs and
  the frozen branches); those inside another kept branch (MLIR's first round inside `mlir2-1208`, `600-c6-trees{,-s33-3}`,
  `oc-compiled-1122`); those whose commits main holds by patch or subject (`600-next-s31b`, `review3-1206`,
  `rust-record-s32v-1207`, `rust-record-std-s33-1207`, `600-s32v`); and the Rust queue 600's data and journal branches of the Mac
  (`600-c6-trees-s33-4`, `600-front-*`, `600-handoff-1207`, `600c-s33`, `600e-*`, `600f-other-cases`, `600h`) and `626-census`,
  done with the milestone. Every deleted branch and its SHA: `.tmp/keep/deleted-branches-1209.txt`; the 27 unmerged ones in
  `.tmp/keep/branches-1209.bundle` (prerequisite main). Kept: the pending work, MLIR's `mlir2-*`, JB0-JB4 and JB6
  (`jb0-data-1207`, `jb1-1207`, `jb2-1207`, `jb3-1207`, `620-jb4-varhandle`, `628-jb6-part1`), `repin-1207`, `j2g-classlit-1206`,
  `kernel-demo-survey-1207`, `kernel-k1-1207`, `rf14a-compiled-front`, `asm-ensure-1208`, `rust-host-1203c`, and the user's
  archive `oc-compiled-records-1206`. origin is untouched (main and the frozen branches).

## 2026-12-09: the user's rulings 633-D19 (a) and on `rust-host-1203c`

Asked as decidables (the user: "Ask the decidables"):

- **633-D19 (a), n/a** (MLIR's row, doc/mlir/ROW.md §5 on mac/mlir2-1208): the oracle records' `:expected-error` rows (sections
  that expect errors, which mlir-opt rejects, so the judges give no verdict; 1,543 a judge on mlir2-1208 3280daa76, about 1,600 when
  asked) are n/a, extending D633-11 (a): the same sections as read's `:expects-errors`, ruled n/a. Outside the denominator. The
  alternatives were `:by-design` in a classes file of the row's (track D's interim, as built) or in track P's class files. Sent to
  the Mac, who replaces D's interim class.
- **`rust-host-1203c`: archived and removed** (the recommended option; the others: merge its H7 into next, or leave it). The
  worktree (2026-12-03, queue 600 H7: Rust's UI pin widened to every 10th run-pass program, two commits not on main) also held two
  uncommitted record files, `test/rust/records/rust-front-rsi.{tsv,sha256}`. Rust is at 100/100/100 without them. Their patch
  (318 lines) and the text of its `.tmp` (2,386 files) are in `.tmp/keep/rust-host-1203c/`; the branch stays on mac at
  `a499435f1`; the worktree and the local branch are removed (2.8 GB). The disk: 81 GB free.

## 2026-12-08: kernel-demo K1 on Arbace's side: repr/c's GNU gaps, extended asm as forms, the kernel's TUs printed back

- **The task** (the main session's brief, K1 of the kernel demo; doc/KERNEL-DEMO-SURVEY.md §8 on `kernel-demo-survey-1207`
  `5813d4821`, KDS12 (a) decided by the user 2026-12-07): repr/c reads every C translation unit of the minimal Linux 7.3.8 kernel
  (539, gcc's `-E` output with the kernel's own flags from Kbuild's `.cmd` files) into forms and prints them back, and the kernel
  built from the printed C boots as the reference. Branch `kernel-k1-1207` from mac/n3-1206 `24aeb29ac`; the subject pinned by K0
  (`/root/kernel-demo`, `pin/linux.edn`), its tree and builds in the store (`.tmp/kernel-demo`), nothing of the kernel committed.
- **repr/c, general GNU C, each with a fixture of `test/c/c23/`** (gnu_*.c, their mode from dg-options, which
  bin/lib/repr-c/c23check
  now passes to gcc in place of -std=c23; `ref-syntax-gcc15.tsv` re-recorded, 68 files; corpora.edn's c23 count 68):
  `__typeof_unqual__`/`__typeof_unqual` keywords in every mode (gcc's RID_TYPEOF_UNQUAL, D_CONLY); `__auto_type` among
  qualifiers and storage classes (c_parser_declspecs' RID_AUTO_TYPE; `:c/auto-quals`, the checker qualifying the initializer's
  type); extended asm as SPEC §7.9's form (CS76 (b) in effect, by KDS12 (a)), ci's builder and checker reading it; an empty member
  declaration (`struct { void *lock; ; }`, DEFINE_LOCK_GUARD_0) no member, was `int int;`; an enum's trailing attributes
  (`enum e { A } __attribute__((__packed__));`) printed, were dropped; line markers printed as `# N "file"` (gcc's
  -fpreprocessed names the object's FILE symbol from such a first line only: libcpp's read_original_filename); `bin/repr-c
  reprint`; `__auto_type` as a for's declaration (`for (__auto_type p = ...)`, the kernel's scoped user access, was refused);
  a plain character constant's value under `-funsigned-char` (`'\377'` 255, as gcc; it was -1 whatever the options: n_tty.c's
  `c == '\377'` on a u8 printed `c == -1`, its object's PARMRK doubling folded away, the one object found differing in code).
  Found by the kernel: the empty member, the enum's attributes, the marker's spelling (lib/string.c, init/calibrate.c,
  and the object's FILE symbol).
- **Speed:** place-directives! scanned a list's items for each directive: a `.i` file's thousands of line markers among thousands
  of top-level items made convert quadratic (lib/cmdline.c, 415 KB: 28.6 s of 33; init/calibrate.c, 900 KB: 96 s). Fixed by a
  binary search over the list's ordered main-file items (main-index, by owner; a Long index, as the loop's: an Integer key missed
  the printer's HashMap and dropped pp_elifdef.c's last #endif, caught by c-c23). On stage 0 a changed namespace is evaluated
  whole (about twice the compiled time), so the kernel run used an overlay (the demo's `bin/lib/k1_overlay.py`): the base's
  repr/c (stage 0's compiled copy) as the source path and only the top-level forms the branch changed evaluated over it, the
  same code (the printed C's digests equal to the branch's own runs on the TUs run both ways).
- **C's checks:** the corpora's round trips equal or known as before but two classes of the evaluated host (stage 0 evaluates a
  changed namespace from the checkout): torture-compile's limits-externdecl.c (and, under the host's load, gcc-c23's
  c23-binary-constants-1.c: 153 s on the base's compiled repr/c, 157 s with the branch's forms) past the evaluated read's 120 s
  budget (`eval-limits`), and torture-compile's limits-{pointer,exprparen,declparen,structnest}.c a stack overflow in the tree
  check, which the base's compiled parse on stage 0 shares (their recorded passes are a compiled host's); c-dg-essential 92 of 92,
  c-check-essential and c-aot-essential pass (compcert/fft.c past its time under load, passing alone), `bin/ci repl-session` and
  c2j-check (27 sources) pass
- **The kernel:** 539 of 539 vmlinux units (gcc `-E` with each unit's Kbuild command) read, printed in `:full` byte for byte, and
  their `:lines` print compiled by the unit's own command and objtool step to the reference's object byte for byte; the 539
  printed objects linked by Kbuild's own steps (3 recompiled, none a printed object): vmlinux, bzImage and System.map equal to the
  reference's; booted twice by the reference VMM: 128 of 129 lines byte for byte, the 129th the kvm-clock sched offset (KDS6's
  timing class), `bin/judge-boot` passing; the controls (a constant changed in lib/bcd.c's print, bcd's print compiled as
  lib/ctype.o) each giving another object. The demo's driver and records on `/root/kernel-demo`'s branch `k1-print-proof`
  (`b148736`), not merged. About 80-180 s a unit on stage 0 with a run-time overlay of the branch's changed forms, one unit at a
  time under the heavy lock (8 GiB): about 14 hours
- **Alternatives considered:** reading with the port's own preprocessor (KDS12 (b), later); level 1 (the `:lines` print read
  again) at scale: it doubles the time and the objects' equality is the stronger judge of the `:lines` print, so it did not run
  (`--reread` on
  demand); a compiled host for the branch (`bin/arbace-go --build`,
  about 30 GiB) was not run beside the essential gate's 33 GiB build: proposed (KDS20).
- **Refused:** a detached rerun of torture-compile's limits-externdecl.c alone at a larger read budget (120 and 900 s) under the
  heavy lock (12 GiB) was refused by the session's safety check and not run; the file stays in its `eval-limits` class here. The
  kernel's units were read across the branch's states (each row its own run, the record naming the last commit), the char
  signedness given to the read only since n_tty.c's rerun: a unit read before prints a `'\2xx'` constant signed, its object equal
  all the same.
- **Proposals:** KDS20 a compiled host for K1-scale reads (stage 0 evaluates the branch's changed repr/c; a re-seed or the gate's
  build makes the reads about twice as fast); KDS21 header units or a parse cache across units (each unit reads the same ~2 MB of
  headers again: the lever for K2's budget, CS30 (a)); KDS22 ci's checker over the kernel's units (K1 read and printed, did not
  check); KDS23 stage 0's stack for deep nesting (torture-compile's limits-* overflow the compiled parse too); KDS24 the
  boot-level mutant (a printed unit's constant changed must change the transcript), beside the object-level controls

(This entry was written on `kernel-k1-1207` against the journal before the reset; moved here unchanged at its merge into next, 2026-12-09, as the agenda planned.)

## 2026-12-09: MLIR's row landed on next (ML11, the sixteenth row)

The user's "keep going with 1-5", item 2. MLIR's row was built on the Mac (queue 633, branch `mlir2-1208` through 3280daa76 and its
row branch `mac/mlir2-row` at bd8258eb7; the plan and every decision in doc/mlir/ROW.md, write-ahead). The landing followed ROW.md
§7, on next:

- `cb9ccfac8`: the merge of `mac/mlir2-row` bd8258eb7 (1,074 files; merge base with main 96df4a116; no conflict). It brings repr/mlir
  (`arbace/repr/mlir{.ae,/}`), mliri and m2g (`arbace/mlir/`, `go/arbace/mliri{.ae,/}`), FileCheck (`arbace/filecheck{.ae,/}`,
  `bin/filecheck`), `bin/repr-mlir`, the records `test/mlir/`, the REAP row in `test/reap/cells.edn`, the crop in
  `test/crops/crops.edn`, the fragment `test/gate/crops/mlir.edn`, MLIR's paths in `bin/lib/version.bash`'s `arbace_crop_paths` (so
  out of every key), N10's shared AOT cache `MAIN/.tmp/mliri-aot` with its rows in `test/gate/caches.edn`.
- `7a4afac4f`: §7's steps 2, 3 and 7. The fragment spliced into `test/gate/steps.edn` by `gate.crops splice` (its groups, 13 steps,
  the crop's entry and controls). The hand edits: `:budgets` `:crops` 12.0 to 12.5 with `:new-crops` `:mlir` and `:shares` `:mlir
  0.5` (MLS20 (a): half a share, as LLVM IR's); `:crop-paths :mlir`; `:crop-pins` `:mlir` (`bin/repr-mlir corpus check`: the
  llvm-project-23.1.5 tarball, C++'s pin too; checked, ok); `:tools` excludes MLIR's namespaces; the `reap` step's `:inputs` gain
  `test/mlir/*.edn`, and with them `test/asm/*.edn` and `test/wasm/*.edn`, which the assembly and WebAssembly rows read and the
  step did not declare; its summary names MLIR. `test/gate/subsets.ae`'s `crop-rotations` gains `mliri-aot` (633-D14), its subset
  consistent (`bin/gate-subsets crops --check`: 108 of 295 programs a night, the essential AOT list kept). CLAUDE.md's REAP
  paragraph: sixteen rows, 64 cells since ML11; MLIR's row described after the assembly rows' (its sources, levels, classes and its
  thirteen steps by tier); `bin/crops-score`'s sixteen crops; `mliri` and `repr-mlir` in the crop paths' lists; `mlir-essential` in
  the crops tier's merged steps. `test/docs/claude-md-test.bash`'s count controls and `test/gate/crops-test.bash`'s gated pins
  follow. `test/crops/scores.edn` re-recorded: MLIR's maturity 0.9167 to 1.0 (its `:gate` item, the steps now gated).
- `4797827e7`: the merge of `mac/mlir2-row-2` e6f44a606 (the Mac's follow-up head from bd8258eb7: 321789d57, `mlir2-1208`'s Q6 and
  an import fix, no cell moved; d6f12a67a, M5; e6f44a606, the re-record). MLIR's read cell 16,254 / 5 / 122 to 16,569 / 5 / 2 (992
  n/a), print 17,153 / 99 / 19 to 17,152 / 99 / 19 (538 n/a: nvvm-target-invalid#1 now rejected at the read). The one conflict,
  `test/crops/scores.edn`, taken from the branch and re-recorded on the landed tree.

The re-records and checks on `4797827e7` (§7 steps 5 and 6): `bin/reap --record` 64 of 64 cells checked, 0 with no check yet, 0
problems (`test/reap/matrix.edn` unchanged against the branch's); `bin/crops-score --record` then `--judge --strict`: 16 crops, 0
facts refuted, 0 problems, MLIR 0.9896 / 1.0 / 1.0 (0.9931 without by design). `make check-makefile`, `bin/markers-check`,
`test/gate/gate-key-crops-test.bash`, `test/gate/caches-test.bash --coverage` (202 names), `test/gate/crops-test.bash`,
`bin/records-check` (9 pairs, 0 problems) and `test/docs/claude-md-test.bash` pass. `bin/gate --plan` plans `mlir-essential` (never
passed); `bin/gate --costs` knows `:mlir` (measuring, GTS222). Its exit 1 is the four oracle-tier steps in no crop
(`j2g-edge-jvm`, `javac-edge-jvm`, `oracle-go-jvm`, `repr-java-suite-jvm`), the same on main. `bin/gate-subsets crops --check`
finds LLVM's, C's dg and Scheme's subsets stale against their rule, also on main; left for their crops.

The decisions the row stands on (ROW.md §5): 633-D9 (the readers), D10 (what the read and print cells read), D12 (the synthetic
corpus in eval; translation and import out of the matrix), D14 (the essential chain and the rotation), D15 (mlir-runner's programs
in eval through an adapter), D16 (L17's `:rejected` bytecode rows in the print cell) and D18 (where `synth eval --aot` runs), taken by
the Mac's D and open to the user's revisit; the user's rulings D633-11 (a) and D633-13 (a) (2026-12-08) and 633-D19 (a) (this
morning's entry); 633-D17, the oracle's records, recommended (b) and wired so at 9b3c69451 on the coordinator's word. The budget,
measured on the Mac's loaded VM (ROW.md §4.1): `mlir-essential` 108.8 s, 1.88 GiB (the chain target 120 s); the nightly chain
`mlir-full` 932.7 s warm against its half share's 864 s, over by 69 s, and 1,187.8 s after a change to m2g; GTS222 keeps MLIR
"measuring" until each step has two passes here. The gate build at next's new `gate_key` (`7ba746101d6c14baf188`, moved by K1's repr/c
and by this landing) is queued under the heavy lock for tonight's essential gate.

## 2026-12-09: MLIR's row after the landing: `mac/mlir2-row-3` (L9, E1j, P7, N12) and the user's rulings 633-N11 (d), 633-N9 (b)

The Mac's follow-up heads to the landing (the entry above), each a fast-forward of next on `mac/mlir2-row-3`, its `gate_key`
`7ba746101d6c14baf188` unchanged (measured on the Mac with `env -u ARBACE_HOST_EXE bin/arbace-go --gate-key` and again here), and
outside MLIR's crop paths only LICENSE.md (the coverage of the new ports), `test/reap/` and `test/crops/scores.edn`. Each was
judged here after the fast-forward: `bin/reap` 64 of 64 cells, 0 problems; `bin/crops-score --judge --strict` 0 problems;
`bin/records-check` 0 problems.

- eaf523183: `mlir2-1208` 063184d1c (next 60510e7a9 merged in): N11 (eval and AOT 624 of 639 runs; deferred 16 to 4), P6
  (`arbace.repr.mlir.rewrite`, a port of mlir-rewrite: print-check 180 of 184), Q6's second group (translate, out of the matrix),
  the two oracle judges re-recorded after M5 (5,981 / 0 / 1,542). `test/mlir/subsets.edn` rewritten by `bin/gate-subsets crops`
  (104 of 296 files: the AOT record holds 296).
- 938a2f49a: `mlir2-1208` 64fe35cc6: Q7's first step (translate 667 of 707), E1j (`:tier-2-op` closed) and L9 (the bytecode writer
  prints textual entries as MLIR holds them; `:textual-print` closed, the new `:distinct-across-textual-entries` 8 rows by design).
  `test/mlir/divergences-bytecode-rejected.edn` dropped: the print cell's bytecode source takes its classes from
  `test/mlir/divergences-bytecode.edn`, which holds `:rejected-by-both` (`test/reap/cells.edn`).
- 969b330a3: `mlir2-1208` fa86498d6: P7 (mlir-opt's `--irdl-file` ported, `arbace.repr.mlir.irdl`: print-check 181 of 184,
  `:irdl-dynamic` closed; the reader's unregistered-dialect flags unified, IR/invalid-unregistered.mlir#1 and #2 `:expected-error`
  to `:pass` in both oracle text records, 5,983 / 1,540 n/a) and N12, the user's two rulings of 2026-12-09, asked and relayed by the
  Mac: **633-N11 (d)**, extending 633-D19 (a): the seven X86/AMX Integration files the pin itself rejects (X86.td requires
  `!x86.amx.tile`, they write `vector<...>`) are `:pin-rejects`, `:kind :na`, citing the ruling; **633-N9 (b)**: mliri's vector
  length defaults to 512 bits (QEMU's and Linux's default; `go/arbace/mliri/interp.ae`'s `VScale` 0 meaning 4), so `:vl-below-svl`
  is empty and ArmSME/load-store-128-bit-tile.mlir#8 passes, its control `vscale-128-tile` at `--vscale 1`.

MLIR's row at 969b330a3: read 16,571 / 5 / 0 (992 n/a), eval 1,220 / 7 / 4 (9 n/a), AOT 1,191 / 3 / 4 (7 n/a), print 17,161 /
107 / 3 (537 n/a); scores 0.9946 / 1.0 / 1.0 (99.8% without by design). Left: eval's and AOT's four (rsqrt.mlir#1, which accepts
only Intel's or AMD's undocumented VRSQRTPS table, and three inline-asm runs that need the asm crop), print's three. Before the user
(the Mac's questions, nothing waits on them): whether 633-D19 (a) extends to L9's bytecode oracle record's `:rejected` rows (the
record, 22,569 rows with 1,458 `:not-read`, stays out of every cell until then), and rsqrt's table (the Mac recommends recording this
host's VRSQRTPS as an oracle record and porting it into x86i). MLS6 (`mac/mlir2-M-tablegen` 100a0d6db: `arbace.asm.tablegen` becomes
`arbace.tablegen`, every TableGen-made table of asm and MLIR regenerated byte for byte) is held for the next key window: it moves
`gate_key` to `dc7ec7c8bd0f44f34299` (`bin/lib/version.bash`, `arbace/j2g/embed.ae`), which tonight's gate build at `7ba74610`
must not lose.

## 2026-12-09: the user's rulings on MLIR's by-design rows, the bytecode oracle record, rsqrt and JO5's nights

Asked by the host (the user's "Ask the decidables", after the estimate of MLIR's completion: 133 rows left in the denominator at
969b330a3, 122 of them by design). Numbered here, in the series of queue 633's DECISIONs (doc/mlir/ROW.md §5):

- **633-D20 (a), all four groups: n/a** (outside the denominator, as 633-D19 (a) did for `:expected-error`; each class's record
  `:kind :na` citing this ruling):
  - (1) the rejected inputs, 33 rows: `:invalid-bytecode` 25 (test/Bytecode/invalid/'s files malformed on purpose, and
    versioning/versioned-op-2.2.mlirbc, newer than the test dialect's 2.0) and `:rejected-by-both` 8 (mlir-opt's parser or verifier
    rejects the section, the writer refuses it: no bytes to compare);
  - (2) mlir-opt's own losses, 71 rows: `:native-props-below-v5` 55 and `:unregistered-props-below-v5` 5 (below
    kNativePropertiesEncoding mlir-opt loses the property's value as Arbace does), `:distinct-across-textual-entries` 8 (mlir-opt's
    reader makes two attributes too), `:test-dialect-1.12` 3 (MLIR 17's files, whose bytes mlir-opt's own writer does not give back);
  - (3) the printer and the verifier, 5 rows: `:empty-entry-block` and `:printer-elides` (the printer's own elisions, in read and in
    print) and `:verifier-self-test` (the verifier's regex self-test under `not mlir-opt`);
  - (4) the test-specific runs, 3 runs in eval and in AOT: `:undefined-contents`, `:transform-not-preserving`,
    `:pipeline-representation`.
- **633-D21 (a): the bytecode oracle record's `:rejected` rows n/a** (633-D19 (a) extended to L9's
  `test/mlir/oracle-bytecode-results.edn`, mlir-opt 23.1.7's bytecode side); the record joins the print cell only once its 1,458
  `:not-read` rows are read, so the cell's completeness never drops for it.
- **633-D22 (a): rsqrt.mlir#1 recorded and ported**: this host's VRSQRTPS (AMD EPYC 7763, Zen 3; the test accepts Intel's or AMD's
  undocumented approximation) recorded as an oracle record, a light job here, and the table ported into x86i and mliri so the test
  passes (the Mac's recommendation).
- **JO5's full proof: not yet.** Tonight only the masked essential gate (`.tmp/runs/jo5-essential-1209.sh`); `bin/gate --full
  --clean` and `--weekly` in the masked namespace wait for the user's word.

Not asked (mechanical, the host's): the four oracle-tier steps in no crop that make `bin/gate --costs` exit 1, and the stale subsets
of LLVM, C's dg and Scheme (`bin/gate-subsets crops` rewrites them).

## 2026-12-09: the user's rulings 633-D23 to 633-D26 on MLIR's remaining classes

Asked by the host for the Mac (queue 633's coordinator, with its recommendations); the user took each recommendation:

- **633-D23 (a)**: the bytecode oracle record's `:props-below-v5` (73 rows, `test/mlir/divergences-oracle-bytecode.edn`, beside the
  print cell, not counted) n/a, under 633-D20 (a) group (2)'s reasoning (below kNativePropertiesEncoding mlir-opt loses the value as
  Arbace does; each row carries mlir-opt 23.1.7's own read-back of the same bytes).
- **633-D24 (a)**: the same record's `:unreadable-by-both` (3 rows, IR/print-unsafe-null-operand.mlir#0 at three versions: neither
  mlir-opt nor Arbace reads the bytes back) n/a, as `:rejected-by-both` (633-D20 (a) group (1)).
- **633-D25 (a)**: the read cell's `:rejected-by-mlir` (2 rows, samples/read-samples.mlir#9 and IR/print-unsafe-null-operand.mlir#0:
  with P9's SSA name scopes, Parser.cpp's scoping, Arbace's reader rejects them with mlir-opt's own error, as mlir-opt does) n/a, as
  `:rejected-by-both`.
- **633-D26 (a)**: eval's `:object-file` (mlir-runner/simple.mlir#13 and #18, `-dump-object-file -object-filename=%t.o` then `ls %t.o`:
  the tests check the program's output and the file's existence, nothing reads its contents): Arbace writes the AOT path's real
  object of the module, m2g's Go compilation of it (not LLVM's ELF), the class notes saying "our JIT's object file is Go's"; a
  placeholder file is ruled out as faking. Both rows to pass.

Also from the Mac: L11 showed none of the bytecode oracle record's 1,458 `:not-read` rows (486 a run) were Arbace's to read (484 a
run texts Arbace's reader rejects with mlir-opt's own error, 2 "not one operation" under -no-implicit-module), now classed `:rejected`
(n/a under 633-D21 (a)); with `:not-read` at 0 the record joins the print cell beside the two text oracle records, as 633-D21 (a)
allows.

## 2026-12-09: the seeds move out of git to release assets (the user's decision)

The user: "moving the seeds out to release assets is inevitable, so take it as decided to be done before the great-great milestone"
(asked 2026-11-29, "decide later" then). Decided: the seed `seed/arbace-seed-go.tar.xz` leaves the tree; each seed is published
as a GitHub release asset of arbace/arbace, git keeping its pin (`seed/arbace-seed-go.tar.xz.sha256`) and where to fetch it, `bin/seed`
fetching by pin and checking it (`--check`, `--build`, `--verify` and `--make` adapted; a fetched seed cached in the main checkout's
`.tmp/`, a row of `test/gate/caches.edn`; the gate's `seed` step and the clean run's fresh clone fetching it). To be done before the
great-great milestone; its design (asset naming, one release per seed or one release holding all, the offline case, the history)
written ahead and brought to the user. Context, measured today: main's history holds 34 seed versions, 478 MB of the local pack's
1,017 MiB; the other binaries in history are the original reference tree's compiled `clojure/**/*.class` (about 810 files, 9 MB,
2026-10-06 to 10-08) and the old jar seed `seed/arbace-seed.jar` (7.5 MB, 2026-10-08 to 10-12). Whether the history is rewritten to
drop them (filter-repo: every commit's and tag's SHA changes, the journals' citations with them) is not decided: until the user
rules, the move takes the seed out of the tree going forward only.

## 2026-12-09: the great-great milestone sketched (the user): arbace-2026 and a fresh arbace

The user: "Rewriting history is not necessary." And the milestone's sketch: the GitHub repo arbace/arbace renamed arbace-2026 (its
whole history kept there), then a fresh arbace repo made from a shallow copy of arbace-2026; in it several side parts trimmed (the box,
the UI experiments: projects of their own later); the fresh repo only for developing the essentials of the Arbace common
representation with the crops as interfaces (doc/CORE-SURVEY.md). Discussed with the host (its points: the root commit verifiable as
arbace-2026's final tag's tree; the seeds out of git first; the tools that read history from git tags fetched from arbace-2026 by pin;
the box's entanglement with the core, `tamago/goroot` in goi's table and `gate_key`; doc/ and CLAUDE.md trimmed; a freeze point for
the in-flight branches; the proof a clean run in a fresh clone). The user agreed and asked for a survey; ruled: "We should not worry
about the side effects of the GitHub rename" and "The entangled box is to be discussed fairly later". The survey,
doc/GREAT-GREAT-SURVEY.md (proposals GGS1...), is being written on the branch `ggm-survey-1209`.

## 2026-12-09: the great-great milestone's survey ruled: GGS1-GGS24 (a), as recommended

doc/GREAT-GREAT-SURVEY.md (branch `ggm-survey-1209` bf22206bc, merged into next at 0c4dcacdf) laid out the cut (GG1-GG6, about
7.5-12.5 working days and 3-4 nights) and 24 proposals. The user ruled, asked by the host: **GGS23 (a)** GG1 (the seeds out to release
assets) and GG2 (the old history fetched from arbace-2026 by pin, `bin/arbace-2026`) now as light day work, landing together in a
key window (one gate build), GG3-GG5 (the freeze, the cut and the trim, the proof) after MLIR's 100 and JV5 land; **GGS13 (a)** the
trim whole (§4.2: `box/`, the `bin/box-*` scripts, `tamago/goos/`, the box's records and tools, 13 Makefile targets, four box and UI
surveys, and the box-only code in keyed files; the arm64 box corpus moved to `test/asm/`), the entangled parts (§4.3) deferred;
**GGS17 (a)** CLAUDE.md the contract of §5.2 (about 120-150 lines), its detail in a non-binding `doc/LAYOUT.md`, `claude-md-test`
rewritten with it; and **the other 21 as recommended** (GGS1-GGS12, GGS14-GGS16, GGS18-GGS22, GGS24 (a)): the root by `git
commit-tree` of `arbace-2026-final^{tree}` plus one trim commit; the tags `arbace-2026-final` and `arbace-great-great-v1`; one release
per seed (`seed-<id8>`, asset `arbace-seed-go.tar.xz`), git keeping `seed/arbace-seed-go.tar.xz.url` beside the unchanged `.sha256`;
the fetch order `ARBACE_SEED_GO`, the main checkout's `.tmp/seeds/`, the mac mirror's `seeds` branch, GitHub, `ARBACE_SEED_OFFLINE=1`
never fetching; the gate's `seed` step checks only, `stage0` fetches on a build, `--pins` fetches and checks; `git describe --match
'arbace-*'`; the current seed and each later one as assets; `--make` caching and pinning and printing the `gh` and mirror commands
without running them, `bin/seed --published` guarding a push to origin (every upload still asked of the user first); the old
`heavy-lock` versions vendored as fixtures; the rotation's arbace-2026 ancestors listed; harnesses in no step kept; documents kept by
citation, the rest indexed in `doc/ARBACE-2026.md`; the journal starting over at the cut, the agenda rewritten; this host's checkout
staying at `/root/arbace` with a remote `arbace-2026`; the Mac's bare repo at the same path, its `main` and `next` force-updated once
with the user's word; branches ported by `git rebase --onto`; the proof `bin/gate --full --clean --from` the GitHub URL; the oracle
packs staying on their mirror.

## 2026-12-09: GG1 and GG2 built (branch gg12-1209), and the first seed published as a release asset

GG1 and GG2 of the great-great milestone (doc/GREAT-GREAT-SURVEY.md §2-§3, "As built: GG1", "As built: GG2"; GGS3-GGS12 (a)) on
`gg12-1209` (421eb8fc0, on 7e4142785; it moves `gate_key` to 53b97151..., so it lands in the key window with `window-1210`).
GG1: `seed/arbace-seed-go.tar.xz` out of the tree and ignored, its places in `seed/arbace-seed-go.tar.xz.url` (the mac mirror's orphan
branch `seeds`, then the release `seed-c8aea390` in arbace/arbace and in arbace-2026), the pin unchanged; `bin/seed` gains `--fetch`,
`--check [--fetch]`, `--publish-commands`, `--mirror [--push]`, `--published`, `--verify --where` (the fetch order `ARBACE_SEED_GO`, the
main checkout's `.tmp/seeds/SHA256.tar.xz`, the places; the SHA-256 checked; `ARBACE_SEED_OFFLINE=1` fetches nothing); `--make`
prints the `gh release create` and mirror commands without running them; the describes take `--match 'arbace-*'`; `bin/gate --pins`
fetches and checks the seed; `bin/night` runs `bin/seed --published` before a push to GitHub. GG2: `bin/lib/arbace2026.bash` and
`bin/arbace-2026 fetch|check|show|path|worktree|ancestors|test`, three pins by commit and tree id (`arbace-for-java-26-v1` 38a652de /
91a501a6, `-v4` d83d6284 / 6e74d8ce, the seed's printed-from a53c2f83 / 56e9040a) fetched shallow into the main checkout's
`.tmp/arbace-2026.git` from this repository, the mac mirror or GitHub; `frozen_clojure`, `frozen_jar`, `bin/gate --pins`, `bin/seed
--verify` and `seed-units` rewired; heavy-lock-test's old versions vendored as `test/gate/fixtures/heavy-lock-{903b053e4,f9374cfdf}`;
`test/gate/ancestors-arbace-2026.txt` (15 commits) beside `git rev-list HEAD` for the rotations; `bin/gate --clean --from URL`; the
resolver out of every key, as `jdk26u.bash`. Differently from the survey: the mirror's path `arbace-seed-go/SHA256.tar.xz` (§2.2's
`NAME/SHA256.tar.xz`); the places of the old history this repository, mac, arbace-2026, then arbace/arbace. Proof in a `git clone
--no-local --depth 1 --no-tags` of the branch (one commit, no tags, no alternates): `bin/seed --check`, the fetch from the mirror and
the offline refusal, `frozen_clojure`, the pins' commands with a wrong tree id refused, `--verify --where` (23 s), `seed-units` of HEAD
and of a53c2f83, the ancestors list, the describe, heavy-lock-test with its cases 6 and 14 from the fixtures; the new tests
`seed-fetch-test` (19, a tampered archive the negative control) and `arbace2026-test` (15), with gate-key-crops-test, caches-test
`--coverage`, claude-md-test, check-makefile, markers and records-check; the stage-0 build from a fetched seed and the v4 jar's build
in the fresh clone queued under the heavy lock. Not exercised: `--clean --from URL` (a gate run).
The user (asked by the host, 2026-12-09: "Create it now"): the current seed published. `gh release create seed-c8aea390` on
arbace/arbace, target 8334716aa (the re-seed's commit, 2026-11-30), asset `arbace-seed-go.tar.xz` (46,786,924 bytes,
https://github.com/arbace/arbace/releases/tag/seed-c8aea390); `bin/seed --published` on gg12-1209: the mirror holds it, the arbace/arbace
URL answers (the arbace-2026 URL answers after the rename), "can be fetched"; the asset downloaded again: SHA-256 c8aea390..., the pin's.

## 2026-12-09: RF14a, the Rust front compiled (opt-in): built, validated equal, timed

RF14a is the first step of doc/rust/FRONTEND-SURVEY.md's RF14 ("the front end compiled"), on the branch `rf14a-compiled-front`
(from `mac/rust-threads-1207` 1967be4e8; design and log in its `RF14A-NOTES.md`). The perf of 2026-12-08 put 81% of the
evaluated front's samples under the evaluator's frames: the front's namespaces (arbace/rust, arbace/repr/rust{.ae,/}, 57 files)
are `arbace_crop_paths`', which no executable embeds, so stage 0 evaluates them.

- The design (2026-12-08, e6ff8a5b1): the front is a user's program of `bin/arbace-go --build-program` (REAP7).
  - `bin/lib/repr-rust/compiled.bash` writes the program directory: `src/` a copy of the front, the entry `rfexe.main` whose
    `-main` is `arbace.main/main`, so the executable takes `-m`, `-e` and scripts as the arbace executable does.
  - `bin/rust-front exe-build` builds it, kept by the key of the front's sources in the main checkout's `.tmp/rust-front-exe/`.
  - `RF_EXE=compiled` makes `arbace_tool`'s host the compiled front for every Arbace process of `bin/rust-front`, refused when its
    key is not the checkout's. Unset, the default is unchanged.
  - Rejected: `bin/arbace-go --build-java`'s pattern (javac's tool: `--embed`), specific to repr/java and needing keyed edits.
- c2j's survey over the front's 56 units (9f3cb9ede): 55 compiled, 1 refused. `arbace/rust/front/build.ae`'s
  `capture-mutability` recurred a primitive boolean loop local with a boxed `true`; the local is now a boxed Boolean of the same
  value.
- Main merged into the branch (695383568, bb3b4b54e). Its `gate_key` is be3d7933e0b62a1d2e18, and `arbace_aot_key` d2b9e199d930
  and `arbace_runtime_key` 1f8fd557855f equal the gate's build `.tmp/gate-exe/be3d7933e0b62a1d2e18/amd64`. program_base took that
  build as the base, so no base build was needed (about 5.5 hours saved).
- The build (09:02-10:06 UTC, `HEAVY_MEM_GIB=24 bin/heavy-lock bin/rust-front exe-build`, ARBACE_HOST_EXE unset):
  - 1 h 4 m 20 s wall, 86,340 s user CPU, peak RSS 25.7 GiB: c2j 195 s (56 sources, 12,641 classes, 0 failed), j2g 2,180 s,
    Go's build 428 s;
  - the executable `.tmp/rust-front-exe/3036f334cec8a2456c7297be/rust-front`, 1.52 GB.
- The validation: `rsi-build --native-lib` of panics, intrinsics and unwind in the record configuration (rust-threads-1207's
  `.tmp/p1/measure.sh` with the kit's copies; RF11_GOMEMLIMIT 16GiB, GOGC 200, RF11_PROCS 12), evaluated on stage 0 and then
  compiled.
  - Every file of the work directories is equal byte for byte: the IR, the record, build-run.log, the captures, std-iface.edn and
    std-names.edn.
  - The only differences are by design: the line naming the compiled executable, and the probe state's name, whose key holds the
    setting RF_EXE. The kept states are equal with the key replaced.
  - Wall times, evaluated against compiled: panics 418/178 s, intrinsics 1,535/1,008 s, unwind 358/207 s.
  - The kit's `core/modules.txt`, copied from rust-threads-1207, named that worktree's paths. When its key moved (mono.ae changed
    through the merges), core-attrs.edn was regenerated as `{}`.
  - Both files were made afresh, evaluated (2,000 s) and compiled (589 s). They are equal, with 10,598 functions' attributes, the
    same bytes as the kit's original.
  - No fix was needed.
- The timing (14:15-16:35 UTC, `HEAVY_MEM_GIB=40`; RF11_GOMEMLIMIT 40960MiB, GOGC 200, RF11_PROCS 8): threads' whole front,
  compiled.
  - 2 h 19 m 22 s wall, 16,234 s CPU, peak RSS 33.8 GiB, exit 0.
  - `own ... core's bodies from the pack 0, built natively 3258`.
  - `threads.ours.ll` sha256 163e8572..., byte for byte the Mac's evaluated run of queue 632b (2026-12-08, at the callonce fix
    c084e662a).
  - That run's figures: 2 h 11 m 33 s, 17,631 s user CPU, 40.6 GB (632's at N 13: 1 h 53 m, 18,065 s, 40.8 GB).
  - So against 632b: wall +6%, CPU -8%, peak -17%, across two machines (the Mac VM's 8 cores, this host's EPYC 7763).
- The profile of a compiled panics run explains it (`perf record -F 99`, the stripped executable's functions resolved from its
  pclntab by `go tool addr2line`):
  - the evaluator's frames are at 0%;
  - Go's runtime is at 42.9%, the GC's mark and scan at 23.1%;
  - arbace/lang is at 16.3%, arbace/jrt at 13.0%;
  - the front's own compiled packages are under 0.1% of self time.
  - Compiled, the front is bound by the runtime and the collector, which threads' 34 GiB heap weighs more on.
- Not done: an evaluated rerun of threads on this host. The profile settles what it would ask, and it would hold a 40 GiB slot for
  hours into the night's gate build, gate and Ghidra re-judge. It is left as an option for a day slot.
- Next for RF14: the runtime's share (the heap and allocation rate, the reader's EDN parsing, lazy std data).
  - The branch's changes are all `arbace_crop_paths`' (build.ae, compiled.bash, bin/rust-front) or outside every key
    (RF14A-NOTES.md), and the default is unchanged.
  - It is ready to merge into next.
