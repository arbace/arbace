# Agenda

Where the work stands, as of 2026-12-09, 09:30 UTC. This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md) and in the journals at the tags (list at the end). The agenda before this rewrite (272 lines, as of
2026-12-06) is at commit `e1b520659`: `git show e1b520659:doc/AGENDA.md`.

## The milestone `arbace-reaps-15-crops-v1`

The goal "100% for rust and riscv" (the user's /goal; before it, 2026-12-03: "100% for rust independence and ghidra completeness")
holds on the milestone line: Rust at 100/100/100 (the records of 2026-12-08), RISC-V assembly at 100 (the RISC-V line, RV7-RV9+).
The milestone (the user, 2026-12-07): fifteen crops, the REAP matrix's 60 of 60 cells at 100% completeness (none by design,
deferred or pending; n/a and budget classes outside the denominator, each citing the user's decision), every crop 100/100/100 in
`bin/crops-score`; no re-seed and no clean run: one essential gate.

- **The line** (`jb5-host-1208` on mac): next (n3), the RISC-V line (`asm-rv-1207`), queue 629 (D625's rulings, the Java rows
  classed), the Rust records (`rust-records-1208`), queue 622 (JB5: java.base 96.1% of its API's members; JB5Own's golden review),
  the alliin harvest (`alliin-harvest-1208`) and the core survey (doc/CORE-SURVEY.md).
- **The gate build** at key `be3d7933` (2026-12-08, 13,179 s), in `.tmp/gate-exe/be3d7933e0b62a1d2e18`.
- **Done (2026-12-08):** the tag `arbace-reaps-15-crops-v1` on `cc380a1e7`, pushed to origin with main; the journal started
  over. Before that, 622's compiled rows were recorded on the gate build (t05627 and t08762 pass; t05627 leaves `:util-classes`)
  and the matrix and scores re-recorded (`3aa1334c2`: `bin/reap` 60 of 60 cells, `bin/crops-score --judge --strict` and
  `bin/records-check` 0 problems).
- **The essential gate:**
  - its first run (150 min) failed two RISC-V steps on the shared asm corpus, whose stamp was current while llvm's RISC-V
    members were missing; nothing was pushed then;
  - the corpus was extracted again and the gate run again on the same commit: passed (the two steps and the canary);
  - the code fault is fixed on `asm-ensure-1208` (`64857dacf`), to merge after the tag (JOURNAL.md, 2026-12-08).
- The milestone's record: doc/FULL-SUPPORT-SURVEY.md, "REAP v4's divergences".
- **Cleaned up (2026-12-09, the user):** `.tmp/` 104 to 72 GB, the branches on mac 208 to 34 (JOURNAL.md, 2026-12-09; the
  lists and the text archive in `.tmp/keep`). `rust-threads-1207`'s worktree stays until RF14a is done: its caches name it.

## The crops' scores

`bin/crops-score` on the line (2026-12-08): every one of the fifteen crops at **100% completeness, 100% maturity and 100%
independence**: Clojure, Java, Go, C, C++, OCaml, Scheme, Haskell, Rust, LLVM IR, Python, x86-64, arm64 and RISC-V assembly,
WebAssembly. Their REAP cells: 60 of 60 at 100% (none by design, deferred or pending; n/a and budget classes outside the
denominator, each on the user's ruling). The matrix's counts are in doc/FULL-SUPPORT-SURVEY.md, "REAP v4's divergences".

Beyond the fifteen: MLIR's row, landed on next on 2026-12-09 as the sixteenth (64 of 64 cells checked, 0 problems; MLIR at
99.5 / 100 / 100, 99.8% without by design, at 969b330a3), the class files crop (no row yet), JavaScript (surveyed).

## Next, in rough order

1. **After the tag (12-09).**
   - Merged into next (2026-12-09): `asm-ensure-1208` (`b08765213`), kernel-demo K1's fixes (`347bfdf96`, its journal entry moved
     into this journal), and MLIR's row (below). next is at a new `gate_key` (`7ba746101d6c14baf188`): its gate build is queued
     under the heavy lock (`.tmp/runs/gate-build-next-7ba74610.log`), for tonight's essential gate.
   - The user: retire /root/alliin and /root/jdk26slim (main is pushed with the harvest).
   - MLIR's row (ML11): landed on next (`cb9ccfac8` the merge of `mac/mlir2-row` bd8258eb7, `7a4afac4f` doc/mlir/ROW.md §7's
     splice and hand edits, `4797827e7` the follow-up `mac/mlir2-row-2` e6f44a606 with M5's read 16,569 / 5 / 2). Left: its budget
     measured on this host (`mlir-essential` at its first pass tonight against the 120 s chain target; `mlir-full` 933 s on the VM
     against its 864 s half share: 633-D14's fallbacks). Since, `mac/mlir2-row-3`'s heads fast-forwarded (L9, E1j, P7, N12 with the
     user's 633-N11 (d) and 633-N9 (b)); MLS6 (`mac/mlir2-M-tablegen` 100a0d6db) held for the next key window (`gate_key` to
     `dc7ec7c8`). The user's rulings of the afternoon: 633-D20 (a) (the by-design
     rows where mlir-opt behaves as Arbace: n/a), 633-D21 (a) (the bytecode oracle record's `:rejected` rows n/a, the record wired
     once its 1,458 `:not-read` rows are read), 633-D22 (a) (rsqrt: this host's VRSQRTPS recorded and ported); the Mac applies them.
     Left for 100: the six portable rows (two math passes, the JIT's object file), pass-not-simulated's three (`-canonicalize`'s
     driver), rsqrt and the three inline-asm runs; about 3 working days (2026-12-12), 12-14 with the bytecode record's reads.
     Outside MLIR, `bin/gate-subsets crops --check` finds LLVM's, C's dg and Scheme's subsets stale against their rule, on main too.
   - JO5's masked gate (jdk26u fully optional; its `--full --clean` and `--weekly` nights not yet, the user 2026-12-09), the Ghidra re-judge, D628-2 (`new C<T>()` falls back to javac), MLS6 (the TableGen
     move, on the Mac).
   - RF14a phase 3: Rust's front compiled (branch `rf14a-compiled-front` 5790ad797, RF14A-NOTES.md): its build, then its time
     against the interpreted 1h53m.
   - Kernel-demo K1's fixes merged (`mac/kernel-k1-1207` at 15c013bc3: repr/c's `__typeof_unqual__`, `__auto_type`, extended
     asm as SPEC §7.9's `c/asm`, `-funsigned-char`, directives placed by binary search; it touches repr/c, in `gate_key`, so after
     the tag; its journal entry moves into the new journal).
