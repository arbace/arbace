# Agenda

Where the work stands, as of 2026-12-06, 14:00 UTC. This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md) (since 2026-11-07) and in the journals at the tags (list at the end). The agenda before this rewrite
(1,067 lines, its sections dated 2026-11-10 to 12-06) is at commit `9d841f72b`: `git show 9d841f72b:doc/AGENDA.md`.

## The goal

"100% for rust independence and ghidra completeness" (the user, 2026-12-03, 10:25 UTC). Every other crop is at 100 on all three
scores (table below). Ghidra completeness means that each of the demo's milestones G1-G5 passes its judge, with every non-pass in a
recorded class.

### Rust's independence: 80

Rust's eval and AOT stages are at 0.5 (`test/crops/scores.edn`), because each of the six samples (intrinsics, unwind, panics,
vectors, threads, std) still takes two inputs from rustc:
- C2, std's instance bodies taken from the pack;
- C6, std's IR, built by Cargo, rustc and clang.

The Mac's queue 600 (`mac/queue:tasks/600-rust-l2-whole-closure.md`, report `reports/600.md`) runs one VM line per sample. The host
takes the parts the Mac offers (600-7). Since the VM's subscription changed, the bridge between the hosts is gone, so replies go into
the task file.

- **L2, slice 29** (`mac/600-rust-l2-whole-closure` d4a790876, recorded 2026-12-06 11:33Z): every crate's L2 is equal: core 1,180,
  alloc 455, std 6,511, memchr 72. The own tree has 10,683 defines.
- **C6, slice 29:** `bin/rsi std-assemble --cases samples` builds 10,289 own defines. Each sample is left with **one rustc row**, the
  same one in every sample: std's `rust_eh_personality_impl`, refused with "scalar const of a non-scalar layout".
  - Globals: 3,475 own, 15 rustc's.
  - 600k (7f3f03fa9) fixes that row. The host reviewed it on 2026-12-06 and agrees.
  - The tree is on the orphan branch `mac/600-c6-trees` (3f88681c8, `c6/s29-own-tree.tar.xz`). The host runs its behaviour check
    (`--std own`, eval then AOT, no `--record`; worktree `c6-s29`).
  - Slice 28's own std passed 6 of 6 at eval and at AOT on the host (2026-12-05, 20:32Z).
  - Next: the `--std own --record` run, on the first tree with 0 rustc rows. Its script for slice 30 is
    `.tmp/runs/rust-c6-record.sh`.
- **C2:** the count is front.tsv's "core's bodies from the pack N", judged per sample.
  - On probes (reports/600.md, slice 29): unwind 66 -> ~11, panics 78 -> ~16, intrinsics 64 -> ~38.
  - vectors, threads and std are being measured on slice 30's premerge (`mac/600-s30-all` a561c4caf). Slice 31's premerge is
    `mac/600-s31-all` f0f01a9cf.
  - The host runs the Mac's C2 record kit (`mac/600-c6-trees` 3144743ce) on amd64, in worktree `c2-s29`.
- **The host's own Rust parts, merged into main a3fa118ab:**
  - rust-host-c6: `bin/rsi std-assemble`, with its claims in `test/rust/runtime/own-claims.tsv`.
  - rust-host-pack: (C), and (C'') by mono reachability.
  - rust-host-1203b: of the 76 UI programs, 69 are built own and 70 pass (journal, "Beside H6"; the agenda of 12-03 said 65
    built own, before that entry).
- **Rust lines not merged:**
  - `rust-host-coro` 9918d6024: H6's coroutines, 17 commits, its worktree dirty.
  - `rust-host-1203c` a499435f1: 2 commits plus uncommitted re-records.
  - `rust-host-1202c` fa287e7aa: carried in the Mac's 600-s27-all.
  - `mac/rust-iface-1205` eaca612d2: const-len-text; goes into the Mac's slice 30.
  - `mac/oracle-packs` 26563054c: the pack rust-front-std e0215686.
- **Rulings that still apply:**
  - 600-14 (C): a sample's closure leaves rustc's upstream-only callees external (2026-12-04).
  - The (C'') upstream-export rule was not adopted; mono-reachable blocks are used instead (2026-12-05).
  - A record vtable global counts against C3 until it is emitted from the native vtable facts (the user, 2026-12-05).
- **The host's review of 2026-12-06** (queue 600): 600e-76's auto traits give two confirmed wrong answers, both left for the VM to
  fix:
  - `&mut T: Send` comes out false;
  - an auto-trait cycle through an impl's where clauses loses its coinduction.

  600k (const pairs) and s30's native-done resolution agree with rustc.

