# Agenda

Where the work stands (2027-01-02, after the landing of the faster C programs). This file is rewritten as things change. The history is in
[JOURNAL.md](JOURNAL.md), which started over at the tag `arbace-reaps-18-crops-v1`, in the journals at the tags, and in arbace-2026
(the end of this file).

## Now: the Lisp machine, good enough for a first impression

The core plan (doc/core/PLAN.md) is built: its engineering ended on 2026-12-25, the first block of its proofs on 12-28. The tag `arbace-core-plan-v1`
stands on 3c9a9ea710 (the user, 2026-12-29); of the 106 steps of its essential clean run 105 passed, and the tag's text names the one that failed,
j2g-edge. The seed is new since 12-29 (13f38bee). What a program can still meet is listed in [core/LIMITS.md](core/LIMITS.md), the sizes the core was
measured at in [core/BOUNDS.md](core/BOUNDS.md).

The user's goal of 2026-12-29, **complete kernel-demo, the Linux kernel in Rust, then spawn the Lisp machine as a repository of its own**, is reached: `github.com/arbace/lisp-machine` is public since 12-31,
`github.com/arbace/kernel-demo` complete since 2027-01-01. The ready-built program for x86-64 is the release `build-3895645e`, of the landing of 2027-01-02; the one before it, `build-aa89b045`, has the faults of C that the landing's entry in the journal lists.

**The goal since 2027-01-01 (the user):** somebody who has never seen the Lisp machine gets a good first impression of it, on a Linux computer with KVM. It is reached when all of this holds and one command, `bin/first-impression` in the Lisp machine's repository, checks it and passes:

- one command leads from a download to the prompt within five minutes;
- it is one machine: our own kernel, Arbace as its first program, and Claude Code running in it;
- at least 200 of busybox's 309 commands are in our own forms, and at least 99 % of their compared cases are as Alpine's or listed as meant otherwise;
- at least 90 % of the code is forms;
- the prompt is there within 10 seconds and answers a short line within 0.1 seconds;
- half of the everyday commands take at most twice Alpine's time, and none more than five times;
- our kernel takes at most 1.5 times the time of gcc's, for the start of a program too.

Not part of it: Alpine's whole kernel configuration, compiling the kernel within an hour, a public version for the Mac. The download is a public release with GPL parts and their sources beside it; the user has allowed it for the day when that command passes.

