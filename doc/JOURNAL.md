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

## 2026-12-09 (evening) to 12-10 (night): the day's rulings and results, the masked gate on next, main advanced

Recorded together after the masked essential gate on next (the host kept next untouched while it ran), in the order they came:

- 633-D27 (a) (the user, asked by the host, 2026-12-09 afternoon): IR/invalid.mlir#7 (mlir/test/IR/invalid.mlir:60-66; P9's name scopes moved it from pass to `:canonical-invalid` deferred) is n/a with `:empty-entry-block`'s reason, extending 633-D20 (a) (3): MLIR's printer elides func.func's entry block header (FunctionImplementation.cpp:195-200; AsmPrinter.cpp:3946-3974) while SSANameState numbers the block (:1667-1683), so the print's `cf.br ^bb0` reads back as "reference to an undefined block" (Parser.cpp:992-1008); Arbace's print fails at the same place, 4:9, with the same message (derived from the pinned source; mlir-opt prints it only with -mlir-very-unsafe-disable-verifier-on-parsing). Evidence doc/mlir/OPS-P.md's P9 section (mlir2-P-print db5a3d52c).
- GG1's stage-0 proof correction: the stage-0 build from the fetched seed in the fresh clone was killed by heavy-lock's cgroup caps at 10 GiB (HEAVY_MEM_GIB=8) and at 20 GiB (16); rerun at 32 (result: see below). The v4 jar built in the fresh clone from the pinned worktree d83d6284, its SHA-256 the pin's (1 min 42 s, 1.7 GB).
- The user (2026-12-09, asked about the kernel-demo's completion; the host's estimate: K2-K6 35-51 working days by the survey, about 15-25 at K1's pace, early to mid January; K3, the first units booting in Rust, around 12-18 to 12-20 at the earliest): "We need not hold the milestone for the kernel demo." The kernel-demo continues after the cut, c2r built in the fresh repo (C forms to Rust forms: the crops as interfaces); the agenda's item 4 to say so.
- The user (2026-12-09, after the class-file crop's estimate: JV4-JV9 24-46 working days by the survey, about 12-23 at the pace, the row at 100 around early January; JV0-JV3 built 12-02/03): recorded as the host proposed, "with the note that refinement is possible": the great-great milestone's cut (GG3-GG5) waits for MLIR's 100, and for JV5 if it lands in time (else ported across the cut by `git rebase --onto`, GGS21); the kernel-demo (K2+), the class-file crop (JV4, JV6-JV9), JavaScript (JSS1-JSS28 open) and the nine modules continue in the fresh repo after the cut. The order may be refined by the user. AGENDA's items reworded so.
- The user (2026-12-09, after the scope above was recorded): "Right before GG3, the freeze, you must stop and we will evaluate the state of the achievements that fit before the milestone. Originally i thought, all the planned crops will be in. That would be a proper great-great milestone." So the host stops before GG3 and brings the state to the user; the scope recorded above is provisional until then; the user's original expectation is every planned crop in (MLIR, JVM class files, JavaScript).
- The user (2026-12-09, after the host's estimates: the class files about 12-23 working days, JavaScript 96-168 by its survey): "I think, JVM class files should be completed 100% before the milestone, while JavaScript need not be started until then." So the milestone's crops: MLIR at 100 and the JVM class files at 100 (JV4-JV9: the row in `cells.edn` and `crops.edn`, `bin/crops-score --crop jvm` 100/100/100); JavaScript starts after the milestone; the kernel-demo after the cut; the stop before GG3 stands. JV4 (eval, `bin/jvmi`) started beside JV5 the same afternoon.
- MLIR at 100 (2026-12-09 afternoon): `mac/mlir2-row-3` fa4f857aa (on next 30ed9abef; the Mac's third batch, 1208 6f199686f: N13/N14's inline_asm, VRSQRTPS and the runner's object file, 633-D22 (a), 633-D26 (a); L12's -canonicalize, `:pass-not-simulated` closed; Q8-1's split-file; P9's SSA name scopes, 30 read rows to `:expects-errors` and 2 to `:rejected-by-mlir`, 633-D25 (a); 633-D27 (a) applied at d5d2d9f8a). The row: read 16,540 / 0 / 0 (1,028 n/a), eval 1,228 / 0 / 0 (12), AOT 1,195 / 0 / 0 (10), print 17,131 / 0 / 0 (677); completeness 1.0000, maturity 1.0, independence 1.0; no by-design or deferred row in any cell. The Mac's checks on the tree all rc 0 (reap, crops-score --judge --strict, records-check, --crop mlir, markers, gate-key-crops-test, crops-test, gate --costs, gate-subsets crops --check); gate_key 7ba746101d6c14baf188 unchanged. x86i's amd64 rows (N13's avx and avx512, N14's rsqrt) recorded on this host on top (branch x86i-rec-1209).
- 633's open decisions, ruled by the user on 2026-12-09 when the Mac asked them (relayed by the Mac's report; each as recommended): 633-D28 (a) tier 2 enters none of the MLIR row's cells for now: measured in the reports, its rest listed owed in 633-summary.md, revisited after the great-great milestone (closing E1k (1)); 633-K10 (a) ODS's predicate table behind verify-ods widened to all 48 dialects at once, unmapped leaves refusals (1,409 leaves, 1,026 mappable today), a follow-up after 633 for the host to schedule, M7's dialect-by-dialect reach its start; 633-D17 (b) the judged oracle records (Homebrew's mlir-opt 23.1.7, canonical first) beside their cells, counting nowhere, as 633-D21 (a)'s bytecode record, not a print source; all of 633's as-built decisions confirmed as built (633-D1 (a) entry block names, 633-D2 (a) the canonical judge without elided defaults, 633-I1 (a) FileCheck's port alone, the full list in 633-summary.md).
- JV4 (branch jv4-1209, 7695b8b4d on next 30ed9abef; doc/classes/CLASSFILE-CROP-SURVEY.md "As built: JV4"): the class-file crop's eval level, `bin/jvmi` with its runner `arbace.jvm.run` over four corpora (bytecode-check 911, JV3's 1,342 format mutants, java-check's essential subset 428, the frozen v4 jar's 50 namespaces loaded child-first from their class files), recorded on the gate build at 7ba746101d6c: 2,731 cases, 2,621 pass, 104 pending (`:batch-unbuilt`), 6 deferred, none failing (records `test/jvm/check-eval.edn`, classes `test/jvm/divergences-eval.edn`, the three-ways differential `test/jvm/three_ways.ae` on two ways); JVS8's loader batch (nine loader and four jrt/world commits: the shadow stack at the catching frame, HotSpot's texts per loader error, six exception classes as jdk/forms, Object.clone, interfaces' Object methods and default methods, the frozen compiler's call sites, deserialization and array names of defined classes, the interpreter's frames as jrt's, signature-polymorphic invokeExact/invoke) moves `gate_key` to 49ae3566195c, not built yet (the heavy-lock queue), its cases re-recorded on its build; the whole java corpus measured on its first 369 tests (314 pass, 37 the batch's, 16 classed, 2 stopped). The user's rulings (asked by the host): JVS23 ruled after the batch's build (`:frozen-core`, `:frozen-shadowed` deferred until then); JVS27 (a) dead slots cleared by the verifier's liveness, once per method, in a loader batch (not by design: the crop's 100 needs none); JVS26 (a) the whole java corpus recorded once on the batch's build at night under the heavy lock (6 jobs, 18 GiB, about 15 h), then a rotated nightly subset; JVS21 (a), JVS22 (c) then (a), JVS24 (a), JVS25 (a) as recommended.
- RF14a phases 2-3 (rf14a-compiled-front 9ba7de13d, its own journal entry): merge into next after the gate (key-neutral, crop paths); move RF14A-NOTES.md into doc/rust/; scratch kept in .tmp/keep/rf14a-1209/; then remove the rf14a and rust-threads-1207 worktrees.
- Queue 633 done (the Mac, 18:07Z): the final row `mac/mlir2-row-3` c949e106d (on next 30ed9abef and x86i-rec-1209 47d624e6d), reports/633-summary.md on the queue at 8224cc59a. The row: read 16,541 / 0 / 0 (1,027 n/a), eval 1,228 / 0 / 0 (12), AOT 1,195 / 0 / 0 (10), print 17,132 / 0 / 0 (676); 1.0000 / 1.0 / 1.0; the checks rc 0; gate_key 7ba746101d6c unchanged. The final batch (mlir2-1208 ce2339b62): D-verify (tier 2's C++ verifiers) with D-format5, P10 (verify-ods with K's parse-time hook), P11 (the diag check's `--irdl-file`), L13's follow-ups (633-L13-1..4), M7 item 5 (the predicate table over 18 tier-2 dialects, 1,408 leaves), M7-fix and M7-fix2; v42's three cross-branch interactions (P9's name scopes and type spelling against M7's cases; the seven X86/AMX files n/a at the diag level by 633-N11 (d)); IR/invalid.mlir#7 passes since M7's item 4 (633-M27: an op the verifier rejects printed generic, as AsmPrinter's verifyOpAndAdjustFlags), so it left `:empty-entry-block` (633-D27 (a)'s row no longer fails). Owed (the summary): K10 (a)'s 48 dialects, 892 tier-2 rows needing C++ verifiers, D-verify's leftovers, Target/Wasm's 52 sections (yaml2obj), D-format5's 10 and 633-L13-3's Ch4 (MLIR's own), Q's openmp-target-spmd device part, OpenMP/invalid.mlir#237's one unreproduced print error. Task 634 (JV8 b2j, light, on `jv8-b2j` from jv4-1209 ec6ccde39) given to the Mac (queue 9f24e95a1).
- The user (2026-12-09 evening): an arm64 Arbace executable for the Mac, cross-built from the key window's gate build (`bin/build-go --line-file --arch arm64 ... --print-cache .tmp/repr-go-print-cache --overlay ... --root x509roots KEY20/amd64/j2g/prog`, as bin/arbace-go's build() does per arch; the print from the cache, the compile alone), shipped to the Mac for JV8's light judge on the records' runtime: "of course, go for it" (the host proposed it in place of the user's offer of a jdk26u build for the Mac, which the crop's independence and the Mac's light rules make unnecessary).
- JV5 begun (branch jv5-1209 e699edde9; the survey's "As built: JV5 (in progress)"): alliin's decompiler (github.com/arbace/alliin 6b82f937, from the harvest's tar.xz) read by repr/java into `jvm/alliin/java/` (315 files, `forms.edn`; 281 of 281 converted, 14 by javac's fallback; `bin/javad vendor verify` byte for byte); the JVM oracle once by hand on jdk26u baf63fbe4's image (`test/jvm/alliin/oracle-jv5.edn`: the JVM's self-decompilation fixpoint 281 of 281; P1's ArrayList); javac on Arbace compiles it to the JDK javac's 445 class files byte for byte. The program build (`bin/javad build`, 1 h 25 min, 35.6 GB) failed at repr/go's print (out of memory on a 45 MB form). Three gaps, each a key window's: A, repr/java's `cond-form` repeating else branches (AssignmentExprent.ae 45 MB from 138 KB of Java); B, `java.lang.module` absent from the world (and javac's `--module-version`); C, jrt's ForkJoinPool without the worker-factory constructor. The host's choices (implementation, not the user's): A fixed in the converter, its ripple measured first (a size-bounded rule if the committed corpora would move); B translated into both worlds; C the factory constructors in jrt's own pool now, not waiting for JBS6; jv5-1209 not merged until A's re-read (so the 45 MB file never enters main); the program directory `jvm/alliin/` itself. A, B and C given to an agent (branch jv5-gaps-1209 from window-1210), A and C first, for tonight's key window if ready.
- D628-2 (a) done (branch d628-2-1209 cc2918245, its own journal entry): repr/java's native attribution types each explicit type argument of a `new C<T>()` class tree in the creation's env (7e483021d; qualified `o.new C<T>()` too), sample NewTypeArgs.java; beyond the decision's scope (d153979b4): a qualified type name's qualifier marked a type or package name (`instanceof java.lang.reflect.Method` since n-java-hoist; also the Mac's `:names/hoist` on fully qualified names), a field's `const-value` the field constant (the native read of `gen.EQ`). nojavac-check: samples 24 native / 3 known fallbacks, baseline 183 / 0, javac 2,329 / 0, jdk 4,023 / 1 (jrt's VarHandles.java, a conditional's binding, predating this). The reader hash e8cbc0b5 → 67b637e0; on the final tool jrt-convert update (4,284 equal), javac-vendor convert, java-fixtures and java-check forms all unchanged but the provenance lines. Left: `jdk/javac/edge.edn` rewritten by convert (7 classes' `:exists`) and not committed (in the javac key; the full gate's own tool decides); attr-check samples' one pre-existing fact (TypeAnns' receiver parameter annotation). Into the key window.
- GG1's last proof (2026-12-09 19:43-19:53): in the history-less clone (.tmp/gg12-fresh/clone, gg12-1209 421eb8fc0), `ARBACE_SEED_OFFLINE=1 bin/seed --build --no-aot` from the seed fetched by pin built stage 0 in 598 s (peak RSS 28.9 GB, under heavy-lock at HEAVY_MEM_GIB=32; killed at its 10 and 20 GiB caps before): every rewired reader and the build now shown in a fresh clone. Observation: the gate's `stage0` step (:pre, :always) declares no :mem-gib and runs outside the lock; its Go build peaks near 29 GB.
- Queue 634 done (the Mac, 2026-12-09 evening): JV8's light part on `mac/jv8-b2j` 91258f083 (from jv4-1209 ec6ccde39; crop paths only, gate_key the base's), reports on the queue at 871ac9cfc (634-summary.md and four track reports). b2j, the lifter, with its judge, the fixtures (`test/jvm/fixtures/b2j/`, which found the three loader faults JV4's batch fixes) and the census; the light judgment on stage 0 (`test/jvm/check-b2j.edn`): 730 cases, 724 pass, 6 classed, 1 refused (java 428 / 428; bytecode 63 / 63; format runnable 173 / 174, 1 `:as-classfiles`; frozen 46 / 50, 4 `:as-classfiles`; jls 14 / 15, AnalysisGaps `:condy-unresolved` deferred, `ConstantBootstraps.invoke` in neither the loader nor b2j); b2j never fails where the class files pass; 251 of 251 controls fail as they must; three-ways' b2j column 428 of 428 with the forms; bin/jvmi's frozen-count race fixed (09eb54502). Left for the main host on the batch's build: `bin/jvmi check --way b2j --record`, the fixtures' `record` and `check`, `bin/jvmi aot-b2j` (5 shards under the heavy lock at 24 GiB); JV8's rest re-estimated at 2-4 days.
- JV5's gaps A and C closed (branch jv5-gaps-1209 995424d18, from window-1210 1b5ffdcb5 with jv5-1209 merged; the survey's "As built: JV5's gaps"): A (e02cb181d, 2f94d9c2e) repr/java emits an if's else once under `(label :once-N TEST ELSE)` when its repetition would pass 20,000 characters of source, the printer unfolding it (doc/classes/SPEC.md §5.8; sample OnceElse.java); the unconditional rule would have changed 89 ifs in 65 committed files, the bound none (the largest repeated else 2,208 characters, Gen.java), only six of alliin's; alliin's forms 52 MB to 7.4 MB (AssignmentExprent.ae 45,222,146 to 506,059 bytes), `bin/javad vendor convert` and `verify` byte for byte; `bin/repr-java check`, the samples' round trip `--text` and front-check pass. Limits: the printer does not fold `||` (one alliin if re-crosses the bound when read again), the printed alliin not javac's classes byte for byte (the printer's known gaps). C (995424d18) jrt's ForkJoinPool takes its worker factory (the four-argument constructor, `ForkJoinWorkerThreadFactory` and its default, `ForkJoinWorkerThread` a stand-in with a variant, j2g's class-supers, the manifest regenerated); `TestForkJoinFactory` and a j2g slice pass. Keys: gate_key a7ad7bee..., javac key 25eb74b0.... B (java.lang.module) waits for window-1210's JB3, which adds java.lang.module to jdk/sources.txt: likely only a javac tool at the window's key and `--module-version` checked on it.
- window-1210 at 96186e828 (its own journal entry): the window plus next 30ed9abef; gate_key 3ea26cd63c7a3475916e..., javac key 8abb02f3ced136091975; javac's tool at that key (11,919 s, stage 0 the host) and `bin/jrt-convert verify` on it, 3,057 s, 4,100 Java files (3,885 native, 215 by javac's fallback), 4,364 forms and 203 data files byte for byte the committed jdk/ (only provenance's `:host` differs, which verify ignores); the first tool build had stopped on 11 duplicate Go names in jrt (JB3's java.lang.module.Configuration and Resolver against javax.security.auth.login.Configuration and javax.naming.spi.Resolver), the JB3 classes renamed `Module_Configuration`, `Module_Resolver` in `arbace/j2g/names.ae` (the side new to the world renamed), gonames clean, `bin/j2g-unit` 563 / 0; the golden files of jb3's three and jb4's four jls programs (43e063a3e; `golden --verify|--oracle|--control` 0). An agent's shell redirect with TMPDIR unset wrote a scratch copy of the journal to `/j.md` at the filesystem root, against the rules; its `rm` was refused by the safety check and it was left for the user.
- The masked essential gate on next (JO5: `bwrap --tmpfs /root/jdk26u --tmpfs /usr/lib/jvm`, jdk26u by its pin from `.tmp/jdk26u`; gate_key 7ba746101d6c14baf188, its build 6,764 s) ran 2026-12-09 13:56 to 12-10 02:36 at 30ed9abef (760 min, most of it its heavy steps waiting in the heavy-lock queue behind JV5's 40 GiB build and the javac tools): **FAILED**, 49 steps run, 2 failing, neither from the masking: `scheme-read-essential` (3 s: "fatal: cannot change to '/root/go-whim'": bin/repr-scheme reads the whimsical corpus in place from `../go-whim`, and /root/go-whim no longer exists; how it was removed is to be established) and `mlir-essential` (one row of `test/mlir/eval-aot-results.edn`, Integration/Dialect/Complex/CPU/correctness.mlir#1, passes with another output digest, ae0728ad7b54874b recorded against 863c5ffc9f31626a: the record made on the Mac's arm64, the run on amd64; a cross-architecture float difference to settle). By the gate policy (2026-11-25: a consolidation gate never holds main), main advanced to 30ed9abef and was pushed to GitHub; both faults are the next cycle's. Then next fast-forwarded to `mac/mlir2-row-3` c949e106d (MLIR's final row, with x86i-rec-1209) and merged `rf14a-compiled-front` (8e9e76bd9; RF14A-NOTES.md moved to doc/rust/).

