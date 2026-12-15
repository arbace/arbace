# Agenda

Where the work stands, as of the cut (2026-12-14). This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md), which started over at the cut, and in arbace-2026 (the end of this file).

## Now: GG5, the proof, then the tag `arbace-reaps-18-crops-v1`

The great-great milestone (doc/GREAT-GREAT-SURVEY.md, GGS1-GGS24 (a)), with the class-file and JavaScript crops at 100 and every
other crop staying at 100 (the user's /goal of 2026-12-11). GG1 (the seeds out of git), GG2 (the history by pin), GG3 (the freeze,
arbace-2026's tag `arbace-2026-final`, the readers rehearsed at it) and GG4 (this repository: the root, `3fc09232b8965f5c268b101e36567ce56a37487b`, the tree of
`arbace-2026-final` byte for byte; the trim) are done. Left:

1. **GG5, the proof** (§7, shortened by §7.2: the user, 2026-12-14, no redundant tests): `bin/gate --full --clean --from
   https://github.com/arbace/arbace.git`, the one whole run, its record `test/gate/clean-arbace-reaps-18-crops-v1.edn`; after a fix the
   failed steps alone (`--only`); no essential gate before it. Its steps hold `test/reap/matrix.edn` and `test/crops/scores.edn` to the
   records, which are the final tag's.
   - The user chose the subsets (`GATE_CLEAN_ROTATION=0`, 2026-12-14). **The first run** (`a9dadc1c9`, 2026-12-14) stopped at its
     second build, `javac-tool` (the own platform's empty module); a failed build leaves no record, so the next run is a whole one.
     The fixes (branch `gg5-fix-1214`): the platform, and the audit's gaps found without a run (every build's trace, the toolchains'
     pins, the libraries the crops' scripts source; the journal, 2026-12-15). **Waiting for the user:** the fixes to GitHub's main and
     the second run.
   - The builds alone take about 5.5 hours, cold and one at a time; 38 hours measured for 370 of 599 steps and parts (`bin/gate --full
     --costs`), and most of the full tier's steps have not run as gate steps for three weeks or more, so failures are to be expected.
2. **The tag `arbace-reaps-18-crops-v1`** on the proved commit, in place of GGS2's `arbace-great-great-v1` (the user,
   2026-12-13), only on the user's word, as every GitHub tag, upload or release.
3. **GG6, after the cut**: the branches ported (`git rebase --onto 3fc09232b8965f5c268b101e36567ce56a37487b arbace-2026-final BRANCH`, GGS21 (a)); the old worktrees
   removed (after the grep of the caches and run scripts for their paths); the demos' URLs (kernel-demo, ghidra-demo: an Arbace
   ref pinned there is arbace-2026's); the old local refs deleted; the Mac's clone on the new history (GGS19, GGS20).

## After the milestone, in rough order

1. **The core** (doc/CORE-SURVEY.md): one representation expressive enough for every crop within bounded time and space (the user's
   challenge, 2026-12-13); CRS1 (c) and CRS2 (b) decided, CRS3-CRS24 open. Its first input measured elsewhere is go-whim's graph (its
   last section). The survey on definition hashes as build keys (the user, 2026-12-13) starts there.
   **The plan** (the user's request, 2026-12-15): doc/core/PLAN.md, CR0-CR12, with the decisions in four batches (D1-D4), each before
   the stage that needs it. **CR0, the semantic inventory** (CRS22 (a), the user 2026-12-15), runs now beside GG5's clean run: light,
   no build, on branch `core-1215`, nothing on main before the tag.
2. **The own native-ISA back end**, the long-term goal (the user, 2026-12-11; no Bun or Wasm back end for now).
3. **The kernel-demo's K2** (c2r; doc/KERNEL-DEMO-SURVEY.md, KDS20-KDS24 adopted 2026-12-12); RF14a phase 3 (Rust's front compiled).
4. **The entangled box**: its resolution discussed with the user (CLAUDE.md, "Parked and entangled"; doc/GREAT-GREAT-SURVEY.md §4.3,
   E1-E8: a neutral name for `tamago/goroot/` and `tamago/cmd/` would untangle most of it).