Where it stands on 2 January, 09:34 UTC: 306 of the 309 commands are written in our forms (13 of them only show and don't set yet) and compared with Alpine's; 90 % of the code is forms; the download is built and was tried from a stranger's side; the one machine's kernel, 1,698 files all made by Arbace, boots, holds its sessions
and half an hour under load. It starts a program in 1.46 to 1.51 times the time of gcc's, which is on the bound, so a second one is made with the next compiler: functions called from few places laid in, and a proof of each step of the last pass that leaves fewer of them out.

1. **The next build** (next-build-0104, closed on 2 January): four wrong answers of C++, arrays of a run-time size in loops, a weak constant's members, more indexes proven in range by a loop's bound, and the joined work on the kernel's objects.
2. **The seed after it:** Arbace built within 16 GB of memory (the user, 2027-01-01): giant packages split, no debugger's data, and as much compiled at once as the free memory holds. Its whole proof under that cap comes first; publishing it is asked.
3. **Our own kernel:** the second kernel of the one machine (above); then the commands of Alpine that still only show; later Alpine's whole configuration.
4. **The print-back:** every C unit of the arm64 kernel and its modules read into forms and printed back as C, judged by gcc's object, on an arm64 host: 4,283 of 5,732 tried by 08:26 UTC on 2027-01-01, 4,253 of them the same to the byte.
5. **The next print of the kernel in Rust:** with `__builtin_constant_p` answered by a proven range and an index past an array that follows the layout (both the user, 2027-01-01), the run-time checks that 13 files make fewer than gcc's, and the comparison function by function as a tool of this repository without the kernel's text. A step of the oracle tier that asks C to Rust small generated functions when it changed (the user, 2027-01-01).
6. **Owed by this landing:** the fixpoint, without which no seed comes from this build, and the whole runs that its entry in the journal lists under "Not run at this commit".

## The Lisp machine, beyond that goal

**What it is for (the user, 2026-12-29):** an environment for Arbace and a homogeneous software stack from the ground up. What Alpine Linux does, its
functions, its services and how it is to use, is reproduced faithfully and represented in Arbace's Lisp. The kernel is built by Arbace's own tools; the
user's side comes in steps, the originals in Arbace's forms first, then our own, command by command. It has no end date.

- **Its application:** beside Arbace as the reader, evaluator, compiler and writer of the crops, the machine runs the Claude Code binary, installed by its
  own script (the user, 2026-12-29). One virtual machine on this host may then open connections to the outside; nothing listens on the host.
- **Homogeneity before performance** during the engineering, unless a thing gets more than ten times slower; when the essential functions are there, rounds
  of optimization. The long-term aim is 100 % homogeneity with decent performance, first defined as at most twice the time of Alpine's own, the prompt
  within 0.1 s, and our own kernel at most 1.5 times gcc's (the user, 2026-12-29 and 12-30).
- **There since 12-31:** computed jumps in our C compiler, Alpine's shell and musl's C library compiled by Arbace alone, the network from a user's program, up to four processors,
  a machine for Claude Code that reaches five named hosts and nothing else (the user, 2026-12-31). Where Arbace is its first process, the prompt is root, and what is started from
  it runs as an ordinary user (the user, 2026-12-31). The machine on the user's MacBook gets the same five hosts once its third test has passed there.
- **Order:** the machine's own commands in forms, Alpine's base programs compiled by Arbace, Alpine's whole kernel configuration by our own compiler step by step, a
  machine that builds itself.
- **The other host:** on macOS the machine runs over Hypervisor.framework on arm64; on amd64 KVM inside KVM is a target.
- **The indicators** (`bin/homogeneity`) are recorded at each milestone, for Arbace and for the machine apart.

## Beside them and after them, in rough order

1. **What is left of the core plan's proofs**: the gate's full steps that belong to the other languages, whose last whole passes are from November and
   December; in the weekly and nightly runs, not again by hand.
2. **What had waited for the tag**: Go's compile-only full prints in gofmt's layout; the oracle run that records
   Haskell's 128 interfaces.
3. **The box's resolution** (BX1-BX10 (a), the user 2026-12-17; decision 92, "Remove them all"): golang/std and cmd for
   `tamago/goroot/` and `tamago/cmd/`, goi's tamago configurations dropped, `arbace.store` for the store and spawn. Built on
   2026-12-20 and 12-21 as one chain of branches (box-b0 to box-b7-1220, db6e7f2617); it is merged anew onto main before the next seed.
4. **The extensions the user put after the goal** (2026-12-24, 12-25): Java to Go made idiomatic, with Rust's ownership design; C's inline
   assembly (a dozen shapes on amd64); sockets for C programs, off unless a run allows them; position-independent executables; units
   shared in memory; java.xml; C++'s headers read faster, the preprocessor first; faster native code, floating point first. Built during the
   proofs and merged after them: `bin/arbace run|check|build FILE...`, a person's own files across languages, the first file the program, Haskell
   later (the user, 2026-12-26); an encoder for arm64's SVE and SME.
5. **World code reflecting on a program's private member**: the JDK's rule (doc/classes/JAVA-CONFORMANCE-SURVEY.md); **j2g's refusal of a
   class absent from the world** (doc/DECISION-j2g-absent-class.md, decided 2026-12-12).
6. **The nine modules on Arbace** and java.base's completion (doc/go/JAVA-BASE-SURVEY.md), in spare capacity; java.sql's rest and java.prefs
   stay refused (the user, 2026-12-25).
7. **The Ghidra demo** as capacity allows (its own repo, `/root/ghidra-demo`, Ghidra pinned and never edited).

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

- **For the Lisp machine:** whether its first programs are static; when the guest with a network may run on our own kernel.
- **The parts of the nine modules that make no sense on Arbace**, as they are measured.
- Limits not ruled yet: the rows "not ruled" and "asked" of [core/LIMITS.md](core/LIMITS.md) that this list doesn't name. The user kept as
  limits, 2026-12-25: C's shift past a type's width, programs refused under -pedantic-errors alone, struct members of variable length, copies
  in constants of objects with a mutable member, x86's 16-byte atomics in the emulators, a futex between two processes on one mapping.

## Standing rules

These are the user's rules that still govern the work, beyond what CLAUDE.md states.

- **Priorities**: the Lisp machine's first impression (the user, 2027-01-01; the goal above). The nine modules and java.base's completion
  fill spare capacity. The Ghidra demo as capacity allows.
- **Gates.** No `bin/gate` without the user's word, but for the milestone gates the user decided. A consolidation gate never holds
  main: pass or fail, main fast-forwards and the faults are fixed in the next cycle. Day merges go to an integration branch first,
  compiled once there.
- **The pre-flight** (F4-3 (a), the user, 2026-12-18): before any clean run, and after every merge of a line, run every essential
  step that needs no build: makefile, markers, claude-md, records-check, provenance, caches-table, reap, crops-score (`--judge
  --strict`), repr-java-closure, jrt-derive and arm64-host (about a minute).
- **At every landing** (the user, 2026-12-27, from the end of the proofs on): the checks that need no build and take under two minutes, and the
  changed crop's own checks without a build. `bin/landing-check [--dry] [BASE]` chooses them by the gate's plan and runs them.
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
- **Disk:** at least 40 GB free before a night; a gate's step that wrote at most 1 GiB starts at 8 GiB free, every other at 25 and its own need (the user, 2026-12-31); clean the disk when needed; never trim Go's cache while a build runs; before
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
