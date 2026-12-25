# Agenda

Where the work stands (2026-12-22). This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md), which started over at the tag `arbace-reaps-18-crops-v1`, in the journals at the tags, and in arbace-2026
(the end of this file).

## Now: the core plan

The user's goal (2026-12-22): **all the engineering done for the core plan** (doc/core/PLAN.md, CR0 to CR12 with CR4b and CR9b, K2 and K3):
one representation expressive enough for every crop within bounded time and space, compiled by Arbace's own back end. Done means built,
reviewed by a non-author, its findings fixed, and merged. Heavy tests come after it (the user, 2026-12-22).

The milestone before it is the tag `arbace-reaps-18-crops-v1` (2026-12-22; the journal at the tag). The after-tag merges landed on main
on 2026-12-22 (task 892; the journal's entry): the gate and the harness, the core through CR12, C, Wasm, JS, AOT, repr/go and the rest.

| step | engineering still open |
|---|---|
| CR3, the flat evaluator and compiler | the core's passes (built, reviewed); frame memory to slots, common subexpressions, leaves that may trap |
| CR4b, C to Go | complex values and nested functions (built, reviewed); gcc's bits for both; the last refusals by name |
| CR5, LLVM, C++ and Rust | natively through CR12 (built, in the CR12 merge) |
| CR6, keys | c2j's store (built, off until the whole tree is proved); j2g's cache, the count first (DH3-D2, the user 2026-12-22) |
| CR7, managed and control | the compiler: Scheme (built), OCaml, then Python and Haskell; one-shot captures compiled |
| CR8, the boundary | managed worlds calling each other: Scheme, OCaml and C (built); JavaScript, then Python |
| CR9, Clojure | builds from the core (the emitter equals c2j's forms, 1990 of 1991) |
| CR9b, Java | classes made off interp (built); the compiled level, core to Go forms |
| CR11 | Go's generics and smaller classes; Python's instructions left to pyi (built); Wasm and MLIR on the flat dialect |
| CR12, the own native back end | its slices' merge; emission's speed; executables with threads, signals and arm64; a register allocator |
| K2 and K3 | va_copy and rust-front's last checks; the first ten kernel files, then the boot path to its transcript |

Beside it, in this order:

1. **The second pass of merges**: the branches finished on and after 2026-12-22, each after its review.
2. **The heavy proofs**, once, when the goal is met, at the head that holds every slice: `.tmp/keep/MERGE-PLAN-1218.md`'s owed list, then
   the gate's plan.
3. **The re-seed**: stage 0 printed again from main's tree (stage 0 is still c8aea390, printed at arbace-2026 a53c2f839), a new
   seed asset and its pins, `bin/arbace-go --fixpoint` and `bin/seed --verify` on it; its release asked first.
4. **The box's resolution** (BX1-BX10 (a), the user 2026-12-17; decision 92, "Remove them all"): golang/std and cmd for
   `tamago/goroot/` and `tamago/cmd/`, goi's tamago configurations dropped, `arbace.store` for the store and spawn.
5. **The gate's memory** (the user, 2026-12-15): defaults from the 56 GiB floor, a plan refused when over budget, resumable failed
   clean runs. javac-tool's `:mem-gib` (its peak 37.9 GiB) and rv64i-goroot's 15 undeclared reads of arbace/repr/go.

## After the core plan, in rough order

1. **World code reflecting on a program's private member**: the JDK's rule (doc/classes/JAVA-CONFORMANCE-SURVEY.md).
2. **j2g's refusal of a class absent from the world** (doc/DECISION-j2g-absent-class.md, decided 2026-12-12).
3. **The nine modules on Arbace** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md), in spare capacity.
4. **RF14a phase 3** (Rust's front compiled).
5. **The Ghidra demo** as capacity allows (its own repo, `/root/ghidra-demo`, Ghidra pinned and never edited).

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
- **Checks:** declarations below the store's recorded peaks (`bin/gate --mem-check`; the clean records' held since the tag);
  `test/gate/crops/jvm.edn`'s bytecode-check fragment
  lacks its `:start-after`; no `:crop-pins` line for the class-file and wasm crops; rotation-controls-test covers C, Go and Java alone;
  the guard on `--work` for the other crops' checks; the AOT classes that match nothing now.
- **Origins:** a deeper comparison of the files only the script looked at (`.tmp/origins-1214/REPORT.md`, 2026-12-14).
- pyi's race check over its C libraries.
- **The Bun rows held at the tag**: the nine at eval (`:unstable`) and the eight at AOT (`:aot-load`, their cause not established)
  measured alone; a timing rule against the host's load (a per-test budget measured in the run) in place of Bun's fixed 5 s.

## Decisions pending for the user

- **The parts of the nine modules that make no sense on Arbace**, as they are measured.

Ruled on 2026-12-22 (the user): the journal's entries of that day.

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities**: the core plan and the kernel-demo (the user, 2026-12-22). The nine modules and java.base's completion fill spare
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
- **Pushing main** to GitHub's origin (a fast-forward of finished, checked work) needs no asking (the user, 2026-12-22); tags,
  releases, deletions on GitHub and force pushes are still asked first.
- **No redundant or unnecessary tests** (the user, many times): before a run, ask what it proves that a planned run does not;
  owed checks run once at the merged head.
- **Runs by hand** go through a cgroup with a memory and a process limit (since 2026-12-14, after a sample started itself without end).
- **Disk:** at least 40 GB free before a night; clean the disk when needed; never trim Go's cache while a build runs; before
  removing a worktree, grep the run scripts and caches for its absolute paths.
- **Heavy lock:** N slots (4 on this host), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds main.
- **Agents:** up to 13 on this host (the user, 2026-12-22), 8 on the Mac.
- **Heavy runs** after the core plan's goal (the user, 2026-12-22 09:37 UTC); then from 19:00 to 07:00 UTC.
- **The Mac:** reviews, its crop lines and the core's engineering. The host writes the journal, the agenda and tags.
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them.

## Parked lines

- **The UI experiments** (the macOS UI, the iOS app): left at the trim, to become projects of their own (doc/ARBACE-2026.md). The
  box: its remnants removed after the re-seed (above).
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).
- **Long-long-term crop ideas** (the user, 2026-12-12; ideas, not plans): Swift, Lean 4, Mojo; Unison
  (2026-12-13); Objective-C (2026-12-16); Metal and Rattle (2026-12-18); Prolog
  and Erlang (2026-12-25).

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
