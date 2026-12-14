# Agenda

Where the work stands, as of 2026-12-14, 18:45 UTC. This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md) and in the journals at the tags (list at the end). The agenda before this rewrite (as of 2026-12-12,
17:00) is at commit `82f98f782`: `git show 82f98f782:doc/AGENDA.md`.

## The goal: `arbace-reaps-18-crops-v1`, the great-great milestone with the class-file and JavaScript crops at 100%

The user's /goal (2026-12-11): the great-great milestone (doc/GREAT-GREAT-SURVEY.md, GGS1-GGS24 (a)) with the JVM class-file crop and
the JavaScript crop at 100%, every other crop staying at 100. The user read the evaluation on 2026-12-14 ("everything seems to be fine")
and started GG3 in its shorter form (below). Every push, tag, upload or release on GitHub is asked first. GG1 and GG2 are built and on main.

- **This is the last commit of this repository's main**, tagged `arbace-2026-final` (GG3). JS11.4 finished (Bun's own tests, doc/js/JS-SURVEY.md §20), its whole selection recorded at
  `38733c65b` (28,401 rows a level, none open; AOT as eval but for 18 rows at a time or memory limit, all in their classes), `bin/reap` 72 of 72 cells checked, `bin/crops-score`
  18 crops at 100/100/100. The essential gate's last steps (the second of the two gates the user approved) passed at that commit.
- **The tags** (the user, 2026-12-13): `arbace-2026-final` on this repository's last main commit, at GG3; `arbace-reaps-18-crops-v1` on
  the fresh repository's proved commit, after GG5's clean run cloned from GitHub, in place of `arbace-great-great-v1`.
- **The 100% hides nothing** (the user, several times): every row that does not pass is in a class with its evidence and a ruling;
  the rows that are correct but slower than Bun's limit are counted apart with their seconds (JSS88); the files that never load, or end
  early, are printed by the judge.

## Next, in rough order

1. **GG3's end, GG4, GG5, GG6**, with the shorter proof (the user, 2026-12-14: no redundant tests; doc/GREAT-GREAT-SURVEY.md §7.2): the
   user's rename to arbace-2026; the fresh repository, cut and trimmed (a draft on the local branch `gg4-trim-draft`); the clean run
   cloned from GitHub, the one whole run, then the tag. To decide at GG5: the clean run refuses an incomplete rotation (173 parts, no
   nightly since about 2026-11-20), so `GATE_CLEAN_ROTATION=0` (the parts' subsets alone, said in the record; the host's recommendation)
   or `GATE_CLEAN_WHOLE=1`.
2. **The core** (doc/CORE-SURVEY.md): one representation expressive enough for every crop within bounded time and space (the user's
   challenge, 2026-12-13); CRS1 (c) and CRS2 (b) decided, CRS3-CRS24 open. Its first input measured elsewhere is go-whim's graph (its
   last section). The survey on definition hashes as build keys (the user, 2026-12-13) starts there.
3. **The own native-ISA back end**, the long-term goal after the milestone (2026-12-11).
4. **The kernel-demo's K2** (c2r; KDS20-KDS24 adopted 2026-12-12); RF14a phase 3 (Rust's front compiled).
5. **The nine modules** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md) in spare capacity.

## Left by JS11.4 for after the tag

- **Engine:** an ArrayBuffer past 2^28 bytes (JSS102); a parser that recovers from several errors (JSS95); a waitForPromise loop inside a
  matcher (JSS96); regular expression literals recompiled in loops; `new URL`'s cost; the start-up's (about 0.57 s of CPU); the layer's
  frames in Error.stack.
- **Bun's layer:** React elements in Bun.inspect (the user: after the tag, then port or rewrite); proxyInternals' hooks; a snapshot's counter
  across tests of one name; /dev/null and /dev/full as character devices; path resolution by openat; a process limit per run; RSA-PSS
  signing with an empty salt in constant time.
- **Speed:** the 175 rows past Bun's limit (125 only with what runs beside them, on one thread); a directory listing withFileTypes in time
  and memory; the start-up's 410 to 494 ms of a child (JSS107).
- **Memory:** the resting heap (Go's live heap of 89 to 94 MB is the layer's lowered forms), the compiled program's own pages (JSS106).
- **Checks:** jsi-bun-essential declares 0.5 GiB and takes 4.3 when it builds the driver (GTS215 caps an essential check at 3: build it in
  a step of its own), and other declarations are below their recorded peaks (`bin/gate --mem-check`: java-check 5.0 against 3, suite-go
  21.9 against 19, oi-, python-read- and rust-read-essential 4 to 4.7 against 3, ...): lanes-test fails on them once a new clean record
  holds those peaks; `test/gate/crops/jvm.edn`'s bytecode-check fragment lacks its `:start-after` (harmless: the builds run first); no
  `:crop-pins` line for the class-file and wasm crops; rotation-controls-test covers C, Go and Java alone; the guard on `--work` for the other crops' checks; the AOT classes that match nothing now (`:aot-unregistered`,
  `:aot-godebug`, `:aot-memory`, `:aot-fixture`).
- **Origins:** a deeper comparison of the files only the script looked at (`.tmp/origins-1214/REPORT.md`, 2026-12-14).
- pyi's race check over its C libraries.

## Rulings of 2026-12-12 to 12-14 (the user; the text in doc/js/JS-SURVEY.md)