## 2026-12-10: go-whim by its pin (the user retired the checkout)

The user (2026-12-10 morning): "I've retired go-whim together with alliin and a few other checkouts from this host, while the remote
origin is still there on github untouched." The essential gate's `scheme-read-essential` had failed on the absent `/root/go-whim`
(12-09's masked gate); Scheme's whimsical, OCaml's whiml and C's crefactor corpora all read it in place, every pin at 80c49bf5
(`main` of github.com/arbace/go-whim). Since `gowhim-1210` f42b726df (a Sonnet agent; next fast-forwarded to it): go-whim comes in by
its pin as jdk26u does, `bin/lib/crops/gowhim.bash` (`$GOWHIM`, else `../go-whim` at the pinned commit, else the verified shallow fetch
in the main checkout's `.tmp/go-whim/COMMIT`; worktrees and clean clones the main checkout's) and `bin/go-whim path|fetch|check|test`
(the commit and the seven pinned trees, `crefactor/{cc,c23conf,c23conf/testdata,cemit,clisp}`, `whiml`, `whimsical`, held; a fetch
verified in a `.part` directory before it is kept); the readers `bin/repr-scheme`, `bin/repr-c`, `bin/repr-ocaml`, `bin/lib/repr-c/*`,
`bin/lib/ci/*` and `bin/gate --pins` use it; OCaml's literal `:root "/root/go-whim"` dropped; a caches row; Makefile targets. The
library under `bin/lib/crops/` (already in `arbace_crop_paths`), so out of every key: `gate_key` 7ba746101d6c14baf188 at next
20b6094e1 and at f42b726df. Proof: the fetch from GitHub (3 s) and `check`; `bin/go-whim test` (12, the negative controls a changed
file, a wrong tree, a wrong commit, a corpora file out of step); `scheme-read-essential`'s command rc 0 (30 s); `bin/repr-ocaml corpus
check`; `bin/repr-c ccdump-build`. The host chose the fetch by pin over a vendored copy (go-whim is not Arbace's to vendor whole).
`bin/gate --pins` failed on three things unrelated to go-whim, left for the clean run's preparation: the host's Chez is 10.4.1 against
the pinned 10.3.0 (its boot files absent), `bin/repr-python pins --check` in a worktree, and MLIR's oracle packs not on this host.
The agent's last command carried a stray `pkill -f`, refused by the permission system (nothing ran).

## 2026-12-10: mlir-essential's AOT row, a digest per architecture (the Mac)

The masked gate's second failure (12-09): `mliri eval --aot`'s Integration/Dialect/Complex/CPU/correctness.mlir#1 printed another
digest on amd64 (863c5ffc9f31626a) than the Mac's arm64 record (ae0728ad7b54874b). The Mac's cause (`mac/mliri-fma` 7b787ded9, next
fast-forwarded to it): not fusion (the program built with every fusion off, `-gcflags=all=-d=fmahash=n`, printed the arm64 digest
again) but the hardware's default NaN: `complex.pow((0,0), (-1,0))` makes its NaN by an invalid operation, x86's with the sign bit
set (`-nan`), arm64's without; the amd64 text is the arm64 text with output lines 25 and 26 signed, rebuilt and its digest matched;
upstream's test ignores the sign for this reason (llvm-project issue 58531). The fix: that row's digest is
`{:amd64 "863c5ffc9f31626a" :arm64 "ae0728ad7b54874b"}`, judge-aot comparing the entry of the architecture the programs were built
for (`MLIRI_AOT_ARCH`, `go env GOARCH`, bin/lib/repr-mlir/aot.bash), `--record` setting only that entry, a string digest judged as
before; the NaN's sign left unmasked (the interpreter keeps the target's semantics; the other rows' NaN signs come from their data
and agree on both); doc/mlir/MLIRI.md, "A digest per architecture". Crop paths only, no key moves (gate_key 7ba746101d6c14baf188).
Proof: on arm64 the row passes and the two entries swapped fail ("1 rows differ", exit 1); on amd64 (the host, 2026-12-10) `bin/repr-mlir
eval --aot --only` the row: 1 run, 1 pass, no row differs, rc 0.
## 2026-12-07: JB1, java.base's small gaps: the absent public types in the closed world (branch `jb1-1207`)

The plan to complete java.base (the user's decision of 2026-12-07: the API complete first, then behaviour), its step JB1
beside JB0 (the survey, `jb0-1207`) and JB2 (java.time.chrono's calendars, `jb2-1207`); JB3 takes the module system's
types. Branched from mac/n3-1206 at 0968371e5. doc/go/JAVA-BASE.md, "As built: JB1 (2026-12-07)", has the whole account.

- **The gap**, measured as `go/arbace/jrt/manifest.edn` plus `jdk/forms` against the public top-level types of
  jdk26u's java.base files (/root/jdk26u at baf63fbe4, `src/java.base/share/classes`) in the brief's packages: java.lang's
  BootstrapMethodError, ClassCircularityError, ClassFormatError, ClassValue, EnumConstantNotPresentException, IO,
  MatchException, NoSuchFieldError, Override, SuppressWarnings, UnknownError, UnsupportedClassVersionError (and Object,
  hand-written, and ModuleLayer, LayerInstantiationException, JB3's); java.io's CharConversionException and Serial;
  java.lang.reflect's InaccessibleObjectException; java.util's RandomAccess; java.lang.runtime's ObjectMethods and
  SwitchBootstraps; java.util.spi's three resource bundle SPIs; java.net.spi's two providers; the preview APIs PEMDecoder,
  PEMEncoder, StructuredTaskScope, StructureViolationException. ClassFormatError and MatchException were jrt stand-ins;
  RandomAccess was declared from reflection (a marker).
- **The closure** (`test/jrt/jrt_sources.ae`, `jb1-sources`, one list, jdk26u's files unchanged): the plain ones and
  `sun.net.ResolverProviderConfiguration` (the sealed Configuration's one permitted class). jrt's own Java (overlay/jdk/java.base):
  `java.lang.ClassValue` (a map per ClassValue, jdk26u's removal-token protocol as its specification states it; the
  alternative, a field on jrt's Go Class, rejected: it touches the hand-written class for no observable gain),
  `java.lang.runtime.ObjectMethods` and `SwitchBootstraps` (jdk26u's spin hidden classes and reflect on their own private
  methods: here one handle each by `jdk.internal.jrt.Invokers.handle`, a new Access method `MethodHandles` registers over
  `MethodHandleImpl.adapter`, its body doing what jdk26u's combinators and generated code do, in their order; argument
  checks jdk26u's text; refusals recorded: a typeSwitch EnumDesc label cannot occur, jrt's Enum having no EnumDesc, and
  preview labels are refused as without --enable-preview), `java.util.spi.AbstractResourceBundleProvider` (the provider's
  class loader and resources in place of its module, no Bundles: jrt's Module and ResourceBundle lack what jdk26u's uses).
- **The conversion**: `bin/jrt-convert update` (3405 s under the heavy lock at 13 GiB; javac's tool
  `javac-9ca3867c019561db2d88` of 2026-12-01, `REPR_JAVA_STALE_OK=1`, the checkout's arbace/repr/ loaded by RT.toolSource):
  4047 files converted, 0 failed, 0 javac errors; 4273 of 4307 forms equal to the committed ones, 24 added (the new types),
  10 different (package files, the two changed overlays; `jdk/internal/access.ae`'s TLRAccess line back in sorted order,
  675ccd435 had placed it by hand from `predict`); `jdk/provenance.edn` now names the checkout's reader hash (e8cbc0b5).
  `bin/provenance-check` still fails on n3's other provenance files (jdk/javac, test/java-fixtures, test/java/forms: the
  reader changed at af856379e; the javac edge's :jdk-edge), the main session's regenerations, not JB1's.
- **Light checks**: `bin/jrt-convert vet --classes` of the 21 new or changed classes on the gate executable 5a068f15: 0
  refused; `bin/java-check --levels read,compiled --analyze-only` of the five new programs: 5 read, 0 refused by j2g.
- **The proof**: five jls programs (ClassValues, BaseErrors, BaseTypes, RuntimeBootstraps, SpiProviders; t08759-t08763,
  recorded by `bin/java-check --record-ref --only`, golden files reviewed in golden.edn, `golden --oracle`: each the JDK's
  recorded stdout). The overlays' logic ran first on jdk26u's JDK itself, patched into java.base over a JDK-side
  Invokers.handle: the same output for all five. Finding one provider through ServiceLoader is not expressible in the jls
  corpus (no META-INF/services; jrt's registry is the build's): proposed for test/programs/ (JBS24).
- **Proposals**: JBS21 (the preview APIs stay out while the Go build runs no preview feature), JBS22 (behaviour: consult
  the providers: ResourceBundle's control providers, URL's lookupViaProviders, InetAddress's resolver provider), JBS23
  (the nested public types, Enum.EnumDesc among them, for JB0's survey), JBS24 (a test/programs/ sample with a
  META-INF/services provider per SPI).

(This entry was written on `jb1-1207` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-07: JB3, java.base's module system API: java.lang.module, ModuleLayer and Module's module-system members (branch jb3-1207)

The plan to complete java.base (the user, 2026-12-07: the API complete first, then the behaviour), part JB3, beside JB0
(measuring), JB1 (closed-world trivia) and JB2 (the non-ISO calendars). Ghidra's build named ModuleLayer, ModuleDescriptor
and ModuleFinder (`.tmp/night/g5-1206/report-build2.edn`). doc/go/JAVA-BASE.md, "As built: JB3", has the design; JBS30-JBS33.

- **Translated, jdk26u's own Java** (openjdk/jdk26u at baf63fbe42b8758448fee570a9d9bb914272d259,
  src/java.base/share/classes): `test/jrt/jrt_sources.ae`'s `module-sources`: java/lang/module's ten files (the nine public
  types and the package-private `Resolver`), java/lang/ModuleLayer.java, LayerInstantiationException.java,
  jdk/internal/access/JavaLangModuleAccess.java, jdk/internal/module's Checks, ClassFileConstants, ModuleHashes, ModuleInfo,
  ModulePatcher, ModulePath, ModuleReferenceImpl, ModuleReferences, ModuleResolution, ModuleTarget and Resources,
  jdk/internal/jmod/JmodFile.java and jdk/internal/loader/Resource.java. A first j2g analysis without ModulePatcher and
  JmodFile refused ModuleReferenceImpl, ModuleReferences and ModulePath ("Unknown type: ModulePatcher") and with them
  Configuration and the resolver's hash and resolution checks: both are plain Java, so they joined the closure.
- **Derived overlays** (`test/jrt/derive.ae`'s `module-derivations`, each jdk26u's file with asserted replacements):
  ModuleLayer (its modules defined by jrt's own `jdk.internal.jrt.ModuleSupport`, `boot()` its `bootLayer()`, the
  controller's reads, exports and opens its, the loaders of defineModulesWithOneLoader/ManyLoaders its; the services
  catalog and the layers by loader cut), ModuleFinder (`ofSystem()` is `ModuleSupport.systemFinder()`), ModuleInfo
  (`VM.isSupportedModuleDescriptorVersion` transcribed: jdk.internal.misc.VM is not in the Go build), ModulePath (the two
  PerfCounters dropped). Derived overlays rather than variants, so that javac compiles them in the conversion.
- **`jdk.internal.jrt.ModuleSupport`** (overlay/jdk/java.base): the state the JVM's Module holds (layer, descriptor, reads,
  exported and open packages, reflective reads and exports), by module, with jdk26u's Module.java bodies transcribed
  (defineModules, initExportsAndOpens, canRead, implIsExportedOrOpen and the rest); the boot layer made on first use as
  ModuleBootstrap makes it for a program on the class path (DefaultRoots' roots, resolveAndBind); the system finder over
  the image's 68 `module-info.class` files, which `bin/jrt-convert`'s generate step now copies from the platform
  (`bin/repr-java platform-dir`; java.base's lacks the image's ModuleHashes, the same descriptor, checked on the JDK)
  into `jdk/data/jdk/internal/jrt/modules/`. Its two natives are jrt's Go (`go/arbace/jrt/module.ae`): `module0`, the
  module Class.getModule answers for a name, else one made once; `newModule0`, another layer's module. The named
  modules' loaders are now ModuleLoaderMap's (the build's generated lists), also for module_table.ae's modules.
- **j2g**: `arbace.j2g.out/module-support-methods`: Module's getDescriptor, getLayer, canRead, isExported (2), isOpen (2)
  written in the program's support code as calls of ModuleSupport (jrt's Module cannot name the types), their entries in
  Module's member table for the interpreter (with getPackages and getResourceAsStream), the scan's methods and the roots;
  getPackages of a named module is its descriptor's; `serial-accessors` gains JavaLangModuleAccess.
- **By design (JBS31)**: no class of a layer's module is loaded (Arbace loads no bytecode: its loaders load nothing of
  their own); a system module's reader holds its module-info.class alone; getResourceAsStream's encapsulation needs the
  caller, which the closed world does not know; Module.addExports/addOpens/addReads stay no-ops.
- **Checks on the way**: javac (jdk26u's image) compiles ModuleSupport and the four derived overlays patched into
  java.base; on the JDK with ModuleSupport patched in, its system finder holds 68 modules and the default roots resolve
  and bind to the JDK's own boot layer's 60 modules, the same set; `go test ./jrt -run TestClassLoaders` (the natives,
  the loaders) and `go vet ./jrt` on the printed module pass (`bin/jrt test`'s print of the whole module stalled in
  another package's composite literals for over 30 minutes and was stopped; jrt's own package was printed, then tested
  by hand with the runtime overlay); `bin/jrt-convert update` (5,507 s; convert 4,818 s of it, under the heavy lock):
  4,050 files converted, 0 failures, 0 javac errors, 7,966 javac classes, 31 forms added, 2 package files changed, the
  other 4,281 forms the committed ones; `bin/j2g --analyze-only` on the new jdk/forms: 0 analysis failures, no stub in
  the module classes. The base's repr/java reader hash (e8cbc0b5) already differed from every committed provenance file
  (6d648163); the provenance's :host names the javac tool that read.
- **The proof's tests, before the build**: `bin/java-check --levels read,compiled --analyze-only --only ...` on the new
  jdk/forms: the 7 tests the JDK passes (the three jls programs, VersionTest, ModuleReferenceTest, AutomaticModulesTest,
  LayerControllerTest) read, and j2g's analysis refuses none of their classes (0 analysis failures over 7,879 classes).
  The JDK fails the three badclasses drivers (their .jcod classes are jtreg's to compile; :jdk :fail, not judged) and
  skips ModulesInCustomFileSystem (a module-qualified @build).
- **Pending at this entry (the heavy lock held by goal-critical jobs, the coordinator's request)**: the gate build at
  this branch's key (`bin/arbace-go --gate-build` under the heavy lock, HEAVY_MEM_GIB=24, about 2 h), then `bin/j2g-edge
  update` if its verify asks, `bin/java-check --levels interp,compiled --only 'jls/Module|java/lang/module/|java/lang/ModuleLayer/'`
  (and `--record` of their rows: `test/java/corpora-test.bash` wants a check-interp row for each jls test), and the
  plain java/lang tests at interp again on the new executable (the loaders of module_table.ae's modules changed).

(This entry was written on `jb3-1207` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-07: JB4, java.lang.invoke's VarHandle and the rest of the package in the world (queue 620, VM)

java.base's plan (doc/go/JAVA-BASE-SURVEY.md on the branch `jb0-1207`, 126ac68cb, §5.4 and §8), its JB4, with the user's
decisions of 2026-12-07: JBS1-JBS9, JBS11 and JBS12 as recommended; JBS3 (a), "constant handles as today (§8.5), any other
handle a jrt object whose typed methods the call site calls, fields made volatile when a constant string or the program's
metadata names them"; JBS10, JB4 merged alone in a runtime merge window of its own. Branch `620-jb4-varhandle` off 0968371e5.
J2G-SPEC §8.5, "As built: JB4", describes what was built; this entry records why and how.

- **What was built.** `java.lang.invoke.VarHandle` joins the world as jrt's own Java (`overlay/jdk/java.base`, read natively
  into `jdk/forms/`). The API is jdk26u's (https://github.com/openjdk/jdk26u at `baf63fb`,
  `src/java.base/share/classes/java/lang/invoke/VarHandle.java`): the 31 access modes, `AccessMode`, `VarHandleDesc`, the
  fences. The implementation is jrt's (`VarHandleImpl`: a field, a static field, an array's elements, a `byte[]` view, a
  `ByteBuffer` view), not the JDK's VarForms and LambdaForms, over `jdk.internal.jrt.VarHandleMemory`'s natives
  (`go/arbace/jrt/varhandle.ae`: Go's `sync/atomic` on the variable itself). Also built: `ConstantBootstraps`,
  `MethodHandleProxies` (over `java.lang.reflect.Proxy`), `SwitchPoint`; `Lookup.findVarHandle`, `findStaticVarHandle`,
  `unreflectVarHandle`; `MethodHandles.arrayElementVarHandle`, `byteArrayViewVarHandle`, `byteBufferViewVarHandle`,
  `varHandleInvoker`, `varHandleExactInvoker`; `VarHandle.toMethodHandle`; and, optional in §5.4, VarHandle's six
  combinators (`filterValue` and its kin), the loops, `tableSwitch` and `dropArgumentsToMatch`.
- **The JDK 25 reference.** The VM has no JDK 26, so the semantics were taken from the VM's OpenJDK 25.0.5.1 by running
  the test programs on it. Four findings changed the implementation. (1) A `byte[]` view supports plain `get` and `set`
  alone (`isAccessModeSupported` false for the rest: JDK 23 and later no longer promise an array's element alignment).
  (2) A heap `ByteBuffer` view reports every mode as supported but throws `IllegalStateException` for any non-plain access,
  before the read-only and index checks. (3) A reference array's plain `set` checks the index (AIOOBE) before the store
  (`ArrayStoreException`). (4) `collectCoordinates` accepts a void filter (its parameters inserted). JDK 25's messages were
  matched too, for `insertCoordinates`' widening (Wrapper's "class X is not compatible with class Y") and
  `dropArgumentsToMatch`'s void type (left to the match).
- **j2g** (`arbace/j2g/{reach,code,vh}.ae`, `arbace/classes/analyze.ae`). An access mode called on a handle j2g does not
  compile statically is now the interpreter's call, `VarHandles.accessR(vh, "mode", R.class, Class[], Object[])`
  (`a/vh-runtime-access`, `r/vh-runtime?`), scanned by reach in the call's place and translated by code.ae. A JDK class's
  static `VarHandle` fields keep §8.5's path (`r/jdk-vh-field?`): their stores stay dropped, so a program with no handle of
  its own reaches none of the VarHandle machinery. A program's own constants are still compiled statically in the modes
  §8.5 lists, and their static initializers now run for real, so other modes reach the same handle at run time. Fields a
  program's own class names to a finder by constants get the volatile representation (`vh/runtime-fields`).
  - Rejected: making every handle a run-time one. That would put the whole package in every program's reach (java.base's
    own classes use about 40 VarHandle constants) and would replace §8.5's direct atomics with a call through method
    handles.
  - Rejected: interpreting the JDK's own handles too. Their static initializers' lookups are `nil` in the Go build (F15),
    so running them would fail.
- **Not built** (the report's proposals): `classData`/`classDataAt` (no hidden classes); `MemoryLayout.varHandle` (no
  `java.lang.foreign`); `MethodHandleProxies`' default methods (jrt's `Proxy` has no `invokeDefault`).
  `BootstrapCallInfo` and `ConstantGroup` are package-private in jdk26u, so they are not API.
- **Proof on the VM** (no gate, by the brief). The JDK reference is OpenJDK 25.0.5.1 (`java`, `javac` of Alpine's
  openjdk25), on which the four programs were compiled in a package of their own and run: VarHandleKinds 1,288 lines,
  VarHandleViews 143, InvokeExtras 62, InvokeCombinators 137, every one exit 0. The Go build: one arm64
  `bin/arbace-go --build` of the branch before the combinators and the analyzer's fix (heavy lock, `nice -n 10`,
  `GOMAXPROCS=4`): built, wall 1 h 53 min, peak RSS 34.5 GB (goi's table step; j2g's two passes about 24 GB, 1,269 s
  and 3,978 s; Go's two builds 533 s and 513 s). The interpreted level on its first-pass executable (`test/java/run.ae`,
  the analyzer loaded from the checkout with `ARBACE_PATH_FIRST=1`): VarHandleKinds and VarHandleViews equal to JDK 25
  byte for byte. InvokeExtras differed in three lines, `UnsupportedOperationException` where the JDK throws
  `NoSuchFieldError`, which was not in the world: it was added. Without the analyzer's fix, VarHandleKinds and
  VarHandleViews did not load (`isAccessModeSupported`'s boolean, `varType`'s `Class`). `bin/j2g-unit`: 399 passed,
  2 failed both before and after the change: `cut iface` and `outside` need `J2G_UNIT_PLATFORM`, which the VM lacks.
- **Not run on the VM**: the second build (the combinators, the loops, NoSuchFieldError, the analyzer's fix) and the
  compiled level of the four programs, the only run of j2g's run-time handles (the shipped build's JDK classes call
  none: none of its Go calls `VarHandles.accessR`). The permission system refused that heavy job, so both fall to
  the host or a later VM slot: `bin/java-check --record-ref --only` the four programs, then `--levels
  interp,compiled --only` them; `bin/jrt-convert update` and `verify` (the forms were read without javac); and
  `bin/j2g-edge update` (the new classes of the world).

(This entry was written on `620-jb4-varhandle` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-08: JB6 part 1 (queue 628): jdk26u's `/test/lib` read as Java forms without javac; the frameworks left to a decision

JB6 (doc/go/JAVA-BASE-SURVEY.md §6 on `jb0-1207`; JC7, doc/classes/JAVA-CONFORMANCE-SURVEY.md §8), part 1, on the VM, from
next `24aeb29ac`. No code, forms or records committed: this entry is the measurement.

- **Host.** No javac's tool at the checkout's `arbace_javac_key` (`4c30f854...`) existed on the VM and building one was out of
  the run's memory budget, so every read was `bin/repr-java read --no-javac`'s reader, `arbace.repr.java read --no-javac`,
  on a stage 0 at next's seed pin (`c8aea390...`), evaluated from the checkout (`arbace_tool`, as JN10 part 1's runs);
  java.base from the pack `jdk/platform/java.base.decls`, no platform directory (none on the VM: no JDK build tree).
  jdk26u at the pin `baf63fbe42b8` (the fetched tree, `bin/lib/jdk26u.bash`). Peak 1.8 GB, 25-30 s per read of the 222 files.
- **`test/lib`, all 222 files** (`jdk.test.lib.*`, `jdk.test.whitebox.*`, `jtreg.*`, `RedefineClassHelper`): 162 read natively,
  60 need javac's tool. JC7's named plain parts: `Asserts` and `RandomFactory` read; `Utils` does not.
- **A regression found: `new C<T>(...)` always falls back.** c279cb8d4 (java-print-1129, 2026-11-29) made the converter ask
  `:names/type-tree` of each explicit type argument of a creation's class (`convert.ae`'s `new-class`, `^{:type-args [...]}`);
  the native provider's walk (`scope.ae`, `:NEWCLASS`) types the class tree but not its `TYPEAPPLY`'s arguments, so the read
  without javac declines on any `new ArrayList<String>()`. 19 of the 60 fallbacks are this (`Utils` among them), and so is
  the samples' `TypeAnns.java` (4 fallbacks on stage 0 against `test/repr/java/nojavac-check-known.edn`'s 3): nojavac-check
  should fail on next. A probe, not committed (it moves `repr_java_reader_hash`, so the provenance files with it): put
  `:type` (`d/type-of-tree env a`) on each argument of an unqualified creation's `TYPEAPPLY` class. With it the samples are
  back to the 3 known fallbacks, the 19 natively read ones equal to `test/repr/java/expected/java/sample` (javac's) but the
  header line, and `test/lib` reads 181 of 222.
- **The 41 left (with the probe):** 28 name a class of a module outside java.base (java.management and jdk.management 7,
  jdk.jfr 11, jdk.attach 1, java.compiler 5, java.instrument 1, java.desktop 1, java.xml.crypto 1, jdk.httpserver 2), 8 more
  through `jdk.test.whitebox.WhiteBox` (it names java.management's `MemoryUsage`): a read with a platform beyond the pack, or
  on javac's tool, takes them; 5 are the native provider's declines: `:names/hoist` on a fully qualified name in an expression
  (`HprofReader`, `FileUtils`) and on `this.buf[current++]` in a nested class (`ProcessTools`), `:infer/method-type` on a
  lambda's generic thrown type (`VThreadPinner`), a lean on javac's choice (`VThreadRunner`).
- **The checks run on the 181** (javac's forms, the corpora's reference, need javac's tool: not run): `--check` (every output
  read back by `arbace.core/read`, 0 unreadable); the round trip's forms level (`arbace.repr.java.roundtrip compare`: printed
  by `arbace.repr.java.print`, read again natively with the 41 originals on the source path): 213 of 215 forms files pass,
  the package file and `NetworkConfiguration` (its printed text leans on javac's choice when read again) the two not; the ae
  level 7 more, hexadecimal literals printed as decimal in the lines layout; the text level (`read --full`, printed in the
  full layout): 181 of 181 byte for byte. Arbace's own framework subset `test/java/runner/` (JCS331 (a), 66 files): 65 read
  natively, text 65 of 65; `Runner.java` declines `:names/hoist` (`java.util.function.Supplier` written qualified).
- **The frameworks: stopped, as the task says.** JC7 (§8) left "TestNG or JUnit 5" open and pinned neither; JCS331 (a)
  (the user, 2026-11-09) chose Arbace's own clean-room runner and API subsets over vendoring (JCS331 (b), "if (a)'s
  measurements show behaviour the subset cannot reach"). The only framework pin in the tree is JUnit 4.13.2 with hamcrest 1.3
  (`test/java/project/maven-pins.edn`, the Ghidra demo's). jdk26u's `TEST.ROOT` requires jtreg 8.1+1, whose bundled TestNG and
  JUnit versions would be the reference if (b) were chosen. The choice is reported as a decision.
- Scratch, logs and outputs: `.tmp/q628/` of the VM's checkout.

(This entry was written on `628-jb6-part1` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-06: j2g: the class-literal rule made live (branch `j2g-classlit-1206`, not in tonight's G4/G5 rebuild)

- **What:** the rule of 452714830 (java-design-1122, queue 517's finding 1: a class literal reaches its class's initializer and a
  concrete class's constructors, the class instantiated) was in `scan-node!` alone; `run` scans every node through
  `plan-node`, whose `:class-lit` plan only used the classes, so the rule never ran (found by j2g-clinit-1206's reading of G4's
  stubs). Both paths now call `reach.ae`'s `class-lit-st`; the plan runs it each time (its effects are idempotent, and a note
  of an unavailable class must be the current method's, so a shared plan-once would lose notes). The coordinator's call: a
  separate change from 040903ebe, after the G4/G5 rebuild.
- **Test:** `bin/j2g-unit`'s `test-class-literal` (fixture test/j2g/unit/classlit: Lit's initializer and both constructors
  reached and Lit instantiated, AbsLit's initializer alone, IfLit nothing; the controls: the literals are `:class-lit` nodes
  of Main's code, and Unseen, a field's type alone, reaches nothing); on 040903ebe two of its six checks fail. `bin/j2g-unit`
  480 passed, 0 failed.
- **What it would add to G4** (estimated from n2-1205's translated G4 program, not run: every `C_class` symbol in a
  translated function, less the registry, casts, instance checks, `getClass`, array components, monitors and enum helpers,
  against the classes whose `C_clinit` or constructors are stubs; `.tmp/an/py/classlit.py` of the branch's worktree; the
  filter keeps some uses that are not literals, a synchronized static method's class among them): about 183 classes gain,
  25 initializers and about 254 constructors directly, and up to about 1,000 of their methods that are stubs now become
  dispatch targets once the classes are instantiated, with what those reach beyond (not estimated; against G4's 58,502
  classes and 294,312 reached methods, small). Ghidra's: about 50 `ghidra.program.util.*FieldLocation` classes
  (ProgramLocationComparator's class order and the field mouse handlers' supported classes; ProgramLocation is also restored
  by `Class.forName` from a SaveState), the Go RTTI types (GoArrayType, GoChanType, GoFuncType, GoInterfaceType, GoMapType,
  GoPlainType, GoPointerType, GoSliceType, GoStructType, GoVarlenString, GoSlice, GoModuledata: GoRttiMapper's and GoType's
  class lists, instantiated by the structure mapper), PEF's 10 relocation classes (RelocationFactory's list), 12 of
  BouncyCastle's ASN.1 types (their own literals in their initializers), and a few of the JDK's (the boxes' caches,
  ManagementFactory, Security's providers).
- **G4's and G5's six ELFs** (ghidra-demo's `pin/elf-g4.edn` on g4-judging-1206 and g5-judging-1206, the same six:
  p4-hello, calls, loop-sum, two-objects, musl-string, data-bss) are Arbace's AX4 static freestanding x86-64 ELFs made by
  Arbace's assembler and linker, not Go binaries. The JDK's release-mode class logs over them
  (`.tmp/ghidra/work/g4/analyze/release-classlog/classlog/`, G5's likewise) load 41 classes of `...bin.format.golang`, the
  RTTI types among them (GoRttiMapper's class literals resolve: loading, not initialization), and G4's Go run matched the
  JDK's exports with those classes stubbed: no run of the six initializes or instantiates them, so the change adds code and
  no behaviour there; a Go binary's analysis would need it.
- **Keys:** gate key 3ac2e4a6... (040903ebe) -> 9cab071d...; `arbace_javac_key` c4b4ce0a... -> fceac593...;
  `arbace_runtime_key` unchanged. J2G-SPEC: "A class literal", under "Roots from a program's metadata".

(This entry was written on `j2g-classlit-1206` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-09: window-1210, the key window's merges (JB1-JB4, JB6 part 1, j2g's class-literal rule, MLS6)

One integration branch for every pending change that moves `gate_key`, so that one rebuild serves them all: `window-1210`
from mac/next 8297c190a, the merges in this order: `mac/jb1-1207` e2fb06463, `mac/jb2-1207` e30a9021d, `mac/jb3-1207`
46e7e01d7, `mac/620-jb4-varhandle` 4fc378b83, `mac/628-jb6-part1` 5aa9eec09, `mac/j2g-classlit-1206` cfd3050ad,
`mac/mlir2-M-tablegen` 100a0d6db (`mac/jb0-data-1207` left out: the Mac's data, unrelated history). Each branch's journal
entries moved to the end unchanged, each with its note.

- **Test ids.** jb1 and jb2 recorded their new tests from the same base as t08759-t08763, and next gave t08762 to JB5Own
  (b1c447b99): five ids taken twice. next's and jb1's other rows kept their ids; jb1's RuntimeBootstraps and jb2's five
  `test/java/jb/` programs were left out at the merges and recorded again on the merged corpora (`bin/java-check
  --record-ref --only 'test/java/jls/RuntimeBootstraps\.java|test/java/jb/'`, jdk26u's JDK 26, 60 s): the scan's next free
  ids, t09152-t09156 (jb) and t09162 (RuntimeBootstraps), each row the branch's but for its id and `:classes` (the package
  name is in the class files; stdout's digest and length the same); `test/java/verdicts.edn` regenerated (`bin/java-check
  verdicts`). The alternative, editing the ids by hand, would have left the `:classes` digests wrong.
- **JB3's data.** jb3's `bin/jrt-convert update` wrote the platform's 68 `module-info.class` files into
  `jdk/data/jdk/internal/jrt/modules/` and counted them (`:data 202`), but `.gitignore`'s `*.class` kept them out of its
  commit. Copied as its generate step copies them (the platform directory at the pin), `.gitignore` excepting them.
- **Code.** `arbace/j2g/out.ae`: next's `fc?` and jb3's `mod?` in Class/Module's init together; `arbace/j2g/reach.ae`: jb4's
  run-time VarHandle predicates and the class-literal branch's `class-lit-st` both; `test/j2g/unit.ae`: both sides' tests.
  `bin/j2g-unit` (on be3d7933's gate executable, `J2G_UNIT_SOURCES=arbace.classes.analyze`): 563 passed, 0 failed.
- **jdk/provenance.edn** carries the merged tree's counts (4100 sources, 4364 forms, 203 data). Its proof, `bin/jrt-convert
  verify`, needs javac's tool at the window's `arbace_javac_key`, built after the window's gate build: pending, as are the
  JB branches' runs on an executable (their check rows; `bin/reap` names 17 tests without rows) and jb4's JDK 26 records.
- **Not resolved:** jb3's three jls programs have no golden file, so `bin/java-check golden --control` (the essential
  `java-check-judge`) fails on them, as on jb3 itself: golden files and their review, or a move to jb2's `:jb` corpus, is
  the owner's choice.

## 2026-12-10: the oracles' pins after the host's apk upgrade (queues 635, 637; the user's rulings)

The host ran `apk upgrade` on 2026-12-08 and 12-09: python3 3.14.10-r1 to 3.14.11-r0, chez-scheme 10.3.0 to 10.4.1, so `bin/gate
--pins` (the clean run's first step) failed on Python's and Scheme's oracle pins; a third failure, MLIR's oracle pack
`mlir-oracle-results-llvm-23.1.7` (7e7fd1d2...), was the host's stale mirror of `oracle-packs` (`bin/oracle-records fetch` took it,
the failing line already naming that command). The Mac's survey (queue 635) compared (a) re-pinning to the upgraded versions (Python:
28,281 pack members and 49,278 reference runs re-recorded; Chez: 23 dumps, 15 essential dumps and the hand-made reader records) with
(b) the pinned versions kept as fetched apks extracted into .tmp, never installed, as rustc is. The user (2026-12-10): "Keep 3.14.10",
"Keep 10.3.0" (635-1 (b), 635-2 (b)). The host fetched the two apks from mirror.latigo.net (the one copy found that still serves
both) into the main checkout's `.tmp/pinned-apks/x86_64/`: python3-3.14.10-r1.apk (549ed16b...) and chez-scheme-10.3.0-r2.apk
(42394086...), each by its SHA-256 and by `apk verify` against Alpine's keys. Queue 637 (the Mac, `pinned-oracles-1210` 4423e8f5f,
merged into next at 6e20ded55): `bin/repr-python oracle take|which` and `bin/repr-scheme chez take|which` extract them into
`.tmp/python-3.14.10/root` and `.tmp/chez-10.3.0/root` (the main checkout's for worktrees and clean clones; dl-cdn then latigo
when the local copy is absent, each by digest), the oracle steps and pin checks run on them (Python with
`LD_LIBRARY_PATH=<tree>/usr/lib`: the binary has no RUNPATH, so the host's 3.14.11 libpython would load), a second mirror for the
site-packages corpus (dl-cdn has dropped 5 of its 20 pinned apks); crop paths only, gate_key 7ba746101d6c14baf188 before and after.
Proof on the host (a scratch worktree at 4423e8f5f): `:python c94aabf8...` and `:chez 1abe097a...`, the identities the records
hold; `bin/repr-python pins --check` "the oracle, the tarball, the apks and the corpora hold"; `bin/repr-scheme pins check` with
Chez 10.3.0's pinned tree; `bin/oracle-records verify scheme chez-dumps --sample 8`: 8 entries equal, the crossed pair differing
(control passed). Left: the wheels' layout re-record needs the site-packages corpus's pinned pip (no pip in the python3 apk);
638's guard line goes into 637's three new libraries when 638 merges.

## 2026-12-07: JB1, java.base's small gaps: the absent public types in the closed world (branch `jb1-1207`)

The plan to complete java.base (the user's decision of 2026-12-07: the API complete first, then behaviour), its step JB1
beside JB0 (the survey, `jb0-1207`) and JB2 (java.time.chrono's calendars, `jb2-1207`); JB3 takes the module system's
types. Branched from mac/n3-1206 at 0968371e5. doc/go/JAVA-BASE.md, "As built: JB1 (2026-12-07)", has the whole account.

- **The gap**, measured as `go/arbace/jrt/manifest.edn` plus `jdk/forms` against the public top-level types of
  jdk26u's java.base files (/root/jdk26u at baf63fbe4, `src/java.base/share/classes`) in the brief's packages: java.lang's
  BootstrapMethodError, ClassCircularityError, ClassFormatError, ClassValue, EnumConstantNotPresentException, IO,
  MatchException, NoSuchFieldError, Override, SuppressWarnings, UnknownError, UnsupportedClassVersionError (and Object,
  hand-written, and ModuleLayer, LayerInstantiationException, JB3's); java.io's CharConversionException and Serial;
  java.lang.reflect's InaccessibleObjectException; java.util's RandomAccess; java.lang.runtime's ObjectMethods and
  SwitchBootstraps; java.util.spi's three resource bundle SPIs; java.net.spi's two providers; the preview APIs PEMDecoder,
  PEMEncoder, StructuredTaskScope, StructureViolationException. ClassFormatError and MatchException were jrt stand-ins;
  RandomAccess was declared from reflection (a marker).
- **The closure** (`test/jrt/jrt_sources.ae`, `jb1-sources`, one list, jdk26u's files unchanged): the plain ones and
  `sun.net.ResolverProviderConfiguration` (the sealed Configuration's one permitted class). jrt's own Java (overlay/jdk/java.base):
  `java.lang.ClassValue` (a map per ClassValue, jdk26u's removal-token protocol as its specification states it; the
  alternative, a field on jrt's Go Class, rejected: it touches the hand-written class for no observable gain),
  `java.lang.runtime.ObjectMethods` and `SwitchBootstraps` (jdk26u's spin hidden classes and reflect on their own private
  methods: here one handle each by `jdk.internal.jrt.Invokers.handle`, a new Access method `MethodHandles` registers over
  `MethodHandleImpl.adapter`, its body doing what jdk26u's combinators and generated code do, in their order; argument
  checks jdk26u's text; refusals recorded: a typeSwitch EnumDesc label cannot occur, jrt's Enum having no EnumDesc, and
  preview labels are refused as without --enable-preview), `java.util.spi.AbstractResourceBundleProvider` (the provider's
  class loader and resources in place of its module, no Bundles: jrt's Module and ResourceBundle lack what jdk26u's uses).
- **The conversion**: `bin/jrt-convert update` (3405 s under the heavy lock at 13 GiB; javac's tool
  `javac-9ca3867c019561db2d88` of 2026-12-01, `REPR_JAVA_STALE_OK=1`, the checkout's arbace/repr/ loaded by RT.toolSource):
  4047 files converted, 0 failed, 0 javac errors; 4273 of 4307 forms equal to the committed ones, 24 added (the new types),
  10 different (package files, the two changed overlays; `jdk/internal/access.ae`'s TLRAccess line back in sorted order,
  675ccd435 had placed it by hand from `predict`); `jdk/provenance.edn` now names the checkout's reader hash (e8cbc0b5).
  `bin/provenance-check` still fails on n3's other provenance files (jdk/javac, test/java-fixtures, test/java/forms: the
  reader changed at af856379e; the javac edge's :jdk-edge), the main session's regenerations, not JB1's.
- **Light checks**: `bin/jrt-convert vet --classes` of the 21 new or changed classes on the gate executable 5a068f15: 0
  refused; `bin/java-check --levels read,compiled --analyze-only` of the five new programs: 5 read, 0 refused by j2g.
- **The proof**: five jls programs (ClassValues, BaseErrors, BaseTypes, RuntimeBootstraps, SpiProviders; t08759-t08763,
  recorded by `bin/java-check --record-ref --only`, golden files reviewed in golden.edn, `golden --oracle`: each the JDK's
  recorded stdout). The overlays' logic ran first on jdk26u's JDK itself, patched into java.base over a JDK-side
  Invokers.handle: the same output for all five. Finding one provider through ServiceLoader is not expressible in the jls
  corpus (no META-INF/services; jrt's registry is the build's): proposed for test/programs/ (JBS24).
- **Proposals**: JBS21 (the preview APIs stay out while the Go build runs no preview feature), JBS22 (behaviour: consult
  the providers: ResourceBundle's control providers, URL's lookupViaProviders, InetAddress's resolver provider), JBS23
  (the nested public types, Enum.EnumDesc among them, for JB0's survey), JBS24 (a test/programs/ sample with a
  META-INF/services provider per SPI).

(This entry was written on `jb1-1207` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-07: JB3, java.base's module system API: java.lang.module, ModuleLayer and Module's module-system members (branch jb3-1207)

The plan to complete java.base (the user, 2026-12-07: the API complete first, then the behaviour), part JB3, beside JB0
(measuring), JB1 (closed-world trivia) and JB2 (the non-ISO calendars). Ghidra's build named ModuleLayer, ModuleDescriptor
and ModuleFinder (`.tmp/night/g5-1206/report-build2.edn`). doc/go/JAVA-BASE.md, "As built: JB3", has the design; JBS30-JBS33.

- **Translated, jdk26u's own Java** (openjdk/jdk26u at baf63fbe42b8758448fee570a9d9bb914272d259,
  src/java.base/share/classes): `test/jrt/jrt_sources.ae`'s `module-sources`: java/lang/module's ten files (the nine public
  types and the package-private `Resolver`), java/lang/ModuleLayer.java, LayerInstantiationException.java,
  jdk/internal/access/JavaLangModuleAccess.java, jdk/internal/module's Checks, ClassFileConstants, ModuleHashes, ModuleInfo,
  ModulePatcher, ModulePath, ModuleReferenceImpl, ModuleReferences, ModuleResolution, ModuleTarget and Resources,
  jdk/internal/jmod/JmodFile.java and jdk/internal/loader/Resource.java. A first j2g analysis without ModulePatcher and
  JmodFile refused ModuleReferenceImpl, ModuleReferences and ModulePath ("Unknown type: ModulePatcher") and with them
  Configuration and the resolver's hash and resolution checks: both are plain Java, so they joined the closure.
- **Derived overlays** (`test/jrt/derive.ae`'s `module-derivations`, each jdk26u's file with asserted replacements):
  ModuleLayer (its modules defined by jrt's own `jdk.internal.jrt.ModuleSupport`, `boot()` its `bootLayer()`, the
  controller's reads, exports and opens its, the loaders of defineModulesWithOneLoader/ManyLoaders its; the services
  catalog and the layers by loader cut), ModuleFinder (`ofSystem()` is `ModuleSupport.systemFinder()`), ModuleInfo
  (`VM.isSupportedModuleDescriptorVersion` transcribed: jdk.internal.misc.VM is not in the Go build), ModulePath (the two
  PerfCounters dropped). Derived overlays rather than variants, so that javac compiles them in the conversion.
- **`jdk.internal.jrt.ModuleSupport`** (overlay/jdk/java.base): the state the JVM's Module holds (layer, descriptor, reads,
  exported and open packages, reflective reads and exports), by module, with jdk26u's Module.java bodies transcribed
  (defineModules, initExportsAndOpens, canRead, implIsExportedOrOpen and the rest); the boot layer made on first use as
  ModuleBootstrap makes it for a program on the class path (DefaultRoots' roots, resolveAndBind); the system finder over
  the image's 68 `module-info.class` files, which `bin/jrt-convert`'s generate step now copies from the platform
  (`bin/repr-java platform-dir`; java.base's lacks the image's ModuleHashes, the same descriptor, checked on the JDK)
  into `jdk/data/jdk/internal/jrt/modules/`. Its two natives are jrt's Go (`go/arbace/jrt/module.ae`): `module0`, the
  module Class.getModule answers for a name, else one made once; `newModule0`, another layer's module. The named
  modules' loaders are now ModuleLoaderMap's (the build's generated lists), also for module_table.ae's modules.
- **j2g**: `arbace.j2g.out/module-support-methods`: Module's getDescriptor, getLayer, canRead, isExported (2), isOpen (2)
  written in the program's support code as calls of ModuleSupport (jrt's Module cannot name the types), their entries in
  Module's member table for the interpreter (with getPackages and getResourceAsStream), the scan's methods and the roots;
  getPackages of a named module is its descriptor's; `serial-accessors` gains JavaLangModuleAccess.
- **By design (JBS31)**: no class of a layer's module is loaded (Arbace loads no bytecode: its loaders load nothing of
  their own); a system module's reader holds its module-info.class alone; getResourceAsStream's encapsulation needs the
  caller, which the closed world does not know; Module.addExports/addOpens/addReads stay no-ops.
- **Checks on the way**: javac (jdk26u's image) compiles ModuleSupport and the four derived overlays patched into
  java.base; on the JDK with ModuleSupport patched in, its system finder holds 68 modules and the default roots resolve
  and bind to the JDK's own boot layer's 60 modules, the same set; `go test ./jrt -run TestClassLoaders` (the natives,
  the loaders) and `go vet ./jrt` on the printed module pass (`bin/jrt test`'s print of the whole module stalled in
  another package's composite literals for over 30 minutes and was stopped; jrt's own package was printed, then tested
  by hand with the runtime overlay); `bin/jrt-convert update` (5,507 s; convert 4,818 s of it, under the heavy lock):
  4,050 files converted, 0 failures, 0 javac errors, 7,966 javac classes, 31 forms added, 2 package files changed, the
  other 4,281 forms the committed ones; `bin/j2g --analyze-only` on the new jdk/forms: 0 analysis failures, no stub in
  the module classes. The base's repr/java reader hash (e8cbc0b5) already differed from every committed provenance file
  (6d648163); the provenance's :host names the javac tool that read.
- **The proof's tests, before the build**: `bin/java-check --levels read,compiled --analyze-only --only ...` on the new
  jdk/forms: the 7 tests the JDK passes (the three jls programs, VersionTest, ModuleReferenceTest, AutomaticModulesTest,
  LayerControllerTest) read, and j2g's analysis refuses none of their classes (0 analysis failures over 7,879 classes).
  The JDK fails the three badclasses drivers (their .jcod classes are jtreg's to compile; :jdk :fail, not judged) and
  skips ModulesInCustomFileSystem (a module-qualified @build).
- **Pending at this entry (the heavy lock held by goal-critical jobs, the coordinator's request)**: the gate build at
  this branch's key (`bin/arbace-go --gate-build` under the heavy lock, HEAVY_MEM_GIB=24, about 2 h), then `bin/j2g-edge
  update` if its verify asks, `bin/java-check --levels interp,compiled --only 'jls/Module|java/lang/module/|java/lang/ModuleLayer/'`
  (and `--record` of their rows: `test/java/corpora-test.bash` wants a check-interp row for each jls test), and the
  plain java/lang tests at interp again on the new executable (the loaders of module_table.ae's modules changed).

(This entry was written on `jb3-1207` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-07: JB4, java.lang.invoke's VarHandle and the rest of the package in the world (queue 620, VM)

java.base's plan (doc/go/JAVA-BASE-SURVEY.md on the branch `jb0-1207`, 126ac68cb, §5.4 and §8), its JB4, with the user's
decisions of 2026-12-07: JBS1-JBS9, JBS11 and JBS12 as recommended; JBS3 (a), "constant handles as today (§8.5), any other
handle a jrt object whose typed methods the call site calls, fields made volatile when a constant string or the program's
metadata names them"; JBS10, JB4 merged alone in a runtime merge window of its own. Branch `620-jb4-varhandle` off 0968371e5.
J2G-SPEC §8.5, "As built: JB4", describes what was built; this entry records why and how.

- **What was built.** `java.lang.invoke.VarHandle` joins the world as jrt's own Java (`overlay/jdk/java.base`, read natively
  into `jdk/forms/`). The API is jdk26u's (https://github.com/openjdk/jdk26u at `baf63fb`,
  `src/java.base/share/classes/java/lang/invoke/VarHandle.java`): the 31 access modes, `AccessMode`, `VarHandleDesc`, the
  fences. The implementation is jrt's (`VarHandleImpl`: a field, a static field, an array's elements, a `byte[]` view, a
  `ByteBuffer` view), not the JDK's VarForms and LambdaForms, over `jdk.internal.jrt.VarHandleMemory`'s natives
  (`go/arbace/jrt/varhandle.ae`: Go's `sync/atomic` on the variable itself). Also built: `ConstantBootstraps`,
  `MethodHandleProxies` (over `java.lang.reflect.Proxy`), `SwitchPoint`; `Lookup.findVarHandle`, `findStaticVarHandle`,
  `unreflectVarHandle`; `MethodHandles.arrayElementVarHandle`, `byteArrayViewVarHandle`, `byteBufferViewVarHandle`,
  `varHandleInvoker`, `varHandleExactInvoker`; `VarHandle.toMethodHandle`; and, optional in §5.4, VarHandle's six
  combinators (`filterValue` and its kin), the loops, `tableSwitch` and `dropArgumentsToMatch`.
- **The JDK 25 reference.** The VM has no JDK 26, so the semantics were taken from the VM's OpenJDK 25.0.5.1 by running
  the test programs on it. Four findings changed the implementation. (1) A `byte[]` view supports plain `get` and `set`
  alone (`isAccessModeSupported` false for the rest: JDK 23 and later no longer promise an array's element alignment).
  (2) A heap `ByteBuffer` view reports every mode as supported but throws `IllegalStateException` for any non-plain access,
  before the read-only and index checks. (3) A reference array's plain `set` checks the index (AIOOBE) before the store
  (`ArrayStoreException`). (4) `collectCoordinates` accepts a void filter (its parameters inserted). JDK 25's messages were
  matched too, for `insertCoordinates`' widening (Wrapper's "class X is not compatible with class Y") and
  `dropArgumentsToMatch`'s void type (left to the match).
- **j2g** (`arbace/j2g/{reach,code,vh}.ae`, `arbace/classes/analyze.ae`). An access mode called on a handle j2g does not
  compile statically is now the interpreter's call, `VarHandles.accessR(vh, "mode", R.class, Class[], Object[])`
  (`a/vh-runtime-access`, `r/vh-runtime?`), scanned by reach in the call's place and translated by code.ae. A JDK class's
  static `VarHandle` fields keep §8.5's path (`r/jdk-vh-field?`): their stores stay dropped, so a program with no handle of
  its own reaches none of the VarHandle machinery. A program's own constants are still compiled statically in the modes
  §8.5 lists, and their static initializers now run for real, so other modes reach the same handle at run time. Fields a
  program's own class names to a finder by constants get the volatile representation (`vh/runtime-fields`).
  - Rejected: making every handle a run-time one. That would put the whole package in every program's reach (java.base's
    own classes use about 40 VarHandle constants) and would replace §8.5's direct atomics with a call through method
    handles.
  - Rejected: interpreting the JDK's own handles too. Their static initializers' lookups are `nil` in the Go build (F15),
    so running them would fail.
- **Not built** (the report's proposals): `classData`/`classDataAt` (no hidden classes); `MemoryLayout.varHandle` (no
  `java.lang.foreign`); `MethodHandleProxies`' default methods (jrt's `Proxy` has no `invokeDefault`).
  `BootstrapCallInfo` and `ConstantGroup` are package-private in jdk26u, so they are not API.
- **Proof on the VM** (no gate, by the brief). The JDK reference is OpenJDK 25.0.5.1 (`java`, `javac` of Alpine's
  openjdk25), on which the four programs were compiled in a package of their own and run: VarHandleKinds 1,288 lines,
  VarHandleViews 143, InvokeExtras 62, InvokeCombinators 137, every one exit 0. The Go build: one arm64
  `bin/arbace-go --build` of the branch before the combinators and the analyzer's fix (heavy lock, `nice -n 10`,
  `GOMAXPROCS=4`): built, wall 1 h 53 min, peak RSS 34.5 GB (goi's table step; j2g's two passes about 24 GB, 1,269 s
  and 3,978 s; Go's two builds 533 s and 513 s). The interpreted level on its first-pass executable (`test/java/run.ae`,
  the analyzer loaded from the checkout with `ARBACE_PATH_FIRST=1`): VarHandleKinds and VarHandleViews equal to JDK 25
  byte for byte. InvokeExtras differed in three lines, `UnsupportedOperationException` where the JDK throws
  `NoSuchFieldError`, which was not in the world: it was added. Without the analyzer's fix, VarHandleKinds and
  VarHandleViews did not load (`isAccessModeSupported`'s boolean, `varType`'s `Class`). `bin/j2g-unit`: 399 passed,
  2 failed both before and after the change: `cut iface` and `outside` need `J2G_UNIT_PLATFORM`, which the VM lacks.
- **Not run on the VM**: the second build (the combinators, the loops, NoSuchFieldError, the analyzer's fix) and the
  compiled level of the four programs, the only run of j2g's run-time handles (the shipped build's JDK classes call
  none: none of its Go calls `VarHandles.accessR`). The permission system refused that heavy job, so both fall to
  the host or a later VM slot: `bin/java-check --record-ref --only` the four programs, then `--levels
  interp,compiled --only` them; `bin/jrt-convert update` and `verify` (the forms were read without javac); and
  `bin/j2g-edge update` (the new classes of the world).

(This entry was written on `620-jb4-varhandle` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-08: JB6 part 1 (queue 628): jdk26u's `/test/lib` read as Java forms without javac; the frameworks left to a decision

JB6 (doc/go/JAVA-BASE-SURVEY.md §6 on `jb0-1207`; JC7, doc/classes/JAVA-CONFORMANCE-SURVEY.md §8), part 1, on the VM, from
next `24aeb29ac`. No code, forms or records committed: this entry is the measurement.

- **Host.** No javac's tool at the checkout's `arbace_javac_key` (`4c30f854...`) existed on the VM and building one was out of
  the run's memory budget, so every read was `bin/repr-java read --no-javac`'s reader, `arbace.repr.java read --no-javac`,
  on a stage 0 at next's seed pin (`c8aea390...`), evaluated from the checkout (`arbace_tool`, as JN10 part 1's runs);
  java.base from the pack `jdk/platform/java.base.decls`, no platform directory (none on the VM: no JDK build tree).
  jdk26u at the pin `baf63fbe42b8` (the fetched tree, `bin/lib/jdk26u.bash`). Peak 1.8 GB, 25-30 s per read of the 222 files.
- **`test/lib`, all 222 files** (`jdk.test.lib.*`, `jdk.test.whitebox.*`, `jtreg.*`, `RedefineClassHelper`): 162 read natively,
  60 need javac's tool. JC7's named plain parts: `Asserts` and `RandomFactory` read; `Utils` does not.
- **A regression found: `new C<T>(...)` always falls back.** c279cb8d4 (java-print-1129, 2026-11-29) made the converter ask
  `:names/type-tree` of each explicit type argument of a creation's class (`convert.ae`'s `new-class`, `^{:type-args [...]}`);
  the native provider's walk (`scope.ae`, `:NEWCLASS`) types the class tree but not its `TYPEAPPLY`'s arguments, so the read
  without javac declines on any `new ArrayList<String>()`. 19 of the 60 fallbacks are this (`Utils` among them), and so is
  the samples' `TypeAnns.java` (4 fallbacks on stage 0 against `test/repr/java/nojavac-check-known.edn`'s 3): nojavac-check
  should fail on next. A probe, not committed (it moves `repr_java_reader_hash`, so the provenance files with it): put
  `:type` (`d/type-of-tree env a`) on each argument of an unqualified creation's `TYPEAPPLY` class. With it the samples are
  back to the 3 known fallbacks, the 19 natively read ones equal to `test/repr/java/expected/java/sample` (javac's) but the
  header line, and `test/lib` reads 181 of 222.
- **The 41 left (with the probe):** 28 name a class of a module outside java.base (java.management and jdk.management 7,
  jdk.jfr 11, jdk.attach 1, java.compiler 5, java.instrument 1, java.desktop 1, java.xml.crypto 1, jdk.httpserver 2), 8 more
  through `jdk.test.whitebox.WhiteBox` (it names java.management's `MemoryUsage`): a read with a platform beyond the pack, or
  on javac's tool, takes them; 5 are the native provider's declines: `:names/hoist` on a fully qualified name in an expression
  (`HprofReader`, `FileUtils`) and on `this.buf[current++]` in a nested class (`ProcessTools`), `:infer/method-type` on a
  lambda's generic thrown type (`VThreadPinner`), a lean on javac's choice (`VThreadRunner`).
- **The checks run on the 181** (javac's forms, the corpora's reference, need javac's tool: not run): `--check` (every output
  read back by `arbace.core/read`, 0 unreadable); the round trip's forms level (`arbace.repr.java.roundtrip compare`: printed
  by `arbace.repr.java.print`, read again natively with the 41 originals on the source path): 213 of 215 forms files pass,
  the package file and `NetworkConfiguration` (its printed text leans on javac's choice when read again) the two not; the ae
  level 7 more, hexadecimal literals printed as decimal in the lines layout; the text level (`read --full`, printed in the
  full layout): 181 of 181 byte for byte. Arbace's own framework subset `test/java/runner/` (JCS331 (a), 66 files): 65 read
  natively, text 65 of 65; `Runner.java` declines `:names/hoist` (`java.util.function.Supplier` written qualified).
- **The frameworks: stopped, as the task says.** JC7 (§8) left "TestNG or JUnit 5" open and pinned neither; JCS331 (a)
  (the user, 2026-11-09) chose Arbace's own clean-room runner and API subsets over vendoring (JCS331 (b), "if (a)'s
  measurements show behaviour the subset cannot reach"). The only framework pin in the tree is JUnit 4.13.2 with hamcrest 1.3
  (`test/java/project/maven-pins.edn`, the Ghidra demo's). jdk26u's `TEST.ROOT` requires jtreg 8.1+1, whose bundled TestNG and
  JUnit versions would be the reference if (b) were chosen. The choice is reported as a decision.
- Scratch, logs and outputs: `.tmp/q628/` of the VM's checkout.

(This entry was written on `628-jb6-part1` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-06: j2g: the class-literal rule made live (branch `j2g-classlit-1206`, not in tonight's G4/G5 rebuild)

- **What:** the rule of 452714830 (java-design-1122, queue 517's finding 1: a class literal reaches its class's initializer and a
  concrete class's constructors, the class instantiated) was in `scan-node!` alone; `run` scans every node through
  `plan-node`, whose `:class-lit` plan only used the classes, so the rule never ran (found by j2g-clinit-1206's reading of G4's
  stubs). Both paths now call `reach.ae`'s `class-lit-st`; the plan runs it each time (its effects are idempotent, and a note
  of an unavailable class must be the current method's, so a shared plan-once would lose notes). The coordinator's call: a
  separate change from 040903ebe, after the G4/G5 rebuild.
- **Test:** `bin/j2g-unit`'s `test-class-literal` (fixture test/j2g/unit/classlit: Lit's initializer and both constructors
  reached and Lit instantiated, AbsLit's initializer alone, IfLit nothing; the controls: the literals are `:class-lit` nodes
  of Main's code, and Unseen, a field's type alone, reaches nothing); on 040903ebe two of its six checks fail. `bin/j2g-unit`
  480 passed, 0 failed.
- **What it would add to G4** (estimated from n2-1205's translated G4 program, not run: every `C_class` symbol in a
  translated function, less the registry, casts, instance checks, `getClass`, array components, monitors and enum helpers,
  against the classes whose `C_clinit` or constructors are stubs; `.tmp/an/py/classlit.py` of the branch's worktree; the
  filter keeps some uses that are not literals, a synchronized static method's class among them): about 183 classes gain,
  25 initializers and about 254 constructors directly, and up to about 1,000 of their methods that are stubs now become
  dispatch targets once the classes are instantiated, with what those reach beyond (not estimated; against G4's 58,502
  classes and 294,312 reached methods, small). Ghidra's: about 50 `ghidra.program.util.*FieldLocation` classes
  (ProgramLocationComparator's class order and the field mouse handlers' supported classes; ProgramLocation is also restored
  by `Class.forName` from a SaveState), the Go RTTI types (GoArrayType, GoChanType, GoFuncType, GoInterfaceType, GoMapType,
  GoPlainType, GoPointerType, GoSliceType, GoStructType, GoVarlenString, GoSlice, GoModuledata: GoRttiMapper's and GoType's
  class lists, instantiated by the structure mapper), PEF's 10 relocation classes (RelocationFactory's list), 12 of
  BouncyCastle's ASN.1 types (their own literals in their initializers), and a few of the JDK's (the boxes' caches,
  ManagementFactory, Security's providers).
- **G4's and G5's six ELFs** (ghidra-demo's `pin/elf-g4.edn` on g4-judging-1206 and g5-judging-1206, the same six:
  p4-hello, calls, loop-sum, two-objects, musl-string, data-bss) are Arbace's AX4 static freestanding x86-64 ELFs made by
  Arbace's assembler and linker, not Go binaries. The JDK's release-mode class logs over them
  (`.tmp/ghidra/work/g4/analyze/release-classlog/classlog/`, G5's likewise) load 41 classes of `...bin.format.golang`, the
  RTTI types among them (GoRttiMapper's class literals resolve: loading, not initialization), and G4's Go run matched the
  JDK's exports with those classes stubbed: no run of the six initializes or instantiates them, so the change adds code and
  no behaviour there; a Go binary's analysis would need it.
- **Keys:** gate key 3ac2e4a6... (040903ebe) -> 9cab071d...; `arbace_javac_key` c4b4ce0a... -> fceac593...;
  `arbace_runtime_key` unchanged. J2G-SPEC: "A class literal", under "Roots from a program's metadata".

(This entry was written on `j2g-classlit-1206` against the journal before the reset; moved here unchanged at its merge into window-1210, 2026-12-09.)

## 2026-12-09: window-1210, the key window's merges (JB1-JB4, JB6 part 1, j2g's class-literal rule, MLS6)

One integration branch for every pending change that moves `gate_key`, so that one rebuild serves them all: `window-1210`
from mac/next 8297c190a, the merges in this order: `mac/jb1-1207` e2fb06463, `mac/jb2-1207` e30a9021d, `mac/jb3-1207`
46e7e01d7, `mac/620-jb4-varhandle` 4fc378b83, `mac/628-jb6-part1` 5aa9eec09, `mac/j2g-classlit-1206` cfd3050ad,
`mac/mlir2-M-tablegen` 100a0d6db (`mac/jb0-data-1207` left out: the Mac's data, unrelated history). Each branch's journal
entries moved to the end unchanged, each with its note.

- **Test ids.** jb1 and jb2 recorded their new tests from the same base as t08759-t08763, and next gave t08762 to JB5Own
  (b1c447b99): five ids taken twice. next's and jb1's other rows kept their ids; jb1's RuntimeBootstraps and jb2's five
  `test/java/jb/` programs were left out at the merges and recorded again on the merged corpora (`bin/java-check
  --record-ref --only 'test/java/jls/RuntimeBootstraps\.java|test/java/jb/'`, jdk26u's JDK 26, 60 s): the scan's next free
  ids, t09152-t09156 (jb) and t09162 (RuntimeBootstraps), each row the branch's but for its id and `:classes` (the package
  name is in the class files; stdout's digest and length the same); `test/java/verdicts.edn` regenerated (`bin/java-check
  verdicts`). The alternative, editing the ids by hand, would have left the `:classes` digests wrong.
- **JB3's data.** jb3's `bin/jrt-convert update` wrote the platform's 68 `module-info.class` files into
  `jdk/data/jdk/internal/jrt/modules/` and counted them (`:data 202`), but `.gitignore`'s `*.class` kept them out of its
  commit. Copied as its generate step copies them (the platform directory at the pin), `.gitignore` excepting them.
- **Code.** `arbace/j2g/out.ae`: next's `fc?` and jb3's `mod?` in Class/Module's init together; `arbace/j2g/reach.ae`: jb4's
  run-time VarHandle predicates and the class-literal branch's `class-lit-st` both; `test/j2g/unit.ae`: both sides' tests.
  `bin/j2g-unit` (on be3d7933's gate executable, `J2G_UNIT_SOURCES=arbace.classes.analyze`): 563 passed, 0 failed.
- **jdk/provenance.edn** carries the merged tree's counts (4100 sources, 4364 forms, 203 data). Its proof, `bin/jrt-convert
  verify`, needs javac's tool at the window's `arbace_javac_key`, built after the window's gate build: pending, as are the
  JB branches' runs on an executable (their check rows; `bin/reap` names 17 tests without rows) and jb4's JDK 26 records.
- **Not resolved:** jb3's three jls programs have no golden file, so `bin/java-check golden --control` (the essential
  `java-check-judge`) fails on them, as on jb3 itself: golden files and their review, or a move to jb2's `:jb` corpus, is
  the owner's choice.

## 2026-12-09/10: window-1210, the golden files, j2g's module renames and jdk/'s proof at the window's javac key

- **Golden files** (`43e063a3e`): jb3's three jls programs (ModuleDescriptors, ModuleFinders, ModuleLayers) and jb4's four
  (InvokeCombinators, InvokeExtras, VarHandleKinds, VarHandleViews) have `.out` files, each line reviewed against the JLS, the
  API or the JDK in `test/java/jls/golden.edn` (1,728 reviewed lines; VarHandleKinds' 1,188 regular lines checked by a
  simulation of each access mode, scratch in the worktree's `.tmp/tmp/golden-rev/`); jb4's four recorded in
  `test/java/ref-jdk26.edn` (t09545, t09546, t09552, t09553, no id collision), the seven `:golden` in `verdicts.edn`;
  `bin/java-check golden --verify`, `--oracle` and `--control` pass, which resolves the entry above's "Not resolved".
- **j2g's Go names** (`1b5ffdcb5`): javac's tool build at the window's first javac key (1ec6d767...) stopped on 11 duplicate
  Go names in package jrt: JB3's `java.lang.module.Configuration` and `Resolver` beside `javax.security.auth.login.Configuration`
  and `javax.naming.spi.Resolver`, which the world held already (java-design-1122). `bin/javac-vendor names`
  (`test/j2g/gonames.ae`) reported both pairs in both worlds, so the window's gate build would have stopped too. By the
  `renames` table's rule (the side new to the world renamed) `arbace/j2g/names.ae` maps them to `Module_Configuration` and
  `Module_Resolver`; after it gonames reports no duplicate in either world and `bin/j2g-unit` passes (563, none failing).
  Alternatives: renaming the older classes (moves names the shipped world's code already uses) or leaving `java.lang.module`
  out of javac's world (JB3's point is that it is in it): neither.
- **javac's tool** at the window's javac key 8abb02f3... built by stage 0 (`bin/javac-vendor tool
  .tmp/gate-exe/javac-8abb02f3ced136091975 --host target/seed/amd64/arbace`, no `--aot-base`), 11,919 s, j2g 5,668 s of it.
- **jdk/'s proof**: `bin/jrt-convert verify` on that tool (`REPR_JAVA_EXE`, under the heavy lock at 14 GiB, `GOMEMLIMIT=28GiB`):
  4,100 Java files converted (3,885 read natively, 215 fallbacks to javac), 0 failures, 4,364 of 4,364 forms files and 203
  data files equal to the committed jdk/, byte for byte; only the provenance's host differs (0c58be88... against this run's
  8abb02f3...), which verify does not compare. So no `update`: jdk/ as merged (jb4's forms included) is the conversion at
  the window's key, and its provenance waits for the final tool after the next merges (d628-2-1209 moves the reader's hash,
  so the provenance files are written then, by the tool at the merged javac key).
- mac/next merged again (695b18534, then 30ed9abef: the great-great milestone's survey, GG1 and GG2's journal, the MLIR row's
  records, x86i's AVX and AVX-512), the journal as next's followed by the window's entries.
- Not merged yet, for the morning: gg12-1209, d628-2-1209, jv4-1209, jv5-gaps-1209.

## 2026-12-09: D628-2 (a), `new C<T>()` in the read without javac, and two more gaps the baseline showed

- **The decision:** the user's D628-2 (a) (the Mac's report `reports/628-jb6-frameworks-part1.md` on `mac/queue`, "A regression on
  next"): commit the probe's fix in scope.ae, then nojavac-check and the provenance redone on the host.
- **The cause:** c279cb8d4 (java-print-1129) made convert.ae's `new-class` ask `:names/type-tree` of each type argument of the class
  tree; the native provider (scope.ae, `:NEWCLASS`) typed only the class tree, so every `new C<T>()` fell back to javac (the samples'
  TypeAnns.java, 4 fallbacks against the known 3; 19 files of jdk26u's test/lib).
- **The fix (7e483021d):** `:NEWCLASS` puts `:type` on each explicit type argument of a `:TYPEAPPLY` class tree (an `:ANNOTATED_TYPE`
  unwrapped), typed in the creation's env as Attr.visitNewClass does. The qualified `o.new C<T>()` too: only C is a member of o's type,
  T is a type of the scope, so the probe's `(not (:encl t))` is dropped; with it the new sample's qualified creations still fell back.
  New sample `test/repr/java/java/sample/NewTypeArgs.java` (plain, nested, inner, `this.new` and `o.new` with type arguments); its
  controls, read without javac on a stale tool with the checkout's scope.ae: before the fix 5 fallbacks (TypeAnns, NewTypeArgs), the
  probe's fix 4 (NewTypeArgs, the qualified ones), this fix 3.
- **Two more gaps (d153979b4),** found when the baseline gave 1 fallback (Compiler.java, `declined :names/hoist: no symbol`; it read
  natively at the gate's last pass, 2026-11-18, before 723e433a3) and, once that was fixed, a difference: (1) n-java-hoist's
  `eval-safe?` (723e433a3) asks the symbol of every name of a statement, `java` of `instanceof java.lang.reflect.Method` among them,
  which the provider resolved as a value: scope.ae's `w-type-names` now marks a qualified type name's qualifier a type or package name
  (`:type-expr?`), which also covers the test/lib reports' `:names/hoist` on fully qualified names in expressions (HprofReader,
  FileUtils' kind; a scratch file with `java.lang.reflect.Array.newInstance(..., i++)` read natively, equal to javac's); (2) model.ae's
  `const-value` gave a native field symbol the local's answer (`d/local-constant`, nil), so since 7175a240c a constant read through an
  expression (`gen.EQ`) lost its `(do gen GeneratorAdapter/EQ)` natively: a field now takes `d/field-constant`.
- **The proof** (javac's tool rebuilt at the checkout's `arbace_javac_key`, 9cbaaa778bce, by `bin/javac-vendor tool` under the heavy
  lock, j2g on the gate build `be3d7933e0b62a1d2e18`'s executable, 5,447 s; a first build at 52c68b8bc33b for the first commit, 6,987
  s): `bin/repr-java nojavac-check --corpus samples,baseline` passes: samples 27 files, 24 native, 3 fallbacks (the known 3), baseline
  183 of 183 native, the forms equal to javac's. `jdk,javac` were run too, on the first tool with the checkout's sources (the fixes could
  move them: every native read of `obj.C` and every qualified type name): javac 2,329 of 2,329 native, jdk 4,023 of 4,024 with the forms
  equal; its one fallback, jrt's own `jdk/internal/jrt/VarHandles.java` ("a conditional's arm calling with its binding", the samples'
  known reason; the file changed 2026-11-26, eb408fb7f, after the jdk part's last pass), is not this change's and is left. `bin/repr-java
  check --update`: only the new sample's expected forms (`baseline.sha256` unchanged); `roundtrip --corpus samples --text --record`:
  NewTypeArgs passes every level (forms, ae, classes, record, text, anew); `samples-known.edn`'s hand-written reason for Features kept.
- **The provenance (this commit):** the fix moves `repr_java_reader_hash` (e8cbc0b5 to 67b637e0). Redone on the new tool:
  `bin/jrt-convert update` (4,284 of 4,284 forms equal to the committed ones, data and sources.txt unchanged), `bin/javac-vendor convert`
  (2,512 forms files, none changed), `bin/clojure-tests --java-fixtures update` (15 forms files, none changed), `bin/java-check --forms
  update` (428 tests, 880 files, none changed): only the `:repr-java` and `:host` lines moved; `bin/provenance-check` passes. Two
  by-products not taken: jrt-convert update's `:host` came out empty (javac-vendor convert, run beside it, rewrote `jdk/javac/edge.edn`,
  which is in `arbace_javac_key`, so the end of the run found the tool stale), set by hand to the tool's line, the run's forms being
  the proof; and that rewrite of `jdk/javac/edge.edn` (an `:exists` set of 7 classes the tool's j2g run asked, on the gate build's
  executable as host, beside the committed record) was restored, since committing it would move the javac key again: the full gate's
  javac edge check on its own tool decides it.
- **Left:** `bin/repr-java attr-check --corpus samples` differs on one fact before and after these commits (`:names/type-tree` of
  TypeAnns.java's receiver parameter `@TypeUseA TypeAnns<T> this`: javac's type carries the annotation, the native one not), a
  pre-existing gap (its declines go from 14 to the known 3 with the fix). The jdk26u corpus (weekly) was not run.

## 2026-12-10: window-1210, the morning's merges, the edges and the provenance at the final javac key

- **Merges** (each its own commit, `bin/markers-check` after each): mac/next 20b6094e1 (`4b08e5f36`; the journal as next's
  file followed by the window's entries, doc/mlir/ODS.md both sections kept), mac/gg12-1209 421eb8fc0 (`18b0141ce`; .gitignore
  both lines), mac/d628-2-1209 cc2918245 (`17983a824`; the journal, D628-2's entry appended; jdk/provenance.edn), mac/jv4-1209
  67e73f4bd (`7ac32193d`; jdk/provenance.edn's :files), mac/jv5-gaps-1209 995424d18 (`62ac9107b`; the Makefile's .PHONY line,
  JV4's jvmi and JV5's javad targets both kept, and CLASSFILE-CROP-SURVEY.md, "As built: JV4" then "As built: JV5"). Fixes:
  L13's two comments named `arbace.asm.tablegen` beside MLS6's move (now `arbace.tablegen`), and
  `.tmp/jvmi` (JV4's bin/jvmi) had no row in test/gate/caches.edn (caches-test --coverage), now `5ca8d11e4`.
- **Checks** on the merged tree: `bin/javac-vendor names` (0 Go names twice in either world: 7,519 and 11,167 classes),
  `bin/j2g-unit` (563 pass), `make -s check-makefile`, `bin/records-check` (9 pairs, 0 problems), claude-md-test,
  gate-key-crops-test, caches-test --coverage (after the row), crops-test and `bin/gate --costs` (rc 0) pass.
- **The edges.** javac's tool at the merged key a60b2244e2f6 (10,081 s) built; `bin/javac-vendor edge` (the own recorder)
  stopped: the kept :method-order of java/lang/invoke/MethodHandles lacked JB4's countedLoop overloads. The remedy the tool
  names, the oracle tier by hand as on 2026-12-08 (622, 1a912ce2c): `bin/j2g-edge update --jvm` (2m43s) re-recorded jdk/edge.edn
  (the classes the merged world now holds leave it: JB1-JB4's, JV4's six, ForkJoinPool$WorkQueue; JV5's
  ForkJoinWorkerThreadFactory and its default join; HotSpot's orders of MethodHandles' countedLoop, ModuleLayer's and
  java.lang.module's overloads), then `bin/javac-vendor edge` on the tool's questions (REPR_JAVA_STALE_OK=1: only the answers
  moved) re-recorded javac's edge: java.lang.module's classes and four others leave it, and its :exists set of 7 classes is the
  one D628-2's convert wrote and left uncommitted, so settled by the tool's own record. The frozen JVM's record of javac's edge
  (`edge-verify --jvm`) equals it but for that set, which the JVM's run over the program and the forms never asks (`1a6b0075c`).
  The edges moved the javac key, so the tool was built again at eb4a2b67a1d7 (8,076 s); there `edge-verify` passes with its
  control (the edge a fixpoint).
- **jdk/ and the provenance** (`914a5367e`): on the final tool, one after another, `bin/jrt-convert update` (4,364 of 4,364 forms
  and 203 data files unchanged), `bin/javac-vendor convert` (2,512 files unchanged), `bin/clojure-tests --java-fixtures update`
  (15 unchanged) and `bin/java-check --forms update` (428 tests, 880 files unchanged, 428 of 428 agree with the JDK's record):
  only :repr-java (a3ff113d: D628-2 and JV5's gap A) and :host move. JV4's six jdk/forms files were JB1's already, byte for
  byte (e28c47375). The same runs on the first tool (a60b) changed nothing else either. `bin/provenance-check` passes.
- **JV5's gap B**: on the final tool `bin/repr-java javac -g --module-version 0.1 --module-source-path ...` over alliin's 281
  sources gives 445 class files, manifest ed9d0ddb41f2..., the oracle record's :build, byte for byte the JVM javac's (12.6 s);
  bin/javad's header notes it (`026f63b9c`).
- Keys at the head: gate_key 81a76a4d66ce99c16e71, arbace_javac_key eb4a2b67a1d78fed32cd. The gate build is the coordinator's.

## 2026-12-10: go-whim by its pin (the user retired the checkout)

The user (2026-12-10 morning): "I've retired go-whim together with alliin and a few other checkouts from this host, while the remote
origin is still there on github untouched." The essential gate's `scheme-read-essential` had failed on the absent `/root/go-whim`
(12-09's masked gate); Scheme's whimsical, OCaml's whiml and C's crefactor corpora all read it in place, every pin at 80c49bf5
(`main` of github.com/arbace/go-whim). Since `gowhim-1210` f42b726df (a Sonnet agent; next fast-forwarded to it): go-whim comes in by
its pin as jdk26u does, `bin/lib/crops/gowhim.bash` (`$GOWHIM`, else `../go-whim` at the pinned commit, else the verified shallow fetch
in the main checkout's `.tmp/go-whim/COMMIT`; worktrees and clean clones the main checkout's) and `bin/go-whim path|fetch|check|test`
(the commit and the seven pinned trees, `crefactor/{cc,c23conf,c23conf/testdata,cemit,clisp}`, `whiml`, `whimsical`, held; a fetch
verified in a `.part` directory before it is kept); the readers `bin/repr-scheme`, `bin/repr-c`, `bin/repr-ocaml`, `bin/lib/repr-c/*`,
`bin/lib/ci/*` and `bin/gate --pins` use it; OCaml's literal `:root "/root/go-whim"` dropped; a caches row; Makefile targets. The
library under `bin/lib/crops/` (already in `arbace_crop_paths`), so out of every key: `gate_key` 7ba746101d6c14baf188 at next
20b6094e1 and at f42b726df. Proof: the fetch from GitHub (3 s) and `check`; `bin/go-whim test` (12, the negative controls a changed
file, a wrong tree, a wrong commit, a corpora file out of step); `scheme-read-essential`'s command rc 0 (30 s); `bin/repr-ocaml corpus
check`; `bin/repr-c ccdump-build`. The host chose the fetch by pin over a vendored copy (go-whim is not Arbace's to vendor whole).
`bin/gate --pins` failed on three things unrelated to go-whim, left for the clean run's preparation: the host's Chez is 10.4.1 against
the pinned 10.3.0 (its boot files absent), `bin/repr-python pins --check` in a worktree, and MLIR's oracle packs not on this host.
The agent's last command carried a stray `pkill -f`, refused by the permission system (nothing ran).

## 2026-12-10: mlir-essential's AOT row, a digest per architecture (the Mac)

The masked gate's second failure (12-09): `mliri eval --aot`'s Integration/Dialect/Complex/CPU/correctness.mlir#1 printed another
digest on amd64 (863c5ffc9f31626a) than the Mac's arm64 record (ae0728ad7b54874b). The Mac's cause (`mac/mliri-fma` 7b787ded9, next
fast-forwarded to it): not fusion (the program built with every fusion off, `-gcflags=all=-d=fmahash=n`, printed the arm64 digest
again) but the hardware's default NaN: `complex.pow((0,0), (-1,0))` makes its NaN by an invalid operation, x86's with the sign bit
set (`-nan`), arm64's without; the amd64 text is the arm64 text with output lines 25 and 26 signed, rebuilt and its digest matched;
upstream's test ignores the sign for this reason (llvm-project issue 58531). The fix: that row's digest is
`{:amd64 "863c5ffc9f31626a" :arm64 "ae0728ad7b54874b"}`, judge-aot comparing the entry of the architecture the programs were built
for (`MLIRI_AOT_ARCH`, `go env GOARCH`, bin/lib/repr-mlir/aot.bash), `--record` setting only that entry, a string digest judged as
before; the NaN's sign left unmasked (the interpreter keeps the target's semantics; the other rows' NaN signs come from their data
and agree on both); doc/mlir/MLIRI.md, "A digest per architecture". Crop paths only, no key moves (gate_key 7ba746101d6c14baf188).
Proof: on arm64 the row passes and the two entries swapped fail ("1 rows differ", exit 1); on amd64 (the host, 2026-12-10) `bin/repr-mlir
eval --aot --only` the row: 1 run, 1 pass, no row differs, rc 0.

## 2026-12-10: the oracles' pins after the host's apk upgrade (queues 635, 637; the user's rulings)

The host ran `apk upgrade` on 2026-12-08 and 12-09: python3 3.14.10-r1 to 3.14.11-r0, chez-scheme 10.3.0 to 10.4.1, so `bin/gate
--pins` (the clean run's first step) failed on Python's and Scheme's oracle pins; a third failure, MLIR's oracle pack
`mlir-oracle-results-llvm-23.1.7` (7e7fd1d2...), was the host's stale mirror of `oracle-packs` (`bin/oracle-records fetch` took it,
the failing line already naming that command). The Mac's survey (queue 635) compared (a) re-pinning to the upgraded versions (Python:
28,281 pack members and 49,278 reference runs re-recorded; Chez: 23 dumps, 15 essential dumps and the hand-made reader records) with
(b) the pinned versions kept as fetched apks extracted into .tmp, never installed, as rustc is. The user (2026-12-10): "Keep 3.14.10",
"Keep 10.3.0" (635-1 (b), 635-2 (b)). The host fetched the two apks from mirror.latigo.net (the one copy found that still serves
both) into the main checkout's `.tmp/pinned-apks/x86_64/`: python3-3.14.10-r1.apk (549ed16b...) and chez-scheme-10.3.0-r2.apk
(42394086...), each by its SHA-256 and by `apk verify` against Alpine's keys. Queue 637 (the Mac, `pinned-oracles-1210` 4423e8f5f,
merged into next at 6e20ded55): `bin/repr-python oracle take|which` and `bin/repr-scheme chez take|which` extract them into
`.tmp/python-3.14.10/root` and `.tmp/chez-10.3.0/root` (the main checkout's for worktrees and clean clones; dl-cdn then latigo
when the local copy is absent, each by digest), the oracle steps and pin checks run on them (Python with
`LD_LIBRARY_PATH=<tree>/usr/lib`: the binary has no RUNPATH, so the host's 3.14.11 libpython would load), a second mirror for the
site-packages corpus (dl-cdn has dropped 5 of its 20 pinned apks); crop paths only, gate_key 7ba746101d6c14baf188 before and after.
Proof on the host (a scratch worktree at 4423e8f5f): `:python c94aabf8...` and `:chez 1abe097a...`, the identities the records
hold; `bin/repr-python pins --check` "the oracle, the tarball, the apks and the corpora hold"; `bin/repr-scheme pins check` with
Chez 10.3.0's pinned tree; `bin/oracle-records verify scheme chez-dumps --sample 8`: 8 entries equal, the crossed pair differing
(control passed). Left: the wheels' layout re-record needs the site-packages corpus's pinned pip (no pip in the python3 apk);
638's guard line goes into 637's three new libraries when 638 merges.

## 2026-12-10: the class-file crop's readiness (queues 636-651), every oracle toolchain pinned, the hosts' packages trimmed

Recorded together from the host's notes, in the order they came. The Mac's queue built the class-file crop's light parts and its
readiness for JV9's splice (636, 639-651; the user ruled 644-1, 645-1..3, 646-1..2 and 647-1..4, each as recommended); the host's
agents pinned every oracle toolchain as extracted apks, never installed (the user: "pin the remaining oracle toolchains the same
way"), after which the user removed the system copies and every package no project needs, on both hosts ("keep the divergence
minimal"; doc/ALPINE.md); the window (window-1210) went to its gate build.

- 636 done (the Mac, printer-fold-1210 354a9a984 on 1aa7f4d4d; report queue 40a3da779): repr/java's printer folds the
  converter's expanded conditions back into && || ! (print.ae's fold-cond), a fold kept only when a model of cond-form and simplify
  rebuilds the printed forms exactly; samples (23), baseline (173) and test/java/forms (447) print byte for byte as before; alliin
  41, javac 7, jdk 57 files fold, each reading natively the same or closer (3 alliin files now equal the committed forms);
  REPR_JAVA_PRINT_FOLD=0 prints as before; AssignmentExprent printed and read --no-javac equals its forms (the fold off: declined,
  the control); peak 2.60 GB. Moves javac's key (repr/java), not gate_key. To merge with 638 into the window; javac's levels
  (roundtrip samples,baseline,jdk plain and --text, the report's command) on a tool at the new javac key: a move to a pass
  re-recorded from the whole run, a move to a fail back to the Mac.
- 639 done (the Mac, jvm-row-1210 9d8be5903; report queue 8a2c50fb0): the class-file row's machinery, write-ahead: one reap
  reader `:jvm-records` (agreeing with eval's judge 114 of 114), classes files test/jvm/divergences{,-aot,-print}.edn (-read in
  goi's format), drafts test/jvm/row/{cells,crops,independence}.edn with row.ae to splice them (cells.edn and crops.edn untouched),
  the fragment test/gate/crops/jvm.edn not spliced (gate.crops check 0 problems on a scratch splice, its control 2); on a scratch
  cells.edn: read 134,671/0/0, eval 2,641/0/6 plus 108 pending (JV4's batch), AOT no check yet, print 88,286/0/0, 11 controls;
  scored apart: completeness 74.0, maturity 82.7 (91.1 spliced), independence 99.9; F3 (a latent NPE in bin/reap on an unmapped
  kind) fixed. The user (2026-12-10): 639-1 (a) the essential's javac-made classes as a pinned pack, 639-2 (a) the controls as
  committed lists, 639-3 (a) check-b2j keeps the class-file results its stand-in rows were judged against. Queued 640 (those
  applied) and 641 (JV8's light rest: ConstantBootstraps.invoke, the retained memory per lifted definition, the array registry).
- 640 done (the Mac, jvm-row-1210 be6337a5e; report queue 690ec2341; keys unchanged): `bin/repr-jvm pack make|check`
  (test/jvm/packs/essential.{tar.xz,sha256,members}, the readers taking corpora from the pack, falling back to the host's made
  class files while none is committed; a JDK 25 stand-in of 264 members passes, one member altered fails at its pin), the control
  lists test/jvm/controls-{read,symbolic,checks,eval}.edn read by the judges and crops-score (maturity 82.7 to 85.1 scored apart),
  checks --corpora's own controls, eval_b2j's :refs (the case classed from them), :interpreted-speed removed, the .tmp/jvmi caches
  row. The user (2026-12-10): 640-1 (a) the pack read first at every level; 640-2 (a) the pack made with --accept and the two
  corpora (javac-samples-java, java-jls) re-recorded (their digests predate their 12-06..08 sources). The host's part after the
  merge: `REPR_JAVA_EXE=.../javac-KEY20/arbace-javac bin/repr-jvm pack make --accept`, the counts and digests into
  test/jvm/corpora.edn, `pack check`, the roundtrip, symbolic and checks --corpora re-records of those two corpora, one commit.
- 641 done (the Mac, jv8-rest-1210 deda3241d on 27cf7ca91; report queue 23b80da43): ab13f184a interp (lambda classes
  named per class definition: the memory kept per repeated definition fixed; 60 definitions on stage 0 flat 548 to 550 MB, the control
  keeping them 553 to 635 MB; Java's essential interp 428 of 428), aac047963 the loader (ConstantBootstraps.invoke as JVMS 5.4.3.6 and
  jdk26u define it; an EnumDesc label in switchIndex; moves gate, javac and runtime keys; proven only on the rebuilt executable),
  3ca03fd31 b2j's Rt/condy (a condy-invoke fixture, classes, census; `bin/b2j units` 23 of 25, 0 fail, 13 controls), deda3241d the
  survey. The user (2026-12-10), 641's four decisions as recommended: Enum$EnumDesc into jrt's world at the next world batch;
  the loader's own lambda leak (Bytecode.lambdaKlass's setDefiningLoader, about 1.56 MB a definition) fixed in the next loader batch
  (today's if ready); every lifted class b2j's loader after the re-seed carrying 6dc7341dd; arrays over nine dimensions in b2j
  through java.lang.reflect.Array (no gate_key move). An incident on the VM: an agent's probe run directly on stage 0 under only a
  soft GOMEMLIMIT grew to 63 GB and was OOM-killed (09:28, that process alone); the Mac's briefs now require a hard ulimit -v.
  The window staged on wm-preview-1210 (next 59b8567e2, 636, 638 with the jvmi work-path fix, jvm-row-1210 be6337a5e, jv8-rest-1210):
  gate_key e4637eb76d6f869aa47a.
- A slip while staging: `git worktree add` failed (a path given as a revision), the `cd` after it failed, and the first
  merge (mac/printer-fold-1210) ran in the main checkout, making a local merge commit on main (55f43b2e2); reset at once to
  30ed9abef (`git reset --keep`), never pushed, no running process's script touched (heavy-lock unchanged); the staging then done
  in its own worktree with the cd checked.
- JV6 write-ahead (an Opus agent, jv6-1210 b890bec17 from jv5-gaps-1209; merged into the staged window c59ae19f7): `bin/javad
  source variant|run|universe|standin` (each module: its -g:vars variant compiled again by javac on Arbace from
  jdk/javac/platform-build.edn, decompiled `-g -s`, recompiled with the build's options, the decompiled tree first in the
  --module-source-path pattern, a refused file taken out, at most 6 rounds), `test/jvm/source.ae`'s judges (same code: javap's view
  over repr/jvm's bare forms; same class; byte for byte against the variant; 48 negative controls, every run), records
  test/jvm/source-results.edn (empty, not recorded: the records must come from javad on Arbace), divergences-source.edn, the
  essential list (264 classes), the rotation subset test/jvm/subsets-source.edn (apart from jvmi's subsets.edn, which
  test/jvm/subsets.ae writes whole), three steps in the fragment (jvm-source-essential, jvm-source rotated, jvm-source-weekly) in
  place of 639's placeholder. On the stand-in (alliin 6b82f937 on jdk26u's JVM, never a step): the nine modules 9,744 of 9,857 same
  code, 19 classed (`:append-charsequence` 18, `:compound-concat-array` 1: the JDK build's -XDstringConcat=inline, which alliin's
  rtg.jar never used: decompiler fixes owed for 100), 94 lost to the stand-in's heap (Character$UnicodeScript); byte identity at
  alliin's measure 9,356 of 9,732 run (alliin had 9,499 of 9,862 on its rtg.jar); javac on Arbace refused nothing with whole modules
  as context (slices of 50 made it refuse 31 class files that pass at 500: the records from whole modules). Costs: decompile 26-36 ms a
  class, recompile 24, judge 10-15; the 68 modules about 30 min plus 12-17 x F min (F javad's slowdown against HotSpot). Gaps: javac
  on Arbace's file manager refuses `--module-source-path M=DIR` (javac key; the pattern form works); the class count 9,857 against
  alliin's 9,862 (alliin's list not in the harvest; the exit read as "every class file of the nine"). No key moved.
- 642 (JB6, the VM; jb6-1210 1a9f0e881 on next 59b8567e2, no key moves): TestNG 7.3.0 (JCommander 1.82) and JUnit 5.13.4
  (platform 1.13.4, opentest4j 1.3.0, apiguardian 1.1.2) at jtreg 8.1+1's pins, 13 Maven pins; native read on stage 0 TestNG 427 of
  439, JUnit 632 of 637 (1,136 forms, 7.1 MB, test/java/frameworks/forms); 13 declines modules absent from stage 0's pack, 4 two
  reader gaps; TestNGMain/JUnitMain give jtreg's verdict, behind JAVA_CHECK_FRAMEWORKS=vendored (6,417 plans unchanged unset, 1,083
  changed set). Rulings (the user, 2026-12-10): 1 (a) run.ae requires the imported packages' namespaces from ARBACE_PATH; 2 (a)
  vendored behind the variable until the interp proofs on the shipped executable, then the default with the clean-room runner a
  negative control; 3 (a) TEST.properties' TestNG.dirs/JUnit.dirs honoured, re-recorded; 4 (a) the Guice/JSR 305 stubs kept, the 3
  @CsvSource tests a divergence class; 5 (a) the reader gaps fixed in the javac window. Queue 643 does 1, 3, 4 (jb6-1210) and 5
  (jb6-reader-1210).
- The VM built jdk26u by the host's recipe (configure --enable-headless-only --disable-warnings-as-errors
  --with-source-date=1787576400, make images; boot JDK 25.0.5.1 against the host's 25.0.4, gcc 15.2.0): gensrc 2,303 of 2,307 equal
  (PlatformProps, UnixConstants: aarch64; CaseFolding: the boot JDK's Unicode; VarHandleGuards: getMethods' order), generated.sha256
  26 of 26. The JDK image's path by `uname -m` (java26.bash, gate-run.bash, bin/gate, bin/javad, bin/repr-jvm; staged b84bb2452).
  The user removed openjdk25-jdk, clojure, maven and go from this host (doc/ALPINE.md, next 15240fa08).
- 643 part 5 (the VM; jb6-reader-1210 1bfd34315 on next 15240fa08): arbace/repr/java/scope.ae marks a type name's package
  qualifier as naming a type (`q.Assert.ok(true)` no longer declines :names/hoist) and gives explicit type arguments on `new` their
  :type (`new ArrayList<String>()` no longer declines :names/type-tree); two samples with controls; on stage 0 both read natively,
  the other 19 samples unchanged, the frameworks TestNG 429 of 439, JUnit 634 of 637 (GuiceHelper reads; the 13 left the stage-0
  pack's). javac key c5ebdc846947 -> 2a64a5ce91e7. Merged before 640's pack (the samples are javac-samples-java's source).
- 643 parts 1, 3, 4 (the VM; jb6-1210 45a0c4041, no key moves): run.ae loads a test's imported library packages from
  ARBACE_PATH transitively, a file whose superclass is not yet defined retried after it (JUnitMain on stage 0 reaches stage 0's world
  gap Executable.getParameterAnnotations; unset, runner-test's 10 statuses unchanged); the class :csv-source-cut (t09733); java.check
  honours TEST.properties' TestNG.dirs/JUnit.dirs (6,417 -> 6,410 tests; t05789-t05807 move to java-util-framework; 7 leave the
  corpora, java/time t05417-t05420 and jdk/jdk t08104-t08106: 643-1 (a), the user, 2026-12-10, left out, :skip before).
- The two hosts' packages synchronized (the user: "keep the divergence minimal"; doc/ALPINE.md "The Mac VM's packages", next
  1004c41a4, 0bd8aedc3): on the VM apk add ca-certificates tzdata nodejs wabt wasmtime (+ names busybox-binsh ifupdown-ng mkinitfs
  openssh-client-default), apk del gawk (awk was GNU awk there) binwalk sudo openssl-dev readline-dev xorriso squashfs-tools mtools,
  names icu-data-en file ghc linux-headers make openssh-sftp-server rust unzip efibootmgr; on this host names alpine-conf apk-tools
  build-base busybox busybox-mdev-openrc fakeroot openssl shadow xz xz-dev, lld23 unpinned (23.1.5 -> 23.1.7, llvm23's version).
  Lines: host 81, VM 73, 69 shared; the rest the host's cloud provisioning, amd64's qemu-aarch64 emulation and reptyr, the VM's
  linux-virt pin and three names the host's line leaves implied.
- OCaml 5.5.0 pinned as extracted apks (the user, 2026-12-10; a Sonnet agent, ocaml-pin-1210 484327782, merged into next
  e4e35a0f7): an apk upgrade of 2026-11-27 had moved the host's OCaml to 5.5.2, so ocdump-build refused and the oracle tier's
  ocaml-dumps/ocaml-oracle were broken. The three 5.5.0-r0 apks per arch from mirror.latigo.net (dl-cdn dropped them), pinned in
  tools/ocdump/ocaml-apks.sha256, extracted into .tmp/ocaml-5.5.0/root by bin/lib/repr-ocaml/ocaml-pin.bash (bin/lib/crops/apk-pin.bash),
  wrappers setting OCAMLLIB first on PATH in bin/repr-ocaml and bin/oi; :host-ids :ocaml names the tree (absent without it). Proved
  with the system OCaml hidden in a private mount namespace (ocdump-build, corpus check --host, samples, dumps samples, roundtrip
  --cmi samples, ocamllex-check --host 38/38 with its control); a corrupted apk fails take. Alternatives: re-record against 5.5.2 (the
  records name 5.5.0), OCAMLLIB global in bin/gate (leaks to every step). The system ocaml5 removable on both hosts.
- WebAssembly's :oracle-packages record moved to the installed versions (wasmtime 50.0.1-r0, nodejs 26.13.1-r1, wabt
  1.0.41-r0; next b63b705fd): no command runs them, no result re-recorded. LLVM/Clang 23.1.5 + lld 23.1.5 being pinned the same way
  (llvm-pin-1210); the system llvm23/clang23 had moved to 23.1.7 (apk upgrades 2026-11-23, 12-05), bin/repr-llvm pins "NOT held",
  clang's predefined macros differing in C++'s host check. The user apk-upgrades often for security fixes: every oracle toolchain
  pinned by extraction (GHC, gcc/g++, riscv-none-elf-gcc, Chibi still system packages at their pins).
- 644 (the VM; jv6-concat-1210 2aca0fb76 on jv6-1210, no key moves): the decompiler's two patterns fixed by a patch series
  jvm/alliin/patches/ (0001 InvocationExprent's appendParamList casts to the called parameter's type when a more specific overload of
  the same arity applies: 18 classes; 0002 updateAssignment rebuilds a compound assignment over javac's inline StringBuilder shape for
  array and field targets: keytool Main), applied by GNU patch --fuzz=0 to the pinned tarball before every read and build, digests in
  forms.edn :patches, the unpatched stand-in still held to JV5's oracle. 644-1 (a), the user, 2026-12-10 (alternatives: the forms
  edited by hand, losing the Java review; a new archive). On the stand-in 9,763 of 9,857 same code (from 9,744), the 94 left the
  stand-in heap's; divergences-source.edn empty.
- LLVM, Clang and lld 23.1.5 pinned as extracted apks (the user, 2026-12-10; a Sonnet agent, llvm-pin-1210 5cb0964ca, merged into
  next 64354929c with the OCaml pin's conflicts resolved as both and its "queue 639" corrected): nine apks per arch (llvm23, -libs,
  -linker-tools, -test-utils, clang23, -libs, -headers, lld23, -libs) in tools/llvm/llvm-apks.sha256 from mirror.latigo.net, extracted into
  .tmp/llvm-23.1.5/root; wrappers (LD_LIBRARY_PATH to the tree, clang's --config-system-dir; argv0 kept for opt's messages) since the
  binaries' RUNPATH names /usr/lib/llvm23/lib; bin/repr-llvm llvm fetch|take|which; twelve scripts and bin/gate wired, :cxx/:llvm/:llvm-mc
  recipes name the tree. Proved: strace shows nothing of the system LLVM read; pins check holds (478 probes); repr-cpp host check "the
  recorded answers stand" (the 16 modes' macro differences gone); the live judge's probes 4/4 and llvmtest 43/43 with their controls;
  link-nonalloc's oracle ok; :cxx's identity e2af4f03 equal to the records'. Alternatives: patchelf (changes the bytes, so the identity),
  LD_LIBRARY_PATH exported (leaks), the system packages held at 23.1.5 (edge dropped them). The tree needs of the system only libffi,
  libxml2, zlib, zstd-libs and gcc's toolchain. aarch64's apks pinned and verified, its tree not yet taken.
- nodejs to be removed on both hosts (the user; no command ran it, no record was made by it: WAS18's oracle engine unused); Bun's
  pin deferred until a command needs a JS engine (the user, 2026-12-10), at the latest the JS crop after the milestone.
- 645 (the VM; jv7-1210 a1bf0bca3, keys unmoved): JV7's light part, the AOT route by decompilation: bin/jvmi aot (the case's
  sources recompiled -g, decompiled by javad (bin/javad decompile, new), recompiled by javac, JV6's same-code check against eval's own
  class files gating, read --no-javac, a --build-program directory; shards by java.check's compiled level), test/jvm/eval_aot.ae
  judging into check-aot.edn (eval's format plus :refused, :unbuilt), test/jvm/controls-aot.edn. 17 of 20 sample cases reach their
  forms; j2g's analysis of them 0 failures (2.87 GB); the 3 stopped at javac: (a compound pre-decrement's order, an empty enum switch,
  a local class's captured constructor argument): queue 646. Rulings (the user, 2026-12-10): 645-1 (a) the -g variant, the same-code
  check gating (eval's class files gated 13/20; the check beside 18/20, a pass possibly of different code); 645-2 (a) the survey's
  stage prefixes plus repr/java:; 645-3 (a) the java corpus only (428), the loader's mutants and the frozen jar n/a or b2j's at JV9.
  The VM's review reran the 8 judge proofs and 3 routes. LLVM's pin gained scudo-malloc (lld's multi-call driver; the VM's aarch64
  check, next 68ac9ced3), bin/lib/ci/musl's note to stderr (it reached FileCheck through the MLIR runner's stdout).
- 646 (the VM; jv7-three-1210 e6602aef5, keys unchanged): the decompiler's three AOT-route patterns as patches 0003-0006 (series
  751a9995, forms c664ae07; t06155 two causes, two patches): the three cases 14/14 classes same code, the repros 26/26 with each patch
  necessary, JV6's nine unchanged (9,763 of 9,857, every row 644's), 83 essential cases routed 73 -> 76. Rulings (the user, 2026-12-10):
  646-1 (a) the two patches apart; 646-2 (a) the seven left (five not-same-code: a for-init scope, a lambda's cast, a constant through
  an instance, a try-with-resources return, a foreach over a type variable's array; a javac refusal; a native-read decline) wait for
  the whole run's classing.
- Chibi 0.12 and riscv-none-elf-gcc 16.2.0 (binutils 2.45.1, newlib 4.6.0.20260123) pinned as extracted apks (the user; a Sonnet
  agent, smallpins-1210 a9b0b2cbf, merged into next d05b69170): :chibi's identity fa919cb9 unchanged (the recipe hashes the real
  binary); bin/si r7rs --chibi 1227/1234 as recorded, also with the system Chibi hidden; gcc16-rtlib.tar.xz rebuilt byte for byte from
  the tree, also with the system's riscv dirs hidden. The system chibi-scheme, gcc-cross-embedded (eleven cross compilers) and newlib
  can go. The system chez-scheme removed on both hosts (lz4-libs named for the pinned tree), ca-certificates removed (HTTPS on
  ca-certificates-bundle), test/java/audited-marker-test.bash's part C moved from joker to stage 0.
- GCC 15.2.0 pinned as extracted apks (the user; an Opus agent, gcc-pin-1210 4b535cff6, merged into next 415c8e7a4): 21 apks a
  machine (gcc, g++, libstdc++-dev, libstdc++, libgcc, libgcc-static, libgomp, libatomic 15.2.0-r9; binutils 2.45.1-r1; musl, musl-dev
  1.2.6-r7; fortify-headers 3.0.2; gmp-dev and pcre2-dev, whose headers test/c/host/headers.sha256 names; gmp, mpfr4, mpc1, isl26, zlib,
  zstd-libs, jansson, which cc1, cc1plus, as and ld load) in tools/gcc/gcc-apks.sha256, extracted into .tmp/gcc-15.2.0/root by
  bin/lib/repr-c/gcc-pin.bash; wrappers with --sysroot=TREE and an -iprefix to a missing directory (a relocated driver's own -iprefix put
  C++'s gcc include directory before /usr/include: the g++ search-list check found it; -B and -nostdinc rejected); paths read back as the
  host's (gcc_pin_unroot); the pinned clang's wrappers take the GCC tree as sysroot when taken. :gcc b0a52aaa and :cxx e2af4f03 unchanged;
  repr-c and repr-cpp host check, target oracle and verify-pack hold, also with the system gcc's directories and binaries hidden; strace
  shows only musl's loader outside the tree. The system gcc stays (the system's compiler) and follows upgrades. The system Chibi,
  gcc-cross-embedded and newlib removed on both hosts (36 packages, 1.4 GB); the lines 63 and 56, 52 shared.
- The user's further removals, after a search for packages no project needs: `apk del alsa-lib-dev cups-dev fontconfig-dev
  autoconf automake gdb perf` on both hosts (this host 76 packages, ~290 MB; the Mac 81): jdk26u's build dependencies (added back with
  the boot JDK to rebuild jdk26u), automake used by nothing, gdb and perf by no project. Checked: every pinned tree's NEEDED libraries
  resolve (both hosts), the jdk26u image runs, the pinned Python's C modules import, a GHC program links. The lines: this host 56, the
  Mac 49, 45 shared (next 433e00aff). Kept as the user's own tools (no project uses them): pigz, rsync, hyperfine, bat, fastfetch, ugrep,
  tree, doas, htop, atop, tmux, mosh, vim, ffmpeg, github-cli.
- GHC 9.14.1 pinned (ghc-pin-1210 fdab96883, an Opus agent): one apk a machine, relocatable as shipped (RUNPATH by $ORIGIN,
  ${pkgroot}, $topdir), the apk's usr/bin scripts re-rooted into .tmp/ghc-9.14.1/bin; :ghc b9908216 unchanged. Found: GHC writes its
  libdir into CPP's line markers and native-inputs, so the tree's live answers differed from records made at /usr/lib/ghc-9.14.1 (8 CPP
  dumps). Sent back before the merge: read the tree's paths back as the installed ones (as gcc_pin_unroot), no re-record.
- 647, the Mac's readiness audit of the .class crop (jvm-ready-1210 adf9ebcc5: javad-build's :cmd, :na-rule's AOT scope, NO PACK
  YET marks; scratch splice 74.9/93.5/99.9 as recorded, 99.9/100.0/99.9 with tonight's records). The user ruled all four (a): 647-1 the
  frozen corpus's :frozen-core and :frozen-shadowed n/a (the frozen design's consequence), the four world/loader gaps fixed; 647-2
  bytecode-check's 900 HotSpot-verdict mutants beside (judge 1.0); 647-3 an AOT case passes when either route passes it (a reap reader
  rule with a control); 647-4 a :kind :build javad-build step keying the host :javad, javad-check weekly. Queue 648 builds them.
- The window (window-1210 733bde6e4, an Opus agent): next, gg12-1209, d628-2-1209, jv4-1209 and jv5-gaps-1209 merged; javac's tool
  built twice (the first build's edge stopped on JB4's countedLoop overloads: `bin/j2g-edge update --jvm`, then javac's edge on the
  tool's own questions, 1a6b0075c; the second build at eb4a2b67 verifies its edge); jdk/, javac's forms, the fixtures and Java's forms
  unchanged but :repr-java and :host; JV5's gap B resolved (alliin's 281 sources by javac on Arbace -g --module-version: 445 class files,
  the oracle's :build manifest byte for byte). Its gate build at 81a76a4d started 12:47 (its own stage 0: gg12's seed scripts move the
  stage 0's pins line).
- The user removed /root/.debug (perf's build-id cache, 920 MB; no reader once perf was removed). abseil-cpp kept (mosh -> libprotobuf).
- GHC's pin merged into next (c977c08d6; ghc-pin-1210 6204f95a5 + 2c543e599): mapping the paths was not enough (the helper hashes
  each CPP-marked file by its path, GHC's interfaces hash them as dependent files; a helper change moves hsr_helper_hash, in every
  record's key), so bin/repr-haskell and bin/hsi re-run themselves under `unshare -m` where the tree's usr/lib/ghc-9.14.1 is at
  /usr/lib/ghc-9.14.1 (bound over the host's, else the tree's usr/lib overlaid read-only), ARBACE_GHC_NS=0 off; GHC's cc is the host's
  gcc (the pinned gcc's --sysroot wrote its header paths into hsc2hs's records: 57 native-inputs entries). Proved on the tree, also with
  the host's ghc hidden: verify-records the worktree's 11 interfaces alone (control, the namespace off: 19), array and deepseq 16 of 16,
  native-inputs 337 of 337 (control 360 diff lines). Pre-existing, found: haskell-native-oracle lists test:rare S1-S4 but test/haskell/rare/
  was never committed (cc6d2bf10, 2026-11-07); stg-progs' samples/LibSystem stale with the host's ghc too. Residual: hsc2hs's native
  inputs follow the system gcc's headers.
- The system ghc removed on both hosts (`apk add gmp-dev libffi-dev && apk del ghc`, the user; 8 packages, ~1.75 GB here): native-inputs 337 of 337 on the pinned GHC with no system ghc; the lines 57 and 50, 46 shared, the differences the 15 accepted (next 07c99b139). The user closed the day's Alpine simplification; this host's world equals the doc's line, no leftover of the day's removals, the nine pinned trees present.
- 648 done (the Mac): jvm-rulings-1210 d880d14f6 builds 647-1..4 on crop paths, keys unmoved (003bc9eed the two n/a; 2fa859294
  bytecode-check's 900 beside by the reader's :split-part, the AOT routes one :any-of check, bin/reap --self-test 19 cases with controls;
  d880d14f6 javad-build :kind :build, the host :javad keyed by the program's key file, the weekly javad-check with p1's plain-vs--g
  control, gate.crops check reporting an undeclared host). jvm-world-1210 739e8cf3c (RT.load's __init from a bound class loader, the
  :load-class-files case) moves the three keys: the next window's. Scratch splice: 99.9/100.0/100.0 with tonight's records. 649 posted:
  the planner's three refusals of the fragment (:frozen without :jdk, :never-loads on gate hosts, the essential pack's pin).
- Go's module cache /root/go stays on this host (it also holds the crops' corpora: ccorpus2, cc/v4, repr/go's); the Mac VM's,
  empty, removed by the user (015015b34, 5e4f73b32).
- 649 done (the Mac; jv9-plan-1210 392b0cc68 on jvm-rulings d880d14f6, keys unmoved): the seven :frozen steps only read the
  jar's bytes (:frozen dropped, the pin test/oracle/frozen-jar.sha256 kept in :pins: the :frozen identity, gate-run.bash:155); the 13
  :never-loads steps moved to program hosts (:prog, :javac-prog), REPR_JAVA_EXE="$GATE_JAVAC" as the core's steps; the planner's new
  unkeyed :awaits-pins (a step absent while a listed pin is not made; gate.crops check reports a stale mark; test/gate/awaits-pins-test.bash
  8 of 8); jvm-world-1210 ba470f161 writes a program's key through a temporary name (test/gate/program-key-test.bash 5 of 5; the next
  window's keys gate c3f8f839, javac cc1aa0bd, runtime 054902a5). The fragment spliced: --plan, --nightly, --weekly, --oracle rc 0.
- 650 done (the Mac; jv9-jar-1210 d43a1ceb3, keys unmoved): bin/lib/crops/frozen-jar.bash's crop_frozen_jar, the frozen jar's
  bytes by pin without a JVM (FROZEN_JAR, the checkout's .tmp/oracle-frozen, the main checkout's; a wrong copy refused, status 2; none,
  status 1, naming frozen_jar; strace: 37 execve, no java); bin/repr-jvm and bin/jvmi use it. 651 posted: a named corpus or list that
  resolves to nothing fails the row's checks.
- An Opus agent on hs-rare-1210: test/haskell/rare/ (native-check's test:rare S1-S4) never committed since cc6d2bf10, so the
  oracle tier's haskell-native-oracle fails as committed; the originals sought (unreachable objects, worktrees), else rebuilt from
  doc/haskell/NATIVE.md's description; stg-progs' samples/LibSystem's stale record traced.

## 2026-12-10: doc/KERNEL-DEMO-SURVEY.md landed alone (kernel-demo-survey-1207; its 2026-12-07 entry summarized here)

653-F4 (a) (the user, 2026-12-10): of the six branches on mac with no home, kernel-demo-survey-1207 lands before GG3's tag and the
other five are bundled then deleted from mac (doc/GREAT-GREAT-SURVEY.md §8.1). The branch's journal entry, dated 2026-12-07, was
written to the journal that ends at the tag `arbace-reaps-15-crops-v1` (2026-12-08) and was never merged, so this journal cannot take
it in date order; the survey document lands alone (via gg3-prep-1210) and its entry is summarized here, the full text at commit
`5813d4821` (in GG3's bundle of the branch):

- 2026-12-07, at the user's request: the kernel-demo quest surveyed, in the spirit of ghidra-demo: a minimal virtualized amd64 Linux
  pinned in a separate repo, read by Arbace into forms, translated to Rust, compiled by rustc and booted on KVM exactly as the C
  original. Design and light probes only, proposals KDS1-KDS15. The pin: kernel.org's Linux 7.3.8 (linux-7.3.8.tar.xz, 162,697,748
  bytes, SHA-256 92e118f3..., equal to sha256sums.asc's line; its PGP signature not checked). The build: tinyconfig plus a 16-line
  fragment (64BIT, PRINTK, TTY, SERIAL_8250 and its console, HYPERVISOR_GUEST, PARAVIRT, KVM_GUEST, PVH; no MODULES, BLOCK, NET,
  BLK_DEV_INITRD), gcc 15.2 and binutils 2.45.1, KBUILD_BUILD_* fixed: vmlinux 8,369,328 bytes from 539 C TUs and 27 .S, bzImage
  918,528. The boot: a 349-line scratch VMM in Go on /dev/kvm booted it to "Kernel panic - not syncing: No working init found." in
  0.74 s, 129 lines, only `kvm-clock: using sched offset` varying across boots. repr/c's probe: lib/string.c read whole once
  `__typeof_unqual__` and `const __auto_type` were spelled around (both later supported, K1's fixes); extended asm read as text,
  not SPEC §7.9's form. The pinned rustc 1.99.1: core for x86_64-unknown-none, a probe crate with code-model=kernel, AT&T asm!,
  asm goto, link_section initcalls and a C-variadic definition (stable since 1.99.0), byte-identical twice. The design: c2r, C forms
  to Rust forms (j2g's principles), per-TU Rust objects swapped into the kernel's own build, the transcript judged line by line with
  four recorded classes and controls; milestones K0-K8. Since then K1 is done (2026-12-08, journal of that day at the tag).
