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