### Ghidra's completeness (the demo repo `/root/arbace-ghidra.git`, Ghidra 12.2 pinned, never edited)

- **G1: judged.**
  - Job 1: the ten samples of `test/programs` that G1 touches pass (2026-12-05).
  - Job 2, ANTLR: 28 of 30 files are equal to the JDK run's, and 2 differ only by the order of identity-hashed sets, class GJ1
    (2026-12-01).
  - Job 3, SleighCompile: 148 of 150 `.sla` files are equal. ARM8_le and ARM8m_le are class GJ2, `Math.log`'s last bit; jrt keeps
    `Math` as `StrictMath` (the user, 2026-12-03).
  - Job 4, SoftwareModeling's JUnit tests: 377 of 377 methods (round 6, 2026-12-05).
- **G3 (Sleigh disassembly): judged, 88 of 88.** Every export's SHA-256 equals the JDK's, and the controls fail as they must
  (repo-g3 g3a 163de26, built on Arbace ee76ba0f0, 2026-12-06).
- **G2 (Ghidra's JUnit tests on the Go build):**
  - Round 1: 737 of 793. Round 2: 787 of 793. Round 3: 792 of 793 at a864ac6e5 (repo-g2 7222e36, G2.md §12.2).
  - The last non-pass, testBadXml, came from jrt's ResourceBundle, which lacked the java.properties format. fea9dc574 fixes it and
    is merged into n2.
  - Round 4 runs on n2 0e0931edf (started 12:48Z).
  - jrt still lacks three sites in G2's world: jrt-lacks-1206, not merged.
- **G4 (the headless analyzer over six of Arbace's static ELFs; the JDK reference: 6 of 6 exports):**
  - First built on 2026-12-06 at the fifth try (n2 a864ac6e5). Its runs stopped twice:
    - on the plan's relative directories (repo-g4 97324a2);
    - on a class that A30's `--prune` had pruned, named only in a data file. Fixed by j2g's `:names-in` (f914ecaf4) and A28's
      manifests read from the tree (73499fc3e); repo-g4 bcf331a.
  - The pre-flight census (repo-g4 0e8a021) found the next stop: `DataFlavor.stringFlavor`, from java.datatransfer, which the
    program left out. F1 (repo-g4 14d0417) adds it as `:jdk-extra`. 27 extension points stay pruned (25 ClassSearcher false
    positives, 2 log4j by reflection; F2 is proposed for those).
  - The judged build restarted with F1 (`.tmp/runs/g4-judged2-1206.sh`, 32 GiB, Arbace at n2's key).
- **G5 (G4 plus the decompiler):**
  - g5a 8f0a05f: decompile built by the host's g++ 15.2.0, in the oracle tier. Its own tests pass: 204 of 204 unit tests and 89 of
    89 datatest files. The JDK reference decompiles every function of G4's six ELFs.
  - The pre-flight is done (repo-g5 g5a 36a23dd): DecompileProcess's process path was proved at the interpreted level, byte for
    byte against the JDK.
  - The first Go build is armed for 19:00 UTC (`.tmp/runs/g5-build1b-1206.sh`). It inherits G4's plan and F1 (g5a be921c4).
- **The demo's decisions already taken:**
  - GH4 (ii), ServiceLoader as a closed-world registry (2026-11-10);
  - GJ1 (2026-12-01) and GJ2 (2026-12-03);
  - GX1 (a), msv's companions from their original sources, pinned (2026-12-03);
  - GY1 (a), G4 is the thirteen modules (2026-12-03);
  - G4's jdom2 as a source patch (a), and log4j-core depending on commons-lang3 (2026-12-05);
  - G5 leaves DecompilerDependent out (a) (2026-12-05).

## The branches

- **main** = origin/main = mac/main = `a3fa118ab` (2026-12-05). It is the consolidation gate's commit, fast-forwarded by the rule
  even though one step failed: j2g-edge, on stale Console answers in `jdk/edge.edn`.
- **next** = `ee76ba0f0`, main plus that fix (`jdk/edge.edn` re-recorded).
- **n2-1205** (mac) = `9d841f72b`, next plus 36 commits, all of the 12-05/06 Ghidra work for Arbace:
  - A30, pruning before j2g's analysis, and A32, java.desktop's headless subset; A32-edt, the event dispatch thread and the Swing
    Timer;
  - j2g's this$N, method references on outside receivers, package-private renaming, outside interfaces in ClassInfo, native-image
    metadata fields, `:names-in` and A28's file-system globs;
  - repr/java's names that read as `nil`;
  - jrt's ResourceBundle properties format;
  - the samples `edt` and `beans` promoted to `test/programs/`, and programs-full's missing parts added;
  - `bin/j2g-unit` at 463 passes and 0 failures, and the vet's SHA3 false refusal cleared.
- **Waiting for the integration after tonight's builds** (n2's key must not move while G4 and G5 build on it):
  - `mac/j2g-paint-1206` 29e8646e5: G4's three analysis failures. It moves gate_key, javac's keys and repr/java's reader hash.
  - `mac/jrt-lacks-1206` 675ccd435: G2's three jrt gaps. It moves the gate, runtime and javac keys, and leaves one stale
    `jdk/edge.edn` answer, TLRAccess.
  - `review-fixes-1206`: in progress, uncommitted, on `mac/review-1206` 745ef1a0f. It answers the review of n2's merges. The
    important finding: a record component named `nil` with an explicit canonical constructor prints `R(int nil_)`, which javac
    refuses.
- Worktrees `g4-export-1206` and `review2-1206` were opened after the handoff's last line (13:59Z). There is no record of them yet.
- **Parked branches:**
  - `mac/asm-rv-1202` eb3c0ee76 and `mac/asm-rv6-1202` fc262ad5f: RISC-V RV0-RV6.
  - `mac/oc-compiled-1122` 63e6cfbd1: left untouched by rule.

## The crops' scores

From `test/crops/scores.edn` and `test/reap/matrix.edn`, both last recorded at 2f5275bdb (2026-11-30). The REAP matrix has 56 of 56
cells checked, with none by design, deferred or pending. Completeness without by design ("meant") equals completeness for every
crop.

| crop | completeness | maturity | independence | REAP passes: read / eval / AOT / print |
|---|---|---|---|---|
| Clojure | 100 | 100 | 100 | 909 / 21,124 / 834 / 1,031 |
| Java | 100 | 100 | 100 | 7,844 / 3,256 / 3,272 / 3,325 |
| Go | 100 | 100 | 100 | 12,295 / 1,818 / 1,697 / 2,593 |
| C | 100 | 100 | 100 | 5,475 / 2,355 / 2,358 / 4,854 |
| C++ | 100 | 100 | 100 | 6,266 / 81 / 81 / 3,890 |
| OCaml | 100 | 100 | 100 | 3,162 / 607 / 607 / 3,082 |
| Scheme | 100 | 100 | 100 | 1,371 / 2,837 / 2,515 / 1,364 |
| Haskell | 100 | 100 | 100 | 2,690 / 952 / 139 / 1,345 |
| Rust | 100 | 100 | **80** (eval 0.5, AOT 0.5) | 33,346 / 6 / 6 / 33,346 |
| LLVM IR | 100 | 100 | 100 | 4,049 / 562 / 562 / 556 |
| Python | 100 | 100 | 100 | 3,736 / 43,882 / 151 / 2,796 |
| x86-64 asm | 100 | 100 | 100 | 25,255 / 138 / 108 / 195,791 |
| arm64 asm | 100 | 100 | 100 | 6,656 / 560 / 3,173 / 12,671 |
| WebAssembly | 100 | 100 | 100 | 8,294 / 63,059 / 63,062 / 2,937 |

The Ghidra demo's results are not counted here: they are the demo repo's.

**The seed** is `c8aea390` (2026-11-30, 8334716aa, the consolidation's re-seed; stage 0 = G1 = G2 = G3). Namespaces changed since
then are evaluated by stage 0 from the checkout.

## Next, in rough order

1. **Tonight's builds.** By day where the user allowed it; else from 19:00 UTC.
   - Ghidra: the G4 judged build with F1, then its runs and judge. G2's round 4, to judge testBadXml with rbprops. G5's first build
     at 19:00Z, then its runs and judge.
   - The pending sample `rbprops`: its night script is kept in the main checkout's `.tmp/keep/worktrees-1206b/`.
   - Rust: the host's C6 slice-29 behaviour run, and its C2 record run on the Mac's kit. Report both in queue 600's task file.
2. **The integration (n3)** after the G4 and G5 builds leave n2's key: n2 + j2g-paint-1206 + jrt-lacks-1206 + review-fixes-1206.
   Then the light checks: `bin/reap`, `bin/crops-score --judge --strict`, `bin/records-check`, `gate.crops check`, `bin/j2g-unit`.
3. **The records owed**, heavy, by night, after n3's gate build (none of them changes forms or translations):
   - `bin/j2g-edge update`. n2's verify already fails on `java/awt/Frame` and `java/awt/Image`, which A32's world no longer asks,
     and jrt-lacks adds TLRAccess.
   - javac's tool at n3's javac key, then `bin/javac-vendor edge`. Javac's world may need JdkConsoleImpl's answer now that
     `jdk/edge.edn` has dropped it (journal 2026-12-05). The night script `.tmp/runs/edge-night-1205.sh` never got past its
     wait, so this is still owed.
   - The four provenance writers. The essential `provenance` step fails on n2 since af856379e, and j2g-paint's repr/java change
     moves the reader hash again. They are `bin/jrt-convert update`, `bin/javac-vendor convert`,
     `bin/clojure-tests --java-fixtures update` and `bin/java-check --forms update`.
   - JO5's proof: jdk26u fully optional, the full tier on the fetched tree (waits for a night since 2026-12-03).
   - After rbprops: the javac tool's ResourceBundle variant, and a gate step for rbprops (the rbprops agent's report).
4. **Then n3 into next, and the consolidation gate.** Essential only, when the user asks for it; main fast-forwards pass or fail.
5. **The goal's remainder.**
   - Rust: C6 to 0 rustc rows, then the `--record` runs; C2 to 0 per sample; then crops-score's eval and AOT stages re-judged.
   - Ghidra: G4 and G5 judged; F2 (log4j's reflective plugins) if the judge needs it.
6. **After the goal and the Ghidra demo** (nothing here is scheduled yet):
   - the DynSub wrapper cost in the shipped build, 74% of its lang object (the user, 2026-12-02: later, at a re-seed window), and
     with it the next re-seed and the seed-hosting question below;
   - RISC-V RV7-RV9;
   - the jdk round trip's java.base failure (patch chunk 11, journal 2026-11-30, wait until after the goal);
   - the pre-existing attr-check and nojavac-check failures on the samples (4 declines against 3 known; TypeAnns'
     `:names/type-tree`).

## Decisions pending for the user

Only the questions still open. Everything the journal records as decided is left out.

- **Seeds as GitHub release assets** (asked 2026-11-29; "decide later", revisit after the goal). Each re-seed in git adds about
  12-40 MB (the repo was 616 MB). It blocks the form of the next re-seed.
- **The order after the goal and the Ghidra demo** (the user, 2026-11-29: "the rest is not decided yet"). Candidates: the box, the
  GUI apps, the parked crops. It blocks nothing until both are done.
- **j2g's refusal of a class absent from the world entirely** (j2g-method-refuse-1201, 2026-12-01). Today a method naming such a
  class still refuses its whole class, as the committed sample `test/programs/refusals` expects. "Left open, a decision for the
  user"; no later entry settles it. It blocks nothing in G4 or G5 so far.
- **The survey questions of the parked crops**, open until each crop is unparked:
  - JavaScript: JSS1-JSS28, first JSS28; the fetches of JSS24 need approval.
  - MLIR: MLS3-MLS17 and MLS19-MLS22.
  - The iOS app: IR1-IR13.
  - The KU series: waits for the user's direction.
- **For the user to note** (from the handoff of 12-06; nothing is blocked):
  - an empty cgroup may be left under the heavy lock's `arbace-lock/` (01:50Z);
  - a G2 request to read with the disk floor lowered to 20 GiB was refused by the auto-mode classifier (07:34Z). It is moot since
    round 3.

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities** (2026-11-29, 12-01, 12-03): the goal first, then the Ghidra demo, picked up as capacity allows. New crops (MLIR,
  RISC-V, JS, `.class`) wait behind both.
- **Gates.**
  - No `bin/gate` without the user's word (2026-11-20, restated through 11-29).
  - At 100% completeness the pre-gate sequence runs without asking: jdk26u recheck, re-seed, cpp-runtime at the final key
    (2026-11-30).
  - The consolidation gate is essential only (2026-11-30).
  - A consolidation gate never holds main: pass or fail, main fast-forwards and the faults are fixed in the next cycle
    (2026-11-25).
  - Day merges go to next, or to an integration branch first (2026-11-04).
- **Day and night** (2026-11-04): heavy runs from 19:00 to 07:00 UTC, development by day. The user lifted this explicitly on
  2026-12-05 at 17:43Z ("this host is seriously underutilized") and on 2026-12-06 at 08:27Z ("start the queue now").
- **Disk:** at least 40 GB free before a night; clean the disk when needed (2026-11-19). Never trim Go's cache while a build runs.
  Before removing a worktree, grep the run scripts and caches (`.roots`, keys, plans) for its absolute paths: the lesson of
  2026-12-05/06.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration (2026-11-26, 11-29; CLAUDE.md).
- **Branches:** work branches go to `mac`; GitHub's origin holds only main and the frozen branches (2026-11-01).
- **The Mac:** queue 600 (Rust); reviews and small tasks. The host writes the journal, the agenda and tags (2026-11-03).
- **The Ghidra demo** (2026-11-10): its own repo, Ghidra pinned and never edited. Only general machinery goes into Arbace, tested by
  Arbace's own fixtures. Program builds keep all 183 proxyable classes and drop DWARF; the shipped build and the seed stay byte
  for byte (2026-12-02).

## Parked lines and future crops

- **The box** (parked 2026-10-26): the amd64 and arm64 milestones are tagged (2026-10-12). It can no longer build the program:
  `go/arbace/crt` uses `syscall.Access` and `Stat_t`, which TamaGo lacks.
- **The macOS UI** (Moshi Go-style, pure-Go GUI) and **the iOS app** ([IOS-REPL-SURVEY.md](IOS-REPL-SURVEY.md)): parked
  2026-10-26, no work since.
- **RISC-V** ([asm/RISCV64-SURVEY.md](asm/RISCV64-SURVEY.md)): RV0-RV6 built 2026-12-02 on `mac/asm-rv-1202`, not merged, parked at
  RV6. RVS1-RVS20 as recommended. RV7-RV9 (rv64i, Go on rv64i, the row) come after the goal and Ghidra.
- **JavaScript** ([js/JS-SURVEY.md](js/JS-SURVEY.md), merged 2026-12-01): survey only. The user's scope is single-page HTML+WebGPU
  apps and Bun apps first. JSS1-JSS28 are open.
- **MLIR** ([mlir/MLIR-SURVEY.md](mlir/MLIR-SURVEY.md)): survey only, parked (MLS1 (a), MLS2 (a), MLS18 (b)).
- **The `.class` crop** ([classes/CLASSFILE-CROP-SURVEY.md](classes/CLASSFILE-CROP-SURVEY.md)): JV0-JV3 built and merged (2026-12-03,
  1c6b97c02), parked after JV3.
  - JV1: 44,143 class files read and printed byte for byte.
  - JV3: JVMS 4.8's checks.
  - JVS1-JVS19 as recommended.
- **The Ghidra demo's repos:** `/root/arbace-ghidra.git` (work clone `.tmp/ghidra/repo`). Each milestone's branch: g1i, g2a, g3a,
  g4a, g5a. The demo is active, not parked.
- **The jdk26u-optional work** (JO1-JO4) is merged, and JO5's proof is owed (above).

## History (pointers)

- [JOURNAL.md](JOURNAL.md): everything since 2026-11-07, append-only.
- Journals at the tags:
  - [`arbace-reaps-4-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-4-crops-v1/doc/JOURNAL.md): 2026-11-01 to 11-07;
  - [`arbace-reaps-3-crops-v2`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v2/doc/JOURNAL.md): 2026-10-27 to 11-01;
  - [`arbace-reaps-3-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v1/doc/JOURNAL.md): 2026-10-20 to 10-27;
  - [`arbace-interprets-go1.27.1-v1`](https://github.com/arbace/arbace/blob/arbace-interprets-go1.27.1-v1/doc/JOURNAL.md):
    2026-10-15 to 10-20;
  - [`arbace-inside-itself-v1`](https://github.com/arbace/arbace/blob/arbace-inside-itself-v1/doc/JOURNAL.md): 2026-10-11 to 10-15;
  - the frozen branches `arbace-for-golang` and `arbace-for-java-26`, before that.
- Older agenda sections are in git history. The last full version is `9d841f72b`, with the goal's earlier phases ("every crop above
  90%", 11-07; "every crop at 100", 11-21), the gate diet GD1-GD4, the consolidations of 11-15/17 and 11-18/19, and the crops'
  per-survey decisions as of 11-10.
- Milestones since the last tag (`arbace-reaps-4-crops-v1`, 2026-11-07), with no tag of their own:
  - ten more REAP rows (fourteen in all);
  - every crop at 100 completeness (2026-11-30);
  - the JVM-free essential gate (2026-12-01);
  - the seeds `3c48859d` (11-17) and `c8aea390` (11-30).
