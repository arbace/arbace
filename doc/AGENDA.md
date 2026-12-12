# Agenda

Where the work stands, as of 2026-12-10, 13:45 UTC. This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md) and in the journals at the tags (list at the end). The agenda before this rewrite (as of 2026-12-09,
09:30) is at commit `07c99b139`: `git show 07c99b139:doc/AGENDA.md`.

## The goal: the great-great milestone with the class-file crop at 100%

The user's /goal (2026-12-09): the great-great milestone (doc/GREAT-GREAT-SURVEY.md, GGS1-GGS24 (a)) with the JVM class-file
crop at 100/100/100 in `bin/crops-score` first; JavaScript after the milestone. **Stop before GG3** (the freeze) for the user's
evaluation. GG1 (the seeds out to release assets: the seed `c8aea390` published, the user's word) and GG2 (the old history by
pin, `bin/arbace-2026`) are built on `gg12-1209`, merged into the window.

- **Main** is at the tag `arbace-reaps-15-crops-v1` (`cc380a1e7`, 2026-12-08) plus the masked gate's advance (JOURNAL.md,
  2026-12-09 evening to 12-10 night). **next** is at `07c99b139` (`gate_key` `7ba746101d6c14baf188`): the oracle pins and the
  hosts' packages of 2026-12-10 (below), MLIR's row.
- **The window** (`window-1210`, `733bde6e4` on mac): next with GG1/GG2, D628-2, JV4, JV5's gaps, JB1-JB4 (java.base) and MLS6;
  `gate_key` `81a76a4d66ce`, javac's key `eb4a2b67a1d7` (the tool built, `.tmp/gate-exe/javac-eb4a2b67a1d78fed32cd`). Its gate
  build started 12:47 (`.tmp/runs/gate-build-window-81a76a4d.log`; its own stage 0: gg12's seed scripts move the pins line).
  After it: JV4's and 641's re-records, b2j, the memld proof, Java's level rows (they give JB3's 21 cases the level records
  `bin/reap` misses), `bin/j2g-edge verify`, `bin/reap` and `bin/crops-score --record`, the window's essential gate, main advanced
  and pushed, the arm64 executable for the Mac.
- **Tonight's batch** (`.tmp/runs/javac-batch-1210.md`, after the window's gate build): jb6-reader and javac's tool at its key, JB6's
  host steps, 640's pack, then the class-file crop's line: `jv9-jar-1210` (`d43a1ceb3`: jv6, 644, 645, 646 with the patches
  0003-0006, 647's fixes, 648's rulings, 649's planner fixes, 650's resolver; keys gate `983d8410`, javac `29d3f96a`) in place of
  `jv7-three-1210`; javad built on Arbace, JV7's whole AOT run, the eval re-record before the AOT record (647), check-b2j's and
  the javad source re-records; then JV9's splice (the two `:awaits-pins` marks dropped after the pack).
