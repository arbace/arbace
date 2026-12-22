# Agenda

Where the work stands (2026-12-22). This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md), which started over at the tag `arbace-reaps-18-crops-v1`, in the journals at the tags, and in arbace-2026
(the end of this file).

## Now: the milestone tagged, the work after it

The great-great milestone (doc/GREAT-GREAT-SURVEY.md, GGS1-GGS24 (a)) is reached: the tag `arbace-reaps-18-crops-v1` names the
commit that holds the last clean run's record (`test/gate/clean-arbace-reaps-18-crops-v1.edn`; the journal, 2026-12-21). GG1-GG4
were done before; GG5, the proof, took five whole runs, a final run stopped and restarted twice, and the last clean run of 2026-12-21
(the user: "This should be the last clean run for now. In case of any failure, just fix it and go forward"): its record says
`:failed` as written, its four failures and the three more its proofs found fixed forward on main, each step proven again alone
after the run (the journal's last entries before the tag). What the tag holds as known wrong results and losses is the journal's last entry.

Next, in this order (the merge plan is the Mac's rehearsal, mac/after-tag-trial4-1218, and its updates):

Done on 2026-12-22: main and the tag pushed to GitHub's origin (05:19 UTC, the user's word), and the journal started over in the
first commit after the tag (the user, 2026-12-20), the tag's journal kept at the tag.

1. **The re-seed**: stage 0 printed again from the tag's tree (stage 0 is still c8aea390, printed at arbace-2026 a53c2f839), a new
   seed asset and its pins, `bin/arbace-go --fixpoint` and `bin/seed --verify` on it.
2. **The box's resolution** (BX1-BX10 (a), the user 2026-12-17; decision 92, "Remove them all"): golang/std and cmd for
   `tamago/goroot/` and `tamago/cmd/`, goi's tamago configurations dropped, `arbace.store` for the store and spawn.
3. **The merges**, line by line, each line's checks after it, the owed runs once at the merged head:
   - the gate and the harness; the core through the chain and CR12; the core's follow-ups; C (the C line through
     c-objects-885-1220, K2 and K3: k2c-merge-1221 as it is, then k3-s6-shims-865-1221); FMA and goi; JS and Wasm; AOT, repr/go
     and WF-6; the rest;
   - after the last merge: the C oracle rows from the pinned gcc 15.2, one `bin/reap --record`, Java's forms provenance, goi's
     table, a stage 0 of the current pins, then the gate's plan;
   - the declarations the last run measured and the tag did not hold: javac-tool's `:mem-gib` (its peak 37.9 GiB), and the audit
     finding's reads (rv64i-goroot's 15 files of arbace/repr/go); the 29 below their peaks were raised at the tag (fix #5).
4. **The gate's memory** (the user, 2026-12-15): defaults from the 56 GiB floor, a plan refused when over budget, resumable failed
   clean runs. The definition-hash survey (started 2026-12-18) continues: per-definition hashes as build keys, c2j first.

## After the milestone, in rough order

1. **The core** (doc/CORE-SURVEY.md, doc/core/PLAN.md on the core branches): one representation expressive enough for every crop
   within bounded time and space (the user's challenge, 2026-12-13). D1-D4 ruled; CR0-CR11 built on branches; left with
   engineering: K3 (the kernel's shims, about 42%), CR12 (the own native back end, about 55%), CR3 (about 74%), CR9b (about 83%).
2. **The own native-ISA back end**, the long-term goal (the user, 2026-12-11; no Bun or Wasm back end for now): CR12 is its start.
3. **The kernel-demo's K2 and K3** (c2r; doc/KERNEL-DEMO-SURVEY.md, KDS20-KDS24; /root/kernel-demo, public); RF14a phase 3 (Rust's
   front compiled).
4. **j2g**: its cache (doc/go/J2G-CACHE-SURVEY.md, ruled, not built); its refusal of a class absent from the world
   (doc/DECISION-j2g-absent-class.md, decided 2026-12-12).
5. **World code reflecting on a program's private member**: the JDK's rule (doc/classes/JAVA-CONFORMANCE-SURVEY.md).
6. **The nine modules on Arbace** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md), in spare capacity.
7. **The Ghidra demo** as capacity allows (its own repo, `/root/ghidra-demo`, Ghidra pinned and never edited).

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
- **Checks:** declarations below the store's recorded peaks (`bin/gate --mem-check`; the clean records' held since the tag); `test/gate/crops/jvm.edn`'s bytecode-check fragment
  lacks its `:start-after`; no `:crop-pins` line for the class-file and wasm crops; rotation-controls-test covers C, Go and Java alone;
  the guard on `--work` for the other crops' checks; the AOT classes that match nothing now.