- **JSS8** (Intl and ECMA-402 parked), **JSS80-JSS86** (12-12: Bun's tests in the cells, the sandbox, rows that state Bun's own bug,
  the million-iteration and memory rows), **JSS87-JSS100** (12-13), **JSS101-JSS103** (12-14, morning), **JSS104 (a)** (a simulated
  /dev/zero) and **JSS105 (a)** (seven places that follow Bun's own code stay, credited; any further port asks first).
- **JSS106 (a)** (fetch-backpressure's memory window in the memory budget at both levels), **JSS107 (a)** (three tests at very short limits
  of their own count with the slow tests), **JSS108 (a)** (a test of Bun's private stream object n/a), **JSS109 (a)** (Bun's macros parked with
  the bundler): 12-14, afternoon.
- **No redundant tests** (12-14, three times): slices merge first, then one check of the merged head; what a later planned run covers has no
  run of its own.
- Public main's LICENSE.md was corrected at once (`3392c5744`).

## The Ghidra demo (as of 2026-12-06; re-judged after the tag)

The demo's repo `/root/ghidra-demo` (github.com/arbace/ghidra-demo, EPL 1.0), Ghidra 12.2 pinned and never edited. G1 judged (its
four jobs), G3 judged (88 of 88 exports equal); G2 at 792 of 793 (round 4 to judge testBadXml with jrt's properties format); G4
built at the fifth try, its judged build restarted with F1; G5's decompile built by the host's g++ in the oracle tier, its first Go
build armed on 12-06. Decisions taken: GH4 (ii), GJ1, GJ2, GX1 (a), GY1 (a), G4's jdom2 patch (a), G5 without DecompilerDependent (a).

## Decisions pending for the user

- **The clean run's extent** in GG5 (above), the five questions of GG4's draft (the evaluation brief), and the branches to archive and
  delete from `mac` (the six of F4 (a), `js114-sweepu-1212`'s held Intl, `js-row-1211`).
- **The parts of the nine modules that make no sense on Arbace**, as they are measured (likely candidates: jlink and jmod making
  HotSpot runtime images, Unsafe's raw memory, the JVM's attach and launcher pieces).

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities** (2026-12-08; the goal widened 2026-12-11): the milestone with the class files and JavaScript, then the core and the
  kernel-demo. The nine modules and java.base's completion fill spare capacity (2026-12-07). The Ghidra demo as capacity
  allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle (2026-11-25). Day merges go to next or to an
  integration branch first.
- **Disk:** at least 40 GB free before a night; clean the disk when needed; never trim Go's cache while a build runs; before
  removing a worktree, grep the run scripts and caches for its absolute paths.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds only main and the frozen branches.
- **The Mac:** the JavaScript crop (`mac/js*`); reviews and small tasks. The host writes the journal, the agenda and tags.
- **Runs by hand** go through a cgroup with a memory and a process limit (since 2026-12-14, after a sample started itself without end).
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them (2026-12-08).
- **The Ghidra demo:** its own repo, Ghidra pinned and never edited; only general machinery goes into Arbace.

## Parked lines

- **The box** (parked 2026-10-26): `go/arbace/crt` uses `syscall.Access` and `Stat_t`, which TamaGo lacks.
- **The macOS UI** and **the iOS app** ([IOS-REPL-SURVEY.md](IOS-REPL-SURVEY.md)): parked 2026-10-26.
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).
- **Long-long-term crop ideas** (the user, 2026-12-12; ideas, not plans: no survey or work before the user says so):
  **Swift** for its role in desktop UI (the parked macOS UI and iOS app); **Lean 4** for its proofs (its reference counting with
  in-place reuse is also one of doc/CORE-SURVEY.md's lifetime examples); **Mojo** for its possible value in heterogeneous AI
  infrastructure (built on MLIR, which is already a crop).

## History (pointers)

- [JOURNAL.md](JOURNAL.md): everything since 2026-12-08, append-only.
- Journals at the tags:
  - [`arbace-reaps-15-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-15-crops-v1/doc/JOURNAL.md): 2026-11-07 to 12-08;
  - [`arbace-reaps-4-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-4-crops-v1/doc/JOURNAL.md): 2026-11-01 to 11-07;
  - [`arbace-reaps-3-crops-v2`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v2/doc/JOURNAL.md): 2026-10-27 to 11-01;
  - [`arbace-reaps-3-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-3-crops-v1/doc/JOURNAL.md): 2026-10-20 to 10-27;
  - [`arbace-interprets-go1.27.1-v1`](https://github.com/arbace/arbace/blob/arbace-interprets-go1.27.1-v1/doc/JOURNAL.md):
    2026-10-15 to 10-20;
  - [`arbace-inside-itself-v1`](https://github.com/arbace/arbace/blob/arbace-inside-itself-v1/doc/JOURNAL.md): 2026-10-11 to 10-15;
  - the frozen branches `arbace-for-golang` and `arbace-for-java-26`, before that.
- Milestones between the tags `arbace-reaps-4-crops-v1` (2026-11-07) and `arbace-reaps-15-crops-v1` (2026-12-08), with no tag of their own: eleven more REAP rows (fifteen
  in all); every crop at 100 completeness (2026-11-30); the JVM-free essential gate (2026-12-01); the seeds `3c48859d` (11-17) and
  `c8aea390` (11-30); every crop at 100/100/100 (2026-12-08).
- Older agenda sections are in git history: `e1b520659` (2026-12-06, the goal's Rust and Ghidra phases, the branches' states) and
  `9d841f72b` (the goal's earlier phases, the gate diet GD1-GD4, the consolidations of 11-15/17 and 11-18/19, the crops' per-survey
  decisions as of 11-10).