2. **The crops to complete**, each a crop of its own (the user, 2026-12-08): MLIR (above), then JVM class files, then JavaScript.
   - Class files ([classes/CLASSFILE-CROP-SURVEY.md](classes/CLASSFILE-CROP-SURVEY.md)): JV0-JV3 built; alliin's decompiler
     captured (`jvm/alliin/`, 2026-12-08). Next JV5 proper (its 281 sources as Java forms, about 12-14 MB, built as an Arbace
     program, the fixpoint on Arbace, the oracle once by hand; 4-7 days), JV6 (the nine modules' 9,862 classes), JV8 (b2j, also the
     answer for classes javac did not make), JV11 (the `.clj` emitter).
   - JavaScript ([js/JS-SURVEY.md](js/JS-SURVEY.md)): the user's scope, single-page HTML+WebGPU apps and Bun apps first; JSS1-JSS28
     open, JSS28 first.
3. **The nine modules on Arbace** (the user, 2026-12-08): java.base, java.compiler, jdk.compiler, jdk.internal.opt, jdk.jartool,
   jdk.jdeps, jdk.jlink, jdk.unsupported and jdk.zipfs supported well, except parts that make no sense (each a by-design class by
   the user's decision). java.base's JB6-JB8 first (doc/go/JAVA-BASE-SURVEY.md), then the same method for the other eight: the API
   per module, then their jtreg areas (jar, javap, jdeps, jlink, jmod, zipfs, langtools).
4. **The kernel-demo** (/root/kernel-demo; Linux 7.3.8 → forms → Rust by c2r, booting identically; KDS1-KDS15). **K1 done**
   (2026-12-08): all 539 vmlinux units read by repr/c, printed back byte for byte, their printed C compiled to the reference's
   objects byte for byte; vmlinux, bzImage and System.map identical; the boot 128 of 129 lines (the kvm-clock offset, KDS6's
   timing class). The demo's branch `k1-print-proof` (b148736) to merge. Next K2, the translator c2r, with KDS20-KDS24 to decide
   (a compiled host for kernel-scale reads, headers parsed once across units, ci's checker over the units, stage 0's stack for
   deep nesting, a boot-level mutant control).
5. **The great-great milestone** (doc/GREAT-GREAT-SURVEY.md, GGS1-GGS24 (a), the user 2026-12-09): arbace/arbace renamed
   arbace-2026, a fresh arbace from its final tag's tree, the side parts trimmed (the box; its entangled parts deferred). GG1 (the
   seeds out to release assets) and GG2 (the old history by pin, `bin/arbace-2026`) now, light, one key window; GG3-GG5 (the freeze,
   the cut and the trim, the proof by a clean run cloned from GitHub) after MLIR's 100 and JV5; GG6 after the cut.
6. **The refocus**, in the fresh repo: the common representation (doc/CORE-SURVEY.md: CRS1 (c)
   and CRS2 (b) decided, the kernel borrowing MLIR's op/region shape; CRS3-CRS24 open), speed and space, the bridges between the
   core and the crops' native formats.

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
- **The Mac:** queue 633 (MLIR); reviews and small tasks. The host writes the journal, the agenda and tags.
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them (2026-12-08).
- **The Ghidra demo:** its own repo, Ghidra pinned and never edited; only general machinery goes into Arbace.

## Parked lines

- **The box** (parked 2026-10-26): `go/arbace/crt` uses `syscall.Access` and `Stat_t`, which TamaGo lacks.
- **The macOS UI** and **the iOS app** ([IOS-REPL-SURVEY.md](IOS-REPL-SURVEY.md)): parked 2026-10-26.
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).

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