5. **j2g**: its cache (doc/go/J2G-CACHE-SURVEY.md, ruled, not built); its refusal of a class absent from the world
   (doc/DECISION-j2g-absent-class.md, decided 2026-12-12): the method that names it refused alone, the rest of the class translated.
6. **World code reflecting on a program's private member**: the JDK's rule (doc/classes/JAVA-CONFORMANCE-SURVEY.md).
7. **The nine modules on Arbace** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md), in spare capacity.
8. **The Ghidra demo** as capacity allows (its own repo, `/root/ghidra-demo`, Ghidra pinned and never edited).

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

## Decisions pending for the user

- **GG5's second run** (above): the fixes pushed to GitHub's main, and the run started.
- **The branches to archive and delete from `mac`**: the six of F4 (a) (doc/GREAT-GREAT-SURVEY.md §8.1), `js114-sweepu-1212`'s held Intl
  and `js-row-1211`.
- **The parts of the nine modules that make no sense on Arbace**, as they are measured (likely: jlink and jmod making HotSpot
  runtime images, Unsafe's raw memory, the JVM's attach and launcher pieces).

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities**: the milestone, then the core and the kernel-demo. The nine modules and java.base's completion fill spare
  capacity. The Ghidra demo as capacity allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle. Day merges go to next or to an integration
  branch first.
- **No redundant or unnecessary tests** (the user, many times; last 2026-12-14): before a run, ask what it proves that a planned run does
  not.
- **Runs by hand** go through a cgroup with a memory and a process limit (since 2026-12-14, after a sample started itself without end).
- **Disk:** at least 40 GB free before a night; clean the disk when needed; never trim Go's cache while a build runs; before
  removing a worktree, grep the run scripts and caches for its absolute paths.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds main.
- **The Mac:** reviews and small tasks, and its crop lines. The host writes the journal, the agenda and tags.
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them.

## Parked lines

- **The box** (parked 2026-10-26) and **the UI experiments** (the macOS UI, the iOS app): left at the trim, to become projects of
  their own (doc/ARBACE-2026.md); the entangled rest deferred (above).
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).
- **Long-long-term crop ideas** (the user, 2026-12-12; ideas, not plans): Swift, Lean 4, Mojo.

## History (pointers)

- [JOURNAL.md](JOURNAL.md): everything since the cut, append-only.
- arbace-2026 (https://github.com/arbace/arbace-2026), the whole history before the cut; an old commit is read with
  `bin/arbace-2026 show SHA:PATH`, and what the trim left there is listed in [ARBACE-2026.md](ARBACE-2026.md). Its journals:
  - [`arbace-2026-final`](https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/JOURNAL.md): 2026-12-08 to the cut;
  - [`arbace-reaps-15-crops-v1`](https://github.com/arbace/arbace-2026/blob/arbace-reaps-15-crops-v1/doc/JOURNAL.md): 2026-11-07 to 12-08;
  - [`arbace-reaps-4-crops-v1`](https://github.com/arbace/arbace-2026/blob/arbace-reaps-4-crops-v1/doc/JOURNAL.md): 2026-11-01 to 11-07;
  - [`arbace-reaps-3-crops-v2`](https://github.com/arbace/arbace-2026/blob/arbace-reaps-3-crops-v2/doc/JOURNAL.md): 2026-10-27 to 11-01;
  - [`arbace-reaps-3-crops-v1`](https://github.com/arbace/arbace-2026/blob/arbace-reaps-3-crops-v1/doc/JOURNAL.md): 2026-10-20 to 10-27;
  - [`arbace-interprets-go1.27.1-v1`](https://github.com/arbace/arbace-2026/blob/arbace-interprets-go1.27.1-v1/doc/JOURNAL.md):
    2026-10-15 to 10-20;
  - [`arbace-inside-itself-v1`](https://github.com/arbace/arbace-2026/blob/arbace-inside-itself-v1/doc/JOURNAL.md): 2026-10-11 to 10-15;
  - the frozen branches `arbace-for-golang` and `arbace-for-java-26`, before that.
- The agenda before the cut: `bin/arbace-2026 show arbace-2026-final:doc/AGENDA.md`.
