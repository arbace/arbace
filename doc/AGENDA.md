# Agenda

Where the work stands (2026-12-28, morning). This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md), which started over at the tag `arbace-reaps-18-crops-v1`, in the journals at the tags, and in arbace-2026
(the end of this file).

## Now: the core plan is built and its Block A of proofs has ended; the tag is the user's to decide

The user's goal of 2026-12-22, **all the engineering done for the core plan** (doc/core/PLAN.md, CR0 to CR12 with CR4b and CR9b, K2 and
K3), was reached on 2026-12-25: every slice built, read by someone other than its author, its findings fixed, and merged. What a program
can still meet is listed in [core/LIMITS.md](core/LIMITS.md), the sizes the core was measured at in [core/BOUNDS.md](core/BOUNDS.md).

1. **Block A** of the final proofs, allowed by the user on 2026-12-25, ran from that evening to the morning of 12-28 on both hosts (doc/JOURNAL.md, the
   entries "The final proofs"): the records renewed; the program built from main's tree (key e44ecd181c0832098e16) and, by itself, built again
   without a difference; the whole essential gate on it; the rows no gate step runs; the oracle's (rustc, java 26); the gate's own tests; three whole
   Java programs; arm64's part on the Mac. Each red was read to its cause and cured, or is named in the journal's closing entry as a difference this
   build has.
   **The user decides on a tag here** (2026-12-25): with one, the gate's full steps run only inside its clean run.
2. **The new seed**, on the user's word; its release is asked again. C's corpora wait for it: its stage 0 reads C faster.
3. **Block B**, about 6 hours: what no gate step runs, the plan's exit proofs among them.
4. **Block C**, about 14 hours: the gate's full steps, once, or the tag's clean run. Python's whole Lib/test and OCaml's opam libraries wait
   for the next weekly run (the user, 2026-12-24).
5. **The next build** takes the cures that lie in the executables' own sources and were kept out of the proofs: the differences named in the closing
   entry, and the C libraries' forms with their keys.

After them, as ruled: the hand-run checks enter the full, weekly and oracle tiers (the branch gate-steps-2-1224), each crop's own machine
leaves the hot path crop by crop, from the records and speeds.

## Beside the proofs: the kernel demo

The user, 2026-12-25: the next goal, once the core plan's engineering is done. It lies on the branch kernel-next, which goes into main as one
commit after the proofs (the user, 2026-12-27); no kernel source enters this repository, and the demo's own repository holds the pins, the
options and the records.

**What it is for (the user, 2026-12-25):** two purposes in one. The kernel in Rust exercises one of Arbace's translators. The longer aim is Alpine, the
kernel and some of its user programs, represented in Arbace alone from the ground up: a contemporary Lisp machine whose whole software stack is of one
kind. Both show the language and the platform. So the same forms serve both, and each step is counted twice: as Rust, and as Arbace's forms built by
Arbace's own tools.

**Where it stands (2026-12-28), Linux 7.3.11 with Alpine's patches:**

- **The minimal x86-64 kernel** boots with all 541 of its C units in Rust, and does what gcc's does, call by call, on Arbace's own amd64 machine. It also
  boots built without gcc: every unit by Arbace's own C back end, assembler and linker.
- **Alpine's own configuration on x86-64**, 2,229 units: 2,227 of them in Rust in one kernel, which passes its six boots (recorded 2026-12-28; 2,161 units
  whole, 66 in part, 22 functions of six units in C by name). Those boots and our programs enter about 19,400 of its 49,748 Rust functions; the rest
  has never run. The comparison with C, call by call, and more machines come next.
- **On arm64**, the Mac's side prints and links: 45 units come from our own native compiler with the stack guard and the cleared registers that Alpine's
  configuration asks for.
- **The Lisp machine** (the user, 2026-12-26: step by step): Arbace is process 1 with its REPL at the console; its kernel has 323 units in Rust that do
  what gcc's do, call by call, the scheduler, the page allocator and the entry code among them; one with 368 boots, its comparison is being read.

**Ruled for what follows:** Alpine's 2,225 C units and its modules' 2,894 read into forms and printed back, whole (12-27); the short checks at every
landing (12-27); a counterpart of a GPL tool is written from documentation, interfaces and output alone (12-26); Alpine's hardening options in the Rust
units one by one (12-26); no downloads for now (12-26).

## After the proofs, in rough order

1. **What the tag waits for or allows**: Go's compile-only full prints in gofmt's layout (after the tag); the oracle run that records
   Haskell's 128 interfaces.
2. **The box's resolution** (BX1-BX10 (a), the user 2026-12-17; decision 92, "Remove them all"): golang/std and cmd for
   `tamago/goroot/` and `tamago/cmd/`, goi's tamago configurations dropped, `arbace.store` for the store and spawn. Built on
   2026-12-20 and 12-21 as one chain of branches (box-b0 to box-b7-1220, db6e7f2617); it is merged anew onto main after the new seed.
