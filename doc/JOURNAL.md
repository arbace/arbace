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

## 2026-12-10 to 2026-12-11: window2-1210, the line of the night merged and built (to the final build c140c6db)

The window after tonight's javac batch (batch-1210, the Mac's branch: jb6, steps 3-6, 8a/8b, the compiled level of t05790-t05801,
the score fix below) took the line's branches onto one worktree, `window2-1210`, from the batch's `d674935bb`, and built the program at
keys that moved five times before the final one. Merges, in order (all `mac/` branches, clean but for the unions named):
- 2026-12-10 19:43-19:44: line-world-1210 `1996fef78`, j2g-mem36-1210 `1a537aa80` (bin/j2g's GOMEMLIMIT 36GiB by default, capped by the
  job's declaration less 5 GiB: the user, 2026-12-10, on queue 657), jv-eval-gaps-1210 `916b9a054` (RT.load takes a file's `__init` class
  from a bound loader), jv-deferred-1210 `34abf5df1` (the loader's invokedynamic fixes B1/B2 of review 659 and R1, R2, R5, R6),
  jvs13-loader-1210 `64e065516` (the loader's three places to the JVMS; the 900 mutants: 809 VerifyError, 91 ok; exception-table ranges
  VerifyError too, by the coordinator's reading of JVMS 4.10.1.5), java-new4-1210 `3c8cd085d` (t08395, t09162, t09552, t08767),
  js-1210 `cdb4f4fc0` (JS1, crop paths only), attr-recv-1210 `b9da152ad` (the receiver parameter's type annotations in repr/java's
  scope tier; attr-check samples 18,552/0/3).
- `4516993ca` overlay/jdk: `java.lang.Enum$EnumDesc` and SwitchBootstraps' EnumDesc labels (DECISION 641-1 (a)); `643bc76df` RT.load's
  class step recorded as a deviation in doc/classes/CLASSFILE-CROP-SURVEY.md; `070c6380e` (CLAUDE.md names JavaScript's crop paths) and
  `a2d44c4f8` (a `test/gate/caches.edn` row for `.tmp/java-frameworks`), the two blockers of the essential gate found by the merge.
- `5ffd72818` `bin/jrt-convert update` (1,313 s: 4,101 Java files, 4,361 of 4,365 forms equal, 3 changed, `Enum$EnumDesc.ae` added),
  then the three reader-hash writers (`f1c1205c2`, `d7fd05082`, `8df1bf30a`, provenance only).
- Later, after builds: jrt-fj-1210 `d328c20f6` (`53ece20b5`, below), mac/batch-1210 `8160364b6` (`20ca23f1a`), js4-1210 `61a5182fc`
  (`0bc10f720`), b2j-fix-1211 `f8ba8a25f` (`1fd6bcf78`), java-dyn-1211 `a18629898` (`dae8aaf3c`), then at 09:17-10:03 on 12-11
  jvm-apploader-1211 `efedba0f5` and `f143ae130` (the application loader learns the class path; AppClassDefiner), java-print-1211
  `5b0eb7b30` (Java's print cell: batch 1210's ten rows, 764 of 764 broad run), jls-pkg-1211 `8ade13f70`, `809b020ed`, `ab56fa08a`
  (b2j: runtime-visible type annotations, `^:sealed` lift, the class path definer hook) and java-dyn-1211 `08b4e32cf`.

Gate builds, in the order of the keys (each at `J2G_GOMEMLIMIT=36GiB`, 41 GiB declared, javac's tool at 44):
- `8eeaf24d` (queued 20:16, admitted about 21:05): killed 21:50 in the second j2g pass, then withdrawn 22:46 when the ForkJoinPool fix
  joined the line (next entry).
- `2ba4ce63a9ce4561c003` at `53ece20b5`: rc 0 at 01:27, 4,660 s. `bin/j2g-edge verify` found the edge stale (`Enum$EnumDesc` no longer asked
  once the overlay holds it), `26b6f3db1` removed its 16 lines, which moved the key to `daebbff0827fcfc26637` (`bbe456f81` moved the entry
  into javac's edge).
- `daebbff0827fcfc26637`: rc 0 at 03:04, 2,173 s (compiled namespaces reused); edge verify passes, the key final for the line then.
  On it: jvmi check-eval `c82673172` (bytecode 911/911, format 1,342/1,342, frozen 49/50 with arbace.xml n/a, b2j fixtures 28/28),
  `49f367eb1` (the ten `:loader-differs` dropped), check-b2j `b63e388be` (bytecode 96/101, format 175/175, frozen 47/50, two new
  `:deferred` classes), Java's `3af761bd1`.
- javac's interim tool `c9ad94a07551`: built 05:59, 2,763 s; its edge-verify failed (the entry of `bbe456f81` came from a stale tool's
  questions), `174d65d1e` recorded the edge from this tool. javac-vendor verify on the older tool failed on ten `Only in jdk/javac` platform
  files the conversion does not write (ct-sym*, platform-*, generated.sha256): pre-existing since JOP5/JCS50, left to after the milestone.
- `d5faff3b8879` (intermediate, 06:55 merges): failed 07:11 in its first build-go, `*DynSub_ForkJoinTask` does not implement
  `jrt.ForkJoinTask_I` (dyncf emits no dispatch for a hand-written abstract class's abstract methods; java-dyn's measurement had been j2g only);
  `985b55bb4` took ForkJoinTask out of class-supers.
- `7e9b20eee35431611ae8` (intermediate): rc 0 at 09:03, 3,603 s; proofs only, no records (interp 10 of 11 framework and supers tests, essential
  428/428, Rule B 41/41).
- FINAL `c140c6db4e60` at `6844c1a51`: rc 0 at 11:11, 3,846 s (tests 1,160 s); runtime `64b190b18d35`, javac key `db82a284d6df`. javac's tool at
  that key was not built in the window: the records used `c9ad94a07551` with `REPR_JAVA_STALE_OK=1`, named stale in each commit.
- Decisions on the way: no separate essential gate for the batch (one gate on window2's final head); `e662f34ed` runner-test's fixtures in the
  package `rtfx` and a run that never reached the runner's summary fails (7 of 10 before, 10 of 10 after, the control 0 of 10); the batch's score
  fix `8160364b6` (reap's `:pending` is a subset of `:deferred`, which test/crops/score.ae added twice: Java completeness 99.74 to 99.81,
  independence 99.98 to 100; doc/CROPS-SCORE.md "As built: pending within its kind").

## 2026-12-10 to 2026-12-11: two corrections of the night (global OOMs read as the cap; the ForkJoinPool double run)

- 2026-12-10 21:50-22:14: j2g runs were killed at 34-35 GB; the first reading was that J2G_GOMEMLIMIT=36GiB overshoots the 51 GiB cap, and one
  build was restarted at 20GiB. dmesg shows host-wide OOMs (`global_oom`), not cap kills: bin/heavy-lock prints "passed its memory cap" for any
  `oom_kill` in the cgroup's memory.events. The cause was `bin/jvmi`'s re-exec, which set `ARBACE_HEAVY_HELD=1` before `bin/heavy-lock`; its line
  137 then execs a command carrying that mark without the lock, so the aot-b2j route's lift, analysis pre-pass, j2g and go build (and the javad
  route's aot step, `bin/jvmi:684` and `:1058`, pre-existing) ran in `/openrc.sshd`, beside the lock's own 41 and 44 GiB jobs. Fixed in
  `d9a83218d` (heavy-lock sets the mark itself; aot-b2j fails when it is unset after the re-exec), checked live by `/proc/PID/cgroup` on later
  proofs. 36GiB/41 stood. Still open: heavy-lock should read `oom_kill` against `global_oom` before blaming the cap, and "declaration less 5" is
  unmeasured for the compiled pass.
- 2026-12-10 22:45: javad on the batch's build gave output that varied from run to run (p1 FAIL, stray `return;`, inverted ifs). Cause: jrt's
  ForkJoinPool (`go/arbace/jrt/forkjoin.ae`) ran a task twice at once when `submit` was followed at once by `get` (the joiner's tryRun and the
  worker's runForked continuation both exec). The runtime was fixed, not alliin: jrt-fj-1210 `d328c20f6` (TestForkJoinSubmitRunsOnce fails the
  old code, passes the fix; ForkJoin tests 25/25 x5; jrt package 175/11/1 against 174/12/1, the 11 being absent JVM testdata), merged into
  window2 as `53ece20b5` before any gate build kept; the queued 8eeaf24d build was withdrawn for it, the jrt concurrency tests (75 pass, 0 fail
  at `-count=3`) ran on the merged tree.

## 2026-12-10 to 2026-12-12: the JVM .class crop's AOT route: javad on Arbace (JV7) and aot-b2j

- Starting point: jv7-three-1210's series 0001-0006 on alliin's decompiler (jvm/alliin, patches by `bin/javad`), rulings 645-1..3 and 646-1..2
  (a) and 647-1..4 (a) (the user, 2026-12-10). javad built on the batch's runtime (1,339 s, peak 37.7 GB) failed on every input: `StructContext.getSentinel`
  read `StructContext.class` by `getResourceAsStream`, absent in the Go build. Patch 0007 (`066d4216c`, StructContext's sentinel without a class-file
  resource), `bin/javad:153` under pipefail fixed.
- 2026-12-11 03:07: on `2ba4ce63` (the race fixed) p1 passed 3 times and the source repros 27/27, but `check self` failed: 54 of 281 sources differ, 437
  methods "Couldn't be decompiled". 421 were a ClassCastException at `IfPatternMatchProcessor.foldedSource`: the Java local `cast` of
  `instanceof FunctionExprent cast` shadows the Java form `(cast T x)`, repr/java qualifying `cast` through `sh` only for names in
  `*local-names*`, which misses pattern bindings (SPEC 1.1, 9.5). Census over 7,931 files: the shipped runtime has 0 such sites (the positive control
  finds exactly that one). The user's ruling of 2026-12-11: patch 0008 (`9ee63850c`, the local renamed `castExpr`, named a workaround) now,
  repr/java's fix (a) after the milestone. javad on 0001-0008 at `daebbff0`: self 281/281, fixpoint 445/445, repros 27/27; `source run --record
  nine` 9,857/9,857 same code, 48 controls fail as they must (`ba50ae94d`).
- Route stops: the first route-only run had 54 stops; patches 0009-0044 (the user's ruling of 2026-12-11: patches paced, J (a): the second input is
  eval's non-g class file) made all 54 SAME (`627b068ff`, series 0001-0044, the route's judge holding SourceFile). The stand-in nine on that series failed
  its record (20 java.base code-differs, 3 level changes), bisected to 0016, 0018 and 0043, recut (`ee2e8958b`, `61d611b28`).
- javad `b9787afe5c98e6cc` on `c140c6db4e60`: nine re-recorded (`bd816d04f`; only GCTR same to ident and Arguments code to same moved), AOT cell recorded
  `86caa47a0`: 428/428 (1h28m, peak 37.6 GB, javac `c9ad94a07551` stale against `db82a284d6df`, 72+3+1 controls fail).
- 2026-12-11 16:57: `check self` failed on the series (37 cosmetic and 5 real code-differs in the decompiler's own code; fixpoint 91 differ). Patch 0045
  (`c4f09c7a3`, eight faults each with a repro and control, the series recut into the decompiler's normal form: stand-in self 281/281, fixpoint 450 class
  files byte for byte, 178 repros), patch 0046 (`6a1ab52b8`, `IfHelper.pairWrittenContinue`; both original controls were real code-differs: a then ending in
  a loop's continue printed as if/else). On `090f94c1` javad's nine gave 9,855/9,857: Pattern.ref (0046) and JavacParser.term3Rest (0045 suppressing the
  else-if merge), both explicit-continue shapes. Narrowed in `203042166` (no continue where javac's jump lands on the loop's own goto; controls
  SelfElseIfChainInLoop and SelfSwitchBreakInLoop differ before, same after): javad `adaf63f9` (build 1,359 s), self 281/281, fixpoint 450, repros 180 (178+2),
  nine `--record` 9,857/9,857 (1,025 s, 36.6 GB). The AOT cell was not re-recorded: the 428 cases' decompiled sources are byte for byte the recorded run's.
- JV9 (`5a3cd317b`, `0369aa46e`, `e01619943`): the JVM .class row in the scores, its gate fragment spliced (17 of 19 steps; jvmi-aot-b2j after its record
  existed, jvm-source-weekly at the user's rulings of 2026-12-12 below), 17 crops and 68 cells, jvm 100/100/100 on the scratch splice; ARBACE_MEM_GIB 2.5 to 3
  (bin/lib/limit.bash's integer arithmetic). doc: CLAUDE.md's counts at seventeen.
- b2j (the lift of class files to forms) and aot-b2j: fixed `484a8ebd3` (the lift wrote each class flat without `in-ns`: 21 analysis failures as the unnamed
  package and 3 nests split, one file per top-level class now), `e2b98329f` (Rt.go against RT.go: `B2jRt.ae`), `d0b813496`, `3263cf174` (switch padding),
  `29b86a3b2`, the j2g round `760a59116` and `d0a9f560b` (`^{:enum :as-written}`, `:nest-host`, `:class-data`; the runtime's analysis byte-compared old and new, identical
  but `:times`), `0ddf95d05` (Rt/indy), jls-pkg `9e398142b`, `981b63dbb`, jls-final-1211 `edf0c3eb8`. The first whole aot-b2j on `2ba4ce63` (3h19m) gave java 409/428, jls 19/33,
  four new `:deferred` classes. On `c140c6db`: check-b2j jls 32/33 (JB5ForkJoin pending as `:jb5-forkjoin-world`), format 175, bytecode 102, frozen 49/50, java 428; the AOT proof
  clean (java 428/428, jls 33/33, 1h55m, peak 35 GiB), recorded as the new `test/jvm/check-aot-b2j.edn`; 303 controls fail. The five JB5 jls programs had no JDK reference rows and
  were judged by exit status; jls-ref-1211 `7dc00c480` recorded t09936-t09940 (JB5ForkJoin's lazySubmit moved into a pool task, the JDK hangs on the old one), jls-jb5-1211 `9b1690d7a`
  judges by golden file or JDK row only (`5108d92e0`, `e6dd1bce0`: ClassLoader's protected API, reflection resolving member types at the call).

## 2026-12-11: window2's final records and its essential gate (failed at `generated` only; main advanced)

- Records on `c140c6db4e60`: Java interp `a27e14b73` (Rule A 79 rows and Rule B 41 tests, 120 run: 13 now passing, 0 regressions; t05793 into `:exhaustive-loops` by the user's decision
  of 2026-12-11, killed at 604.70 s of CPU; t04543 kept in the class-loading class), jvm eval `0e53b0784` (bytecode 911/911, format 1,342/1,342, java 428/428, frozen 49/50; check-eval byte for byte
  as recorded, three-ways 428 agree, control 2/2), compiled `de55eccc3` (94 tests in 2 shards, 3 now passing, 0 regressions, `:intersection-erasure` removed), the b2j records merged
  (`b977ead37`), `3889d1f6c` reap 64/64, crops-score 16 crops strict, Java completeness 0.9991 to 0.9998.
- The one deferred case at each of Java's eval and AOT levels was t04608 (CheckSecurityProvider) in `:security`: with `ModuleLayer.boot` in the world it ran and found 8 providers where the JDK has 12.
  Its two rulings (the user, 2026-12-11): build java.xml.crypto and jdk.security.jgss into the world, with SunPCSC and SunPKCS11 as the JDK is on a host without the native libraries; and keep
  java-design-1123 (XML in javac's tool world): t04608 judged on the tool at interp, n/a at compiled, the control the shipped program failing 11 against 12.
- 2026-12-11 16:44: the essential gate started on `3889d1f6c`. It FAILED after 297m36s on one step, `generated`; 68 steps passed. The cause, found at 21:43: `arbace/lang/go/CompilerNodes.ae` stale
  (`RT/initClassLoaded` and `RT/initClassOwn`, 897 direct methods, from jv-eval-gaps' RT.load change; `test/c2j/gen_nodes.ae` on `c140c6db` writes them). By the standing policy that a
  consolidation gate never holds main, main was fast-forwarded to `3889d1f6c` and pushed to origin and the mac mirror, next likewise; the fault was fixed in window3 (`34ceb2f73`, next entry).

## 2026-12-11 to 2026-12-12: window3-1211, the providers merged and the gate builds (to `2ccb10d3`)

`window3-1211` from `3889d1f6c` (2026-12-11 20:38). Merges: `b62a0ff64` the jdk-providers-1211 chain at `e8787acd1` (java-fjp2-1211 `7e91e7267`, `5b7752a27`; jls-ref-1211 `7dc00c480`;
jls-jb5-1211 `289469161`, `9b1690d7a`, `5108d92e0`, `e6dd1bce0`; jdk-providers `45d391400`, `b02ff0ce7`, `d5373cdfb`, `e8787acd1`), `bcac78702` jv7-1210 `6a1ab52b8`, `0a48014bc` and `5d9a72f75`
(JV9, `jvmi-aot-b2j` spliced, the oracle's provider reason reclassed; conflicts in test/reap/matrix.edn and test/crops/scores.edn kept window3's side for the later re-record), `2e7a649a9`
(test/java/corpora.edn made again by `bin/gate-subsets java`, `--check` ok).
- jdk-providers-1211: java.security's providers 9, 11 and 12 (SunPCSC, JdkSASL, SunPKCS11) with jdk.security.jgss, java.smartcardio and jdk.crypto.cryptoki in the world (118 forms added by
  `jrt-convert update`, verify byte for byte); the PC/SC and PKCS#11 natives not ported but derived as the JDK's on a host without libpcsclite, a PKCS#11 library or NSS, dlopen's
  failure in musl's words (checked against the JDK on this host); the shipped program lists 11 providers, the tool 12; t04608's control c00005 (a new `:shipped` control kind); NativeProviders
  (jls, JDK reference t10323); JRT-NOTES "The providers since jdk-providers-1211".
- Builds: `0ad158d02006` (start 21:43 or 21:55, see Draft notes) failed in j2g at 22:00, 111 Go names declared twice in package jrt (the providers' namesakes AuthorizationDataEntry, GSSUtil, Config,
  ConfigurationException, ConstructKeys, RSACipherAdaptor), renamed `ComJgss_` and `Pkcs11_` in `1e0917230`; `34ceb2f73` regenerated CompilerNodes.ae (window2's gate fault) and
  `go/arbace/jrt/module_table.ae`. `3a28af7a528e`: rc 0 at 23:16, 4,479 s, aot key `18236187a9a1`; `j2g-edge verify` stale (four provider packages left `:unexported`: com.sun.security.sasl.gsskerb,
  sun.security.pkcs11, sun.security.pkcs11.wrapper, sun.security.smartcardio), javac's tool `d60b135a` built (2,859 s), edges updated in `ec6d2a618`. `7bbf31b2f8ec`: rc 0 at 01:09, 3,572 s, aot
  byte-identical to 3a28's, program 549 KB smaller (the providers' unexported packages no longer rooted); stale again by two entries, pkcs11's `CK_CCM_PARAMS` and `CK_DATE` (asked, absent from
  jdk/edge.edn; they moved from javac's edge): `5329ccd74`. FINAL of the three: `2ccb10d3ec85`, rc 0 at 02:39, differing from 7bbf's only in `j2g_cut.ae`'s member tables of those two classes; edge verify
  passes. javac's tool `b27aed6e8499` (built 03:25) failed edge-verify: `5329ccd74` had recorded javac's edge from the first j2g run of a tool build, which asks no `:exists` of seven classes; the final run
  asks them; `b6dce6786` restored the file byte for byte (javac key `9dfee74ded44`, tool rebuilt, 1,332 s, rc 0 04:14, edge-verify passes).
- Dry run on `2ccb10d3` with tool `9dfee74d` (nothing recorded): read, classes and print 230 tests, 0 regressions; diagnostics 1,194/1,194; interp 3 regressions from the providers: t05304
  (`jdk/provides.txt` stale, no gate step ran `bin/jrt provides --check`), t08196 and t08197 (jgss `GSSContextImpl.acceptSecContext`, gssManager null). Fixed in providers-fix-1212 (next entry).

## 2026-12-12: providers-fix-1212, the gate build `090f94c1`, and window3's re-records

- providers-fix-1212 `ed9f51f55`, `048642aeb`: `jdk/provides.txt` regenerated (+3 lines) and `bin/generated-check` now checks it (inputs: jdk/provides.txt, jdk26u's pin) with a negative control;
  t08196/t08197: jdk.security.jgss's Extender wraps each GSSContext in `ExtendedGSSContextImpl`, whose super constructor copies every field by `getDeclaredFields`; j2g's member tables list public, serial and
  reflection-root fields only, so `GSSContextImpl` declared 0 fields on the build (19 on the JDK). `m/reflection-roots` takes `:all` and lists GSSContextImpl; the sweep of the world's own `getDeclared*` rooted
  `com.sun.management.GcInfo`'s `builder` and `extAttributes` and `VerificationType :all`; DatagramChannelImpl's forEach unreachable on Linux (30-case probe), recorded in JRT-NOTES. New jls test
  ReflectedOwnFields (t10706, JDK reference), failing on `2ccb10d3` (NoSuchFieldException: builder). Gate build `090f94c100c8` rc 0 at 05:28, 4,506 s; t05304, t08196, t08197, t10706 pass at
  interp, `java-check --essential` 428/428, generated-check rc 0, `j2g-edge verify` passes (edge unchanged), j2g-unit 0 failed. Window3 fast-forwarded to it.
- javac's tool `ba82436cd6db` (2,628 s, rc 0 06:16, edge-verify ok). `6a0e8a05d`: java-jls remade (35 programs, 230 classes), the essential pack `1ef0fa3c` (321 members; javac-samples-java 61 to 63 classes).
- Rulings of the user, 2026-12-12 (about 06:35-06:40 UTC): the JVM .class crop's essential chain budget 160 s (`:chain-s-by :jvm 160`); `jvm-source-weekly` over the nine jdk26slim modules
  (`bin/javad source run --jobs 2 nine`): `892f003e4`, `982f45983` (CLAUDE.md), `3b94927d7` (it subsumes `jvm-source`).
- Records on `090f94c1` and `ba82436cd6db`: Java read, interp, classes, print `ef370850f` (233 tests, 0 regressions; t09936-t09940, t10323, t10706 pass all four; t04608 passes at interp, c00005 fails as it must);
  diagnostics 1,194/1,194; essential 428/428 and essential compiled 428/428 with controls failing; jvm eval and b2j `6fb934d9a` (bytecode 911/911, format 1,342/1,342, java 428/428, b2j 28/28, frozen 49/50;
  check-b2j bytecode 102/102, format 175/175, java 428/428, jls 35/35, 310 controls; `:jb5-forkjoin-world` removed); compiled `9ffd1fa7a` (218 tests): three tests in a new class
  `:compiled-world-reflection-caller` (t08196, t08197, t10706) and t10323 in `:compiled-native-providers-order`, all `:deferred`, `:decided :pending`; aot-b2j `04b8da566` (java 428/428, jls 33/35, the same two failing
  jls programs, 38 run controls fail). jv7's `203042166` merged (`23455c114`), key still `090f94c1`.

## 2026-12-12: compiled-caller-1212, the gate build `c5de779d`, Java and JVM .class at 100

- Cause (compiled-caller-1212 `aa37700df`): j2g puts the world's JDK classes in package `arbace/jrt`, and jrt's `reflectCaller` skipped every `arbace/jrt.` frame, so at the compiled level the walk
  from `Field.set` went past GSSContextImpl's copy constructor (and ExtendedGSSContextImpl, Extender, GSSManagerImpl) to the test's `main` and checked the test class's access to private fields; providers-fix's
  `:all` root exposed it. Now a frame is passed only if jrt's own, the reflection API's or the run time's; a world class frame is the caller, not checked, as the interpreted path decided. TestReflectCaller
  (+4), jls `WorldReflectionCaller` (t11089; JDK reference `4ca6fab63`, 5 refused controls); the six compiled tests (t04863 as recorded; t08196, t08197, t10323, t10706 now passing; t11089 new) pass
  (`34f85fafe`, both pending classes removed); the open point recorded in JAVA-CONFORMANCE-SURVEY (world code reflecting on a program's private member, unchecked at both levels).
- `e69e85271`: reap counted t04608 deferred at Java's AOT level because it sat in `:security` (deferred) before `:xmldsig-provider-compiled` (n/a), and the judge takes the first class that lists a test; moved out of `:security`, its n/a at compiled by the
  user's ruling of 2026-12-11. Merges `23455c114` (jv7) and `237b56d91` (compiled-caller-1212 `34f85fafe`), so the fix landed before the one gate rather than in a second.
- Gate build `c5de779db0ea`: 13:03-14:18, 4,944 s (jrt is in gate_key). Operational slip: the first targeted `aot-b2j` (jls 35 and t03208, on `090f94c1` with the fixed jrt), launched at about 13:10 from a shell
  with an inherited `ulimit -S -v 8GiB`, died: j2g ran out of memory at 6.2 GB in both shards. It was requeued without the cap inside heavy-lock's
  cgroup, killed again when the build finished and restarted on `c5de779d`'s executables and aot (the shipping build). Rule: never wrap a heavy-lock job in the 8 GiB cap.
- Correction: the JVM AOT cell counts jls's aot-b2j rows (461 = 428 + 33), not the essential 428 alone, as the user had been told; the cell reaches 100 only with jls whole.
- `4ea03871c` (2026-12-12 15:12): `jvmi aot-b2j` on `c5de779d`: jls 35/35 (ReflectedOwnFields and NativeProviders pass now), java t03208 1/1, 37 negative controls fail; `:compiled-world-reflection-caller`
  removed from test/jvm/divergences-aot.edn; test/java/sources.edn gains the source sets of t09936-t09940, t10323, t10706, t11089 (8, equal to the JDK's); t11089 at read, interp, classes, print pass
  (read, classes, print on tool `ba82436cd6db` with `REPR_JAVA_STALE_OK=1`, as every other row of these records; interp on `c5de779d`); `bin/reap --record` 68/68 cells, 0 problems, Java's and the JVM
  .class cells without deferred or pending; crops-score 17 crops strict, Java and JVM .class at 100 completeness, maturity and independence; records-check 0 problems. The essential gate then ran on
  `4ea03871c` (15:13-16:39 UTC, 86 min; the builds a cache hit at `c5de779d`): 31 steps passed, 32 deferred to the night (no change to
  their crops' paths), 4 skipped, and one FAILED, `java-check-judge`: the eight jls programs that came in through window3's merges
  (t09936-t09940 JB5ForkJoin, JB5Lang, JB5Locks, JB5Reflection, JB5Threads; t10323 NativeProviders; t10706 ReflectedOwnFields; t11089
  WorldReflectionCaller) have no golden file (`test/java/jls/NAME.out`) and no review in `test/java/jls/golden.edn` (JCV2), which the
  judge's `bin/java-check golden` requires of every jls program; no check short of the judge looks for them. By the standing policy that
  a consolidation gate never holds main, main was fast-forwarded to `4ea03871c` and pushed (origin's main; the mac mirror's main and
  next); the golden files and their review are the next commit (their texts the programs' runs, each equal to the JDK's recorded
  stdout digest, test/java/ref-jdk26.edn).

## 2026-12-12: doc/CORE-SURVEY.md and doc/AGENDA.md, at the user's request

Docs only, on window3-1211 (nothing decided in any of them):
- `5eb24c2e9` doc/CORE-SURVEY.md "Futamura's lessons for the core": what F1-F11 measured, why the core gains more, what carries over; input to CRS17 and CRS18 (pointers from both), evidence
  doc/FUTAMURA-SURVEY.md (F3-F7 as built).
- `8365ec79a` "The memory worlds: managed, flat and a third": the dividing question (one world or two), lifetime and capabilities as further axes, what it suggests; input to CRS3 (a pointer from it); CRS3 stays open with (b) recommended.
- `2a8eae093` "Where MLIR stands" in that section: MLIR's dialects on the two axes, facts checked at llvm-project 23.1.5, mliri as CRS3 (a) in miniature, the managed dialect Arbace's own; Mojo marked to verify.
- `27abf93d8` doc/AGENDA.md: the user's long-long-term crop ideas, Swift (desktop UI), Lean 4 (its proofs) and Mojo (heterogeneous AI infrastructure), ideas and not plans.

## 2026-12-12 (evening): the user's rulings on Bun's tests, the JS integration and the open questions

Asked by the coordinator, each answered as recommended:

- **Bun's tests in JavaScript's cells.** test/js/check-bun.edn and check-bun-aot.edn are sources of `[:js :eval]` and `[:js :aot]`
  (js5-1211 `d7d40d535`), as the goal's scope of 2026-12-11 says. Their catch-all pending class held 13,374 rows at eval and 13,342 at
  AOT before tonight's re-record (body-stream.test.ts alone 8,986: Bun.serve over TLS and streamed body sizes), so JavaScript enters at
  about 87.9% and the tag waits for JS11.4: the pending rows triaged into classes (n/a or by design only under a ruling) and the
  gaps filled. The alternative, Bun's tests beside the cells until JS11.4, would have let the tag come earlier with a narrower 100.
- **The JS integration now, with two essential gates:** one tonight on the integration's head (JS below 100; it also covers window3's
  golden files and the root guards), one at the tag's head; JS11.4's changes are under crop paths, out of every key, so the second
  reruns JS's steps and the cheap ones. The alternative, one gate at the end, would surface an integration fault only then.
- **JS8.4's browser probe on this host, once:** the pinned chromium-headless-shell 159.0.8154.58 (js5-1211's
  `tools/js/chromium-apks.sha256`) fetched by SHA-256 into the main checkout's `.tmp` and asked once, headless, for a WebGPU adapter on
  a local page; the Mac's session had refused the run.
- **World code reflecting on a program's private member** (unchecked at interp and compiled since compiled-caller-1212; the JDK checks
  the world class's own access and refuses): recorded as a known divergence (doc/classes/JAVA-CONFORMANCE-SURVEY.md), the JDK's rule
  (verifyMemberAccess with the world's class as the caller) implemented after the milestone with a jls program that exercises it.
- **j2g's refusal of a class absent from the world** (open since 2026-12-01, test/programs/refusals): after the milestone, only the
  method that names it is refused, translated to throw NoClassDefFoundError when called (the JVM's lazy linking), the rest of the
  class translated.
- **The kernel-demo's K2:** KDS20-KDS24 adopted for after the milestone (the 2026-12-08 proposals in the 2026-12-09 entry).
- **doc/CORE-SURVEY.md:** "Ownership is not garbage collection at compile time", input to CRS3 (undecidable in general; rejection,
  regions or run-time counting; the observable moment of freeing; escape analysis, Perceus and Proust's ASAP where the two meet;
  ownership as a fact a front end proves).

Also on 2026-12-12: the six pin libraries of 2026-12-10 took queue 638's root guard (window3 `3e9a63ca3`, the Mac's finding:
test/gate/root-guard-test.bash runs only in the full gate's gate-tests, so the essential gate on `4ea03871c` did not see it); the
guard on bin/lib/repr-c/gcc-pin.bash moves both javac keys (`arbace_javac_key` 5980e824 to 2531ad46; javac-key.bash's set leaves
out repr-{java,go,clojure,haskell,rust} but not repr-c, unlike `gate_key`), at no cost: no tool was built at 5980e824. The
inconsistency is noted for the next review of the keys.

## 2026-12-01 to 2026-12-12: JavaScript, the eighteenth crop (JS0 to JS12, the Mac's line), integrated as window4-1212

JavaScript and TypeScript as a crop, the user's two targets: single-page HTML apps with WebGPU, and Bun apps. The work ran on the
Mac's line (queues 658 and 663). Its design is in doc/js/JS-SURVEY.md, rulings JSS1 to JSS81 (merged into next as js-survey-1201,
`175281126`). Its as-built record is doc/js/SPEC.md's "As built" paragraphs, one per slice, each naming its commit. Its row is
doc/js/ROW.md. The line kept no journal of its own, so this entry records the line's whole course; the evening entry above gives
the rulings of 2026-12-12.

- **Pins** (test/js/corpora.edn):
  - test262 `3cd87557820e`;
  - TypeScript's compiler and conformance cases with their error baselines, `4d4f005c8541`;
  - typescript-go v7.0.2 (`2bd066d87f5b`), whose parser JS2 ports (JSS41 (a));
  - QuickJS 2025-09-13's tests;
  - gpuweb `e868a14cc11c` and webgpu-samples `e040ec1a20db`;
  - three npm packages for the pages (dat.gui 0.7.9, wgpu-matrix 3.4.0, teapot);
  - Bun's tests at `bun-v1.4.5`;
  - Arbace's own cases.

  The browser, the oracle tier's alone: Chromium's headless shell 159.0.8154.58 with SwiftShader's Vulkan, 116 apks at their
  SHA-256 (tools/js/chromium-apks.sha256, JSS34 (a), `6c7a469ed`).
- **JS0 to JS4**, merged into window2-1210:
  - `589234a53`, merging js-1210 `cdb4f4fc0`: JS0, the spec and the pins; JS1, JavaScript's read and print, with mode :full
    printed back byte for byte; JS2, TypeScript's syntax, its types stripped by the reader; JS3, the page build.
  - `0bc10f720`, merging js4-1210 `61a5182fc`: JS4, jsi's core in Go forms (`go/arbace/js/rt`, `go/arbace/jsi`), out of every
    key as `arbace_crop_paths`.
- **JS5, the language** (2026-12-11):
  - generators on one-shot coroutines;
  - Promise, the job queue and async functions, with async iteration;
  - private names;
  - the keyed collections and managed memory (WeakRef, FinalizationRegistry);
  - BigInt over math/big;
  - ArrayBuffer, DataView and the typed arrays;
  - SharedArrayBuffer and Atomics, with test262's agents on goroutines after a concurrency audit;
  - ECMAScript modules with cycles and top-level await;
  - the iterator helpers;
  - explicit resource management.
- **JS6**: RegExp, the Unicode tables, Date and the numbers' conversions. JS6T is Temporal.
- **JS7**, the page world on jsi (`go/arbace/js/page`): window, document, the canvas, URL, fetch over the page's files, the
  timers. Its exit, JS7.8, left every page row passing or classed by id.
- **JS8**, jsi in the page: jsi built for js/wasm (`bin/jsi build --wasm`); the engine switch, which runs a page on the
  browser's engine or on jsi.wasm.
- **JS9, AOT:** js2g, rt's staged definitions generated from one table of cases (JSS30 (c)); test262 at AOT with the same
  verdicts as eval, case for case.
- **JS10, the Bun layer** (2026-12-12, JS10.1 to JS10.16):
  - the host and the driver; bun:test; bun:sqlite;
  - Bun.serve, fetch, the sockets and the WebSocket client on Arbace's own HTTP/1.1 engine;
  - the WHATWG classes; Bun.file and Bun.write over the mounts;
  - the sandbox's defaults: the file system only through declared mounts, the loopback only, no child processes or
    environment but declared ones (JSS19 (a), JSS27 (a));
  - Bun.spawn for Arbace's own Bun only;
  - the fetch body streams and TLS on the loopback;
  - Node's modules on the Bun host: node:net, node:http, node:tls, node:https;
  - Bun's utilities; the streams (JS10.16, `d4a299f26`).
- **JS11, Bun's tests:**
  - JS11.1: Bun's tests selected at eval, JSS71's 537 files (18,683 rows), each judged by bun:test's own verdict;
  - JS11.2: the same selection at AOT;
  - JS11.3: a guestbook (Bun.serve and bun:sqlite) built into one static executable (`bin/jsi program --bun`).
- **JS12, the row:**
  - the REAP row (js-row-1211b, `2191553f7`) and the gate's fragment test/gate/crops/js.edn spliced into test/gate/steps.edn
    (`69a3e54f9`), with :js a new crop at a full share;
  - the crops tier's steps: js-essential, jsi-page-essential, jsi-bun-essential, jsi-bun-aot-essential;
  - the full tier's jsi-check, jsi-aot, jsi-bun-tests, jsi-bun-aot and the rest; weekly, jsi-ucd.
  - Every judge is the input's own: test262's metadata and harness asserts, QuickJS's asserts, bun:test's verdicts,
    TypeScript's error baselines. No engine or tool runs at check time.
- **The browser probe** (2026-12-12, on this host, once, the user's word): the pinned shell, headless, found a WebGPU
  adapter (vendor google, architecture swiftshader, 21 features), and a compute shader read back the expected
  `[3,5,7,81]`.
  - Flags: `--enable-unsafe-webgpu --enable-features=Vulkan --use-vulkan=swiftshader --use-webgpu-adapter=swiftshader
    --use-angle=swiftshader --no-sandbox`, HOME and profile in .tmp, under heavy-lock at 4 GiB.
  - `--dump-dom` with a virtual-time budget does not wait for GPU promises (it dumped the page's "pending"), so the result
    is read from the console log.
  - The apks were fetched into the main checkout's store by main's `apk_pin_fetch` over the line's pin file, because the
    line's own `bin/jsi chromium fetch` refuses in a worktree.
  - Evidence: .tmp/runs/webgpu-probe-1212/.
- **The integration:**
  - window4-1212, from window3's `ce4704a9e`, fast-forwarded to js5-1211 `258d6bc9c`, which had merged window3's head.
  - CLAUDE.md names the row, the steps and the browser's pin: eighteen rows and 72 cells, eighteen crops.
  - reap and crops-score recorded on `258d6bc9c` by the Mac, after JSS80 (a) and JSS81 (a) were applied (`854f99867`):
    - JavaScript: read 113,462 pass; eval 105,544 pass, 3,614 pending (5,821 n/a); AOT 105,404 pass, 3,571 pending
      (5,739 n/a); print 116,773 pass.
    - Completeness 98.4%, maturity 89.0%, independence 100%; 72 of 72 cells, no problem. The other seventeen crops are
      100/100/100.
    - crops-score's n/a rule (D625-2 (a)) asks each n/a class to cite a ruling: :bun-own and :bun-flaky cite JSS72 (c),
      :network JSS75 (a) and (b), :spawns JSS75 (a) and JSS76 (c), :npm JSS77 (a).
    - Bun's AOT record's 265 :aot-capped rows (28 files capped under the agents' load) are retaken by the quieter
      re-record after JS11.4.
  - The essential gate on the integration's head: the next entry.
  - Alternatives: scoring JS apart until it reached 100, so the matrix kept seventeen rows meanwhile; the user chose
    integration now, with a second gate at the tag's head (the evening entry).

## 2026-12-12 (evening): LICENSE.md deduplicated and simplified (the user's request)

The user asked to "dedupe and simplify LICENSE.md" (636 KB, 8,243 lines). The cuts:

- **The coverage part**, which states which license covers what: 341 KB down to about 154 KB. It had grown by accretion,
  with dates, "until/since" narrative, decision ids and queue numbers; the journal and git keep that history. It is now
  grouped by license, each entry giving its paths, its origin (repository and commit, tag or version) and the notes
  compliance needs.
- **The license texts:** 295 KB down to about 252 KB. 134 paragraphs repeated across sections are kept once, in the
  first section that has them; the others point to it (`[Identical text kept once, under "NAME".]`). The repeats were
  MIT, the BSD disclaimer, Apache 2.0, the Unicode License V3, EPL, W3C and Glasgow. Every component's copyright lines,
  every differing wording and the exceptions (the Classpath, LLVM, OCaml and Menhir exceptions) stay. Arbace's EPL 1.0
  is kept in full.
- The result: 409 KB, 5,957 lines after rewrapping at 130 columns. Branch license-1212: `5f5919caf` (by a Sonnet agent)
  and `d9ebcb6eb` (the rewrap), merged into window4-1212.

**The proof** was a checker written apart from the edit (.tmp/w4/lic-check.py). It fails if any of these is missing from
the new file:

- a paragraph of license text (120 characters or more);
- a copyright line of the texts;
- a component's name;
- a URL or commit hash of the old file;
- a backticked path that exists in the tree.

It passed with no allowed drop. Its negative controls, a unique paragraph, URL or path removed, each fail.

**Left:** the short introductions before some license texts keep dated wording, because the checker protects every long
paragraph there. Tightening them needs a refined checker.

**The alternative**, one canonical text with references only, was not taken: it would drop the copyright line each
licence requires to be kept with its text.

## 2026-12-12 (evening and night): the integration's gate passed; JS11.4 in slices; the user's rulings JSS82-JSS86

**The integration's essential gate passed** on window4-1212 at `2e9583def` (18:51-23:17, 265m44s; 55 steps run, 4 skipped, 12 crop
subsets deferred; log `.tmp/runs/gate-essential-window4-2e9583def.log`).
- Most of the time was the C++ runtime's build (`cpp-runtime`, 19:04 to about 21:15), because the fresh worktree had no
  `.tmp/cppi/runtime`. The gate's executables were cached at `gate_key` `c5de779db0ea`.
- Main fast-forwarded to `2e9583def` and was pushed (origin main; mac main and next).
- This window's later commits come after it: LICENSE.md's entries and the core survey's update, below.

**The user's rulings tonight,** each as recommended (doc/js/JS-SURVEY.md §10.2-§10.3 and SPEC's "Ruled", recorded on js5-1211):
- **JSS82 (a): the sandbox is absent outside its mounts.**
  - ENOENT, not EACCES; '/' is a read-only virtual directory of the mount points; a symlink with an absolute target is allowed
    when it resolves inside a mount.
  - Built by the nodefs-url slice (`fa5e67201`). It also closed a host escape: a symlink out of a mount followed by a path not
    yet existing could let a recursive mkdir create directories on the host. hostPath now checks the longest existing prefix.
- **JSS83 (a):** rows needing what the sandbox deliberately lacks are n/a, each listed: /proc, spawning sh or host programs, a
  writable /bun/test, os.userInfo's USER and SHELL.
- **JSS84 (a):** rows whose expectation is Bun's own bug or JSC's internal representation are n/a, listed with the evidence.
- **JSS85 (a):** rows allocating 2 GiB or more, beyond the sandbox's caps, are a budget class.
- **JSS86 (a):** leak rows that build objects by the million and bound RSS are a budget class, listed with the iteration count
  and the measured time per iteration (revisited with the own native back end). Rows reading JSC's heap API are JSS84.
- **The user approved fetching google/brotli v1.1.0 by pin** (MIT; SHA-256 `e720a6ca...13ff`, first fetch, no second source on
  the host to check it against).
- **The core survey's page** was republished as a new artifact on the rhz account, at the user's choice (the old one belongs
  to the other account and stays at 2026-12-08).

**The main session's decisions:**
- **Per-file wall caps (test/js/bun-caps.tsv, with a control), not compiled SQLite.**
  - go/arbace/clib is in gate_key, so compiling SQLite there would have rebuilt both executables at gate #2 and moved pyi's
    _sqlite3.
  - sqlite.test.js and streams.test.js get 240 s; compression, text-encoder, zstd and error-gc-test get 180 s.
  - Making `Bun.gc()` without `true` an async request is a post-milestone item.
- **Brotli and zstd for Bun's host compiled by cf2g into go/arbace/js/bun/** (24.2 MB of forms), so keyless: gate_key stays
  `c5de779db0ea`, checked with ARBACE_HOST_EXE unset.
- **Bun-only behaviour goes behind Machine options the Bun host sets,** so plain jsi, test262 and the selfcheck keep their
  records. The options so far: TLAReentry, NamespaceESModule, DateSpaceForm, FinalizationRegistryStrong, ErrorStack (JSC), the
  Messages table. jsi's selfcheck joined every engine proof (brief addendum 7) after one regression slipped in: other's
  FinalizationRegistry keep-alive, fixed by FinalizationRegistryStrong.

**JS11.4 so far.** Bun's pending rows are taken in slices, the Mac merging them into js5-1211.
- **This host's slices** (branches js114-*-1212 on mac), with their gains at eval against the record:
  - assertutil +100; bunutil (unmeasured; zstd, CSRF, FileSystemRouter, Bun's sys members); buntest +84, +304 in files that load;
  - other +31; encoding +350 (every Encoding Standard decoder, the tables by pin); nodefs-url +178 (JSS82);
  - errstack +25 (Error.stack: frames, captureStackTrace, Bun's printer); resolve +98; loaders +33 (YAML, JSON5, XML);
  - zlib (a zlib 1.3 engine in Go, real brotli and zstd); modules (two rt crashes, Bun's module deviations as options, buffer
    pinning, Date's space form).
- **The Mac's slices:** crypto, sqlite, HTTP, streams, WebAssembly on the Bun host, the driver's command line and reporter,
  WHATWG and console, fetch and serve, the repository preload.
- **The Mac's exploratory run at `5cfdb39f5`** left 2,069 rows pending (805 here, 1,264 the Mac's) before the later merges.
  Sweep-U and sweep-W take the rest of this host's.
- **No slice edits a Mac file, and no slice records Bun's corpus records.** The samples' record is written only by
  `bin/jsi bun --check --record`.

**LICENSE.md** (license-1212, merged here):
- the WHATWG Encoding Standard's data (CC BY 4.0; BSD 3-Clause for portions in source code);
- Node.js's MIT notice for js/bun/node/url.ts (derived from lib/url.js) and fs.ts's streams. The notice is now also kept in
  both files;
- Brotli (MIT), with zstd's coverage extended to its compiled copy. Each license text was taken whole from the pinned
  source, its hash checked, and lic-check passed each time.

**Open for the user** (asked in the morning, the rows kept in one pending class each so that a ruling only changes a class):
- JSS8 (Intl/ECMA-402 parked): it was never ruled; JS-SURVEY §20.5 records "all stay open", 2026-12-10;
- unix sockets in the sandbox (about 34 rows);
- a speed budget class (rows beyond Bun's 5 s test limit though compiled);
- :bun-flaky's reading of JSS72 (c).

## 2026-12-13: JavaScript's last rows (JS11.4), the user's rulings JSS8 and JSS87-JSS100, and the evaluation's preparation

**The user's rulings today,** each as recommended (recorded on js5-1211 in doc/js/SPEC.md's "Ruled" and JS-SURVEY §10.2-§10.3):
- **Morning:** JSS8 (a) Intl/ECMA-402 parked, n/a; JSS87 (a) unix sockets allowed inside the read-write mounts (work); JSS88 (a)
  rows beyond Bun's time limits though correct are a budget class (:speed, each with its measured seconds); JSS89 (a)
  load-dependent rows a budget class; JSS90 (a) `Bun.gc(true)` calls `debug.FreeOSMemory` after a full collection (the user's
  word given in the Mac's session, where the edit lives); JSS91 (a) :bun-flaky stays n/a under JSS72 (c).
- **JSS92 (a):** abstract-namespace unix sockets live in a namespace private to the sandboxed run (a per-run random prefix,
  inherited by the run's child Bun processes; the host's abstract sockets unreachable, proved by a host probe and its control).
- **JSS93 (a):** Go's TLS client cannot restrict its offered signature algorithms; a one-file std patch
  (`bin/lib/jsi/go-overlay/crypto/tls/handshake_client.go`, TamaGo go1.27.1's file with its notice) exposes them, applied only
  to the Bun driver's own go builds by `go build -overlay`; never overlay/go, gate_key unchanged (`c5de779db0ea`).
- **JSS94 (a):** the sandbox emulates owner mode bits (every file of the mounts owned by the guest, uid/gid 1000; the owner's
  bits applied by the host whatever its uid), so a chmod 000 refuses on every host: verdicts host-independent (this host runs as
  root, the Mac's user does not). Amends JSS83's "mode bits that refuse" n/a.
- **JSS95 (a):** inspect-error's second-load row (Bun's transpiler logs several errors for one mistake and wraps two or more in an
  AggregateError; JSC's `duplicateError` re-throws it) is n/a under JSS84 as Bun transpiler internals; a recovering parser goes
  on the after-tag list. Bun's sources were read for behaviour only (the files listed in the class's evidence), nothing ported.
- **Bun's code in the repository:** the user allowed T2's port of Bun's diff (src/text_diff, printDiff, diff_format) into
  js/bun/test.ts with LICENSE.md's Bun entry (MIT; diff-match-patch's passes Apache 2.0), asked in the Mac's session; any
  further port needs the user's word first.
- **The tags (amending GGS2 (a)):** `arbace-2026-final` on the old repository's last main commit at GG3;
  `arbace-reaps-18-crops-v1` on the fresh repository's proved commit after GG5, in place of `arbace-great-great-v1`.

**JS11.4's last slices** (this host's agents, merged by the Mac into js5-1211 with every Go package read back byte for byte):
- **H** (stack positions, engine): a derived error class's frame at `new`; a TypeScript `throw new` at its closing parenthesis
  (H2 narrowed it to throw operands after slice M found reportError's regression); external source maps through a new
  `UnitCode.SourceMap` hook under StackJSC; BuildMessage for a module that fails to parse.
- **U** (JSS87, JSS92): Bun.serve/listen/connect, fetch and node:net over AF_UNIX inside the read-write mounts; 29 of 39 rows,
  the other 10 the read-only test tree (JSS83).
- **R, T, K, M, S, G2, P, Z:** the resolver's notes and blob: require; bun:test's concurrent groups, colours, Bun's diff and
  the waitForPromise-style await; fetch bodies, TLS sessions, ciphers, HTTP/2 refusals that settle at once; Node's inspect;
  the server's direct streams, sendfile off the loop, node_tls's pipe close, ::1, cpuUsage; the timer list's dead tail (a real
  leak) and rss from /proc/self/statm; the owner mode bits; the stat times' one formula (a real rounding bug), a cancel of an
  unread fetch body, the stack-limit rejection.
- **The preview whole run** at `5bf6e15ed` (917 s, 18,231 rows): 30 pending, 0 unclassed; it found two regressions and four rows
  no slice owned, which slice Z took.

**Found on the way and fixed:** GG2's own test broken since queue 638's root guard (`f8e606cf2`); the essential caches-table
missing the JS line's `.tmp/jsi-ccomp` row (the Mac's); three big Bun files (fetch.test.ts, body-stream, fetch-leak) stopping at
the default 120 s cap, given caps from solo timings.

**The evaluation's preparation (the user's go-ahead):** GG4's trim drafted on the local branch gg4-trim-draft (never pushed):
488 files out (box/, tamago/goos/, the box's scripts and records, 11 documents), CLAUDE.md as a 151-line contract with
doc/LAYOUT.md, the journal's cut entry, the agenda; Arbace's purpose in the user's words (2026-12-13) in the fresh README and
CLAUDE.md. Its open judgment calls are in the evaluation brief.

**Notes at the user's request:** doc/CORE-SURVEY.md's "Values immutable, places explicit" (input to CRS2, CRS3, CRS6; nothing
decided); the core survey's page republished; after the tag, a survey of definition hashes as build keys starting from go-whim's
doc/GRAPH.md (pin `80c49bf5`); Unison noted as a possible crop.

**The evening: the label `:bun-flaky` hid failures (JSS98 (a)).** A baseline of the whole selection at `3f065f6b8` (eval 1,581 s, 24,323
rows, 10 pending; AOT 3,292 s, refused for 182 unclassed rows: traces cut short by load, random ports in row names) was not recorded:
the Mac found that the class took every failing row of a file on Bun's own flaky list, 421 of whose rows failed in two runs out of
two. The user's rulings, each as recommended:
- **JSS96 (a):** rows where Bun's `expect(asyncFn).toThrow()` spins the event loop inside the matcher are n/a (JSS84).
- **JSS97 (a):** a memory budget class for AOT alone, measured (`:aot-resident`).
- **JSS98 (a):** `:bun-flaky` holds only rows that really vary; every other row fixed or classed by its own reason before the tag.
- **JSS99 (a):** the guest's own `/proc/self/fd`, and `/dev/full`; nothing of the host's.
- **JSS100 (a):** crypto/x509 loads the certificates with iPAddress names Go refuses, through JSS93's overlay
  (`bin/lib/jsi/go-overlay/crypto/x509/parser.go`), the Bun driver's own build alone.

Slices QA (FileSink, Bun.write, SIGPIPE), QC (server names as Bun matches them), QD (request framing, Content-Encoding, a body read whole
in one buffer), DESC (a describe that throws is a failing row), BLOB (a Blob's stream keeps its bytes) here; QB, QE and the streams
(streams.test.js 708 of 730) on the Mac. The class stands empty at `41fe38e11`.

**Security defects found and fixed on the way:** requests with conflicting framing accepted (QD); two wrong certificates accepted through
Go's host name check (QC); a name constraint passed by a mapped IP address (the Mac found it in QC's work, QC fixed it; on
IPv4-only exclusions stricter than BoringSSL); two fetch bodies sharing one C library's memory (the Mac); SQLite's ATTACH and
VACUUM INTO writing outside the sandbox (the Mac, `e7dd29fec`).

## 2026-12-14: A runaway on main's host, the files that never loaded, and JSS101-JSS103

**The runaway.** At 23:06 UTC on the 13th a samples run on main's host took `d57f475ee`, where `bun --hot` had begun to work while the
sample bun-spawn/refusals still started itself with it: processes without end filled the host and ended the main session at about
23:20; the user killed them by hand in the morning. Fixed in `7cf6907fb` (the sample) and `b19268d8c` (children start children eight
deep at most, then EAGAIN). Since then every check by hand runs in a cgroup of its own with a memory and a process limit.

**The user's rulings,** each as recommended: **JSS101 (a)** an open bun:sqlite database's files are in the guest's `/proc/self/fd`;
**JSS102 (a)** fetch-gzip's 1 GiB row is a budget class at jsi's 2^28 ArrayBuffer bound (`:array-bound`); **JSS103 (a)** zstd's row that
reads `/proc/cpuinfo` is the sandbox's, by design.

**Files that never loaded.** 30 of the selection's 537 files (18 with a parked name, 11 with an npm import, one of Intl) gave one n/a row
each and hid over a thousand tests: a missing imported name had parked the whole file. The final record was held again. A parked name
now loads and refuses when used (`92872a3a8`), and the judge prints the files that never load or end early. From here:
- **CR** (`b8d224282`): Web Crypto, 54 of 55 rows that a crash had hidden (97 of 98); RSA-PSS's saltLength 0 accepted any salt, at sign and
  verify, since Go reads 0 as "automatic": now an empty salt (RFC 8017), signed over math/big, blinded and checked but not constant-time.
- **STREAM** (`7cf9d1a4a`): node-stream.test.js 116 of 117, from not loading; process.stdin, stdout and stderr Node streams made on first
  use (`0fa064421`, a commit that can be dropped); node:stream/iter partial, behind its flag; it found that a loop of setImmediates kept
  every timer from firing, fixed by the Mac.
- **UTIL** (`5670a0621`): util.test.js 51 of 52, from 28; the last row spawns the host's `node` (JSS83) and keeps about 80 generated rows
  from existing; libuv's error table in js/bun/node/util.ts, with LICENSE.md's entry (`ad87f8aef`).
- **STALL** (`51e36056c`): the two serve-static stress files whole in about 290 s each (5 rows in 1,800 s before), toEqual over buffers by
  bytes; request-clone-leak.test.ts whole in 6,926 s (12 million Requests), kept in JSS86 (a)'s class; a dependent AbortSignal no longer
  kept by its source; the driver turns transparent huge pages off for itself.

**The second round,** from `a65cbe85f`:
- **FILES** (`68aeddfd7`, then /dev/zero): createStatsForIno, memfd_create and the Windows hooks of bun:internal-for-testing; a whole read
  stops at the allocation limit with ENOMEM, checked before each step.
- **INSPECT** (`b2eadbdfe`): Bun.inspect and console as Bun's formatter prints them; import.meta's live accessors (`rt.MetaGetter`, the one
  engine change, with its selfcheck); a Blob's type as Bun spells it, in the Bun host alone (three `:bun-bug` rows pass for it). The two
  inspect files still give one load row in the record (strip-ansi's source and JSX are out of scope); over scratch copies 18 of 18 and 95 of
  103 pass, eval and AOT alike.

- **FILES** again (`3976328c6`): JSS104 (a)'s /dev/zero, and a child's stdin from a device, which had come out silently empty.
- **NPM** (`3b075881c`): what files with an npm import would have tested, run over stand-ins written from the packages' behaviour (never
  committed): Bun.stringWidth and stripANSI by Unicode's width tables (`tools/js/eaw-tables.py`), Glob.scan with a lazily built automaton
  (2.5 s to 0.3 s over 8,900 entries), node:http's Agent as proxy agents subclass it.

- **CHUNKS** (`9384cfa33`): a Content-Length is 1 to 18 ASCII digits on every side (fetch's and node:http's clients had taken lists and
  Unicode blanks, node:http's server had rounded long ones); chunk extensions and trailers bounded; a socket's write returns what the
  kernel took and "drain" follows; fetch pauses at 256 KiB unread; fs promises settle at a later turn (a loop of `await stat()` had
  starved timers and sockets). fetch-backpressure.test.ts, which had never finished, runs in 38 s.

The merges of this round and the one check of the merged head moved to main's host (branch `js5-round2-1214`), since the Mac was the only
serial step left; the Mac kept the regression of its `ee2abc81b`.

**Origins.** A read-only review of the whole Bun layer against Bun's tree and Node's lib (a script over 5,239 of our functions and 66,322
of theirs, the close pairs read) found more that follows Node's code than LICENSE.md said, and seven places that follow Bun's own,
written without the user's word that the rule asks for. **JSS105 (a)** (the user): they stay, named in each file's header and in
LICENSE.md: `errprint.ae` and `bun.ae`'s githubAnnotation (VirtualMachine.rs), `load.ae`'s resolveMsg (ResolveMessage.rs), `node.ae`'s
layerESM (ModuleLoader.cpp), `sqlite/wrapper.ae`'s Database (sqlite.ts; its transactions better-sqlite3's), `tls.ts`'s sniName and host name
guard, `ccomp.ae`'s nextIsFrame (NativeZstd.rs). Public main's LICENSE.md was corrected at once for what main held (`3392c5744`, the same
script run over main's files: streams, events, util and parts of others, the Database, wrap-ansi's wrapping, CityHash). The alternative, to
rewrite the seven from the tests, would have cost a day or more. **JSS104 (a)**: a simulated /dev/zero beside /dev/full. Bun.inspect's
printing of React elements, whose draft followed print_jsx, stays out until after the tag.

The user again: no redundant tests. The four slices are merged first and checked once on the merged head; the whole selection runs only in
the final record.

- **The merge and the one check** (the user, three times today: no redundant tests; and: run things side by side). Round 2's four slices and
  the Mac's `bd9582e46` (the one clock, bun:test's limits as Bun counts them, the collection shared by a loop turn, two fast paths in rt)
  are merged here at `d093a9b8a`: the nine Go files both sides had changed as Go text (each side printed in the full layout, `git merge-file`
  over `a65cbe85f`'s print, read back by `bin/repr-go read --full`). Two fixes of fetch-leak's signal row met: CHUNKS's kept, through the
  Mac's `N.weakTarget`. Then one check of the merged head: selfcheck 11,698 of 11,698 with 506 controls; test262's eleven directories that the
  fast paths and import.meta touch, 14,663 runs, all pass; the samples 390 of 390 with 674 controls (four of NPM's had stopped failing after
  its last edits: their replacements point at the right lines again, and own/bun-ansi-width states CAN inside a control string and a C1 ST
  beside another escape).
- **The final record and gate #2 side by side:** the record (`.tmp/js114/final-record.sh`, 28 cores) on `df57164a1`, the essential gate on the
  other 36 at `6c60ce013`; a gate's passes are kept by content, so only the steps that read the new records run again at the tag's head.
  AOT stays after eval: its trace check reads eval's record.
- **fetch-backpressure's "download-proxy memory window"** (the bound: 225 MB of resident memory): measured alone, three runs each on one
  processor. Interpreted: 128 to 133 MB at rest, 221 to 235 at the peak. Compiled: 204 to 213 at rest, 315 to 316 at the peak: the program's file of
  276 MB adds about 80 MB of resident pages. The growth, what the test guards, is 93 to 111 MB either way. Go's live heap is 89 to 94 MB (the
  layer's lowered forms) and its goal twice that; with GOGC=50 the peaks are 155 and 246 MB for about a third more time. Alternatives: a lower
  GC goal for every program (slower everywhere, and not enough when compiled); a smaller resting heap (after the tag).

- **What the record found** (its rows read one by one, the late ones each run alone with a wide limit). Eval at `df57164a1`: 83 rows in no class.
  78 gave the right answer late: 21 by themselves (7 to 140 s, one 520 s), 57 only with what the tests beside them compute. Two were defects
  behind a plausible class, and were fixed rather than classed:
  - serve.test.ts's "should allow use of custom timeout": the idle clock left out every turn of the loop over 100 ms, so beside busy tests a
    connection was never idle. The row passes in its whole file with stalls counted (`--fault idle-counts-stalls`), no other row moving. Now a
    stall counts for one sweep of 4 s at most, as Bun's usockets do (`179d91059`; own/bun-serve-busy-loop restated, a control on each side).
  - import-meta.test.js's "a collected module does not leak its url" fails on Bun.plugin (parked), and hid that rt kept every module in a
    table it never cleared: 200 dropped modules grew by 102.9 MiB, now by 3.2 (`2e2eef62f`: the compiled unit holds its module's record).
  AOT at the same commit: 28,207 of 28,219 rows have eval's verdict; fs.test.ts ran out of memory before its last 182 rows. Each Dirent kept a
  string of its own for its kind, a quarter of an entry (`0b67be914`).
  The 73 files these three touch were run again at eval, with three more at AOT, and put in the place of the record's: the record is of two
  engines, `df57164a1`'s for the other files. A second whole run was the alternative (75 minutes); the clean run at the fresh repository's
  commit runs the whole selection on the final engine anyway.
- **Gate #2** (the essential gate at `6c60ce013`, 87m35s): every step passed but `reap`, whose records were the old ones, and
  `pyi-runtime-tables`. There musl's tarball was missing and its fetch asked for an empty address: the sed of `bin/pyi` and `bin/lib/ci/musl`
  expected `:url` at the line's start, where the manifest has `{:url`. The main checkout's `.tmp/c1` had hidden it since November, until an agent
  of this session ran `bin/jsi bun check --work .tmp/c1` in the main checkout (2026-12-13 11:27: `cd X && A & B` runs B where the shell stands),
  which cleared the C crop's fetched tarballs. A fresh clone would have met the same. Fixed (`c8c5b7a79`), the tarballs restored and checked
  against their pins; the jsi checks now refuse to clear a directory that is not a check's own (`bin/lib/jsi/workdir.bash`).

- **The afternoon's reruns, and one more defect.** The record compiled, judged against eval's, left six rows. One (serve-direct-readable-stream's
  "async generator body: client abort between yields", one failure in some 79 runs) looked like load and was not: 64 runs of it, eight to a
  core, all passed. Between two rounds of immediates the loop slept 20 microseconds so that Go's poller runs; on one processor that could be over before
  the scheduler reached the poller, all 64 pauses passed without a look, and a socket's bytes waited for the runtime's own look 10 ms later:
  of 400 round trips beside a setImmediate loop, 3 to 5 took 39 to 1,505 turns, now none. `65056e6ae`: half a millisecond (the
  poller's grain is one either way), then a look every 4 ms of the program's. The 47 files that use immediates and I/O were run again (5,245
  rows: late rows only, no right answer lost), and the three compiled ones concerned. The Mac's own/bun-immediates-net fails on the old loop 8
  runs of 8.
- **Rows at their own limit** are classes that accept a pass and one wording of failure alone (`either?`, the Mac's `500acba53`, `d77e5b064`):
  `:speed-edge` (the end by the limit; seven rows), `:speed-start` (a child given 500 ms, ours 410 to 494), `:speed-handshakes` (two TLS aborts
  within 50 ms, ours to 62). Where a real defect would fail with the same words, a sample with a wide limit holds it (own/bun-immediates-net,
  own/bun-tls-timeout). `:unstable`, which accepts any failure, was refused for them.
- **The last three rulings** (the user, about 15:40 UTC, each as recommended): **JSS106 (a)** fetch-backpressure's memory window (225 MB and 30 s;
  here 225 to 234 MB interpreted, 320 to 408 compiled) is in JSS97 (a)'s memory budget at both levels, for those two limits alone. **JSS107 (a)**
  the three tests at very short limits of their own count with the slow tests. **JSS108 (a)** the test that waits for Bun's private native source
  to call a method it plants is n/a; declined: an object of our own built for that one test.
- **The label `:parked` read once more** (crops-score's rule: no listed row without its evidence). 94 rows were in it by name, 55 without a
  written reason. Read against the pinned tests, 49 do need a parked API (a Worker, HTTP/3, S3, node:vm's timeout, HTMLRewriter, Bun.plugin,
  the bundler, ...), and each now says which, in a class of its own (`:parked-listed`, 87 rows, 88 with the macro's). Six of build-error.test.ts do not: one passes,
  five had been excused as "BuildMessage / Bun.build" though BuildMessage exists here. One is Bun's macros, parked by the
  user on the same day (**JSS109 (a)**). The other four are fixed
  by the Mac (`d011e7448`): an import statement beside `module.exports` is refused in the parser's words with its notes; an escaped identifier
  is named whole; a name declared twice is reported each time, the loader asking for the list by a second parse only after such a failure
  (JSS95's recovering parser not needed). Checking that refusal against Bun's source showed an older gap no selected test covers:
  `if (require.main === module)` in a file with imports, which Bun takes for import.meta.main (its own test, test/cli/run/run-importmetamain.ts,
  is outside the selection). Fixed at both levels (`a1d96959d`). The 13 files either change can touch were run again at both levels: those four
  rows from fail to pass, nothing else of 368 moved.
- **The gate's own tests** (`bin/gate-tests`, a step of `--full` alone) had last passed on 2026-11-18: run once today, 11 of 59 fail. Eight were stale tests of things changed
  since (the libraries' refusal of a missing root, the platform's pin, JavaScript as a gated crop, six steps' older memory peaks, ...), and
  three showed faults in the tables: bytecode-check needed javac's tool without waiting for it; five control subjects of Go's and Java's
  rotated checks were not always run, so their controls were skipped on most nights; the step read 12 files it did not declare, which the
  clean run's audit would have refused. The timing of three of the tests themselves was mended on the way (heavy-lock's fixed sleeps, cover's early signal, ...):
  jobs wait on conditions, and the broken variants of the lock still fail. An agent's 12 commits (`gate-tests-1214`, `46a3e2f58`), reviewed
  and merged; the gate key unmoved. On the merged head
  (`d9ab5744c`) 58 of the 59 pass; the last, gate-tests-test, which runs the others again under strace, passed alone at `46a3e2f58`, between which
  and the merged head only JavaScript's files, records and documents differ.

**The final record and gate #2:** both hold at `38733c65b` (window4-1212).
- **The record** (`test/js/check-bun.edn`, `check-bun-aot.edn`): 28,401 rows a level. Interpreted: 21,447 tests and 522 load rows pass, 334 skip
  and 472 todo (Bun's own), 5,611 fail, every one in a class with its ruling, none open; 201 of them over a budget, 6,258 rows n/a in the
  whole cell. Compiled: 21,449 tests pass and every row has the interpreter's verdict; no file fell back to the machine. Controls 11 of 11 and
  14 of 14. The samples 396 of 396 with 686 controls. `bin/reap`: 72 of 72 cells, 0 problems (JavaScript: read 113,462, eval 114,556, AOT
  114,558, print 119,117; the class files: 135,034, 2,758, 463, 88,528). `bin/crops-score --judge --strict`: 18 crops at 100/100/100.
- **The gate** (the last steps of the second of the two the user approved, at `38733c65b`): passed in 29m24s. 31 steps run, 13 with a pass at
  their key, 26 other crops' subsets deferred by the crops tier's rule (nothing of theirs changed); the clean run at the fresh repository's
  commit runs everything.

## 2026-12-14 (evening): two corrections to the final record's figures

Found while checking the evaluation brief against the records; no record, class or verdict changes.
- The interpreted counts of the entry above add up to 28,386 of the 28,401 rows: the other 15 are the (load) rows of the files that never
  load (10 want an npm package, 3 node:quic, 1 Intl, 1 is JSX), each in its class. So 5,611 tests
  and 15 loads fail interpreted, 5,609 and 15 compiled.
- "Every row has the interpreter's verdict" is the judge's rule, which lets a budget class differ. Read row by row
  (`test/js/check-bun.edn` against `check-bun-aot.edn`), 18 rows differ: 10 pass only compiled, 8 only interpreted. 16 are Bun's time limit
  with the tests beside them (`:speed-group`); one is the limit itself (serve.test.ts, "should be able to stop in the middle of a file
  response": 5.4 to 5.8 s interpreted and 5.7 to 6.2 s compiled of 5, `:speed-edge`, not a hang); one is the 225 MB bound
  (`:resident-edge`, JSS107 (a)).

## 2026-12-14 (evening): the user's evaluation, and GG3 started in a shorter form

- **The evaluation.** The user read the evaluation brief ("everything seems to be fine"), asked twice for the steps ahead, the second time
  without redundant or unnecessary tests, and then approved: GG3 in the shorter form, and the push of main and of the tag
  `arbace-2026-final` to GitHub. The rename to `arbace-2026` is the user's own step.
- **The shorter proof** is doc/GREAT-GREAT-SURVEY.md §7.2. Alternatives: §7.1 as written (5 to 8 hours of builds for checks that all read
  the old history through `frozen_clojure`), and an essential gate before the clean run, which repeats it.
- **A fault in the plan, found on the way:** the clean run would have refused to start, its rotation's record being incomplete in 173
  parts, and the 2 to 3 nights of the brief were too few (38 hours measured, 229 of 599 steps and parts without a measure). Both were
  told to the user; the choice between the subsets alone and whole parts waits for GG5.
- **doc/go/J2G-CACHE-SURVEY.md** lands from `j2g-cache-1210` (`mac`, queue 657; the user's rulings of 2026-12-10 in its §7.1), byte for byte,
  so that the fresh repository has it: doc/go/J2G-SPEC.md cites it. The survey is write-ahead: nothing of it but the memory limit is built.
- **The rotation's ancestors** (`test/gate/ancestors-arbace-2026.txt`) written again at the freeze, as GGS12 (a) says: the same 15 commits.