- **The next window**: `jvm-world-1210` (`ba470f161`: RT.load's `__init` from a bound class loader, the `:load-class-files` case;
  a program's key through a temporary name), keys gate `c3f8f839`, javac `cc1aa0bd`, runtime `054902a5`.

## The crops' scores

`bin/crops-score` on main: the fifteen crops at 100/100/100 (2026-12-08). MLIR, the sixteenth, at 100 on next (2026-12-09
afternoon, `mac/mlir2-row-3`). The class-file crop (no row on next yet): the scratch splice gives 74.9 / 93.5 / 100.0 as recorded
and 99.9 / 100.0 / 100.0 with tonight's records (648); eval's last deferred case, `:load-class-files`, is the next window's.

## The class-file crop's rulings (2026-12-10, the user, each as recommended)

644-1 (a) alliin's fixes as a patch series (`jvm/alliin/patches/`, GNU patch `--fuzz=0`); 645-1..3 (a) the AOT route by
decompilation (`bin/jvmi aot`); 646-1 (a), 646-2 (a) the three patterns and the sample stops classed; 647-1 (a) the frozen
corpus's `:frozen-core` and `:frozen-shadowed` n/a, the other four fixed; 647-2 (a) bytecode-check's 900 HotSpot-verdict mutants
beside (judge 1.0); 647-3 (a) an AOT case passes when either route passes it; 647-4 (a) `javad-build` keys the host `:javad`.

## Every oracle toolchain pinned (2026-12-10, the user)

As extracted apks in the main checkout's `.tmp`, never installed (doc/ALPINE.md): rustc 1.99.1, Python 3.14.10, Chez 10.3.0,
OCaml 5.5.0, LLVM/Clang/lld 23.1.5, Chibi 0.12, riscv-none-elf-gcc 16.2.0, GCC 15.2.0 (the system gcc stays: the system's
compiler) and GHC 9.14.1 (run at the recorded paths in a private mount namespace). The system copies removed on both hosts, with
every package no project needs: the lines 57 and 50 names, 46 shared, the 15 differences accepted (next `07c99b139`, verified on
both hosts). Open: haskell-native-oracle's `test/haskell/rare/` never committed and stg-progs' `samples/LibSystem` stale (an agent
on `hs-rare-1210`).

## Next, in rough order

1. The window's gate build, its re-records and essential gate, main advanced (above).
2. Tonight's batch and JV9's splice: the class-file crop at 100/100/100 (its last eval case in the next window).
3. **Stop before GG3** for the user's evaluation; then GG3-GG5 (the freeze, the cut and the trim, the clean run cloned from
   GitHub), GG6 after the cut.
4. After the milestone: JavaScript ([js/JS-SURVEY.md](js/JS-SURVEY.md); single-page HTML+WebGPU apps and Bun apps first,
   JSS1-JSS28 open); the nine modules on Arbace (java.base's JB6-JB8, then the other eight); the kernel-demo's K2 (c2r; KDS20-KDS24
   to decide); RF14a phase 3 (Rust's front compiled); the refocus in the fresh repo (doc/CORE-SURVEY.md: the common representation,
   CRS3-CRS24 open).

## The Ghidra demo (as of 2026-12-06; re-judged after the tag)

The demo's repo `/root/ghidra-demo` (github.com/arbace/ghidra-demo, EPL 1.0), Ghidra 12.2 pinned and never edited. G1 judged (its
four jobs), G3 judged (88 of 88 exports equal); G2 at 792 of 793 (round 4 to judge testBadXml with jrt's properties format); G4
built at the fifth try, its judged build restarted with F1; G5's decompile built by the host's g++ in the oracle tier, its first Go
build armed on 12-06. Decisions taken: GH4 (ii), GJ1, GJ2, GX1 (a), GY1 (a), G4's jdom2 patch (a), G5 without DecompilerDependent (a).

## Decisions pending for the user

- **j2g's refusal of a class absent from the world entirely** (2026-12-01): a method naming such a class still refuses its whole
  class (`test/programs/refusals`). Blocks nothing so far.
- **The survey questions of the crops to come:** JavaScript JSS1-JSS28; the class files' JVS20 (when, after this milestone).
- **The kernel-demo's KDS20-KDS24** (K1's proposals, 2026-12-08), K2's budget: a compiled host, the headers parsed once, ci's
  checker over the units, stage 0's stack, a boot-level mutant control.
- **The parts of the nine modules that make no sense on Arbace**, as they are measured (likely candidates: jlink and jmod making
  HotSpot runtime images, Unsafe's raw memory, the JVM's attach and launcher pieces).

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities** (2026-12-08): the milestone, then the crops completed (MLIR, class files, JavaScript), the kernel-demo, the great
  milestone, then the core. The nine modules and java.base's completion fill spare capacity (2026-12-07). The Ghidra demo as capacity
  allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle (2026-11-25). Day merges go to next or to an
  integration branch first.
- **Disk:** at least 40 GB free before a night; clean the disk when needed; never trim Go's cache while a build runs; before
  removing a worktree, grep the run scripts and caches for its absolute paths.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds only main and the frozen branches.
- **The Mac:** the class-file crop's light parts (queue 636-651); reviews and small tasks. The host writes the journal, the agenda and tags.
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