3. **The extensions the user put after the goal** (2026-12-24, 12-25): Java to Go made idiomatic, with Rust's ownership design; C's inline
   assembly (a dozen shapes on amd64); sockets for C programs, off unless a run allows them; position-independent executables; units
   shared in memory; java.xml; C++'s headers read faster, the preprocessor first; faster native code, floating point first. Built during the
   proofs and merged after them: `bin/arbace run|check|build FILE...`, a person's own files across languages, the first file the program, Haskell
   later (the user, 2026-12-26); an encoder for arm64's SVE and SME.
4. **World code reflecting on a program's private member**: the JDK's rule (doc/classes/JAVA-CONFORMANCE-SURVEY.md); **j2g's refusal of a
   class absent from the world** (doc/DECISION-j2g-absent-class.md, decided 2026-12-12).
5. **The nine modules on Arbace** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md), in spare capacity; java.sql's rest and java.prefs
   stay refused (the user, 2026-12-25).
6. **The Ghidra demo** as capacity allows (its own repo, `/root/ghidra-demo`, Ghidra pinned and never edited).

## Left by JS11.4 for after the tag

- **Engine:** an ArrayBuffer past 2^28 bytes (JSS102); a parser that recovers from several errors (JSS95); a waitForPromise loop inside a
  matcher (JSS96); regular expression literals recompiled in loops; `new URL`'s cost; the start-up's (about 0.57 s of CPU); the layer's
  frames in Error.stack.
- **Bun's layer:** React elements in Bun.inspect (the user: after the tag, then port or rewrite); proxyInternals' hooks; a snapshot's
  counter across tests of one name; /dev/null and /dev/full as character devices; path resolution by openat; a process limit per run;
  RSA-PSS signing with an empty salt in constant time.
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

- **The tag** at the end of Block A, then the seed's release, as above.
- **The parts of the nine modules that make no sense on Arbace**, as they are measured.
- Limits not ruled yet: the rows "not ruled" and "asked" of [core/LIMITS.md](core/LIMITS.md) that this list doesn't name. The user kept as
  limits, 2026-12-25: C's shift past a type's width, programs refused under -pedantic-errors alone, struct members of variable length, copies
  in constants of objects with a mutable member, x86's 16-byte atomics in the emulators, a futex between two processes on one mapping.

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities**: the core plan's proofs, then the kernel demo (the user, 2026-12-22, 12-25). The nine modules and java.base's completion
  fill spare capacity. The Ghidra demo as capacity allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle. Day merges go to an integration branch first,
  compiled once there.
- **The pre-flight** (F4-3 (a), the user, 2026-12-18): before any clean run, and after every merge of a line, run every essential
  step that needs no build: makefile, markers, claude-md, records-check, provenance, caches-table, reap, crops-score (`--judge
  --strict`), repr-java-closure, jrt-derive and arm64-host (about a minute).
- **At every landing** (the user, 2026-12-27, from the end of the proofs on): the checks that need no build and take under two minutes, and the
  changed crop's own checks without a build.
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
- **Heavy lock:** 6 slots on this host (the user, 2026-12-23), each job capped by cgroup at 125% of its declaration.
- **Branches:** work branches go to `mac`; GitHub's origin holds main. A branch is merged as soon as its reading closes, and its worktree
  and branch go then (the user, 2026-12-22).
- **Agents:** up to 18 on this host, the five above 13 for reading and light tasks alone (the user, 2026-12-23), 8 on the Mac.
- **Heavy runs** after the core plan's goal and on the user's word (2026-12-22, 12-24); then from 19:00 to 07:00 UTC.
- **The Mac:** reviews, its crop lines and the core's engineering. The host writes the journal, the agenda and tags.
- **/root/alliin and /root/jdk26slim** are the user's to retire: nothing here touches them.

## Parked lines

- **The UI experiments** (the macOS UI, the iOS app): left at the trim, to become projects of their own (doc/ARBACE-2026.md). The
  box: its remnants removed after the re-seed (above).
- **No new crops** beyond MLIR, class files and JavaScript for a while (the user, 2026-12-08).
- **Long-long-term crop ideas** (the user, 2026-12-12; ideas, not plans): Swift, Lean 4, Mojo; Unison
  (2026-12-13); Objective-C (2026-12-16); Metal and Rattle (2026-12-18); Prolog
  and Erlang (2026-12-25).
- **blood** (the user, 2026-12-27; https://github.com/anomalyco/blood): of interest for its edit-test cycle. Surveyed on
  the web the same day; what it says about our own gate (needless reruns, stale records seen late, the build's reuse)
  is work for after the final proofs.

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