- **Origins:** a deeper comparison of the files only the script looked at (`.tmp/origins-1214/REPORT.md`, 2026-12-14).
- pyi's race check over its C libraries.
- **The Bun rows held at the tag**: the nine at eval (`:unstable`) and the eight at AOT (`:aot-load`, their cause not established)
  measured alone; a timing rule against the host's load (a per-test budget measured in the run) in place of Bun's fixed 5 s.

## Decisions pending for the user

- **The pushes**: main and the tag to GitHub's origin.
- **The essential budget's three exceptions** (fix #5, PROVISIONAL in test/gate/steps.edn): oi-essential 4 GiB, rust-read-essential
  3.5, jsi-bun-essential 3.5 above GTS215's 3 as the last run measured them: (a) keep them (recommended), or (b) slim the three checks.
- **CR12-P43 and P44** (item 391): P43 (a)-(d) built as recommended, to confirm; P44, the first entries' checks: (c) a caller's
  direct callees checked at its own first entry, or (d) a check exit that resumes natively (recommended one of the two).
- **The branches to archive and delete from `mac`**: the six of F4 (a) (doc/GREAT-GREAT-SURVEY.md §8.1), `js114-sweepu-1212`'s held Intl
  and `js-row-1211`.
- **The parts of the nine modules that make no sense on Arbace**, as they are measured.

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities**: the milestone, then the core and the kernel-demo. The nine modules and java.base's completion fill spare
  capacity. The Ghidra demo as capacity allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle. Day merges go to next or to an integration
  branch first.
- **The pre-flight** (F4-3 (a), the user, 2026-12-18): before any clean run, and after every merge of a line, run every essential
  step that needs no build: makefile, markers, claude-md, records-check, provenance, caches-table, reap, crops-score (`--judge
  --strict`), repr-java-closure, jrt-derive and arm64-host (about a minute).
- **Before a clean run** (2026-12-20/21): a branch that changes a namespace of arbace/ runs `bin/arbace-go --host-compile-check`,
  a merge for a clean run runs go-build first, and `bin/j2g-edge verify` on its questions.
- **A clean run's failure is fixed forward** (the user, 2026-12-21: "In case of any failure, just fix it and go forward"): the run
  goes on, the fix lands on main and is proved with that step alone after the run.
- **Undeclared reads are recorded findings** (the user, 2026-12-21; `GATE_AUDIT_FINDINGS=1`): reported and recorded, their passes
  kept out of the store, the declarations corrected after.
- **Program changes are asked first** (decision 90); declaration-only corrections may be merged without asking, each reported.
- **No redundant or unnecessary tests** (the user, many times): before a run, ask what it proves that a planned run does not;
  owed checks run once at the merged head.
- **Runs by hand** go through a cgroup with a memory and a process limit (since 2026-12-14, after a sample started itself without end).
- **Disk:** at least 40 GB free before a night; clean the disk when needed; never trim Go's cache while a build runs; before
  removing a worktree, grep the run scripts and caches for its absolute paths.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds main.
- **The Mac:** reviews, its crop lines and the core's engineering. The host writes the journal, the agenda and tags.
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them.

## Parked lines

- **The UI experiments** (the macOS UI, the iOS app): left at the trim, to become projects of their own (doc/ARBACE-2026.md). The
  box: its remnants removed after the re-seed (above).
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).
- **Long-long-term crop ideas** (the user, 2026-12-12; ideas, not plans): Swift, Lean 4, Mojo; Unison
  (2026-12-13); Objective-C (2026-12-16); Metal and Rattle (2026-12-18).

## History (pointers)

- [JOURNAL.md](JOURNAL.md): everything since the tag `arbace-reaps-18-crops-v1`, append-only.
- [`arbace-reaps-18-crops-v1`](https://github.com/arbace/arbace/blob/arbace-reaps-18-crops-v1/doc/JOURNAL.md): this repository's
  journal from the cut, 2026-12-14, to the tag, 2026-12-22 (the cut, the trim, GG1-GG5).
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
