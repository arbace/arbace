# The efficient gate — survey and plan

Status: survey and plan, 2026-10-27, the first part of the milestone `arbace-reaps-3-crops-v2`
(doc/JOURNAL.md at the tag `arbace-reaps-3-crops-v1`, 2026-10-26, "the gate made efficient, between
the scripts' sweep and C23", and "the milestone `arbace-reaps-3-crops-v2` ..."). Nothing here is
adopted: no script, no data and no check changed. The decisions are the user's, as proposals
GTS1-GTS20 (§11); the milestones are GT1-GT7 (§10).

The user's brief (2026-10-26): `bin/gate --full` is overkill as it stands. Most of its steps are
proofs that the record reproduces (the fixpoint, `jrt-convert verify`, `javac-vendor verify`, the
vendoring checks), the rest the full corpora whose subsets the essential gate runs. The waste is
steps rerun when nothing they read changed, duplicated builds (a fresh build beside the fixpoint's
G1, javac's tool more than once), the 20 GiB jobs colliding, and corpus sizes. Asked for: (1) a
key per step over its declared inputs and a recorded pass, an unchanged step skipped, and a way to
catch an input a declaration misses; (2) the builds shared; (3) the 20 GiB jobs one at a time, the
rest concurrent, serial by default if simpler, memory measured per step; (4) a clean, uncached
`--full` at each milestone's tag, the proof the tag claims; (5) timeouts that hold under load.

Names. `GT` and `GTS` are unused in the repository (searched: `doc/`, `arbace/`, `test/`): the
milestones are **GT1..GTn**, the proposals **GTS1..GTSn**.

Base: branch `v2-gate-survey`, from main `2e8629c7`. Nothing heavy was run: the measurements are
read from the logs of REAP9's four full gates (`.tmp/gate-reap9-full{,2,3,4}.log` of main's
checkout), the files those runs left (`.tmp/java-check/`, `.tmp/repr-go/native-check.report.edn`),
the essential gate's last logs (`.tmp/gate/`, 2026-10-27 07:53), the journal at the tag, and
`git log` (§2.6). Memory was not measured by any of those runs; §2.5 gathers what the journal
recorded.

Contents: Executive summary · 1 Today · 2 Measurements · 3 The waste · 4 Keys and recorded passes ·
5 Builds shared · 6 Scheduling and memory · 7 The clean run at a tag · 8 Timeouts · 9 Estimates ·
10 Plan (GT1-GT7) · 11 Proposals (GTS1-GTS20) · 12 Risks · 13 Sources.

## Executive summary

- **Where the time goes (§2.1, §2.2).** REAP9's clean serial run (`5cfb1f4a`, 227m17s, every step
  passing) spent 4 minutes in the essential phase (its executables cached) and 223 in `--full`'s
  chains: **the java chain 107.5 minutes (48%)**, of which `java-check-full` 71.7 (32% of the
  gate), `repr-go-native` 51.0 (23%), the fixpoint 20.8 (9%), javac's tool 12.1, repr/go's round
  trips 8.8, goi 7.5 and goi's AOT 7.1. Concurrent (the run before, `f75d89d3`), the same steps took
  219 minutes and three failed: the chains at once inflate each step 1.3 to 2.3 times (§2.3), so
  the java chain alone (166 minutes there) is the critical path and concurrency won nothing.
- **Inside the long steps (§2.4).** `java-check-full`: read, interp, classes and diagnostics 21.4
  minutes, **compiled 45.2** (7 shards of about 6.5 minutes: two j2g rounds of 1.2-1.3 minutes,
  the shard's build, then **4.5 minutes running its tests**), print 4.6, the forms' verify 0.5.
  `repr-go-native`: 22 corpora; **the three `cmd-*` corpora (Go's toolchain sources in three
  configurations) take 29.5 of its 48 minutes of corpus wall time**, two of them tamago's, the
  parked sub-projects' configurations; goi's checker is most of every corpus's time.
- **Nothing in `--full` is skipped today (§1.3).** The only whole-step key is the essential
  gate's executables (`gate_key`); a doc-only commit on main costs the same 227 minutes. Half of
  main's 185 first-parent commits since 2026-10-20 touched only `doc/`, `CLAUDE.md`, `LICENSE.md`
  or `README.md` (94); 78 changed `gate_key`'s inputs (§2.6).
- **The builds (§3, §5).** A `--full` run builds the shipped program three times from the same
  sources by the same host when the essential gate's cache misses (the gate's build, `go-build-full`,
  the fixpoint's G1) and twice when it hits; javac's world is translated by j2g twice (`javac-vendor
  check`, then the tool build) and three times when repr/java's compiled reader is stale.
- **Proposed (§11).** A key per step over declared inputs (a table, `test/gate/steps.edn`, read by a
  planner on stage 0 as `bin/reap` reads its cells), passes in a host-wide store outside git, shared
  by the worktrees; missed inputs caught by an `strace` audit at each tag's clean run and a canary
  rerun of one skipped step per gate; inner keys where a step is long (Java's check per level, its
  judgment split from its runs; native-check per corpus); G1 the gate's cached executable,
  `go-build-full` dropped, javac's tool kept by its key; serial `--full` by default, then one heavy
  process at a time gate-wide; per-program limits in CPU time instead of wall time; `bin/gate --full
  --clean` in a fresh clone at each tag, its record committed.
- **The everyday `--full` after (§9).** A doc change: **227 minutes to about 1**. A repr/java change:
  about 260 to **about 118** with step keys alone, **about 61** with the inner keys. A j2g change:
  about 265 to **about 190** with step keys and shared builds, **about 111** with output cutoffs
  when the runtime's translation does not change, **75-85** with the heavy-process scheduler. The
  clean run at a tag: about 4.7-4.8 hours, serial, plus the audit's cost (to be measured, GT4).

## 1. Today

### 1.1 What `bin/gate` runs

`bin/gate` (368 lines) runs, one after another, `makefile`, `seed`, `stage0` and `go-build`, then
13 essential steps concurrently on the cached executables (`.tmp/arbace-go-gate/amd64/`), the
whole-program j2g runs among them one at a time (`J2G_LOCK`, `bin/j2g`). With `--full`, after
those, four chains (concurrent, or one after another with `GATE_FULL_SERIAL=1`, since REAP9):

| chain | steps, in order |
|---|---|
| go | `go-build-full` (`bin/arbace-go --build`, `--smoke`), `javac` (`javac-vendor check`, `build`, `verify`, `classes`), then the java chain beside the rest: `fixpoint`, `suite-aot`, `programs-full` |
| java (after javac) | `repr-java`, `repr-java-roundtrip`, `jrt-convert`, `java-fixtures`, `repr-java-parse`, `repr-java-front`, `repr-java-attr`, `repr-java-nojavac` (JN9f), `repr-java-platform` (JN10, stage 0), `java-check-full`; the essential `repr-java-closure` (JN10) |
| repr-go | `repr-go` (six round trips, `x509roots-vendor verify`, `check`), `repr-go-native`, `goi` (`annotations`, `test --gc`, `check --jobs 8`), `goi-aot` |
| repr-clojure | `repr-clojure` (`check`, `--suite`, `--roundtrip`) |

Every step is `step NAME CMD...` (`bin/gate` line 223): its log, status and seconds under
`.tmp/gate/`, which the gate removes first. There is no per-step time limit and no memory
measurement.

### 1.2 The hosts the steps run on

| host | what it is | identified by |
|---|---|---|
| stage 0 | `target/seed/amd64/arbace`, built from the seed by TamaGo's go every run (`bin/seed --build`) | the seed's and Go's pins; the checkout's tool namespaces that differ from the embedded ones load from the checkout |
| the gate's executables | `.tmp/arbace-go-gate/amd64/{arbace,arbace-tests,aot}` | `gate_key` (`bin/arbace-go` line 1024) |
| target/ | `go-build-full`'s `target/arbace-go/amd64/arbace` and `aot/`: javac's check and build (`J2G_GO_EXE`'s default), `java-check`'s compiled level (`JAVA_CHECK_AOT`'s default) | nothing: rebuilt each `--full` |
| javac's tool | `.tmp/gate-javac/arbace-javac`, copied from the javac step's build | `arbace_javac_key` (`bin/lib/javac-key.bash`), recorded beside it, not used to skip |
| the frozen JVM | the v4 jar | `test/oracle/frozen-jar.sha256` |
| outside the repository | TamaGo's go (`seed/goroot.sha256`), its `$GOROOT/test`, the JDK build tree (`jdk/javac/platform.sha256`), jdk26u at the platform's pin, the system JDK (`javac-vendor classes`' reference), python3 and rlwrap (the smoke test) | their pins, where there is one |

### 1.3 The caches that exist

Whole-step: only `go-build` (`gate_key`: the files of `arbace go overlay jdk x509roots bin/lib
test/java-fixtures`, the build's scripts, the pins, Go's version). Inside steps, keyed by what
they build from: diffcheck's program, `java-check --essential-compiled`'s program, the compiled
suite's program (`.tmp/clojure-tests/aot`), the programs' builds (`target/arbace-go/programs`),
repr/java's reads in Java's check (`.tmp/java-check/forms/KEY`, the sources, the options, the
reader's sources and the tool's key), its `:full` reads, repr/java's compiled reader
(`target/arbace-go/aot-reader`, `reader_key`), goi's gc references (`.tmp/goi-check`), the printed
packages (`.tmp/repr-go-print-cache`), Go's build cache. These are what made REAP9's runs 3 and 4
show `diffcheck` 0m42s, `suite-aot` 2m02s and `programs-full` 0m09s against 11m20s, 8m22s and
11m22s in run 1. No `--full` step is skipped as a whole: their inputs are not declared anywhere.

## 2. Measurements

### 2.1 REAP9's four full gates

Wall time per step (minutes:seconds). Runs 1 and 2 had the chains at once, 3 and 4
`GATE_FULL_SERIAL=1`; nothing else ran on the host (the journal, 2026-10-26 and 27). Run 1's
executables were built (`go-build` a miss), runs 3 and 4 had them cached.

| step | run 1 `9b46fb30` | run 2 `f75d89d3` | run 3 `c216272a` | run 4 `5cfb1f4a` |
|---|---:|---:|---:|---:|
| stage0 | 0:14 | 0:18 | 2:28 | 2:03 |
| go-build | 6:29 | 6:43 | 0:00 | 0:00 |
| go-smoke | 2:36 | 2:33 | 2:14 | 2:01 |
| suite-go | 3:13 | 3:11 | 2:30 | 2:09 |
| oracle-go | 1:12 | 1:12 | 1:12 | 1:09 |
| diffcheck | 11:20 | 12:09 | 0:42 | 0:32 |
| goi-check | 2:04 | 2:12 | 1:36 | 1:13 |
| goi-aot-essential | 1:42 | 1:55 | 1:17 | 1:13 |
| java-check | 0:51 | 1:05 | 0:51 | 0:40 |
| java-compiled | 5:10 | 5:40 | 0:28 | 0:21 |
| suite-aot-essential | 6:45 | 7:28 | 0:43 | 0:32 |
| programs | 3:38 | 4:04 | 0:02 | 0:02 |
| generated | 0:05 | 0:05 | 0:05 | 0:04 |
| j2g-edge | 2:19 | 2:16 | 1:36 | 1:19 |
| reap | 0:03 | 0:03 | 0:02 | 0:02 |
| go-build-full | 6:49 | 11:10 | 5:33 | 4:56 |
| javac | 17:10 | 23:09 | 12:49 | 12:07 |
| repr-java | 3:06 | 3:28 | 2:58 | 2:51 |
| repr-java-roundtrip | 14:38 F | 18:36 | 9:54 | 9:31 |
| jrt-convert | 3:47 | 6:23 | 4:33 | 3:43 |
| java-fixtures | 0:19 | 0:21 | 0:22 | 0:19 |
| repr-java-parse | 3:58 | 3:38 | 3:32 | 3:01 |
| repr-java-front | 7:32 | 10:03 | 7:33 | 6:55 |
| repr-java-attr | 13:58 | 17:51 | 10:57 | 9:30 |
| java-check-full | 79:23 F | 105:28 F | 72:23 F | 71:42 |
| fixpoint | 23:52 | 32:32 | 20:10 | 20:45 |
| suite-aot | 8:22 | 11:37 | 1:57 | 2:02 |
| programs-full | 11:22 | 11:26 | 0:10 | 0:09 |
| repr-go | 10:37 | 18:08 | 9:05 | 8:47 |
| repr-go-native | 63:42 | 65:24 F | 51:25 | 51:01 |
| goi | 7:52 | 14:10 F | 7:27 | 7:31 |
| goi-aot | 7:44 | 9:31 | 6:59 | 7:06 |
| repr-clojure | 1:33 | 1:36 | 0:54 | 0:52 |
| **the gate** | **168:44** | **219:17** | **234:03** | **227:17** |

F: failed. Run 1's two failures were real (12 round-trip references, 4 Java tests); run 2's three
were load (java-check-full's interpreted timeouts, repr-go-native killed for memory, one goi
timeout); run 3's was two new disagreements of Java's levels, recorded at `5cfb1f4a`.

The essential gate alone, its executables built (main's `.tmp/gate/`, 2026-10-27 07:53, seconds):
go-build 304, diffcheck 445, suite-aot-essential 300, java-compiled 234, programs 173, suite-go
146, go-smoke 128, j2g-edge 97, goi-aot-essential 95, goi-check 91, oracle-go 69, java-check 39,
stage0 14. The journal's essential runs on a miss: 15m56s, 16m02s, 25m37s, 37m05s (the last two
beside other agents' jobs).

### 2.2 The critical paths

Run 4, serial: the essential phase 4.2 minutes (stage 0, then the concurrent steps' longest,
suite-go), then the go chain 147.5 (go-build-full 4.9, javac 12.1, **the java chain 107.5**,
fixpoint 20.8, suite-aot 2.0, programs-full 0.2), the repr-go chain 74.4 (8.8 + 51.0 + 7.5 + 7.1),
repr-clojure 0.9: 227 minutes, the sum. Run 2, concurrent: the essential phase about 19 minutes
(go-build 6.7, then diffcheck's 12.2), then the go chain's go-build-full 11.2 and javac 23.2 and
the java chain 165.8 behind them: 219 minutes. The concurrent run's critical path is the java
chain, which concurrency slows (§2.3) and does not split: it was no faster than serial, and it
failed.

### 2.3 Load: the same steps concurrent and serial

Run 2 (chains at once) against run 4 (serial), the same sources but two small fixes:

| step | concurrent | serial | ratio |
|---|---:|---:|---:|
| go-build-full | 11:10 | 4:56 | 2.26 |
| repr-go | 18:08 | 8:47 | 2.06 |
| repr-java-roundtrip | 18:36 | 9:31 | 1.95 |
| javac | 23:09 | 12:07 | 1.91 |
| repr-java-attr | 17:51 | 9:30 | 1.88 |
| goi (failed) | 14:10 | 7:31 | 1.88 |
| repr-clojure | 1:36 | 0:52 | 1.85 |
| jrt-convert | 6:23 | 3:43 | 1.72 |
| fixpoint | 32:32 | 20:45 | 1.57 |
| suite-go | 3:11 | 2:09 | 1.48 |
| java-check-full (failed) | 105:28 | 71:42 | 1.47 |
| repr-java-front | 10:03 | 6:55 | 1.45 |
| goi-aot | 9:31 | 7:06 | 1.34 |
| repr-go-native (killed) | 65:24 | 51:01 | ≥1.28 |

A per-program wall limit set on a quiet host (goi's 10 s, Java's 20 s then 40 s) is crossed when
its program runs 1.5-2.3 times slower, which is what the trial's and run 2's timeouts were.

### 2.4 Inside the long steps

**`java-check-full`, run 4** (from the files it left in `.tmp/java-check/`): started 03:13:50; the
read's cache entries and the interpreted, classes and diagnostics levels until 03:35:11 (21.4
minutes); the compiled level's seven shards 03:35:24-04:20:25 (45.2 minutes); print until 04:25:00
(4.6); `--forms verify` until 04:25:28. One shard (s0, 500 tests): j2g's first round 80 s, its
second (the refused tests taken out) 72 s, the shard's build, then the tests run until 03:42:26:
**about 4.5 of a shard's 6.5-7 minutes run tests**, at 8 jobs, light in memory; the j2g rounds
(the runtime's 16,885 classes analyzed again in 34 s each time, `j2g1.log`) are the 20 GiB part.
Shards s4 and s5 took a third round (a Go error).

**`repr-go-native`, run 4** (`.tmp/repr-go/native-check.report.edn`, each corpus's `:wall-s`):

| corpora | dumps | wall s |
|---|---:|---:|
| `amd64`, `arm64`, `linux-amd64`, `linux-arm64` (std) | 1,519 | 577 |
| `tests` (std's tests) | 554 | 211 |
| `test`, `test-arm64`, `linux-test`, `linux-test-arm64` | 6,829 | 121 |
| the four `dirtest` and `linux-errtest` | 2,827 | 123 |
| **`cmd-linux-amd64`** | 105 | **595** |
| **`cmd-tamago-amd64`, `cmd-tamago-arm64`** | 210 | **1,175** |
| `goos-amd64`, `goos-arm64`, `box`, `purego`, `x509roots` | 231 | 96 |
| all 22 | 12,275 | 2,898 (48.3 min; the step 51.0) |

goi's checker (`:check-s`, summed over threads) is the largest part of every corpus: 2,464 s of
`cmd-linux-amd64`'s. The tamago configurations of the toolchain's tree and the box's corpora (31
minutes) are the parked sub-projects' (the user, 2026-10-26), whose trees do not change while
they are parked.

**`javac`, run 4**: `javac-vendor check` (j2g over javac's world on target/'s executable), `build`
(the tool: j2g over the same world with the compiled reader, Go's build; a first build before it
when the reader's key changed), `verify` (javac's 903 forms files read afresh, 136 s, the edge
recorded on the frozen JVM), `classes` (173 s).

**The fixpoint, run 4**: 20.8 minutes for G1, G2 and G3, about 7 each.

### 2.5 Memory (from the journal; no run here measured it)

| job | peak | source |
|---|---|---|
| a whole-program j2g (`bin/j2g --program`: builds, diffcheck, the compiled suite, the programs, Java's shards, javac's check and tool) | about 20 GiB (`GOMEMLIMIT=20GiB`, `GOGC=400`) | 2026-10-25, REAP8, REAP7; killed at 18 GB resident beside other jobs, 2026-10-23 |
| javac's tool build (its j2g) | about 20 GiB; three builds killed by the host's OOM killer, the fourth passed with `GOMEMLIMIT=16GiB` | 2026-10-25, JC5 |
| `repr-go-native` (one process) | 29.9 GB (GP4's run, 70m57s); killed at 21 GB beside others; passed alone with `GOMEMLIMIT=18GiB` | 2026-10-21, 2026-10-23, the trial 2026-10-26 |
| repr/java's jdk-corpus read on the tool (roundtrip, jrt-convert, front-check, attr-check) | 26.6 GB (JN4), about 30 GB one process (JN5) | 2026-10-21 |
| `attr-check --corpus all` | 29.4 GB (`GOGC=100`) | 2026-10-26, JN9d |
| `repr-java check --jdk` (68 modules) | 8.5 GB | 2026-10-22, JN6 |
| the frozen JVM's recordings (`j2g-edge`, javac's edge) | the jar's 12 GB heap | J2G-SPEC, `bin/j2g`'s header |
| the rest (suite-go's 12 processes, goi's and Java's 8 jobs, Go's builds of the program) | not recorded | — |

The host has 64 CPUs and 62 GB, no swap; cgroups are not mounted, so a step's peak can be had
from `wait4`'s `ru_maxrss` (the largest single descendant: busybox `time -v`) and a sampler of
`/proc`, not from `memory.peak`. Two of the heavy jobs at once (2 × 20-30 GB) is what the kernel
killed in run 2, the trial and JC5's builds.

### 2.6 How often what changes

Main's 185 first-parent commits from 2026-10-20 to `2e8629c7` (66 of them merges), classified by
the paths they touch:

| class | commits |
|---|---:|
| docs only (`doc/`, `CLAUDE.md`, `LICENSE.md`, `README.md`) | 94 |
| scripts or test data only (`bin/`, `test/`, `tools/`, the Makefile; not `gate_key`'s) | 13 |
| `gate_key`'s inputs (the executables rebuilt) | 78 |
| ... of those, with `gate_key` narrowed to what the shipped build reads (§4.2) | 70 |
| touching what javac's tool or the java chain reads | 50 |
| touching repr/go, goi or their data | 34 |
| touching `arbace/j2g` | 24 |
| touching `arbace/repr/java` | 31 |

Half of main's commits change nothing any step reads (the journal's and the agenda's entries);
those still cost a whole `--full`. Merges touch several areas at once: the inner keys (§4.6) and
output cutoffs (§4.2) are what keep a mixed merge from rerunning everything.

Key computation is cheap: hashing `gate_key`'s 2,571 files took 0.14 s here.

### 2.7 Not measured

Each step's peak memory and CPU time; the share of the java-check-full's 21.4 minutes that is
the read (its cache was partly warm in run 4); `strace`'s cost on the steps (GT4); a cold Go build
cache's cost on the clean run (the journal's one figure: javac's tool 1,006 s cold against 231 s
warm, JN5).

## 3. The waste

1. **Unchanged steps rerun.** No `--full` step has a key; a doc-only commit runs all of them
   (227 minutes). Of the steps a change does touch, many are long only because one input changed
   that a part of them reads: Java's check reruns its compiled level (45 minutes) when its
   classes file changes, though judging needs only the results.
2. **The same build three times.** `go-build`, `go-build-full` and the fixpoint's G1 are each
   `bin/arbace-go`'s `build` for amd64 by stage 0 from the same sources (`gate_build` calls `build`
   and `build_tests`; `fixpoint` G1 calls `build` with stage 0 as host). About 5 + 7 minutes of each
   `--full`, three 20 GiB j2g runs.
3. **javac's world translated twice.** `javac-vendor check` runs `bin/j2g --program` over javac's
   world to see that it translates; the tool build runs the same translation (with the reader)
   a minute later. The tool is rebuilt every `--full` though `arbace_javac_key` names what it is
   built from.
4. **`gate_key` too wide.** It hashes all of `arbace/`, `overlay/` and `jdk/`, but the shipped
   build embeds `arbace/` less repr/java, repr/haskell and repr/rust (`arbace/j2g/embed.ae`'s
   `excluded`), and does not read javac's forms (`jdk/javac/`, `overlay/jdk/javac/`) or the
   provenance files repr/java rewrites (`jdk/provenance.edn`, `test/java-fixtures/provenance.edn`,
   which name javac's tool's key). A repr/java change therefore rebuilds the executables and
   invalidates every check of them.
5. **Corpora of parked sub-projects.** `repr-go-native` reads the toolchain's tree for tamago/amd64
   and tamago/arm64 and the box's trees, 31 of its 48 minutes, every `--full`.
6. **Collisions.** The chains at once run up to four 20-30 GB processes (Java's shards, javac's
   tool, repr-go-native, the jdk-corpus reads) on 62 GB; the essential phase already serializes its
   whole-program j2g runs (`J2G_LOCK`), `--full` does not.
7. **Load-sensitive limits.** Wall-clock limits per program fail a correct program on a loaded
   host (§2.3).
8. **Stage 0 rebuilt every run** (`bin/seed --build`): 11-14 s warm, 2-2.5 minutes when Go's
   cache was trimmed in between (runs 3, 4), and a race with another script building the same
   `target/seed` (the journal's slip of 2026-10-26).

## 4. Keys and recorded passes

### 4.1 What a key covers

A step's key is a SHA-256 over: the step's name and command line; the gate's own logic (`bin/gate`,
the declarations, the planner); the content of every file its declared inputs name (paths and
directory globs under the checkout, hashed as `gate_key` hashes); the identities of the hosts it
runs on (§4.2); the pins of what lies outside the repository (`seed/goroot.sha256` for TamaGo's
go and `$GOROOT/test`, `jdk/javac/platform.sha256` for the JDK build tree and jdk26u,
`test/oracle/frozen-jar.sha256` for the frozen JVM, the system JDK's `release` file for the
reference javac, Go's `VERSION`); and the environment variables the step declares as inputs.
Hashing the files themselves (not git's trees) keeps a dirty checkout honest and costs well under
a second (§2.6). The key does not hold the commit: a commit that changes no input keeps every
pass, as `gate_key` keeps the executables today.

A key is computed before the step runs; when the store (§4.5) holds a pass of that step at that
key, the step is skipped and the summary prints `skipped  NAME (passed at KEY, COMMIT, DATE,
WHERE)`; else the step runs and, when it passes, its pass is recorded. A failure is never recorded:
a failing step runs again next time.

### 4.2 The executables as inputs

Most steps run on an executable the gate builds; how that executable enters a key decides how
much is skipped.

- **(a) Source keys.** The gate's executables stand for `gate_key`, narrowed to what the shipped
  build reads (§3.4); javac's tool for `arbace_javac_key`; stage 0 for the seed's and Go's pins.
  Simple and safe; but every change to an embedded namespace changes them, j2g's own included, so
  a j2g change reruns every check of the executable.
- **(b) The program's digest.** The hash of the Go module j2g and repr/go make (j2g's `prog/`
  tree, the overlay), less the version stamp (`*arbace-version*` names the commit), known after the
  build: an early cutoff, as Shake and Bazel have it. Two source trees that print the same program
  give the same digest: a comment in an excluded namespace, a change to a script the build does
  not run. It does not help a j2g change: j2g's own namespaces are compiled into the program
  (`aot_arbace_j2g_*`).
- **(c) Per-step package sets.** The digest of the program less the packages a step never loads:
  the suite, the oracle, goi's interpreted check and Java's interpreted level should never load
  `arbace.j2g.*`, nor repr/java's checks on javac's tool (expected, not yet observed: the audit's
  record of each step's loaded namespaces decides). A j2g change that
  leaves the runtime's and javac's translations alone (most j2g fixes are for constructs of the
  test programs) then reruns only the steps that run j2g. Sound only if those packages' `init` does
  nothing a step sees beyond registering loaders, and only with each step's package set checked:
  the audit (§4.4) can record the namespaces a step loads (`*loaded-libs*` at exit) as it records
  the files it opens.

### 4.3 Declaring inputs

Each step's declaration lists its command, its inputs (coarse directory globs: a whole namespace
tree, a whole `test/` subtree), its hosts, its pins, whether it is heavy and its measured peak, and
what it runs after. One table, `test/gate/steps.edn` (the Clojure reader's format), read by a
planner namespace on stage 0 (`test/gate/plan.ae`, as `bin/reap` reads `test/reap/cells.edn` with
`test/reap/main.ae`), which prints the plan (`bin/gate --plan`: each step, its key, run or skipped
and why). For example:

```clojure
{:name repr-go-native :chain :repr-go :after [repr-go]
 :cmd "bin/repr-go native-check --fresh"
 :inputs ["arbace/repr/go.ae" "arbace/repr/go/" "arbace/go.ae" "arbace/go/" "go/arbace/repr/"
          "tools/godump/" "test/repr/go/native-known.edn" "bin/repr-go" "bin/lib/repr-go/"
          "bin/lib/repr-go-host.bash" "tamago/" "box/" "x509roots/"]
 :hosts [:stage0] :pins ["seed/goroot.sha256"] :heavy true :mem-gib 30}
```

The alternatives: bash functions in `bin/gate` (no new reader, but the table hidden in code, not
printable as data), or a verb in each script (`bin/java-check --inputs LEVEL`: the owner declares,
but 20 scripts to change and no single view).

### 4.4 Catching a missed input

A declaration that misses an input makes a stale pass: the worst failure of a keyed gate,
silent. The ways to catch it:

- **(a) An audit run.** Each step run under `strace -f --seccomp-bpf -e trace=%file,execve` (the
  host has strace; `--seccomp-bpf` stops only on the traced calls, so Go programs run near full
  speed), the paths it opened or stat'ed normalized to the checkout's and the pinned roots', less
  what it wrote (`.tmp/`, `target/`), compared with its declaration: an undeclared read fails the
  audit and names the file. Directory reads (`openat` with `O_DIRECTORY`) count: a step that lists a
  directory depends on its set of files. Stage 0's tools compare each checkout namespace with the
  embedded copy, so they open them: the audit sees them (to be confirmed in GT4). Run at each tag's
  clean run (§7) and whenever a declaration changes (`bin/gate --audit STEP`).
- **(b) A sandbox.** Each step in `bwrap` (on the host) with only its declared inputs bound: an
  undeclared read fails loudly in the everyday run. Strong, but every system path, `/proc`, the
  frozen JVM's and the JDK's trees must be declared, and paths in messages change.
- **(c) The runtime's own trace.** Arbace's file natives (jrt) and Go's `os` (the overlay) record
  what an Arbace process opens; blind to bash, `go build`, the JVM and javac.
- **(d) A canary.** Each gate run also runs one skipped step anyway (the one whose pass is
  oldest), and fails if it does not pass: over a few weeks every pass is re-proved.
- **(e) The clean run.** A step that fails clean and passed keyed had a missed input; found late,
  at the tag.

### 4.5 Where the passes live

- **(a) A host-wide store outside git**: `ARBACE_GATE_STORE`, by default the main checkout's
  `.tmp/gate-pass/` (found from `git rev-parse --git-common-dir`), one record per step and key:
  the key, the commit, the worktree, the date, the seconds, the peak memory, the log's digest and a
  copy of the log. Shared by the worktrees: a branch's gate in `.tmp/worktrees/NAME` records passes
  that main's gate after a fast-forward or clean merge finds again (the merged tree's inputs are
  the branch's), so a merge's gate costs what main changed since the branch.
- **(b) Per checkout** (`.tmp/gate-pass/` of each): no sharing, no path questions.
- **(c) Committed** (`test/gate/passes.edn`): every pass a commit, conflicts at every merge, and a
  record that claims without proving.
- **(d) git notes** (`refs/notes/gate`): attached to commits, while passes belong to keys.
- **(e) The box's store** (S3's blobs and refs, `arbace-box --store DIR`): content-addressed, Arbace's
  own; the box is parked.

What is committed is the tag's clean run (§7): its record proves; the store only saves time.

### 4.6 Inner keys: where one step is long

A step key skips a step whose inputs are all unchanged; a long step with many inputs reruns whole
for any one of them. Java's check, native-check and repr/java's three tree checks hold 63% of the
serial run (142 of 227 minutes):

- **Java's check by level.** `read` keyed by the tool and the corpus (its per-test cache exists);
  `interp` by the read's output (the forms' digest) and the gate's executable; `compiled` per shard
  by its tests' forms, the compiled namespaces and j2g; `classes` and `diagnostics` by javac's part
  of the tool; `print` by repr/java's printer and the forms. And the judgment split from the
  runs: the references, the classes and the known files (`check-LEVEL.edn`, `divergences.edn`,
  `levels-known.edn`) judge cached results in seconds, so editing a class reruns nothing.
- **native-check per corpus**, each keyed by the reader, goi's checker and the corpus's tree.
- **repr/java's checks per corpus** (parse, front, attr: samples, baseline, jdk, javac, jdk26u).

Where an inner key takes an output as input (the forms' digest), it is an early cutoff: a reader
change that reads every test to the same forms skips the interpreted and compiled levels.

## 5. Builds shared

- **G1 and the fresh build.** The gate's cached executable is `build` for amd64 by stage 0 from
  the sources `gate_key` hashes: it is a G1. The fixpoint takes it as G1 (copied into
  `target/arbace-go/fixpoint/g1`) and builds only G2 and G3; `go-build-full` goes, its smoke test
  being the essential `go-smoke`; its consumers (`javac-vendor check`'s and `build`'s j2g host,
  Java's compiled level's `JAVA_CHECK_AOT`) point at the gate's cache. Saves about 12 minutes and
  two 20 GiB runs per `--full`. A cached G1 carries an older commit's stamp, so "G1 = G2 byte for
  byte" may be reported false where it would hold; only G2 = G3 is required, and the clean run
  (§7) builds G1 fresh.
- **javac's tool once per key.** Built when `arbace_javac_key` has no tool beside it (kept in
  `.tmp/gate-javac/` by key, across gates), every Java step on it; `javac-vendor check`'s verdict
  (status 0, no class failing its analysis) read from the tool build's own j2g report rather than a
  second translation. repr/java's compiled reader keeps its first build only when its `reader_key`
  changes, as now.
- **Stage 0 by its pins.** `bin/seed --build` skips Go's build when `target/seed/` holds an
  executable recorded with the seed's and Go's pins (the clean run builds it).

## 6. Scheduling and memory

### 6.1 One heavy process at a time

The heavy processes are each one OS process of 20-30 GB: a whole-program j2g, repr-go-native's
reader, repr/java's jdk-corpus reads on the tool, the frozen JVM's recordings (12 GB). Two at once
on 62 GB is what the kernel killed. The rest (the suites' runs, goi's and Java's programs, the
round trips' builds) are light, though CPU-hungry.

- **(a) Serial by default.** `GATE_FULL_SERIAL`'s behaviour the default (`GATE_FULL_PARALLEL=1` to
  opt in), the essential phase concurrent as now. One line; with the keys, the everyday `--full`
  runs a few steps, and the clean run wants a quiet host anyway (§7).
- **(b) One heavy process gate-wide.** `J2G_LOCK` generalized (`ARBACE_HEAVY_LOCK`), taken by
  `bin/j2g`, repr-go's native reader, repr/java's corpus reads and the frozen JVM's recordings
  around the heavy process only, everything else concurrent. Java's shards then pipeline: shard
  *k+1*'s j2g while shard *k*'s 4.5 minutes of tests run.
- **(c) A memory budget.** A scheduler admitting steps while their declared peaks sum under the
  host's memory less a reserve; needs every peak measured and kept current.

With other agents on the host, the gate's heavy processes also go through the host's slot
command when one is given (`GATE_HEAVY_CMD`, as `JAVA_CHECK_HEAVY` does for Java's shards).

### 6.2 Memory measured per step

Each step run under busybox `time -v` (the host has it as `/usr/bin/time`): its wall and CPU
seconds and its largest process's peak RSS in `.tmp/gate/NAME.mem` and in the pass's record; a
sampler every 5 s writes `MemAvailable` and the gate's processes' RSS to `.tmp/gate/mem.tsv`, the
host's total during the run. The clean run's peaks go into the declarations (`:mem-gib`). Later,
with cgroup v2 mounted, a cgroup per step gives `memory.peak` exactly and `memory.max` makes the
kernel kill the step that overran, not whichever process it picks.

## 7. The clean run at a tag

A tag claims that the record reproduces. The everyday gate's caches and passes say only that the
steps passed at some time on some inputs; the claim needs a run from nothing.

| | everyday `bin/gate --full` | `bin/gate --full --clean` at a tag |
|---|---|---|
| checkout | the working one (a worktree or main) | a fresh `git clone --shared` of the commit in `.tmp/gate-clean/SHA` |
| passes | read and written | not read; written as `:clean` |
| caches | kept (`.tmp/`, `target/`, Go's cache, the print cache) | the clone's own empty `.tmp/` and `target/`, `GOCACHE` its own empty directory |
| builds | stage 0, the executables, the tool by key | stage 0 from the seed, G1, the tool: all fresh |
| order | serial or the heavy lock | serial, nothing else on the host |
| the audit | when a declaration changes | every step (§4.4 (a)) |
| corpora | the everyday ones | all of them (§11, GTS19's) |
| record | the store | `test/gate/clean-TAG.edn` (each step's key, status, seconds, peak), committed with the tag's journal entry; its quiet times calibrate the limits (§8) |

What a clone cannot make fresh is pinned and checked by the steps that use it: TamaGo's go
(`seed/goroot.sha256`), the JDK build tree (`jdk/javac/platform.sha256`), the frozen jar
(`test/oracle/frozen-jar.sha256`); the system JDK is the reference javac, named by its version.
A fresh path also exposes path-dependent results (run 1's `UserDirChangedTest` failed in main's
checkout only).

## 8. Timeouts

The limits that failed were per program: goi's 10 s (`test/goi/timeouts.txt` for the slow ones),
Java's 20 s retried at 40 s; steps have none.

- **(a) CPU time, a wall cap, a quiet retry.** Each program's limit as CPU seconds (`ulimit -t` in
  the action's shell: the kernel counts all of a Go process's threads), with a wall cap at four
  times the limit for a program blocked without spending CPU; the quiet CPU time recorded beside
  each reference so a tight limit is visible; a timeout retried once at the step's end, alone. CPU
  time barely moves with load (§2.3's slowdowns are waiting for a CPU), so a correct program does
  not time out because the host is busy.
- **(b) Wall limits scaled by load**: the limit multiplied by the 1-minute load average over the
  CPUs (clamped 1-4) at the action's start. Simple; the load average lags a minute and does not
  see memory stalls.
- **(c) A calibration**: a fixed benchmark timed at the gate's start against its quiet time, the
  limits scaled by the ratio. Once per run; misses load that comes later.
- **(d) Unchanged**, relying on serial runs.

And per step a budget, not a limit: three times the clean run's time, a warning in the summary
(a hang shows as a step far over its budget), no kill.

## 9. Estimates

Minutes on a quiet host with Go's cache warm, from run 4's step times (§2.1, §2.4), the essential
phase on a miss as §2.1's. Columns cumulative: **T0** today (serial); **T1** step keys (GTS2-GTS7,
narrowed `gate_key`), shared builds (GTS10-GTS12), Java's judgment split (GTS9's half); **T2** inner
keys and output cutoffs (GTS9, GTS4 (b)-(c)); **T3** the heavy-process scheduler (GTS13 (b)).

| change | T0 | T1 | T2 | T3 |
|---|---:|---:|---:|---:|
| docs only | 227 | 1 | 1 | 1 |
| a classes or known file (`test/java/divergences.edn`) | 227 | 74 | 2 | 2 |
| repr/java (`arbace/repr/java/`, the provenance rewritten) | 260 | 118 | 61 | 50-55 |
| j2g, the runtime's and javac's translations unchanged | 265 | 190 | 111 | 75-85 |
| j2g with the translations changed, or the runtime (`arbace/lang/`, `go/arbace/jrt`) | 265 | 190 | 185 | 110-120 |

How they are made:

- **Docs only.** T0: the full chains always run (run 4: 4.2 + 223). T1: every key unchanged; what
  runs is the makefile check, the seed's hash, stage 0 by its pins, the keys and `bin/reap`.
- **A classes file.** T1 reruns `java-check` (1) and all of `java-check-full` (71.7) since the file
  is its input; T2 judges the cached results.
- **repr/java.** T0: `gate_key` changes (the provenance files are under `jdk/`): the essential
  phase on a miss (about 20), all of `--full` (223), the compiled suite's and the programs' caches
  missing (+17). T1: the narrowed key keeps the executables, the essential steps skip; javac's tool
  rebuilt with the reader's first build (about 9.6 without the duplicate check), the java chain's
  seven steps (35.8) and all of `java-check-full` (71.7); the fixpoint, the repr-go chain, the
  compiled suite and the programs skip. T2: Java's check reruns the read (about 10, estimated) and
  print (4.6) and the forms' verify; the forms unchanged, interp and compiled skip; classes and
  diagnostics skip on javac's part of the tool. T3: the lights (the suite on the frozen JVM, the
  print level, javac's classes) beside the heavy reads.
- **j2g.** T0: the essential phase on a miss (about 25: the rebuild and four j2g-locked steps),
  `--full`, the caches' misses (+17). T1: everything that runs on the executable or the tool reruns;
  the repr-go chain's reader and native check (59.8) and repr/clojure skip; less the shared builds
  (−4.9, −6.9, −2.5): 25 + javac 9.6 + the java chain 35.8 + Java's check 71.7 + the fixpoint 13.9 +
  the compiled suite 8.4 + the programs 11.4 + goi 7.5 + goi's AOT 7.1. T2, translations unchanged:
  only what runs j2g reruns: the essential phase's j2g steps (about 25), the tool's builds (about 7),
  the fixpoint (13.9), the compiled suite (8.4), the programs (11.4), Java's compiled level (45.2).
  T3: the j2g rounds are the heavy part (about 70 summed); the shards' test runs, the compiled
  suite's run and the programs' runs overlap them.
- **j2g with the translations changed, or the runtime.** Everything that runs an executable or the
  tool reruns; only repr/go's and repr/clojure's checks on stage 0 skip (the runtime's sources are
  not among the tools' checkout namespaces), and T2's cutoffs find little to cut.

**The clean run** (§7): run 4 plus what its caches saved (the executables 6.5, diffcheck 10, the
essential compiled programs 14, the compiled suite 6.4, the programs 11.2), plus a cold Go cache
(15-30, from JN5's one figure), less the shared builds (−14): **about 280-290 minutes**, serial,
plus the audit's cost (to be measured; `strace --seccomp-bpf` on file calls, probably 5-20%).
With GTS19 (a) the everyday `repr-go-native` loses its 31 minutes of parked corpora; the clean run
keeps them.

## 10. Plan (GT1-GT7)

Estimates in working days, as the repository's surveys give them.

| milestone | content | exit criteria | days | depends on |
|---|---|---|---:|---|
| **GT1** measured | `step` records wall and CPU seconds and peak RSS (busybox `time -v`), the 5 s memory sampler, the summary prints them | a gate run's `.tmp/gate/*.mem` and `mem.tsv` | 0.5 | — |
| **GT2** keyed steps | `test/gate/steps.edn` (every step, essential and `--full`), the planner `test/gate/plan.ae` on stage 0, the store (GTS6), `bin/gate --plan`, skipped steps in the summary; `gate_key` narrowed (GTS5) | a doc-only commit's `--full` in about a minute; `--plan` names each step's inputs and decision | 2-3 | GT1 |
| **GT3** shared builds | G1 the gate's executable, `go-build-full` gone, javac's tool by key with its check folded, stage 0 by its pins | a `--full` builds the program twice (G2, G3) and javac's world once | 1 | — |
| **GT4** the audit | `bin/gate --audit [STEP]` under strace, the declarations completed from it; the canary rerun | every step audited once, no undeclared read; its cost measured | 1-2 | GT2 |
| **GT5** inner keys | Java's check per level with its judgment split; native-check and repr/java's checks per corpus; the program's digest and the per-step package sets (GTS4 (b), (c)), with the audit's loaded-namespaces record | a classes-file change reruns nothing; a j2g change that leaves the translations alone reruns only j2g's steps | 2-3 | GT2, GT4 |
| **GT6** scheduling and limits | serial by default, `ARBACE_HEAVY_LOCK` gate-wide, `GATE_HEAVY_CMD`; per-program CPU-time limits with wall caps and the quiet retry (goi, Java, the suite, the oracle); per-step budgets | a concurrent `--full` with no OOM kill and no timeout on a loaded host | 1-2 | GT1 |
| **GT7** the clean run | `bin/gate --full --clean` (the clone, empty caches, the audit, the record); run at `arbace-reaps-3-crops-v2`'s tag | `test/gate/clean-arbace-reaps-3-crops-v2.edn` committed, every step passing | 0.5 + the run (about 5 h) | GT1-GT4 |


**Note beside GT7 (2026-11-02; GT8's first item when a GT8 section is written): C's corpus `torture-execute-mirror` collapsed** (the user's
decision, VM report 156; doc/C23-SURVEY.md, "Decided (the user, 2026-11-02): collapse `torture-execute-mirror`"): its 1,531 files byte-identical
to `torture-execute`'s are gone from it, 101 left (`test/c/corpora.edn`'s `:files`, checked against the rule by every listing and
`bin/repr-c corpus-dedup --check`); the steps' `torture-execute-mirror` parts of c-check, c-aot, c-annotations, c-tokens, c-parse and
c-roundtrip stay, about 6% of their former size.

**Total.** 8-12 days; the recommended first part (GT1, GT2, GT3, GT6's serial default and
limits, GT7) 5-7. GT2 and GT3 touch only `bin/gate`, `bin/arbace-go`, `bin/seed`, `bin/javac-vendor`
and new files under `test/gate/`; GT5 touches `bin/java-check`, `bin/repr-go` and `bin/repr-java`,
whose owners (JC4b, JN9e) run in the same milestone: GT5 after their merges. Nothing here changes
shipped code: no re-seed.

## 11. Proposals (GTS1-GTS20)

- **GTS1 Names.**
  - Options: (a) the milestones GT1-GTn, the proposals GTS1-GTSn, this file
    `doc/GATE-SURVEY.md`; (b) the gate's milestones as `arbace-reaps-3-crops-v2`'s own (V2-1...).
  - *Recommended: (a)*: unused names, and the gate's work outlives this milestone.
- **GTS2 What a key covers.**
  - Options: (a) the step's name and command line, the gate's logic, the declared files' content,
    the hosts' identities, the external pins, the declared environment (§4.1); (b) the commit (any
    commit reruns everything: today, but per step); (c) git's tree hashes of the declared paths.
  - *Recommended: (a)*: content keys skip doc commits and survive merges; hashing costs under a
    second (§2.6); (c) is no faster at this size and blind to a dirty tree.
- **GTS3 Where inputs are declared.**
  - Options: (a) one table `test/gate/steps.edn`, read by a planner on stage 0 (`bin/gate --plan`);
    (b) bash functions in `bin/gate`; (c) an `--inputs` verb in each script.
  - *Recommended: (a)*: data in the reader's format, printable and checkable, as `bin/reap`'s
    cells are; (c) later for the scripts whose inputs change often.
- **GTS4 The executables in keys.**
  - Options: (a) source keys (§4.2 (a)); (b) the program's digest less its stamp, an early cutoff;
    (c) per-step package sets, the audit checking each step's loaded namespaces.
  - *Recommended: (a) in GT2, then (b) and (c) in GT5*: (a) is sound at once; (c) is what makes a
    j2g change cheap (§9: 190 to 111 minutes), and needs the audit's record to be trusted.
- **GTS5 `gate_key` narrowed.**
  - Options: (a) to what the shipped build reads: `arbace/` less j2g's embed exclusions
    (repr/java, repr/haskell, repr/rust), `jdk/` less `jdk/javac/` and the provenance files,
    `overlay/` less `overlay/jdk/javac/`, `test/java-fixtures/` less its provenance; the audit
    confirming; (b) unchanged.
  - *Recommended: (a)*: a repr/java change then keeps the executables (§9: the essential phase
    from about 20 minutes to about 1); the exclusions are the build's own list.
- **GTS6 Where passes live.**
  - Options: (a) a host-wide store outside git (`ARBACE_GATE_STORE`, default the main checkout's
    `.tmp/gate-pass/`), shared by the worktrees; (b) per checkout; (c) committed; (d) git notes;
    (e) the box's store.
  - *Recommended: (a)*: a merge's gate finds its branch's passes; the store only saves time, the
    tag's committed clean run proves (§7). Its risk, a path-dependent pass reused at another path,
    is what the clean run in a fresh clone catches.
- **GTS7 What a pass holds and how a skip shows.**
  - Options: (a) the key, the commit, the worktree, the date, the seconds, the peak, the log's
    digest and a copy of the log; the summary's `skipped NAME (passed at ...)`; `bin/gate --plan`
    and `--why STEP`; (b) the key alone.
  - *Recommended: (a)*: a skipped step's last log stays one command away; the times feed the
    budgets (GTS17).
- **GTS8 Catching a missed input.**
  - Options: (a) the strace audit at each clean run and on a declaration's change, with the canary
    (one skipped step rerun per gate, the oldest pass) and the clean run as the last net; (b) a
    bwrap sandbox per step; (c) the runtime's own trace; (d) the clean run alone.
  - *Recommended: (a)*: it names the missed file, costs nothing every day, and the canary
    re-proves every pass over a few weeks; (b) breaks on every system path.
- **GTS9 Inner keys.**
  - Options: (a) Java's check per level with the judgment split from the runs, native-check and
    repr/java's checks per corpus (§4.6); (b) the judgment split alone; (c) step keys only.
  - *Recommended: (a)*: those steps are 63% of the serial run; (b) is the cheap half
    (a classes edit from 74 minutes to 2).
- **GTS10 G1 and the fresh build.**
  - Options: (a) G1 the gate's cached executable, `go-build-full` dropped, its consumers on the
    gate's cache; (b) G1 built first in the go chain and used by the rest, `go-build-full` dropped;
    (c) unchanged.
  - *Recommended: (a)*: the gate's build is a G1 by construction (§5); about 12 minutes and two
    20 GiB runs saved per `--full`; the clean run keeps G1 fresh.
- **GTS11 javac's tool.**
  - Options: (a) built once per `arbace_javac_key`, kept across gates, `javac-vendor check` read
    from the tool build's j2g report; (b) once per gate with the check folded; (c) unchanged.
  - *Recommended: (a)*: the key exists already and names the tool in the provenance files; a
    change outside its inputs (repr/go's, a test's) no longer costs its 12 minutes.
- **GTS12 Stage 0.**
  - Options: (a) kept by the seed's and Go's pins (`bin/seed --build` skips Go's build when
    `target/seed/` records them), the clean run building it; (b) unchanged.
  - *Recommended: (a)*: up to 2.5 minutes a run and the race on `target/seed` (2026-10-26's slip).
- **GTS13 Scheduling.**
  - Options: (a) serial `--full` by default, the essential phase concurrent as now; (b) one heavy
    process at a time gate-wide (`ARBACE_HEAVY_LOCK`), the rest concurrent, Java's shards
    pipelined; (c) a memory budget from measured peaks.
  - *Recommended: (a) now, (b) in GT6 once GT1 has measured the lights*: (a) is one line and safe;
    with keys the everyday `--full` is short; (b) takes a third off a large change's run (§9's T3);
    (c) needs every peak current.
- **GTS14 Other agents' heavy jobs.**
  - Options: (a) the gate's heavy processes through the host's slot command when given
    (`GATE_HEAVY_CMD`); (b) none: the gate assumes a quiet host.
  - *Recommended: (a)*: worktrees' gates run beside other agents every day; `JAVA_CHECK_HEAVY`
    already does it for Java's shards.
- **GTS15 Memory per step.**
  - Options: (a) busybox `time -v` per step and a 5 s sampler of the host's memory and the gate's
    processes, the peaks in the passes and, from the clean run, the declarations; (b) a cgroup v2
    per step (`memory.peak`, `memory.max`), cgroup2 mounted first; (c) none.
  - *Recommended: (a)*: nothing to install; (b) when the host's cgroups are set up, for the kill
    that hits the overrunning step.
- **GTS16 Per-program limits.**
  - Options: (a) CPU-time limits with a wall cap and a quiet retry at the step's end, the quiet CPU
    time recorded beside the references; (b) wall limits scaled by the load average; (c) a
    calibration benchmark at the gate's start; (d) unchanged.
  - *Recommended: (a)*: CPU time is what a quiet run measures and load does not inflate; the cap
    still catches a hang; the retry covers what CPU time misses (memory stalls).
- **GTS17 Per-step budgets.**
  - Options: (a) three times the clean run's time, a warning in the summary; (b) a hard step
    timeout; (c) none.
  - *Recommended: (a)*: a hang becomes visible without a new way to fail under load.
- **GTS18 The clean run at a tag.**
  - Options: (a) `bin/gate --full --clean`: a fresh shared clone of the commit, empty caches and
    `GOCACHE`, passes not read, serial, every step audited, all corpora, the record
    `test/gate/clean-TAG.edn` committed with the tag's journal entry; (b) the same in the main
    checkout with its caches removed; (c) as REAP9 (serial, main's caches).
  - *Recommended: (a)*: the only run whose pass says the record reproduces from the commit alone;
    a fresh path catches path-dependent results; its times and peaks calibrate GTS13, GTS16, GTS17.
- **GTS19 native-check's corpora.**
  - Options: (a) per-corpus keys, and the tamago configurations of the toolchain's tree and the
    box's corpora (31 minutes) at the clean run only while those sub-projects are parked,
    `cmd-linux-amd64` kept everyday; (b) per-corpus keys only; (c) unchanged.
  - *Recommended: (a)*: the parked trees do not change, and a change to the reader or the checker
    is exercised by the same code on `cmd-linux-amd64`; the tag's record keeps Go's read cell's
    full count.
- **GTS20 The merge policy after.**
  - Options: (a) `bin/gate --full` at every merge to main, the essential gate the quick check in
    worktrees; (b) today's rule (essential per merge, `--full` when the listed areas change), keyed;
    (c) `--full` only at tags.
  - *Recommended: (a), once GT2-GT5 are in*: a merge then costs what it touches (§9), and the
    hand-kept list of areas that call for `--full` (CLAUDE.md's gate paragraph), which a merge can
    miss, goes.

## 12. Risks

- **A stale pass.** A missed input skips a step that would fail. Mitigated by GTS8's audit and
  canary and by the clean run; until GT4 has audited a step, its declaration can be wider than
  needed (whole trees), which costs skips, not soundness.
- **Shared passes across paths.** Some results depend on the checkout's path (run 1's
  `UserDirChangedTest`); a pass in a worktree reused in main may not hold there. The clean run's
  fresh path exposes them; a step known to be path-dependent declares the root as an input.
- **Output cutoffs' soundness** (GTS4 (b), (c)): the version stamp must be the only commit-bound
  byte, and a package left out of a step's set must not act in its `init`. Both are checked before
  they are trusted (GT5 with the audit).
- **The planner on stage 0.** A planner bug skips or reruns wrongly; stage 0 is built from the
  pinned seed, so the planner's code is evaluated from the checkout, as `bin/reap`'s is. `--clean`
  does not consult it for skipping.
- **Serial by default is slower on a large change** (§9's T2 against T3) until GT6's lock; the
  everyday run is short either way.
- **The audit's cost and noise** (strace on 64 threads, `stat`s of the Go cache): unmeasured; GT4
  measures it and filters the toolchain's own paths by the pins.

## 13. Sources

- `bin/gate` at `2e8629c7` (the steps, lines 223-365); `bin/arbace-go` (`gate_key`, `gate_build`,
  `build`, `build_java`, `reader_key`, `fixpoint`); `bin/lib/gocache.bash`; `bin/lib/javac-key.bash`;
  `bin/j2g` (`J2G_LOCK`, `GOMEMLIMIT`); `bin/java-check` (its levels and caches); `bin/javac-vendor`
  (its verbs); `bin/repr-go` (`native_corpora`, `native_check`); `bin/seed` (`--build`);
  `arbace/j2g/embed.ae` (`excluded`).
- REAP9's full gates' summaries: main's `.tmp/gate-reap9-full.log` (`9b46fb30`),
  `-full2.log` (`f75d89d3`), `-full3.log` (`c216272a`), `-full4.log` (`5cfb1f4a`); the files run 4
  left in `.tmp/java-check/` (`j2g/s0`-`s6`, `forms/`, the results' times) and
  `.tmp/repr-go/native-check.report.edn` (per-corpus `:times`); the essential gate's
  `.tmp/gate/*.secs` of 2026-10-27 07:53.
- doc/JOURNAL.md at the tag `arbace-reaps-3-crops-v1`: 2026-10-21 (JN4, JN5, GP4: the peaks),
  2026-10-22 (JN6), 2026-10-23 (the full gate's OOM kills), 2026-10-25 (REAP7b and JC5: the tool
  builds killed), 2026-10-26 (the gate made efficient; the trial; the final re-seed; REAP9's runs),
  2026-10-27 (REAP9, `GATE_FULL_SERIAL`, the clean run).
- `git log --first-parent --since=2026-10-20 main` at `2e8629c7` (§2.6).
- Prior art for the ideas, not vendored: early cutoff and content keys as in Shake (Mitchell,
  "Shake before building", ICFP 2012; Mokhov, Mitchell and Peyton Jones, "Build systems à la
  carte", ICFP 2018) and Bazel's action cache; strace's `--seccomp-bpf` (strace 5.3).

## Decided (2026-10-27): GTS1-GTS20

The user decided every proposal as recommended: GTS1 (a), GTS2 (a), GTS3 (a), GTS4 (a), then (b) and (c) in
GT5, GTS5-GTS12 (a), GTS13 (a) now and (b) in GT6, GTS14-GTS20 (a). The order: GT1-GT3 first (the measure,
the keyed steps, the shared builds), then GT4 and GT6, GT5 after JC4b and JN9e merge (it changes
`bin/java-check`, `bin/repr-java` and `bin/repr-go`), GT7 at `arbace-reaps-3-crops-v2`'s tag.

## As built: GT1-GT3 (2026-10-27)

Branch `gate-gt1-3`, from main `fb2610fa`, main merged at `7ff11474` (v2-small-a). The decided proposals
GTS2 (a), GTS3 (a), GTS4 (a), GTS5 (a), GTS6 (a), GTS7 (a), GTS10 (a), GTS11 (a), GTS12 (a), GTS13 (a)
and GTS15 (a) are built; GT4 (the audit, the canary), GT5 (inner keys), GT6's lock and limits and GT7 (the
clean run) are not.

**GT1, measured.** Every step runs under busybox `time -v -o .tmp/gate/NAME.time`; `NAME.mem` holds its wall
and CPU seconds (user + system of the step and its waited-for descendants) and its largest process's peak
RSS (`wait4`'s `ru_maxrss`), and, from the sampler, the peak of its process tree's summed RSS. The sampler,
a loop of `bin/gate` every 5 s, reads `/proc/meminfo` and `/proc/*/stat` (no `ps`) and appends to
`.tmp/gate/mem.tsv` the lines `TIME WHAT KIB`: the host's `MemAvailable`, the gate's whole process tree, and
each running step's tree (the step's PID in `NAME.pid` while it runs). The summary prints each step as
`ok NAME (wall, cpu C, peak P GiB (tree T GiB))`, then the gate's largest tree and the host's lowest
`MemAvailable`.

**GT2, keyed steps.**

- *The table*, `test/gate/steps.edn` (the Clojure reader's format): `:groups` (named input lists:
  `:lib` bin/lib's top-level scripts; `:tools` the checkout's namespaces a tool loads instead of its embedded
  copy, `arbace/` less the runtime's Java forms and the namespaces no executable embeds; `:build`, `:repr-go`,
  `:goi`, `:java`, `:repr-java`, `:suite`) and `:steps`, 37 of them in the order they run: 3 `:pre`
  (`makefile`, `seed`, `stage0`: always run, before the plan), 1 build of the essential phase (`go-build`),
  13 essential checks, 20 of `--full` (the build `javac-tool` and 19 checks). A step: `:name`, `:phase`,
  `:kind` (`:check`, keyed; `:build`, run when needed; `:always`), `:chain` and `:start-after` (the concurrent
  order), `:needs`, `:cmd` (run by `bash -c` with `GATE_CACHE`, `GATE_EXE`, `GATE_TESTS`, `GATE_JAVAC_DIR`,
  `GATE_JAVAC`, `GATE_JOBS`), `:hosts`, `:inputs` (`dir/`, globs with `*` and `**`, files, group keywords,
  `!` to take files back out; the last matching rule wins), `:pins`, `:env`, `:heavy`, `:mem-gib`,
  `:summary` (the summary's regex and line count). The commands are the table's: `bin/gate` holds none but
  the three `:pre` steps' (the planner runs on stage 0, which they make).
- *The key* (GTS2 (a)): the SHA-256 of the step's *material*, one line per input: `step NAME`; `decl` (the
  step's declaration printed as a sorted map, less `:doc`, `:summary` and `:mem-gib`); `logic` (the digests
  of `bin/gate` and `test/gate/plan.ae`); `host H ID` per host; `pin SHA PATH`; `env X=V` (or `unset`);
  `file SHA PATH` per selected file. Never the commit. The files' digests come from one table bash makes
  per run, `.tmp/gate/files.sha256` (`find` over the checkout but `.git`, `.tmp`, `target`, `.claude`, then
  `sha256sum`: 7,820 files in 0.1 s), so a dirty tree keys as it is. The hosts' identities, in
  `.tmp/gate/hosts.edn`: `:gate` (`bin/arbace-go --gate-key`), `:javac` (`arbace_javac_key`), `:stage0` (the
  seed's and Go's pins), `:frozen` (the jar's pin), `:jdk` (the system JDK's `release` file, the reference
  javac), `:go` (TamaGo's `VERSION`).
- *The planner*, `gate.plan` (`test/gate/plan.ae`) on stage 0 (`arbace_tool -p test`, as `bin/reap`), 1.4 s
  for the 37 steps: each check's material and key, `.tmp/gate/plan/NAME.inputs`; the store looked up; the
  builds marked needed when a check that runs needs them (transitively); `plan.tsv` for bash (name,
  decision, key, phase, chain, needs, start-after, summary, why, command) and the plan printed: each step
  `always`, `build`, `run`, `skip` or `-` (not needed), and why: `never passed`; `changed since the pass at
  KEY (DATE): FILES...` (the material's lines that differ from the latest pass's, by subject: a path, `host
  javac`, `env X`, `decl`); `passed at KEY, COMMIT, DATE, WORKTREE`.
- *The store* (GTS6 (a), GTS7 (a)): `ARBACE_GATE_STORE`, default the main checkout's `.tmp/gate-pass/` (from
  `git rev-parse --git-common-dir`), shared by the worktrees; per pass `STORE/NAME/KEY.edn` (`{:step :key
  :commit :dirty :worktree :date :secs :cpu-s :maxrss-kib :tree-peak-kib :log-sha256}`), `KEY.log` (the
  log) and `KEY.inputs` (the material, which `--why` and the plan's reasons diff against). Written by bash
  after a check passes (the record by `mv`, atomic); a failure is never recorded.
- *`bin/gate`*: `[--full] [--rerun]` (`--rerun`: every check runs and records), `[--full] --plan` (into
  `.tmp/gate-plan/`, a running gate's logs untouched), `--why STEP` (the material but its files, the passes,
  every line changed since the latest one). Skipped: `skipped NAME (passed at KEY, COMMIT, DATE, WORKTREE)`;
  a build not needed: `- NAME (not needed: ...)`; a check whose `:needs` did not pass: `FAILED NAME (not run:
  X did not pass)`. `GATE_STEPS` names another table (the gate's own tests: a toy table of `sleep`s, a
  failing step, a `:needs` and a `:start-after` exercised the executor before the real runs).
- *`gate_key` narrowed* (GTS5 (a)): `arbace/` less repr/java, repr/haskell and repr/rust
  (`arbace_embedded_sources`, `bin/lib/version.bash`), `jdk/` less `jdk/javac/` and `jdk/provenance.edn`,
  `overlay/` less `overlay/jdk/javac/`, `test/java-fixtures/` less its provenance, `bin/lib` less the check
  scripts of repr/java, repr/haskell and repr/rust. The compiled namespaces' key follows it (`arbace_aot_key`:
  the runtime key and the embedded sources; `bin/java-check --essential-compiled` reads the same function),
  `reader_key` names repr/java's sources itself, and `arbace_runtime_key` leaves `jdk/provenance.edn` out
  too: with it in, a rewritten provenance kept the gate's executables (`gate_key` unchanged) but made their
  runtime "not the checkout's", and `java-check-full` refused their compiled namespaces (found by the second
  `--full` attempt, below).
- *The provenance files* are inputs of the verify that compares them alone (`javac-verify`,
  `jrt-convert`, `java-fixtures`; `test/java/forms/provenance.edn` of `java-check-full`'s `--forms verify`),
  not of the other steps: repr/java's every change rewrites them.

**GT3, shared builds.**

- *G1 the gate's build* (GTS10 (a)): `--gate-build` keeps j2g's program (`amd64/j2g`) and the version map
  (`version.edn`) beside the executables; `bin/arbace-go --fixpoint --g1 DIR` takes DIR's executable and j2g
  tree as G1 when DIR's key is the checkout's `gate_key`, else builds G1 as before; `bin/gate`'s fixpoint
  passes `.tmp/arbace-go-gate` (`GATE_FRESH_G1=1`: G1 built, the clean run's hook). `go-build-full` is gone:
  javac's tool build and Java's compiled level take the gate's executable and compiled namespaces
  (`ARBACE_AOT_BASE`, `JAVA_CHECK_AOT`; `aot_fresh` finds the executable beside a cache's `aot/`).
- *javac's tool by its key* (GTS11 (a)): `bin/javac-vendor tool DIR --host EXE --aot-base DIR` keeps
  `.tmp/gate-javac/arbace-javac` while its key is the checkout's `arbace_javac_key`, else builds it
  (`--build-java`, amd64, j2g on the gate's executable, the gate's compiled namespaces) and copies its j2g
  log and report beside it; `bin/javac-vendor check --from DIR` reads that run's verdict (the tool of the
  checkout's key, no class failing its analysis): javac's world translated once (twice when `reader_key`
  changed: the first tool build that compiles repr/java's reader, as before). The old `javac` step is four:
  `javac-tool` (a build), `javac-check`, `javac-verify`, `javac-classes`.
- *Stage 0 by its pins* (GTS12 (a)): `bin/seed --build` keeps `target/seed` when it holds the executables
  recorded with the seed's SHA-256, `seed/goroot.sha256`'s, `ARBACE_GOROOT` and the architectures
  (`target/seed/pins`); `--force` or `ARBACE_SEED_FORCE=1` builds it. One build at a time: `--build` takes
  `.tmp/seed-build.lock`, the lock `bin/lib/host.bash` holds when it calls it (`SEED_BUILD_LOCKED=1`). After
  main's RPS95 (b) the compiled namespaces `--build` makes are kept likewise while their `aot.key` is the
  checkout's; the gate's stage 0 is `--no-aot`.
- *Serial by default* (GTS13 (a)): `--full`'s steps one after another in the table's order;
  `GATE_FULL_PARALLEL=1` runs them by chain, the java chain after `javac-tool` (`GATE_FULL_SERIAL` accepted, a
  no-op). The Makefile: `gate-full-parallel`, `gate-plan`, `gate-why STEP=...`.

**The runs** (`.tmp/heavy`, beside other agents' 20-40 GB jobs; the host's `MemAvailable` fell to 0.8 GiB).

| run | commit | what ran | result | time |
|---|---|---|---|---:|
| essential 1 | `fc524cd2` | all 13 checks, the executables built (`gate_key` narrowed: a miss) | passed | 25m14s |
| essential 2 | `fc524cd2` | nothing changed: 13 skipped, `go-build` not needed | passed | **0m06s** |
| `--full` 1 | `c715efe7` | all 37 (every key new: `bin/lib/version.bash` changed); javac's tool built with the reader's first build | 2 failed (below) | 276m31s |
| `--full` 2 | `47eec789` | the two failures and the 7 steps whose inputs the fix touched: 9 run, 28 skipped; the tool kept | passed | 75m14s |
| `--full` 3 | `47eec789` | nothing changed: 32 skipped, both builds not needed | passed | **0m04s** |

The first `--full`, step by step (serial; the essential steps, then `--full`'s; wall m:s, CPU minutes, the
largest process's peak RSS and the sampled tree's, GiB):

| step | wall | CPU min | peak | tree | |
|---|---:|---:|---:|---:|---|
| go-build | 9:50 | 82 | 18.8 | 18.8 |  |
| go-smoke | 2:15 | 2 | 0.7 | 0.6 |  |
| suite-go | 2:16 | 27 | 6.5 | 10.9 |  |
| oracle-go | 1:09 | 2 | 0.5 | 0.6 |  |
| diffcheck | 9:40 | 95 | 26.3 | 26.3 |  |
| goi-check | 1:37 | 12 | 0.6 | 1.9 |  |
| goi-aot-essential | 1:27 | 5 | 0.5 | 0.4 |  |
| java-check | 0:41 | 4 | 0.4 | 0.0 |  |
| java-compiled | 6:02 | 37 | 18.5 | 17.7 |  |
| suite-aot-essential | 5:09 | 25 | 19.4 | 19.3 |  |
| programs | 2:48 | 30 | 18.7 | 18.7 |  |
| generated | 0:03 | 0 | 0.4 | 0.0 |  |
| j2g-edge | 1:30 | 11 | 2.9 | 1.9 |  |
| reap | 0:02 | 0 | 0.4 | 0.0 |  |
| javac-tool | 8:47 | 99 | 19.9 | 25.6 |  |
| javac-check | 0:00 | 0 | 0.0 | 0.0 |  |
| javac-verify | 2:21 | 10 | 7.9 | 7.7 |  |
| javac-classes | 3:04 | 7 | 3.2 | 3.2 |  |
| repr-java | 3:03 | 88 | 11.1 | 11.4 |  |
| repr-java-roundtrip | 9:25 | 29 | 28.1 | 28.1 |  |
| jrt-convert | 4:51 | 11 | 25.2 | 24.2 | failed |
| java-fixtures | 0:27 | 0 | 1.0 | 0.6 |  |
| repr-java-parse | 4:41 | 43 | 2.0 | 2.0 |  |
| repr-java-front | 9:43 | 28 | 28.8 | 28.8 |  |
| repr-java-attr | 13:03 | 40 | 40.1 | 40.1 |  |
| java-check-full | 91:04 | 1011 | 35.0 | 38.2 | failed |
| fixpoint | 12:37 | 64 | 19.0 | 18.8 |  |
| suite-aot | 8:37 | 115 | 22.5 | 21.5 |  |
| programs-full | 6:31 | 69 | 19.0 | 18.6 |  |
| repr-go | 8:57 | 161 | 11.4 | 26.4 |  |
| repr-go-native | 52:49 | 488 | 27.7 | 27.7 |  |
| goi | 8:06 | 39 | 5.0 | 5.0 |  |
| goi-aot | 7:56 | 29 | 1.2 | 0.6 |  |
| repr-clojure | 0:54 | 3 | 0.5 | 0.5 |  |

Against REAP9's run 4 (§2.1): the fixpoint 20:45 to **12:37** (G1 not built; G1 = G2 = G3 byte for byte, G1
having been built at the same commit); `go-build-full` (4:56) gone; javac's 12:07 is now `javac-tool` 8:47
(two translations of javac's world here, `reader_key` having changed; 8:27 and one translation in an
earlier attempt, 0:00 when kept, as in `--full` 2) plus `javac-check` 0:00 (the tool build's report),
`javac-verify` 2:21 and `javac-classes` 3:04; stage 0 0:00 (kept by its pins; 2:03 in run 4). The rest
moved with the host's load: the runs shared it with other agents' 20-40 GB jobs, `diffcheck` and
`suite-aot` ran on caches that missed, `java-check-full` took 91:04 (70:07 in `--full` 2, 71:42 in run 4).
**Memory** (GT1's first measurements): above 25 GiB `repr-java-attr` 40.1, `java-check-full` 35.0 (tree
38.2), `repr-java-front` 28.8, `repr-java-roundtrip` 28.1, `repr-go-native` 27.7, `diffcheck` 26.3,
`jrt-convert` 25.2 (27.4 in `--full` 2); about 19-22 GiB every whole-program j2g (`go-build`,
`java-compiled`, `suite-aot-essential`, `programs`, `javac-tool`, `fixpoint`, `suite-aot`, `programs-full`);
the lights under 12 GiB. The first essential run's gate tree reached 44.9 GiB (its concurrent j2g steps
under `J2G_LOCK` beside the suite's 12 processes) with the host's `MemAvailable` at 1.1 GiB.

The second `--full` was right after the first but for one commit (the fourth provenance file, below); the
third, with nothing changed, skipped every check in 4 seconds (after waiting for the host's big-job lock).
A doc-only change afterwards (this section): `bin/gate --full --plan` ran every check `skip`
("gate plan (full): 37 steps; 3 always, 32 skip, 2 none", in about 5 s).

**Slips and findings.** The four provenance files' `:repr-java` hash was stale on main since `8d621e91`
(the scripts' sweep edited `bin/repr-java`, which `repr_java_reader_hash` covers, without rewriting them):
`javac-vendor verify` and `java-check --forms verify` failed on it; the hashes were brought to the reader's
(the forms verified equal byte for byte), and main's JN9e merge rewrote them since. `jrt-convert` was
killed by the kernel in the first full run (its read at 25.4 GB with the host's `MemAvailable` at 2.2 GB:
another agent's job beside it); rerun alone in the second, it passed. Two full attempts were stopped by
hand to fix the gate (the provenance, then the runtime key): their essential passes stayed valid.

## Proposals (GTS21-GTS29)

- **GTS21 Stale provenance caught early.**
  - Options: (a) an essential step `provenance` (seconds): the `:repr-java` hash of the four provenance
    files (`jdk/`, `jdk/javac/`, `test/java-fixtures/`, `test/java/forms/`) equal to
    `repr_java_reader_hash`, keyed on the reader's sources and the four files; (b) left to the verifies of
    `--full`.
  - *Recommended: (a)*: the staleness of `8d621e91` (a script's edit inside the reader's hash) passed every
    essential gate and failed two `--full` steps a day later; the check is a hash comparison.
- **GTS22 The gate's logic in every key.**
  - Options: (a) the logic narrowed to what decides a step's outcome: `test/gate/plan.ae` and a runner
    `bin/lib/gate-run.bash` (`step`, `run_one`, the pass record), with `bin/gate`'s header, summary and
    option parsing out of the keys; (b) as built: `bin/gate` and the planner in every key.
  - *Recommended: (a)*: today a comment in `bin/gate` reruns every step (four hours); the header is most of
    the file and changes with every step added.
- **GTS23 `bin/lib`'s scripts in every key.**
  - Options: (a) each step's libraries declared (its scripts' `.` lines: `tmpdir`, `host`, `tools`,
    `version`, ...), confirmed by GT4's audit; (b) as built: `bin/lib/*.bash` in every step (`:lib`).
  - *Recommended: (a) with GT4*: the runtime key's fix in `version.bash` cost a full rerun; the audit names
    which steps read which library.
- **GTS24 The gate's executables shared by the worktrees.**
  - Options: (a) `.tmp/arbace-go-gate` keyed by `gate_key` in the main checkout's `.tmp/` (as the store),
    one directory per key, the last few kept; (b) per checkout, as built.
  - *Recommended: (a)*: a worktree whose checks all skip already needs no build, but one check that runs
    there rebuilds the executables (10-15 minutes, 20 GiB) that main's checkout holds at the same key.
- **GTS25 The heavy steps under the host's lock, per step.**
  - Options: (a) a `:heavy` step's command run under `GATE_HEAVY_CMD` (the host's slot or big-job lock,
    `flock .tmp/big.lock`), the gate itself not: the table makes it one line in `run_one`; (b) the whole
    gate under the lock, as the host's rule asks today; (c) GT6's `ARBACE_HEAVY_LOCK` inside the tools.
  - *Recommended: (a) now, (c) in GT6*: the third `--full`, four seconds of work, waited 100 minutes for the
    lock; `:heavy` and the measured peaks (`:mem-gib`, below) are in the table already.
- **GTS26 The measured peaks into the table.**
  - Options: (a) `:mem-gib` of every step from the first `--full`'s `.mem` files (§"The runs"), `:heavy`
    for every step above 8 GiB, refreshed at each clean run (GT7); (b) by hand when a step is killed.
  - *Recommended: (a)*: GT6's scheduler (GTS13 (b)) and GTS25 read them; three steps the table had as light
    (`repr-java-attr` 40 GiB, `java-check-full` 35, `repr-java-roundtrip` 28) are among the heaviest.
- **GTS27 The store's growth.**
  - Options: (a) `bin/gate --prune`: per step the last 5 passes and every pass younger than 30 days kept
    (the logs are most of it: 37 steps' logs about 60 MB a `--full`); (b) none.
  - *Recommended: (a)*: the store only saves time; old keys never match again once their inputs moved.
- **GTS28 javac's world translated twice when `reader_key` changes.**
  - Options: (a) `reader_key` over repr/java's sources, c2j's, the runtime key and javac's world, not every
    embedded source (`aot_key`), so that an embedded namespace's change keeps the compiled reader; (b) as
    built.
  - *Recommended: (a), once checked*: the reader's compiled units name the runtime's classes and c2j's
    output, not the other namespaces' code; to be confirmed by building the tool from a kept reader after
    an unrelated namespace's change (a byte-for-byte check against a fresh one).
- **GTS29 The table checked.**
  - Options: (a) the planner fails on an input rule that matches no file (a typo or a moved path), a
    `:needs` or `:start-after` naming no step, a host absent from `hosts.edn`, a `:cmd`'s `bin/` script
    missing, as `make check-makefile` checks the Makefile; (b) as built: unknown groups and hosts fail,
    the rest silently selects nothing.
  - *Recommended: (a)*: a rule that matches nothing makes a key that never changes, a stale pass waiting.

## Decided (2026-10-28): GTS21-GTS29

The user decided GT1-GT3's proposals as recommended, folded into GT4-GT6: GTS21 (an essential step checking the
provenance files' `:repr-java` hash against the reader's), GTS22 (the gate's logic in every key narrowed to the
planner and a runner library), GTS23 (each step's `bin/lib` libraries declared, with GT4's audit), GTS24 (the
gate's executables shared across worktrees by `gate_key`), GTS25 (only `:heavy` steps under the host's lock,
`GATE_HEAVY_CMD`), GTS26 (the measured peaks in `:mem-gib`/`:heavy`), GTS27 (`bin/gate --prune`), GTS28
(`reader_key` narrowed), GTS29 (the planner validates the table).

## As built: GT4, GT6 (2026-10-28)

Branch `gate-gt4-6`, from main `16f79f3d`. Built: GT4 (the audit and the canary), GT6 (the heavy lock gate-wide, the
measured peaks, the limits in CPU time with wall caps and the quiet retry, the step budgets), and the decided
GTS21-GTS29. Not built: GT5 (inner keys; it waits for JC4c and JN9f), GT7 (the clean run), the cgroup of GTS15 (b).

**The runner (GTS22 (a)).** `bin/gate` is its header, the options and the main flow; what decides a step's outcome
moved to `bin/lib/gate-run.bash` (`gate_env`, `plan_inputs`, `step`, `run_one`, `report`, `record_pass`,
`gate_prune`, `gate_audit`, the sampler). The logic every key holds is `bin/lib/gate-run.bash` and
`test/gate/plan.ae`; `bin/gate`'s comments and summary are out of the keys, and `bin/lib/gate-run.bash` is out of
`gate_key` and `arbace_javac_key` (a runner edit rebuilt the executables and javac's tool otherwise). Editing the
runner or the planner reruns every check once: merging this branch makes every pass of the store stale.

**GT4, the audit.** `bin/gate --audit [STEP...]` (`make gate-audit STEP=...`; no step: every check):

- *How.* The step's command (its `:audit-cmd` where the table gives a cheaper one that exercises the same code on a few
  tests or corpora: the files a step reads in the checkout do not depend on how many tests it runs) runs under
  `strace -f -qq -y -s 4096 --seccomp-bpf -e trace=%file,execve,clone,clone3,fork,vfork,chdir` (strace 7.2 on the host;
  `--seccomp-bpf` stops only on those calls), its output a FIFO read at once by `test/gate/audit.awk` (busybox awk): the
  distinct `OP PATH` lines, absolute and normalized, OP one of X (execve), R (open for reading, readlink), S (stat,
  access), D (open of a directory) and W (open for writing, creation, removal). A relative path is resolved against the
  process's directory (`-y` prints it in every `AT_FDCWD<dir>`; for the old `open` and `stat` calls musl's programs
  make, `chdir` is followed and a child starts in its parent's); `git`'s reads (the version stamp's `describe --dirty`)
  are dropped, the commit being in no key. The FIFO keeps strace's output (gigabytes for a Go build) off the disk.
- *The comparison*, `gate.audit` (`test/gate/audit.ae`, on stage 0): a file of the checkout that the step opened or
  executed and its key does not cover fails the audit and is named. Covered: the files its `:inputs` select, its `:pins`,
  the gate's logic, and the files of its hosts' keys (`:gate` gate_key's set, `:javac` arbace_javac_key's, `:stage0` the
  seed's pins, `:frozen` the jar's pin: a step on a host reads that host's sources without declaring them). Reported
  and not failing: directory listings with no declared file below (a `find` or a tree walk: a new file in an
  undeclared directory changes no key; advisory), files only stat'ed (counted), writes to checked-in files, reads
  outside the checkout by directory (TamaGo's go and `$GOROOT/test` belong to the pins; the system JDK and jdk26u to
  `:jdk` and the platform pin), and the declared rules whose files were never read (candidates to narrow). The report
  is `.tmp/gate-audit/NAME.report` (`GATE_AUDIT_DIR`); a step that itself fails, or a trace strace aborted, is not an
  audit (the aborted trace is run again, twice at most: below).
- *Findings* the audit of 24 of the 36 checks (all 13 essential, `provenance`, `javac-check`, `javac-classes`,
  `javac-verify`, `repr-java`, `repr-java-roundtrip`, `-front`, `-attr`, `-parse`, `jrt-convert`, `java-fixtures`, `goi`,
  `goi-aot`, `repr-clojure`, with `:audit-cmd` for `goi`, `goi-aot` and the three repr/java tree checks; `repr-go`,
  `programs-full`, `suite-aot`, `repr-go-native`, `java-check-full` and `fixpoint` were not audited: the lock was held
  by other agents for most of 14 hours, and `repr-go` stalled for 1h47 under strace; their declarations follow their
  twins' (`programs-full` = `programs`, `suite-aot` = `suite-aot-essential`) and are the first thing to audit,
  GTS30). Undeclared reads found and declared: `go-smoke` 100 files (the goi REPL's programs, `test/goi/`),
  `repr-clojure` 182 (it round-trips all of `arbace/`, Java forms of `arbace/lang/` included, not `:tools`'
  subset), `suite-aot-essential` 41 (`arbace/repr/{haskell,java,rust}`, the fixtures' provenance; `suite-aot` the
  same), `java-compiled` 962 (javac's world, `jdk/javac/`, `overlay/jdk/javac/`, hashed to find the tool fresh),
  `programs` 2,160 (`tamago/goroot/` as goi's table, `tools/godump/`; `programs-full` likewise), `repr-java-parse`
  15 (`bin/jrt-convert`, `doc/go/java-surface.edn`, `test/jrt/`), `jrt-convert` and `java-fixtures` one each
  (`bin/javac-vendor`). None in `reap`, `generated`, `oracle-go`, `java-check`, `j2g-edge`, `diffcheck`, `goi-check`,
  `goi-aot-essential`, `provenance`, `javac-check`, `javac-classes`, `repr-java`, the round trip, front and attr.
  The audit also found three things that are not declarations: `javac-classes` ran `bin/jrt-convert` on the default
  tool `target/arbace-go/amd64/arbace-javac`, absent in a clean worktree (fixed: `REPR_JAVA_EXE`);
  `jdk/javac/provenance.edn`'s `:jdk-edge` was stale at the base (`9ff8d44b` changed `jdk/edge.edn`), so `javac-verify`
  failed on the base (its hash corrected here, and `bin/provenance-check` compares it, like the reader hash);
  and goi's gc references were cached when they timed out (status 124 recorded as gc's own, five run references and one
  errorcheck reference in the worktree), which poisoned every later run (fixed: a timed-out reference is an error and
  is not cached). The repr/java tree checks read 49 tracked files: the reader runs compiled into the tool, so the
  tool's key (`:javac`) is where its sources enter..
- *Cost* `strace` with `--seccomp-bpf` on the file calls costs nothing visible on the light steps (seconds,
  audit against the GT3 run of the same step: `reap` 2 / 2, `generated` 3 / 3, `go-smoke` 118 / 135, `j2g-edge` 89 / 90,
  `java-check` 32 / 41, `oracle-go` 75 / 69, `goi-check` 95 / 97, `goi-aot-essential` 110 / 87, `repr-clojure` 70 / 54,
  `jrt-convert` 273 / 291, `javac-verify` 210 / 141, `programs` 484 / 168) and a lot on a Go build: with the stat calls
  traced `diffcheck` took 72 minutes (9:40 in GT3; strace used 57 CPU-minutes and the busybox awk behind the FIFO 27) and
  `repr-go` stalled past 1h47 (9 minutes normally). The traced set is therefore the opens, `execve`, `readlink`, `clone`
  and `chdir` (`GATE_AUDIT_TRACE=%file` puts the stats back); a stat reads no content. Even so the heavy steps cost
  2 to 3 times their time, and the whole audit about 4 hours of the host's lock beside the waiting.
  A trace is only as complete as the run: a warm cache hides the reads that built it (`suite-go` reads 13 files, its
  translation being cached), so the audit belongs at the clean run (GT7); `strace -f` also aborts
  (`ptrace(PTRACE_LISTEN): I/O error`) when a traced process dies in a group stop, as goi's check does at random: an
  aborted trace is run again (twice at most)..
- *The canary*, both senses of the survey's §4.4. (d) Each gate runs one skipped check anyway, the light one (not
  `:heavy`, its pass under five minutes) whose pass is the oldest (`GATE_CANARY=0` turns it off; the planner prints it
  as `run ... canary`); its new pass replaces the old one, so over a few gates every light pass is re-proved. The
  demonstration (a toy table, `GATE_STEPS`): a step reading `a.txt` and `b.txt` and declaring `a.txt` passes; `b.txt`
  changed, `GATE_CANARY=0` skips it on the stale pass; the default reruns it and it fails; `bin/gate --audit` names
  `canary-toy/b.txt` as undeclared.
- *GTS23 (a).* `:lib` (all of `bin/lib/*.bash`) is gone from every step on `:gate` or `:javac`, whose hosts' keys
  hold `bin/lib`; the stage-0 steps declare their libraries (`:lib-base`, `:lib-tools`: `tmpdir`, `renamed-env`, `tools`,
  `host`; `reap` its three). Each step's other undeclared reads are declared (go-smoke's `test/goi` programs, java-fixtures'
  and repr-java-parse's scripts, repr-clojure's whole `arbace/`: it round-trips the tree).

**GT6.**

- *The heavy lock, per step (GTS25 (a)).* A step the table marks `:heavy` runs under `GATE_HEAVY_CMD`, by default
  `flock $ARBACE_HEAVY_LOCK`, `ARBACE_HEAVY_LOCK` by default the main checkout's `.tmp/big.lock` (found from git's common
  directory, so the worktrees share it); the gate does not. The step's wall time starts once it holds the lock (a start
  file), the wait is its `.wait` and the summary prints it (`waited 2m10s for the lock`). In the essential phase the
  heavy steps' lock replaces `J2G_LOCK`. A caller that holds the lock already (`flock .tmp/big.lock bin/gate`, the old
  rule) must set `GATE_HEAVY_CMD=env`, else the gate waits for itself: the agents' rule becomes "run `bin/gate`
  through `.tmp/heavy`, without the big lock". The step's environment has `ARBACE_HEAVY_HELD=1`. The tools take no
  lock of their own inside a step (GTS31).
- *The peaks (GTS26 (a)).* `:mem-gib` and `:heavy` of every step from "As built: GT1-GT3"'s first `--full` (the larger of
  the process's peak and its tree's, rounded up); `:heavy` where that is above 8 GiB: three steps were light that are
  not (`repr-java` 11, `repr-go` 27 for its tree, `suite-go` 11 for its 12 processes), one stays heavy under 8
  (`javac-verify` 7.9: the frozen JVM's 12 GiB heap). 
- *Limits in CPU time, a wall cap, a quiet retry (GTS16 (a)).* `bin/lib/limit.bash`: `limited_cpu CPU WALL CMD` (`ulimit
  -t`, the kernel counting all of a process's threads, under `timeout -k 5`) and `limited TMO CMD` = 5 x TMO of CPU and a
  wall cap of 4 x that. Used for goi's programs (`bin/goi check`: `run`, the directory tests, the error checks; the
  limit of `test/goi/timeouts.txt` still scales it), Java's interpreted level (`bin/java-check`, its 20 s, retried
  at twice), the suite's namespaces (`bin/clojure-tests`: 2 x and 4 x the 900 s) and the oracle's runs (`test/oracle/
  runner.ae`: `ulimit -t` 2 x and a wall cap 8 x the `--timeout`). Status 124 (the cap), 137 (the CPU limit's kill)
  and 152 are timeouts; goi's check and the suite run them again alone at the end (the oracle's runner too; Java's
  `again` already did) and the second result stands. The first factor was 2, and goi-check's audit refuted it:
  `gcgort.go` runs 2.5 s of wall time and 32 s of CPU (the Go runtime's GC threads on 64 CPUs), 3.2 times its 10 s,
  and `linkmain_run.go`, which starts the linker, was killed at 20 s; with 5 both pass. CPU time is what a quiet run
  measures and a loaded host barely moves (the 1.3 to 2.3 of §2.3 was waiting for a CPU); the factor is the price of
  GC threads.
- *Budgets (GTS17 (a)).* The planner gives each check a budget of three times the longest of its last three passes (at
  least 120 s); the summary flags a step over it (`OVER ITS BUDGET of 12m00s`); never a kill.
- *The exit criterion* **Not done:** the concurrent `--full` (`GATE_FULL_PARALLEL=1`). The host's big-job lock was held by other agents for
  most of the 15 hours of this work (my audit queued for 3 hours, then held it for 2 more), and a `--full` is five hours of
  heavy steps; the criterion is open (GTS37). What ran: the lock, the serialization of heavy steps beside concurrent
  light ones, the canary, the budgets and the prune, on a toy table (`GATE_STEPS`: two heavy steps waited for each
  other, `waited 0m06s for the lock`, the step's wall time counted from the lock; with `GATE_FULL_PARALLEL=1` the
  chains ran at once); and the real essential gate, in a worktree whose executables were built by the gate itself into the
  shared `ARBACE_GATE_EXES/KEY` (13m52s, 19.0 GiB), holding the big lock once from outside (`flock ... bin/gate`
  with `GATE_HEAVY_CMD="flock .tmp/own.lock"`, so the heavy steps serialized on a private lock): **passed in 36m19s**, all
  14 checks, `diffcheck` waiting 9m55s, `programs` 20m33s on that private lock behind the other heavy steps. Peaks
  (GiB, process / tree): go-build 19.0 / 18.9, suite-go 9.8 / 12.2, diffcheck 24.6 / 24.4, java-compiled 18.8 / 18.7,
  suite-aot-essential 19.8 / 19.8, programs 19.1 / 18.8, j2g-edge 4.4 / 3.0, goi-check 0.6 / 2.0, the rest under 1; the
  host's MemAvailable fell to 20 GiB at the lowest. Immediately after, a second essential gate: 13 skipped, the
  canary (`provenance`, the oldest light pass) run, 6 s..

**The decided GTS21-GTS29.**

- *GTS21.* `bin/provenance-check` (the essential step `provenance`, seconds, no executable): the `:repr-java` hash of
  `jdk/provenance.edn`, `jdk/javac/provenance.edn`, `test/java-fixtures/provenance.edn` and `test/java/forms/provenance.edn`
  against `repr_java_reader_hash`; keyed on the reader's sources, `bin/repr-java` and the four files. It fails on the
  staleness of `8d621e91`.
- *GTS22.* Above.
- *GTS24 (a).* `bin/gate` keys the gate's executables and javac's tool and keeps them in `ARBACE_GATE_EXES/KEY` (default the
  main checkout's `.tmp/gate-exe`, `KEY` the first 20 hex of `gate_key`; `javac-KEY` for the tool): `ARBACE_GATE_CACHE`
  (`bin/arbace-go --gate-build`, `bin/diffcheck`, `bin/generated-check`, `bin/java-check`, `bin/clojure-tests` read it,
  else `.tmp/arbace-go-gate`), `GATE_CACHE`, `GATE_JAVAC_DIR`. A worktree whose check runs finds main's build at the
  same key. `--prune` keeps the newest three directories of each (and any younger than a day).
- *GTS27 (a).* `bin/gate --prune [--dry-run]`: per step the last `ARBACE_GATE_KEEP` (5) passes and every pass younger than
  `ARBACE_GATE_KEEP_DAYS` (30) kept. Tested on a copy of main's store (`cp -a`, 102 passes): with a keep of 1 and 0 days it
  removed 70 and kept 32 (one per step plus the toy), and then none the first try ran on main's real store by a slip (the environment did not carry over to the command) and removed 70 passes; they were restored at once from the copy taken just before (`cp -an`, the store identical again, 102 passes).
- *GTS28 (a).* `reader_key` = `arbace_runtime_key`, `arbace_reader_sources` (arbace/ less repr/java, j2g, repr/go,
  repr/clojure, repr/haskell, repr/rust, goi, the Go build and the box: `bin/lib/version.bash`), repr/java's own sources and
  javac's world; no longer `aot_key`. A change to j2g or repr/go keeps the compiled reader ; the key function was checked to be unchanged by an edit of `arbace/j2g/` and changed by one of `arbace/classes/`; the compiled reader itself was not compared byte for byte (that needs a first tool build before and after, 20 GiB each; GTS30).
- *GTS29 (a).* The planner fails (exit 1, every problem listed) on a duplicate step, an unknown `:phase` or `:kind`, a
  `:needs` or `:start-after` naming no step, a host absent from `hosts.edn`, a pin that is no file, an `:inputs` rule or group
  rule that matches no file, an unknown group, a `:cmd` running a `bin/` script that is not a file. It found at once
  `:tools`' `arbace/lang/go/ns/` (gone since SA150) and, with the audit, a step command that worked only in main's
  checkout: `javac-classes` ran `bin/jrt-convert` on the default tool `target/arbace-go/amd64/arbace-javac`, absent in a
  clean worktree; its command now names `REPR_JAVA_EXE`.

**Slips and findings** `bin/gate --prune` was first run on main's real store by a slip (the test's environment did not carry over
  to the command): 70 passes removed with a keep of 1 and 0 days, restored the same minute from the `cp -a` taken a minute
  before; the wrapper `.tmp/g.sh` sets the scratch store since. Two `pgrep`/`ps` lookups, one `/dev/null` in a sed, and
  one `kill` of my own shell by a pattern that matched its command line broke the agents' rules. The audit block held
  `big.lock` for 2h14m (one hold for several steps, to escape the queue), and its first kill by PID left the children, which
  inherit the lock's descriptor and kept it until the coordinator found them. Editing a file `gate_key` hashes (`bin/goi`,
  `bin/lib/*.bash`) renames the executables' directory under a running queue: the copies of main's executables used
  for the audits were hard-linked to the new key each time (`cp -al`). A goi program that exceeds its CPU limit under
  strace is killed in a group stop and can abort strace..

## Proposals (GTS30-GTS37)

- **GTS30 The audit at the clean run, completed.**
  - Options: (a) at GT7's clean run (cold caches, nothing cached to hide a read), every step audited with its full command, the six steps GT4 left (`repr-go`, `programs-full`, `suite-aot`, `repr-go-native`, `java-check-full`, `fixpoint`) first, the reducer a program instead of busybox awk (it was behind a quarter of `diffcheck`'s cost); (b) as built, `:audit-cmd` for the long steps; (c) none.
  - *Recommended: (a)*: a warm cache hides reads (`suite-go` read 13 files); the clean run is the only trace without cache hits, and its cost is the run's once.
- **GTS31 Heavy locks inside the tools.**
  - Options: (a) as built: the step holds the lock, the tools none; (b) `bin/j2g`, repr-go's reader and the repr/java corpus reads take `ARBACE_HEAVY_LOCK` around the heavy process only, unless `ARBACE_HEAVY_HELD`, so that Java's shards pipeline (shard k+1's j2g while shard k's tests run) and a heavy step stops holding 40 GiB while it runs light work; (c) a memory budget from the measured peaks.
  - *Recommended: (b), with GT5*: `java-check-full` holds the lock for over an hour at 39 GiB while most of its time is light; (b) is the survey's §6.1 (b) and the step-level lock is its base.
- **GTS32 The lock's fairness.**
  - Options: (a) a ticket lock (FIFO) in front of `big.lock`, `flock` being unfair: an audit queued behind four gates waited 3 hours and the block, once it held the lock, held it 2 hours more; (b) as built; (c) a per-agent budget of hold time.
  - *Recommended: (a)*: the audits and the final `--full` queue per step, and every step of a long gate re-enters the race.
- **GTS33 CPU limits recorded.**
  - Options: (a) the quiet CPU time of each goi and Java reference recorded beside it (`bin/goi check --record`), each program's limit its recorded CPU time times 3 or the default, so that the factor of 5 (gcgort.go needs 3.2) shrinks for programs that are quiet; (b) as built; (c) cgroup v2 `cpu.max`.
  - *Recommended: (a) once a clean run has measured them*; (b) is sound.
- **GTS34 The store pruned by the gate.**
  - Options: (a) `bin/gate --prune` run at the end of every `--full` (cheap: seconds); (b) by hand.
  - *Recommended: (a)*.
- **GTS35 Caches that survive a killed run.**
  - Options: (a) goi's `gcref`, `eref` and `earef`, Java's forms cache and the print cache written to a temporary and renamed only when complete, and a timed-out reference never cached (done for the timeouts); (b) as built.
  - *Recommended: (a)*: a SIGKILL (the audit's, an OOM kill) left half-made references that failed the next run.
- **GTS36 Staleness of derived hashes.**
  - Options: (a) every hash a data file records of another (`:repr-java`, `:jdk-edge`, the platform's pin, the fixtures' and forms' provenance) checked by `bin/provenance-check`; (b) the writers' `update` rewriting them in the same commit as the change (`bin/j2g-edge update` rewrites the edge and leaves `jdk/javac/provenance.edn` stale).
  - *Recommended: both*: the check is built for two hashes; (b) removes the cause.
- **GTS37 The concurrent `--full`.**
  - Options: (a) one run of `GATE_FULL_PARALLEL=1 bin/gate --full` holding `big.lock` once from outside with `GATE_HEAVY_CMD="flock .tmp/own.lock"` (the private lock serializes the heavy steps, the big lock keeps the others off), recording the peaks, a quiet host; (b) the per-step lock on the shared host, as built, when the host is quiet; (c) GT7's clean run serves.
  - *Recommended: (a)*: it tests the exit criterion without five hours of queueing behind each step, and is what an agent can do while the rule stands.


## Decided (2026-10-28): GTS30-GTS37

The user decided GT4-GT6's proposals as recommended: GTS30 (a) (at GT7's clean run every step audited with its full
command, the six GT4 left first, the reducer a program instead of busybox awk), GTS31 (b) (with GT5: `bin/j2g`, repr/go's
reader and repr/java's corpus reads take `ARBACE_HEAVY_LOCK` around the heavy process only, unless `ARBACE_HEAVY_HELD`),
GTS32 (a) (a FIFO ticket lock in front of `big.lock`), GTS33 (a) (the quiet CPU time recorded beside each reference, once a
clean run has measured it), GTS34 (a) (`--prune` at the end of every `--full`), GTS35 (a) (goi's `gcref`, `eref` and `earef`,
Java's forms cache and the print cache written to a temporary and renamed when complete), GTS36 (a) and (b) (every derived
hash checked by `bin/provenance-check`, and the writers' updates rewriting them in the same commit), GTS37 (a) (one
concurrent `--full` holding `big.lock` from outside with a private lock for the heavy steps). GTS30, GTS33 and GTS37 are runs
at GT7's time; GT5 builds GTS31, GTS32, GTS34, GTS35, GTS36 (b) and the tooling GTS30 needs.

## As built: GT5 (2026-10-29)

Branch `gate-gt5`, from main `8d5e06d3` (GT1-GT4, GT6, JC4c, JN9f, JFS133), main merged at `9c89817d` (the provenance
files rewritten, RPS150, C23's C2: repr/c's scripts are out of the program host's rest and of the audit's `:gate` and `:prog`
as they are out of gate_key). Built: GT5 (the inner keys: parts, outputs and
early cutoffs, Java's check per level with its judgment apart, native-check and repr/java's tree checks per corpus, the
program's digest and the per-step package sets with the audit's record of the namespaces loaded), and the decided GTS31 (b),
GTS32 (a), GTS34 (a), GTS35 (a), GTS36 (b) and the tooling of GTS30 (a) (the audit over every step, its reducer a program).
Not built: GT7 and the runs GTS30, GTS33 and GTS37 belong to.

**The table's new fields** (`test/gate/steps.edn`'s header; the planner `test/gate/plan.ae`, the runner `bin/lib/gate-run.bash`):

- *`:parts`* (survey §4.6): a step with parts is one check per part, `NAME.PART`, keyed alone: the step's inputs and the part's,
  `{part}` in its command the part's name; a `:needs`, `:uses` or `:start-after` naming the step names its parts. A part
  `:clean-only true` runs only with `GATE_ALL_PARTS=1` (GTS19 (a): the parked sub-projects' corpora, GT7's clean run). The
  planner expands them before it validates (`expand-parts`; the audit expands the same way).
- *`:outputs`, `:uses`* (the early cutoff of §4.2 (b) for a step's output): a step with `:outputs` writes into `$GATE_OUT`
  (`.tmp/gate/out/NAME`), kept with its pass (`STORE/NAME/KEY.out/`, copied in and renamed) and put back when it is skipped. A
  step's `:uses` (`"STEP"` or `"STEP/FILE"`) put the producers' outputs' digests in its key (lines `uses STEP/FILE SHA`: a file's
  SHA-256, a directory's the SHA-256 of `sha256sum`'s lines of its files; `gate.plan/out-digest` and the runner's `out_sha`
  compute them alike) and imply `:needs`. When every producer is skipped the plan computes the key from their passes'
  outputs; when one runs the step's decision is `after`: the runner appends the lines once the producers ran, hashes, and
  skips it on a pass at that key (`skipped NAME (cut off: its producers' outputs as at its pass; passed at ...)`). A producer
  is never the canary (its consumers' decisions were made on its pass).
- *The program hosts `:prog`, `:javac-prog`* (GTS4 (b), (c)): `--gate-build` (and `bin/javac-vendor tool`) write the
  program's units beside the build, `units.tsv` (`bin/lib/prog-units.bash`): j2g's Go forms of the executable and of the test
  build (`j2g/prog`, `j2g-tests/prog`: no version stamp, which the link adds) split by namespace, a namespace's unit its
  compiled package `go/arbace/aot_NS` and its embedded source `cmd/arbace/res/PATH.ae.z`, every other file (the runtime's
  classes, jrt, goi's table, the main package, the other resources) `-core`; each unit's SHA-256 over its files' digests. A
  step on `:prog` is keyed by the units less those of its `:never-loads` and by `bin/arbace-go --gate-rest-key` (gate_key's
  files less the program's sources, `arbace/`, `go/`, `jdk/`, `overlay/jdk/`, the fixtures' forms, which reach the
  executables only through the units: the build's scripts, `bin/lib`, `overlay/go`, `x509roots`, the pins, Go's version);
  `:javac-prog` the same of javac's tool (`arbace_javac_rest_key`). A step's `:never-loads` also take those namespaces'
  sources out of its files (`:tools`' `arbace/j2g/`). Before the build exists the identity is pending: the step is planned to
  run, and since GT5 the builds run before every check and the plan is made again after them (`plan1.tsv` kept); a build
  kept from before the units has none, and the identity falls back to the source key.
- *`:heavy :inner`* (GTS31 (b)): below.

**The steps** (79 in the plan of `--full`, 85 with `GATE_ALL_PARTS=1`). Java's check: the essential `java-check` runs
(`bin/java-check --essential --save`) and `java-check-judge` judges (`--judge --essential`); `--full`'s `java-check-full` is eight
steps, `java-read` (its results and `forms.sha256`), `java-interp` and `java-compiled-full` (`:uses java-read/forms.sha256`:
the read's forms in their key, not repr/java's sources), `java-classes`, `java-diagnostics`, `java-print`, `java-forms-verify`
and `java-judge` (`:uses` the six levels' `results.tsv`; its inputs the group `:java-judge`: the classes, the records, the
reference, `check.ae`; the runs' group `:java-run` leaves the classes and records out, but the two levels whose would-be
regressions run again, interp and compiled, declare their `check-LEVEL.edn`). `bin/java-check --save DIR` runs the levels and
judges nothing; `--judge RESULTS...` judges (seconds); `JAVA_CHECK_FORMS`, the read's cache, is the main checkout's for the
gate's steps (`GATE_JAVA_FORMS`), so a level that runs where the read was skipped reads through it. Per corpus: `repr-go-native`
22 parts (6 `:clean-only`: `goos-*`, `cmd-tamago-*`, `box`, `purego`; each its report `native-check-PART.report.edn`,
`REPR_GO_NATIVE_REPORT`), `repr-java-parse` 7, `-front`, `-attr`, `-nojavac` 4 each, `repr-java-roundtrip` 3; each part
declares its corpus's own data (`:corpus-samples`, `:corpus-jdk`, `:corpus-javac`), the common group `:repr-java-checks` leaves
it out. On the program hosts with `:never-loads [arbace.j2g]`: suite-go, oracle-go, goi-check, goi-aot-essential, java-check,
java-interp, goi, goi-aot (`:prog`); repr/java's tree checks and round trips, java-fixtures, javac-classes, java-read,
java-classes, java-diagnostics, java-print, java-forms-verify (`:javac-prog`); the judgments and reap on stage 0 with
`:never-loads` (`:tools` less j2g). On `:gate` or `:javac` still: what runs j2g (diffcheck, java-compiled, suite-aot*,
programs*, fixpoint, java-compiled-full, javac-tool, j2g-edge, generated), the frozen JVM's (javac-verify, repr-java,
jrt-convert) and go-smoke (below).

**The audit's record of the namespaces loaded** (GTS4 (c)): `RT.load` appends each scriptbase to the file
`ARBACE_LOADED_LOG` names (one write, `O_APPEND`: the step's processes share it; `arbace/lang/RT.ae`, shipped code: the
executables and the tool built from this branch write it, stage 0 not until a re-seed); `bin/gate --audit` sets it per step,
and `gate.audit` fails on a namespace of the step's `:never-loads` (stage 0's tools loaded from the checkout show as reads of
their sources, which `:never-loads` took out of the declaration). The audit also covers a step's `:uses`' producers' inputs and
lists the files it read only through them (advisory: sound when it reads them to make the producer's output again, as Java's
levels read through the read's cache), and covers on `:prog` only the rest of the build's inputs.

**GTS30's tooling.** `bin/gate --audit` with no step audits every check of the plan (as GT4 built it), now every part and level
too. Its reducer is `tools/gateaudit` (Go, built by TamaGo's go into the audit's directory when its sources change;
`GATE_AUDIT_AWK=1`: busybox awk): the port of `test/gate/audit.awk`, the same lines in the same order on two traces (240 and
13,056 distinct pairs of 1,606 and 22,371 strace lines: the gate's own `--full --plan`), 23 times faster (0.09 s against 2.1).

**GTS31 (b), the tools' own lock.** `bin/lib/heavy.bash`'s `heavy_run CMD`: under `ARBACE_HEAVY_CMD` when it is set and
`ARBACE_HEAVY_HELD` is not, CMD's environment `ARBACE_HEAVY_HELD=1` either way. Wrapped: `bin/j2g` (j2g's process),
repr/go's native reader and converter (`bin/repr-go`'s `native_run`, `convert_main`, through `repr_go_run`), repr/java's
corpus reads (`read-jdk` at its five callers: `front-check`, `roundtrip` twice, `jrt-convert`, `javac-vendor convert`; not in
`bin/repr-java` itself, which is in the reader's hash and so in the provenance files'). The protocol: the gate exports
`ARBACE_HEAVY_CMD=$GATE_HEAVY_CMD`; a step `:heavy true` runs under the lock as a whole with `ARBACE_HEAVY_HELD=1` (its
tools take none: no second flock by a child of the holder, which would wait for ever); a step `:heavy :inner` runs without
it, its tools lock around their heavy process; a light step likewise (a heavy tool it starts still locks);
`GATE_HEAVY_CMD=env` (the caller holds the lock) sets `ARBACE_HEAVY_HELD=1` for every step. Outside the gate
`ARBACE_HEAVY_CMD` is unset and nothing locks: the agents' rule (`flock big.lock CMD`) is unchanged. The inner waits are
summed per step (`HEAVY_LOCK_WAITS`, `.tmp/gate/NAME.waits`, `:inner-wait-s`) and the summary says `its tools waited`.
`:inner` now: go-build, diffcheck, java-compiled, suite-aot-essential, programs, the repr/java tree checks' parts, the round
trip's parts, java-compiled-full, the fixpoint, suite-aot, programs-full, repr-go-native's parts; `:heavy true` stays where
the step's peak is not one tool's process (suite-go's 12 processes, repr-go's tree, the frozen JVM's steps, java-read and
java-print, javac-tool).

**GTS32 (a), the ticket lock.** `bin/heavy-lock CMD` (`GATE_HEAVY_CMD`'s default since GT5; `make gate-queue`: `--queue`):
a ticket `LOCK.queue/NANOSECONDS-PID` (holding the process's start time, so that a reused PID is not taken for the waiter),
a wait until no earlier ticket is live (the dead ones removed by the next waiter), then `flock LOCK`, CMD run with
`ARBACE_HEAVY_HELD=1`, the ticket removed at its end. The lock is still the plain flock: an agent's `flock big.lock CMD`
takes no ticket, never waits for the queue, and competes with its head alone (it may come before the head once, never
before the rest). Tested (`.tmp/gt5/fifo-test.sh`): a plain holder, five ticket waiters 0.4 s apart, then a plain user: the
waiters got the lock W1 to W5 in order, the plain user once between W1 and W2; a dead PID's ticket and a reused PID's (wrong
start time) removed, the next waiter not held up.

**GTS35 (a).** goi's references (`gcref`, `eref`, `earef`, `bin/goi`'s `ref_commit`): made in a temporary of their own
(`REF.tmp.PID`, not the shared `REF.tmp` two jobs of one key could both write), renamed with `mv -T` once complete; a
reference without its marker (an older run killed while writing) replaced; one another job completed first kept. Java's
forms caches (`bin/java-check`: the read level's, `nread`'s, the print level's `print_read`): the result file renamed into
place once written, and a read killed by a signal (status above 128) not cached at all (it was cached as a failure,
`fail status 137`, for good). The print cache of `arbace.build.go` (`cache-texts!`, `write-index!`) already wrote a
temporary and renamed it: unchanged.

**GTS36 (b).** `bin/javac-vendor edge` rewrites `jdk/javac/provenance.edn`'s `:jdk-edge` with the edge it records (made
less `jdk/edge.edn`); `bin/j2g-edge update`, when `jdk/edge.edn` changed, runs `bin/javac-vendor edge` (`J2G_EDGE_JAVAC=0`:
not, and it says what to run). `bin/provenance-check` (GTS36 (a)) also compares each provenance file's `:jdk` with the
platform's pin, and names each file's writer.

**GTS34 (a).** Every `--full` ends with `gate_prune` (its last line in the summary; `.tmp/gate/prune.log`); the prune removes a
pass's kept outputs with it.

**The exit criteria.**

- *On a toy table* (`.tmp/gt5/toy/toy.edn`, its runner `run.sh`, inputs under a scratch `gt5-toy/` of the checkout, its own
  store and lock; every mechanism): run 1 all 13 checks ran; run 2 nothing changed, all skipped; run 3 one part's input changed:
  that part alone ran; run 4 the "reader" changed but not its output: `toy-read` ran, `toy-interp` and `toy-judge` were cut off
  (`skipped ... (cut off: its producers' outputs as at its pass; ...)`); run 5 the source changed: read, interp and judge ran;
  run 6 the "classes" file changed: the judge alone ran; run 7 a j2g unit of `units.tsv` changed: the `:prog` step with
  `:never-loads [arbace.j2g]` skipped, the one without ran; run 8 the core unit changed: both ran. The heavy protocol: two
  `:inner` steps in two chains and a `:heavy true` one started their light halves in the same 30 ms, their heavy processes ran
  one after another (the `:heavy true` step's tool, with `ARBACE_HEAVY_HELD=1`, did not lock again), `its tools waited 0m08s
  for the lock`. The audit (`audit.sh`): a step that records `arbace/j2g/code` as loaded fails (`1 never-loads loaded`), a
  consumer's read of its producer's input is covered and listed as advisory.
- *A classes file changes, nothing reruns* (the real table, after the essential gate passed): a comment appended to
  `test/java/divergences.edn`; `bin/gate --full --plan`: `java-check` skip, `java-check-judge` run (`changed since the pass at
  ...: test/java/divergences.edn`), reap run (it judges the classes too); in `--full` the eight Java steps' runs are keyed
  without it (`java-judge` alone names it), their passes not yet made on this branch. The essential gate: **7 seconds**, the two
  judgments run, 13 checks skipped (`.tmp/gt5/demo-classes-gate.txt`); the comment reverted.
- *A j2g change that leaves the translations alone reruns only j2g's steps* (the real table): a comment line added to
  `arbace/j2g/out.ae` (shifting its lines); the essential gate rebuilt the executables (8m02s), whose units differed from the
  previous build's in one, `arbace.j2g.out`; the second plan skipped suite-go, oracle-go, goi-check, goi-aot-essential,
  java-check, java-check-judge, reap, provenance and go-smoke, and ran diffcheck, java-compiled, suite-aot-essential, programs,
  generated and j2g-edge: **14m57s** against 56m56s for the same gate with every check run (`.tmp/gt5/demo-j2g-gate.txt`);
  the comment reverted. The audit then moved go-smoke back to `:gate` (below): with it the same change reruns go-smoke's 2
  minutes too. In `--full` the same holds for the `:javac-prog` steps once javac's tool is rebuilt (the units of the tool's
  program less j2g's); not run here: no javac tool at this branch's key yet (a `--full`, GT7's).

**Measurements.**

| run | what | time | |
|---|---|---:|---|
| essential 1 (`903b053e`) | everything new: the build (two-pass, the runtime changed: RT.load), 14 checks | 275m56s | the build 13,276 s, of it about 3 hours waiting for the host's lock (other agents' 40-50 minute holds; each of the build's four heavy processes queued again); goi-check and goi-aot-essential failed (`ref_commit` not exported to the check's jobs, fixed), provenance failed (main's stale provenance, fixed by main's v2-prov) |
| essential 2 (`e407f73a`, main merged) | every check run | 56m56s | passed; go-build 20m31s (8m54s waiting), the `:inner` steps' tools waited 20-29 minutes for the lock each while their light work ran |
| essential, a classes file changed | the two judgments | 0m07s | passed |
| essential, j2g changed | the build and j2g's 6 steps | 14m57s | passed |
| the plan (`--full --plan`) | 79 steps, two plans | 2-3 s each | |

Peaks as GT6 measured them (diffcheck 25.2 GiB, the j2g steps 18-19.5, suite-go 9.3 / 11.7 tree); the gate's tree at most
43.2 GiB with the light steps beside one heavy process, the host's MemAvailable at least 17.6 GiB. The audit of the `:prog`
steps (`.tmp/gt5/audit-prog.txt`): oracle-go, goi-check, goi-aot-essential, java-check, suite-go loaded 66, 51, 24, 854
(the tests' own) and 153 namespaces, none of `arbace.j2g`, and read nothing the program host and their declarations do not
cover; java-check-judge and reap (stage 0, no record before a re-seed) read no j2g source.

**Slips and findings.**

- go-smoke was put on `:prog` and its audit refused it: `bin/arbace-go --gate` computes gate_key on its way to the cached
  build, which reads all 1,560 sources it hashes; back on `:gate`. A step's reads that only a key computation makes are reads
  all the same to strace.
- `ref_commit` (GTS35) was not in `bin/goi`'s `export -f` line: every error test's reference failed in the first gate; fixed.
- The per-process lock (GTS31 (b)) under contention: a step's heavy processes queue one by one, and the build of essential 1
  (four heavy processes, the runtime having changed) waited about three hours in all behind other agents' long holds, plain
  `flock big.lock` users coming in between them (GTS40).
- My first edit of the heavy lock went into `bin/repr-java`, which `repr_java_reader_hash` covers: it made the four provenance
  files stale; reverted, the lock put at `read-jdk`'s five callers instead.
- The coordinator's rule since the deadlock of 2026-10-29 (slot first, lock second: `.tmp/heavy flock big.lock CMD`) is what a
  GT5 gate does: it runs under `.tmp/heavy` and takes the lock per step or per process.

## Proposals (GTS40-GTS42)

- **GTS40 The lock held across a step's heavy processes.**
  - Options: (a) a step `:heavy :inner` whose tools lock per process keeps its ticket's place between them (bin/heavy-lock
    `--hold DIR`: the first heavy process of the step takes the lock, the ticket stays at the head until the step ends or idles
    for N seconds, its later heavy processes enter at once), so that a build's four processes queue once; (b) as built, one
    queue per process; (c) the step-level lock back for the builds (`go-build`, `fixpoint`: `:heavy true`).
  - *Recommended: (c) now, (a) if the everyday runs show it*: the builds are the steps whose heavy processes follow one
    another with little light work between them (essential 1: about three hours of queueing for 25 minutes of work); the others'
    light work (the shards' runs, the suite's runs) is what GTS31 meant to free, and it did (20-29 minutes waited beside it).
- **GTS41 Reads through a producer.**
  - Options: (a) as built: a consumer's reads of its `:uses` producers' inputs are covered and listed (advisory), the consumer
    declared to read them only to make the producer's output again (Java's levels through the read's cache); (b) refused, every
    such read declared (no cutoff for Java's levels, which read through `bin/repr-java read` on a cache miss); (c) the consumer
    run with the cache forced (`JAVA_CHECK_FORMS_ONLY=1`: a miss fails), so that it never reads the producer's inputs.
  - *Recommended: (c) at GT7, (a) until then*: (c) makes the claim checkable, a miss being a failure; it needs the read's
    cache present where the level runs, which the shared `GATE_JAVA_FORMS` gives.
- **GTS42 The essential gate's own exit criteria on `--full`.**
  - Options: (a) at GT7's clean run, then the two demonstrations again on its passes (a classes file, a j2g comment) with
    `--full --plan` after the tool's rebuild, recorded in the clean run's record; (b) a `--full` on this branch now (about five
    hours of the host's lock beside the other agents); (c) the essential gate's and the toy table's demonstrations only.
  - *Recommended: (a)*: the passes a `--full` makes are the clean run's to make; the mechanisms are the same code as the
    essential gate's, which ran them on the real table.

## Decided (2026-10-29): GTS40-GTS42

The user's decisions, all as recommended:

- **GTS40 (c) now, (a) if the everyday runs show it:** `go-build` and `fixpoint` are `:heavy true` again, so each holds
  the lock once for the whole step (`test/gate/steps.edn`). A ticket that keeps its place between a step's heavy
  processes (`bin/heavy-lock --hold`) waits until the everyday runs show it is needed.
- **GTS41 (c) at GT7, (a) until then:** for now, a consumer's reads of its producers' inputs are covered and listed as
  advisory. GT7's clean run runs Java's levels with the forms cache forced (`JAVA_CHECK_FORMS_ONLY=1`), where a cache
  miss fails.
- **GTS42 (a):** at GT7's clean run, the two demonstrations are repeated on its passes: a classes file, and a comment
  in j2g. `--full --plan` runs after the tool's rebuild, and the results go into the clean run's record.

## As built: GT7 (tooling) (2026-10-29)

Branch `gate-gt7`, from main `00ec2bf5` (REAP v2's second re-seed), main's `6ad08d82` merged (a fast-forward). Built: the tooling of GT7, the
clean run at a tag (§7), with the decided GTS18 (a), GTS19 (a), GTS30 (a), GTS33 (a)'s measurement, GTS37 (a), GTS41 (c) and
GTS42 (a); proved on the essential gate run clean. Not run here: the clean `--full` at `arbace-reaps-3-crops-v2` (GT7's exit
criterion, `test/gate/clean-arbace-reaps-3-crops-v2.edn`), the concurrent `--full` and the `--full` demonstrations: the main
session's, after the merge (the commands below). No shipped file changed.

**`bin/gate [--full] --clean [--tag TAG]`** (`make gate-clean`, `make gate-full-clean TAG=...`). In the invoking checkout,
`clean_launch` (in `bin/gate`, not `bin/lib`: nothing of it decides a step's outcome, so no key holds it):

- *The clone*: `git clone --shared --no-checkout` of git's common directory into `.tmp/gate-clean/SHA`, HEAD's commit checked
  out detached (an uncommitted change is warned of: the run tests the commit). Its `.tmp/` and `target/` are empty; `GOCACHE`
  is its own `.tmp/gocache`, `TMPDIR` its `.tmp/tmp`. The clone's git directory is its own, so `gate_env` makes its store, its
  `ARBACE_GATE_EXES` and `GATE_JAVA_FORMS` the clone's: no pass is read (an empty store, and `--rerun`), stage 0, the
  executables (G1: the fixpoint's `--g1` takes the clone's own fresh build) and javac's tool are built fresh.
- *The environment*: every `ARBACE_*`, `GATE_*`, `J2G_*`, `REPR_*`, `JAVA_CHECK_*`, `CLOJURE_TESTS_*`, `GOI_*`, `FROZEN_*`, `JAVAC_*`,
  `BOX_*`, `HEAVY_LOCK_*` variable and `GOCACHE`, `GOFLAGS`, `GOROOT`, `GOOS`, `GOARCH`, `GOMEMLIMIT`, `TMPDIR` dropped, but the
  caller's lock options (`ARBACE_HEAVY_LOCK`, by default the main checkout's `.tmp/big.lock`, `GATE_HEAVY_CMD`,
  `ARBACE_HEAVY_HELD`), `GATE_TEST_JOBS`, `ARBACE_GOROOT` and `JDK`. A caller that holds the big lock for the whole run passes
  `GATE_HEAVY_CMD=env` (serial: nothing beside it); by default the heavy steps take it in turn (`bin/heavy-lock`) as everyday.
- *The clone's own `bin/gate`* runs with `GATE_CLEAN_INNER=1`: first the pre-step `pins` (below), then the gate as ever with
  `--rerun`, serial (the essential phase too, in the table's order), every step under the audit (`audit_all`), `GATE_ALL_PARTS=1`
  (GTS19 (a): 85 steps in `--full`'s plan), `JAVA_CHECK_FORMS_ONLY=1` (GTS41 (c)), `GATE_CPU_LOG=1` (GTS33 (a)), and at the end
  the record `.tmp/gate/clean-record.edn`.
- *Afterwards*: the record copied to `test/gate/clean-TAG.edn` (TAG `--tag`, `GATE_CLEAN_TAG`, else HEAD's short SHA), the logs to
  `.tmp/gate-clean/SHA.logs/` (`gate/`: every step's log, `.mem`, `.audit`, `.paths`, `.loaded`, `.cpu.tsv`; `summary.txt`), the
  passes (each marked `:clean true`) copied into the invoking checkout's store beside its own (none replaced: `cp -an`, so an empty or unreadable pass left there stays, and the planner ignores it) and, when the run
  passed, the executables' and javac's tool's directories moved into the shared `ARBACE_GATE_EXES` where that key is absent
  (`GATE_CLEAN_PUBLISH=0`: neither), so that the everyday gate and the demonstrations find the clean run's passes and builds; the
  clone removed (on a failure kept without its Go cache; `GATE_CLEAN_KEEP=1` keeps it).
- `bin/gate [--full] --clean --plan` prints the plan such a run makes (an empty store and executables' directory, every part,
  every check run), on the invoking checkout's stage 0: `--full`'s is 85 steps, 3 always, 2 builds, 77 run, 3 after.

**The audit of every step** (GTS30 (a), `bin/lib/gate-run.bash`). With `audit_all` set, `run_one` runs each step's own command
(not its `:audit-cmd`: the full command, every corpus) under strace inside `step`, between the lock and busybox `time`: `env
ARBACE_LOADED_LOG=NAME.loaded strace -f ... -o NAME.fifo /usr/bin/time -v ... CMD`, the FIFO read at once by the reducer
(`audit_reducer`, `audit_reduce`: `tools/gateaudit`, built into the clone's `.tmp/gate-audit/`, the same code `--audit` uses since
this branch), into `NAME.paths`; then `audit_compare` runs `gate.audit` against the plan's `files.sha256`: `NAME.audit`, and
`NAME.audit-status` `ok`, `N undeclared`, `step-failed` (what a failed step read is not an audit) or an error. An undeclared read
fails the gate (the summary's `AUDIT 3 undeclared (...)` with the files) and the step's pass is not recorded (its key is known to
miss an input). A trace strace aborted (`ptrace(PTRACE_LISTEN)`) is run again, twice at most (`NAME.audit-aborts`). The builds
(`go-build`, `javac-tool`) are audited too, against their hosts' keys (`gate_key`, `arbace_javac_key`): a read outside them is a
build input the key misses. The pre steps are not (always run, never keyed). strace's cost lands in the step's wall time; its
CPU and peak are not counted (time measures the command), so the record's CPU seconds and peaks are the steps'.

**`bin/gate --pins [FILE]`** (`make gate-pins`), the clean run's first step: what the clone cannot make fresh, by its pins (§7):
TamaGo's go against `seed/goroot.sha256` (its sources' hash, `bin/lib/seed-go.bash`), jdk26u's commit against
`jdk/javac/platform.sha256`'s and the build tree's platform made and checked module by module (`bin/javac-vendor platform`, 9 s),
the system JDK (the reference javac: `javac 26`, its `release` file's digest, the `:jdk` host's identity), the frozen jar against
`test/oracle/frozen-jar.sha256` when `FROZEN_JAR` names it (the launcher passes the main checkout's
`.tmp/oracle-frozen/arbace-for-java-26-v4.jar`; without it the clone builds it from its tag and `frozen_jar` checks it), the tag
of the frozen tree `clojure/` (extracted by the clone's own git into its `.tmp/frozen`); `$GOROOT/test`'s digest is recorded,
not checked (no pin covers it: GTS50). About 10 s; exit 1 on a pin that fails, which stops the clean run.

**The record**, `test/gate/clean-TAG.edn` (the Clojure reader's format, written by `clean_record`): `:tag`, `:commit`, `:date`,
`:mode`, `:status`, `:wall-s`, `:host` (CPUs, memory, kernel), `:env`, `:pins` (`--pins`'s map), `:hosts` (the hosts' identities
of `hosts.edn`) and `:steps`, one map a step in the run's order: `:step`, `:kind`, `:status` (`:pass`, `:fail` with `:exit`,
`:not-run`), `:key`, `:wall-s`, `:cpu-s`, `:maxrss-kib`, `:tree-peak-kib`, `:wait-s`, `:inner-wait-s`, `:audit` (`:ok`,
`:step-failed`, `:none` for the pre steps, or the failure's text), and for a step whose programs run under `limited`
`:programs`, `:programs-cpu-s`, `:programs-timeouts` (each program's line in its `.cpu.tsv`). `bin/gate-demos --record` adds
`:demonstrations`. A rerun's merge (below) writes the record afresh from `:tag`, `:commit`, `:date`, `:mode`, `:status`, `:host`,
`:env`, `:runs` and `:steps`: `:pins`, `:hosts` and `:wall-s` are then each run's, in `:runs`, and `:demonstrations` are dropped,
so `bin/gate-demos --record` follows the last rerun.

**GTS41 (c), `JAVA_CHECK_FORMS_ONLY=1`** (`bin/java-check`): a run without the read level (interp, compiled, print) takes each
test's forms from the read's cache alone; a miss is not read but recorded (`WORK/forms-misses`, the test's result `fail the
forms cache missed`) and fails the run (`java-check: FAILED: N tests' forms not in the read's cache`). A run with the read level
(java-read, `--forms verify`) reads as ever, so the clean run exports it for the whole gate. A cached read failure is a hit (the
read's own verdict). Not run here: javac's tool exists at no key yet (the clean `--full` makes it).

**GTS33 (a)'s measurement** (`bin/lib/limit.bash`): with `ARBACE_CPU_LOG` set, `limited_cpu` runs the program under busybox time
and appends its status, wall, user and system seconds and command to that file (a time killed by the wall cap writes no
times); the status is the one a shell gives (time's signal number mapped back to 128+N: 137 and 152 still read as timeouts).
The clean run sets it per step (`NAME.cpu.tsv`). Recording the limits from it is GTS51. (`bin/lib/limit.bash` is in `gate_key`:
this change rebuilds the executables once.)

**GTS37 (a), `bin/gate --full --concurrent`** (`make gate-full-concurrent`): the run re-executes itself under `bin/heavy-lock`
(the host's big lock taken in turn, once, for the whole run; `GATE_CONCURRENT_HELD=1`: the caller holds it), drops the
`ARBACE_HEAVY_HELD` that gives it, sets `GATE_FULL_PARALLEL=1` and `GATE_HEAVY_CMD="flock .tmp/gate-concurrent.lock"`
(`GATE_CONCURRENT_LOCK`): the `:heavy true` steps and the `:inner` steps' heavy processes serialize on that private lock
(`ARBACE_HEAVY_CMD`, `bin/lib/heavy.bash`), the light work beside them, the peaks in the `.mem` files and `mem.tsv` as ever. Tested
on a toy table: a step's environment had `ARBACE_HEAVY_CMD=flock .../own.lock`, no `ARBACE_HEAVY_HELD`, the big lock the toy's.

**GTS42 (a), `bin/gate-demos [--record FILE]`** (`make gate-demos RECORD=...`) and `bin/gate [--full] --plan --builds` (the builds
the plan needs run as the gate runs them, then the plan on their units). In a scratch worktree of HEAD (`.tmp/gate-demos/SHA`, the
store, the executables and the lock shared through git's common directory): the base plan; a comment line appended to
`test/java/divergences.edn`, `--full --plan`; a comment line added to `arbace/j2g/out.ae`, `--full --plan --builds` (the
executables and javac's tool at the changed key); each reverted. Each plan's steps by decision into
`.tmp/gate-demos/SHA.edn` and, with `--record`, the clean run's record's `:demonstrations`; the j2g change's new builds removed.
Plans and two builds (about 20 minutes and the lock), no check; `--essential`: the essential gate's plans, one build. The demos'
plans run with `GATE_CANARY=0`.

**The toy table** (`.tmp/gt7/toy/toy.edn`, `run.sh`: the inner mode on steps that read `gt7-toy/` files): a declared read
`audit ok`; an undeclared one `AUDIT 1 undeclared` naming `gt7-toy/b.txt`, the gate failed and its pass not recorded; a failing
step `not audited (the step failed)`; the build and the heavy step audited; a `limited` step's two programs in its `.cpu.tsv`;
the passes `:clean true`; the record read back by the Clojure reader on stage 0.

**The clean audit's findings** (the essential gate clean, three runs; every one fixed, the third passed with every audit ok):

- *`go-build` read 2,160 files its key does not cover*: `tamago/goroot/` (2,152: the tamago configurations of goi's table, which
  the executables embed, `bin/goi table --configs ...,tamago/amd64,tamago/arm64`) and `tools/godump/` (8: the key of the linux
  std's read the table is made from). A change to either kept the gate's executables, their table stale: `gate_key`
  (`bin/arbace-go`) and `arbace_javac_key` (`bin/lib/javac-key.bash`) now hash both, and `gate.audit`'s `:gate` and `:javac`
  hosts cover them. GT4 never audited the builds; the clean run's audit of every step is what found it.
- *`bin/heavy-lock`* in every `:inner` step (diffcheck, java-compiled, suite-aot-essential, programs, goi-aot-essential): the
  tools' `ARBACE_HEAVY_CMD`, which takes the lock and decides nothing; `gate.audit` counts it with the gate's logic.
- *`goi-aot-essential` loaded `arbace.j2g.zlib`*, one of its `:never-loads` (`arbace.j2g`): `arbace.go.table` compresses goi's
  table with it, and a cold run makes the table (GT5's audit ran on a cached one). goi's four steps (goi-check,
  goi-aot-essential, goi, goi-aot) now name j2g's other 19 namespaces one by one: a zlib change reruns them.
- *`fixedbugs/issue21576.go` failed under gc and goi alike*: it runs `go run` within a minute, and found the host's Alpine go
  1.27.2 on PATH (pinned by nothing), which with the clone's empty `GOCACHE` compiled std past the minute; the log's
  timestamps then differed. `bin/goi check` puts TamaGo's `bin/` first on its programs' PATH (the 26 programs of
  `$GOROOT/test` that run the go command run the pinned toolchain, whose cache the references warm); the gate-wide fix is GTS52.
- *`gcgort.go` timed out* in the second run, alone too: 53 s of CPU (36 s of it system time) against `limited 10`'s 50, on a
  loaded host (diffcheck took 23:50 in that run, 11:17 and 11:38 in the others). Its own limit is 20 s in
  `test/goi/timeouts.txt` (100 s of CPU); its measured times are GTS51's data.

**The runs** (`.tmp/heavy bin/gate --clean --tag gt7-essential` in this worktree; each built stage 0, the executables and the
test build fresh in an empty `GOCACHE`; the logs and records in `.tmp/gt7/run{1,2,3}/`):

| run | commit | result | time |
|---|---|---|---:|
| 1 | `ddc55365` | 4 checks' audits failed (heavy-lock), go-build's (2,160), goi-aot-essential's (zlib); goi-check failed (issue21576.go) | 76m42s |
| 2 | `9961d166` (the fixes) | every audit ok; goi-check failed (gcgort.go's CPU limit) | 87m04s |
| 3 | `97f8367c` (its limit) | **passed**, every step audited ok; 15 passes published, the executables published | 86m06s |

The third run step by step (wall m:s, CPU minutes, the largest process's peak and the tree's, GiB), against the keyed essential
gate's latest passes (main's, concurrent, warm caches, no audit):

| step | clean | CPU | peak / tree | keyed | |
|---|---:|---:|---:|---:|---|
| pins | 0:05 | 0 | 0.1 | — | new |
| stage0 | 2:28 | 14 | 9.3 / 9.2 | 0:00 | kept by its pins everyday |
| go-build | 16:54 | 103 | 18.8 / 18.7 | 0:00-15:00 | one j2g run (the host's runtime the checkout's) |
| go-smoke | 2:07 | 1 | 0.8 / 0.6 | 1:59 | |
| suite-go | 3:26 | 21 | 9.4 / 12.7 | 2:01 | |
| oracle-go | 1:24 | 2 | 0.8 / 3.2 | 1:08 | |
| diffcheck | 11:38 | 128 | 26.2 / 26.2 | 9:55 | |
| goi-check | 14:01 | 47 | 6.1 / 3.2 | 1:21 | gc's references and the corpora's reads made cold |
| goi-aot-essential | 3:40 | 16 | 7.8 / 6.5 | 1:18 | |
| java-check | 0:28 | 3 | 0.4 / 1.7 | 0:34 | |
| java-check-judge | 0:02 | 0 | 0.3 | 0:02 | |
| java-compiled | 13:16 | 63 | 18.9 / 18.9 | 5:14 | its program built cold |
| suite-aot-essential | 10:11 | 40 | 18.1 / 18.1 | 6:31 | |
| programs | 4:19 | 24 | 18.9 / 18.9 | 4:10 | |
| generated | 0:04 | 0 | 0.4 | 0:03 | |
| j2g-edge | 1:31 | 10 | 6.0 / 3.1 | 1:19 | |
| reap, provenance | 0:02 | 0 | 0.3 | 0:02 | |
| **total** | **86:06** | | gate tree 25.8 max | 56:56 (GT5's essential 2, every check run) | serial and audited against concurrent |

The audit's cost is in the wall times only (strace traces the file calls and `clone`; the CPU and peaks are the commands'): the
light steps moved by seconds, the heavy ones by their cold caches more than by the trace. The record (`.tmp/gt7/run3/
clean-gt7-essential.edn`) reads back with the Clojure reader; it is not committed (the tag's is the exit criterion).

**The demonstrations, on the essential gate** (`bin/gate-demos --essential --record`, after run 3, on its passes; `--essential`
plans the essential gate, GT5's own criteria; `.tmp/gt7/demos-essential.txt`, the record with `:demonstrations` in
`.tmp/gt7/demo-record.edn`): nothing changed, 14 of 15 checks skipped (the canary ran: `GATE_CANARY=0` in the demos' plans
since); a classes file, `java-check-judge` and `reap` to run (and the canary), the other 12 skipped; a j2g comment, after the
executables' rebuild (11:08, units differing in `arbace.j2g.out`), go-smoke, diffcheck, java-compiled, suite-aot-essential, programs,
generated and j2g-edge to run, the five `:prog` checks (suite-go, oracle-go, goi-check, goi-aot-essential, java-check) skipped;
the rebuilt directory removed. The `--full` demonstrations need the clean `--full`'s passes and javac's tool: the main session's.

**`bin/gate --full --clean --plan`** here: 85 steps, 3 always, 2 builds, 77 run, 3 after (the 6 `:clean-only` parts of
repr-go-native included; `.tmp/gt7/clean-plan-full.txt`).

**For the main session** (after the merge; each from the main checkout, the quiet-host file up while the clean run runs):

- the clean `--full` at the tag: `touch .tmp/gt7.quiet; .tmp/heavy bin/heavy-lock env GATE_HEAVY_CMD=env bin/gate --full --clean
  --tag arbace-reaps-3-crops-v2; rm .tmp/gt7.quiet` (the big lock held once from outside for the whole run; serial, so
  nothing beside its steps), then commit `test/gate/clean-arbace-reaps-3-crops-v2.edn` with the tag's journal entry;
- the demonstrations on its passes: `.tmp/heavy bin/gate-demos --record test/gate/clean-arbace-reaps-3-crops-v2.edn` (two builds,
  the executables' and javac's tool's, under the lock; plans otherwise);
- the concurrent `--full` (GTS37 (a)): `.tmp/heavy bin/gate --full --concurrent --rerun` (`--rerun`: every check runs, else the
  clean run's passes skip them), its peaks in `.tmp/gate/*.mem` and `mem.tsv`.

## Proposals (GTS50-GTS57)

- **GTS50 `$GOROOT/test` pinned.**
  - Options: (a) `seed/goroot.sha256`'s hash, or a second line of it, covers TamaGo's `test/` beside `VERSION` and `src/`,
    checked by `--pins` and `bin/seed`; (b) as built: its digest recorded in the clean run's `:pins`, checked by nothing.
  - *Recommended: (a)*: goi's checks, repr/go's corpora and `$GOROOT/test`'s references read it, and the steps declare
    `seed/goroot.sha256` as its pin, which does not cover it; 3,516 files, a second of hashing.
- **GTS51 The CPU limits recorded from the clean run (GTS33 (a)'s second half).**
  - Options: (a) `bin/goi check --record-cpu` and `bin/java-check --record-cpu` read a clean run's `NAME.cpu.tsv`
    (`.tmp/gate-clean/SHA.logs/gate/`), write each program's CPU seconds beside its reference (`test/goi/cpu-linux-amd64.tsv`,
    `test/java/cpu-jdk26.tsv`), and `limited` takes three times the recorded time (at least the default's floor) where one is
    recorded; (b) the same from a second, unaudited quiet run; (c) the factor of five kept.
  - *Recommended: (a)*: the audit traces the file calls alone (`--seccomp-bpf`), which a program's CPU time barely sees; the
    clean run is the quiet run the decision asked for, and its record names the commit the times belong to.
- **GTS52 The host's `go` on PATH.**
  - Options: (a) `gate_env` puts TamaGo's `bin/` first on every step's PATH (and `bin/lib/tmpdir.bash` for the scripts outside
    the gate), so that a program or script that runs `go` runs the pinned toolchain; (b) per tool, as built for goi's check.
  - *Recommended: (a)*: the clean run found `$GOROOT/test`'s programs that run the go command (26 of them) on the host's
    Alpine go 1.27.2, pinned by nothing, and "no build may use the host's go"; one place covers every step.
- **GTS53 Stage 0's key and audit.**
  - Options: (a) stage 0 kept by its pins and by `bin/seed` and `bin/lib/seed-go.bash`'s digests, and audited at the clean run
    against them; (b) as built: kept by the seed's and Go's pins alone, never audited (a `:pre` step).
  - *Recommended: (a)*: a change to the scripts that build stage 0 keeps a stage 0 they no longer make; the cost is a second
    of hashing.
- **GTS54 The clean run's order.**
  - Options: (a) serial, as §7 and as built (the quiet times calibrate the limits and the budgets); (b) by chain under the
    audit, the heavy steps on a private lock (`--concurrent`'s protocol), its times then not quiet.
  - *Recommended: (a)*: the essential gate took 77 minutes clean and serial with every step traced against 57 keyed and
    concurrent with every check run (GT5's essential 2); the `--full` clean run is the tag's, once.
- **GTS55 The clean run's passes published.**
  - Options: (a) as built: its passes (`:clean`) into the shared store beside the everyday ones, its builds into the shared
    executables' directory where absent, so that the next gates and the demonstrations start from them; (b) kept in the clone
    (the record alone survives).
  - *Recommended: (a)*: the passes are keyed by content like every other, and the demonstrations (GTS42 (a)) are to run on
    them; `GATE_CLEAN_PUBLISH=0` keeps a run apart.
- **GTS56 The frozen jar at the clean run.**
  - Options: (a) as built: the main checkout's `.tmp/oracle-frozen/` jar, checked by its pin; (b) built in the clone from its tag
    (the frozen branch's own build, a JVM build of minutes).
  - *Recommended: (a)*: the pin is the jar's identity, and the jar's build belongs to the frozen branch's record, not the
    commit's; (b) when no jar is there, as built.
- **GTS57 A kept build that waits for the lock.**
  - Options: (a) `go-build` and `javac-tool` look for their key's directory before the lock (`bin/arbace-go --gate-build
    --check-cached`, `bin/javac-vendor tool --check`) and run without it on a hit; (b) as built: the whole step under the lock.
  - *Recommended: (a)*: this branch's last essential gate skipped 14 checks on the clean run's passes and found the executables
    the clean run published, and still waited 10m15s in the queue for a build of 0 seconds.

**Slips.** Two commands redirected stderr to `/dev/null` (a check of the record and a loop over the store's passes, both
read-only); `bin/gate-demos` was edited (by `sed -i`, a new file) while a run of it executed; the toy's first table named
`bin/lib` in a `:cmd`, which the planner refused (a test file, fixed).


## Decided (2026-10-29): GTS50-GTS57

The user decided all eight as recommended. GTS50 (a), GTS52 (a) and GTS53 (a) are built before GT7's `--full
--clean` run, so that the run proves them, and GTS57 (a) with them (branch `gate-gts5x`). GTS51 (a) comes after the
clean run, from its CPU log. GTS54 (a), GTS55 (a) and GTS56 (a) are as built.

## As built: GTS50, GTS52, GTS53, GTS57 (2026-10-29)

Branch `gate-gts5x`, from main `abc1316c`. Built before GT7's `bin/gate --full --clean` run, which is to prove the first
three; the four decided as recommended (GTS50-GTS57). No shipped file changed (the seed, `arbace/`, `go/`, `overlay/`,
`jdk/`, `tamago/` are as they were). The scripts `bin/seed`, `bin/arbace-go` and `bin/lib/seed-go.bash` are in `gate_key`:
the first gate on this branch builds the executables once (and javac's tool once, in `--full`).

- **GTS50 (a), `$GOROOT/test` pinned.** `seed/goroot-test.sha256` ("`<SHA-256>  go1.27.1`": sha256sum's lines of every file
  under TamaGo's `test/` in the C locale, hashed again: 3,516 files, a second), `seed_go_test_hash` in `bin/lib/seed-go.bash`.
  `bin/gate --pins` checks it (`pins: $GOROOT/test ...: seed/goroot-test.sha256's`; a changed digest fails, tested) and no
  longer only records it. Deviation from the proposal's wording: a file of its own, not a second line of
  `seed/goroot.sha256`, which is in `gate_key`, in stage 0's identity and in the pins of every step on `:go`: a change to `test/`
  would have reran what never reads it. The six steps that declare `seed/goroot.sha256` as the pin of `$GOROOT/test` (goi,
  goi-aot, goi-check, goi-aot-essential, repr-go, repr-go-native) declare the new file beside it.
- **GTS52 (a), the host's `go`.** `gate_env` (`bin/lib/gate-run.bash`) puts `${ARBACE_GOROOT:-/root/tamago-go}/bin` first on
  `PATH`: every step, the tools and the audit inherit it. `bin/lib/tmpdir.bash` (the scripts run by hand) is not changed: it is
  in `gate_key` and would rebuild the executables for nothing the gate needs (GTS60).
- **GTS53 (a), stage 0's key and audit.** `bin/seed --build`'s pins file (`target/seed/pins`) holds the digest of `bin/seed` and
  `bin/lib/seed-go.bash` (a change to either builds stage 0 again, 15 s warm, 2.5 minutes cold), and `hosts.edn`'s `:stage0`
  (`plan_inputs`) the same digest: every step on `:stage0` is rekeyed by a change to either script, as it already was by the seed's
  and Go's pins. The `stage0` step declares `:hosts [:stage0] :inputs [:lib-base]` and an `:audit-cmd` that forces the build
  (`ARBACE_SEED_FORCE=1`); `audit.ae`'s `:stage0` host covers the seed's tar (held by its pinned hash), `bin/seed` and
  `bin/lib/seed-go.bash`. Audited by `bin/gate --audit stage0` (now allowed for this one `:always` step: 7 declared files, 0
  undeclared after the tar was declared, which the first audit found) and by the clean run: `bin/gate --clean`'s inner gate
  runs the pre step `stage0` under strace and compares it with the plan's files once the plan exists (`stage0's audit`; an
  undeclared read fails the gate; `stage0.audit-status` reaches the record's `:audit`). Tested on a toy table in inner mode
  (`ok  stage0's audit`; stage 0 kept there: a real clone builds it).
- **GTS57 (a), a kept build and the lock.** `bin/arbace-go --gate-build --check-cached` and `bin/javac-vendor tool DIR --check`
  say, with their own key test, whether the build is there (exit 0); `run_one` asks (`build_cached`, keyed on the step's name)
  for a `:heavy true` `:kind :build` step and runs it without the lock on a hit (the command then only prints that it is
  cached). A miss goes through the lock as before.

**Runs** (this worktree; the logs `.tmp/gate-run{1,2,3}.log`). `bin/gate --pins` ok (`$GOROOT/test` 812ac548..., a wrong digest
fails); `bin/gate --full --clean --plan` 85 steps (3 always, 2 builds, 77 run, 3 after), as before; `bin/gate --audit stage0`
ok (7 declared files, 0 undeclared; 19 s); `make check-makefile` ok. The essential gate: run 1 built the executables (go-build
11m08s, 89m CPU, 19.2 GiB) and then waited hours in the lock's queue behind another agent's `repr-c` job (the run was lost before
its end; a killed run left an empty `.tmp/repr-go/forms/linux-dirtest`, which made goi-check and goi-aot-essential fail with
"no forms of a main package" in run 2: scratch, removed); run 2 (11m01s) ran diffcheck, java-compiled, suite-aot-essential and
programs; run 3 passed (2m52s: goi-check and goi-aot-essential again, the rest at their passes). **GTS57**: in runs 2 and 3
`go-build` was `ok (0m00s ...)`, its `.cached` file "the cached executables (their inputs unchanged, key d24c0b71ce32)", its
wait 0, no ticket in the lock's queue (the previous essential gate waited 10m15s for the same). Not run: the clean essential
gate (about 90 minutes; the stage 0 audit of a real build is proved by `--audit stage0`, the inner mode's glue on a toy table
where stage 0 was kept), `--full`, the javac-tool path of GTS57 (the same code, `bin/javac-vendor tool DIR --check`, not exercised).

**Proposals.**

- **GTS60 `PATH` for the scripts run by hand.**
  - Options: (a) `bin/lib/tmpdir.bash` puts TamaGo's `bin/` first on `PATH` too; (b) the same change at the next change that
    rekeys the executables anyway; (c) as built: the gate's steps alone.
  - *Recommended: (b)*: nothing in the gate reaches the host's `go` any more; `tmpdir.bash` is in `gate_key`, so (a) now costs an
    8 minute build and a rerun of the keyed checks on this branch for a convenience outside the gate.
- **GTS61 The kept-build check as data.**
  - Options: (a) a step key `:cached-cmd` (an unkeyed column of `plan.tsv`) in place of `build_cached`'s two cases; (b) as built.
  - *Recommended: (b)* while there are two builds: the command and its check live in the same two scripts; (a) when a third
    build step appears.

## Decided (2026-10-29): GTS60-GTS61

The user decided both as recommended: GTS60 (b), so `bin/lib/tmpdir.bash` puts TamaGo's `bin/` first on `PATH` at the
next change that rekeys the executables anyway (NH11's merge after the tag is one); GTS61 (b), as built.

## As built: GT7's fix round (2026-10-30)

Branch `gate-gt7fix`, from main `68b2bba6` (the commit of GT7's first clean `--full`, `bin/gate --full --clean --tag
arbace-reaps-3-crops-v2`, started 2026-10-29 16:59; its summary `.tmp/gt7-full/run.log`, its clone
`.tmp/gate-clean/68b2bba6.../`). Built: the fixes of what that run found, a watchdog for the audit's reducer, the
audit's rule for hashed-only reads, and `bin/gate --clean --only`, the rerun of some steps merged into the record. No
shipped file changed: nothing under `arbace/`, `go/`, `overlay/`, `jdk/`, `tamago/`, `seed/`; `bin/lib/gate-run.bash`
and `test/gate/plan.ae`, which every key holds, are unchanged too (below: the rule that lets a rerun keep the
other steps' passes), and so are `gate_key`, `arbace_javac_key` and the program hosts' identities.

**The first clean run's findings** (status by step in the clone's `.tmp/gate/*.status`, `*.audit-status`):

| finding | cause | fix |
|---|---|---|
| `goi-check` failed: `gcgort.go` timeout (20 s) | 112 and 118 s of CPU (94 and 105 s system time: the GC's threads on 64 CPUs under ptrace) against `limited 20`'s 100 (`goi-check.cpu.tsv`; 32 s quiet unaudited, 37-53 s loaded at GT7's essential runs) | `test/goi/timeouts.txt`: 60 (300 s of CPU, 2.5 times the audited time) |
| `goi` failed: `fixedbugs/issue13160.go`, `issue13169.go` timeouts (10 s), gcgort.go again | 52 and 50 s of CPU (47 and 16 s system time), the retry alone the same (`goi.cpu.tsv`): goroutines and the GC under ptrace | 30 each (150 s) |
| `goi-aot` failed: `gc2.go`, `heapsampling.go` timeouts (10 s) | compiled by gc, 40 to 52 s of CPU at both tries (`goi-aot.cpu.tsv`; the GC on 64 CPUs) | 30 each |
| `repr-go` frozen 3.5 hours under the audit, killed at 04:08 (137) | the reducer stopped reading strace's FIFO (`repr-go.paths` stopped at 40 × 64 KiB, its last full buffer, at 00:42, during the second conversion, `$GOROOT/test`'s); strace blocked on the full FIFO, every traced process on strace. Once the reducer was killed strace wrote on (89 MB of `Broken pipe` in the log within a minute): the FIFO was full and strace alive, so the reader did not read with data pending. The reducer has no goroutine pipeline and no bounded channel: one goroutine reads the FIFO (an `os.Open`ed FIFO is non-blocking and waits in Go's netpoller), parses, writes a regular file. Not reproduced (a stress run of 8 parallel tree walks through the FIFO, `.tmp/gt7fix/`, read it all); the futex wait the main session saw is what a Go program parked on its netpoller, or one stopped, shows | the reducer reads the FIFO by a blocking descriptor (`syscall.Open` + `os.NewFile`: not pollable, plain `read(2)`, no netpoller between strace's writes and the reader) and ignores SIGTSTP, SIGTTIN, SIGTTOU; a **watchdog** (below) turns any stall into a loud failure in minutes. A second cause, found by tracing the step here: under strace repr-go's tens of concurrent Go builds and gocmp runs (GOMAXPROCS 64 each) preempt their threads by SIGURG, each signal a ptrace stop that strace's one thread serves (24% of a std build's trace lines; here a `compile` at 1,396 s system and 187 s user time, `go list` at 1,991 s user, 150-220 signals queued each, strace at 96% CPU): `roundtrip amd64` traced did 73 of 2,080 packages in 100 minutes, the reducer keeping up (its heartbeat: 6.5 GB read, nothing pending). `export GODEBUG=asyncpreemptoff=1` in repr-go's `:cmd` (cooperative preemption only; the tools' outputs do not depend on it): the same traced roundtrip **passed in 20 minutes** (1,206 s, no regression), audit ok once `tamago/goroot/go/go/` was declared (go/parser's forms, which stage 0's goi interprets for the native reader until the re-seed that carries GP7) |
| 7 Java steps' passes not recorded, 2,581-2,603 undeclared each | `bin/java-check` (the forms cache's reader key) and `bin/clojure-tests --java-fixtures` (the provenance's host) call `repr_java_host`, whose `arbace_javac_fresh` computes `arbace_javac_key`: `xargs sha256sum` over every source of javac's tool (2,601 files: `tamago/goroot/` 2,269, `arbace/lang/` 142, `go/arbace/` 142, `arbace/j2g/` 20, repr/haskell, rust and c 19, `tools/godump/` 8, `go/arbace.ae`). On `:javac-prog` (GT5) the audit covers only the rest key's files, the sources being in the tool's units. GT5 audited the `:prog` steps but never the `:javac-prog` ones (no tool at its key); go-smoke's like case went back to `:gate` | the reducer marks a read by `sha256sum` **H** (hashed only); `gate.audit` covers a hashed-only read of a file in the full key of a step's program host or of its `:uses` producers' (on `:prog` gate_key's files, on `:javac-prog` arbace_javac_key's): the identity check, which GT5's design keys by the units instead. A read by any other process stays a read. Proved: `repr_java_host` traced alone with the new reducer, 4,848 H lines, 26 R; `gate.audit` as java-fixtures: **0 undeclared, 2,601 hashed only, covered** (the run's 2,601 exactly). The steps themselves traced (`.tmp/gt7fix/trace.sh`, step()'s strace and FIFO with the new reducer, javac's tool of the clean clone copied): java-classes (`--only` its audit subset) and java-forms-verify **audit ok**, 2,601 hashed only; java-fixtures read 140 of `arbace/lang/` for real (`bin/repr-java declarations`: the runtime's Java forms, javac's class path for the fixtures), hidden among the hashed in the first run: `arbace/lang/` declared, then audit ok |
| java-compiled-full: 19 undeclared | the same key computation (repr/haskell, rust, c: in arbace_javac_key, not in gate_key), the step on `:gate` with `:uses java-read/forms.sha256` (`:javac-prog`) | covered by its producer's host (above) |
| java-print: `test/jrt/classfile.ae`; java-forms-verify: `test/java/check-read.edn`, `test/java/divergences.edn` | real reads (the print level's class files; `--forms verify` judges the read) beside the 2,601 | declared |
| repr-go-native.box (`:clean-only`): `bin/build-go` | the box's packages built for the comparison | declared on the part |
| programs-full: `bin/repr-clojure` | `--build-program` translates a sample's `.clj` with repr/clojure (REAP7b) | declared |
| javac-tool: `bin/javac-vendor`, `jdk/javac/provenance.edn` | `jdk/javac/provenance.edn`: hashed by `bin/arbace-go`'s `reader_key` (the compiled reader's cache, `find jdk/javac ... \| xargs sha256sum`); `bin/javac-vendor`: the build's own command, which `arbace_javac_key` does not hash: a real gap (a change to `tool` keeps a stale tool) | the hashed read covered as a build's inner cache key; `bin/javac-vendor` a known gap: the step's `:audit-known` (new; the audit reports it as `KNOWN GAPS`, not failing) until GTS72 decides: adding it to the key rekeys every step |
| repr-java failed: the baseline's `clojure/lang/Range.ae` | RPS151 (a) (JN9f, `2a2925fc`: a constant's widening and boxing written) changed it; `test/repr/java/expected/baseline.sha256` was not updated (no `--full` since GT5). Deterministic: two conversions here on the clone's tool gave the same new hash | the manifest line (`bin/repr-java check --update`'s line, from the conversion) |
| repr-java-roundtrip.jdk failed: `java/time/format/Parsed.ae` forms and ae, `{:tag Long} \| nil` | RPS151 again: the converter writes `^Long (Long/valueOf (if ...))` for a primitive conditional passed as a Long, the printer `Long.valueOf(...)`, which reads back untagged (an explicit `Long.valueOf` needs no tag) | a known difference with its reason (`test/repr/java/roundtrip/jdk-known.edn`); the converter's fix changes `jdk/forms` (shipped): GTS75. Re-judged here on the clone's F1 and F2: exit 0. The text level's "anew 39 fail" (javac rejecting printed files, compiled again with their originals) is as its references record it and failed nothing: not clean-only |
| java-judge failed: 272 new levels disagreements, 1 print test in no class | the six levels' records predate GT6's CPU limits and JC6b: 437 compiled and 253 interp tests recorded as timeouts or failures now pass (272 of them compiled only: `levels-known.edn`; wrong: the bug of "As built: GT7's reruns"); `t03447` TestFloatVect's print differs by a constant's shape, `0 \| (float 0.0)` (RPS151's widening) | the records written from the run's saved results (`bin/java-check --judge --record`: `check-{interp,compiled,classes,print}.edn`, `levels-known.edn`); `t03447` in `:print-shapes` (its title names a constant's shape); the judgment again: 0 problems. The interp level's load failures (`ClassNotFoundException: javax.crypto.Cipher`, `No accessible method newDecoder`, ...) are as `check-interp.edn` recorded them (0 regressions, 0 changed): not `JAVA_CHECK_FORMS_ONLY` nor GT5's split, they list as disagreements because the same tests now pass compiled. Not recorded: diagnostics' `t07536`, whose message depends on the checkout's path length (GTS76), a non-failing "changed" |

**The reducer's watchdog** (`tools/gateaudit/watch.go`). A reducer whose input is a FIFO writes a heartbeat beside it,
`NAME.fifo.progress` ("UNIX-TIME BYTES-READ LINES PENDING", every 5 s from a goroutine of its own; PENDING by
FIONREAD), and starts itself again as its watchdog (`-watch PID`), in a process group of its own. Every
`GATE_AUDIT_POLL_S` (30) seconds the watchdog calls the reducer stalled when, for `GATE_AUDIT_STALL_S` (600) seconds,
its heartbeat is stale (it does not run: stopped, or its runtime wedged), or bytes wait in the FIFO and none is read,
or when the reducer is gone while strace still holds the FIFO (twice in a row). Then: the reason in
`NAME.reduce.stalled` and appended to `NAME.log`, strace's process tree (the step's traced processes first, then
strace) and the reducer SIGKILLed by PID; the step ends with 137, `bin/gate`'s summary says `AUDIT STALLED NAME:
reason` and fails, the clean record's `:audit` is `"reducer stalled: ..."`; `bin/gate --audit` the same. The watchdog
never opens the FIFO (it finds strace by `/proc/PID/fd` links) and exits with the reducer, or when the path names another file
(rerun 3, below: the FIFO's device, inode and change time as it started). It lives in the reducer
and `bin/gate`, not in `bin/lib/gate-run.bash`, whose change would rekey every step (the rule below); the runner
starts the reducer as before (`GATE_AUDIT_WATCH=0`: no watchdog). Tested (`.tmp/gt7fix/reducer-test.sh`, a traced
loop of `cat` and `ls` through a FIFO as `step()` runs it): a normal run, no watchdog left; a reader that stops reading
(`GATE_AUDIT_TEST_STALL_AFTER=3000`): `64730 bytes wait in the FIFO and none was read for 8 s`, the step 137 in 15 s; a
SIGSTOPped reducer: `its heartbeat is 8 s old`; a SIGKILLed reducer: `the reducer exited while strace still writes`;
the same lines as before on a regular file (3,877 lines of a 46,395-line trace, byte for byte against the old
reducer); through the gate, a toy step (`.tmp/gt7fix/toy2/stall.edn`): `FAILED toy-busy`, the next step ran, `AUDIT
STALLED toy-busy: 64832 bytes wait ...`, the gate failed, the record's `:audit "reducer stalled: ..."`.

**`bin/gate [--full] --clean --tag TAG --only STEP,...|failed|changed`** (`make gate-full-clean-only TAG=... [ONLY=...]`,
`test/gate/clean.ae`). The clone, its empty caches and its pins as `--clean`; the base is `test/gate/clean-TAG.edn` (the
record so far) and the logs of its runs, `.tmp/gate-clean/SHA.logs/` (the rerun's own `SHA.logs` or, at a commit run
before, `SHA.logs.N`). After the first plan `gate.clean select ... builds` drops the builds no selected check needs;
after the builds `select ... checks` decides each check:

- *selected*: the steps named (a step with parts names its parts), `failed` (the base's steps that did not pass clean
  with their audit ok, and those it does not hold), `changed` (the steps whose key material, `plan/NAME.inputs` less
  the producers' output digests, differs from the run they passed at), closed over `:uses` both ways (a producer's
  output exists in the fresh clone only by running it; a consumer of a rerun producer is keyed by what it makes again);
  run and audited as in a clean run;
- *every other check*: skipped on its clean pass (`skipped NAME (passed clean at SHA, its key unchanged ...)`), and
  **the run stops** when one of them changed (`N steps not selected have changed since their clean pass, their keys not
  the ones they passed at: ... (add them, or: changed)`).

At the end `gate.clean merge` writes the record: the base's steps with this run's in their place, each step with
`:run`, an index of `:runs` (each run's commit, date, mode, status, selection, logs, pins and hosts), `:commit` the
latest run's, `:status :passed` when every step passed clean with its audit ok. **What the record means**: every
step passed in a fresh clone with empty caches, audited, at the key the record gives it; a step rerun passed at a
later commit, and at that commit every step not rerun had the key it passed at (the selection checked their material
line by line), so each pass still stands for the tag's commit's inputs. The rule chosen (GTS73 (a)): a rerun may be at
a new commit when its differences touch only the rerun steps' keys; a fix that touches the gate's logic, gate_key or a
host's identity rekeys every step, and `changed` then selects them all. Tested on a toy table (`.tmp/gt7fix/toy2/`,
the inner mode): run A (every step; one failing, one audit undeclared); run B1 `--only failed` after a change to a
passed producer's input: **refused**, `toy-read` named; run B2 `--only failed,changed`: the build not needed (no
selected check needs it), the two failed steps, the changed producer and its consumer (`a consumer of a step rerun`)
ran, the other two skipped on their clean passes, the merged record `:status :passed` with `:run 0` and `:run 1` steps.

**Which fixes change a check's results, which only the gate.** Only the gate (the audit, the declarations, the
record): the reducer and its watchdog, the H rule, `:audit-known`, the declarations of java-fixtures, java-print,
java-forms-verify, programs-full, repr-go and repr-go-native.box, `--only`. A check's verdict: the five programs' limits
(goi-check, goi, goi-aot: a timeout becomes a pass), repr-go's `GODEBUG` (the same results, in minutes instead of
hours), the baseline manifest (repr-java), Parsed.ae's known difference (repr-java-roundtrip.jdk), the Java levels'
records and `t03447`'s class (java-judge, and java-check-judge's essential subset). No program's behaviour changed.

**What the rerun selects** (`select` on this branch's plan with the clone's units, against the first run's statuses so
far; `.tmp/gt7fix/sel.tsv`): the failed and unrecorded steps (goi-check, repr-java, repr-java-roundtrip.jdk, the seven
Java levels, java-judge, programs-full, repr-go and the steps after it the first run had not reached) and the steps
this branch's records rekey: through `test/goi/timeouts.txt` (`:goi`: goi-aot-essential, reap and repr-go-native's 22
parts), `test/java/check-*.edn` (java-check, java-check-judge, java-compiled, reap), `test/repr/java/`
(`:repr-java`: javac-classes, javac-verify, jrt-convert, repr-java-roundtrip's other parts, the 19 parts of
repr-java-parse, -front, -attr, -nojavac). The other steps (go-smoke, suite-go, oracle-go, diffcheck,
suite-aot-essential, programs, generated, j2g-edge, provenance, javac-check, fixpoint, suite-aot) keep their keys and
their passes.

## Proposals (GTS70-GTS78)

- **GTS70 The reducer's stall.**
  - Options: (a) as built: the blocking read, job-control signals ignored, the watchdog (a stall fails the step in
    `GATE_AUDIT_STALL_S`, 10 minutes, with its reason); (b) also a reader goroutine draining the FIFO into memory
    ahead of the parser, so strace never waits on the parsing (a bounded backlog, say 1 GiB); (c) strace's output to
    a regular file and the reducer after the step (no FIFO, no stall; repr-go's trace is tens of GB of disk).
  - *Recommended: (a)*: the cause is not reproduced, and the one blocking point the reducer had, netpoll on the FIFO,
    is gone; whatever else stops it now costs ten minutes and a named failure, not hours; (b) treats a slow parser,
    which nothing measured shows (the reducer is 23 times faster than awk, GT5).
- **GTS71 Hashed-only reads.**
  - Options: (a) as built: a read by `sha256sum` of a file in the full key of a step's program host or its producers'
    is the host's identity check, covered and listed; (b) the seven steps moved to `:javac` as go-smoke was (GT5),
    losing their cutoff on a j2g change; (c) the gate hands the steps the key it computed (`gate_env`'s jkey) and
    `arbace_javac_fresh` compares it with the tool's `.key` instead of hashing, so a step hashes nothing.
  - *Recommended: (a) now, (c) at the next change that rekeys every step anyway (as GTS60 (b))*: (c) is the narrower
    claim (no rule about which process read a file), but it edits `bin/lib/javac-key.bash`, in every key; (a) keeps the
    audit's other reads exact (a source read by the tool or by Arbace is still undeclared).
- **GTS72 `bin/javac-vendor` in `arbace_javac_key`.**
  - Options: (a) added at the next change that rekeys the executables anyway, `:audit-known` then removed; (b) now (a
    clean rerun of every step); (c) kept as a known gap.
  - *Recommended: (a)*: the script is javac-tool's own command (its `tool` passes the build's options), so a change to
    it can keep a stale tool; the gap is narrow and named in the audit's report meanwhile.
- **GTS73 The rule for `--only`.**
  - Options: (a) as built: a new commit allowed when every check not rerun keeps its key material (checked line by line
    against the run it passed at), the record naming each step's run; (b) the rerun at the first run's commit only (no
    fix can be in it); (c) a full clean run after any change.
  - *Recommended: (a)*: a key is the step's whole input, never the commit (GTS2 (a)), so a pass at an unchanged key is
    the same claim at either commit; (b) cannot carry the fixes, (c) costs a day per finding.
- **GTS74 The Java levels' records from the clean run.**
  - Options: (a) as built: `check-{interp,compiled,classes,print}.edn` and `levels-known.edn` written from the clean
    run's saved results (437 compiled and 253 interp tests recorded as timeouts or failures before GT6's CPU limits and
    JC6b now pass; 272 tests pass compiled only: wrong, they were `bin/java-check`'s judge bug's passes, "As built: GT7's reruns"); (b) recorded from an everyday `--full` after the tag.
  - *Recommended: (a)*: the clean run is the quiet, audited run the records should come from, and the judgment of its
    own results is the check that fails without them.
- **GTS75 The converter's `^Long` over its own `Long/valueOf` (RPS151).**
  - Options: (a) as built: a known round-trip difference of `java/time/format/Parsed.ae`; the converter drops the tag
    on a boxing it writes, after the tag (`jdk/forms` changes: the re-seed's business); (b) now (shipped forms, every key).
  - *Recommended: (a)*: the forms mean the same Java; the fix belongs with the next re-seed.
- **GTS76 `t07536`'s path-dependent diagnostic.**
  - Options: (a) java-check masks the work directory before it shortens a reason (the clean clone's longer path leaves
    `RUN/classes/Bar.` where main's leaves `RUN/classes/Bar.class, 26`); (b) the record follows the clean run's; (c) as
    built: the record kept, a non-failing "changed" in the clean run.
  - *Recommended: (a)*: a result that depends on the checkout's path is the harness's, and GT7's fresh path exposed it
    (like run 1's `UserDirChangedTest`).
- **GTS78 The programs' limits under the audit.**
  - Options: (a) as built: a program's own limit in `test/goi/timeouts.txt` where the audited clean run's `cpu.tsv`
    shows it over (five programs: gcgort 60, issue13160, issue13169, gc2, heapsampling 30); (b) a CPU factor for
    every program when the step is audited (`ARBACE_CPU_FACTOR`, `bin/lib/limit.bash`: in gate_key, every step rekeyed);
    (c) GTS51 (a)'s recorded CPU times, three times each.
  - *Recommended: (a) now, (c) after the tag*: ptrace's cost lands on the programs that spawn threads or signal (system
    time 2 to 5 times the user time here), not on all; (c) is the systematic form, from this run's logs.
- **GTS77 The watchdog's limits.**
  - Options: (a) as built: 10 minutes without progress (`GATE_AUDIT_STALL_S`), polled every 30 s; (b) 3 minutes.
  - *Recommended: (a)*: a working reducer drains a 64 KiB pipe in milliseconds and beats every 5 s; ten minutes of a
    stall is no false alarm and still bounds the loss to minutes.

**Checks run here.** The reducer's toy tests (`.tmp/gt7fix/reducer-test.sh`: normal, stuck, stopped, killed; the old and
new reducer's output byte for byte on a regular file); `gate.audit` on synthetic traces (the H rule, `:audit-known`); the
toy tables in the inner mode (`.tmp/gt7fix/toy2/`: the `--only` runs A, B1 refused, B2 merged; the stall through the
gate); `bin/gate --full --clean --plan` (85 steps: 3 always, 2 builds, 77 run, 3 after) and with the clone's units;
`select failed,changed` against the first run's record (`.tmp/gt7fix/real-sel.tsv`: 67 checks to run, 13 skipped on
their clean passes: go-smoke, suite-go, oracle-go, diffcheck, suite-aot-essential, programs, generated, j2g-edge,
provenance, javac-check, fixpoint, suite-aot, repr-clojure); the Java judgment on the clean run's saved results (exit 0
after the records); the jdk round trip's forms re-judged (exit 0); the baseline converted twice (deterministic); the
steps traced as step() traces them (`.tmp/gt7fix/trace.sh`, `.tmp/gt7fix/trace/`): java-fixtures, java-classes (its audit
subset), java-forms-verify, and `repr-go roundtrip amd64` (under the lock: 100 minutes without asyncpreemptoff, killed;
1,206 s with it, passed, audit ok); `make check-makefile`; the essential gate in this worktree (`.tmp/heavy bin/gate`,
`.tmp/gt7fix/essential-gate.txt`): **passed in 10m07s**, 11 steps run (goi-check, goi-aot-essential, java-check,
java-check-judge, java-compiled, j2g-edge, reap: their records or limits changed), 8 skipped. Not run: the clean rerun
itself (the main session's), the other audited Java levels at full size (interp, compiled-full, print, read: their
reads are the same `repr_java_host` path, proved on three of them), the whole six-roundtrip repr-go traced.

**For the main session** (after the merge, from the main checkout, with `test/gate/clean-arbace-reaps-3-crops-v2.edn`
and `.tmp/gate-clean/68b2bba6...logs/` left where the first run put them):

    touch .tmp/gt7.quiet; .tmp/heavy bin/heavy-lock env GATE_HEAVY_CMD=env bin/gate --full --clean \
      --tag arbace-reaps-3-crops-v2 --only failed,changed; rm .tmp/gt7.quiet

(`make gate-full-clean-only TAG=arbace-reaps-3-crops-v2` is the same without the lock.) It builds stage 0, the
executables and javac's tool fresh in a new clone, runs the 67 selected checks audited (about 11 hours: the Java chain
about 4, repr-go about 2, repr-go-native's parts about 1.5), skips the 13, and merges the record; then commit the record
with the tag's journal entry. A selection refused names the steps whose keys moved.

**Slips.** I ran `bin/gate` in the inner mode on toy tables while the quiet file existed (light: seconds, no lock, its
own store; each run trimmed Go's shared build cache as every gate run does); I executed javac's tool copied out of the
running clone's `.tmp/gate-exe/` (a copy, read only); the first traced repr-go ran 100 minutes under the big lock
before I killed its process group.

## Decided (2026-10-30): GTS70-GTS78

The user decided all nine as recommended. GTS72 (`bin/javac-vendor` into `arbace_javac_key`), GTS75 (the converter's tag
fix) and GTS78's second half (GTS51's recorded CPU times) come at the next change that rekeys everything; the rest are
as built. Test t03447's class `:print-shapes` (a constant printed as `0` against `(float 0.0)`) is confirmed by the user.

## Decided (2026-10-31): GTS79

- **GTS79 `--only` and a program host not built** (GT7's rerun 2). Options: (a) the selection builds every host an unselected
  step's key names; (b) a pending program host compared by its build's key (`arbace_javac_key`, `gate_key`) rather than as
  changed; (c) the workaround (select one cheap step that needs the host). *Recommended: (a)*.
  - **Decided (the user, 2026-10-31): (b).** After the tag, at the next change that rekeys every step.

## Decided (2026-10-31): GTS80-GTS82

The user decided the three as recommended, after the tag, at the next change that rekeys every step (GTS79 (b) with
them; built ahead on branch `gate-post-v2`, "As built: GTS72, GTS79-GTS82 (write-ahead)" below).

- **GTS80 Passes written on a full disk** (GT7's rerun 4). `bin/gate --clean` publishes with `cp -an` (none replaced), so
  rerun 4's empty pass files, written at 01:35 with the disk full, kept rerun 5's passes out of the store; the planner
  ignored them, and the demonstrations' base plan ran 4 steps until they were rebuilt from rerun 5's logs. Options:
  (a) `record_pass` writes its `.edn`, `.log` and `.inputs` through temporary names renamed into place, and the
  publication replaces a pass that is empty or does not read; (b) the planner's check alone, `--prune` removing empty
  files; (c) nothing. *Recommended: (a)*, at the next change that rekeys every step (it edits `bin/lib/gate-run.bash`).
  - **Decided (the user, 2026-10-31): (a).**
- **GTS81 A negative control per check family** (2026-10-31: `bin/java-check`'s two judges, GT5 to the tag's eve, every
  interp and compiled run passing). Options: (a) one deliberately failing case per check family (Java's levels, goi, the
  suite, the oracle, diffcheck, the crops' checks), recorded as expected to fail; a run where it passes fails the step;
  (b) Java's levels only; (c) none. *Recommended: (a)*, after the tag, with the next change that rekeys every step.
  - **Decided (the user, 2026-10-31): (a).**
- **GTS82 Stage 0 built in a worktree by mistake** (2026-10-31: twice an agent ran a tool in a linked worktree without
  `ARBACE_HOST_EXE`, and `bin/lib/host.bash`'s `arbace_host_exe` started `bin/seed --build` there, a 10-minute, 8 GB
  build). Options: (a) in a linked worktree with no `ARBACE_HOST_EXE` and no stage 0 of its own, use the main
  checkout's stage 0 when its seed and Go pins match, else refuse with a message; `ARBACE_SEED_BUILD=1` builds anyway;
  (b) fall back to the main checkout's whenever it matches, building only when nothing matches; (c) no change.
  *Recommended: (a)*, after the tag (`bin/lib/host.bash` is in many keys).
  - **Decided (the user, 2026-10-31): (a).**

## As built: GT7's reruns (2026-11-01)

The reruns of `bin/gate --full --clean --tag arbace-reaps-3-crops-v2 --only ...` (the journal's run 2 and reruns 3 and 5 to 9; reruns 2 and 4 left no record):
the record's `:runs` 1 to 7 after the first run, `:status :passed` since rerun 9 at 07194e71. Nothing of them is a step's check but what is said below.

- *The base's material is read from each step's own run's logs*: `gate.clean select` (`test/gate/clean.ae`) compares a step's `plan/NAME.inputs` with
  the file in the `:logs` of the run its `:run` names (`SHA.logs`, `SHA.logs.1`, ...), under `.tmp/gate-clean/`. A rerun keeps those directories; one that is
  gone leaves the step's base material nil, which counts as changed (`changed` selects it, else the run stops).
- *A host not built is a change*: `--only` builds only what a selected check needs, so with no selected Java step javac's tool is not built, the
  unselected Java steps' material holds `host javac-prog pending` and the run stops on them (rerun 2); a selected step that needs the host serves
  (rerun 3). Decided: GTS79 (b).
- *The merge* of a rerun that has a failing step is written and copied as `:status :failed`, the step's entry in the new run's place; the passes (`:clean`) are
  published all the same, the executables only when the run passed.
- *The audited run's timeouts* (rerun 8, the user's decision: a rule, not a list). `bin/java-check --save` writes `DIR/audited`, the levels, when the run is
  traced (`TracerPid` of `/proc/self/status` non-zero: the clean run's `strace -f`); `--judge` (`judge_saved`, named so since the judge bug: a function
  `judge` defined twice made every interp and compiled run a pass) gives `--audited LEVELS` from the markers beside its results, a union by level.
  `test/java/check.ae`'s report holds, for a class with `:audited true` (`:audit-timeout`, with its 13 `:tests`, `:unstable`) at that level, every
  timeout of a test whose compiled result passes or is flaky: no regression, no levels problem, a `held (an :audited class ...)` line each. The
  markers are not in java-judge's `:uses`, so its key does not hold them.
- *Other findings*: goi-aot's `fixedbugs/issue16037_run.go` runs `go build` inside the limit (`test/goi/timeouts.txt`: 30, as the others); a trace strace
  aborted and `run_one` ran again at the FIFO's path was killed by the first attempt's watchdog (above); `bin/javac-vendor` is undeclared in the first step that
  makes the checkout's platform: `:audit-known` on repr-java-parse and java-read as on javac-tool, until GTS72's rekey.
- *The Java levels' records of GT7's fix round were the judge bug's*: since GT5 every interp and compiled run counted as a pass; re-recorded with the fixed judge
  (interp 1,848 pass, compiled 1,921), of the fix round's 437 and 253 only 38 and 7 timeouts were GT6's.

## As built: GTS72, GTS79-GTS82 (write-ahead) (2026-10-31)

Branch `gate-post-v2`, from main `ba772ee5`, built in the light tier ahead of the merge after the tag
`arbace-reaps-3-crops-v2`: the merge is the change that rekeys every step anyway (`bin/lib/gate-run.bash` is in every
key, `bin/lib/host.bash` and `bin/lib/javac-key.bash` in most). No `bin/gate` run, no build of the executables or of
javac's tool, no store touched; each part tested on synthetic material (the scripts named below, in the worktree's
`.tmp/`). No shipped file changed (nothing under `arbace/`, `go/`, `overlay/`, `jdk/`, `tamago/`, `seed/`).

**GTS72 (a).** `bin/javac-vendor` is in `arbace_javac_key` and `arbace_javac_rest_key` (`bin/lib/javac-key.bash`), and in
`gate.audit`'s files of the `:javac` and `:javac-prog` hosts (`test/gate/audit.ae`); the `:audit-known ["bin/javac-vendor"]`
of javac-tool and repr-java-parse are gone (the mechanism stays, unused). Tested (`.tmp/gts72/`): a comment line added to
`bin/javac-vendor` moves both keys, its removal restores them; `gate.audit` on a trace that reads and executes
`bin/javac-vendor`: javac-tool and repr-java-parse.samples `audit ok` here, `1 undeclared` with main's audit.ae.

**GTS79 (b)** (`test/gate/clean.ae`). `select` compares a program host that is pending in the rerun's plan (`host
javac-prog pending`: its build not made) by its build: when the rerun's `hosts.edn` has the base run's build key and
rest (`:javac` and `:javac-prog-rest`; for `:prog`, `:gate` and `:prog-rest`; the base run's from the record's `:runs`
`:hosts`, a first record's own `:hosts`), the pending line counts as the base's (`host-pending`); the identity of a
program host is a function of those two (its units are the build's, the build is its key's). A skipped step says so
(`...; host javac-prog not built, its build's key 63071998db8e the one it passed at (GTS79 (b))`). Tested on GT7's
rerun 2 made synthetic (`.tmp/gts79/test.sh`: 29 Java steps on `:javac-prog` pending, goi-aot failed; 9 cases): main's
`select` refuses (29 changed), this branch's builds `none javac-tool`, runs goi-aot and skips the 29 (exit 0), the same
with `failed,changed`; a moved `:javac` or `:javac-prog-rest` refuses the 29 and `failed,changed` builds the tool; a
pending step whose files changed is still changed; a base pass at a pending host is compared as before.

**GTS80 (a).** `record_pass` (`bin/lib/gate-run.bash`) writes the `.log`, `.inputs`, `.out` and the record through
temporary names (`.KEY.PID.*`), each compared with its source (`cmp`, `diff -r`) before its rename, the record last and
only when it reads (`pass_reads`: not empty, `{:step "NAME" :key "`, a 64-digit `:log-sha256`, closed by `}`); a failure
removes the temporaries and leaves no file of that key. The `:clean true` mark is written by the `printf`, not a `sed -i`
after it: the record is byte for byte the old one. `bin/gate --clean`'s publication is `publish_passes` (in `bin/gate`,
no key): a pass the store holds and that reads is kept; one absent, empty or cut is replaced (its files through
temporaries, the record last); a clone's pass that does not read is not published; the count says how many replaced one
that did not read. The planner still skips a record it cannot read. Tested (`.tmp/gts80/test.sh`, 21 cases): writes
past a file size limit (`ulimit -f`: a real EFBIG, the full disk's failure) leave no file and no temporary, the earlier
pass intact; the record and log byte for byte main's `record_pass`'s (the date masked), plain and clean;
`publish_passes` over rerun 4's case (an empty pass and log, a cut pass with an output, a good one, an absent one, a
source pass that does not read), then again (nothing published).

**GTS82 (a)** (`bin/lib/host.bash`). In a linked worktree (git's common directory not the checkout's own `.git`) with no
`ARBACE_HOST_EXE` and no current stage 0 of its own (a stale one counts as none), `arbace_host_exe` takes the main
checkout's `target/seed/ARCH/arbace` when its `target/seed/pins` names the worktree's seed and Go's pin (the first two
fields) and its `seed.sha256` the seed; else it refuses, naming `ARBACE_HOST_EXE` and `ARBACE_SEED_BUILD=1`, the main
checkout's state and the cost; `ARBACE_SEED_BUILD=1` builds the worktree's own as before. The main checkout, a clone of
its own (the clean run's) and `bin/gate`'s stage0 step (`bin/seed --build` itself) are unchanged. Tested
(`.tmp/gts82/test.sh`, a scratch worktree and a scratch clone under the worktree's `.tmp/`, a stub `bin/seed` that
reports a build instead of building; 11 cases): `ARBACE_HOST_EXE` wins; main's stage 0 taken; another seed
(`ARBACE_SEED`) or Go pin refused, status 1, no build; `ARBACE_SEED_BUILD=1` builds; a current own stage 0 taken, a stale
one replaced by main's; the clone builds as before.

**GTS81 (a): the negative controls.** One design for every family: a control is a *crossed pair*, the run (or record)
of one case of the corpus judged by the family's own comparison against the expected result of another case, which it
must fail. It runs inside the step's own run, needs no case, build or reference of its own (the two cases are the
corpus's, both passing), and goes through the very code path a shadowed or broken judge would take: a judge that passes
everything passes the control, and the step fails (`control passed: ...`); a control that did not reach the judge while
its subject did also fails (`control not judged: ...`); a control whose subject was not run (a selection) is printed and
left. The controls are no case of the records, classes, known lists or counts. Each is documented with its check:

| family | control (file) | crossed pair | judged by | documented |
|---|---|---|---|---|
| Java interp, compiled, classes | c00001 (`test/java/controls.edn`) | t03208 EnumsRecords' run against t03209 EvalOrder's reference (exit 0, other stdout; other class files) | `run_actions`' `judge`; `classes_verdict` (the inline comparison made a function); `java.check/report` and `--essential-compiled`'s tail | `bin/java-check`'s header; doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: the negative controls" |
| goi, goi-aot | `_control/helloworld-vs-printbig`, `_control/issue21879-vs-fibish` (`test/goi/controls.txt`) | the subject's run (interpreted; at `--aot` built and run) against the reference's gc run (`gc_ref`'s cache, shared) | `check_one`'s comparison; `controls_judged` | `bin/goi`'s header; doc/go/GOI-SPEC.md §11.3 |
| the suite, its AOT level | 1 (`test/clojure/controls.edn`) | clojure.test-clojure.macros' result against vars' expected (10 tests against 9) | `regressions` in the report (`CLOJURE_TESTS_CONTROLS`) | `bin/clojure-tests`' header, step 7 |
| the oracle | control-1 (`test/oracle/controls.edn`) | collections.ae:6's actual `[]` against :7's expected `[1 2 3]` | `oracle.runner/check`'s `differs` (canon, V11); `controls-ok?` | doc/go/ORACLE.md, "The negative controls" |
| diffcheck | control-1 (`test/diffcheck/controls.edn`) | collections.ae:6's evaluated run against :7's compiled run | `diffcheck.main/check`'s comparison; `controls-ok?` | doc/FUTAMURA-SURVEY.md, "F2 as built" |

Not covered (no cheap control; GTS84, GTS85): Java's read (its verdict is the reader's status and log, nothing of
another test to judge against), diagnostics (the golden comparison sits inside `diag_actions`, per action) and print (the
five steps of `java.print/judge`); goi's errorcheck and directory tests (`check_err`'s `gocmp`, `check_dir`'s golden
output); repr/go's native-check (whole-corpus dumps, 28 GiB a part; a crossed pair inside `check-job` is cheap to run but
not to build without a run). Tested (`.tmp/gts81/`): Java (`java/test.sh`, 12 cases; `java/ec.sh`, 3): the plan's
control lines from the real reference; `run_actions` with a fake executable (the control differs, another status
fails, the shadowed `judge` of 2026-10-31 passes subject and control alike); `--judge` on synthetic results (the
controls hold, a passing one exits 1, a missing one exits 1, a load-failed pair is left); the essential-compiled tail.
goi (`goi/test.sh`, 7): `check_one` on the real controls with gc's references built by TamaGo's go and goi faked by `go
run` (subject and reference pass, the control fails on stderr, two references for three programs), `controls_judged`'s
cases. The oracle (`oracle/run.sh`): `oracle.runner check` of collections.ae on stage 0, `--expected` the frozen record:
exit 0 with the control differing; the control against itself: exit 1, `control passed`; collections.ae not selected:
left; a case that does not exist: `control not judged`, exit 1. diffcheck (`diffcheck/run.sh`, a hand-made corpus of the
two cases on stage 0): differs; against itself, passed, exit 1; runs incomplete, left. The suite (`suite/test.sh`, 4):
the runner renamed as `bin/clojure-tests` renames it, on synthetic results: holds, passes against itself (exit 1), its
subject not run (left), no expected reference (exit 1). Not run: any check on the gate's executables, goi's AOT control
(`aot_build`), the controls through `check()`'s and the steps' wiring end to end.

**GTS75's and GTS78's second halves** (decided for the next change that rekeys everything): not built here. GTS75 (the
converter drops its `^Long` over its own `Long/valueOf`) changes `jdk/forms` (shipped), a conversion on javac's tool and
a re-seed's business; GTS78 (c), GTS51 (a) (`--record-cpu` for goi and Java, `limited` at three times the recorded CPU
time) needs the clean run's `NAME.cpu.tsv` logs, which are the main checkout's: GTS88. GTS71 (c) (the gate hands the steps
the tool's key instead of `arbace_javac_fresh` hashing) was recommended for the same change but is not in the decision's
list: GTS87.

**What the merge must check.**

- The essential gate (every step rekeys); its first run's logs show the controls: java-check `control c00001 ...: differ,
  as a control must`, goi-check `_control/helloworld-vs-printbig ...: fail`, goi-aot-essential `_control/issue21879-vs-fibish
  ...: fail` (the AOT path, not run here), oracle-go and diffcheck `control control-1 ...: differs`, suite-go and
  suite-aot-essential `control 1 ...: ran 10 tests, expected 9`. Rebuilt once by their keys: the essential-compiled program
  (its key holds `test/java/check.ae`), diffcheck's diff build (`test/oracle/runner.ae`), the suite's AOT builds if their
  keys hold the runner; javac's tool (`arbace_javac_key` moved).
- `bin/gate --full --plan`: 85 steps, every check `run` (here: `gate.plan` on this branch's table and files, 85 steps, 77
  run; essential 19).
- The next clean run's selection: a `--clean --only` where javac's tool is not built skips the `:javac-prog` steps with
  `(GTS79 (b))` in their reason instead of stopping; `publish_passes`' line in the summary.
- In a linked worktree without `ARBACE_HOST_EXE`, a tool takes the main checkout's stage 0 (no `bin/seed --build`).
- The Java levels' records, re-recorded after the two judges' fix (the journal's next step), hold no `c00001` line.

## Proposals (GTS83-GTS89)

- **GTS83 The gate's stage 0 in a linked worktree.** GTS82 (a) covers the tools; `bin/gate`'s stage0 step runs `bin/seed
  --build` itself, so an everyday gate in a worktree still builds its own stage 0 (about 10 minutes, 8 GB) once.
  - Options: (a) the stage0 step in a linked worktree takes the main checkout's stage 0 when its `pins` file equals what
    `bin/seed --build` would write (the seed, Go's pin, the scripts' digest, the root, the arches: GTS53's identity),
    a link or `ARBACE_HOST_EXE` for the run; (b) as now.
  - *Recommended: (a)*: the identity is already exact (`:stage0` in hosts.edn); the clean run, a clone of its own, keeps
    building its own.
- **GTS84 Java's read, diagnostics and print without a control.**
  - Options: (a) crossed controls there too: diagnostics, a subject's javac output against another test's golden file
    (`diag_actions` given the reference's golden path); print, the subject's printed class files against another test's
    original ones (the `:classes` step); read left (its verdict is the reader's own status and summary line, which a
    control cannot cross); (b) leave the three.
  - *Recommended: (a)*: the diagnostics and print judges are the next most complex code paths; read's is one `grep`.
- **GTS85 goi's errorcheck and directory tests, native-check.**
  - Options: (a) crossed controls: `check_err` judging a subject's errors against another program's `// ERROR` comments,
    `check_dir` a directory test's run against another's golden output, native-check one dump's native tree against
    another dump's helper tree inside `check-job` (one diff per part); (b) goi's two, native-check left; (c) none.
  - *Recommended: (b)*: native-check's comparison is a structural diff whose failure mode is "no difference found", which
    its E-forms level (`.ae` text byte for byte) already cross-checks.
- **GTS86 A control's own run.** Java's and the suite's, the oracle's and diffcheck's controls judge records their
  subjects already made (no run of their own: a control fails only with its judge); goi's run their subject again (the
  control's id, its own run, at `--aot` its own `aot_build`), so a control can time out alone; goi's quiet retry reruns
  it (the dispatcher knows `_control/` ids), and a control left in error while its subject passes fails the check.
  - Options: (a) as built; (b) goi's control judges the subject's own run (`check_one` writing the subject's outputs
    once, judged twice, as Java's `run_actions` does), no second run or build.
  - *Recommended: (b)*: the same code path, half the cost at `--aot`, and no failure of a control alone.
- **GTS87 GTS71 (c) at this rekey.** GTS71 recommended (c) (the gate hands the steps javac's tool key, `arbace_javac_fresh`
  compares it instead of hashing) for the next change that rekeys every step, but the decision of 2026-10-30 lists only
  GTS72, GTS75 and GTS78 for it.
  - Options: (a) built on this branch before the merge; (b) left as built (a): the H rule.
  - *Recommended: (a)*: it removes the audit's one rule about which process read a file, at no extra rekey.
- **GTS88 GTS51 (a)'s recorded CPU times.** The second half of GTS78 needs the clean run's `NAME.cpu.tsv`, under the main
  checkout's `.tmp/gate-clean/`.
  - Options: (a) built by the main session after the merge, from the v2 record's logs (`--record-cpu` for `bin/goi check`
    and `bin/java-check`, `limited` at three times the recorded time, the default's floor); (b) at the next clean run.
  - *Recommended: (a)*: the logs exist now, and the limits are in `bin/lib/limit.bash`, in `gate_key`: the same rekey.
- **GTS89 What "does not read" means to the publication.** `pass_reads` is a shape check in bash (start, step, key, log
  digest, closing brace); the planner's test is the Clojure reader.
  - Options: (a) as built; (b) `publish_passes` asks the planner (`gate.plan` reading each pass on stage 0).
  - *Recommended: (a)*: the shape is `record_pass`'s own, which now writes it whole or not at all; (b) costs a stage 0 run
    per publication for the case a cut file already fails.

**Slips.** The GTS82 test ran `git worktree prune` once (shared git metadata: it removes only entries whose directories
are gone; dropped from the script after); the tests read the main checkout's `target/seed/pins` and `seed.sha256` (read
only, as GTS82's fallback does) and ran its stage 0 (as `ARBACE_HOST_EXE`).

## Decided (2026-10-31): GTS83-GTS89

The user decided all seven as recommended: GTS83 (a); GTS84 (a); GTS85 (b); GTS86 (b); GTS87 (a), built on this
branch before the merge; GTS88 (a), built after the merge from the v2 record's logs; GTS89 (a), as built.

## As built: GTS83-GTS87 (write-ahead) (2026-10-31)

Branch `gate-post-v2`, after "As built: GTS72, GTS79-GTS82 (write-ahead)", in the light tier: no `bin/gate` run (not even
`--plan`), no build of the executables or of javac's tool, no store touched. Each part tested on synthetic material and
scratch copies (the scripts named below, in the worktree's `.tmp/`). No shipped file changed.

**GTS83 (a): the gate's stage 0 in a linked worktree** (`bin/gate`, `bin/seed`, `bin/lib/seed-go.bash`). The pins line
`bin/seed --build` writes and keeps a stage 0 by is now one function, `seed_go_pins ARCHIVE ARCHS` (the seed's SHA-256,
`seed/goroot.sha256`'s, the digest of `bin/seed` and `bin/lib/seed-go.bash`, the toolchain's root, the architectures:
GTS53's identity, the `:stage0` host's), byte for byte the inline formula it replaces. `bin/seed --kept DIR [--arch A]`
says whether DIR is a stage 0 `--build` would keep here (its executables, its `seed.sha256` this seed's, its `pins` this
line): exit 0 with `stage 0 kept: ...`, else the reason, building nothing. `bin/gate`'s `stage0_choose`: in a linked
worktree (git's common directory another checkout's `.git`) whose own stage 0 `--kept` refuses, the main checkout's when
`--kept` accepts it; the stage0 step is then `bin/seed --kept MAIN/target/seed` (its summary line the same regex) and
`ARBACE_HOST_EXE` is the main checkout's executable for the gate and every step; else `bin/seed --build --no-aot` as
before. (Corrected 2026-12-20, queue 839: since review 001's fixes the gate sets no `ARBACE_HOST_EXE` here; it unsets the
caller's, and `stage0_choose` links the main checkout's stage 0 into the worktree's `target/seed` (`bin/seed --link`,
checked again by `--kept`), which `bin/lib/host.bash` then finds as the worktree's own.) `bin/gate --plan` and `--why`
(not `--builds`) in a linked worktree whose `target/seed` `--kept` refuses link nothing (queue 839, `gate_plan_host`):
their tools' host is the caller's `ARBACE_HOST_EXE` when it is `DIR/ARCH/arbace` of a stage 0 of this seed (a regular
file, an ELF of this machine, `DIR/seed.sha256` the pin's seed, `DIR/pins`' Go pin this tree's; a relative path taken from
the caller's directory), else the main checkout's `target/seed` in place when it is one, else a refusal naming both. That
host is set in `bin/gate`'s shell and not exported, so no child of the plan sees it: `bin/arbace-go --gate-rest-key`
(`:prog-rest`) hashes an exported `ARBACE_HOST_EXE`'s executable, which entered every program-unit step's key (queue
839's review, H1); not exported, the plan's keys are a gate run's. The main checkout, the clean run (`GATE_CLEAN_INNER`,
a clone of its own) and a worktree with a current stage 0 of its own are unchanged; `bin/gate --audit` chooses the same
way. The identity is the whole line, stricter than GTS82's
fallback in `bin/lib/host.bash` (the seed's and Go's pins only): a pass claims the `:stage0` identity, which holds the
scripts' digest. Tested (`.tmp/gts83/test.sh`, 22 cases, a scratch repository of its own: a fake main checkout with a
fake seed archive, its linked worktree, a clone; fake executables, no build): `seed_go_pins` equal to the old formula;
`--kept` on none, its own, the worktree's view of main's, another toolchain root, another architecture set, another
`seed.sha256`; `stage0_choose` (extracted from `bin/gate`) in the main checkout, the linked worktree (main's taken, the
host set), the clean mode, the clone, a worktree whose `bin/seed` or Go pin differs (builds), one with a current stage 0
of its own (kept by `--build`), a stale one (main's); the step's summary regex on `--kept`'s line.

**GTS84 (a): Java's diagnostics and print controls** (`bin/java-check`, `test/java/check.ae`, `test/java/print.ae`,
`test/java/controls.edn`; doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: the negative controls"). The golden
comparison is `diag_golden` (out of `diag_actions`) and `check_diag`'s judgment `diag_judge P SUF EXP`, both the tests'
and the controls'. **c00002**: t06443 T5017953's javac output against t06444 T6304921's golden file (`plan-diag`'s
`control-diag CID EXIT DIR/FILE`): the subject's actions up to its first golden one, that action's status against the
reference's and its output against `T6304921.out`. **c00001 at print**: `control-print CID REF` in the subject's plan,
`control-reference CID` in the reference's; `print_check_one` writes `print/classes.res.CID` by `classes_verdict` and
keeps `print/c2` of both; `java.print/judge` prints the control's row from the steps' own comparisons crossed
(`control-steps`: `forms-result` of the subject's F2 against the reference's F1, `text-result` of its full print against
the reference's source, the classes' digest then `classes-result` against the reference's printed class files), `differ`
only when every crossed step differs, `pass` naming a step that passed what differs, `left` when the reference was not
printed in the run (a selection), `unjudged` when no step was taken. `controls-judged!` prints `left` and leaves it. Read
is left. Tested (`.tmp/gts84/test.sh`, 27 cases): the plans from the real reference (t03208's `control-print`, t03209's
`control-reference`, GTS81's lines unchanged, t06443's `control-diag` naming T6304921.out, t06444 none); `check_diag` on
the real jdk26u tests read in place with the system JDK's javac as the javac (as `record_diag` runs it): t06443 and
t06444 pass, c00002 differs at line 1, the subject's own golden file as the reference passes it, another status fails
it, a `diag_judge` that passes everything passes the control too; `diag_judge` bounded to the first golden action;
`print_check_one` on synthetic trees (javac faked): the control's digest, the trees kept for the pair and removed for a
test of no control; `java.print/judge` on synthetic print runs on stage 0: differ at forms, text and classes, the
subject against itself passes naming the three, one step passing what differs (classes) passes naming it, the reference
absent is left; the report (`bin/java-check --judge`) on synthetic results: c00002 and c00001 at print differ (exit 0),
c00002 passing, missing, c00001 left (exit 0), unjudged, passing (exit 1). Not run: either level on javac on Arbace.

**GTS85 (b), GTS86 (b): goi's errorcheck and directory controls, judged from the subject's own run** (`bin/goi`,
`test/goi/controls.txt`; doc/go/GOI-SPEC.md §11.3). A control is no entry of the program list any more: each checker,
once its subject reached its comparison, judges the same run again under the control's id (`controls_of SUBJECT`, the
level's lines whose subject it is; none in the box's runs). The comparisons are functions both use: `run_verdict`
(`check_one`), `dir_verdict` (`check_dir`), `syn_verdict` and `err_verdict` (`check_err`'s two paths), `err_aot_verdict`
(`check_err_aot`). New controls: `_control/append1-vs-assign1` and `_control/dedup-vs-issue11053` (typeparam/dedup's
output against fixedbugs/issue11053.out) at interp, `_control/const6-vs-bug046` and `_control/issue48337a-vs-dedup` at
aot, beside GTS81's two; every subject is in its level's essential list and passes in the records. A subject that ends
before the comparison prints no control row (the control "not judged", no failure); a subject not in the run fails the
check, but a selection (`--only`) leaves it; the quiet retry's merge adds the rows a retried subject brings. At `--aot` a
control costs no `aot_build`. Tested (`.tmp/gts85/test.sh`, 13 cases, the real programs of `$GOROOT/test`, gc's
references real, `tools/gocmp` built here with TamaGo's go, goi faked: `go run` of the program, the subject's golden
output, gc's own compile for the errors): `check_one` one goi run for subject and control, the control fails on
stderr, two gc references; `check_dir` one run, the control fails against issue11053.out; `check_err` one run, the
control fails on assign1's missing errors, and on its syntax path; comparisons that pass everything make the three
controls pass (status 1); a subject absent fails, with `--only` is left; a subject timing out leaves the control not
judged; `err_aot_verdict` on gc's errors of const6 (its own pass, against bug046's comments fail); the retry's merge.
Not run: `check_one`'s and `check_dir`'s AOT paths (`aot_build`), `check_err_aot` end to end, goi itself.

**GTS87 (a): GTS71 (c)** (`bin/lib/gate-run.bash`, `bin/lib/javac-key.bash`, `test/gate/audit.ae`). `gate_env` exports
`GATE_JAVAC_KEY` (its `jkey`, `arbace_javac_key` of the checkout) and `GATE_JAVAC_KEY_ROOT` (the checkout's physical
path); `arbace_javac_fresh` (`repr_java_host`, `bin/javac-vendor check --from`) compares the tool's `.key` with it when
the root is this checkout, else hashes as before (by hand, another checkout). The H rule's `identity-host` keeps `:prog`
(gate_key's files: its steps' tools compute the executables' keys, `arbace_runtime_key` and `arbace_aot_key` through
`program_base` and `bin/java-check`) and `:gate` (a no-op: a step on `:gate` or `:javac` declares its host's files
anyway); `:javac-prog`'s went (it served only `arbace_javac_fresh`: GT7's fix round counted exactly the 2,601 files of
`arbace_javac_key` hashed in java-fixtures and java-classes), and so did `:javac`'s no-op. The builds' rule stays
(javac-tool's `reader_key`, `bin/javac-vendor tool`'s and `--build-java`'s own `arbace_javac_key`, go-build's
`gate_key`). Tested (`.tmp/gts87/test.sh`, 10 cases): `arbace_javac_fresh` under strace: the handed key, no
`sha256sum` run; a stale tool refused without hashing; a key for another root, or none, hashed (the same key);
`gate_env` (scratch executables, store and lock) exports both; `gate.audit` on synthetic traces: java-classes hashing
three of the tool's sources undeclared here and covered with main's `audit.ae`, java-check hashing the runtime's still
covered by `:gate`'s identity, javac-tool's declared by its host.

**What the merge must check** (with "As built: GTS72, GTS79-GTS82"'s list).

- The first gate in the main checkout rebuilds stage 0 once (`bin/seed` and `bin/lib/seed-go.bash` changed, so its pins
  line did); then a gate in a linked worktree says `stage 0 kept: /root/arbace/target/seed (amd64), its pins this
  checkout's (GTS83 (a) ...)` in its stage0 line and builds none; before that rebuild it builds its own, as now.
- goi-check's and goi-aot-essential's logs: three controls each `fail, as a control must`; goi-aot-essential faster by
  one `aot_build` (GTS81's control built its subject again); the full `goi-check` and `goi-aot` the same.
- java-diagnostics: `control c00002 ...: differ, as a control must`; java-print: c00001 at print `differ` (both judged
  again by java-check-judge from the saved results); java-classes, interp and compiled as before.
- The clean run's audit of the `:javac-prog` steps (java-fixtures, java-classes, java-forms-verify, the repr-java tree
  checks): no `hashed only` line and audit ok; an undeclared read of a tool source there is a route the H rule hid,
  to be declared (or handed the key the same way).
- GTS81's test scripts are superseded where they assumed the old shapes (`.tmp/gts81/java/test.sh`'s "t03209 has none":
  it now has `control-reference`; `.tmp/gts81/goi/test.sh` dispatches `_control/` ids, which no checker takes now).

## Proposals (GTS90-GTS94)

- **GTS90 Which pins let a worktree's gate take main's stage 0.**
  - Options: (a) as built: the whole pins line (the scripts' digest and the toolchain's root too: the `:stage0` claim);
    (b) GTS82's two fields (seed and Go), so a worktree that changed `bin/seed` still takes main's (its stage0 pass then
    names scripts that did not build it).
  - *Recommended: (a)*: a pass at the `:stage0` identity must be about the stage 0 it ran on; a change to the seed's
    scripts is rare and is exactly when a fresh build is the check.
- **GTS91 Java's read level's control** (left by GTS84 (a)).
  - Options: (a) a crossed control at `--forms verify` (java-forms-verify): t03208's fresh forms compared, by
    `forms_cmd`'s comparison, with t03209's committed forms in `test/java/forms/`; (b) one in the read level itself,
    the subject's `forms.sha` against another test's recorded digest (none is recorded: a new record); (c) none.
  - *Recommended: (a)*: the committed forms are the one recorded output of the read, and their comparison is the only
    judge there besides the reader's status; it needs no record of its own.
- **GTS92 goi's controls in the box.**
  - Options: (a) as built: none in the box's runs (`controls_of` returns nothing there); (b) the box's console
    comparison crossed too, when the box is unparked.
  - *Recommended: (a) now, (b) with the box's return*: the box is parked (2026-10-26) and its comparison is a third one
    (the console as one stream), worth a control when it runs again.
- **GTS93 A print control's reference outside a selection.**
  - Options: (a) as built: `left` (`--only` without t03209); (b) `print_level` adds a control's reference to its list
    when its subject is there (one more test printed).
  - *Recommended: (a)*: the gate's java-print step runs every test; a selection is a person's diagnosis, where the
    control saying it was left is enough.
- **GTS94 The handed key for the tool build too.**
  - Options: (a) as built: `bin/javac-vendor tool` and `bin/arbace-go --build-java` hash `arbace_javac_key` themselves
    (the javac-tool step is on `:javac`, its files declared); (b) both take `GATE_JAVAC_KEY` as `arbace_javac_fresh`
    does.
  - *Recommended: (a)*: no audit rule depends on it, and a build that computes its own key cannot record another
    checkout's by a stale environment.

**Slips.** None of the rules': the tests created a scratch git repository with a linked worktree of its own under the
worktree's `.tmp/` (its metadata its own, removed with `git worktree remove`), read the main checkout's
`target/seed/pins` and ran its stage 0 as `ARBACE_HOST_EXE`, ran the system JDK's javac on two jdk26u tests in place
(`-J-Xmx512m`, output in the worktree's `.tmp/`), and built `tools/gocmp` with TamaGo's go into the worktree's `.tmp/`.

## Decided (2026-10-31): GTS90-GTS94

The user decided all five as recommended: GTS90 (a), the whole pins line, as built; GTS91 (a), built on this branch
before the merge; GTS92 (a), (b) when the box is unparked; GTS93 (a), as built; GTS94 (a).

## As built: GTS91 (write-ahead)

GTS91 (a), decided 2026-10-31. `bin/java-check --forms verify` (the step `java-forms-verify`) gains Java's read level's
negative control. `forms_same` is the verify's comparison (`diff -r -x provenance.edn`, now a function), and
`forms_controls` runs it crossed: the controls of `test/java/controls.edn` with `:forms` in their `:levels` (c00001,
beside its other levels; `:forms` is no level of `check`, so `java.check/report` ignores it) compare the subject's fresh
forms (t03208, `WORK/forms-new`) with the reference's committed ones (t03209, `test/java/forms/`), which must differ.
Equal forms print `control passed: c00001 (forms): ...` and fail the verify even when the forms verify; a subject or
reference not in the run (the essential list without it, a forms tree without it) is `left`, as GTS93 (a) has it for
print (`forms_cmd` has no `--only`: it always reads the whole essential list). The step's inputs gained
`test/java/controls.edn`. Documented in `bin/java-check`'s header, doc/classes/JAVA-CONFORMANCE-SURVEY.md beside GTS81's
and GTS84's controls, and CLAUDE.md's line on the controls.

Tested (`.tmp/gts91/test.sh`, the real committed forms as the "fresh" ones, no read): the real comparison differs (rc 0);
`forms_same` replaced by one that always says equal makes the control pass (rc 1, the verify fails); t03208's forms
replaced by t03209's pass the control (rc 1); no t03208 in the run is `left` (rc 0). A real read was not run (javac's tool
and the gate's builds were off limits): the merge should see `bin/gate --full`'s java-forms-verify print the control's
line.

Proposals (GTS95): none.

## As built: review 001's fixes (write-ahead) (2026-10-31)

Review 001 (a helper VM's, of branch `gate-post-v2` at `ef97d7d6`, light: nothing built or run; findings 1-4 checked
against the code by the main session) found nine things; each fix is a commit of its own on this branch, in the light
tier as the earlier rounds (no `bin/gate` run, no build of the executables or of javac's tool, no store touched), tested on
scratch copies and synthetic material (the scripts named below, in the worktree's `.tmp/`). No shipped file changed.

**Findings 1 and 4: a linked worktree's stage 0 is its own** (`bin/seed`, `bin/lib/host.bash`, `bin/gate`,
`bin/gate-demos`). GTS82 (a) and GTS83 (a) ran a linked worktree's tools and gate on the main checkout's
`target/seed/ARCH/arbace` by its path, checked once: main's rebuild (`bin/seed --build` begins with `rm -rf` of its
directory, about 10 minutes) made every later tool call fail, and after it the same path held a stage 0 of other
pins, on which the worktree's steps went on recording passes at the `:stage0` identity of their own files. Now
`bin/seed --link FROM [-o OUT] [--arch A]` (under OUT's checkout's stage 0 lock) does nothing when `--kept OUT` holds;
else, when `--kept FROM` holds, it removes OUT's `pins` and `seed.sha256`, hard-links FROM's executables into OUT (a
copy when the link fails, e.g. across filesystems) and copies `seed.sha256` and `pins` (a few bytes: no write in the
worktree reaches main's through a shared inode), each through a temporary renamed into place, `pins` last; then checks
that each placed file is still FROM's (the same inode, or for a copy the same bytes) and that FROM and OUT are both still
kept, else removes what it placed (exit 1: a rebuild in FROM meanwhile, which removes its `pins` first and writes them
last). The worktree's `target/seed` is then a stage 0 of its own: main's `rm -rf` cannot pull it away, and its own
`bin/seed --build` and `--kept` keep it by its pins. `seed_kept` is `--kept`'s check made a function, shared by both.
`arbace_host_exe` in a linked worktree: its own when `bin/seed --kept` keeps it, else main's linked (`--link`), else
the refusal (naming `--link`'s reason, `ARBACE_HOST_EXE` and `ARBACE_SEED_BUILD=1`); `ARBACE_SEED` passed on as
`ARBACE_SEED_GO`. So the tools, `bin/gate --plan` and the gate's stage0 step decide by the one identity, the whole pins
line (finding 4: host.bash compared the seed's and Go's pins alone); about 70 ms a tool call in a linked worktree (the
seed's hash, `--kept`'s `go_check`). `bin/gate`'s `stage0_choose` runs `bin/seed --link MAIN/target/seed` and prints its
line when it linked or did not (nothing when the worktree's own was kept); the stage0 step stays `bin/seed --build
--no-aot`, which keeps the linked stage 0 or, when nothing was linked, builds as in the main checkout (GTS83 (a)'s
"else"); no `ARBACE_HOST_EXE` is exported. `bin/gate-demos` links the invoking checkout's stage 0 into its scratch
worktree (the same commit, so the same pins line), so a stale main stage 0 no longer stops it (finding 4's second
case); without one, its tools take main's the same way or refuse. Tested (`.tmp/review001/fix1.sh`, 59 cases, a
scratch repository of its own: a fake main checkout with a fake seed, its linked worktrees, a clone; fake
executables; `ln` and `cp` shims on `PATH` for a failing link and for main's rebuild in the middle of the linking):
`--link` with no stage 0 in main (refused), main's kept (the executable main's inode, `seed.sha256` and `pins` equal
copies, a write into the worktree's `pins` leaves main's kept), again (nothing linked), main's `rm -rf` then a rebuild
of other pins (the worktree's still kept, runs the old executable, its `bin/seed --build` keeps it), a stale own one
replaced, another toolchain root refused, a failing `ln` (copies), main's rebuild starting after the executable's link
(refused, nothing left), main's executable replaced while linking (refused), main's pins rewritten after their copy
(refused, the links dropped); `arbace_host_exe`: main's linked, still there after main's `rm -rf`, the worktree's
`bin/seed` changed (refused: the gate's identity), another seed refused, `ARBACE_SEED_BUILD=1` builds, a current own
one kept (its own inode), an own one stale by its pins line alone replaced by main's, no log left, a clone builds, the
main checkout unchanged; `stage0_choose` with the step's command run after it (linked, then kept by `bin/seed --build
--no-aot`; silent the second time; not linked when the worktree's `bin/seed` differs, then the build; nothing in the
clean mode, a clone or the main checkout); `gate-demos`' line (a second worktree linking the first's own while main's is
stale). `.tmp/gts83/test.sh`'s `stage0_choose` cases rewritten to the new behaviour (23 cases); `.tmp/gts82/test.sh`
retired (it read and would now link the real main's `target/seed`).

**Finding 2: `--essential-compiled`'s retry** (`bin/java-check`). The controls' rows were split off before the timeout
retry, so a subject that timed out at both of `run_actions`' limits and passed when run again left its control's row
`timeout` and the step failed (`control not judged`). Now the retry comes first: the timed-out tests are those that are
no control (a control id is no test to run), the merge replaces each retried row and adds the rows the retry brings
(its control's), and the controls are split off after it. Tested (`.tmp/gts81/java/ec.sh`, 7 cases, the tail extracted
from the script, `compiled_one` faked): GTS81's three; a subject timing out then passing (exit 0, the control judged,
only the subject run again, at twice the limit); the retried control passing (exit 1, `control passed`); timing out
again (exit 1). On `ef97d7d6`'s file the first two of the new cases fail (`ec.sh ef97d7d6`): the finding.

**Finding 3: the passes' temporaries** (`bin/lib/gate-run.bash`, `bin/gate`, `test/gate/plan.ae`). GTS80's temporary
names ended in `.edn` (`.KEY.PID.edn`, `.KEY.pub.PID.edn`), and gate.plan's `passes` read every `*.edn`, dotfiles too: a
gate killed between the record's `printf` and its `mv` left a pass the planner counted. Both: every temporary of
`record_pass` and `publish_passes` ends in `.tmp` (`.KEY.PID.edn.tmp`, `.log.tmp`, ...), and `passes` skips dotfiles.
Tested (`.tmp/gts80/test.sh`, now 39 cases): every name `record_pass` and `publish_passes` rename from ends in `.tmp`,
none in `.edn`; gate.plan's `passes` on stage 0 over a step directory of three leftovers (both old styles and the new
one) counts none, and a real pass one; with `ef97d7d6`'s `plan.ae` the two old-style leftovers count (the finding).

**Finding 5: a record always reads** (`bin/lib/gate-run.bash`). An empty number (no `NAME.mem`, or one without a field)
went into the record unquoted, an odd-length map the reader rejects, which `pass_reads` accepted. `record_pass` prints
`nil` for a number not measured (`${v:-nil}`, `:secs` too), and `pass_reads` rejects a key with no value (a keyword
followed by another keyword or by the closing brace; the record's values are never keywords). Tested (in
`.tmp/gts80/test.sh`): no `.mem` gives `:cpu-s nil :maxrss-kib nil :tree-peak-kib nil`, one field gives that one;
gate.plan's `passes` on stage 0 reads both (`[3 nil]`, `[nil nil]`); `pass_reads` rejects one, three empty numbers and a
key before the brace, accepts the whole ones (nil, numbers, `:clean true`), and `ef97d7d6`'s accepted the odd one. The
record is byte for byte main's when the numbers are there (GTS80's cases).

**Finding 6: a rerun at a key that has a pass** (`bin/lib/gate-run.bash`). `record_pass` moved the new log and inputs
into place before writing the record, so a failure after them (a full disk at the output or the record) left the old
record beside the new log. Now every file is written and checked under its temporary name first (a write failure
leaves the old pass whole, its record with its own log and output); then the old record is removed, the companions
renamed and the record last (a failure to rename leaves no pass, never one with another's log). Tested (in
`.tmp/gts80/test.sh`): a pass of a step with an output, a rerun at its key with another log and a 20 KB output under
a file size limit of 8 KiB (`ulimit -f`, EFBIG): the old record reads, its `:log-sha256` its log's, its output and no
temporary left; with `ef97d7d6`'s `record_pass` the old record had the rerun's log (the finding); the record's rename
failing (a shimmed `mv`): `record_pass` fails, no record, no temporary; a rerun that succeeds: the new record with
its log.

**Finding 8: a control's reference by its own action** (`bin/goi`). `gc_ref` reads `bflags` and `args` by bash's
dynamic scope, so in `check_one`'s controls' loop the reference was built and run with the subject's flags and
arguments (and limit). `action_parse PROGRAM` is `check_one`'s parsing of the action line made a function (it sets the
caller's `tmo`, `bflags` and `args` from their defaults, or `why` and returns 1; the subject's rows are as before); the
loop calls it for each reference before `gc_ref`. The comment says why the loop's assignments (these and `gc_ref`'s
`ref`) stay in the pipeline's subshell and why `run_verdict` there reads the reference's `ref`. Tested
(`.tmp/review001/fix8.sh`, 8 cases, a scratch `$GOROOT/test` of four programs and a scratch `controls.txt`, `gc_ref`
and `aot_build` stubbed to print what they are given): at `--aot` the subject's reference with its own `-t 30`, flags
and arguments, its build with its flags and its run with its arguments, control 1's reference with no flags, no
arguments and the default limit, control 2's with its reference's `-t 7`, one build and one run; at interp the
reference without the subject's arguments; with `ef97d7d6`'s `bin/goi` three fail (the finding). `.tmp/gts85/test.sh`
(13 cases, gc's references real) passes unchanged.

**Findings 7 and 9: what the controls catch** (doc/go/GOI-SPEC.md §11.3, doc/classes/JAVA-CONFORMANCE-SURVEY.md,
`test/java/controls.edn`, `bin/clojure-tests`' header). Each control catches a comparison that passes everything (or is
skipped), GTS81's case, and each document now says which partial judge it does not catch: goi's run and directory
controls and Java's interp and compiled ones exit 0 on both sides (not a judge that ignores the status); goi's
errorcheck controls differ by the file name, which `gocmp errorcheck` matches by (not a judge that ignores message text
or lines); Java's classes, print and `:forms` trees and c00002's output differ by their file names too (not a judge that
ignores the contents or the messages' text); the suite's by its test count (not a report that ignores failures and
errors). `test/java/controls.edn`'s header: GTS91's paragraph moved out of the sentence it was spliced into.

**The golden files.** `$GOROOT/test/fixedbugs/issue11053.out` (49 bytes) and `typeparam/dedup.out` (20 bytes) exist
under `/root/tamago-go/test` (and `.tmp/gts85/test.sh`'s `check_dir` case read both: dedup passes against its own,
its control fails against issue11053's). Without one, `dir_verdict` would expect empty output, as the review says.

**What the merge must check now** (with the two earlier lists; the stage 0 items replace GTS83's).

- In a linked worktree, before the main checkout's stage 0 is rebuilt with this branch's `bin/seed` (its pins line
  names the scripts' digest), the gate builds its own (as GTS83's list says). After it: the gate's output shows
  `bin/seed: stage 0 kept: WT/target/seed (amd64), linked from /root/arbace/target/seed (hard links), ...` before the
  stage0 step, whose line is `stage 0 kept: WT/target/seed`; `stat -c %i` of both executables is the same; a tool run
  in the worktree without `ARBACE_HOST_EXE` links the same way; and after a later rebuild in main the worktree's
  stage 0 still runs (its own inode).
- The first gate's passes in the store: no dotfile left, every record with numbers or `nil` (`:cpu-s nil` only for a
  step with no `.mem`); old-style leftovers (`.KEY.PID.edn`) in the shared store are ignored now and go with `--prune`
  after 24 h; an odd-length record already there is replaced by the next clean run's publication.
- `--essential-compiled`: its control's line `control c00001: differ, as a control must` also on a run that retried a
  timeout (`timed out, run again one at a time`).
- goi-check's and goi-aot-essential's controls as before (`fail, as a control must`); none of today's six references
  has flags or arguments, so their `gc_ref` cache entries are the same keys as before.

**Proposals (GTS95-GTS97).**

- **GTS95 The log's digest checked.** `:log-sha256` is written but read by nothing (finding 6), so a record and a log
  that do not belong together go unnoticed. Options: (a) as now; (b) `pass_reads` (so `record_pass` and
  `publish_passes`) also checks the digest against its `KEY.log` when there is one, and gate.plan's `passes` drops a
  record whose log's digest differs. *Recommended: (b)*, at the next rekey (both are in every key): one `sha256sum` of
  the log a pass read, the cost of the reads the planner makes already.
- **GTS96 The cost of the linked worktree's check.** `arbace_host_exe` runs `bin/seed --kept` at every tool call in a
  linked worktree (about 70 ms: the 19 MB seed hashed by `go_check`). Options: (a) as built; (b) `--kept --quick`
  for host.bash, the pins line compared with the archive's `.sha256` taken as it is (the gate's stage0 step keeps the
  full check). *Recommended: (a)*: the gate's tool calls are a few hundred (seconds in all), and one check everywhere is
  what finding 4 asked for.
- **GTS97 Controls that differ by one thing.** Finding 7's partial judges (the status ignored, message text ignored,
  contents ignored) are not caught. Options: (a) as documented; (b) per family a second control crossed on one
  dimension (an errorcheck reference copied under the subject's base name into a scratch directory; a run pair of the
  same stdout and another status; a class file tree renamed to the subject's names). *Recommended: (a)*: GTS81's
  question was the judge that passes everything; (b) is a check of each comparison's parts, worth it only where one of
  them is ever shadowed.

**Slips.** None of the rules': the tests made scratch repositories with linked worktrees of their own under the
worktree's `.tmp/` (removed with `git worktree remove`), ran the main checkout's stage 0 as `ARBACE_HOST_EXE` (gate.plan's
`passes` on synthetic stores), and `.tmp/gts85/test.sh` ran TamaGo's go (gc's references, `go run` of four programs,
GOMAXPROCS=4).

## As built: re-review 020's fixes (write-ahead) (2026-10-31)

Re-review 020 (the helper VM's, of `gate-post-v2` at `9a362397`: review 001's fixes, light) found seven things; each
was checked against branch `gate-merge` at `bf6a281d` (`gate-post-v2` with mac/011-014 merged, report 015's
rehearsal), and each fix is a commit of its own there, in the light tier as the earlier rounds: no `bin/gate` run, no
build of the executables, of javac's tool or of a real stage 0, no store touched. The tests are scratch scripts in the
worktree's `.tmp/rv020/` (`lib.sh`: a scratch repository with a fake main checkout, a fake seed and a linked worktree,
the scripts copied from the branch or, with `REV=COMMIT`, from that commit, so that each test is run before its fix
too); each fails at the commit before its fix and passes after. Review 001's own tests, rerun from copies
(`.tmp/rv020/fix1-001.sh` 59 cases, `gts80.sh` 39, `gts83.sh` 23), pass unchanged. No shipped file changed.

**Finding 1 (medium): an interrupted `--link` broke the next one. Holds.** A link killed after an executable's rename
and before `pins` left OUT holding FROM's executable (the same inode) and no `pins`; the next link's `mv` of a second
link of that inode over it is refused by coreutils ("are the same file"; busybox's rename does nothing and leaves the
temporary), so the second call failed, removed the executable, and only a third linked (through `bin/gate`, the stage0
step built one of its own). Fix (`bin/seed`): an executable already FROM's (`-ef`) is left in place (the post-check
verifies it); the dead runs' temporaries (`OUT/*.link.*`, `OUT/ARCH/arbace.link.*`) are removed under the lock, which no
other link of OUT holds; a run stopped by INT or TERM removes its own. Test `.tmp/rv020/f1.sh` (13 cases): a link killed
by `kill -9` while it copies `seed.sha256` (a `cp` shim), plus a dead run's executable temporary; the next link links
(no "same file"), kept, no temporary left; a link stopped by TERM leaves no temporary and the next links. At `bf6a281d`
8 fail.

**Finding 2 (low-medium): `--link` did not wait for main's rebuild. Holds.** Fix (`bin/seed`): when FROM is
`CHECKOUT/target/seed` and `CHECKOUT/.tmp/seed-build.lock` exists and is not this checkout's own (a `-o` link from the
checkout's own stage 0, as `bin/gate-demos` does from a worktree, would wait on itself), `--link` takes that lock shared
(links run beside each other; `bin/seed --build` and `bin/lib/host.bash` there take it exclusive) after its own and
before deciding, printing `bin/seed: waiting for CHECKOUT's stage 0 build ...` on stderr; at most
`ARBACE_SEED_LINK_WAIT` seconds (default 1200: a build with its compiled namespaces; polled each second, busybox's
`flock` has no `-w`), then the refusal `not linked: CHECKOUT is building its stage 0 (its lock ... held after N s)`. The
order is always the worktree's lock, then main's: nothing takes a worktree's lock while holding main's, so no cycle.
Test `.tmp/rv020/f2.sh` (13 cases): main's lock held while its directory is removed and a stage 0 written 2 s later:
the link waits, then links the rebuilt one; a build longer than `ARBACE_SEED_LINK_WAIT=1`: refused within the wait,
naming the build, not "has no amd64/arbace"; no build or no lock file in main: no wait; FROM of the checkout itself: no
deadlock; main's lock free afterwards. At `972f7fa7` 6 fail.

**Finding 3 (low): `bin/gate-demos` from a stale main checkout refused. Holds.** Fix (`bin/gate-demos`,
`stage0_link`): the invoking checkout's stage 0 is made current before it is linked into the scratch worktree, as its
own tools would: in the main checkout `bin/seed --build --no-aot` (kept when its pins are the checkout's, in about
70 ms; else built, about 10 minutes and 8 GB, with a line `the main checkout's stage 0 is not current (...): bin/seed
--build --no-aot` first), in a linked worktree `bin/seed --link MAIN/target/seed` (its own kept, else main's linked);
when none is current, what to run (`bin/seed --build --no-aot` in the main checkout) and no plan (exit 1). Test
`.tmp/rv020/f3.sh` (14 cases, the whole `bin/gate-demos --keep` on a fake checkout whose `seed_go_build` writes a
fake stage 0; the plans fail there, there being no `bin/gate`, which is not what is checked): from main with other
pins, built and the scratch worktree running the new one; from main current, nothing built, the scratch worktree
main's inode; from a worktree, main's linked into it and the scratch worktree; from a worktree with main stale, what
to run and no plan. At `e3cb0478` 11 fail.

**Finding 4 (low): the `:uses` cut-off decided on a record's existence. Holds.** Fix (`bin/lib/gate-run.bash`,
`run_one`): `pass_reads FILE NAME` in place of `[ -f ]`, as `publish_passes` and the planner decide; a record that does
not read lets the step run, and its pass replaces it. Test `.tmp/rv020/f4.sh` (7 cases, `run_one` sourced with `step`
faked, a step decided `after` with a record at its cut-off key): a record that reads cut off; no record, an empty one, a
cut one, an odd-length one and another step's record run; the run's pass replaces the bad one. At `5df57cce` 5 fail.

**Finding 5 (low): `--link` left the rest of a stale stage 0. Holds.** Fix (`bin/seed`): once FROM is kept and before
linking, what `bin/seed --build` writes into a stage 0 directory is removed from OUT: `src/` (the seed unpacked),
`prepare/`, `prepare.ae`, `prepare.log`, `build-*.log`, `aot/`, `aot.key`, `aot.runtime`, and another architecture's
`ARCH/arbace` (its directory too when that leaves it empty); any other file of OUT stays (`-o` may name any directory),
and nothing is removed when OUT is kept already or the link is refused. A linked stage 0 so has no `src/`:
`bin/lib/repr-go/plan-check` (the box's, parked) refuses in a linked worktree with its own message ("no
target/seed/src/mod (bin/seed --build)") rather than reading another seed's module (GTS100). Test `.tmp/rv020/f5.sh`
(8 cases): a stale own stage 0 with all of them and a `notes.txt`: after the link only `amd64/arbace`, `pins`,
`seed.sha256` and `notes.txt`; kept already: its `aot/` stays; refused: OUT untouched. At `251bec79` 1 fails.

**Finding 6 (low): `--essential-compiled`'s split by `NR == FNR`. Fixed before this round** by the rehearsal's
follow-up `5549f17b` (`FILENAME == ARGV[1]` in the three awk calls; an empty `controls.ids` no longer takes
`results.tsv` for the ids). What remained: with no id read (`test/java/controls.edn` emptied, or its controls not one
`{:id "..." ...}` a line, the `sed`'s shape), no control is split off and the control's row from its subject's run is
judged as a test's: a `differ` printed a "not passing" line while the count of passes stayed whole, so the step exited
0 with its control unjudged. Fix (`bin/java-check`): an empty `controls.ids` fails the step (`no control id in
.../test/java/controls.edn`). Test `.tmp/rv020/f6.sh` (10 cases: GTS81's and review 001's seven, on the tail extracted
from the script, and three new: no id with a timed-out subject, no id, the file on one line): at `e443577e` the three
new fail (exit 0); at `5549f17b^` (the `NR == FNR` split) the step failed with `2 tests: 0 pass`, the finding.

**Finding 7 (low): companions with no record never pruned. Holds.** Fix (`bin/lib/gate-run.bash`, `gate_prune`): per
step directory, each `KEY.log`, `KEY.inputs` or `KEY.out` with no `KEY.edn` and older than a day (as the temporaries'
rule: a younger one may be a publication in progress, `publish_passes` moving the companions before the record) is
removed, named on a line of its own (`gate --prune: STEP/KEY12 (no record: its .log .inputs .out)`), counted in the
summary (`..., N left without a record removed in STORE`); `--dry-run` names them. Test `.tmp/rv020/f7.sh` (6 cases):
a pass two days old with its record kept whole (one of the last 5), orphans two days old removed (named by
`--dry-run`, which removes nothing), fresh orphans kept. At `64f9dd12` 3 fail.

**Commits** (on `gate-merge`, after `bf6a281d`): `251bec79` (1), `972f7fa7` (5), `e3cb0478` (2), `5df57cce` (3),
`64f9dd12` (4), `e443577e` (7), `1fbe580c` (6).

**What the merge must check** (with the earlier lists).

- In a linked worktree, once main's stage 0 is rebuilt with this branch's `bin/seed`: a link with a stale stage 0 of
  the worktree's own leaves `target/seed` holding `ARCH/arbace`, `seed.sha256` and `pins` alone; a link run while main
  rebuilds (`bin/seed --build` in main) prints `waiting for /root/arbace's stage 0 build` and then links the new one
  (through `bin/gate`, the stage0 step's line comes after the wait: `stage0_choose` writes `bin/seed`'s output to a file,
  GTS101); a link killed partway (Ctrl-C) is repaired by the next tool call.
- `bin/gate-demos` from the main checkout right after the merge's rebuild: no "not current" line (main's own stage 0
  current), the scratch worktree's executable main's inode.
- The first `bin/gate --full`'s `--prune`: its summary line names the orphans removed; any it lists should be keys
  of interrupted runs (GT7's reruns), never one with a record.
- `--essential-compiled` with today's `test/java/controls.edn`: its control line as before (the ids c00001 and c00002
  read).
- `after` steps (`:uses`): their "cut off" skips as before; a record that does not read at a cut-off key now runs the
  step (none is expected in the store after GTS80's publication).

**Proposals (GTS100-GTS101).**

- **GTS100 A linked stage 0's `src/`.** `--link` now removes a stale `src/` and links none, so
  `bin/lib/repr-go/plan-check` (the box's plan check, parked) refuses in a linked worktree. Options: (a) as built (its
  message names `bin/seed --build`); (b) `--link` hard-links FROM's `src/` too (`cp -al`, checked by `diff -rq`);
  (c) plan-check unpacks the seed's `mod/` into its own work directory (the seed archive is the checkout's). *Recommended:
  (a) now, (c) with the box's return*: plan-check is the only reader, and its input is the seed, not stage 0's copy.
- **GTS101 The gate's stage0 line during a wait.** `stage0_choose` sends `bin/seed --link`'s output to a file and
  prints it after, so a gate in a worktree waiting up to 20 minutes for main's rebuild shows nothing meanwhile.
  Options: (a) as built; (b) `stage0_choose` prints the `waiting for` line as it comes (`bin/seed`'s stderr to the
  terminal, its stdout to the file). *Recommended: (b)*, at the next change to `bin/gate` (in every key with the
  planner): one line, the difference between a gate that waits and one that hangs.

**Slips.** None of the rules': the tests made scratch repositories with linked worktrees of their own under the
worktree's `.tmp/rv020/` (removed with `git worktree remove`), read the review 001 tests from `gate-post-v2`'s `.tmp/`
by path (copied, never run there), and ran the main checkout's stage 0 as `ARBACE_HOST_EXE` (`gts80.sh`'s gate.plan
`passes` on synthetic stores, `GOMAXPROCS=4`). The scratch `bin/gate-demos` runs made and removed scratch worktrees of
the fake repository only.

## Decided (2026-10-31): GTS95-GTS97, GTS100, GTS101

The user decided all five as recommended: GTS95 (b), at the next rekey; GTS96 (a); GTS97 (a); GTS100 (a), (c) when the
box comes back; GTS101 (b), at the next change to `bin/gate`.

## Decided (2026-11-01): GTS102, GTS103

From GT7's reruns 7 and 8 (doc/JOURNAL.md, 2026-11-01). Decided by the user:
- **GTS102** `bin/java-check` takes per-test time limits (`test/java/timeouts.txt`, as goi's `test/goi/timeouts.txt`),
  replacing the `audit-timeout` class: the 13 interp tests near the limit under the audit's ptrace get their own
  limits. At the merge window's rekey (`bin/java-check` is in every Java step's key).
  Redo after the audits (the user, 2026-11-01, main's journal of that day): `mac/034-gts102` is redone on the merged
  audit-075 and audit-070, the decision kept.
  **GTS102 kept, redone after the audits** (a VM's branch `mac/115-gts102`, from main-merge; light: nothing run). The
  limits of `mac/034-gts102` (4bd65bc9), rebuilt on the merged rules; how each composes:
  - *The limit.* `test/java/timeouts.txt` (`JTREG-NAME SECONDS`, `#` comments), read by `limit.bash`'s `program_tmo` as
    goi's file is. `bin/java-check`'s `test_limit` takes the larger of the line and the check's limit (20, or
    `--timeout`): a line raises, never lowers (goi's line replaces `-t`; `bin/gate` passes no `--timeout`, so the two
    rules agree on every gate run). `run_actions`, the one `limited` call, runs each action at it, so every level
    that runs a program has it: interp, compiled, `--essential`, `--essential-compiled`, `again`'s second run. The
    caps are `limited TMO`'s: 5xTMO s of CPU, 20xTMO s of wall (at 60: 300 s and 1200 s).
  - *The second chance.* `attempt_limits` takes the test's limit: the in-run second attempt at twice it (60 then 120;
    kept, GTS180 (d), its attempts in `timeout-attempts.tsv` with the test's limit); the reason "timeout TMO s, then
    2xTMO s", an unlisted test's unchanged byte for byte. `--essential-compiled`'s quiet retry (one attempt,
    `JAVA_CHECK_ONCE`, review 075 finding 4) runs at twice the test's limit (`tmo_scale=2`), not at twice the
    global 20 (which would have given a listed test 40 < 60).
  - *The audited hold.* `:audit-timeout` and its `:audited` rule stay (GTS180 (a): removed only when a clean run
    passes with no audited timeout); only its `:why` names the file. A listed test that still times out under the
    audit at its own limit is held as any other (an interp timeout, compiled passing, in a marked run), its reason
    "timeout 60 s, then 120 s"; the rule needs no list, so nothing in it names the file.
  - *java-held.* It reruns the held ids with `bin/java-check --levels interp --only ...`, untraced, through the same
    `run_actions`: a listed held test reruns at its line, as the everyday gate runs it (its limit is the test's
    everywhere, not an audit-only allowance).
  - *GTS180 (a)'s bumps.* The 14 lines (the 13 of rerun 7 and t03686, rerun 8's 14th) are audit-only bumps at the
    floor, 60: no CPU time of theirs is recorded. After the next clean run each is lowered so that its CPU limit
    (5 times the line) is its quiet CPU time times the usual margin; a line at or below 20 is removed (it would
    change nothing).
  - *GTS180 (b).* nethttp's CPU 20 s and wall 90 s (or 120 and 480) are goi's check's, not java-check's: no interaction.
  - *GTS180 (c), (e).* The JDK reference's limit (`jdk_run_limit`, the test's jtreg timeout) and 137 read as a timeout
    are untouched.
  - *Keys.* `:java-run` leaves the file out and the steps that run programs name it (java-check, java-compiled,
    java-interp, java-compiled-full, java-held), so a lowered line reruns no read, classes, print or diagnostics level.
  The tests near the limit lose nothing else: levels-known.edn holds none of the 14 since audit-070.
  **Decided (the user, 2026-11-02): what sets the 14 lines, and the test.**
  - The line of each of the 14 tests is set by its **audited CPU** (its CPU under the clean run's strace, the
    measurement that timed it out), not its quiet CPU, with the margin **2.5x** as goi's: the CPU limit (5 times the
    line) is the measured CPU times 2.5, so the line is the audited CPU divided by 2. The lines stay at 60 until then and
    are lowered after the next clean run (a line at or below the default 20 is removed). This answers the VM's open
    points 1 and 2 of report 115 (the margin is a number; the audit's CPU sets the line, so the per-test limits replace
    the `audit-timeout` class).
  - *Clarifications of that decision (review 124; the decision stands).* (1) A line is an integer: the audited CPU
    divided by 2 is **rounded up to a whole second**, since `test_limit` takes any line that is not all digits (57.5)
    for the default 20. (2) The lines are **set (raised or lowered)**: a test whose audited CPU is above 120 s gets a
    line above 60; a test that times out again under the audit is raised and measured again, not computed from the
    limit it hit (a killed run reports the limit, not the need). (3) **Raise-only is kept** (034's rule: a line
    raises, never lowers, the check's limit; goi's replace is not adopted), which this answers as open point 3 of
    report 115. (4) This paragraph **overrides GTS180 (a)'s "quiet CPU"** (and the redo paragraph's wording above) for
    these 14; `test/java/timeouts.txt`'s header, which still says "quiet CPU", is left for the lowering commit, which
    edits that file anyway. (5) That commit must also change `test/java/timeouts-test.bash`'s value checks (14 lines,
    each at 60, the names exactly the 14) to invariants (each line an integer above 20, the names a subset of the
    14), and drop or invert its `:audit-timeout` checks when the class goes (GTS180 (a)). The test is `gate-tests`'
    input alone, no Java step keys it (`:java-run` leaves it out), so that edit reruns no Java level.
  - VM 115's limit tests (its report's Appendix A) are committed as `test/java/timeouts-test.bash` (it reads ROOT as its
    first argument) and run by `bin/gate-tests` through `test/gate/java-timeouts-test.bash` (which `bin/gate-tests`' glob
    of `test/gate/*-test.bash` finds); the gate-tests step names the test and the data it reads in its inputs
    (`gate-reads-test`). It needs `python3` (the steps.edn keys).
- **GTS103** `bin/gate --clean --only` refuses when a run the record cites has no logs, instead of counting its steps
  as changed (rerun 8's first attempt selected 53 unchanged steps after its logs were deleted).

## As built: GTS103 (write-ahead)

GTS103, decided 2026-11-01 (a VM's branch `mac/029-gts103`, light: nothing built or run). `test/gate/clean.ae`'s
`select` (lines 112-132 and 149) no longer counts the steps of a run whose logs are gone as changed. Before,
`base-material` read `LOGS-ROOT/:logs/gate/plan/NAME.inputs` of the run each step passed at (its `:run`) and gave nil for
a missing file, so `changed?` was true for every step of a deleted logs directory: rerun 8's first attempt selected 53
unchanged steps after five such directories were deleted. Now `refuse-gone` looks, for the checks whose material is
compared, at each run they cite: when `LOGS-ROOT/:logs`, or its `gate/plan`, is not a directory, it prints one line per
such run, `error<TAB>-<TAB>gate --only: run I of the record (COMMIT, DATE, --only ONLY) has no logs, DIR is missing: the
clean keys of its N steps cannot be compared (restore the directory, or select those steps by name: S,...; GTS103)`, and
exits 2. `bin/gate`'s `only_apply` already prints a failed selection's `error` lines and stops the run (`== gate FAILED:
--only's selection`), so `bin/gate` is unchanged. Which checks are compared:
- with `changed` among ONLY's tokens, every check, before the selection is made (line 132);
- else the checks the selection leaves out (line 149), which MODE checks' stale test compares. MODE builds refuses on
  the same set, so the run stops before a build is made. A run whose steps are all named (`--only c,d`) is not compared
  and not refused: naming them is the way out when the logs cannot be restored.

A step whose own `plan/NAME.inputs` is missing in a run whose logs directory and `gate/plan` are there still counts as
changed: that is a real gap in the run's record, not a deleted run. `select`'s docstring says both.

Tested (`.tmp/fix-tests/029/gts103-test.sh`, not committed): `select` extracted from `clean.ae` and run under joker
(v1.5.8; no Java interop, so `File`'s `.isFile`/`.isDirectory`, `read-file` and `System/exit` are shimmed textually), on a
synthetic record of two runs (run 0 cites checks a, b; run 1 cites c, d) and a logs tree. On the merge commit (`8053e906`,
before GTS103), with run 1's logs deleted, `--only changed` printed `run c`/`run d ... its material changed` and exited 0,
and `--only a` (checks) failed with "2 steps not selected have changed": 5 of 10 cases fail. On GTS103's commit, all 10
pass: both modes refuse with the line above, for `changed` and for `--only a`, and for a logs directory without
`gate/plan`; `--only c,d` is not refused; and with only `d.inputs` missing in run 1's logs, `d` runs as changed and `c`
is skipped.

What the main host's run must check: `bin/gate --clean --tag TAG --only changed` with one cited run's logs directory
moved aside prints the refusal and `== gate FAILED: --only's selection` before any build is made; put back, the same
command selects as before. `clean.ae` is in no key, so nothing is rekeyed.

## Proposals (GTS110-GTS115): the judge audit of j2g-edge, generated-check and provenance-check (VM report 041, 2026-11-01)

Findings 2 to 6 of the report are fixed on the branch `audit-041` (one commit each; tests `test/gate/*-test.bash`);
finding 1 and the choices made on the way are proposed here, none decided.

- **GTS110 The reader hash covers less than the reader** (report 041, finding 1; not fixed on the branch: it rewrites
  all four provenance files and waits for a merge with the other branches).
  - Options: (a) hash `arbace/repr/java/*.ae` less a named exclusion list (print, roundtrip, coverage, split, jtree), so a
    new file on the read path is in by default, and add the front end the read reaches through `resolve.ae`
    (`arbace/classes/{analyze,env,types,lower,parse,opcodes,interp,go,emit}.ae`); the `provenance` step's `:inputs` gain
    `arbace/classes/`; (b) derive the list from the requires closure of `arbace.repr.java` (an awk over the `ns` forms),
    plus the same front end; (c) as built (a hand-kept list of 24 files).
  - *Recommended: (a)*: a list one cannot forget to extend, no parser of `ns` forms to keep right; the exclusion list is
    five names, a blind spot only if one of them joins the read path (a new file is in by default). The writers then rewrite the provenance after a change to `analyze.ae` or `env.ae`: that is the price and
    the point (it is the "a day later" slip the step was made to close). To be done in the commit that rewrites the four
    files' hash, after the merges.
  - **Decided (the user, 2026-11-01): (a).**
- **GTS111 jrt's JVM-generated files stay outside generated-check** (finding 2, third item): `standin_{lang,character,
  reflect}.ae`, `manifest.edn`, `manifest_test.ae`, `reflect_tables.ae` (`bin/jrt standins|manifest`), which the frozen
  JVM's reflection generates.
  - Options: (a) exempt, written in `bin/generated-check`'s header (as built); (b) a `--check` for them beside j2g-edge
    on the `:frozen` host (a second heavy JVM step, the same JVM answers j2g-edge already pins in `jdk/edge.edn`);
    (c) a cheap proxy: the hash of their inputs recorded in the file's header and compared (seconds, no JVM; it catches
    "inputs changed, not regenerated", not "generator changed").
  - *Recommended: (a)*; (c) if one of them goes stale in practice. `bin/jrt modules --check` and goi's pair, which need
    no JVM, are in the check.
  - **Decided (the user, 2026-11-01): (a).**
- **GTS112 The frozen jar's selection** (finding 3). As built: `frozen_pin` checks `FROZEN_JAR`/`ARBACE_ORACLE_JAR` and a
  built tag's jar against the pin line of the file name, a name with no line is an error, `FROZEN_ALLOW_UNPINNED=1` only
  warns (for the paths that make a pin); j2g-edge declares `:env J2G_FIXTURES J2G_EDGE_WORK`, javac-verify and j2g-edge
  the `:jdk` host; a `J2G_EDGE_WORK` that holds or lies in a tracked file is refused (status 2).
  - Options for what remains: (a) as built, and `FROZEN_CP` (adds to the class path, unchecked) left; (b) also
    `FROZEN_CP`, `FROZEN_TAG` and `ARBACE_ORACLE_*` in the steps' `:env` (`FROZEN_ALLOW_UNPINNED` is refused by `frozen_pin` when `GATE_EXE` is set, as built); (c) `frozen_java` refuses `FROZEN_CP` when
    `GATE_*` is set (inside the gate).
  - *Recommended: (b)*: cheap, and a pass then records which jar and class path it ran on. Whether the `:frozen` host
    should hash the jar that ran rather than the pin file is the same question; the pin check makes the two equal.
    Not decided on the branch: the `:env` change rekeys j2g-edge, javac-verify.
  - **Decided (the user, 2026-11-01): (b).**
- **GTS113 What `bin/j2g-edge trace` sees** (finding 4). As built: it fails on a recording with no traced event, and runs
  with `J2G_JOBS=1` (par-mapv is then `mapv` on j2g's own thread). The runtime's analysis `future`
  (`arbace/j2g/world.ae`, on a host with id spaces) still runs off the main thread.
  - Options: (a) as built; (b) bind a dynamic var in j2g's `run` that the futures convey, and count a call when it is
    bound, whatever the stack; (c) a switch (`J2G_ANALYZE_SYNC`) that analyzes on the caller's thread under trace; also a
    floor for the allowed categories instead of zero.
  - *Recommended: (b)*: it covers every future, now and later, at the price of one binding in `run`; the floor needs a
    first real recording on the main host to choose it from. Not run on a JVM here (the gate needs the host).
  - **Decided (the user, 2026-11-01): (b).**
- **GTS114 The tests of the scripts** (`test/gate/{generated-check,frozen,j2g-edge-record,edge-verdict}-test.bash`,
  fabricated trees and fake executables under `.tmp/`, seconds). Not in any step yet.
  - Options: (a) one light essential step `script-tests` running them, inputs the scripts and the tests; (b) run from
    `make check-makefile`'s step; (c) by hand.
  - *Recommended: (a)*: a gate script is changed rarely and silently; a step keyed on the script and its test costs
    seconds when unchanged.
  - **Decided (the user, 2026-11-01): (a).**
- **GTS115 j2g-edge's lock** (finding 5): `record` removes its three intermediate files and takes a lock on
  `$work/.lock`, polled once a second up to `J2G_EDGE_LOCK_WAIT` seconds (3600: busybox's `flock` has no `-w`).
  - Options: (a) as built; (b) a distinct work directory per run (`$work.$$`), no lock; (c) fail at once when locked.
  - *Recommended: (a)*: the gate's step and a hand-run `update` should queue, not race; (b) loses the kept logs.
  - **Decided (the user, 2026-11-01): (a).**

## As built: GTS111-GTS115 on the branch `audit-041` (2026-11-01)

- GTS112 (b): `FROZEN_CP`, `FROZEN_TAG`, `ARBACE_ORACLE_JAR` and `ARBACE_ORACLE_TAG` are in the `:env` of the five steps that
  run the frozen JVM (`j2g-edge`, `oracle-go`, `javac-verify`, `repr-java`, `jrt-convert`; `oracle-go` also has the
  `:frozen` host and `ARBACE_ORACLE_EXPECTED`), checked by `test/gate/frozen-env-test.bash`. A gate that scrubs the
  environment of `FROZEN_*` and `ARBACE_*` (the branch `mac/029-gts103`'s `gate_scrub_env`) drops these variables
  unless it keeps the names a step declares in `:env`: until then the declarations key the empty value (safe: the tools
  run on the pinned jar) and only document the variables. To settle at that merge together with the scrub's list.
  Settled (queue 085, report 084 finding 5): `gate_keep_env` keeps every name a step of the table declares in `:env`
  (`gate_declared_env_of`, the table's `:env` vectors read in awk before stage 0, outside strings and comments), so a
  caller's `FROZEN_CP`, `FROZEN_TAG`, `ARBACE_ORACLE_*`, `J2G_FIXTURES` and `J2G_EDGE_WORK` reach the steps and their keys
  hold the values; an undeclared `FROZEN_JAR` is still dropped. `test/gate/declared-env-test.bash` (no executable);
  `gate-tests` takes `bin/gate` among its inputs. A kept name is visible to every step: one that reads it without
  declaring it would run unkeyed, which `test/gate/frozen-env-test.bash` rules out for the frozen JVM's variables.
- GTS113 (b): `arbace.j2g.model/*run*` (bound in `arbace.j2g.main/run`), `run-fn` and the marker frame `on-run-thread`;
  the trace counts an event whose stack holds `arbace.j2g.main$run` or `arbace.j2g.model$on_run_thread`
  (`test/j2g/edge_verdict.ae`'s `in-run?`). Every future of j2g goes through `run-fn` (par-mapv, the runtime's analysis,
  the report). Not run on a JVM.
- GTS114 (a): the step is `gate-tests` (not `script-tests`), `bin/gate-tests` (`make gate-tests`), the tests
  `test/gate/*-test.bash`. A test marked `# needs: exe` takes `ARBACE_HOST_EXE` or stage 0; with neither it is named as
  not run and the status is 1 (`--no-exe`: 0). `test/gate/gate-reads-test.bash` holds the step to its `:inputs` by
  strace, as `bin/gate --audit` will.
- `bin/j2g-edge`: the work directory must lie under the tree's own `.tmp/`, or outside every checkout; a tree that is
  not its repository's root (an archive under another checkout) accepts only its own `.tmp/`. A work directory in
  another checkout's ignored `.tmp/` is refused (too strict, safe: `git check-ignore` could admit it).

## Decided (2026-11-01, audit 040): GTS120-GTS126

Proposals from the branch `audit-040` (the VM's audit of CLAUDE.md against the code, queue task 040, and its review, queue task 045).
All decided by the user, 2026-11-01, as recommended; what the branch built is named in each.

- **GTS120 where the gate's executables directory is computed for the tools run by hand** (finding 3, 5). Options: (a) one
  library, `bin/lib/gate-cache.bash` (`arbace_main_checkout`, `arbace_gate_exes`, `arbace_gate_cache`), used by `gate_env`,
  `bin/arbace-go`, `bin/diffcheck`, `bin/generated-check`, `bin/clojure-tests`, `bin/java-check` and `bin/lib/program.bash`,
  `ARBACE_GATE_CACHE` an override (built); (b) the function in `bin/lib/version.bash`; (c) only document that a caller sets
  `ARBACE_GATE_CACHE` to `ARBACE_GATE_EXES/KEY20`. *Recommended: (a)*: (b) mixes the version map with the gate's layout, (c)
  keeps the trap. Cost of (a): `bin/lib` is in `gate_key`, so this change rekeys both builds once; a hand run computes
  `bin/arbace-go --gate-key` (a few seconds of hashing) per call.
  - **Decided (the user, 2026-11-01): (a).**
- **GTS121 a miss of the gate's build and another key's directory** (finding 3). Options: (a) `gate_build` replaces only a directory it
  made, an allow-list checked before it builds or removes anything: none yet, this key's, or one holding a `key` file whose
  name is neither `javac-...` nor another key's; anything else (the executables' root and its parents, javac's tool's
  directory, another key's, any directory without a `key` file) is refused (built, review 045 and 048 N3); (b) never
  `rm -rf`: move a stale directory aside as `NAME.old`; (c) as before. *Recommended: (a)* now, (b) if a stale `.tmp/arbace-go-gate`
  style directory should also survive. `bin/gate`'s steps never hit it (they pass the checkout's own key).
  - **Decided (the user, 2026-11-01): (a).**
  - As built since review 051 (A, B): "one holding a `key` file" is narrowed to a gate build's shape (`bin/arbace-go`'s
    `gate_made`: a `key` file holding a 64-hex key, `version.edn` and `amd64/`), since bin/diffcheck's work directory and
    the box VM's (an ssh key) keep a file named `key`; an `ARBACE_GATE_CACHE` with trailing slashes is the same directory,
    one ending in `.` or `..` is refused.
- **GTS122 the `--g1` default** (finding 4). Options: (a) comments and docs say `--g1 "$GATE_CACHE"`, behaviour unchanged (a
  directory not at the checkout's key builds G1 with a note; built); (b) `--g1` without a directory takes `arbace_gate_cache`;
  (c) a `--g1` directory at another key is an error rather than a note. *Recommended: (a)*, then (b) for hand runs.
  - **Decided (the user, 2026-11-01): (a) now, (b) after the merge (not built).**
- **GTS123 `ARBACE_SEED` and `ARBACE_SEED_GO`** (`bin/lib/host.bash`). Options: (a) the host reads `ARBACE_SEED_GO` as `bin/seed`
  does, root-relative like it, `ARBACE_SEED` dropped (built; nothing else read it); (b) accept both, `ARBACE_SEED` as an alias;
  (c) `bin/seed` follows the host. *Recommended: (a)*.
  - **Decided (the user, 2026-11-01): (a).**
- **GTS124 the first tool run in a fresh worktree** (finding 1). Options: (a) document (`ARBACE_HOST_EXE` at main's stage 0;
  built, in CLAUDE.md); (b) `arbace_host_exe` builds stage 0 with `--no-aot` (the gate's own mode; the tools need no compiled
  namespaces, `program_base` makes them when a program wants them), saving about 3 minutes per worktree; (c) a worktree
  without a stage 0 uses the main checkout's when the seed pins are equal. *Recommended: (a) now, then (b)*; (c) shares a binary
  between checkouts whose `ARBACE_PATH` loads differ, which the key of `--gate-build` would then have to know.
  - **Decided (the user, 2026-11-01): (a) now, (b) after the merge (GTS82 (a); not built).**
- **GTS125 the heavy lock for a tool run by hand** (finding 2). Options: (a) document `bin/heavy-lock CMD` (built); (b) when
  `ARBACE_HEAVY_CMD` is unset, the tools default to `bin/heavy-lock` (a hand run then queues; `ARBACE_HEAVY_CMD=env` opts out);
  (c) only the whole-program j2g runs default to it. *Recommended: (a)*, then (c): (b) would make every `bin/j2g` of a light
  experiment wait behind a gate's heavy step.
  - **Decided (the user, 2026-11-01): (a) now, (c) after the merge (not built).**
- **GTS126 how a miss fills the directory** (review 045, 4, review 048, N2). Options: (a) the build is copied into `KEY20.tmp.PID`
  and put in place with `mv -T` at the end, the old directory renamed aside, then removed: a reader sees the old directory or
  the whole new one but for the instant between the two renames, a failed build or copy leaves the old; (b) a `flock` around
  the whole miss, a run that waited checking the key again and taking the first's build; (c) the scripts run by hand call
  `--gate-build` under `bin/heavy-lock` when `ARBACE_HEAVY_HELD` is unset (the gate's `go-build` is `:heavy`).
  **Built: (a) with (b)** (`gate_miss` under `flock` on `EXES/.KEY20.lock`; (a) alone raced: two misses failed or left a copy);
  readers stay unlocked, so a `--check-cached` landing between the renames sees a miss. *Recommended: (a) with (b), then (c)*:
  (c) would make a hand run wait behind the gate's heavy steps instead of only behind a build of its own key.
  - **Decided (the user, 2026-11-01): (a) with (b) now, (c) after the merge (not built).**
- The new tests (`test/gate/gate-cache-test.bash`, `stale-comments-test.bash`, `host-seed-test.bash`) are bash over fabricated
  trees under `.tmp/`, run by hand, in no gate step: a step (light, inputs `bin/` and `test/gate/`) would run them with the
  essential gate; *recommended*, left for the user.

## As built: GTS81 (a), the crops' controls (write-ahead, queue 064, 2026-11-01)

Branch `mac/064-gts81` from `mac/054-merge` (`a69c1dfc`), in the light tier (no Arbace executable, no build, no gate run):
GTS81 (a)'s negative controls for the families gate-post-v2 left out, the crops' checks. The design is GTS81's: a *crossed
pair*, the run (or read) of one case of the corpus judged by the family's own comparison against the expected result of
another case, both passing in the records; it runs inside the check's own run (no case, build or run of its own, but the
expect action's one run), a control that passes (`control passed:`) or does not reach the judge while its subject did
(`control not judged:`) fails the check, and one whose subject (or reference) a selection left out is printed as left. No
control is a row of the results, the records, the classes or the counts. Every judge below is tested by a joker copy of its
functions or by its shell functions extracted and run alone (the report of queue 064 holds the tests): the controls differ
on the real data files; a judge that passes everything, and the control made to pass (its reference its subject), fail the
check; a missing reference is not judged and fails; a selection leaves the control. None of these checks is a gate step;
`test/goi/controls.txt` is a gate input (goi-check, goi-aot, goi), the new line of LEVEL nethttp rekeys them.

**Every check family** (P: a control on this branch; M: missing, the proposal below it; cost per run: what the control adds):

| family | control (file:line) | how the judge knows it | out of the counts | cost |
|---|---|---|---|---|
| Java interp, compiled, classes, print, diagnostics, read (`--forms verify`) | P: c00001, c00002, `test/java/controls.edn:28,30` | plan lines `control`, `control-diag`, `control-print`; `java.check/report`, `--essential-compiled`'s tail; `forms_controls` (`bin/java-check:1160`) | the ids apart from tests, `check-LEVEL.edn` and classes | none (the subjects' runs) |
| goi interp, aot, errorcheck, directory | P: `test/goi/controls.txt` (interp, aot lines) | `controls_of` / `controls_judged` (`bin/goi:657,662`), `run_verdict` (`:643`) and the errorcheck/dir verdicts | `_control/` rows taken out of `results.tsv` | none |
| goi's net/http corpus (`bin/goi check --corpus nethttp`) | P (new): `test/goi/controls.txt`, LEVEL nethttp `_control/client_get-vs-mux_patterns` | `nethttp_one` prints the row from the subject's run against the reference's gc run; `nethttp_controls_judged`, before `nethttp_report` records | `_control/` rows taken out of `results.tsv` | none |
| the suite (eval, `--aot`, `--aot --essential`) | P: `test/clojure/controls.edn` | the report's `regressions` (`test/run_clojure_tests.clj:338`) | no namespace of the results | none |
| the oracle | P: control-1, `test/oracle/controls.edn` | `oracle.runner/controls-ok?` | no case of the record | none |
| diffcheck | P: control-1, `test/diffcheck/controls.edn` | `controls-ok?` (`test/diffcheck/main.ae:201`) | no case of known.edn | none |
| repr/c `check --c23` | P (before this branch): `arbace/repr/c/c23check.ae:113` `control-judge` (wrong prints refused) | its own verb | its own | its own |
| C run level (`bin/ci check`, `check --aot`) | P (new): `test/c/controls.edn` `:level :run` `_control/fannkuchredux-vs-fasta` | `arbace.c.run/control-result`, `controls-failing` in ci's judge and cf2g's (the same `result` rule) | not in `results.edn` or the record; a failing row of its own id | none |
| C dg level (`bin/ci dg`, `--essential`) | P (new): `test/c/controls.edn` `:level :dg` `_control/bitint-75-vs-attr-syntax-3` | `arbace.c.dg/control-result` (`verdict`, then `message-verdict`, as a row), `control-rows` among the failing rows | not in the rows, the record or `judge-rows.edn` | none |
| OCaml `bin/oi check`, `check --aot`, `suite check [--aot]` | P (new): `test/ocaml/controls.txt` judge lines (`check-oi.edn`, `check-aot.edn`, `check-suite-oi.edn`, `check-suite-aot.edn`) | `controls-ok` in `test/ocaml/oi_check.ae` and `o2j_check.ae` (`result-of` against the reference's ocamlc/ocamlopt run), before recording | not in the rows | none |
| OCaml `bin/oi suite expect` | P (new): `test/ocaml/controls.txt` expect line | `suite_expect_one`'s `@CTL=ID=REF` (the final correction against REF's text by the action's `cmp`), `expect_controls_judged`, before recording | `_control/` rows split off before the record is written | one expect run (two tool runs, about a second) |
| Scheme `bin/si check`, `check --aot` | P (new): `test/scheme/si/controls.edn` (the suite branch and the byte comparison) | `arbace.scheme.check/control-result`, `controls-code` in the judgment's exit | not in the results or the counts | none |
| C++ `bin/cppi lower-check` | P (new): `test/cpp/controls.edn` `_control/bitfields-vs-io` | `arbace.cpp.check/control-result` (`run-verdict`, factored out of `file-result`), the judge's exit; `test/cpp/selftest/controls.sh` | not in `results.tsv` or `summary.edn` | none |
| Scheme `bin/si r7rs`, `srfi`, `mats`, `ecraven`, `chibi-tests`, `test` (expand) | M | | | |
| OCaml `bin/oi repl-check`; `bin/repr-ocaml roundtrip` | M | | | |
| C `bin/repr-c check --tokens`, `parse-check`, `bin/ci annotations`, `bin/repr-c roundtrip` | P (queue 144; its judges' deftests pass on stage 0, 31 assertions; the runs over the corpora at the window; judged in the `--full` steps `c-tokens`, `c-parse`, `c-annotations`, `c-roundtrip`, their benchmarksgame parts): `test/c/controls.edn` `:lex`, `:pp`, `:gcc-digest`, `:tree`, `:annot`, `:roundtrip`, fannkuchredux.c against fasta-8.c | after the corpora, from the dumps the run keeps: `arbace.repr.c.ppcheck/token-controls` (`same-dump?`, `gcc-digest-agrees?`), `parsecheck/tree-controls` (`same-tree?`; `check-file` keeps the controls' dumps), `annot/annot-controls` (`annot-status`), `rtcheck/roundtrip-controls` (levels 3 and 4 crossed, `judge-row`); each in its judge's exit | not in `files.tsv`, the known files, the results files or the counts | none (the corpus's own dumps) |
| C++ `bin/cppi runtime-build`, `bin/repr-cpp roundtrip`, `pp-check`; `bin/repr-llvm roundtrip` | M | | | |
| repr/java `parse-check`, `front-check`, `attr-check`, `nojavac-check`, `roundtrip`, `check --jdk`, `check --suite` | M | | | |
| repr/go `native-check`, `roundtrip`; repr/clojure `check` | repr/go P (GTS88 (b), below: `test/repr/go/native-controls.edn`, `test/repr/go/roundtrip-controls.txt`; since `controls-cg`, 2026-11-08, also the known differences, level `:known`, and the directory tests, kind `dirtest`); repr/clojure P (`controls-cg`: `test/repr/clojure/rules-controls.edn`, `roundtrip-controls.edn`; "As built: GTS81 (a), Clojure's and Go's last families") | | | |
| `bin/generated-check`, `bin/j2g-edge verify`, `bin/provenance-check`, `bin/reap` | M (VM report 041's GTS110-GTS115 cover them) | | | |

**The pairs**, each checked against the records here: C run, fannkuchredux.c and fasta.c (status 0 both, other stdout
digests; both pass in `test/c/check-linux-amd64.edn`); C dg, bitint-75.c (one dg-error, line 10) and c23-attr-syntax-3.c
(dg-errors on lines 7, 9, 14, ...: gcc 15.2's files read at gcc-mirror/gcc `releases/gcc-15.2.0`, `gcc/testsuite/gcc.dg/`),
both in `test/c/essential-dg.txt` so `--essential` judges it; OCaml, asmcomp/compare and asmcomp/evaluation_order (oi and
AOT), basic-modules/main and basic-multdef/usemultdef (the suite), tests/basic/patmatch_for_multiple.ml and
patmatch_incoherence.ml (expect); Scheme, racket/enums and racket/lists (26 tests against 72), si/amb and si/data; C++,
samples/bitfields.cpp and samples/io.cpp (status 0, 43 bytes against 6, built by g++ here); net/http, client_get and
mux_patterns (other want.out).

**Proposals for the missing families** (for the user; numbers at the merge):
- *Scheme r7rs*: a crossed pair through the `against-references` predicate: a test si passes judged against the Chez and
  Chibi answers of a test both references fail (a both-fail entry of `ref-r7rs-chez.edn`/`ref-r7rs-chibi.edn`, paired by
  source); it must give an item. *srfi*: one program's output judged by `srfi-result` with another's expected report line
  (`srfi-N: P passed`); *mats*, *ecraven*: a benchmark's CSVLINE judged against another's expected result; *chibi-tests*:
  one library's si marks against another's Chibi marks (`test-marks`); *expand* (`bin/si test`): a case's run against another
  case's Chez `:out` (`expand.ae`'s `judge`). Each in `arbace/scheme/corpora.ae` beside the existing judge, a few lines;
  none needs a run.
- *OCaml repl-check*: the session's output compared with another recorded session (none exists: a second, two-line
  `session-b.ref` would be the reference), `cmp` must fail; *repr-ocaml roundtrip*: one file's printed dump compared with
  another's original (`do-compare`).
- *C annotations, repr-c roundtrip, parse-check, tokens*; *C++ runtime-build, repr-cpp roundtrip and pp-check, repr-llvm's
  objects*: a file's level (annotations, printed text, tokens, object) compared with another file's by the check's own
  comparison (`judge-row`, `rtcheck/judge`, ppcheck's `judge`; repr-llvm's object `cmp`, bash), the pair from the corpus's
  passing files.
- *repr/java's tree checks* (parse, front, attr, nojavac): one file's native tree (or facts, forms) compared with another
  file's javac tree by the check's comparison, inside its per-corpus job; *roundtrip* and *check --jdk*: one file's forms
  against another's recorded hash; *repr/go native-check*: a dump's tree against another dump's helper tree inside
  `check-job` (GTS81's note: cheap to run, the pairing needs the job's indices); *repr/clojure*: one file's round trip
  against another's text. These need javac's tool or the tools' host: the main host.
- Every control here is in its family's own data file; the main host's first run of each check confirms each control
  differs on real runs (the pairs were chosen from the records and, for C and C++, the sources; nothing here ran the
  checks themselves).

## Proposed (2026-11-01): GTS130-GTS133 (GT7's audit 061, repr/java's tree checks; none decided)

**Decided (2026-11-01, the user): GTS130-GTS133, GTS137** (on main's doc/JOURNAL.md, "2026-11-01: the user's decisions
after the tag"; VM report 103's sheet 2, the source's picks; GTS137 is proposed in the next section):
- **GTS130 (a):** the new records are flat maps read by awk (`judge_flat_get`, `judge_flat_set`), as built.
- **GTS131 (c) then (a):** the mutants' digest recorded by hand from a run before merging; failing until recorded stays
  the rule.
- **GTS132 (b):** a corpus with no recorded diagnostics count fails (built, review 067); tests and mutants are recorded
  by `parse-check --corpus tests,mutants --record` on the main host.
- **GTS133 (b) at the next reader change:** `split.ae` counts bridges per corpus with the next change to the reader's
  namespaces; until then the judge refuses a non-empty `:bridges`, as built.
- **GTS137 (a) after the first record:** a `--full` step `repr-java-jdk`, `:heavy true`, once the first real run records
  `jdk26u-fallbacks.edn` (its `:mem-gib` and `:summary` measured then).

Made on branch audit-061 where neither javac's tool nor jdk26u exist: the judges are tested over fabricated trees and a
stubbed `bin/repr-java` (`test/repr/java/judge-*-test.bash`), the records below are not measured.

- **GTS130 Where the new records live.** Options: (a) flat maps read by awk (`judge_flat_get`, `judge_flat_set`:
  `test/repr/java/expected/jdk26u-fallbacks.edn`, `parse-check-diagnostics.edn`, `parse-check-mutants.edn`), so the
  judges need no tool and the tests need none; (b) keys inside the existing known files (`parse-check-known.edn`
  `{:CORPUS {:forms #{...} :diagnostics n}}` as front-check's already allows), read by `arbace_tool`. *Recommended: (a)*
  (as built; (b) makes a corpus's known set a map and every reader of the file learn it).
- **GTS131 The mutants' record, as committed.** The mutants' digest is not recorded (`parse-check-mutants.edn` is `{}`),
  so the first real `parse-check --corpus mutants` fails naming the digest. Options: (a) fail until recorded (as built:
  nothing is silently unchecked); (b) pass with a notice until recorded (the gate stays green, the hole stays open until
  someone records); (c) record it by hand from a run before merging. *Recommended: (c), then (a) stays as the rule.*
  The finding's other suggestions are not built: a Random per file seeded by its path (changes `jtree.ae`, the reader's
  namespace), sites drawn from javac's tokens, the 4,000 files chosen from `git ls-files` at the pinned commit.
  Recommended after the next change to the reader's namespaces.
- **GTS132 The diagnostics counts.** Samples, baseline, jdk, javac and jdk26u are recorded 0 (the report's expectation,
  not measured; if a corpus has a legitimate syntax error, the first run fails with the count and `--record` fixes it);
  mutants and tests are not recorded and are said so. Options: (a) as built; (b) record them before merging and fail on
  an unrecorded corpus; (c) have `jtree`'s `-main` fail on diagnostics (a change to the reader's namespace).
  *Recommended: (b) at the first real run, (c) never (the mutants hold errors on purpose).*
- **GTS133 attr-check's `:bridges`.** Options: (a) the judge refuses a non-empty `:bridges` set (as built; a future
  admitted bridge needs a deliberate change to the judge); (b) `split.ae` counts bridges per corpus
  (`{:CORPUS {:bridges {read n}}}`), a change to the reader's namespace that rewrites the provenance; (c) leave it.
  *Recommended: (b) at the next change to the reader, (a) until then.*
  Also not built: finding 8's `rm -rf "$work/$c"` at the start of each front-check corpus (stale module trees summed and
  judged) and per-corpus attr/split/nojavac tables; and `REPR_JAVA_VENDOR_READ` as a step's `:env` (jdk.bash is no step,
  GTS-035 #4).

## Proposed (2026-11-01): GTS137 and a note on GTS132 (review 067 of audit-061; none decided)

- **GTS132 as now built:** its option (b) is built: a corpus with no recorded diagnostics count fails (tests and mutants
  until `parse-check --corpus tests,mutants --record` runs on the main host with the javac tool; not recorded here).
- **GTS137 `check --jdk` in no gate step** (035 #4; the fallbacks ceiling of audit 061 #1 only runs by hand). Options:
  (a) a `--full` step `repr-java-jdk`, `:heavy true`, `:env ["JDK_SRC" "JDK" "REPR_JAVA_VENDOR_READ"]`
  (`REPR_*` is dropped by 029's scrub, so `gate_keep_env` would need the last), after measuring its peak memory and
  time on the main host; (b) leave it by hand (`make repr-java-jdk`); (c) fold it into `repr-java-nojavac`'s jdk
  corpus. *Recommended: (a), after the first real run records `jdk26u-fallbacks.edn`.* Not added: the step's `:mem-gib`
  and `:summary` cannot be measured here.

## Proposed (2026-11-01): GTS134-GTS136 (GT7's audit 065, doc/ALPINE.md and bin/alpine-env; none decided)

**Decided (2026-11-01, the user): GTS134-GTS136, GTS138** (on main's doc/JOURNAL.md, "2026-11-01: the user's decisions
after the tag"; VM report 103's sheet 2, the source's picks):
- **GTS134 (a):** a dependency with several installed providers is no edge, met only by a provider the line's closure
  holds, as built.
- **GTS135 (a):** the host's line regenerated on the host (`bin/alpine-env world` and `check`) after the crops merge.
- **GTS136 (b):** of the other findings only the verb `doc` and `simulate --arch` (not built).
- **GTS138 (a):** providers offered by the repositories read from the index cache, an installed exact-name package the
  edge alone, as built (review 108).

- **GTS134 A dependency with several installed providers.** Options: (a) it is no edge, and `check` counts it met only
  by a provider the line's closure holds, naming it otherwise (as built); (b) resolve like apk: an exact name first, then
  the highest `k:` provider priority; (c) follow every provider (the old closure; passes a line that misses one).
  *Recommended: (a)* (conservative; the line must name one provider, as it now names `openjdk25-jdk`). Not run against
  the amd64 host's real database: `check` may now ask for a provider to be named there; run it on that host first.
- **GTS135 The host's own line.** Not edited: its counts (560, 84, 67, 636), its date (2026-10-12) and its names are the
  amd64 host's and were not regenerated. The audit proposes `ocaml5` to `ocaml5-compiler-libs` (ocaml-o1's diff),
  `chibi-scheme` and `openjdk25-jdk` added. Options: (a) regenerate the section on the host with `bin/alpine-env world`
  and `check` once the crops merge; (b) edit it now by the report's text. *Recommended: (a).*
- **GTS136 `alpine-env`'s other findings (#6, #9), not built.** A verb `doc` comparing the doc's first `apk add` block with
  `world`; `simulate --line doc|arbace --arch A --keys-dir /usr/share/apk/keys/ARCH`; `@tag` and `!name` world entries;
  `LC_ALL=C` and a second sort in `simulate`; dropping `check`'s dead `extra` branch; whether the line keeps version pins
  (`linux-virt=...`). Options: (a) all in one change after GTS134; (b) only `doc` and `--arch`; (c) none. *Recommended: (b).*

- **GTS138 (review 068 of audit-065) providers offered by the repositories.** A name counts as apk's choice when the
  index cache offers several packages for it, not only when several are installed (one installed JDK would otherwise
  drift to a newer `-jdk` and `world` would drop it). Options: (a) as built: the index cache read offline
  (`/var/cache/apk/APKINDEX.*.tar.gz`), an installed exact-name package wins and is the edge alone, one only offered
  makes the name apk's choice (review 108), `so:`/`cmd:`/`pc:` names count installed providers
  only; (b) every name, `so:` too (11 more names to put in the line on the amd64 host); (c) a short always-named list
  (`openjdk25-jdk`). *Recommended: (a).* Run on the amd64 host (this worktree shares its database), `check` now fails
  naming five providers the host's world does not: busybox-binsh (`/bin/sh`), ifupdown-ng, mkinitfs,
  openjdk25-jdk and openssh-client-default (with the packages only they pull: bridge, kmod, lddtree, ...);
  `apk add` them on the host (puts them in world) or accept them as the host's, then regenerate the doc's host line
  (GTS135).

## Proposals (GTS140-GTS143) (2026-11-01, branch `audit-060`, none decided)

**Decided (2026-11-01, the user): GTS140-GTS143** (on main's doc/JOURNAL.md, "2026-11-01: the user's decisions after the
tag"; VM report 103's sheet 1, the source's picks):
- **GTS140 (a):** a light gate step each for `test/goi/judge-test.bash` and `test/clojure/judge-test.bash`, keyed by the
  script and the files it cuts from (not built).
- **GTS141 (b):** the kind as a third element of each entry of `check-aot-known.edn`, `bin/goi` reading it (not built;
  `apply_known`'s prefix table is (a)).
- **GTS142 (b):** the run programs listed from the corpus's own list (the reader's `.tsv`), `error no forms` for a
  listed program without forms (not built).
- **GTS143 (a) now and (b) at the next record:** each entry must pass in the record, as built; `bin/goi essential-aot
  --check` re-deriving the list by its rule with the next re-record.

From report 060 (the AOT levels of the suite and goi). The fixes are in `audit-060`; these are the choices they leave.

- **GTS140 Where the judges' tests run.** `test/goi/judge-test.bash` and `test/clojure/judge-test.bash` cut functions out of
  `bin/goi` and `bin/clojure-tests` and run them on fabricated inputs (seconds, the tools' host only).
  - Options: (a) a light gate step each (`:inputs` the script, the file it cuts from, the runner, the hook), so a change
    to a judge reruns its test; (b) one step for both; (c) by hand, `make` targets only.
  - *Recommended: (a)*: a judge that is only tested by hand is the kind of check report 060 found drifting; the step is
    seconds and keyed by the files it cuts from, so it reruns exactly when a judge changes.
- **GTS141 How a known AOT difference names the kind of result it stands for** (finding 2).
  - Options: (a) as built: a table in `apply_known` by the reason's prefix (positions, go command, runtime.GOROOT: a
    fail; -complete: an AOT build error; errorcheck: a fail that is not the printing of the forms); (b) the kind as a third
    element of each entry of `check-aot-known.edn`, `bin/goi` reading it; (c) the whole raw row recorded and compared.
  - *Recommended: (b)* once a second kind of file needs it: the data then says what a reason stands for, and a new
    entry cannot be added without it; (a) is the smaller change and keeps the file's format, as `speed:` did.
- **GTS142 Programs whose forms are missing** (finding 1).
  - Options: (a) as built: the forms path spelled as repr/go does (`forms_rel`); a run program with no forms is still
    left out of the list; (b) list the run programs from the corpus's own list (`gocmp tests`, the reader's `.tsv`) and
    print `error no forms` for any listed program without forms, so a dropped program is a row.
  - *Recommended: (b)*: (a) fixes the one name that was lost, (b) makes the next one loud; it costs a read of the `.tsv`.
- **GTS143 Checking the AOT essential lists against their rule** (finding 5).
  - Options: (a) as built: each entry must pass in the record (`bin/goi divergences --aot`; the suite's controls fail
    when their subject is missing under `--essential`); (b) also `bin/goi essential-aot --check` re-deriving the list by
    its stated rule from the two records and `$GOROOT/test` (a list that shrinks is then a failure); (c) the same for the
    suite's `essential-aot.txt`, which has no stated rule yet.
  - *Recommended: (a) now, (b) at the next re-record*: the rule's parts hold today (126 of 126 directory tests, 13 of 13
    flagged programs, 11 of 11 known ones), so (b) is a guard against a future shrink, worth building with the next record.

**Not fixed.** Finding 3 and 4 hold on main only (fixed on `mac/054-merge`); the AOT record was not recorded again after
`:gc-run` (report 011), so nothing here re-records it. Finding 6's key hashes the reader's sources (goi's REPL and builder, go/parser's forms, box.ae, REPR_GO_READER), not the host
executable (report 069 A: the interp and AOT steps run on different hosts over one corpora tree, so a host in the key
made each re-read them in turn). The AOT essential subset runs `goi.divergences --aot` on the record (069 D). The
suite's subset check is one way (069 E): a stale reference entry for a source of the subset is caught by the whole run.

## Proposed (2026-11-01, queue 074): GTS150, a judgment-only clean rerun

From the VM's queue task 074. Not decided.

The case. A change to `java-judge`'s own key (`test/java/divergences.edn`, `bin/java-check`'s judgment, the `:java-judge`
group) makes `bin/gate --clean --tag TAG --only failed,changed` rerun every Java producer: `test/gate/clean.ae`'s `select`
closes the selection over `:uses` both ways, and its upward step ("a producer of a step rerun") takes `java-read`,
`java-interp`, `java-classes`, `java-diagnostics`, `java-compiled-full` and `java-print`, then `javac-tool` and `go-build`
for them. In `test/gate/clean-arbace-reaps-3-crops-v2.edn` those six producers took 290 + 1,814 + 162 + 74 + 11,481 + 936 =
14,757 s (4.1 h) under the audit, `javac-tool` 782 s; `java-judge` itself 9 s. The upward step's reason is in the docstring:
"a producer's output is made in the fresh clone only by running it". Yet the producers' keys did not change, and their
outputs from the run they passed at are on disk.

What a clean run keeps (bin/gate's `clean_launch`, `bin/lib/gate-run.bash`'s `run_one`, `record_pass`): the clone's
`.tmp/gate` is copied whole to `.tmp/gate-clean/SHA.logs[.N]/gate/` at the end, so each run's logs hold
- `plan/NAME.inputs`, the material of each step's key, and for a consumer (decision `after`) its `uses U DIGEST` lines,
  appended by `run_one` from `out/U` just before it ran (also when it then failed; not when it was not run);
- `out/NAME`, the `GATE_OUT` of each step with `:outputs` that ran in that run, whole (for the Java levels `results.tsv`,
  `forms.sha256` and the rest of `bin/java-check --save`). A step `--only` skipped has none: `only_apply` marks it done and
  `run_one` returns before `restore_out` (and its pass is not in the clone's empty store anyway);
- `NAME.log`, `.status`, `.audit`, `.audit-status`, `.mem`, `.inputs` digests and the plan.
The clone's own store (`NAME/KEY.{edn,log,inputs,out}`, `:clean true`) is published into the shared store by
`publish_passes`, beside the everyday gate's passes (a pass already at the key is kept, not replaced), and trimmed there by
`--prune` (the last 5 passes and 30 days per step).

So what a consumer read at the base, and the digest it was keyed with, are both in the logs of the run its producer passed
at: a producer that passed clean (audit ok) at run J, whose material (its `uses` lines aside, as `changed` compares) is the
base's, has `LOGS-ROOT/<run J's :logs>/gate/out/NAME`, and the consumer's base `plan/C.inputs` has `uses U D` with D that
output's digest (`gate.plan/out-digest`, `out_sha`). Today `run J` is always the consumer's own run (a consumer is rerun
whenever its producer is), so the two are in the same directory.

- **GTS150 a consumer rerun alone on its producers' clean outputs.** Options:
  - (a) **reuse from the base run's logs, digests checked.** In `select`, the upward step takes a producer P of a selected
    consumer C only when P's output cannot be reused for each of C's `:uses` U of it; it can when P is not selected itself,
    is one step (no parts), passed clean with its audit ok at the base, its material is the base's, C's base material has a
    `uses U D` line, and `LOGS-ROOT/<P's run's :logs>/gate/out/U` has the digest D. Such a P is printed `reuse` (not `skip`)
    with its source; `bin/gate`'s `only_apply` copies the source into the clone's `.tmp/gate/out/P` (checked whole by
    `diff -r`) and marks P skipped, so that `run_one` keys C over the copied output (its `uses` lines the base's digests)
    and runs it. The downward step is unchanged: a producer rerun for its own reasons still reruns its consumers.
    *The record*: P's entry is untouched (`:run J`: passed clean at run J at the key it has here, which the selection
    checked); C's entry is this run's (`:run I`, its key over the same digests); run I's map in `:runs` gets `:reused
    [{:step P :from "SHA.logs/gate/out/P"}]`, the output each reused producer gave and where it came from, so the record
    still reads as "every step passed clean at its key", and now also "C's inputs are P's clean output of run J".
    *Trust*: the clean run's promise for a step skipped by `--only` is already "passed clean in a fresh clone at its key,
    audited, at the run its `:run` names"; (a) extends it to the bytes a consumer reads: "made in a fresh clone (run J's),
    audited there", not "made in this run's clone". The new reliance is on the logs directory as the carrier between runs:
    plain files under `.tmp/gate-clean/`, unsigned. The digest check (against the value C was keyed with at the base, read
    from the base's own logs) catches a partial copy, a deletion or an accidental edit, not a deliberate one, which could
    equally edit the record or the logs' plan files the selection already trusts. A nondeterministic producer (Java's
    interp level with timeouts, thread order) keeps the outcome of run J instead of drawing again: what a skip already does.
    *Logs gone*: GTS103 stands: a run whose logs directory or `gate/plan` is gone is refused when its steps are compared,
    which includes a producer left out of the selection. A producer whose run's logs are there but whose `out/U` is missing
    or has another digest, or whose consumer's base line is missing (the consumer did not run then, or is new), is not
    reused: it is rerun as today, the reason in its `why` line. Not a refusal: rerunning is what the clean run would do
    anyway, correct and only slower, and refusing would block a run that can proceed; the operator sees the reason in
    `only-checks.tsv`. *Time*: for the case above, 4.1 h of producers and the `javac-tool` build (when no other selected
    step needs it) become a few seconds of copying; the essential pair `java-check` / `java-check-judge` saves 43 s.
  - (b) **rerun the producers** (today). The guarantee stays "every output this run's consumers read was made in this
    run's clone"; the cost is the 4+ h above for any judgment-only change, which in GT7's reruns came with each
    `divergences.edn` class added.
  - (c) **reuse from the shared store's pass** (`STORE/P/KEY.out` at P's key, a pass marked `:clean true`). Independent of
    the logs' directories, but: `--prune` removes passes after 5 newer ones or 30 days, while the record's runs (and GTS103)
    keep their logs; a non-clean pass at the same key already in the store is kept by `publish_passes` and holds the
    everyday gate's output, so the check needs `:clean` and the key and still cannot say which run made it; the record would
    cite a store path that the next prune removes. The clone's own store is deleted with the clone when the run passes.
  - (d) **(a) behind an opt-in** (`--only java-judge --reuse-outputs`, or a token `reuse`), (b) the default. Keeps today's
    guarantee unless asked; the operator must know to ask, and `failed,changed` (the usual call) would still take 4 h.
  *Recommended: (a)*, the default for every `--only` run: it changes no step's outcome and no key, the record says what was
  reused and from where, and its fallback is today's behaviour. (d) if the user wants "made in this run's clone" to stay the
  default. (c) only if the logs were to be pruned, which GTS103 already rules out for a cited run.

## Decided (2026-11-01, the user): GTS150

From main's doc/JOURNAL.md, "2026-11-01: the user's decisions after the tag" (VM report 103's sheet 2).
- **GTS150 (a), kept:** a consumer rerun alone reuses its producers' clean outputs from the base run's logs, digests
  checked, the default for every `--only` run; built on `mac/074-clean-judge` (below).

## As built: GTS150 (a) (write-ahead)

Proposed above, not decided; built on the VM's branch `mac/074-clean-judge` (queue 074, light: nothing built or run), to be
kept or dropped with the decision. `clean.ae` and `bin/gate`'s `--only` code are in no key: nothing is rekeyed.
- `test/gate/clean.ae`'s `select`: the upward step of the closure takes a producer P of a selected consumer C only when
  `reuse-no` gives a reason (P has parts; did not pass clean with its audit ok; its material changed; C's base
  `plan/C.inputs` has no `uses U` line; `LOGS-ROOT/<P's run's :logs>/gate/out/U` is missing or its digest,
  `gate.plan/out-digest`, is not the line's). The reason is in P's line: `run P a producer of a step rerun, its output not
  reused: REASON`. A producer left out whose outputs selected consumers read is printed in MODE checks as `reuse NAME WHY
  SRC` (WHY the skip's, then `; its output reused from LOGS/gate/out/NAME, the digests of U,... the base's (GTS150 (a))`;
  SRC the directory to copy). The downward step, GTS79 (b), GTS103 and the stale test are unchanged; a reused producer is
  compared as any check left out (its run's logs gone: GTS103's refusal).
- `bin/gate`'s `only_apply`: a `reuse` line copies SRC whole into the clone's `.tmp/gate/out/NAME` (`cp -a`, then `diff
  -rq`; a failed copy stops the run, `== gate FAILED: --only's reuse of NAME's output`), appends `NAME<TAB>SRC` (relative to
  `GATE_CLEAN_LOGS_ROOT`) to `.tmp/gate/reused.tsv` and marks NAME skipped, so that `run_one` keys each consumer (decision
  `after`) over the copied output. `clean_record` prints ` :reused [{:step NAME :from SRC} ...]` when there is one;
  `merge` puts it in the run's map in `:runs`; the merged record's header says what it means.

Tested (`.tmp/fix-tests/074/gts130-test.sh`, not committed): `select` and `merge` copied from `clean.ae` and run under joker
(shims as GTS103's test, and `out-digest` as `out_sha`), `only_apply` and `clean_record`'s `:reused` line extracted from
`bin/gate`, over a fabricated table (builds `go-build`, `javac-tool`; producers `r`, `i` (uses `r/forms.sha256`); the judge
`j` (uses `r/results.tsv`, `i/results.tsv`); `x`) and a record whose run 0 passed everything. On the proposal's commit
(`2f467bfb`), a change to `j`'s material alone selects `run r`, `run i` (`a producer of a step rerun`) and the build
`javac-tool`: 15 of 16 cases fail (GTS103's refusal passes). On the change, all 16 pass: `j` alone runs, `r` and `i` are
`reuse` lines with run 0's `out/` as source, no build is needed (also `--only j`); an edited `out/i` reruns `i` (digest) and
still reuses `r`; a missing `out/r` reruns `r` and `i` (its consumer); `j`'s base line missing reruns both; `r`'s material
changed reruns `r`, `i`, `j` as before; `r` failed at the base reruns it; with `j` passed at a later run 1, the outputs come
from run 0's logs; run 0's logs gone is refused (GTS103); `only_apply` copies both outputs, marks them skipped and writes
`reused.tsv`, and stops when a source is gone at the copy; the `:reused` line reads and `merge` puts it in the new run's map,
`r` and `i` keeping `:run 0`, `j` at `:run 1`, `:status :passed`.

What only the main host's run can show: `bin/gate --full --clean --tag TAG --only failed,changed` after a change to
`test/java/divergences.edn` alone, on a record whose Java producers passed at a run with its logs kept: `only-checks.tsv`
lists the six Java producers as `reuse`, `javac-tool` is not built (unless another selected step needs it), `java-judge`
runs under the audit on the copied outputs (its audit ok: `.tmp/gate/out/` is read as before) and passes, its `uses` lines
equal to the base's, and the merged record carries `:reused` with the producers keeping their `:run`. Also that the run's
own logs (`SHA.logs.N/gate/out/`) then hold the copies (the size of the Java levels' `--save` directories, not measured
here).

## Proposals (GTS170-GTS173): the audited rule's review (070)

**Decided (2026-11-01, the user): GTS170-GTS173** (on main's doc/JOURNAL.md, "2026-11-01: the user's decisions after the
tag"; VM report 103's sheet 1): ratified as built.
- **GTS170 (b):** java-held defers loudly under the audit and its key holds `GATE_CLEAN_INNER`, as built; the untraced
  confirmation is a keyed `--full` between the clean run and the tag (or the by-hand run GTS170 names).
- **GTS171 (a):** both signals (`GATE_AUDITED=1` and TracerPid) must agree to mark a run audited, as built.
- **GTS172 (a):** `--record` with an audited judgment is refused (exit 2), as built.
- **GTS173 (b) after the merge with audit-041:** `test/java/audited-test.bash` a step of the essential gate (not built);
  the gate's two scripts run in gate-tests.

From the VM's review of main's `07194e71` (`.tmp/mac-queue/reports/070-review-main-audited.md`); built on the branch
`audit-070`, one commit per finding, none of the choices below decided. This branch rekeys Java steps (java-judge's
`:uses`, java-judge's `:outputs`, the new step java-held), so it merges after the tag.

- **GTS170 java-held under the clean run's own strace** (finding 1; review 077 found (a) and the first reading of
  (b) both leave no untraced run: the clean run's pass is published at a key the keyed `--full` shares). Options:
  (a) the first build: traced, `--timeout 100`; its traced pass is the keyed gate's too, a slowdown of one to five
  times the budget goes unseen; (b) the step defers loudly under the audit (`GATE_AUDITED`) *and* its key holds
  `GATE_CLEAN_INNER` (`:env`), so the clean pass is not the keyed gate's and the keyed `--full` after the clean run
  runs the held tests untraced at the default limit; (c) the clean run runs it twice, the second outside the audit.
  *Recommended: (b)*; built (the user's coordinator, review 077). The clean record alone then carries no untraced
  confirmation: a keyed `--full` must pass between the clean run and the tag, or the tag procedure runs
  `bin/java-check --levels interp --only "^($(paste -sd'|' held.txt)) "` by hand.
- **GTS171 which signal marks a run audited** (finding 5). Built: both must agree (`GATE_AUDITED=1` from the runner and
  TracerPid), else a message and no mark, so the judgment is stricter. Options: (a) as built; (b) `GATE_AUDITED` alone
  (a person's strace is no mark, but an audited step whose tracer was SIGKILLed mid-run still marks); (c) TracerPid alone
  (main's rule). *Recommended: (a)*: (b) trusts a variable no tracer backs, (c) marks a person's strace.
- **GTS172 what `--record` does with an audited judgment** (finding 4). Built: refused, exit 2. Options: (a) as built;
  (b) record, keeping the recorded row for a held result; (c) record the held tests as `:timeout` (main's behaviour).
  *Recommended: (a)*: the gate never records, and (b) needs `report` to know what the file held before.
- **GTS173 the two test scripts** (`test/java/audited-test.bash`, `test/gate/audited-test.bash`, and
  `test/gate/audited-test-test.bash`, review 077). On `audit-041` (GTS114 (a), decided) `bin/gate-tests` runs every
  `test/gate/*-test.bash` in the essential step gate-tests, so the gate ones are run there: they follow its
  conventions (`# needs: exe`, status 77 when already traced, file names from `git ls-files`, only declared inputs);
  `audited-test-test.bash` checks the first two by trace. `test/java/audited-test.bash` is outside `test/gate/` and is
  run by hand. Options for the Java one: (a) by hand, seconds; (b) a step of the essential gate (`:never-loads
  [arbace.j2g]`, stage 0 only); (c) a Makefile target. *Recommended: (b)*, after the merge with audit-041.

## Proposals (2026-11-01): GTS180 (review 075's findings; none decided)

**Decided (2026-11-01, the user): GTS180 (a)-(e)** (on main's doc/JOURNAL.md, "2026-11-01: the user's decisions after
the tag"; VM report 103's sheet 1, the source's picks):
- **GTS180 (a), option (a):** the audit-only bumps lowered after the next clean run (with `rt_sigprocmask` traced), each
  to its quiet CPU time times the usual margin; the `:audited` rule removed only when a clean run passes with no audited
  timeout.
- **GTS180 (b), option (c) or (a):** nethttp at CPU 20 s and wall 90 s if its programs are measured under 5 s of CPU,
  else 120 and 480.
- **GTS180 (c), option (a):** a JDK reference run that hit its timeout recorded as `:jdk :timeout` (check.ae and a
  re-record of the twelve rows).
- **GTS180 (d), option (a):** the doubled retry kept, `--save` copying `timeout-attempts.tsv` beside `results.tsv`.
- **GTS180 (e), option (b):** 137 left as a timeout.

From the VM's audit of `bin/lib/limit.bash` and its callers (`.tmp/mac-queue/reports/075-audit-limit-bash.md`), built on
branch `audit-075`. Done there without a decision (code fixes): `rt_sigprocmask` in `audit_trace` (finding 1), `time` outside
`timeout` (2), the retries' evidence and the single essential-compiled retry (3, 4), every timeout row retried (5), the
comments on 137/152 and load (6, 10), nethttp's gc level naming a timeout (7), the JDK reference run at the test's jtreg
timeout (8), `timeouts.txt` for directory and errorcheck programs (9). Their tests: `test/gate/limit-test.bash`,
`test/gate/audit-trace-test.bash`. Choices left open:

- **GTS180 (a) Revisiting `timeouts.txt`'s audit-only bumps and the `:audited` rule once finding 1 is in.**
  Options: (a) after the next clean run with `rt_sigprocmask` traced, read `NAME.cpu.tsv` for the programs bumped for the
  audit (gcgort, issue13160, issue13169, gc2, heapsampling, issue16037_run, the 13 interp tests of rerun 7, t03686) and
  lower each bump to its quiet CPU time times the usual margin, keeping `:audited` as it is for that one run; remove the
  `:audited` rule only when a clean run passes with no audited timeout. (b) Remove the bumps and the rule at once and let a clean
  run show what is left. (c) Keep both. Recommendation: (a): one run's evidence per step, the rule stays until a run shows
  it unused; (b) risks a clean run lost to the 8-minute-per-step reruns; (c) leaves tests hidden by `:audited`.
  Measured here (amd64 host, stage 0 at 7 s of allocation, `GOMAXPROCS=2`, the audit's strace line): system time 0.54 and 0.24
  s without `rt_sigprocmask`, 0.19 and 0.35 with, 0.17 plain (noisy: small effect for this program); a C thread making 100,000
  `sched_yield` calls: 3.3 s without, 0.07 s with. The effect that matters is Go programs with many idle Ms (64 CPUs); the
  main host's clean run is the measurement.
- **GTS180 (b) nethttp's limits (`limited_cpu 120 90`, wall below CPU).** (a) `limited_cpu 120 480` (wall four times the CPU,
  as `limited`), a blocked loopback program waits 8 minutes; (b) keep 90 and document it as a wall bound for loopback
  programs; (c) CPU 20, wall 90. Recommendation: (c) if the corpus's programs are measured under 5 s of CPU (read
  `cpu.tsv` of the next clean run), else (a).
- **GTS180 (c) The JDK reference's timeouts.** Record a JDK run that hit its timeout as `:jdk :timeout`, not `:jdk :fail "status
  124"`, so that the test leaves the plan visibly, not as a failed reference. (a) do it (check.ae and a re-record of the
  twelve rows); (b) leave the rows as they are, now that the limit is the test's own (a re-record needs the JDK). Recommendation:
  (a) at the next `--record-ref`.
- **GTS180 (d) The doubled Java retry (JCS47 (a)).** A test needing between 100 and 200 s of CPU passes at the second attempt
  with a line on stderr and a row in `timeout-attempts.tsv` now. (a) keep, and make `--save` copy `timeout-attempts.tsv` beside
  `results.tsv` so the judgment can list the tests that needed it; (b) mark such a pass `flaky` as JCS71 does (changes
  `check-*.edn`); (c) drop the in-run doubling and keep only the quiet retry. Recommendation: (a), then (b) if the list is not
  short.
- **GTS180 (e) 137 told from an OOM kill.** (a) adopt oi's CPU test (a 137 with user+system seconds under 0.8 of the limit is
  not a CPU kill) in `limited_cpu` when `ARBACE_CPU_LOG` is set, and print `killed` as the reason; (b) leave 137 as a timeout.
  Recommendation: (b) until an OOM kill is seen to be read as a timeout in a gate record.

What the main host must check: `test/gate/audit-trace-test.bash` and `test/gate/limit-test.bash` (seconds); a clean run's
`NAME.cpu.tsv` system times of the bumped programs against rerun 8's; the amd64 strace's line count with `rt_sigprocmask`
traced (bash-heavy steps make many such calls; here the trace of a 7 s stage 0 run grew by 0 lines, a gate step with many forks
needs a look at its FIFO's size and the reducer's rate).

## GT8, the test budget (2026-11-03; proposals GTS200-GTS209, decided below)

**The goal** (the user, 2026-11-02; before the tag `arbace-reaps-4-crops-v1` since 2026-11-03): every check of every crop
runs in bounded time on this one host, so that ten crops (Clojure, Java, Go, C, C++, OCaml, Scheme, Haskell, Rust, Python)
fit, with the heavy runs at night (the user's 6 to 9 hours) and development by day. The tiers:

| tier | budget | runs | today, four crops |
|---|---|---|---|
| essential | 15 min | every merge to main | 11m02s wall (`2a39402a`, 26 steps, concurrent) |
| nightly | 6 h | each night: a keyed `--full` | about 11.8 h serial when every step runs (below) |
| clean | 24 h | at a tag: a fresh clone, every step audited | v2's: 190,621 s over eight runs, three crops |

**Where the time goes** (`bin/gate --full` at `504ab60d`, 368m55s, 85 steps run, VM report 156's
`assets/156-step-times-504ab60d.tsv`; C's seven full steps from C9.2's window, doc/C23-SURVEY.md): Java's family (javac's
tool and checks, repr/java's tree checks, `java-check`'s levels) about 258 min, `java-compiled-full` alone 123 min and
`java-interp` 44; C's full checks about 300 min (the tree check 77, the token check 49, the annotations 49, the round trip
48, the AOT check 40, the run check 36); Go's family (repr/go's round trips and native check, goi's checks) about 75 min;
Clojure's (the suite at both levels, repr/clojure, the oracle, the per-form check) about 33 min; the builds, the
fixpoint (17 min), the programs and the gate's own tests the rest. Ten crops in 6 h leave about 35 minutes a crop; the
four take about 2.9 hours each: a factor of five, more for Java and C.

**The methods**, cheapest first:

1. **Measure** (GT8.1): each step's and part's wall, CPU and peak from the store of passes (`:secs`, `:cpu-s`,
   `:maxrss-kib`), each step's crop and tier, the sums against the budgets (VM task 170, `bin/gate --costs`). A tier over
   its budget is reported by the planner.
2. **Deduplicate** (GT8.2): files byte-identical or equal after normalization counted once (`torture-execute-mirror`'s
   1,431 duplicates, VM report 156, the note beside GT7; VM task 171 over every crop's corpora).
3. **Coverage subsets** (GT8.3): the files that reach every block of the code under check, every class, every control,
   every deferred and gap file (VM reports 160, 161 for C: torture-execute 59 of 1,532 programs, 6% of its time; C's 15
   run corpora 229 programs, the subset check 939 s to 242 s; the user, 2026-11-02: the back end's blocks, the kept classes,
   the controls and one per class, a `:subset` per corpus). Then Java's interpreted and compiled levels, the largest.
4. **Rotation** (GT8.4): the nightly tier runs the subsets and a rotating slice of the rest, so every file runs within a
   period; the store records each file's last run; a failure joins the subset.
5. **Finer keys** (GT8.5): a step keyed by what it reads (VM report 163 for C's steps), records stored per corpus and
   parts keyed per corpus (VM report 161, the user's per-corpus storage), so a record's one line reruns one part.
6. **Synthetic corpora** (GT8.6): per crop, small generated programs covering its specification construct by construct
   (C23's grammar and Annex J's behaviours, Java's JLS chapters, Go's spec), checked against the same references; a new
   crop starts with them and a subset of its upstream suite, not the whole suite.
7. **The tiers in the gate** (GT8.7): `bin/gate` (essential), `bin/gate --nightly` (subsets plus the rotation's slice,
   keyed), `bin/gate --full --clean` over the compressed corpora (every part, audited) at a tag.

**Acceptance** (proposed, GTS209): an audited clean run of the four crops over the compressed corpora within 4 × 2.4 h
(the four crops' share of 24 h) and its nightly within 4 × 35 min; the tag `arbace-reaps-4-crops-v1` stands on it.

### Proposals (GTS200-GTS209)

- **GTS200 The essential budget's measure.** (a) the essential gate's wall time on a quiet host, concurrent as it runs;
  (b) the sum of its steps' wall times. *Recommended: (a)*: the budget is the wait at a merge; the sum is reported beside
  it (`--costs`) so a step that grows is still seen.
- **GTS201 Per-crop shares.** (a) equal shares (35 min nightly, 2.4 h clean a crop), the shared steps (builds, fixpoint,
  gate tests) charged apart, about 10% of each tier; (b) shares by weight (a crop's corpora and levels). *Recommended: (a)*:
  simple to check, and a crop over its share compresses before it grows.
- **GTS202 The nightly tier's content.** (a) every step keyed as `--full` today, each corpus step over its subset plus the
  rotation's slice; (b) the subsets alone, the rotation weekly in one long run. *Recommended: (a)*: every night sees every
  step, and a regression in the rest is found within the period.
- **GTS203 The rotation's period.** (a) seven nights; (b) three; (c) fourteen. *Recommended: (a)*: a week bounds how long
  a regression outside the subsets can hide, and each night's slice is a seventh of the rest.
- **GTS204 The clean run's corpora.** (a) the compressed corpora, every part, every step audited; (b) the full corpora,
  once per milestone. *Recommended: (a)*: the full corpora are covered by the rotation's record (every file's last run and
  result within the period), which the clean run checks is complete and passing.
- **GTS205 The subset rule for every crop.** (a) the C rule (the user, 2026-11-02): every block of the code under check
  reached, every class kept with one file each, the controls, every deferred and gap file; (b) per crop. *Recommended: (a)*,
  the code under check named per step (C: ci's back end and cf2g; Java: jrt and the interpreter; Go: goi's nodes; Clojure:
  the runtime and c2j).
- **GTS206 Coverage on the Go build.** Arbace's Go executables measured with Go's own coverage (`go build -cover`,
  GOCOVERDIR) for the blocks of the code under check. (a) a cover build kept by key beside the gate's builds (VM report
  160's `bin/ci cover` for C); (b) instrumented once per GT8 round by hand. *Recommended: (a)*, run at night, its subsets
  recomputed when the code under check changes.
- **GTS207 Synthetic corpora's references.** (a) the same references as the upstream corpora (gcc, gc, the JDK) run on the
  generated programs and recorded; (b) the generator's own expected outputs. *Recommended: (a)*: one kind of truth.
- **GTS208 Java's `speed` curation inside GT8.** (a) GTS102's per-test limits (CPU, 2.5×) applied with the subsets, each
  of the 51 interpreted and 14 compiled timeouts judged one by one (a slow test kept by design with its time, a hang
  deferred and named), `speed`'s catch-all `:match` removed; (b) after GT8. *Recommended: (a)*: the user put it before the
  tag (2026-11-03), and the subsets change which tests run.
- **GTS209 Acceptance.** As above: the clean run within the four crops' share, the nightly within theirs, `--costs`'
  table in the tag's record. *Recommended: (a)*.

## Decided (2026-11-03, the user): GTS200-GTS209

All (a), as recommended: the essential budget is the gate's wall time; equal per-crop shares with the shared steps apart;
the nightly tier every step over its subset plus a rotating slice, seven nights; the clean run over the compressed corpora,
checking the rotation's record; the C subset rule for every crop; Go's coverage builds kept by key, run at night; synthetic
corpora against the same references; Java's `speed` curation inside GT8; acceptance as GTS209.

## Decided (2026-11-04, the user): fitting the clean run into one night (GTS227-GTS230)

The analysis (`.tmp/night5/clean-fit.md`, not committed; its estimates): the four crops' clean run serially about
14.5-18 h (C's four read checks whole, 223 min on the old stage 0; `gate-tests` and C's essential chain; a fresh clone's
1.35x over the store's medians, Java's levels 1.7x); under 10 h (about 9-9.5 h) only with two memory lanes and Java's
compiled level on a subset. The user's decisions, each (a):

- **GTS227 Two memory lanes in the clean run.** Lane 1 the big-memory steps one at a time (Java's levels, peaks 48-50 GiB:
  `java-interp`'s declaration, 2 GiB and not heavy, corrected), lane 2 the small-memory heavy steps beside it (C's seven
  full checks, 2-9 GiB, CPU-bound); code in `bin/gate` and `bin/lib/gate-run.bash` before the clean run's night.
- **GTS228 Java's compiled level on its coverage subset** (GTS205 (a)'s rule) in the nightly and clean tiers, from night
  4's Java compiled coverage; the rest rotates.
- **GTS229 C's read checks timed after the re-seed** (tokens, tree, annotations, round trip), proxy subsets decided then
  if they still do not fit.
- **GTS230 The rotation's record:** one keyed `--full` of the rotated parts on the re-seed's night (a whole run counts for
  every slice), so the clean run finds the rotation complete.

GTS231-GTS234, decided (a) by the user later the same day: the parked parts kept in the clean run if lane 1 fits; the
clean clone's caches empty; nothing reused from v2's record; the second night for failures only. Also decided then: the
re-seed's night runs GTS230's keyed `--full` with the lanes (`--full --concurrent`), and it may run on into the morning
(keyed: nothing is lost); the clean run the night after.

## As built: GTS227 (a), the memory lanes (write-ahead, branch `gate-lanes`, 2026-11-04)

GTS227 (a) as code, not yet run as a gate (tonight's essential gate on `next` was not touched; no gate ran). Four parts.

**The declarations made true** (`test/gate/steps.edn`'s `:mem-gib`, not in any key). Each step's and part's declaration is now
at least the largest peak recorded for it: the larger of the largest process's RSS and the process tree's sampled peak, over
the main store's passes (1,084) and the clean runs' logs (`.tmp/gate-clean/*.logs*/gate/*.mem`, eight runs), 2026-11-04.
Raised: `java-interp` 2 → 53 (52.4 GiB at the clean run of `1f0cd7b`; now `:heavy true`), `java-compiled-full` 21 → 50 (49.7),
`repr-java-nojavac` 11 → 34 (its jdk part 33.1), `jrt-convert` 28 → 34 (33.2), `diffcheck` 25 → 31 (30.9), `repr-go` 27 → 30
(30.0), `suite-aot` 23 → 27 (26.4), `goi` 5 → 14 (13.3), `goi-aot-essential` 1 → 9 (8.8), `goi-check` 2 → 8 (7.9),
`goi-check-full` 5 → 8 and `goi-aot` 2 → 8 (the whole check's 7.9), `oracle-go` 1 → 5 (4.4), `repr-java` 12 → 16 (15.4),
`java-compiled` 19 → 22, `programs` 19 → 21, `j2g-edge` 5 → 7, `repr-java-attr` 41 → 43, `repr-java-front` 29 → 31,
`repr-java-roundtrip` 29 → 30, `javac-tool` 26 → 27, `go-build`, `fixpoint`, `programs-full` 19 → 20, `suite-go` 13 → 14,
`javac-verify` 8 → 9, `java-check` and `java-fixtures` 1 → 2. Lowered (far above every peak): `java-read` and `java-print` 12 → 4
(3.5 and 3.0 GiB as whole steps), `c-aot-essential` 6 → 2 (1.8). Per part (a part's `:mem-gib` over its step's, so that a
small corpus is not taken for its step's largest): repr/java's tree checks' samples 1, baseline 2-3, javac 6-9 (their jdk
parts the step's), `repr-java-roundtrip.{baseline,samples}` 2 and 1, `repr-java-parse.tests` 3, `repr-go-native`'s parts
2-24 (its `cmd-*` parts the step's 28). Unmeasured as parts, so from the whole step or C9.2's table: Java's levels' parts,
C's seven full checks (2-9 GiB), `goi-check-full`. The planner now refuses a non-numeric `:mem-gib` and a step of 16 GiB or
more without `:heavy` (java-interp's case: outside the lanes it would run beside another heavy step).

**The check that keeps them true**: `bin/gate [--full] --mem-check` (`test/gate/lanes.ae`'s `mem-check`; reads only, keys
nothing) holds every declaration against the store's passes and the committed clean records (`test/gate/clean-*.edn`): a
peak over `:mem-gib` x 1.1 + 0.5 GiB fails, as does a step (but `:pre`) without one; a parted step's whole run (an older
table's record) is held to its parts' largest; a declaration over twice its largest peak and 2 GiB is listed, not failed.
`test/gate/lanes-test.bash` runs it on the table and the committed clean records (in the gate's `gate-tests`), so a clean
record committed with a peak over its declaration fails the next gate. Today: 1,166 peaks, none over.

**The scheduler** (`bin/gate-lane`, `bin/lib/gate-run.bash`'s `step`). With `bin/gate --full --concurrent` and the new `bin/gate
--full --clean --concurrent` (`GATE_LANES=1`), every step of the plan (the builds, the essential and the full checks; the pre
steps stay one after another) starts through `bin/gate-lane` with its declared `:mem-gib` and its index in the plan. The rule
(`lane_decide`, a function of the state alone): the waiters in the plan's order; R the declared GiB of the running steps and
of the waiters looked at so far; a waiter of G GiB is admitted when R + G fits the budget (or R is 0: a step over the budget
runs alone) and it is not big while a big one is counted; every waiter counts, admitted or not (conservative backfill: a big
step waiting is never passed by small ones that would delay it). Hence the two lanes: lane 1, the steps of 16 GiB or more
(`GATE_LANE_BIG_GIB`), one at a time; lane 2, every other step beside it while the sum fits. The budget `GATE_MEM_BUDGET_GIB`
defaults to MemTotal less `GATE_MEM_RESERVE_GIB` (4): 58 GiB on the 62.7 GiB host. Light steps are admitted too (by their
declaration, so that the sum is the host's, not the heavy steps' alone). The admission is the lock: the run holds the host's
big lock once for its whole length (`bin/heavy-lock`, its FIFO; `GATE_CONCURRENT_HELD=1` or `GATE_HEAVY_CMD=env` when the
caller holds it) and every step runs with `ARBACE_HEAVY_HELD=1`, `:inner` ones too (their declared memory is held for the
step). `.tmp/heavy`'s slot is the caller's, as before. The state is `.tmp/gate/lanes/` (`run/`, `wait/`, entries pruned by
their process's start time; `events.tsv`, each wait and admission). The order is deterministic in the sense that the decision
depends only on who waits and who runs, never on arrival or the poll's race; the actual order is recorded: the clean record
gains `:lanes {:budget-gib :big-gib}` and, per step, `:mem-gib`, `:lane` and `:start-s` (seconds after the run's start),
its wall, CPU, peaks and waits as before. In the clean run the essential chains and then the full chains run at once
(`GATE_FULL_PARALLEL=1`), still audited, every part, the pins and stage 0 first. `GATE_LANES=0` keeps GTS37 (a)'s one heavy
step at a time for the everyday `--concurrent` (refused with `--clean`); `--clean --concurrent --only` is refused (the
second night's reruns stay serial).

**The plan's view**: `bin/gate --full [--clean] --concurrent --plan` prints the plan, then each step's lane and a schedule
simulated by the same rule (`test/gate/lanes.ae`'s `view`: the pre steps and builds one after another, then each phase's
chains at once with their `:start-after`; durations the median of the main store's passes, else the newest clean record's
wall, a part of a step the record ran whole getting its share; `GATE_LANES_RECORDS` adds records, a file of estimates among
them, `GATE_LANES_PREFER=clean` takes the records first), the simulated wall, lane 1's sum and the largest declared sum.

**Tests** (`test/gate/lanes-test.bash`, 21 checks, about 20 s): the rule in both implementations on seven states; five
synthetic steps (sleeps) through `bin/gate-lane` admitted in the rule's order, never over the budget, one big at a time; a dead
entry pruned; the runner's `step` admitting through it with `ARBACE_HEAVY_HELD=1` inside, and not without `GATE_LANES`; the
declarations' check on a made-up table and on the real one; the planner's refusal; the view on a made-up plan (its schedule
by hand); `bin/gate`'s refused options. Run with the gate's tests it touches (costs, rotation, declared-env, audited,
gate-tests-test, plan-logic, claude-md, stale-comments, limit, pass-write): passed.

**The estimate** (the view with v2's clean record and a record of estimates, `GATE_LANES_PREFER=clean`: audited, cold walls;
`gate-tests` 30 min, C's essential chain about 43, C's run checks on their subsets about 20, `c-dg` 11, `goi-check-full` 15,
`java-interp` on its subset 45, `java-compiled-full` on a subset (GTS228) 100; C's four read checks whole, low 89 min if repr/c
compiled into the re-seeded stage 0 is 3x faster, high 4.5 h at C9.2's speed): **about 9.6 h** with C's reads low, **about
12.1 h** with them high (C's chain then the critical path: its 6-9 GiB read steps cannot run beside java-interp's 53 GiB
within 58), 13.9 h with Java's compiled level whole as well. Lane 1 carries about 6.9 h (8.7 h with compiled whole); the
declared sum never passes 56 GiB. The C chain first in the plan's order (the table's) would save about 35 min of the high case.
So GTS229's measurement decides the night: with C's reads under about 2 h the clean run fits 10 h.

**The clean run with the lanes** (night 6, after GTS228's subset and the re-seed; from the main checkout at the candidate):

    .tmp/heavy bin/heavy-lock env GATE_HEAVY_CMD=env bin/gate --full --clean --concurrent --tag arbace-reaps-4-crops-v1

(`.tmp/night5/clean.sh`'s `clean_run` with `--concurrent` added; without the outer `bin/heavy-lock` the gate takes the big
lock itself, once. The plan first: `bin/gate --full --clean --concurrent --plan`. A failure's second night stays
`bin/gate --full --clean --tag ... --only failed`, serial.) Risks: an under-declared step is an OOM (the declarations are the
largest seen, the unmeasured C parts C9.2's); CPU contention lengthens the limited programs' walls (their CPU-time limits
have wall caps); the audit's strace under concurrency is untried at this scale.

## Decided (2026-11-04, the user): the day and the night (GTS224-GTS226, amending GTS209)

The night shift is nominally 12 hours, 19:00 to 07:00 UTC: gating, testing, working out details and fixing the bugs the
checks find. The day is for development, design and grand concepts, with sample checks and occasional light gating.

- **GTS224 The nightly tier.** 8 hours of planned runs in the 12-hour night (6 before), 4 hours of slack for the fixes and
  `--only failed` reruns a night's failures need, so a broken run still ends by 07:00.
- **GTS225 The clean run.** Within one night (about 10 hours planned: the clean run over GT8's compressed corpora; the
  whole corpora rotate through the nights), two nights at most (`bin/gate --clean --only` resumes the record; `main`
  frozen at the candidate between them). A tag's night runs the clean run instead of the nightly. GTS209's acceptance reads
  so: the four crops' clean run within the night, the nightly within its 8 hours.
- **GTS226 The staging branch.** By day, merges go to the branch `next` after their sample checks; the night's first step
  runs the essential gate on `next` and fast-forwards `main` to it (then pushes), so `main` stays gated and the day free of
  gate runs. The essential gate's 15 minutes stays a goal, off the day's critical path. (Before: the essential gate at each
  merge into `main`, 2026-10-26.)

## As built: GT8.4, GT8.7 (write-ahead, branch `gt8-nightly`, 2026-11-03)

GTS202 (a), GTS203 (a), GTS204 (a) in the planner's way: the rotation is data in `test/gate/steps.edn`, decided by
`test/gate/plan.ae`, noted by `bin/lib/gate-run.bash`, its record in the store of passes.

**The declaration.** A parted step names how its tool takes a file list and where the lists come from:
`:rotate {:only "--only {list}" :universe RECORD :subset CORPORA :failed-re ERE}`. RECORD is the committed record of the
part's check (one `["ID" ...]` a line; the part's ids are those under `PART/`): the universe is what the check judges, read
without the corpus's tree. CORPORA's map `:id :PART` gives `:subset` (names under the corpus, as VM report 161 writes them).
`:only` is appended to `:cmd` (or put at `{only}`), its `{list}` the runner's `"$GATE_LIST"` (the planner's
`LOGS/rotation/NAME.list`): no path in a key. `:rotate` itself is not keyed: a part run whole keeps its key. Declared today on
`c-check` and `c-aot` (`bin/ci check [--aot] --only FILE`, ids `CORPUS/NAME`; `:failed-re "^FAIL ([^ ]+).*$"`, the judge's
`FAIL ID WHY` lines).

**The tiers** (GT8.7). `bin/gate` (essential) is untouched. `bin/gate --full` runs every part whole, as before.
`bin/gate --nightly [--plan]` (mode `nightly`: `--full`'s phases) expands each rotated part whose subset is smaller than
its universe into two checks: `NAME.PART.sub`, the subset plus the files that failed since, and `NAME.PART.sK`, one slice of
the rest. A part with no `:subset` (every crop but C until GT8.3; C too until VM 161's `:subset` lists are merged) is not
expanded: its key is `--full`'s, so `--nightly` = `--full` for it and the two tiers share its passes. `bin/gate --full
--clean` (and `--clean --plan`) runs the subsets alone (`--rotation subset`; `GATE_CLEAN_WHOLE=1`: whole parts), after
`bin/gate --rotation-status` on the shared store passed (`GATE_CLEAN_ROTATION=0`: not required; the record's `:rotation`
says `:complete`, `:unchecked` or `:whole`).

**Slices.** A file's slice is the first 8 hex digits of its id's SHA-256 mod 7: a function of the name alone, so a file
added to a corpus changes only its own slice's list, and a re-recorded reason changes none. Each slice is a check of its own
in the store (`STORE/NAME.PART.sK/KEY.edn`), keyed as any check plus the line `list SHA N` (its list's digest): its passes
are kept, pruned and reused like any other. The night's slice: among the non-empty slices, one whose latest run failed, else
one never run, else the one whose latest run is oldest; ties by the night index (the day of the run's start less 12 hours,
`GATE_NIGHT`), so that an empty store walks s0..s6 in seven nights and a missed night is caught up, not skipped for a week.
A slice whose key has a pass is skipped as any check (its "skip" noted: the pass holds at that key); a whole part's run
counts as a run of every slice (below).

**The record.** The runner appends each rotated check's run (pass, fail, or skip at a pass) to
`STORE/_rotation/NAME.PART.sK.runs` (epoch, date, status, key, list digest, commit, worktree); a failure's files (the log's
lines `:failed-re` names that are in its list) go to `STORE/_rotation/NAME.PART.failed`, which the planner adds to the
part's subset and removes from its slice ("a file that fails joins the subset"); a pass of the subset clears those it
ran. They stay there until they pass, not for ever: a file that should stay is added to the corpus's `:subset` by hand
(`--rotation-status` lists them). Not noted in the clean run (its store is its clone's).

**A whole part's run counts for every slice** (the coordinator's follow-up, 2026-11-03). A rotated part run whole
(`--full`, or the clean run with `GATE_CLEAN_WHOLE=1`) keeps `--full`'s key (its universe is unkeyed, `:whole-list`) and is
noted as `STORE/_rotation/NAME.PART.whole.runs`, its list the universe (its ids sorted, digested). It is a run of every
slice: for the night's choice any whole run counts (after one `--full` night every slice ran at once, and the night's index
decides; after a failed whole run every slice's latest run failed); for completeness a whole run counts for a slice when its
universe is the current one. "With its current list" is then: a slice's own run counts when its list is the slice's list
now, a whole run when its universe is the universe now (every current slice's list is in it, however the subset and the
failed files split the rest since); a whole run of another universe (a program added or removed) counts for none. Of the
two, the later run decides (in the same second, the slice's own). A whole run's failure sends its named files to the
subset; its pass clears them. The clean run notes its runs in its clone's store, and `clean_launch` appends them to the
shared store's `_rotation/` (with `GATE_CLEAN_PUBLISH`): one whole `--full` night, or a whole clean run, completes the
rotation, and the tag need not wait seven nights.

**Completeness** (`bin/gate --rotation-status [--days N]`, `gate.plan rotation-status`): for every rotated part, every
non-empty slice's latest run *with its current list* passed or skipped at a pass within 7 days, and no file failed since;
exit 1 otherwise. *At any key*, decided here: a key changes with every change to the code under check, so requiring the
current key would make the clean run a full run (GTS204 (b), rejected); within the period a regression outside the subsets
hides at most the week GTS203 (a) accepts, and the subsets, the coverage set of that code, run at the current key in the
clean run itself. The list's digest is required to match: a file added since a slice's last run has not run.

**Review 181's fixes** (the Mac's review of this branch, `.tmp/mac-queue/reports/181-review-gt8-nightly.md`; its HIGH
decided (a) by the user, 2026-11-03). These supersede the paragraphs above where they differ.
- *Which runs count* (finding 1, (a)): only runs of this commit's ancestors from clean trees, for completeness, the night's
  slice and the failed files. Each run's line ends `SEQ DIRTY` (the gate's `dirty`: `git status --porcelain
  --untracked-files=no`, as the passes'); the planner reads `LOGS/ancestors.txt` (`git rev-list HEAD`, written by
  `plan_inputs`) and `rotation-status` takes `--ancestors FILE` (`bin/gate`'s `rotation_check` writes it); a run of
  another commit or of a dirty tree is dropped (`counts?`). The failed files are an append-only event log,
  `NAME.PART.failed` lines `SEQ EPOCH ID fail|clear COMMIT DIRTY`: a file has failed when its latest event that counts is
  a failure, so a branch's failure does not enter main's subset and a branch's pass does not clear main's failure.
- *Order* (finding 2): every note takes the store's next sequence number (`STORE/_rotation/.seq`) under the store's lock
  (`.lock`, L1: no lost update), and runs are ordered by it, then the time: the run noted last is the later one, whatever
  the clock's second. rotation-test runs with `date +%s` frozen.
- *The night's choice* (findings 3, 4; `choose-slices`): a slice whose latest run failed runs again, and beside it the
  rotation's slice among the others: first one not covered with its current list (never run, its list changed since its
  run, its covering run failed or older than the period), then the one whose latest run is oldest by the sequence; ties by
  the night index. A list change (a program added, a fixed failure's file back in its slice) is covered the next night;
  a slice failing with no file named (a build failure, a control) no longer starves the other six.
- *The clean record* (finding 5): `:rotation {:status :complete|:unchecked|:none|:whole :check EVIDENCE}`, EVIDENCE
  `rotation-status --edn`'s map (`:days`, `:now`, each part's files, subset, failed files and each slice's covering run
  as `[K N STATUS DATE COMMIT COVERED]`); `:none` when no part rotates (every part ran whole); its text and data kept in
  `SHA.logs/rotation.{txt,edn}`. The clone's failed events are published with its runs (L2), both renumbered after the
  shared store's sequence under its lock. `GATE_NOW` is kept by the scrub only with a store of the caller's own (L6).
- Left: L3 (the judges print 40 `FAIL` lines: the rest join the subset over later runs), L4 (the controls' subjects in
  every `:subset`, unchecked), L5 (`:subset` names outside the universe dropped silently), L7 (`.runs` never pruned).

**Tests.** `test/gate/rotation-test.bash` (`bin/gate-tests`, needs stage 0): a made-up tree, table and store (40 ids, a
subset of 4): `--full` whole; the nightly expansion and its command; the slices as the hash rule says, the seven covering the
rest once; keys over the list (night 7 = night 0, the subset apart, an unrotated part's key = `--full`'s); `:needs` renamed;
a failure's file into the subset and out of its slice, the failed slice chosen again, the subset's pass clearing it;
`rotation-status` incomplete (never run), complete, stale after eight days, incomplete with a failed file; the oldest slice
chosen; a whole part's run: noted with the universe, its key the one without `:rotate`, completing every slice, the night's
index deciding after it, a later slice failure making it incomplete, a whole failure's file into the subset and its pass
clearing it, a whole run of another universe counting for none; the clean run's subsets; since review 181 (with
`date +%s` frozen): another commit's and a dirty tree's runs counting for nothing, an ancestor's counting, another
commit's failure and pass moving none of this commit's failed files, the evidence (`--edn`, `:none`), the failed slice
with the rotation's beside it, a changed list run the next night. 44 of 44.

**The tools' file lists** (what a part needs to be rotated). Take one today: `bin/ci check` and `check --aot` (`--only FILE`
of ids; rotated); `bin/goi check` and `bin/java-check` (`--only REGEX`: a list becomes an alternation, but their steps are not
parted by corpus and Java's levels feed `java-judge` by `:uses`, so a slice needs the judge to take a partial run: GT8.5's
per-corpus records first); `bin/ci dg` (`CI_DG_ONLY`, a file, behind `--essential` only). Take none: `bin/ci annotations`,
`bin/repr-c check --tokens`, `parse-check`, `roundtrip` (C's four read-level steps, about 220 minutes of C's 300); repr/java's
tree checks (`parse-check`, `front-check`, `attr-check`, `nojavac-check`, `roundtrip`); `bin/repr-go native-check` (packages);
`bin/clojure-tests`, `bin/oracle`, `bin/diffcheck`, `bin/repr-clojure check`. Each needs an `--only FILE` and a judge that
leaves out the rows a partial run does not run (as `CI_SUBSET` does), then a `:rotate` line.

**What remains.** VM 161's `:subset` lists merged (then C's 15 run corpora rotate: 229 of 2,260 programs a night plus a
seventh of the rest), and their amd64 re-measure; `--only` for the tools above, C's read levels first; a `:universe` format
for crops whose records are not one id a line (goi's, Java's); the controls' subjects kept in every subset (VM 160 did it by
hand for benchmarksgame: a control whose subject is not in a slice is "left", not failed); `--costs` (GT8.1) to show the
nightly tier against its budget; the clean record's `:rotation` read by `test/gate/clean.ae`'s `--only` selection (today it
names the parts' `.sub` checks, as a fresh clean record would); a first real `--nightly`, then seven, before the tag.

## As built: GT8 (the tools' lists) (write-ahead, branch `gt8-lists`, 2026-11-03)

Every corpus tool but C's (another branch's) takes a file list; the planner reads more record shapes.

**The planner** (`test/gate/plan.ae`, `bin/lib/gate-run.bash`). `:rotate` takes `:id-re` (a regex on the record's lines:
group 1 the id, group 2 when present the part named on the line, the ids then bare, as the `:subset`'s names: Java's
`ref-jdk26.edn`, the corpus on each test's line; one group: every line's id in the part, goi's records), `:always` (the
negative controls' subjects, GTS81 (a): in the subset and in every non-empty slice's list, so every run of the part judges
its controls; ids of the part's universe only) and `:failed-as` (sed's replacement, default `\1`: repr/go's `KIND CORPUS
KEY` lines give `\2/\3`). `{part}` in a part's `:uses` names its own part's producer, and a `:uses` naming a rotated
part names its checks. `:judges {:failed-re :failed-as}` on a step that judges rotated checks' saved runs (Java's
`java-judge`, whose levels' `--save` runs never fail): when it fails, each producer whose list names a failing id is noted
as failed (`judge_note`: its run a failure, its ids into the part's subset). The runner exports `GATE_USES`.
`rotation-test` 40 of 40.

**The tools.**
- repr/go: `bin/repr-go native-check CORPUS --only FILE` (ids `CORPUS/KEY`, a dump's key; the others neither checked
  nor missing; the report `:partial`, which `bin/reap record-native-check` refuses); `--record-ids` writes
  `test/repr/go/native-check-ids.edn` (one `["CORPUS/KEY"]` a line, from the helper's dumps, no check: 11,835 ids of the
  16 corpora not `:clean-only`). `:rotate` on `repr-go-native`.
- Java: `bin/java-check --list FILE` (test ids, partial); a run of whole corpora (`--corpus` alone) saves `DIR/corpus`
  and `--judge` (`java.check/report --corpora`) judges it whole within those corpora (`--record` keeps the other
  corpora's lines). The level steps are parted by corpus (the six run corpora; `langtools-diagnostics` for
  diagnostics), interp and compiled reading their own corpus's read (`java-read.{part}/forms.sha256`); `java-judge`
  judges the results files of `GATE_USES`. Cost: the compiled level's shards are per corpus (about 11 programs, not 7).
  `test/java/corpora-test.bash` (in `bin/gate-tests`), 10 of 10.
- goi: `bin/goi check [--aot] --list FILE` (a selection; its own results classified by `goi.divergences --partial`;
  each failing program `   failing: ID`). goi's check is the step `goi-check-full` (one part, `linux-amd64`), apart
  from `goi` (annotations, the checker's tests); `goi-aot` one part. Not parted by kind: the kind is not on the
  record's line, and one rotation over the 1,837 ids balances by the hash.
- Clojure: `--only FILE` for `bin/clojure-tests` (namespaces, both levels), `bin/oracle check` (case ids `FILE:LINE`;
  `bin/oracle ids`), `bin/diffcheck` (`FILE:LINE`; `--ids`), `bin/repr-clojure check --roundtrip` (`CORPUS:PATH`;
  `--ids`). Not rotated: `suite-go`, `oracle-go` and `diffcheck` are essential steps; `suite-aot` and `repr-clojure` are
  unparted and the oracle's, diffcheck's and repr/clojure's universes are generated (`ids`), not committed records.

**What remains.** The `:subset`s (GT8.3) for repr/go, Java and goi: until then their parts run whole in every tier;
committed id records (or a `:universe-cmd`) for the oracle, diffcheck and repr/clojure; a part for `suite-aot`.

## As built: GT8.3, C's run checks and Clojure's suite on the cover build (write-ahead, branch `gt8-cover2`, 2026-11-03)

GTS205 (a), GTS206 (a) for the two crops the cover build did not reach: one method, the cover build of the gate's key
(`bin/arbace-go --gate-build --cover`), a GOCOVERDIR per test under `ARBACE_COVER_DIR`, `bin/cover blocks|classes|subset`.
`bin/lib/cover.bash` is unchanged (its digest is in the cover key): C's and Clojure's packages were already in the build.

**The hooks.** `bin/ci check` (tool `ci`): the node programs on the cover build's `arbace -m arbace.c.repl run-nodes`
(CInterp's natives over `arbace/ci`, `arbace/crt`) in place of cirun or `CI_EXE`, the budget `CI_COVER_BUDGET_X` (2)
times; with `CI_COVER_READ=1` also `ci-read`: each program read, checked and built by a `nodes-list` process of its own on
the cover build (repr/c, the checker, the builder, musl's link). `bin/ci check --aot` (tool `ci-aot`): each shard built
with `-cover -coverpkg=arbace/ci,arbace/crt,arbace/shard` and the cover build's hook by an overlay; and `ci-cf2g`: each
program compiled by a `compile-list` process of its own on the cover build (cf2g with the read). `bin/clojure-tests`
(tool `clojure`): the eval level on the cover build's `arbace-tests`, a GOCOVERDIR per test namespace's process (run
`cover`); `--aot` (`clojure-aot`): the compiled suite's program built with `cover_go_flags`, its key and run
(`aot-cover`) apart (wired, not run yet). `bin/cover blocks --pkgs ERE` keeps a level's part of its crop's packages;
`bin/cover subset` indexes a classed or kept test that wrote no counters (a program refused before its run: tools/cicover's
rule, every judged program); `bin/cover classes` reads C's records (`.edn` rows) and C's controls (`:level`);
`bin/cover clojure-classes RESULTS -o OUT [--aot]` classes the suite per namespace as `bin/reap` does
(`test/cover/clojure_rows.ae`; a namespace of several classes classed by their set).

**The demonstration** (benchmarksgame, 29 programs; the suite, 83 namespaces; at `cc16ac9b`, cover build 5ebb7b5e):

| level | packages | blocks covered | subset | note |
|---|---|---|---|---|
| C run (`ci`) | ci, crt | 868 of 2,051 | 11 | the same 11 as `bin/ci cover`'s cirun and corpora.edn's `:subset` |
| C run (`ci`) | ci, crt, cinterp, c.cinterp, c.repl | 1,129 of 3,495 | 11 | the same |
| C AOT (`ci-aot`) | ci, crt | 438 of 2,033 | 8 | within the run level's 11 |
| C cf2g (`ci-cf2g`) | c.cf2g | 5,078 of 12,062 | 7 | adds fasta-2, nbody-7 |
| C read (`ci-read`) | repr.c.*, c.check, c.build, c.musl | 45,503 of 161,127 | 17 | |
| Clojure eval (`clojure`) | arbace/lang, the vendored namespaces, c2j | 71,388 of 237,876 | 63 | 75% of the time |

The back end's union is 13 of 29, every level's 21. The run check under coverage, the read compiled: 130 s (stage 0's
evaluated `nodes-list` and cirun: 1,113 s); the AOT check with cf2g compiled per program: 151 s (stage 0's shard: 935 s).
So `bin/ci cover` (cirun built with `-cover`) is superseded: the cover build gives the same subset and its read level.
Clojure's namespaces reduce little: every process loads every test namespace first (about two thirds of its time) and
each namespace's own tests reach blocks no other reaches; its eval level is 2 min of wall in the essential gate.

**Decided (the user, 2026-11-03).** (1) `bin/ci cover`, `bin/lib/ci/cover` and `tools/cicover` (cirun's `-cover` path and
its reducer) removed: the cover build is the one method, `tools/covsubset reduce` the reducer. (2) One subset a level in
`test/c/corpora.edn`: `:subset-run` (the former `:subset`, queue 161's, until the cover build's are recorded),
`:subset-read`, `:subset-aot`, `:subset-cf2g` (benchmarksgame's recorded from the demonstration above); `:rotate`'s
`:subset-key` (c-lists') takes a vector, the keys' union: `c-check` `[:subset-run :subset-read]` (the step reads and runs),
`c-aot` `[:subset-aot :subset-cf2g]`; a corpus with none of its step's keys runs whole (every c-aot part but benchmarksgame
until tonight's runs). (3) Clojure's eval suite runs whole; only `--aot` gets a coverage subset.

**The night's runs** (from the worktree, one after another; the cover build first, the checkout's key having moved with
c-lists; `ARBACE_PATH_FIRST=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 CI_JOBS=4` for bin/ci):

1. `/root/arbace/.tmp/heavy bin/cover build`: about 25 min.
2. `ARBACE_COVER_DIR=.tmp/cov-night CI_COVER_READ=1 CI_CHECK_WORK=$PWD/.tmp/ci-check-cov bin/ci check`: the 15 run corpora,
   2,268 programs at benchmarksgame's 4.5 s a program, about 2 to 3 h.
3. `ARBACE_COVER_DIR=.tmp/cov-night CI_AOT_WORK=$PWD/.tmp/ci-aot-cov bin/ci check --aot`: about 5 s a program, 2.5 to 3.5 h.
4. `/root/arbace/.tmp/heavy env ARBACE_COVER_DIR=.tmp/cov-night bin/clojure-tests --aot --no-generative -j 16`: the compiled
   suite's program with the cover flags (j2g's whole program, about 20 GiB), then its run: about 45 min.
5. `bin/cover blocks .tmp/cov-night --tool T --pkgs ERE -o .tmp/cov-night/L` for each level (ci ci|crt|cinterp and
   c.cinterp, c.repl; ci-read repr.c, c.check, c.build, c.musl; ci-aot ci|crt; ci-cf2g c.cf2g; clojure-aot the crop), `bin/cover
   classes` (C: test/c/divergences.edn, and divergences-aot.edn with divergences.edn for the AOT levels, controls
   `--control-level run`), `bin/cover clojure-classes test/arbace-go-aot-results.edn --aot`, `bin/cover subset` per corpus:
   minutes. Then the subsets written as each corpus's four keys.

## As built: GT8 (C's read lists) (write-ahead, branch `c-lists`, 2026-11-03)

C's read-level checks take a file list, so GT8.4's rotation reaches them (about 220 of C's 300 full-check minutes).

**The tools.** `--only LIST` (ids `CORPUS/NAME`, blank and `#` lines apart) on `bin/repr-c check --tokens`, `bin/repr-c
parse-check`, `bin/repr-c roundtrip` and `bin/ci annotations` (`bin/lib/repr-c/only.bash`: an id outside the corpora, or
not `CORPUS/NAME`, refused, exit 2; exported as `REPR_C_ONLY`), and on `bin/ci dg` (`CI_DG_ONLY`, which `--essential` used
alone until now). `arbace.repr.c.ppcheck/lists`, the four checks' common lists, keeps a corpus's listed files and writes
`WORK/CORPUS/only.txt`, the judges' mark of a partial run; a listed name its corpus does not hold fails the lists. Each
judge (`ppcheck/check`, `parsecheck/check`, `annot/judge`, `rtcheck/judge`) then judges what the run holds
(`arbace.repr.c.results`'s `partial-names`, `in-run`): a known entry of a file not run is not stale, and a control whose
reference the partial run does not hold is left, not "not judged" (a whole run keeps the strict rule). Every judge now
prints each failing file, and each stale entry, as `FAIL CORPUS/NAME WHY` (at most 40 a corpus, `print-failing`): the
rotation's `:failed-re`. Refused with a list: `--record` (all five), `--record-gcc`, `--resume` (a kept corpus's lists),
`--mutants-only` (parse-check; a list draws no mutants), `--essential` (dg); `--judge --record` (annotations) and
`--resume --record` (roundtrip) after a partial run. Tests: `test/c/judge_test.ae`'s `read-lists-only`,
`read-partial-judges`, `read-only-refusals` (74 assertions with the five control tests). Shown by hand: the four checks on
`benchmarksgame/{fannkuchredux,fasta-8,fasta}.c` (15 to 30 s each, every control judged and differing), the token check on
`fannkuchredux.c` alone (its three controls left), `bin/ci dg --only` on three files of two groups (its control judged).

**The planner.** `:rotate`'s `:id-as` (with `:id-re`: the id is the match replaced, `$1/$2`, ids then under `PART/` as
without `:id-re`): the results files' `"CORPUS FILE"` rows as `CORPUS/FILE`. `:subset-key` (default `:subset`): the corpus
map's key that holds the subset, since the run corpora's `:subset` (ci's back end, VM 161) is another check's. rotation-test
56 of 56 (the case: a results file, a subset under its own key, a name with a slash; C's one pattern, a name with spaces).

**The steps.** `:rotate` on `c-tokens`, `c-parse`, `c-annotations`, `c-roundtrip` (universe the check's results file,
subset `:subset-tokens`, `:subset-parse`, `:subset-annot`, `:subset-roundtrip`, `:always` the controls' two files,
`benchmarksgame/fannkuchredux.c` and `fasta-8.c`, `:failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"`, below). `c-dg` stays whole: one step over
seven groups, its control crossing two of them (a part per group would leave it in every part).

**The subsets** (GTS205's rule needs the code under check's coverage: repr/c's lexer, preprocessor, parser, converter,
printer and arbace.c.check). `bin/ci cover`'s method extends in its reducer (`tools/cicover` takes any `KEY N COUNT`
profile) but not in its measure: ci's back end is a Go program (cirun) built with `-cover`, while repr/c is Arbace code,
evaluated on stage 0 or compiled into the executable. Proposed: GTS206 (a)'s cover build of the gate's executable
(`go build -cover -coverpkg` the `aot_arbace_repr_c_*` and `aot_arbace_c_check*` packages, kept by key), the checks run on
it compiled (not `ARBACE_PATH_FIRST`), one file a process or `runtime/coverage`'s counters cleared and written around each
file (`REPR_C_THREADS=1`), then `tools/cicover` with KEEP the controls' files and one file per known class. Until then a
proxy, computed for one corpus: the tree check's `:subset-parse` of benchmarksgame, the cases and token kinds of cc's
tree dumps (271 over the 52 files; `REPR_C_PARSE_KEEP=1`), reduced by `tools/cicover`: 9 files, 22% of the nodes (with
parent-child pairs, 1,287 features, 30 files: too fine). It makes `c-parse.benchmarksgame` rotate in `--nightly`.

**Decided** (the user, 2026-11-03). The proxy subset stays, labelled, until the cover build reaches repr/c. A file name may
hold spaces (`cxgo/main with args.c`): every C judge (the run checks', cf2g's, dg's and the read checks', their controls
too) prints `FAIL ID`, a tab, `WHY`, and every C step's `:failed-re` is `^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$` (the id up
to the tab: the `.rot` file is tab-separated, so no literal tab in the pattern); the runner notes the failed ids one a line
(`while read`, not word splitting); rotation-test 56 of 56 (one pattern over C's steps; the spaced name noted whole). `c-dg`
stays one step, unrotated.

**Review 188's fixes** (the Mac's review of `c-lists`, 9adfafe4). The blocker, `test/gate/audited-test-test.bash` taking the
planner's read of `test/repr/c/parse-check-results.edn` (the rotated `c-parse.benchmarksgame`'s universe) for a bulk read:
the test now allows every `:universe` the steps table names (read from it), not a path pattern: the planner reads a
rotated part's universe by design, and a new crop's universe is then allowed without editing the test. The lows: L1 the
comments; L2 `bin/ci check`, `check --aot` and `bin/ci record-ref` list their corpora with `REPR_C_ONLY` empty; L3 a whole
`--resume` (roundtrip, annotations) lists a corpus a partial run left again; L4 `bin/ci annotations --judge --only`
refused; L5 the `:gcc-digest` control not left for a reference outside a partial run (its reference is the recorded
digest); L6 the planner warns when `:always` names a file of the part its universe lost; L7 every stale entry printed
after the 40 failures; L8 the refusals' wording; L9 `c-check`'s and `c-aot`'s `:rotate` `:always` their control's two
files (`benchmarksgame/fannkuchredux.c`, `fasta.c`).

## GT9: the crops' gate (2026-11-04, branch `gate-crops`; GTS210-GTS223 decided)

Decided (2026-11-04, the user): GTS210-GTS223, each its option (a), all implemented after `arbace-reaps-4-crops-v1`'s tag
(GT9 gates the crops beyond the four; v1's clean run is GT8's).

**The question** (the coordinator, 2026-11-04): seven crops have checks but no gate step: C++ with LLVM IR as its "+1"
(LLS17), OCaml, Scheme, Haskell, Rust and Python. Only Clojure, Java, Go and C are in `bin/gate`. For each crop, this
section covers four things. First, the checks of each REAP level and what they cost. Second, what goes in each of
GT8's tiers. Third, what each check needs before it can be gated. Fourth, the gaps. The section then gives the proposed
steps, the decisions and the budget over the 10+1 crops. Nothing here was run but `bin/gate --costs` and
`bin/gate --full --costs` (seconds). Every number below either names where it was measured or is marked *est.*
(an estimate, to be replaced by the first `--nightly` that runs the crop's steps, GTS222).

**Where things stand.**
- Three crops already have their steps written ahead, on held branches. Each branch was cut from `a25d12d1`
  (2026-11-03 06:51), before GT8's planner was merged (`gt8-nightly`, `gt8-lists`, `gt8-cover2`, `c-lists`):
  - C++: `cpp-cx10`, CX10, CP180-CP184.
  - Scheme: `scheme-sm9`, SM9, SC230-SC235.
  - OCaml: `ocaml-o8`, O8, OC161-OC166.
- The user decided on 2026-11-03 (doc/JOURNAL.md): C++ and Scheme embed at the first re-seed after the tag (CP180,
  SC230), and CP181-CP184 and SC231-SC235 go as recommended. The three rows stay on their branches until the tag
  `arbace-reaps-4-crops-v1`. GT9 is therefore the plan for after the tag.
- OC161-OC166 are not decided.
- Two crops have read and print on main and their eval on held branches:
  - Haskell: hsi on `haskell-he1` ⊂ `he4` ⊂ `he4b` ⊂ `haskell-full` ⊂ `haskell-he4d`.
  - Rust: rsi on `rust-re1` ⊂ `re3` ⊂ `re4`.
- Python has read, print and a part of eval on main. AOT, the Lib/test runner and the native reader are on the Mac VM's
  branches (`/root/arbace-mac.git`, `mac/198-python-py8`, `mac/199-python-py9`, `mac/200-python-py6*`).
- Native readers were made today, all held. Each has a native-check verb:
  - `ocaml-native`: Menhir ported.
  - `haskell-native`: a Happy-style generator.
  - `rust-native`: rustc_parse ported.
  - `cpp-native`: CX11.
  - `llvm-read`: repr/llvm's whole grammar, with llvm-as as a third judge.
- No crop's namespaces are embedded (`arbace/j2g/embed.ae`'s exclusions). Every check below runs evaluated from the
  checkout on stage 0, and its Go runtime is printed by repr/go and built by TamaGo's go as a light driver. Two
  exceptions: pyi's runtime is interpreted by goi, and C++'s and Rust's eval run on ci.

**What the gate's own measure says** (`bin/gate --costs`, store at `5e4d011c`):
- The essential tier is already over its budget: 31m56s of wall against 15m (213%). Its critical path is
  `gate-tests` 24m, `diffcheck` 20m, `c-check-essential` 20m, `suite-aot-essential` 12m, `java-compiled` 12m and
  `programs` 9m (medians).
- The nightly tier's serial sum is 4h44m measured, a lower bound: 147 parts are unmeasured, among them C's 113. GT8's
  figure for a full night where every step runs is about 11.8 h.
- The crops' essential steps proposed here are light chains, concurrent with those above. They add CPU, not wall
  (below). Bringing the tier back under 15 minutes is GT8's work, not GT9's.

### GT9.1 The shares

GTS201 (a) sets equal shares, with the shared steps charged apart (about 10% of each tier). LLS17 (decided 2026-11-03)
gives LLVM IR half a share, carved from C++'s and Rust's. The `:budgets` keep `:crops 10`.

| tier | budget | the shared 10% | a crop (strict) | GT8's rounding | C++, Rust (strict) | LLVM IR (strict) |
|---|---|---|---|---|---|---|
| essential | 15 min wall | | ≤ 2 min of its own chain's wall, warm (GTS215) | | the same | ≤ 1 min |
| nightly | 6 h serial | 36 min | 32.4 min | about 35 min | 24.3 min | 16.2 min |
| clean | 24 h | 2.4 h | 2.16 h (130 min) | about 2.4 h | 1.62 h (97 min) | 1.08 h (65 min) |

GT9 plans each crop to the strict column, which leaves GT8's rounding as margin.

The nightly figure is the worst case, where every step runs. The nightly tier is keyed (GTS202 (a)), so a night that
changes no input of a crop costs that crop nothing.

### GT9.2 The crops, level by level

#### C++ (`bin/repr-cpp`, `bin/cppi`; doc/cpp/CPP-SURVEY.md; branches `cpp-cx8`, `cpp-cx9`, `cpp-cx10`, `cpp-native`)

**Hosts and pins.**
- Compilers: g++ 15.2.0 and clang++ 23.1.4 (Alpine's clang23; the APKBUILD is pinned to aports `8a39512a`).
- The gcc 15.2.0 tarball, at `.tmp/c1/gcc/`. The hotspot corpus reads `/root/jdk26u`.
- `bin/repr-cpp host check` (99 KB of header digests, `test/cpp/host/`) and `pins check`.
- On `cpp-cx10`: the host `:cxx` (`gate_cxx_id`) and `bin/gate --pins` running both of those checks.

| level | check | corpus (files) | record | cost | where |
|---|---|---|---|---|---|
| read | `repr-cpp pp-check` (tokens against g++ -E and clang) | cpp-lexical 19, gxx-dg every 10th 1,807, libstdcxx-headers every 8th 108 | `pp-check-results.edn` (cx10: 1,903 pass, 30 known), `pp-check-known.edn` | 2 + 52 + 62 s warm; 15 + 507 + 407 s cold | CX10, CX2.3 |
| read | `repr-cpp dg` (DejaGnu error tests against g++'s errors, through clang) | dg-error 4,597, preprocess 71, modules 1,181 | `check-dg-linux-amd64.edn` (3,359 of 4,566 pass, the rest in 9 classes) | dg-error about 6 min, preprocess under 30 s, modules about 3 min (*est.*, CX9.4) | cpp-cx9 |
| read | `repr-cpp native-check LIST WORK` (CX11: clang's AST without the oracle) | samples 9, gxx-a 62, gxx-b 163 | `native-known.edn` | 977 files in 101 s | cpp-native |
| eval | `cppi lower-check` (lowered C on gcc, against the original's run) | samples+runtime 16, libstdcxx every 15th 234 | `lower-results.edn` (map), `controls.edn` | samples 36-40 s; the 15th about 16 min at 4 jobs; `runtime-build` 4-5 min when stale | CX7 |
| eval | `cppi check` (on ci, against g++ -O0) | samples, runtime, libstdcxx 3,504, gxx-dg-run about 1,680 | `check-linux-amd64.edn` (14 rows: 10 pass, 4 classed) | 15-60 s a program (ci's build 59 s a libstdcxx program); libstdcxx whole about 23 h at 3 threads | cpp-cx8 |
| AOT | `cppi check --aot` (cf2g) | the same | `check-aot-linux-amd64.edn` (14 rows) | 30-60 s more a program | cpp-cx8 |
| print | `repr-cpp roundtrip-corpus KEY` (forms, `:full` bytes, g++ and clang objects) | gxx-dg every 10th, old-deja every 10th, c-c++-common every 10th, libstdcxx-testsuite every 40th, samples | `roundtrip-results/` (2 lists recorded, 2 pending) | 8 min; 33 s; a few minutes each (*est.*); 35 s | CP124, CX10 |
| (tests) | `cppi selftest` | 25 shell tests | | unmeasured | |

**Tiers.**
- Essential: cx10's chain, measured at 9 s + 21 s + 35 s + 27 s, about 1.5 min warm (6 min when the lowered runtime is
  stale). Proposed additions: `native-check samples` (*est.* 10 s), and at CX8's merge three programs on ci and one
  compiled (*est.* 1 to 1.5 min warm). To stay near 2 minutes, the lowered runtime moves out of the check's wall into
  a keyed build step, `cpp-runtime` (GTS215).
- Nightly, *est.* 24 min against 24.3:
  - selftest: 2 min
  - tokens, the samplings whole (warm): 2 min
  - dg-error: subset and a seventh, 3 min
  - preprocess and modules: 3.5 min
  - round trip: subset and a seventh, 4 min
  - lowering: subset and a seventh, 4 min
  - ci check: subset and a seventh, 4 min
  - AOT subset: 1 min
  - native-check: 0.5 min
- Clean, *est.* 55 min against 97, the rotated parts at their subsets (GTS204 (a)):
  - the subsets of dg, the round trip, the lowering, ci and AOT, with selftest, native-check, preprocess and modules:
    about 30 min
  - the token oracle cold: 15.5 min (2 with GTS217 (a))
  - the lowered runtime: 4.5 min
  - ci's builds cold: *est.* 5 min

**Needs first.**
- A rebase onto GT8's planner (GTS213).
- CP181 (a), as decided: `--only` and one-row-a-line records for `roundtrip-corpus`, `lower-corpus`, `dg` and
  `cppi check`.
- Subsets (`:subset-tokens`, `-dg`, `-roundtrip`, `-lower`, `-run`, `-aot`) by GTS205 (a)'s rule. The lowering is
  evaluated Arbace code, so its coverage waits for CP180's embedding; ci's blocks are already covered by the cover build
  (GTS214).
- A negative control for the round trip, dg (CP214) and native-check (GTS218).
- CX8's and CX9's merge.

**Gaps.**
- Eval and AOT have only 14 recorded programs, and no subset or essential list.
- dg has no control and no subset.
- The round trip's two pending lists (c-c++-common, libstdcxx 40th), the samples and HotSpot are unrecorded.
- selftest is unmeasured.

#### LLVM IR, the +1 (`bin/repr-llvm`; doc/llvm/LLVM-CROP-SURVEY.md, LL1-LL9 after the tag; branch `llvm-read`)

**Hosts.** The llvm23 tools at `/usr/lib/llvm23/bin` (`llvm-as`, `opt`, `lli`, `FileCheck`). They are not hashed by
any host identity and not pinned beyond the clang apk; `REPR_LLVM_AS` names `llvm-as`. The llvm-project 23.1.4
tarball is not on disk.

| level | check | corpus | record | cost | where |
|---|---|---|---|---|---|
| read, print | `repr-llvm roundtrip LIST WORK`: forms, print, forms again, `clang -c` objects equal; on `llvm-read`, also llvm-as's bitcode and the objects for the module's own triple | C++'s IR: the lowered runtime's 198 units (38 MB, `test/cpp/runtime/ir.sha256`), the libstdcxx 15th; the probes: 450 torture modules at -O2 | none (no `test/llvm/`) | 450 modules in 44 s at 4 threads; 449 of 450 | the survey's P5 |
| eval, AOT | none (llvmi is LL4-LL6) | | | | |

**Tiers** (LLS17's half share).
- Interim, until LL1:
  - Essential, *est.* 20 s: the round trip of a dozen of the runtime's units.
  - Nightly, *est.* 2 min: the 198 units and the libstdcxx 15th's IR.
  - Clean: the same, with the torture probes.
- Later, the survey's §11.2: essential 30 s (synthetic modules and three llvmi programs); nightly 16 min (`llvm/test`'s
  coverage subset and a seventh: the whole is about 40,000 modules, *est.* 67 min); clean 65 min.

**Needs first.**
- A `:llvm` host (the tools' versions and digests).
- `test/llvm/corpora.edn` (LL1).
- A record of one row a line, `--only`, and a control.

**Gaps.** Eval and AOT. Records of any kind.

#### OCaml (`bin/repr-ocaml`, `bin/oi`; doc/ocaml/OCAML-SURVEY.md; branches `ocaml-o8`, `ocaml-native`)

**Hosts and corpora.**
- `ocamlc` and `ocamlopt` 5.5.0 (Alpine's `ocaml5`, `ocaml5-compiler-libs`), pinned by `tools/ocdump/OCAML_VERSION`.
- The `:ocaml` host is on o8 only.
- Corpora: 16, 3,162 files, fetched per checkout into `.tmp/repr-ocaml`. OC164 proposes sharing them (GTS212).

| level | check | corpus | record | cost | where |
|---|---|---|---|---|---|
| read, print | `repr-ocaml roundtrip --cmi --corpus P` | 7 parts, 3,162 files | `read-results.edn` (3,082 pass, 80 by design), `print-results.edn` (3,080 pass, 2 deferred), `roundtrip-known`, `full-known`, `floors.tsv` | 12.4 min whole (the `.cmi` level 1-4 min a corpus) | o8 |
| read | `repr-ocaml dumps`, `samples` (typed and Lambda dumps) | | `dumps-known.edn` | 3.3 min | o8 |
| read | `repr-ocaml native-check [--list FILE]`, `menhir --check` | samples, stdlib 150, compiler sources 248 | none | menhir 2.5 s; stdlib 48 s, compiler sources 118 s; the testsuite (1,862), whiml and opam not run | ocaml-native |
| eval | `oi check`, `oi suite check`, `suite rollup` | run corpus 556 rows, suite 108 | `check-oi.edn` (273 pass, the rest classed), `check-suite-oi.edn` | 6m37s-7 min at 3 jobs; 2m53s; 23 s | o8 |
| AOT (light: o2j's Java forms interpreted) | `oi check --aot`, `oi suite check --aot` | the same | `check-aot.edn` (251 pass, 21 slow, 37 classed), `check-suite-aot.edn` | 75 min whole at 2 processes; 30 min; subsets 79 s (28 programs) and 226 s (14) | o8 |
| (tests) | `oi judges-test`, with `suite expect` | | `ref-expect.edn` | 9.5 min (expect about 3 of it) | o8 |

**Tiers.**
- Essential: o8's two chains, measured. `oi-essential` takes 8 + 2 + 69 s, then `oi-divergences` 2 s; beside it,
  `ocaml-read-essential` takes 65 s; about 82 s of wall. Proposed addition: `menhir --check` and
  `native-check samples` (*est.* 10 s, OC171).
- Nightly. o8's own estimate is about 55 min against 35. Proposed, *est.* 35 min against 32.4 (over by 3, the judges'
  tests the margin):
  - round trip: the `.cmi` level on stdlib and samples only, whole in the clean run; 7 min
  - dumps: 3.3 min
  - `oi check` rotated (OC166) and suite whole: 5.5 min
  - `oi-aot` subset and a seventh at 4 processes, *est.* about half of the 2-process time (GTS216): 6 min
  - `oi-suite-aot` the same: 4 min
  - native-check (stdlib and compiler sources): 3 min
  - judges-test without `suite expect`, which moves to the clean run's `:clean-only` part: 6.5 min when its inputs
    change
- Clean, *est.* 55 min against 130: o8's 40 min with the subsets, plus the `.cmi` rest and `suite expect` as
  `:clean-only` parts (*est.* 8), plus the fetch and ocdump's build (*est.* 5). Whole, about 140 min.

**Needs first.**
- A rebase. OC161's `:prefix` is superseded by main's `:id-re`: the default already allows the leading space, and one
  group puts every id in the part.
- Coverage subsets (OC162). oi's driver is a Go program, so `go build -cover` reaches it today (GTS214). o2j and
  repr/ocaml are evaluated.
- OCaml's pins in `bin/gate --pins` (OC164).
- A read and print control (GATE-SURVEY.md's line 2812 marks them missing).

**Gaps.**
- The compiled AOT level, O9, is not built. The AOT cell is the light level.
- The native reader has no record, no step and no control.
- `pins-attested.tsv` may be stale.

#### Scheme (`bin/repr-scheme`, `bin/si`; doc/scheme/SCHEME-SURVEY.md; branch `scheme-sm9`)

**Hosts and corpora.**
- Chez 10.3.0 (Alpine's `chez-scheme-10.3.0-r2`) and Chibi 0.12.0 (`chibi-scheme-0.12-r0`). The hosts `:chez` and
  `:chibi` are on sm9.
- The corpora live in `.tmp/scheme/corpora` (13 MB), each file pinned by SHA-256 in `test/scheme/corpora.edn`.
- whimsical is read in place from `/root/go-whim` at `80c49bf5`, checked by its tree's hash. `bin/gate --pins` does
  not check it.

| level | check | corpus | record | cost | where |
|---|---|---|---|---|---|
| read | `repr-scheme check --corpus C` (against live Chez) | 1,364 files and probes, 7 Unicode scans | `check-read-results.edn` (1,371 rows, all pass) | 108 s whole | SM9 |
| eval | `si check`, `test`, `fixpoint`, `check-suite`, `vendor verify`, `boot --check` | 48 R6RS programs, the expander's checks | `check-linux-amd64.edn` | 108 + 54 + 50 + 105 + 1 + 43 s | SM9 |
| eval | `si r7rs`, `r7rs --chibi-test`, `chibi-tests`, `srfi`, `corpora` | Chibi's suite 1,225 tests, SRFIs 11 programs | `check-r7rs-*`, `check-srfi-*`, `check-chibi-tests-*` | about 49 s | SM9 |
| eval | `si ecraven`, `si mats` | 58 benchmarks; Chez's mats, 37 files | `check-ecraven-*`, `check-mats-*` | about 33 min and 6m36s whole | SM9 |
| AOT | `si check --aot`, `si srfi --aot` | 45 programs | `check-aot-linux-amd64.edn` | 164 + 88 s | SM9 |
| print | `repr-scheme roundtrip --corpus C` | 1,364 | `roundtrip-results.edn` | 97 s (whimsical 70 s) | SM9 |

**Tiers.**
- Essential: measured. 66 s + 35 s in one chain and 41 s in the other, about 1.7 min of wall.
- Nightly: SM9's estimate is 23 min against 32.4, ecraven and mats rotated.
- Clean: *est.* 30 min against 130. Whole, about 55 min (*est.*: SM9's whole runs were planned, not made).

**Needs first.**
- A rebase. SC233's `record-ids` extension is superseded by `:id-re "^\\{:id \"([^\"]+)\""`.
- SC234: Chez's boot files and Chibi's version in `--pins`, with whimsical's tree.
- SC235: one file a class in the mats subset.
- Coverage subsets by GTS205 at GT8's coverage round (SC231 (b)).

**Gaps.** No control for read, print, ecraven or mats. The subsets were chosen by time, not by coverage.

#### Haskell (`bin/repr-haskell`; hsi on `haskell-he4d`; doc/haskell/HASKELL-NOTES.md, HASKELL-EVAL-SURVEY.md; branch `haskell-native`)

**Hosts and corpora.**
- GHC 9.14.1 (Alpine's `ghc-9.14.1-r2`), pinned by `tools/hsdump/GHC_VERSION`. The helper `.tmp/hsdump/hsdump` is
  79 MB; its build time is unrecorded.
- The corpus is the source tarball (34 MB, its SHA-256 in `corpus-ghc-9.14.1.edn`).
- On he4d, the testsuite tarball (8.1 MB) and nofib at `d4750745`.
- No host identity; no pins check in `--pins`.

| level | check | corpus | record | cost | where |
|---|---|---|---|---|---|
| read, print | `repr-haskell roundtrip` (trees and lines), `--layout-only`, `--iface`, `--text` | 1,345 modules | known files only (`{}` but `--text`'s 14 entries); no results file | 65 s, 19-25 s, 254 s, 141 s (616 s through the heavy slot) | HASKELL-NOTES, HR26-HR28 |
| (tests) | `repr-haskell test` | 9 steps | | 15-37 s | R1, R5 |
| read | `repr-haskell native-check [LIST]`, `tables --check` | `native-check.txt` 54 modules | none | 21 s with the helper (7.6 s native); 3.7 s | haskell-native |
| eval | `hsi check [--only @FILE]` | samples 18, synthetic 37, testsuite-core 701 | `check-hsi.edn` (650 of 756 pass, 94 classes), `hsi-controls.txt` (4 pairs) | 2m19s at 8 jobs; 4m35-55s at 3; essential (123) 10 s warm; peaks 7.3 and 9.7 GB on two programs | haskell-he4d |
| AOT | none (HE8) | | | | |

**Tiers.**
- Essential, *est.* 1.2 min: `test`, native-check and `tables --check` (measured separately: 37 + 21 + 4 s), plus hsi's
  essential list after he4d's merge (10 s warm, the two big-memory programs left out).
- Nightly, *est.* 21 min against 32.4. The four round-trip levels whole take 10 min; nothing needs rotating. The rest:
  native-check over the corpus (*est.* 3-7 min, from 0.1-0.3 s a module), hsi whole (5 min).
- Clean, *est.* 50 min against 130. The same, plus cold costs: hsdump's build (*est.* 10 min), the STG dumps
  (about 4 min for the boot libraries, measured; 10-15 min for all 41 packages, *est.*) and the fetches.

**Needs first.**
- A `:ghc` host: `ghc --version`, the libdir and the ghc library's unit id, already in `.tmp/hsdump/key`.
- The tarballs' pins in `--pins`.
- Results files written by the whole runs, so that `bin/reap` can judge a row (GTS219).
- A read and print control.
- he4d's merge.
- `--only FILE`: today there is `--only REGEX` on the tree and text levels, and none on `--iface` (GTS223).

**Gaps.** AOT. The REAP row. The two whole-corpus native checks. A coverage subset for hsi: go/arbace/hs is a Go
program, so the cover method reaches it.

#### Rust (`bin/repr-rust`; rsi on `rust-re4`; doc/rust/RUST-NOTES.md, RUST-EVAL-SURVEY.md; branch `rust-native`)

**Hosts and corpora.**
- rustc 1.99.1 (Alpine's), pinned by `tools/rsdump/RUSTC_VERSION`. rustc-dev and rust-src are fetched apks, pinned by
  `tools/rsdump/apks.sha256`.
- The UI tarball, pinned in its corpus file. The 402 crates, pinned by `crates-2026-10-18.sha256`.
- rsi also needs clang 23.1.4 and gcc.
- No host identity; no pins in `--pins`.

| level | check | corpus | record | cost | where |
|---|---|---|---|---|---|
| read, print | `repr-rust roundtrip [--text] [--pretty] CORPUS` | std 1,074, library 1,902, compiler 2,167, crates 8,254, UI about 19,948 | known files a corpus and level (13,396 of 13,397; UI 19,939 of 19,942) | all levels of the four syntax corpora 52 min at 32 jobs; std 3 levels 3 min; UI 70 + 25 + 95 s | RR1, RR4, RR5 |
| read | `roundtrip --iface` (rustdoc's JSON) | 512 crates | 511 of 512 | crate set 74 s beyond the tree level; the rest in the 52 min | RR4 |
| (tests) | `repr-rust test` | 10 cases | | 58 s | 2026-11-03 |
| read | `repr-rust native-check [FILE...]` | `native-check.txt` 68 files | none | 45 s (53 s `--full`) | rust-native |
| eval (the round trip's behaviour) | `roundtrip --run`, `--std`, `--code` | UI's 3,718 run-pass programs; std, library, compiler | known files a level | `--run` 127 s; `--std` 48 + 67 s; `--code` std 140 s, library 144 s, compiler 374 s, UI 100 s | RR5, RR6 |
| eval (Arbace runs) | `rsi check` (rustc's IR lowered, on ci) | 5 samples; UI every 40th 93 | `check-linux-amd64.edn` (5 rows), `controls.edn` (1) | ci build about 13 s a program warm; std's read for ci 100 min wall, 340 CPU-min, 7 GiB; whole UI about 5.5 h at 3 threads | rust-re4 |
| AOT | `rsi check --aot` | `panics.rs` | | 1,088 s for one program | rust-re4 |

**Tiers.**
- Essential, *est.* 1.5 min:
  - `test`, trimmed to its sample cases per RUST-EVAL-SURVEY §10.2: *est.* 30 s
  - native-check over the 8 samples: *est.* 10 s
  - after re4's merge, three programs from recorded IR on ci: *est.* 45 s
- Nightly, *est.* 24 min against 24.3:
  - std, all three levels: 3 min
  - UI, tree and text: 3 min
  - library, compiler and crates rotated (the subset and a seventh of their 23 min): 5 min
  - `--iface` for std: 1 min
  - `--run`, `--std`, `--code std`: 6.5 min
  - native-check: 1 min
  - rsi's subset and a seventh: 4.5 min
- Clean, *est.* 170 min against 97 until the lowering is compiled:
  - the subsets and the rotation's record: about 40 min (round trips 10, `--iface`'s `:clean-only` crates 6, the
    behaviour levels with `--code` on library and compiler 18, native-check and rsi 6)
  - AOT on one program, `:clean-only`: 18 min
  - rsdump's build: *est.* 10 min
  - std's read for ci, cold: 100 min (Arbace's own product, so GTS217 (a) builds it fresh)

  CP180 and LLS16's embedding of repr/llvm and the lowering is the remedy: *est.* 75 min after, assuming the compiled
  lowering is 5 to 10 times the evaluated one (unmeasured). AOT stays in the clean run alone until RES34's per-unit
  translation.

**Needs first.**
- A `:rustc` host: rustc's `--version -v` and `librustc_driver`'s digest.
- The pins in `--pins`.
- `--only FILE` and a judge for partial runs. Today the known files are whole-corpus: an absent listed entry fails
  (GTS223).
- Results files (GTS219).
- re4's merge, then the whole UI record on ci (5.5 h, one night under the heavy lock).
- GTS217 for std's IR.

**Gaps.**
- AOT, which costs 18 min a program.
- The REAP row.
- Read and print have no control (only `test` has a built-in negative).
- The native reader's corpus-wide check.

#### Python (`bin/repr-python`, `bin/pyi`; doc/python/; the Mac VM's branches)

**Hosts and corpora.**
- python3 3.14.10 (Alpine's `python3-3.14.10-r1`), pinned by `tools/pydump/PYTHON_VERSION` with the apk's checksum.
- The tarball (24 MB), 20 site-packages apks and pyperformance 1.14.0, in `.tmp/repr-python`.
- `bin/repr-python pins --check` exists. No host identity.
- **Every cost below was measured on the Mac VM (aarch64, 8 CPUs, loaded). None was measured on this host.**

| level | check | corpus | record | cost (VM) | where |
|---|---|---|---|---|---|
| read | `repr-python roundtrip [CORPUS...]` (forms, ast.dump, code) | samples 6, stdlib 720, site-packages 921, lib-test 1,153 | `roundtrip-known.edn`, `roundtrip-costs.edn` | about 4.5 min at 2 jobs | main |
| read | `pyi scope-check`, `compile-check [--full]` | 2,980 files | `scope-known`, `compile-known` (empty) | unmeasured | main |
| read | `repr-python lex-check`, `parse-check [--full]` (PY9: pegen) | the same, plus 3,846 mutants | `lex-check-known`, `parse-check-known` | 6.5 min; 11.5-13 min | mac/199-python-py9 |
| eval | `pyi gen --check`, `record-ref --check`, `runtime check` | synthetic 145, samples, pyi's 14-45 programs | `ref-cpython314.edn` | 7.7 s (record-ref); runtime check unmeasured (pyi on goi) | main |
| eval | `pyi lib-test [--aot] [MODULE...]` | language-core 11 modules, stdlib-tests 72, asyncio 35 | `lib-test-known.edn` (py6a, py6core: 10,677 methods, 7,334 equal, 0 failing) | 57 modules about 140 min at 4 jobs; asyncio `--aot` 20 min | mac/200-python-py6core |
| eval | `pyi lib-test-all` | regrtest's 538 modules, 34,195 methods | `ref-cpython314-lib-test-all.edn` (8,179 failing, unclassed) | 2h50 at 2 jobs | mac/200-python-py6i |
| AOT | `pyi check --aot [--no-pyi] [--only ID]` | 151 programs | `divergences-aot.edn` (123 pass, 28 classed); `check-aot-linux-ARCH.edn` not committed | 17 min with pyi on goi, about 1 min `--no-pyi` | mac/198-python-py8 |
| print | `repr-python roundtrip --text` (`:full` bytes, marshal) | the same as read | `full-known.edn` | about 8.5 min | main |
| (speed) | `pyi bench` | pyperformance's 71 | `bench-aot-linux-arm64.edn` | about 7 min | py8 |

**Tiers** (*est.*, scaled 1:1 from the VM pending GTS222's amd64 measure).
- Essential, *est.* 1.5 min:
  - spec-check, samples, the round trip and `--text` on samples
  - `gen --check`
  - scope-check and compile-check on samples, synthetic and errors
  - `check --aot --no-pyi` on a subset of 20
- Nightly, *est.* 30 min against 32.4:
  - round trips (both modes): subset and a seventh, 3 min
  - scope-check and compile-check: 5 min
  - lex-check and parse-check: subset and a seventh, 4 min (the mutants in the clean run)
  - lib-test on the compiled driver (`--aot`), module subset and a seventh: 15 min
  - `check --aot --no-pyi`, whole: 1 min
  - runtime check: 2 min
- Clean, *est.* 60 min against 130:
  - the subsets: 30 min
  - the `:clean-only` parts: `check --aot` with pyi on goi (17) and the bench (7)
  - the fetches and pydump: 5 min

  `lib-test-all` (2h50) is covered by the rotation's record.

**Needs first.**
- PY6, PY8 and PY9 merged from the Mac.
- PY7, the coverage subset. The survey designs it: pyi on goi is invisible to `go build -cover`, so the subset needs
  goi's own counters or the compiled driver built with `-cover` (GTS214).
- PY10: the row, `cells.edn`'s `:python`, and the steps.
- A `:python` host; the pins in `--pins`; amd64's measures.

**Gaps.**
- No `--only FILE` anywhere but `check --aot --only ID`.
- No subsets.
- `lib-test-all` has 8,179 unclassed failures.
- No control for the round trips or for scope-check and compile-check.
- AOT is recorded only on arm64.

### GT9.3 What every crop needs first

1. **The rebase onto GT8's planner** (GTS213). `cpp-cx10`, `scheme-sm9` and `ocaml-o8` predate `:id-re`, `:subset-key`,
   `:always`, `:crops` and `--costs`. Each adds its own printf line to `plan_inputs`' `hosts.edn` (`:cxx`, `:chez`
   and `:chibi`, `:ocaml`), so the three merges conflict on one line. `test/gate/costs.ae` knows only
   `#{:clojure :java :go :c :shared}`, and `--costs` fails on a step in no crop.
2. **The hosts** (GTS210): `:cxx`, `:llvm`, `:ocaml`, `:chez`, `:chibi`, `:ghc`, `:rustc` and `:python`.
3. **The pins** (GTS211) and **the corpora's place** (GTS212). Every crop fetches outside the checkout: C++'s gcc
   tarball and `/root/jdk26u`; OCaml's tarball and opam; Scheme's files and go-whim; GHC's tarballs and nofib; Rust's
   apks, crates and UI tarball; CPython's tarball, apks and pyperformance. Only C's pins are in `bin/gate --pins`.
4. **Lists and partial judges** (GTS223). Every corpus check must take `--only FILE`, with a judge that leaves out the
   rows a partial run did not run. Today only C, C++'s `pp-check` (cx10), OCaml's `--only-list` (o8), Scheme's three
   (sm9), Haskell's native-check and Python's `check --aot` (one id) have one.
5. **Coverage subsets** (GTS214). The cover build reaches compiled Go: the crops' Go runtimes as light drivers (oi,
   si's scm, hsi's hs, ci for C++ and Rust), but not their evaluated Arbace namespaces, nor pyi on goi.
6. **Controls** (GTS218). Every read and print family but Python's native reader and C++'s lowering lacks one.
7. **Results files** (GTS219). Haskell's, Rust's and Python's read and print levels have only known files.

### GT9.4 The proposed steps (not applied to `test/gate/steps.edn`)

A verb or option marked `NEW` is not built. A branch-proposed entry is kept as written there, with GT9's changes
marked. The `:summary` patterns are the branches' where they exist, else *proposed*.

```clojure
;; ---- groups (beside :c's)
:cpp ["bin/repr-cpp" "bin/lib/repr-cpp/" "bin/cppi" "arbace/repr/cpp.ae" "arbace/repr/cpp/" "arbace/repr/llvm.ae" "arbace/repr/llvm/"
      "arbace/cpp/" "tools/cxxdump/" "test/cpp/" "test/repr/cpp/"]                                      ; cpp-cx10's
:llvm ["bin/repr-llvm" "arbace/repr/llvm.ae" "arbace/repr/llvm/" "test/cpp/runtime/" "test/llvm/"]   ; test/llvm/ at LL1 (NEW)
:scheme ["bin/si" "bin/repr-scheme" "arbace/repr/scheme.ae" "arbace/repr/scheme/" "arbace/scheme/" "scheme/" "test/scheme/"
         "tools/schemedump/" "tools/psyntax/"]                                                           ; scheme-sm9's
:scheme-run ["go/arbace/scm.ae" "go/arbace/scm/" "bin/build-go" "bin/lib/build-go/"]
:ocaml ["bin/oi" "bin/lib/oi/" "bin/repr-ocaml" "bin/lib/limit.bash" "arbace/repr/ocaml.ae" "arbace/repr/ocaml/" "tools/ocdump/"
        "test/ocaml/"]                                                                                   ; ocaml-o8's
:ocaml-run ["go/arbace/oi.ae" "go/arbace/oi/" "bin/repr-go" "bin/lib/repr-go-host.bash" "bin/lib/repr-go/"]
:ocaml-aot ["jdk/ocaml/"]
:haskell ["bin/repr-haskell" "bin/lib/repr-haskell/" "arbace/repr/haskell.ae" "arbace/repr/haskell/" "tools/hsdump/" "test/haskell/"]
:hsi ["bin/hsi" "bin/lib/hsi/" "go/arbace/hs.ae" "go/arbace/hs/" "go/arbace/libm.ae" "go/arbace/libm/"]  ; at haskell-he4d's merge
:rust ["bin/repr-rust" "bin/lib/repr-rust/" "arbace/repr/rust.ae" "arbace/repr/rust/" "tools/rsdump/" "test/rust/"]
:rsi ["bin/rsi" "bin/lib/rsi/" "arbace/rust/" :cpp]          ; at rust-re4's merge; the shared lowering (arbace/cpp/lower.ae) reruns both
:python ["bin/repr-python" "arbace/repr/python.ae" "arbace/repr/python/" "tools/pydump/" "test/python/"]
:pyi ["bin/pyi" "arbace/python.ae" "arbace/python/" "go/arbace/py.ae" "go/arbace/py/" :goi]

;; ---- the essential tier: one or two light chains a crop (GTS215: <= 2 min warm, <= 4 threads, <= 3 GiB, no lock)
;; reap gains the rows' records: "test/cpp/*.edn" "test/ocaml/*.edn" "test/scheme/*.edn" "test/haskell/*.edn" "test/rust/*.edn"
;; "test/python/*.edn" "test/llvm/*.edn", :summary ["^\\| (Clojure|Java|Go|C|C\\+\\+|LLVM IR|OCaml|Scheme|Haskell|Rust|Python) \\||^reap: [0-9]+ of" 12]
{:name cpp-runtime :phase :build :kind :build :mem-gib 3            ; GT9: out of cpp-lower-essential's wall (4-5 min when stale)
 :cmd "bin/cppi runtime-build && bin/cppi runtime-ci"}            ; runtime-ci at cpp-cx8's merge
{:name cpp-read-essential :mem-gib 2 :phase :essential :chain cpp-essential
 :cmd "bin/repr-cpp pp-check --essential && bin/repr-cpp native-check samples .tmp/gate/cpp-native"   ; native-check: cpp-native's
 :hosts [:stage0 :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :summary ["^(cpp-lexical|gxx-dg|libstdcxx-headers): [0-9]+ files,|failing|stale|native" 5]}
{:name cpp-print-essential :mem-gib 2 :phase :essential :chain cpp-essential :needs [cpp-read-essential]
 :cmd "bin/repr-cpp roundtrip-corpus gxx-dg-essential && bin/repr-cpp roundtrip-corpus samples"
 :hosts [:stage0 :go :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :summary ["^\\{:files|failing|^rtcheck: the run" 4]}
{:name cpp-lower-essential :mem-gib 3 :phase :essential :chain cpp-essential :needs [cpp-print-essential cpp-runtime]
 :cmd "bin/cppi lower-essential"
 :hosts [:stage0 :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :summary ["^lower-check|pass|failing|FAIL" 4]}
{:name cpp-check-essential :mem-gib 3 :phase :essential :chain cpp-essential :needs [cpp-lower-essential]   ; at cpp-cx8's merge
 :cmd "bin/cppi check --only test/cpp/essential-check.txt && bin/cppi check --aot --only test/cpp/essential-aot.txt"  ; NEW lists
 :hosts [:stage0 :go :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp :c-run]
 :summary ["programs|pass|FAIL|control" 4]}
{:name llvm-essential :mem-gib 2 :phase :essential :chain llvm-essential :needs [cpp-runtime]
 :cmd "bin/repr-llvm roundtrip test/llvm/essential.txt .tmp/gate/llvm-essential"     ; NEW list: a dozen runtime units (interim)
 :hosts [:stage0 :cxx :llvm] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :llvm]
 :summary ["same|differ|FAIL" 3]}
{:name oi-essential :mem-gib 2 :phase :essential :chain oi-essential                  ; ocaml-o8's
 :cmd "bin/oi test && bin/oi repl-check && bin/oi check --only-list test/ocaml/essential-check.txt"
 :hosts [:stage0 :go :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml :ocaml-run]
 :summary ["^ok|repl-check|programs:|failing|FAILING|control" 6]}
{:name oi-divergences :mem-gib 1 :phase :essential :chain oi-essential :needs [oi-essential]
 :cmd "bin/oi divergences && bin/oi divergences --aot && bin/oi suite divergences && bin/oi suite divergences --aot"
 :hosts [:stage0] :never-loads [arbace.j2g] :inputs [:lib-base :ocaml] :summary ["pass, [0-9]+ failing|^oi: pins: [0-9]|FAILING" 6]}
{:name ocaml-read-essential :mem-gib 2 :phase :essential :chain ocaml-read-essential
 :cmd "bin/repr-ocaml roundtrip --cmi samples stdlib && bin/repr-ocaml roundtrip --spec && bin/repr-ocaml spec-check && bin/repr-ocaml embed-check && bin/repr-ocaml menhir --check && bin/repr-ocaml native-check samples"
 ;; GT9: corpus check moves to bin/gate --pins (GTS211); menhir and native-check: ocaml-native's (OC171)
 :hosts [:stage0 :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"]
 :inputs [:lib-base :lib-tools :tools :ocaml "arbace/j2g/embed.ae" "bin/lib/version.bash"]
 :summary ["^compare: |^full: |cmi: |spec|embed|menhir|native|FAIL|DIFF|GONE" 10]}
{:name si-essential :mem-gib 2 :phase :essential :chain scheme-essential               ; scheme-sm9's
 :cmd "bin/si unit && bin/si test --si && bin/si check --only test/scheme/essential-check.txt && bin/si r7rs && bin/si srfi"
 :hosts [:stage0 :go] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :summary ["^ok|programs pass|^r7rs:|^srfi:|regressions:|FAILING|control passed|control not" 8]}
{:name si-aot-essential :mem-gib 2 :phase :essential :chain scheme-essential :needs [si-essential]
 :cmd "bin/si check --aot --only test/scheme/essential-aot.txt"
 :hosts [:stage0 :go] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :summary ["programs pass|programs: the compiled|regressions:|FAILING|control passed|control not" 6]}
{:name scheme-read-essential :mem-gib 2 :phase :essential :chain scheme-read-essential
 :cmd "set -f; c='--corpus probes --corpus racket-r6rs --corpus larceny-r6rs --corpus chibi-r7rs --corpus srfi-*'; bin/repr-scheme check $c && bin/repr-scheme roundtrip $c && bin/repr-scheme spec-check && bin/si corpora files"
 :hosts [:stage0 :chez] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme]
 :summary ["^files and probes|^roundtrip:|^spec examples|files; |UNLISTED|GONE|SCAN|FAIL" 6]}
{:name haskell-read-essential :mem-gib 2 :phase :essential :chain haskell-essential
 :cmd "bin/repr-haskell test && bin/repr-haskell tables --check && bin/repr-haskell native-check"   ; tables, native-check: haskell-native's
 :hosts [:stage0 :ghc] :never-loads [arbace.j2g] :pins ["test/haskell/corpus-ghc-9.14.1.edn"] :inputs [:lib-tools :tools :haskell]
 :summary ["ok|equal|differ|FAIL" 4]}                                                    ; proposed
{:name hsi-essential :mem-gib 3 :phase :essential :chain haskell-essential :needs [haskell-read-essential]   ; at he4d's merge
 :cmd "bin/hsi check --only @test/haskell/hsi/essential.txt"     ; the list less the programs above 3 GiB (Loop 7.3, T16846 9.7)
 :hosts [:stage0 :go :ghc] :never-loads [arbace.j2g] :pins ["test/haskell/eval-corpora.edn"] :inputs [:lib-tools :tools :haskell :hsi]
 :summary ["pass|fail|control|FAIL" 4]}
{:name rust-read-essential :mem-gib 2 :phase :essential :chain rust-essential
 :cmd "bin/repr-rust test --samples && bin/repr-rust native-check test/rust/sample/*.rs"   ; NEW --samples (RUST-EVAL-SURVEY §10.2)
 :hosts [:stage0 :rustc] :never-loads [arbace.j2g] :pins ["test/rust/corpus-rustc-1.99.1.edn" "tools/rsdump/apks.sha256"]
 :inputs [:lib-tools :tools :rust] :summary ["ok|equal|differ|FAIL" 4]}
{:name rsi-essential :mem-gib 3 :phase :essential :chain rust-essential :needs [rust-read-essential cpp-runtime]   ; at re4's merge
 :cmd "bin/rsi check --only test/rust/essential-check.txt"        ; NEW list: three programs from recorded IR on ci
 :hosts [:stage0 :go :rustc :cxx :gcc] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :rust :rsi :c-run]
 :summary ["pass|fail|control|FAIL" 4]}
{:name python-read-essential :mem-gib 2 :phase :essential :chain python-essential
 :cmd "bin/repr-python spec-check && bin/repr-python samples && bin/repr-python roundtrip samples && bin/repr-python roundtrip --text samples && bin/pyi gen --check && bin/pyi scope-check samples synthetic errors && bin/pyi compile-check samples synthetic errors"
 :hosts [:stage0 :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn" "tools/pydump/PYTHON_VERSION"]
 :inputs [:lib-tools :tools :python :pyi] :summary ["equal|differ|FAIL|known" 6]}
{:name pyi-essential :mem-gib 2 :phase :essential :chain python-essential :needs [python-read-essential]   ; at py8's merge
 :cmd "bin/pyi check --aot --no-pyi --only-list test/python/essential-aot.txt"           ; NEW --only-list and list (20 programs)
 :hosts [:stage0 :go :python] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :python :pyi]
 :summary ["pass|classed|failing|control" 4]}

;; ---- the full tier (nightly: :rotate'd parts as subset + a seventh; clean: subsets, :clean-only parts, the rotation's record)
;; C++ (cpp-cx10's, then CX8/CX9/CX11's; CP181 (a): every list --only and one row a line)
{:name cpp-selftest :mem-gib 3 :phase :full :chain cpp-full :cmd "bin/cppi selftest"
 :hosts [:stage0 :go :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :summary ["tests?,|pass|fail|FAIL" 4]}
{:name cpp-tokens :mem-gib 2 :phase :full :chain cpp-full :cmd "bin/repr-cpp pp-check --corpus {part}"
 :hosts [:stage0 :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :parts [{:part cpp-lexical} {:part gxx-dg :cmd "bin/repr-cpp pp-check --corpus gxx-dg --sample 10"}
         {:part libstdcxx-headers :cmd "bin/repr-cpp pp-check --corpus libstdcxx-headers --sample 8"}]
 :summary ["^(cpp-lexical|gxx-dg|libstdcxx-headers): [0-9]+ files,|failing|stale" 4]
 :rotate {:only "--only {list}" :universe "test/repr/cpp/pp-check-results.edn" :subset "test/cpp/corpora.edn" :subset-key :subset-tokens
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}                ; NEW: the judges print FAIL ID<TAB>WHY, as C's
{:name cpp-dg :mem-gib 3 :phase :full :chain cpp-full :cmd "bin/repr-cpp dg --corpus {part}"    ; cpp-cx9's verb
 :hosts [:stage0 :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :parts [{:part dg-error}]
 :summary ["pass|class|FAIL|stale" 4]
 :rotate {:only "--only {list}" :universe "test/cpp/check-dg-linux-amd64.edn" :id-re "^\\[\"([^\"]+)\"" :subset "test/cpp/corpora.edn"
          :subset-key :subset-dg :always ["gxx-dg/CONTROL-SUBJECT.C" "gxx-dg/CONTROL-REF.C"]   ; NEW: CP214's control
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name cpp-dg-other :mem-gib 3 :phase :full :chain cpp-full
 :cmd "bin/repr-cpp dg --corpus preprocess && bin/repr-cpp dg --corpus modules"
 :hosts [:stage0 :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :summary ["pass|class|FAIL|stale" 4]}
{:name cpp-roundtrip :mem-gib 3 :phase :full :chain cpp-full :cmd "bin/repr-cpp roundtrip-corpus {part}"
 :hosts [:stage0 :go :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :parts [{:part gxx-dg-every-10} {:part gxx-old-deja-every-10} {:part c-c++-common-every-10} {:part libstdcxx-testsuite-every-40}
         {:part samples}]
 :summary ["^\\{:files|failing|^rtcheck: the run|^roundtrip:" 4]
 :rotate {:only "--only {list}" :universe "test/repr/cpp/roundtrip-results.edn" :subset "test/cpp/corpora.edn"   ; NEW: --only, one file of rows
          :subset-key :subset-roundtrip :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name cpp-lower :mem-gib 3 :phase :full :chain cpp-full :needs [cpp-runtime] :cmd "bin/cppi lower-corpus {part}"
 :hosts [:stage0 :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :parts [{:part samples} {:part libstdcxx-every-15th}]
 :summary ["^lower-check|pass|failing|FAIL" 4]
 :rotate {:only "--only {list}" :universe "test/cpp/lower-results.edn" :subset "test/cpp/corpora.edn" :subset-key :subset-lower   ; NEW
          :always ["samples/bitfields.cpp" "samples/io.cpp"] :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name cpp-native :mem-gib 3 :phase :full :chain cpp-full :cmd "bin/repr-cpp native-check {part} .tmp/gate/cpp-native-{part}"
 :hosts [:stage0 :cxx] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp]
 :parts [{:part gxx-a} {:part gxx-b}] :summary ["equal|differ|improve|FAIL" 4]}
{:name cpp-check :mem-gib 3 :phase :full :chain cpp-full :needs [cpp-runtime] :cmd "bin/cppi check --corpus {part}"   ; cpp-cx8's
 :hosts [:stage0 :go :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp :c-run]
 :parts [{:part samples} {:part runtime} {:part libstdcxx} {:part gxx-dg-run}]
 :summary ["programs|pass|FAIL|control" 4]
 :rotate {:only "--only {list}" :universe "test/cpp/check-linux-amd64.edn" :subset "test/cpp/corpora.edn" :subset-key :subset-run
          :always ["samples/bitfields.cpp" "samples/io.cpp"] :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name cpp-aot :mem-gib 4 :phase :full :chain cpp-full :needs [cpp-check] :cmd "bin/cppi check --aot --corpus {part}"
 :hosts [:stage0 :go :cxx :gcc] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :cpp :c-run]
 :parts [{:part samples} {:part runtime} {:part libstdcxx} {:part gxx-dg-run}]
 :summary ["programs|pass|FAIL|control" 4]
 :rotate {:only "--only {list}" :universe "test/cpp/check-aot-linux-amd64.edn" :subset "test/cpp/corpora.edn" :subset-key :subset-aot
          :always ["samples/bitfields.cpp" "samples/io.cpp"] :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
;; LLVM IR, interim until LL1-LL6 (GTS221)
{:name llvm-roundtrip :mem-gib 3 :phase :full :chain llvm-full :needs [cpp-runtime] :cmd "bin/repr-llvm roundtrip-corpus {part}"   ; NEW verb
 :hosts [:stage0 :cxx :llvm] :never-loads [arbace.j2g] :pins ["test/cpp/corpora.edn"] :inputs [:lib-tools :tools :llvm]
 :parts [{:part runtime-units} {:part libstdcxx-every-15th} {:part torture-o2 :clean-only true}]
 :summary ["same|differ|FAIL" 3]}
;; OCaml (ocaml-o8's, rotated with main's :id-re; OC166's moves)
{:name ocaml-roundtrip :mem-gib 2 :phase :full :chain ocaml-full :cmd "bin/repr-ocaml roundtrip --corpus {part}"   ; GT9: --cmi only below
 :hosts [:stage0 :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml]
 :parts [{:part stdlib :cmd "bin/repr-ocaml roundtrip --cmi --corpus stdlib"} {:part samples :cmd "bin/repr-ocaml roundtrip --cmi --corpus samples"}
         {:part compiler-sources} {:part compiler-backend} {:part testsuite} {:part whiml} {:part opam}
         {:part cmi-rest :clean-only true :cmd "bin/repr-ocaml roundtrip --cmi-only compiler-sources compiler-backend testsuite whiml opam"}]  ; NEW --cmi-only
 :summary ["^compare: |^full: |cmi: |FAIL|DIFF|GONE|UNSTABLE|FLOOR" 6]}
{:name ocaml-dumps :mem-gib 2 :phase :full :chain ocaml-full :cmd "bin/repr-ocaml dumps && bin/repr-ocaml samples"
 :hosts [:stage0 :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml]
 :summary ["^dumps|FLOOR|unstable|FAIL|ok" 6]}
{:name ocaml-native :mem-gib 2 :phase :full :chain ocaml-full
 :cmd "bin/repr-ocaml menhir --verify && bin/repr-ocaml native-check {only} {part}"   ; ocaml-native's verbs; NEW: --list within a corpus
 :hosts [:stage0 :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml]
 :parts [{:part stdlib} {:part compiler-sources} {:part testsuite} {:part whiml} {:part opam}]
 :summary ["equal|differ|rejected|FAIL" 4]
 :rotate {:only "--list {list}" :universe "test/ocaml/native-check-ids.edn" :subset "test/ocaml/subsets.edn" :subset-key :subset-native   ; NEW ids, subset
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name oi-check :mem-gib 2 :phase :full :chain ocaml-full :cmd "bin/oi check {only} && bin/oi suite check && bin/oi suite rollup"
 :hosts [:stage0 :go :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml :ocaml-run]
 :parts [{:part run}]
 :summary ["programs:|pass, [0-9]+ failing|FAILING|CHANGED|GONE|control|rollup" 8]
 :rotate {:only "--only-list {list}" :universe "test/ocaml/check-oi.edn" :subset "test/ocaml/subsets.edn" :subset-key :subset-oi   ; OC166; :id-re's default
          :failed-re "^FAILING ([^ :]+):.*$"}}
{:name oi-aot :mem-gib 4 :phase :full :chain ocaml-full :needs [oi-check] :cmd "env OI_JOBS=4 bin/oi check --aot"   ; GTS216: 4 processes
 :hosts [:stage0 :go :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml :ocaml-run :ocaml-aot]
 :parts [{:part run}] :summary ["^o2j: [0-9]+ programs|pass, [0-9]+ failing|FAILING|CHANGED|GONE|control" 6]
 :rotate {:only "--only-list {list}" :universe "test/ocaml/check-aot.edn" :subset "test/ocaml/subsets.edn" :failed-re "^FAILING ([^ :]+):.*$"}}
{:name oi-suite-aot :mem-gib 4 :phase :full :chain ocaml-full :needs [oi-check] :cmd "env OI_JOBS=4 bin/oi suite check --aot"
 :hosts [:stage0 :go :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml :ocaml-run :ocaml-aot]
 :parts [{:part suite}] :summary ["^o2j: [0-9]+ programs|pass, [0-9]+ failing|FAILING|CHANGED|GONE|control" 6]
 :rotate {:only "--only-list {list}" :universe "test/ocaml/check-suite-aot.edn" :subset "test/ocaml/subsets.edn" :failed-re "^FAILING ([^ :]+):.*$"}}
{:name ocaml-judges :mem-gib 2 :phase :full :chain ocaml-full :needs [oi-aot] :cmd "bin/oi judges-test --no-expect"   ; NEW --no-expect
 :hosts [:stage0 :go :ocaml] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"] :inputs [:lib-base :lib-tools :tools :ocaml :ocaml-run :ocaml-aot]
 :parts [{:part tests} {:part expect :clean-only true :cmd "bin/oi suite expect"}] :summary ["ok|FAIL|cases|expect" 8]}
;; Scheme (scheme-sm9's; SC233 by :id-re)
{:name scheme-read :mem-gib 2 :phase :full :chain scheme-full :cmd "bin/repr-scheme check --corpus {part}"
 :hosts [:stage0 :chez] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme]
 :parts [{:part probes} {:part scans} {:part racket-r6rs} {:part larceny-r6rs} {:part chibi-r7rs} {:part whimsical}
         {:part srfi :cmd "bin/repr-scheme check --corpus 'srfi-*'"}]
 :summary ["^files and probes|^scan |UNLISTED|GONE|SCAN" 4]}
{:name scheme-roundtrip :mem-gib 2 :phase :full :chain scheme-full :cmd "bin/repr-scheme roundtrip --corpus {part}"
 :hosts [:stage0] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme]
 :parts [{:part probes} {:part racket-r6rs} {:part larceny-r6rs} {:part chibi-r7rs} {:part whimsical}
         {:part srfi :cmd "bin/repr-scheme roundtrip --corpus 'srfi-*'"}] :summary ["^roundtrip:|FAIL" 3]}
{:name si-check :mem-gib 2 :phase :full :chain scheme-full
 :cmd "bin/si check && bin/si test && bin/si fixpoint && bin/si check-suite && bin/si vendor verify && bin/si boot --check"
 :hosts [:stage0 :go :chez] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :summary ["programs pass|regressions:|FAILING|control passed|control not|of 6 of psyntax|expanded:|bootstrap gives" 8]}
{:name si-aot :mem-gib 2 :phase :full :chain scheme-full :needs [si-check] :cmd "bin/si check --aot && bin/si srfi --aot"
 :hosts [:stage0 :go] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :summary ["programs pass|programs: the compiled|regressions:|FAILING|^srfi --aot|^FAIL" 6]}
{:name si-corpora :mem-gib 2 :phase :full :chain scheme-full
 :cmd "bin/si r7rs && bin/si r7rs --chibi-test && bin/si chibi-tests && bin/si srfi && bin/si corpora files && bin/si corpora divergences"
 :hosts [:stage0 :go :chibi] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :summary ["^r7rs|^srfi:|regressions:|FAILING|files; |results pass" 8]}
{:name si-ecraven :mem-gib 2 :phase :full :chain scheme-full :cmd "bin/si ecraven"         ; SC232 (b): the record's :timeout a benchmark
 :hosts [:stage0 :go] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :parts [{:part ecraven}] :summary ["results pass|regressions:|FAILING|BAD RUN" 4]
 :rotate {:only "--only {list}" :universe "test/scheme/check-ecraven-linux-amd64.edn" :id-re "^\\{:id \"ecraven/([^\"]+)\"" :subset "test/scheme/subsets.edn"
          :failed-re "^ +[A-Za-z]+ [a-z-]+ ecraven/([^ :]+).*$"}}
{:name si-mats :mem-gib 2 :phase :full :chain scheme-full :cmd "bin/si mats"
 :hosts [:stage0 :go] :never-loads [arbace.j2g] :pins ["test/scheme/corpora.edn"] :inputs [:lib-tools :tools :scheme :scheme-run]
 :parts [{:part mats}] :summary ["^mats:|regressions:|FAILING" 4]
 :rotate {:only "--only {list}" :universe "test/scheme/check-mats-linux-amd64.edn" :id-re "^\\{:id \"mats/([^\"]+)\"" :subset "test/scheme/subsets.edn"
          :failed-re "^ +[A-Za-z]+ [a-z-]+ mats/([^ :]+).*$"}}
;; Haskell (whole: 10 min, no rotation)
{:name haskell-roundtrip :mem-gib 3 :phase :full :chain haskell-full :cmd "bin/repr-haskell roundtrip {part}"
 :hosts [:stage0 :ghc] :never-loads [arbace.j2g] :pins ["test/haskell/corpus-ghc-9.14.1.edn"] :inputs [:lib-tools :tools :haskell]
 :parts [{:part tree :cmd "bin/repr-haskell roundtrip"}                  ; NEW: judged against a committed results file too (GTS219)
         {:part layout :cmd "bin/repr-haskell roundtrip --layout-only"}
         {:part iface :cmd "bin/repr-haskell roundtrip --iface"} {:part text :cmd "bin/repr-haskell roundtrip --text"}]
 :summary ["equal|known|differ|FAIL" 4]}
{:name haskell-native :mem-gib 2 :phase :full :chain haskell-full :cmd "bin/repr-haskell native-check test/haskell/native-check-corpus.txt"   ; NEW list
 :hosts [:stage0 :ghc] :never-loads [arbace.j2g] :pins ["test/haskell/corpus-ghc-9.14.1.edn"] :inputs [:lib-tools :tools :haskell]
 :summary ["equal|differ|FAIL" 3]}
{:name hsi-check :heavy true :mem-gib 10 :phase :full :chain haskell-full                  ; T16846's 9.7 GB
 :cmd "bin/hsi check --corpus samples,synthetic,testsuite-core --jobs 8"
 :hosts [:stage0 :go :ghc] :never-loads [arbace.j2g] :pins ["test/haskell/eval-corpora.edn"] :inputs [:lib-tools :tools :haskell :hsi]
 :summary ["pass|fail|hsi|control|FAIL" 4]}
;; Rust
{:name rust-roundtrip :mem-gib 4 :phase :full :chain rust-full :cmd "bin/repr-rust roundtrip --text --pretty {only} {part}"   ; NEW --only-list
 :hosts [:stage0 :rustc] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :rust]
 :parts [{:part rustc-1.99.1 :pins ["test/rust/corpus-rustc-1.99.1.edn"]} {:part rustc-1.99.1-library :pins ["test/rust/corpus-rustc-1.99.1-library.edn"]}
         {:part rustc-1.99.1-compiler :pins ["test/rust/corpus-rustc-1.99.1-compiler.edn"]}
         {:part crates-2026-10-18 :pins ["test/rust/corpus-crates-2026-10-18.edn" "test/rust/crates-2026-10-18.sha256"]}
         {:part rustc-1.99.1-ui :pins ["test/rust/corpus-rustc-1.99.1-ui.edn"]}]
 :summary ["equal|known|differ|FAIL" 4]
 :rotate {:only "--only-list {list}" :universe "test/rust/roundtrip-ids.edn" :subset "test/rust/subsets.edn" :subset-key :subset-roundtrip   ; NEW ids, subsets
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name rust-iface :mem-gib 4 :phase :full :chain rust-full :cmd "bin/repr-rust roundtrip --iface {part}"
 :hosts [:stage0 :rustc] :never-loads [arbace.j2g] :pins ["test/rust/corpus-rustc-1.99.1.edn"] :inputs [:lib-tools :tools :rust]
 :parts [{:part rustc-1.99.1} {:part rustc-1.99.1-library :clean-only true} {:part rustc-1.99.1-compiler :clean-only true}
         {:part crates-2026-10-18 :clean-only true}] :summary ["equal|known|differ|FAIL" 4]}
{:name rust-behaviour :mem-gib 4 :phase :full :chain rust-full
 :hosts [:stage0 :rustc :gcc] :never-loads [arbace.j2g] :pins ["test/rust/corpus-rustc-1.99.1-ui.edn"] :inputs [:lib-tools :tools :rust]
 :cmd "bin/repr-rust roundtrip {part}"
 :parts [{:part run :cmd "bin/repr-rust roundtrip --run-only rustc-1.99.1-ui"} {:part std :cmd "bin/repr-rust roundtrip --std --run-only rustc-1.99.1-ui"}
         {:part code-std :cmd "bin/repr-rust roundtrip --code-only rustc-1.99.1"} {:part code-ui :cmd "bin/repr-rust roundtrip --code-only rustc-1.99.1-ui"}
         {:part code-library :clean-only true :cmd "bin/repr-rust roundtrip --code-only rustc-1.99.1-library"}
         {:part code-compiler :clean-only true :cmd "bin/repr-rust roundtrip --code-only rustc-1.99.1-compiler"}]
 :summary ["same|differ|known|FAIL" 4]}
{:name rust-native :mem-gib 2 :phase :full :chain rust-full :cmd "bin/repr-rust native-check --corpus {part} {only}"   ; NEW --corpus, --list, ids
 :hosts [:stage0 :rustc] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :rust]
 :parts [{:part rustc-1.99.1} {:part crates-2026-10-18}] :summary ["equal|differ|FAIL" 3]
 :rotate {:only "--list {list}" :universe "test/rust/native-check-ids.edn" :subset "test/rust/subsets.edn" :subset-key :subset-native
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name rsi-check :mem-gib 4 :phase :full :chain rust-full :needs [cpp-runtime] :cmd "bin/rsi check --set {part} {only}"   ; at re4's merge; NEW --only-list
 :hosts [:stage0 :go :rustc :cxx :gcc] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :rust :rsi :c-run]
 :parts [{:part samples} {:part run}] :summary ["pass|fail|class|control" 4]
 :rotate {:only "--only-list {list}" :universe "test/rust/check-linux-amd64.edn" :subset "test/rust/subsets.edn" :subset-key :subset-run
          :always ["test/rust/eval/std.rs" "test/rust/eval/panics.rs"] :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name rsi-aot :mem-gib 6 :phase :full :chain rust-full :needs [rsi-check] :cmd "bin/rsi check --aot --set {part}"
 :hosts [:stage0 :go :rustc :cxx :gcc] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :rust :rsi :c-run]
 :parts [{:part samples :clean-only true}] :summary ["pass|fail|class" 3]}   ; 18 min a program until RES34
;; Python (at PY6/PY8/PY9's merge; PY7's subsets; PY10's row)
{:name python-roundtrip :mem-gib 2 :phase :full :chain python-full :cmd "bin/repr-python roundtrip {only} {part} && bin/repr-python roundtrip --text {only} {part}"  ; NEW --only-list
 :hosts [:stage0 :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"] :inputs [:lib-tools :tools :python]
 :parts [{:part stdlib} {:part site-packages} {:part lib-test}] :summary ["equal|known|differ|FAIL" 4]
 :rotate {:only "--only-list {list}" :universe "test/python/roundtrip-ids.edn" :subset "test/python/corpora.edn" :subset-key :subset-roundtrip
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name python-front :mem-gib 2 :phase :full :chain python-full :cmd "bin/pyi scope-check {part} && bin/pyi compile-check --full {part}"
 :hosts [:stage0 :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"] :inputs [:lib-tools :tools :python :pyi]
 :parts [{:part stdlib} {:part site-packages} {:part lib-test}] :summary ["equal|known|differ|FAIL" 4]}
{:name python-native :mem-gib 2 :phase :full :chain python-full   ; py9's verbs
 :hosts [:stage0 :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"] :inputs [:lib-tools :tools :python]
 :cmd "bin/repr-python lex-check {only} && bin/repr-python parse-check --full {only}"   ; NEW --only-list on both
 :parts [{:part corpora} {:part mutants :clean-only true :cmd "bin/repr-python parse-check --mutants-only"}]   ; NEW --mutants-only
 :summary ["equal|differ|rejected|FAIL" 4]
 :rotate {:only "--only-list {list}" :universe "test/python/native-ids.edn" :subset "test/python/corpora.edn" :subset-key :subset-native
          :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name pyi-check :mem-gib 3 :phase :full :chain python-full :cmd "bin/pyi runtime check && bin/pyi record-ref --check && bin/pyi check --aot --no-pyi"
 :hosts [:stage0 :go :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"] :inputs [:lib-tools :tools :python :pyi]
 :parts [{:part light} {:part with-pyi :clean-only true :cmd "bin/pyi check --aot"}] :summary ["pass|classed|failing|control" 4]}
{:name pyi-lib-test :mem-gib 4 :phase :full :chain python-full :cmd "bin/pyi lib-test --aot --corpus {part} {only}"   ; NEW --only-list (modules)
 :hosts [:stage0 :go :python] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"] :inputs [:lib-tools :tools :python :pyi]
 :parts [{:part language-core} {:part stdlib-tests} {:part lib-test-asyncio} {:part lib-test-all}]
 :summary ["equal|classed|failing|control" 4]
 :rotate {:only "--only-list {list}" :universe "test/python/lib-test-modules.edn" :subset "test/python/corpora.edn" :subset-key :subset-lib-test   ; NEW: modules
          :always ["test_bool" "test_int"] :failed-re "^FAIL ([^[:cntrl:]]+)[[:cntrl:]].*$"}}
{:name pyi-bench :mem-gib 3 :phase :full :chain python-full :cmd "bin/pyi bench"
 :hosts [:stage0 :go :python] :never-loads [arbace.j2g] :inputs [:lib-tools :tools :python :pyi]
 :parts [{:part pyperformance :clean-only true}] :summary ["benchmarks|classed|FAIL" 3]}

;; :crops (test/gate/costs.ae's known set gains these keys)
:cpp [cpp-runtime cpp-read-essential cpp-print-essential cpp-lower-essential cpp-check-essential cpp-selftest cpp-tokens cpp-dg
      cpp-dg-other cpp-roundtrip cpp-lower cpp-native cpp-check cpp-aot]
:llvm [llvm-essential llvm-roundtrip]
:ocaml [oi-essential oi-divergences ocaml-read-essential ocaml-roundtrip ocaml-dumps ocaml-native oi-check oi-aot oi-suite-aot ocaml-judges]
:scheme [si-essential si-aot-essential scheme-read-essential scheme-read scheme-roundtrip si-check si-aot si-corpora si-ecraven si-mats]
:haskell [haskell-read-essential hsi-essential haskell-roundtrip haskell-native hsi-check]
:rust [rust-read-essential rsi-essential rust-roundtrip rust-iface rust-behaviour rust-native rsi-check rsi-aot]
:python [python-read-essential pyi-essential python-roundtrip python-front python-native pyi-check pyi-lib-test pyi-bench]
```

Notes on the block:
- `{only}` in a `:cmd` is the planner's placement (`test/gate/plan.ae`): the rotation's fragment there, with `{list}` the
  runner's list; removed in a whole run.
- The universes named `NEW` (`*-ids.edn`, `lib-test-modules.edn`) are committed id records, one `["ID"]` a line, written
  by each tool's `--record-ids` (repr/go's way, GT8's "the tools' lists").
- `:hosts` `:llvm`, `:ghc`, `:rustc` and `:python` are proposed (GTS210). `:cxx`, `:chez`, `:chibi` and `:ocaml` are
  on the branches.

### GT9.5 Proposals (GTS210-GTS223)

- **GTS210 The crops' host identities.**
  - (a) One table, `:host-ids` in `test/gate/steps.edn` (each host's commands, their version flag, the files hashed
    through `readlink -f`, a digest list such as `test/cpp/host/headers.sha256`), read by one function in
    `bin/lib/gate-run.bash`. `:gcc` moves into it.
  - (b) One bash function a host, as `:gcc`, `:cxx` (cx10), `:chez` and `:chibi` (sm9) and `:ocaml` (o8) are written.
  - *Recommended: (a)*. Eight new hosts as eight functions and eight printf lines are three merge conflicts now and four
    more later. As data, the audit can check that a host names a file that exists. The table stays out of the key, as
    `:crops` is.
- **GTS211 The crops' pins in `bin/gate --pins`.**
  - (a) Each crop's command gets one `pins --check` verb, run by `bin/gate --pins` (and the clean run's first step) and
    recorded in the clean record's map. The verbs: `bin/repr-cpp pins check` with `host check`,
    `bin/repr-ocaml corpus check`, Scheme's apk versions and boot files and whimsical's tree (SC234),
    `bin/repr-haskell corpus check` with `bin/hsi pins --check`, `bin/repr-rust pins --check` (NEW: the apks, crates
    and UI tarball), `bin/repr-python pins --check`, and llvm23's tools (NEW).
  - (b) Each step's `:pins` files alone, the content of the pin files without checking the fetched trees.
  - *Recommended: (a)*: C's way (`bin/gate --pins`, the user, 2026-11-02). The essential steps then do no pin work
    (o8's `corpus check` leaves `ocaml-read-essential`).
- **GTS212 Where the crops' corpora live.**
  - (a) One directory a crop in the main checkout's `.tmp/` (`.tmp/scheme/corpora`, `.tmp/repr-ocaml/src`,
    `.tmp/repr-haskell/corpus`, `.tmp/repr-rust`, `.tmp/repr-python`, C++'s `.tmp/c1/gcc`). Worktrees and the clean
    clone read it, each file checked against its pin at use, as sm9 does and OC164 proposes.
  - (b) Each checkout fetches its own; the clean run needs the network.
  - *Recommended: (a)*. The fetches are pinned data, not the product, and a clean run without network is reproducible.
    The pins check (GTS211) is what makes sharing safe.
- **GTS213 The three written branches onto GT8's planner.**
  - (a) Rebase `cpp-cx10`, `scheme-sm9` and `ocaml-o8` onto main before their merge after the tag. In the rebase:
    - OC161's `:prefix` and SC233's `record-ids` extension become `:id-re`;
    - each crop gets its `:crops` entry and `costs.ae`'s known set;
    - the hosts follow GTS210.
  - (b) Merge them as written and extend the planner for them.
  - *Recommended: (a)*. Main's planner already reads both record shapes: `:id-re`'s default allows leading space, and
    one group puts every id in the part.
- **GTS214 Coverage subsets for code the cover build does not reach.**
  - (a) Now: `go build -cover` on each crop's own Go program, the same method and reducer as GT8.3 (`bin/cover`,
    `tools/covsubset`). The programs: oi's driver, si's scm driver, hsi's `go/arbace/hs`, ci for C++'s and Rust's runs,
    pyi's compiled driver (py8). For the evaluated read and print namespaces, labelled proxies until each crop embeds
    (C's parse-check proxy: the oracle's node kinds; GT8's "C's read lists" decision).
  - (b) Block counters in Arbace's evaluator for evaluated namespaces: a second method.
  - (c) No subsets until each crop embeds.
  - *Recommended: (a)*. The user made the cover build the one method (GT8.3). Embedding is decided for C++ and Scheme
    at the first re-seed after the tag, and then the proxies give way.
- **GTS215 The crops in the essential tier.**
  - (a) Each crop gets one or two chains of its own, at most 2 minutes of wall warm (LLVM 1), at most 4 threads and
    3 GiB, never `:heavy`. Its cold costs are `:build` steps keyed by their own keys, run before the checks: C++'s
    lowered runtime (4-5 min), the helpers' builds (ocdump, hsdump, rsdump, pydump), si's and oi's drivers.
  - (b) The crops enter the essential tier only after it is back under 15 minutes.
  - *Recommended: (a)*. The measure is the tier's wall (GTS200 (a)) and the crops' chains are off its critical path
    (24 min today). They add *est.* 11 minutes of chain wall × 4 threads, about 45 CPU-minutes, against today's
    8.6 CPU-hours (+9%). The tier's overrun is GT8's to cut, and a crop kept out of every merge's check regresses
    unseen.
- **GTS216 The crops' full chains at night.**
  - (a) The crops' light chains (every step at most 4 GiB) run concurrently beside the serial heavy chain
    (`GATE_FULL_PARALLEL=1` by chain for them only; their `:mem-gib` summed at most 24 GiB). Light steps may raise
    their jobs at night (OCaml's AOT at 4 processes, Haskell's hsi at 8). The budget is still charged per crop as its
    serial sum (GTS201's share), with the wall reported.
  - (b) Everything serial (GTS13 (a)).
  - *Recommended: (a)*. GTS13 (a) was about the heavy steps overloading 62 GB; the crops' steps peak at 1-3 GB. The
    host has 64 cores and the night is otherwise idle.
- **GTS217 The clean run's caches of the crops' oracles.**
  - (a) Outputs of the pinned host tools reused by key from the shared store: helper dumps (GHC's, rustc's, clang's,
    CPython's), g++'s and gcc's references, rustc's std IR. The key covers the host's identity, the pins and the
    helper's sources, checked by digest. Arbace's own products (the lowered runtime, std's read for ci, forms, prints)
    are built fresh.
  - (b) Everything fresh.
  - (c) Everything by key.
  - *Recommended: (a)*. The references are not the code under check; rebuilding them adds hours (C++'s token oracle
    cold 15 min against 2 warm; GHC's STG dumps; rustc's IR) and proves nothing about Arbace. (c) would let the clean
    run skip what it exists to check.
- **GTS218 Negative controls before a step enters the gate.**
  - (a) Each crop family gets one control before its step is gated (GTS81 (a)), judged by the family's own judge:
    a file's printed output against another file's original, for read and print (OCaml, Haskell, Rust, Python, C++'s
    round trip and dg, LLVM, Scheme's read, print, ecraven and mats).
  - (b) Controls at the tag.
  - *Recommended: (a)*. A gated check with no control can pass vacuously, which is the failure GTS81 was made for.
- **GTS219 The rows' records.**
  - (a) Each crop's read and print levels keep a results file written by the whole runs (`--record-results`, CS240 (a),
    CP182 (a)), which `bin/reap` judges. The gate judges and never records.
  - (b) The known files alone.
  - *Recommended: (a)*. The matrix judges from records. Haskell, Rust and Python have none, and a known file says
    nothing of the passes.
- **GTS220 The order of entry.**
  - (a) By readiness, each crop with its REAP row:
    1. after the tag: Scheme (sm9), C++ (cx10, then CX8 and CX9), OCaml (o8);
    2. then Haskell's read and print now, hsi at he4d's merge;
    3. then Rust's read and print now, rsi at re4's merge;
    4. Python at PY6, PY8 and PY9's merge from the Mac;
    5. LLVM IR's interim step now, its row at LL6.
  - (b) All at once at the re-seed that embeds them.
  - *Recommended: (a)*. Each entry is measured before the next. (b) puts seven crops' first failures in one night.
- **GTS221 LLVM IR before LL1.**
  - (a) An interim step: repr/llvm's round trip over C++'s pinned runtime IR and the libstdcxx 15th, charged to LLVM's
    half share. The torture probes go in the clean run.
  - (b) No step until LL1-LL6.
  - *Recommended: (a)*. `llvm-read` changes the whole reader, and nothing checks it today but C++'s steps, indirectly.
- **GTS222 Measure before the shares bind.**
  - (a) Each crop's step costs come from its first two `--nightly` runs on this host. Python's are re-measured on amd64
    (all of its are the Mac VM's). `--costs` reports a crop over its share from then on.
  - (b) GT9's estimates bind at once.
  - *Recommended: (a)*. Over half of GT9's nightly figures are estimates. GTS209's acceptance is on measures.
- **GTS223 The crops' file lists.**
  - (a) Every corpus check takes `--only FILE` (ids one a line), with a judge that leaves out what a partial run did not
    run (C's `lists`, `partial-names`), and a committed universe: the results file one row a line, or the corpus's ids
    (`--record-ids`, repr/go's way).
  - (b) The regex `--only` that Haskell and Rust have, an alternation built by the runner.
  - *Recommended: (a)*. GT8 made it the rule ("the tools' lists"). Today's regexes take no list, and Haskell's and
    Rust's known files fail a partial run on an entry it did not run.

### GT9.6 The budget over the 10+1 crops

The essential column is the crop's own chains' wall, warm. The nightly column is the worst-case night, every step
running, serial. The clean column has no audit overhead. The four gated crops are given at today's measure and at GT8's
target, since compressing them is GT8's work.

| crop | essential (wall) | nightly | its share | clean | its share | status |
|---|---|---|---|---|---|---|
| Clojure | 36m serial sum (concurrent) | about 33 min today (GT8, `504ab60d`) | 32.4 | GT8's | 130 | gated |
| Java | 13m serial sum | about 258 min today | 32.4 | GT8's | 130 | gated, over |
| Go | 3m | about 75 min today | 32.4 | GT8's | 130 | gated, over |
| C | 32m serial sum | about 300 min today | 32.4 | GT8's | 130 | gated, over |
| C++ | 1.5 min measured; 3 *est.* with CX8 | 24 *est.* | 24.3 | 55 *est.* | 97 | cx10 written |
| LLVM IR | 0.3 *est.* | 2 interim, 16 at LL6 *est.* | 16.2 | 5 interim, 65 *est.* | 65 | none |
| OCaml | 1.4 measured | 35 *est.* (o8: 55 as written) | 32.4 | 55 *est.* | 130 | o8 written |
| Scheme | 1.7 measured | 23 *est.* (SM9) | 32.4 | 30 *est.* | 130 | sm9 written |
| Haskell | 1.2 *est.* | 21 *est.* | 32.4 | 50 *est.* | 130 | none |
| Rust | 1.5 *est.* | 24 *est.* | 24.3 | 170 *est.* before the lowering is embedded, 75 after | 97 | none |
| Python | 1.5 *est.* (VM) | 30 *est.* (VM) | 32.4 | 60 *est.* (VM) | 130 | none |
| **seven new, summed** | **about 11 min of chain wall, about 45 CPU-min** | **173 *est.*** (LLVM at 16) | **194** | **485 *est.*** (Rust before embedding, LLVM at 65) | **779** | |
| **the four at GT8's target** | (the tier's 32m wall today) | **130** (4 × 32.4) | 130 | **520** (4 × 130) | 520 | |
| **the shared steps** | | **36** | 36 | **144** | 144 | |
| **10+1, summed** | **essential: the tier's wall, plus about 9% of its CPU** | **339 min = 5.65 h** | **6 h** | **1,149 min = 19.2 h** | **24 h** | |

**The two conditions.**
- The sum holds only if the four gated crops meet GT8's acceptance. Today they take about 11 h a night: Java and C are
  each five to nine times their share.
- Of the new crops, OCaml's nightly is over its share (*est.* 35 against 32.4). Rust's clean run is over its share
  (*est.* 170 against 97) until CP180's embedding compiles the lowering (*est.* 75 after).

Any concurrency under GTS216 (a) lowers the nightly wall, not the charged sums.

### GT9.7 The biggest gaps

1. **Eval and AOT barely exist on main for four of the seven.**
   - C++'s are on `cpp-cx8`, 14 programs.
   - Rust's: rsi on `rust-re4`, 5 samples; its AOT costs 18 minutes a program.
   - Haskell's hsi is on `haskell-he4d`, and Haskell has no AOT at all (HE8).
   - Python's AOT and Lib/test runner are on the Mac's branches.
   - OCaml's AOT is the light level, not the compiled one (O9).
   - LLVM IR has neither (LL4-LL6).
2. **Nothing of the seven is embedded.** The cover build cannot see the evaluated namespaces, so no crop has a GTS205
   subset of its read and print code. The subsets in hand were chosen by time or by hand: OCaml's 28 and 14, Scheme's
   ecraven and mats, Haskell's 123, cx10's essential lists.
3. **No host identity or pins check on main for any of the seven.** The four on branches (`:cxx`, `:chez`, `:chibi`,
   `:ocaml`) each conflict with the others.
4. **`--only FILE` and partial judges** are missing from Haskell, Rust and Python and from C++'s round trip, lowering
   and run checks. No universe record exists for Haskell, Rust, Python or the native readers.
5. **No negative control** for most read and print families, among them OCaml, Haskell, Rust, Python, C++'s round trip
   and dg, Scheme's read and print, and LLVM.
6. **The costs are estimates.**
   - Python's were measured only on an aarch64 VM.
   - C++'s selftest, Python's scope-check, compile-check and runtime check, Haskell's helper build and the native
     readers' corpus-wide runs are unmeasured.
   - SM9's and o8's whole runs were planned, not made.
## As built: GT9 (write-ahead, branch `gt9-build`, 2026-11-05)

GT9 ("GT9: the crops' gate", on `gate-crops`, GTS210-GTS223 decided (a) by the user, 2026-11-04) built in the light tier: no
gate run, only `bin/gate --plan`, `--full --plan`, `--nightly --plan` and the gate's own light tests. Four commits on `next`
(`67031fa2`):

1. **The tooling** (`0a7e7fbb`), generic, in no key of the four crops (the runner `bin/lib/gate-run.bash`, `gate-cache.bash` and
   the planner `test/gate/plan.ae` are in every key: none of them is touched):
   - **GTS210 (a), the hosts as data.** `test/gate/steps.edn`'s `:host-ids`: a host, a vector of items `[OP ARG ...]` (`:require`,
     `:version`, `:version-any`, `:lines`, `:exe`, `:prog`, `:dir`, `:file`, `:digest-list`; `${NAME:-DEFAULT}` from the environment).
     The identity is the SHA-256 of the items' lines, `none` when a `:require` command is missing. `bin/gate`'s `gate_host_id`
     computes it; `gate_host_ids` adds to the plan's `hosts.edn` the table's hosts that a step names and `plan_inputs` does not
     write (`test/gate/crops.ae`'s `host-recipes` prints their recipes from stage 0). `bin/gate` wraps the runner's
     `plan_inputs` (every plan: `run_plan`, the audit's, the clean run's). Nine hosts: `:gcc` (the recipe of `gate_gcc_id` item for
     item, the same identity, `crops-test`), `:cxx`, `:ocaml`, `:chez`, `:chibi` (the identities of `cpp-cx10`'s `gate_cxx_id`,
     `ocaml-o8`'s `gate_ocaml_id` and `scheme-sm9`'s `gate_scheme_id`, equal on this host, checked 2026-11-05), and the new
     `:llvm`, `:ghc`, `:rustc`, `:python`. All eight crop hosts computed in 3.6 s (2 s of it `librustc_driver`'s 70 MB); on `next`
     none is computed (no step names one), so `hosts.edn` is byte for byte as before. The test fixtures
     (`audited-test`, `gate-tests-test`) take the table's hosts, so a crop's merge edits neither.
   - **GTS211 (a), the pins.** `:crop-pins`, one `[CROP "WHAT" "COMMAND"]` a line, read by `bin/gate`'s awk (the clean run's pins
     step runs before stage 0 exists; `crops-test` checks the awk reading equals `gate.crops pins`). `bin/gate --pins` runs the
     commands of the crops that have a step in `:crops` and records them in its map as `:crops [...]` (absent while none is
     gated: `--pins`' output on `next` is as before).
   - **GTS216 (a), the night's light chains.** In `bin/gate --full` and `--nightly` (not the clean run, not `--concurrent`, whose
     lanes run every chain at once; `GATE_CROPS_CONCURRENT=0` off) a `:full` chain runs beside the serial run when every step is a
     new crop's, none `:heavy`, each declares at most `:night-concurrent :max-step-gib` (4), its `:needs` stay in the chain or
     outside the full phase and no other chain needs it; admitted in order while the chains' peaks sum to at most `:max-gib` (24).
     `gate.crops concurrent` decides it (in `bin/gate`, unkeyed: the order decides no outcome); `--plan` says which chains.
   - **GT9.1, GTS215, GTS222 in `--costs`.** `:budgets :new-crops` (the seven), `:shares` (C++ and Rust 0.75, LLVM IR 0.5; the four
     and the seven sum to `:crops` 10), `:chain-s` 120 (`:chain-s-by {:llvm 60}`), `:essential-mem-gib` 3. `bin/gate --costs`
     knows the new crops, weights their shares, says "over, measuring (GTS222: K of N rows with two passes)" in place of OVER
     until each row of the crop's tier has two passes, and prints each new crop's essential chains against their limit.
   - **The GT9 rules** (`gate.crops check`, also among `--costs`' problems and checked on `steps.edn` by `crops-test`): every new
     crop's step declares `:mem-gib`; its essential checks at most 3 GiB and never `:heavy` (GTS215); every check names its negative
     control in `:controls` (GTS218: a file among the step's `:inputs`, or `{:waived "WHY"}`); `:host-ids`' ops and files,
     `:crop-pins`' crops, the shares' sum.
   - **The fragments' splice** (`gate.crops splice TABLE FRAGMENT`): a fragment's sections (`;;@ groups`, `steps`, `crops`,
     `controls`) put above `steps.edn`'s markers; a crop already in `:crops` gets the fragment's names appended to its vector.
2. **The keys commit** (`100f8e0b`; PYS30 (a), the user 2026-11-04, the merge rehearsal's §2): one list,
   `bin/lib/version.bash`'s `arbace_crop_paths` (48 `find -path` patterns: the crops' namespaces repr/{haskell, rust, ocaml,
   scheme, python, cpp, llvm} and `arbace/{scheme,python,cpp,rust}`, their Go forms `go/arbace/{oi,scm,scminterp,py,expat,pyexpat,
   hs,libm}`, OCaml's `jdk/ocaml/`, and `bin/lib/{oi,repr-cpp,cppi,rsi,hsi,si,pyi,repr-haskell,repr-rust,repr-ocaml,repr-scheme,
   repr-python,repr-llvm}`), left out by `gate_key`, `gate_rest_key`, `arbace_runtime_key`, `arbace_embedded_sources`,
   `arbace_javac_key` and `arbace_javac_rest_key`. `arbace/j2g/embed.ae`'s `excluded` gains `arbace/rust` (rsi's, not on `next`);
   `test/gate/audit.ae`'s four hosts take the list (`crop-rules`). `gate-key-crops-test` (256 checks): a new file under each of the
   48 patterns moves none of the three keys, a change to an embedded path (the runtime, jrt, ci, an embedded namespace, the JDK's
   forms) moves those that hash it, repr/java moves the javac key alone, and embed.ae and the audit name the list alike; run against
   the old `version.bash` it fails 12 checks. **What moves once** (computed on `next`'s tree, the keys' file lists before and after):
   - `gate_key` and `gate_rest_key`: their file lists are identical before and after; they move once by the bytes of
     `bin/lib/version.bash` and `bin/arbace-go` themselves. Every step on `:gate` and `:prog` reruns once (a rebuild of the
     executables, about 8 min, and the night's checks on them).
   - `arbace_runtime_key`: 1,461 → 1,424 files, `jdk/ocaml/` out (37 files, o2j's Java, no executable's): the compiled namespaces'
     key (`aot.key`) moves once, so that night's build takes the two-run path (+3 min).
   - `arbace_javac_key`: 4,990 → 4,888 files (the crops' namespaces, `jdk/ocaml/`, `bin/lib/oi`, `bin/lib/repr-cpp`): javac's tool
     rebuilds once and every step on `:javac` and `:javac-prog` reruns once.
   - Steps on stage 0 alone (C's light and full checks, Java's judgment, reap, provenance) keep their keys: `bin/gate --full --plan`
     rekeys 100 of 228 steps at the plan (the `:prog` steps whose build is pending show as unchanged and rekey once it is made).
   From then on a crop's commit under the list moves none of the three keys. Measured in the scratch merges below: with o8, sm9 and
   the crops' controls overlaid, no step on `:javac` or `:gate` changes key.
3. **The fragments** (`34ec256f`, then their fixes): `test/gate/crops/*.edn`, each for its merge plan batch, checked in a scratch
   merge (below).

### The per-crop steps (test/gate/crops/*.edn)

Each fragment is GT9.4's block made to fit the branches as they are: only verbs that exist on the branch it applies to (GT9.4's
`NEW` verbs, `--only-list`s and id records stay out, as `:clean-only` parts or not at all, until they exist), GTS213 (a)'s rebase
done in the fragment (OC161's `:prefix` and SC233's record reading become an `:id-re` of one group, ids bare as the subsets name
them), each crop's `:crops` entry, its controls, and no step's host but the table's. To apply after a batch's merges:

    arbace_tool -p test -m gate.crops splice test/gate/steps.edn test/gate/crops/CROP.edn > .tmp/steps.edn && mv .tmp/steps.edn test/gate/steps.edn

and in the merge take `next`'s side of `bin/lib/gate-run.bash` (the branches' `gate_*_id` functions are `:host-ids` entries),
of `test/gate/audited-test.bash` and `gate-tests-test.bash` (their fixtures follow the table), and of the branches' `steps.edn`
hunks but `reap`'s (its `:inputs` and `:summary` per row), which stay. `bin/gate --plan` and `--full --plan` after, then
`gate.crops check`.

| fragment | batch | essential (chain wall, warm) | nightly, worst case | share | clean | share | notes |
|---|---|---|---|---|---|---|---|
| `ocaml.edn` (o8) | 1 | 1.4 min measured (o8) | 27 *est.* (GT9's verbs: `--cmi-only`, `--no-expect`, `:subset-oi`, `--only-list`; was 48) | 32.4 | 45 *est.* | 130 | within the share with `gt9v-ocaml` |
| `scheme.edn` (sm9) | 1 | 1.7 measured | 23 *est.* (SM9) | 32.4 | 30 *est.* | 130 | ecraven and mats rotated (checked: `.sub` and a slice planned) |
| `cpp.edn` (cx8, cx9, cx10) | 1 | 1.5 measured + ci samples *est.* 1 = 2.5 | 28 *est.* (was 33: gxx-dg round trip rotated) | 24.3 | 55 *est.* | 97 | the lowering's libstdcxx 15th (rotated), the compiled runtime programs and dg's modules `:clean-only`; `cpp-runtime` a build step; over by about 4 (GTS246) |
| `llvm-rust.edn` (re4, llvm-read) | 2 | Rust 1.3 *est.* (`test --samples` about 35 s, three ci programs) | Rust 22 *est.*; LLVM 1-2 | 24.3; 16.2 | Rust 40 + rsi-aot 18 *est.*; LLVM 5 | 97; 65 | library, compiler and crates' round trips `:clean-only` until `--only-list`; LLVM's list is LL1's |
| `natives.edn` (ocaml-native, rust-native) | 3 | +10 s each *est.* | OCaml +3, Rust +1 | | | | joins the crops' chains and vectors |
| `haskell.edn` (he4d, haskell-native) | 4 | 1.2 *est.* (37 + 21 + 4 + 10 s) | 12.5 *est.* (round trips 10, hsi 2.3 at 8 jobs, heavy, its own chain) | 32.4 | 50 *est.* | 130 | |
| `cpp-native.edn` | 5 | +10 s *est.* | +2 (977 files in 101 s) | | | | |
| `python.edn` (mac/201) | P | 0.7 (VM) | 30 *est.* (VM) | 32.4 | 60 *est.* | 130 | the round trips and parse-check wait for R1's controls |

The nightly figures are worst cases (every step run); the tier is keyed (GTS202 (a)) and the crops' light chains run beside
the serial run (GTS216 (a)), so their wall is not the four crops'. Every figure but the measured is to be replaced by the first
two `--nightly` runs after the batch (GTS222 (a)): `--costs` says "measuring" until then.

**The scratch merges** (`.tmp/gt9/scratch.sh` in the worktree: a temporary worktree of `gt9-build`, the branches' changed files
overlaid (not `test/gate/`, the runner, docs, CLAUDE.md, the Makefile), the fragments spliced, `gate.crops check`, the three
plans, every key compared with `gt9-build`'s own plan, the worktree removed). Results, 2026-11-05, against `gt9-build` with the keys commit:

| scratch | branches overlaid | `gate.crops check` | plans (essential, full, nightly rows) | concurrent chains | keys of the four crops' and shared steps that change |
|---|---|---|---|---|---|
| ocaml | o8, crop-controls | 0 problems | 29, 243, 279 | ocaml-full | reap and c-judge-test (o8's `test/reap/`), and the six steps declaring `"arbace/"` (GTS241) |
| scheme | sm9, crop-controls | 0 | 29, 249, 285 | scheme-full | the same |
| cpp | cx8, cx9, cx10, crop-controls | 0 | 31, 251, ... | cpp-full | also everything on `:gate`, `:prog` and C's steps: cx9's `arbace/c/dg.ae` and `test/c/judge_test.ae` (C's own code, embedded) |
| llvmrust | cx8-10, re4, llvm-read, crop-controls | 0 | 33, 262, ... | cpp-full, llvm-full (rust-full once rsi-aot left its chain) | as cpp |
| natives | o8, cx8-10, re4, llvm-read, ocaml-native, rust-native, the controls | 0 | 38, 279, ... | ocaml-full, cpp-full, rust-full, llvm-full | as cpp |
| haskell | he4d, haskell-native, the controls | 0 | 28, ... | haskell-full | also everything on `:gate` and `:prog`: he4d's `bin/arbace-go` |
| cppnative | cx8-10, cpp-native2, the controls | 0 | 32, 251, ... | cpp-full | as cpp |
| python | mac/201-python-py7-py11 | 0 | 29, 235, ... | python-full | as ocaml (none of `:gate`'s: Python's `bin/arbace-go` hunk is not on this branch head) |
| all | every branch above | 0 | 47, 317, 355 | all seven (peaks 23 GiB of 24) | the union of the above |

Found and fixed on the way: OCaml's AOT rotations needed an `:id-re` of one group (the planner refused the subsets' bare names
against the default reading); Python's rotated steps (`pyi-check-aot-goi`, `pyi-check`) need amd64 records that batch P's night
writes (the planner refuses a missing universe), so they wait for that night; `rsi-aot` (6 GiB) left `rust-full` for a chain of its
own; the splice appends a later batch's steps to a gated crop's vector. In every scratch no step on `:javac` changes key through a
crop's files (before the keys commit, o8's overlay alone moved the javac key and every repr/java step).

### GT9's verbs (branch `gt9-verbs`, 2026-11-05)

The verbs the fragments left out or made `:clean-only`, each on a branch of its own from the crop's branch (`gt9v-CROP`; to merge with the crop's
branch, before the fragment's splice). Each was checked on samples in the light tier (stage 0 by `ARBACE_HOST_EXE`, a few files, no corpus run).

| branch (from) | verbs | checked |
|---|---|---|
| `gt9v-ocaml` (`ocaml-o8`) | `bin/repr-ocaml roundtrip --only-list FILE` (ids CORPUS/FILE as `read-results.edn` writes them; each corpus its own, one with none of them is not run; the judges leave out what was not run: compare and full judge the dumps present, the floors are not checked; refused with `--record`, `--record-results`; its failed files printed `FAILED CORPUS/FILE` for the rotation), `--cmi-only` (the helper's dump, mode :full's print and cmp, ocamlc on the originals and the prints: the tree level, the `:lines` print and its redump left out), `bin/oi judges-test --no-expect` (suite expect's whole run and judges_test's two whole-run cases, about 9 of the 9.5 minutes, left out; their `--only` cases stay), `test/ocaml/subsets.edn`'s `:subset-oi` and `:subset-roundtrip` | 6 files of stdlib with `--cmi` and `--cmi-only` (4.5 s and 2.6 s, 3 of 3 cmi equal); whiml whole: `--cmi` 100 s, `--cmi-only` 53 s; a planted known entry gives `GONE ...` and `FAILED samples/core.ml`, exit 1; `judges_test.bash` with the skip: 46 cases run, 0 FAIL, 3.2 min |
| `gt9v-cpp` (`cpp-cx10`) | `bin/repr-cpp roundtrip-corpus KEY --only-list FILE` (the key's list cut to the CORPUS/NAME ids, `roundtrip --partial`: the recorded results and the oracle's record held for those files alone, no recording; failing ids `FAIL CORPUS/NAME`), `bin/cppi lower-corpus KEY --only-list FILE` (`--recorded none`: held to the record's `:files` by name, not to the whole list; `  failing: NAME` as always), `test/cpp/subsets.edn` (`:subset-roundtrip` of gxx-dg-every-10, 57 files; `:subset-lower` of libstdcxx-every-15th, 30 files) | 4 gxx-dg files 13 s, all four levels pass, `results-missing 0`; 2 samples and 4 libstdcxx programs lowered, 4 of 4 pass (49 s of which the util library 30 s); the runtime built (198 of 198, 3.6 min) for it |
| `gt9v-scheme` (`scheme-sm9`) | `bin/repr-scheme pins check` (346 corpus files and licenses at their SHA-256 without a fetch, whimsical's tree, Chez's version and boot files, Chibi's version: `test/scheme/corpora.edn`'s `:reference` gains `:chibi` and `:boot`), `roundtrip --only-list FILE` (keys CORPUS/PATH and probe/ID as `roundtrip-results.edn`; a partial run; `FAILED KEY`) | pins 4.8 s, a wrong Chibi makes it fail (exit 1); two keys round-tripped, 1 s |
| `gt9v-llvm` (`llvm-verify3`) | `bin/repr-llvm pins check` (llvm-as, opt, lli, FileCheck, clang at 23.1.4, the pinned packages installed, `test/llvm`'s 478 probes there and its known file's ids in the list) | 0.7 s; `REPR_LLVM_BIN` wrong fails |
| `gt9v-rust` (`rust-re5`) | `bin/repr-rust test --samples` (cases 1-4 and 6-8: no rustdoc comparison, no program built and run), `roundtrip --only-list FILE` (the corpus files named, as one `--only` regex of those names alone), `pins check` (rustc, its driver library and rustdoc at `RUSTC_VERSION`; each pinned apk, crate and the UI tarball that is there at its SHA-256, the rest said, not a failure) | `test --samples` 34-42 s of 68 s, 0 FAIL; 404 pinned files at their SHA-256; two files of std round-tripped, 9 s |
| `gt9v-haskell` (`haskell-he5`) | `bin/repr-haskell roundtrip --only-list FILE` (ids PKG/FILE as `corpus list` prints them) | two modules of ghc-internal, 2 of 2 equal, 52 s (the helper's build included) |

The fragments use them (`test/gate/crops/`): OCaml's `ocaml-roundtrip` (the `:subset-roundtrip` rotation of testsuite, compiler-sources and compiler-backend on
`read-results.edn`'s ids, `--text` there, `--cmi` on stdlib and samples whole, the `.cmi` level of the others the `:clean-only` part `cmi-rest`) and
`ocaml-judges` (`tests`: `--no-expect`, nightly; `expect`: the whole, `:clean-only`); `oi-check`'s `:subset-oi` now exists (it ran whole before); C++'s
`cpp-roundtrip-dg` (gxx-dg-every-10, its own step: its universe is that results file) and `cpp-lower`'s libstdcxx part (rotated, `:clean-only`);
Rust's `rust-read-essential` on `test --samples`; the three `:crop-pins` commands exist. Planned in scratch merges (`.tmp/gt9v/scratch.sh`, the
procedure above with the `gt9v-*` branches): `gate.crops check` 0 problems for ocaml, cpp, llvmrust, scheme; the nightly plan rotates (OCaml: testsuite
243 + 211, compiler-sources and backend, oi-check.run 28 + 84; C++: gxx-dg 57 + 249); all eight fragments with every branch: 0 problems, plans of 47, 317 and 360 rows (355 before; the five slices), all seven chains beside the serial run; `crops-test` ok.

**What the costs become** (estimates, as the table above: replaced by the first two `--nightly` runs, GTS222):

| crop | nightly before | now | share | how |
|---|---|---|---|---|
| OCaml | 48 | about 27 | 32.4 | round trip 12.4 to about 5.5 (`.cmi` on stdlib and samples only, three corpora rotated), oi-check 10.1 to about 4.5 (the run corpus 28 + 84 of 556), judges 9.5 to about 4 (`--no-expect`), the AOT parts at `O2J_JOBS=4` about 6 and 3.8 |
| C++ | 33 | about 28 | 24.3 | gxx-dg round trip 8 to about 2 (its 745 oracle rejections cost nothing); the libstdcxx lowering stays out of the night (rotated, clean run only: a night's rotation is 4-5 minutes) |
| Scheme | 23 | 23 | 32.4 | unchanged, within the share |
| Rust | 22 + 1 | 22 | 24.3 | `test --samples` takes 30 seconds off the essential chain (about 1.3 min against 1.7); the library, compiler and crates round trips stay `:clean-only` |
| Haskell | 12.5 | 12.5 | 32.4 | unchanged; `--only-list` is there for a rotation |
| LLVM IR | 1-2 | 1-2 | 16.2 | unchanged; `pins check` joins `--pins` |

**Not built, and why.**
- **Coverage subsets (GTS205 (a)) for C++ and OCaml.** The rule needs a cover build that reaches the code under check. OCaml's oi driver and o2j's runtime
  are Go built with `-cover`, but repr/ocaml, o2j's front end and the converters are Arbace namespaces evaluated on stage 0, which Go's counters do not
  see; C++'s lowering and repr/cpp likewise (the proposal GTS206 (a), compiled with `-coverpkg` and run one file a process, is C's method, not built for
  them). No cover build was made (the day's rules: no builds, no corpus runs). The subsets above are by hand, labelled: every non-pass of the record, one
  file of each class, a spread (every 8th, 10th or 20th).
- **C++'s cx8 and cx9 levels** (`bin/cppi check`'s libstdcxx and dg-run parts, dg's modules): their verbs live on `cpp-cx8` and `cpp-cx9`, which are not
  ancestors of `cpp-cx10`; `--only` is there on cx8's `check`, but the records are one row a line only there (CP181 (a)), and no universe exists to rotate by.
- **Rust's library, compiler and crates round trips** and **Haskell's** rotate only with a universe of ids (one a line) and a subset: `--only-list` is built, the
  universe is not (Rust's corpora record their files as vectors on one line). Rust is already near its share.
- **`pins check` for Haskell, Python** (not asked); Rust's `pins --check` of the table's earlier spelling is `pins check`, `--check` accepted.

**Proposed (none decided)**

- **GTS246 C++'s nightly share.** About 28 minutes against 24.3 with the libstdcxx lowering in the clean run only. (a) accept until GTS222's two nights say;
  (b) run the lowering's rotation nightly (remove `:clean-only`: +4-5 minutes, 33 in all) and raise C++'s share from 0.75 to 1.0 of the four (`:shares`);
  (c) rotate cx9's dg-error (6 minutes) too, once cx9's lists are one row a line. *Recommended: (a), then (c).*
- **GTS247 Rust's and Haskell's id universes.** (a) a generated file of ids one a line per corpus (`bin/repr-rust corpus list`, `bin/repr-haskell corpus list`
  to `test/*/roundtrip-ids.edn`, regenerated by the vendoring tools) so the round trips rotate; (b) leave them whole or `:clean-only`. *Recommended: (b)
  until a share is exceeded; (a) then.*

### The night commands

Per batch, after its merges and the splice (the day's sample checks first: `bin/gate --plan`, `--full --plan`, `gate.crops
check`, `test/gate/crops-test.bash`, `test/gate/gate-key-crops-test.bash`):

    bin/gate --pins                       # the gated crops' pins verbs (GTS211), with the four's
    bin/gate --nightly                    # the crops' light chains beside the serial run (the plan names them)
    bin/gate --full --costs --last 2      # after the second night: the crops' rows measured, their shares binding (GTS222)

The keys commit's own night is a rekey of the executables, javac's tool and their steps (above), best merged with batch 1, whose
night rekeys them anyway (cx9's `arbace/c/dg.ae`, the rows' `bin/arbace-go` and `bin/goi` edits).

### Proposed (none decided)

- **GTS240 The move into the runner.** The hosts' wrapper, `gate_host_id` and the concurrent chains live in `bin/gate` so that GT9
  rekeys nothing. (a) Move them into `bin/lib/gate-run.bash` (and drop `gate_gcc_id`: `:gcc` from the table, the same identity)
  with the runner's next change that rekeys every step anyway; cost: none beyond that change. (b) Leave them in `bin/gate`; cost:
  a host's recipe code outside the keyed logic (a bug in it changes identities, which is what rekeys, but no key names the code).
  *Recommended: (a).*
- **GTS241 The steps that declare all of `arbace/`.** `java-compiled` (heavy, 22 GiB), `suite-aot-essential`, `suite-aot`, `j2g-edge`,
  `repr-clojure` and `gate-tests` declare `"arbace/"` whole, so every crop commit under the list reruns them (seen in every scratch
  merge). (a) A group `:crop-out` with the list's rules, appended to their `:inputs`, after `bin/gate --audit` of each confirms
  it reads no crop file (night, the audit's cost: those steps' runtime under strace); cost: one rekey of the six. (b) Leave them;
  cost: about 1.5 h of step seconds a night with a crop commit. *Recommended: (a), the night after the keys commit.*
- **GTS242 The waived controls.** C++'s token oracle and dg, Scheme's ecraven, mats and R7RS/SRFI suites, Rust's behaviour levels
  enter with `{:waived ...}` (no cheap crossed pair; GT9.8's "Not covered"). (a) A control each before the rotation's first full
  week (C++'s dg: CP214's pair; Scheme's ecraven and mats: a benchmark's output judged against another's reference); (b) accept
  the waivers. *Recommended: (a) for dg, ecraven and mats; (b) for the token oracle and Rust's behaviour levels.*
- **GTS243 The planner's requests.** Python's `:slice-re` (PY11-PREP's REQUEST cc463c8d) and GT9.4's `{only}`-shaped universes
  need `test/gate/plan.ae`. (a) Batch them with GTS240's runner change (one rekey); (b) one at a time. *Recommended: (a).*
- **GTS244 Pins verbs that need stage 0.** `bin/hsi pins --check` evaluates on stage 0; in the clean run's pins step (before stage
  0) it would build it. (a) The clean run runs the crops' pins after stage 0 (a second pins step, `bin/gate --pins --crops`); (b)
  require Arbace-free pins verbs. *Recommended: (a).*
- **GTS245 The hosts' cost in every plan.** A plan with every crop gated hashes the eight crop hosts (3.6 s). (a) Accept; (b) cache
  an identity by its files' sizes and mtimes. *Recommended: (a).*

## Decided (2026-11-05, the user)

GTS240-GTS245, each as recommended: the hosts wrapper and concurrency into gate-run.bash with the runner's next all-rekeying change; the six arbace/ steps narrowed by :crop-out after a night --audit; the real controls built and the two waivers accepted; the planner's requests batched with GTS240; crop pins verbs needing stage 0 run after it in the clean run; 3.6 s a plan for the hosts' identities accepted.

## Decided (2026-11-05, the user)

GTS246 (a): C++'s overshoot accepted until GTS222's first two nightly runs, then cx9's dg-error rotated; GTS247: Rust's and Haskell's round trips whole or :clean-only until a share is exceeded, then their ids files generated.

## As merged: GT9 in merge plan batch 1 (2026-11-07, branch `batch1`)

`gt9-build` and `gt9-verbs` merged after the rows (cx8-cx10, sm9, o8 with their `gt9v-*` branches) and before Python's line;
the fragments `cpp`, `scheme` and `ocaml` spliced; `gate.crops check` 0 problems. Changes to the fragments at the merge:
`cpp-c2j` and `scheme-c2j` (e6f88eb3) moved from `:shared` to `:cpp` and `:scheme` with waived controls (compile checks, as
`c-c2j`); C++'s `cpp-check-essential`, `cpp-check` and `cpp-aot` took `cppi-check`'s measured commands and parts (held to its
records: samples-runtime and the gxx-dg-run sampling), so `cpp-check`'s 8 GiB takes `cpp-full` out of the night's concurrent
chains (only `scheme-full` and `ocaml-full` run beside the serial run); the round trips' controls are `crop-controls`' three
commits for C++/LLVM, OCaml and Scheme, picked. `arbace_crop_paths` gained `bin/lib/crops/*` and pyi's lazy modules.
`mac/192-rotation-records` (SC233 (a), OC161 (a)) is not redone: the fragments read Scheme's and OCaml's records by an `:id-re`
of one group (GTS213 (a)), which covers it. `python.edn` waits for Python's records night and the planner's `:slice-re`
(GTS243 (a), with GTS240).

## As built: GTS88 (b), repr/go's controls (write-ahead, branch `go-controls`, 2026-11-07)

GTS81 (a)'s controls for repr/go's two check families, the Go crop's last missing ones (the Go crop's controls 0.25,
`bin/crops-score`); and the one path in the Go crop's records.

- **`bin/repr-go native-check`** (`test/repr/go/native-controls.edn`, one map a control: `:id`, `:subject`, `:reference`,
  `:levels`): the native read of the subject's dump judged by each level's own comparison against the helper's dump of the
  reference, which must differ: E-tree (`ps/diff` of the trees), E-ann (`same-package` of the annotated conversions),
  E-forms (`forms-diff`: the `.ae` text in modes `:lines` and `:full`). `check-job` keeps what the controls' jobs
  need (`kept`, registered from `--controls` before the run: the native tree, the helper's dump, both conversions, whether the
  job's own comparison passed); `arbace.repr.go.annotate/control-verdicts` judges after the corpora. A level whose comparison
  passes what differs prints `CONTROL FAILED` and counts as an unknown difference (exit 1); a level whose parts are missing (a
  corpus or id not in the run, `--only`, the rotation) or whose subject's own comparison did not pass is left (`CONTROL left`).
  Not in the headers' check, the records (`native-check-results.edn`), the known differences or the counts; the report gets
  `:controls`. Four pairs, `amd64` errors/io and container/list/ring, `test` helloworld/printbig, `dirtest` closure5.dir/a
  and ddd2.dir/ddd2, all pass their own comparison; their ids are `repr-go-native`'s `:rotate :always`, so each part that
  holds them judges them in every tier (`REPR_GO_NATIVE_CONTROLS` names another file).
- **`bin/repr-go roundtrip`** (`test/repr/go/roundtrip-controls.txt`, lines `KIND SUBJECT REFERENCE`): `package` and `test`
  controls in `bin/lib/repr-go/check --controls FILE`: tools/gocmp compares the subject's candidate with the original of the
  reference (a package's files staged under the reference's names in order, gocmp pairing files by name), which must fail at
  the tree level (the row prints all three levels); the subject must be in the run and pass the tree level, else left.
  `text` controls in `roundtrip --text` (`roundtrip_text_controls`): the printed file of the candidate against another file's
  original under GOROOT, `cmp` (the text level's comparison is byte for byte). A control that passes fails the run (the
  check's EXIT trap, whatever else the run decides; the text controls' status). The `--dirs` and `--tests` runs leave the
  `package` and `test` controls (their subjects are not in those corpora): no directory-test control yet.
- **Proved on samples** (`test/repr/go/controls-test.bash`, light, 16 s): native-check over `test/helloworld.go` and
  `test/printbig.go` with the real control (exit 0, `CONTROL ok`, held at tree, ann and forms) and with a fabricated one that
  crosses a program with itself (exit 1, `CONTROL FAILED`); the round trip's check over container/list and container/ring
  likewise (a real control exit 0, a package against itself exit 1); `bin/repr-go read --full --print --text` of the two
  packages with the real tree and text controls (`ok`), a fabricated text control (`FAILED`, status 1). The whole corpora's
  runs are the night's.
- **The record with a path**: `test/goi/check-aot-linux-amd64.edn`'s one row naming `/root/tamago-go/test/...` (gc's
  "label already defined at PATH", `fixedbugs/issue14006.go`) now holds `${GOROOT}/test/...`: `bin/goi`'s `no_forms_row`
  writes the Go tree's path as `${GOROOT}` in the message (`test/goi/judge-test.bash` checks it); no reader takes the message
  but the divergences classes' pattern, which stops before it.
- The change is to `arbace/repr/go/annotate.ae`, which the executables embed: the gate's key changes (all builds rerun).

## As built: GTS81 (a), Clojure's and Go's last families (branch `controls-cg`, 2026-11-08)

GTS81 (a)'s controls for the four check families `bin/crops-score` found without one on `mac/next` (5ec43f7b): Clojure's
`:controls` 0.7778 (7 of 9: "repr/clojure's one-way rules", the read cell; "repr/clojure's round trip", the print cell) and
Go's 0.7500 (6 of 8: "native-check's known differences", the read cell; "bin/repr-go roundtrip --dirs linux/amd64", the print
cell). Each is a crossed pair judged by the family's own judge, which must find the difference; a control that passes fails the
check; `test/crops/crops.edn` names each by a `:match` its file must hold. Both crops' maturity 100.

| family | controls file | pair(s) | the judge it goes through | in the step |
|---|---|---|---|---|
| repr/clojure's rules (their `:way` claims) | `test/repr/clojure/rules-controls.edn` | one a rule (5): a text the rule rewrites and which comes back, against another text | `arbace.repr.clojure.rules/round-trip` (read by the rules, printed back, byte for byte; print_test's `samples-round-trip` now asserts it too), `control-verdict`; a rule that does not rewrite its subject, or a subject that does not come back, is a vacuous control and fails too | `bin/repr-clojure check` (print_test's `deftest controls`; `REPR_CLOJURE_RULES_CONTROLS`), step `repr-clojure` |
| repr/clojure's round trip | `test/repr/clojure/roundtrip-controls.edn` | one a corpus (8): frozen set.clj/string.clj, the suite's data.clj/string.clj (three modes), the libraries' tools.reader edn.clj/tools.namespace file.clj (three modes), arbace/'s set.ae/walk.ae | `arbace.repr.clojure/control-verdict`: what comes back of the subject (`roundtrip`'s `:texts`, kept for `:keep`) against the reference's original, byte for byte with the first differing line, then `known-matches?` (run-roundtrip's judge of the known entries, factored out): an excused crossed difference fails too | `bin/repr-clojure roundtrip --controls FILE` per corpus from `bin/lib/repr-clojure/check --roundtrip` (`REPR_CLOJURE_ROUNDTRIP_CONTROLS`; under `--only` a control whose subject is not listed is left), step `repr-clojure` |
| repr/go native-check's known differences | `test/repr/go/native-controls.edn` (the four pairs list `:levels [:tree :ann :forms :known]`) | the existing four | level `:known` of `arbace.repr.go.annotate/control-verdicts`: once another level found the crossed difference, the subject's result judged by `known-difference?` (check-corpus's `known?`, factored out) against the entries a known difference of the reference would be (its dump's key, its files' keys, its package unless the subject's) | `bin/repr-go native-check`, step `repr-go-native` (the ids already in `:rotate :always`) |
| repr/go round trip `--dirs` | `test/repr/go/roundtrip-controls.txt` (kind `dirtest`) | closure5.go/ddd2.go both ways | `bin/lib/repr-go/check`'s `run_controls`: the subject's printed FILE.dir staged under the reference's FILE.dir's `.go` names in order, `gocmp -dirtest` at the tree level alone, which must fail | `bin/repr-go roundtrip --dirs amd64`, `--dirs linux/amd64` (the other runs leave them), step `repr-go` |

**Checked, light** (stage 0 of the main checkout; the suite's tree and the libraries' jars copied from the main checkout's
`.tmp/`): `bin/repr-clojure check` 20 tests, 290 assertions, 0 failures, the five rules' controls "fail as they must"; a fake
file (a rule's text against itself; a rule that does not rewrite its subject) fails the check, 2 failures. `bin/repr-clojure
check --roundtrip` (61 s, 758 MB peak): every corpus as recorded, the eight controls hold; a fake control (set.clj against
itself, `--only`) exits 1, `CONTROL FAILED`. `test/repr/clojure/judge-test.bash` (its new case `controls`: a crossed pair holds,
one that passes fails, an excused crossed difference fails, a missing subject is left, another corpus's not judged): all hold.
`bin/repr-go native-check --only` helloworld.go/printbig.go with `:known` (13 s, 729 MB): held at the four levels; with
`known-difference?` broken on purpose (it excused anything once a known map is not empty) the control failed, `passed [:known]`,
exit 1. `bin/repr-go check --goos linux --dirtests --only '^(closure5|ddd2)\.go$'` on the two directories copied as the
candidate (12 s): both dirtest controls hold (gocmp: `File.Name.Name ddd vs a`); a directory test against itself fails the
run. `test/repr/go/controls-test.bash` covers both (20 s). The corpora's whole runs are the night's `repr-clojure`,
`repr-go` and `repr-go-native`.

**Found**: `bin/repr-clojure check --roundtrip` failed on `mac/next` before this branch: arbace/'s `:outside` count 152, recorded
151; the 152nd is `genclass.ae` (clojure-cdr's CDR3, a4258506f), line 65's comment naming upstream's
`src/clj/clojure/genclass.clj`, a text read itself changes. `test/repr/clojure/roundtrip-known.edn` records 152 (measured on
`mac/next`'s tree and on 0f507e78's, the one file between them).

**Keys.** `arbace/repr/clojure.ae`, `arbace/repr/clojure/rules.ae` and `arbace/repr/go/annotate.ae` are embedded: the gate's
key moves (`87234529dd27` to `8d0f7834608c`) and javac's (`34e3a3200c4e` to `e556b7de7898`); the runtime's does not
(`6baefbe7230d`). `bin/gate --full --plan` against `mac/next`: 133 of the 221 steps with a key planned move, the rest wait on
the program hosts' builds.

### GT9.8 As built: the crops' read and print controls (GTS218 (a); branches `crop-controls`, `crop-controls-{ocaml,haskell,rust,cpp}`, 2026-11-04)

GTS218 (a)'s precondition for the read and print families of C++, LLVM IR, OCaml, Scheme, Haskell and Rust, built in the
light tier (no gate run, no heavy lock; stage 0 of the main checkout; the corpora from other worktrees' `.tmp/`). The design is
GTS81 (a)'s and "As built: GTS81 (a), the crops' controls": a control is a *crossed pair*, the subject's artifact of a level judged
by that level's own comparison against another file's original (or its helper's dump), which must differ; the tool reads its
controls file, prints `control ID fails as it must`, and a control that passes (`control passed:`: the comparison passes what
differs) or cannot be compared (`control not judged:`) fails the run; one whose files the run lacks is left. No control is a row of
a results file, a report, a known file or a count. Each is cheap: it reuses the run's own artifacts (no case, build or run of its
own), and where a level prunes its artifacts (`--prune`) the control is judged before the prune.

| family | controls file | pair | judge it goes through | levels crossed |
|---|---|---|---|---|
| C++ `bin/repr-cpp roundtrip` | `test/repr/cpp/roundtrip-controls.edn` | samples/bitfields.cpp, samples/io.cpp | `arbace.repr.cpp.rtcheck/controls`, in `judge`'s exit (`same?` of the level files) | forms again (1), normalized AST (3), g++'s and clang's objects (4), the :full print against the source (5) |
| LLVM `bin/repr-llvm roundtrip` | `test/repr/llvm/roundtrip-controls.txt` | samples/bitfields, samples/io (IR of the C++ samples) | `arbace.repr.llvm control` (`=` of forms) and the verb's `cmp` of the objects | forms, objects |
| OCaml `bin/repr-ocaml roundtrip` | `test/ocaml/roundtrip-controls.txt` | samples core.ml/ops.ml; stdlib stack.ml/queue.ml | `rt_controls`: the real `compare` (a crossed dump pair in a scratch directory, no known file), `cmp` of the :full print (`--text`) and of the `.cmi` (`--cmi`) | trees, text, cmi |
| Scheme `bin/repr-scheme roundtrip`, `check` | `test/scheme/repr-controls.edn` | racket-r6rs enums.sls, lists.sls | `roundtrip-judge` (the round trip's judgment factored out of `roundtrip-file`: A's stages against B's), `check/compare-file` against the reference's Chez dump | :full, forms, layout forms, idempotence (all four must fail); read |
| Haskell `bin/repr-haskell roundtrip` | `test/haskell/roundtrip-controls.edn` | deepseq/Control/DeepSeq.hs, pretty/src/Text/PrettyPrint/HughesPJ.hs | `judge-controls` over `compare-module`, `compare-text`, `compare-iface-module` | tree and lines (also `--layout`), interface, text |
| Rust `bin/repr-rust roundtrip` | `test/rust/roundtrip-controls.edn` | core/src/bool.rs, borrow.rs; crates core, alloc (interface); one pair a corpus for library, compiler, crates, UI | `judge-controls` over `compare-file`, `compare-text-file`, `compare-crate` | tree and lines, the pretty layout's trees, text, interface |
| OCaml `native-check` (`ocaml-native`) | `test/ocaml/native-controls.txt` | samples core.ml/ops.ml; stdlib stack.ml/queue.ml | `native.ae` `judge-controls` over `verdict` (the loop's own cond) | the dump with positions, and the layouts with `--layout` |
| Haskell `native-check` (`haskell-native`) | `test/haskell/native-controls.txt` | Shape.hs, Space.hs | `native.ae` `check-controls` over `check-one` | pragmas first (every pair differs there), then trees and forms |
| Rust `native-check` (`rust-native`) | `test/rust/native-controls.txt` | shapes.rs/constructs.rs (samples); core/src/ascii.rs, alloc/layout.rs | `native.ae` `judge-controls` over `compare-dumps`, the subject given the reference dump's configuration so that the comparison reaches the trees | tree sections |
| C++ `native-check` (`cpp-native2`) | `test/repr/cpp/native-controls.edn` | bitfields.cpp/io.cpp; decls.cpp/auto.cpp | `ncheck.ae` `judge-controls` over `differing-items` (factored out of `compare-file`) | forms item by item |

**Checked on one sample each**, the normal run passing beside it (`.tmp/` scratch of the branches; a pair of the controls file
made equal, as `subject = reference`, fails the run with `control passed`, exit 1; a name the run lacks is left):
C++ roundtrip on the 2 samples (all five levels differ; 12 s), LLVM on the same 2 IR files (3 s), OCaml `--cmi` on samples (trees and
text differ; only `effects.ml` compiles alone there, so the `.cmi` level has no pair on samples: the stdlib pair serves it, run on a
host with the tarball), Scheme `roundtrip` over all 1,364 files (95 s, 0 failing) and `check --quick` (40 s, 0 differing), Haskell
`--iface --text` on a two-package corpus of the real boot libraries (all three levels differ), Rust `--text --pretty --iface` over
std's five crates (1,074 files; every level differs; 2.5 min), and the five native-checks on their samples and lists (OCaml 8
files, Haskell the 54-module list, Rust 68 files, C++ the 9 samples). The one-pair-per-corpus rows for Rust's library, compiler,
crates and UI, and OCaml's stdlib, were chosen from the corpora's file lists and are in no known file, but no run reached them
(those corpora are not on this host): the first run on the main host confirms them.

**Not covered** (not read or print families, or no cheap crossed pair): Rust's `--run`, `--std` and `--code` (the behaviour
levels' `bin/lib/repr-rust/run-program` and `code-unit` build each program on both sides; a crossed pair needs a second build);
Scheme's `ecraven`, `mats`, `r7rs`, `srfi` (the proposals of "As built: GTS81 (a), the crops' controls"); C++'s `pp-check`,
`dg` and `runtime-build`; Python's families; OCaml's `repl-check`; the proofs `spec-check`, `test`, `tables --check`, `menhir`.

**What the merge must do.** The gate step table (`test/gate/steps.edn`, not applied) must declare each controls file an input of its
step (`:files`), as `test/goi/controls.txt` is of goi's: a control edited must rekey the check. The four `native` branches are
held: `crop-controls-{ocaml,haskell,rust,cpp}` are commits off `ocaml-native`, `haskell-native`, `rust-native` and `cpp-native2`,
touching only each branch's native-check (its `native.ae`/`ncheck.ae`, its script's call, a controls file), and apply after those
merge (`git cherry-pick`, or as a patch with `git format-patch`); `crop-controls` itself touches the round trips and merges onto
`gate-crops` or main, with a conflict only on a line of a script a held branch also edits (`bin/repr-ocaml`'s header,
`bin/repr-haskell`, `bin/repr-rust`, `bin/lib/repr-cpp/`'s drivers).

**As merged (batches 1-3, 2026-11-07).** C++/LLVM, OCaml and Scheme's round-trip controls were picked in batch 1 (Scheme's since
replaced by scheme-90's), Rust's in batch 2 (`7bf1d1e4`; rust-90's edit controls moved to `test/rust/roundtrip-edit-controls.edn`);
the four native-check controls merged as their branches (OCaml and Rust in batch 2, Haskell and C++ in batch 3, adapted to the
errors lines' and cpp-tree's scripts). Haskell's round-trip pair (`6dc54221`) was not taken: haskell-90 (batch 2) had already
built crossed-pair controls of the tree, text and interface levels in the same file, `test/haskell/roundtrip-controls.edn`, judged
by its own-verdict comparisons (`compare-forms`, `compare-text --bytes-only`, `compare-iface`): the same design, so the branch's
older pair is superseded. This section came in by `0d1ae970` picked on batch 3.

## As built: the essential memory lane (write-ahead, branch `gate-lane`, 2026-11-08)

Decided by the user on 2026-11-08: the essential gate's big steps are admitted by a memory lane, not serialized. Twice on
the nights of 2026-11-07 and 11-08, four big essential steps ran at once on the 62 GiB host (diffcheck 21 GiB, java-compiled
17, suite-aot-essential 14, programs 10, by their peaks). The night's gate runs under the big lock with `GATE_HEAVY_CMD=env`,
and those four are `:heavy :inner`, so nothing held them apart. diffcheck's j2g was OOM-killed both times, and a plain rerun
passed. GTS227 (a)'s lanes are now in every gate that runs without `--concurrent`, in a mode of their own. Not run as a gate
yet: the light rules allowed only `--plan` and the gate's own tests.

**The rule** (`bin/gate-lane`'s free mode, `GATE_LANE_MODE=free`, `lane_decide_free`; the same in `test/gate/lanes.ae`'s
`decide-free`). It depends only on the state: MemAvailable from /proc/meminfo, and each running step's process-tree RSS
counted the way the runner's sampler counts it. A = MemAvailable less `GATE_LANE_MARGIN_GIB` (2). Each running step holds
back O = max(0, its `:mem-gib` less its tree's RSS now), the memory it may still take. ROOM = A less the sum of the O. The
waiters are taken in the plan's order:
- A waiter of G GiB is admitted when G <= ROOM, which then drops by G.
- It is also admitted when nothing of the run is running and no waiter has been admitted yet. A step too big for the free
  memory then runs alone, as a serial run would run it.
- A big waiter (`GATE_LANE_BIG_GIB`, 16, or more) is also admitted when no big step runs or was admitted and G <= A.
  Small steps alone never keep the big ones waiting.
- The first big waiter that does not fit while no big step runs holds its G of ROOM back. The small steps behind it then
  drain, so it is not starved.
- A small waiter that does not fit holds nothing back. This is greedy first fit, and it never delays a big step.

So two big steps run together when their declarations fit the free memory and one at a time when they do not. While a big
step waits, one always runs, except while the small steps drain for a head big step that the free memory cannot hold even
alone. Unlike GTS227 (a)'s budget rule, which is fixed at MemTotal less 4 with one big step at a time, this rule reads the
host as it is: other processes' memory is already out of MemAvailable, and a running step's growth is held back by its
declaration.

**Where it applies.** `bin/gate` without `--concurrent` and outside the clean run sets `GATE_LANES=free` (`mem_lane`):
the builds, the essential chains, `--full`'s serial steps and the crops' chains beside them, `--nightly` and `--oracle`.
`GATE_MEM_LANE=0` turns it off, which is the behaviour before 2026-11-08. `--concurrent` keeps GTS227 (a)'s lanes. The
clean run keeps its serial run or `--concurrent`'s lanes. The variables kept through the environment scrub are
`GATE_MEM_LANE` and `GATE_LANE_MARGIN_GIB`, plus `GATE_LANE_MEMAVAIL_KIB` (MemAvailable given) only with a store of the
tests' own, as `GATE_NOW` is kept.

**The runner** (`bin/lib/gate-run.bash`'s `step`). Under `GATE_LANES=free` each step of the plan starts as
`env GATE_LANE_MODE=free ... bin/gate-lane [GATE_HEAVY_CMD] bash -c ...`. The admission comes first. Then, for a
`:heavy true` step, the heavy lock as before: `bin/heavy-lock`'s FIFO, or `env` when the caller holds the big lock.
Waiting for the lock never holds memory that a step has not taken, and the big lock is never held while the step waits for
memory. The tools of an `:inner` step lock their heavy process as before, and today's chains are unchanged. The lane's wait
goes to `NAME.lane-wait` (`GATE_LANE_WAITS`), and the summary prints "waited M for room in the memory lane" apart from the
lock's wait. `report` flags a peak that exceeds the step's `:mem-gib` by mem-check's margin (10% and 0.5 GiB): "OVER ITS
DECLARED :mem-gib N". This is a warning. `bin/gate --mem-check` and gate-tests' lanes-test hold the declarations to the
recorded peaks. `events.tsv` gains a column, MemAvailable in KiB at each wait and admission.

**A fix found on the way: the sampler.** The host's awk is busybox's. When it cannot open a file it stops, and END
does not run. The runner's sampler read `/proc/meminfo /proc/[0-9]*/stat` as files, so a process that ended between
the glob and its read lost the whole sample's step trees. In main's last gate's `mem.tsv` that was 611 of 3,848 samples:
3,848 MemAvailable lines but 3,237 "gate" lines. Both the sampler and the free mode's `used_kib` now read through
`cat`, which goes past a missing file. The lost samples mean the store's tree peaks so far (`:tree-peak-kib`, which
mem-check holds the declarations to) may be low. `:maxrss-kib`, the largest process's, is busybox time's and is
unaffected. lanes-test under strace caught this: the slower run let processes end mid-glob.

**The plan's view.** `bin/gate [--full] --plan` without `--concurrent` prints the plan, then the lanes' schedule
simulated by `decide-free`, with the free memory as it is now less the margin. Each running step's declaration is held
whole, since the simulation knows no RSS. A serial `--full` is simulated as run: its steps one chain, the crops' chains
beside it (`GATE_LANES_FULL_SERIAL`). Each schedule is printed against the two it replaces: the big steps one at a time,
which is the bound it must keep (the budget rule with no budget), and every step at once (the gate before 2026-11-08, memory
unbounded). On next `bd33e27cc` with the runner's change, so every check runs, using the main store's medians:

| run | MemAvailable less 2 | the lane | the big steps one at a time | every step at once |
|---|---|---|---|---|
| essential | 54 GiB | 0:46 | 0:53 | 0:42 |
| `--full`, serial | 54 GiB | 9:54 | 10:01 | 9:51 |

The essential walls include 0:22 of pre steps and builds: go-build's cold wall in the clean record. At a cached key that is
seconds, so the essential checks take about 24 minutes in the lane, against 31 with the big steps one at a time and 20 at
once. The 20 is the schedule that OOMs. At most 54 GiB is declared at once. At 56 GiB free, diffcheck (31) and
java-compiled (22) run together, and suite-aot-essential and programs follow as room comes back.

**What it rekeys.** `bin/lib/gate-run.bash` is in every check's logic lines (`test/gate/plan.ae`), so every check of every
tier has a new key and runs once: the essential gate's 42 checks and 1 after, and `--full`'s 311 steps. The builds are
cached by their own keys (`gate_key`, `arbace_javac_key`), which do not hold the runner, so they are not rebuilt.
`bin/gate-lane`, `test/gate/lanes.ae` and `CLAUDE.md` are in `gate-tests`' inputs, which reruns anyway.

**Tests** (`test/gate/lanes-test.bash`, 38 checks, 17 of them new, about 50 s; passes plain and under gate-reads-test's
strace):
- The free rule in both implementations on nine states: four big steps over the free memory (two admitted), two that fit
  with a small one, a small one beside a big one, a running step's RSS counted and not, the head big step over the small
  ones' hold, the head big step's reservation, a step alone over the free memory, and a greedy small step.
- Synthetic steps through `bin/gate-lane`. A blocker of the whole 13 GiB is followed by four big steps of 6 GiB (24 GiB,
  over the free 13) and a small one. b1, b2 and s1 are admitted together, then b3 and b4 in turn. Never over 13 GiB, two
  big steps at once, the small one beside them. The events carry MemAvailable, the wait lands in `GATE_LANE_WAITS`, and
  the waiter says so on stderr.
- A real process of about 200 MiB, declared 1 GiB, holds back only the rest of its declaration, read from /proc.
- The runner's `step` in the free lane: admitted, then the heavy lock (a fake that records itself) for the heavy step
  alone, `ARBACE_HEAVY_HELD=1` inside it only.
- `report`'s flag of a peak over its declaration.
- The view in the free mode on the made-up plan: g1 beside j1 at 76 GiB, wall 0:41, against 0:49 with the big steps one
  at a time.
- `bin/gate`'s default.

Also `bin/gate-tests` (below) and `bin/gate --plan` and `bin/gate --full --plan` (above).

**Proposed** (each needs the user):
- **GTS248 One lane state for the host.** Two gates at once, say in two worktrees, each see only their own reservations;
  the other's running steps count only by their RSS now. (a) The free mode's state in the main checkout's
  `.tmp/gate-lanes/`, shared like the store of passes, with each entry's order prefixed by its gate's start so that the
  earlier gate goes first. This is an hour's work, rekeys nothing but gate-tests, and the runner's state directory moves.
  (b) Keep one state per run. *Recommended: (a), after a night of the lane.*
- **GTS249 GTS227 (a)'s lanes on the free memory too.** `--concurrent` and the clean run keep a fixed budget, MemTotal
  less 4, and one big step at a time. (a) Give them the free rule. Java's levels at 48-53 GiB still run alone, since two
  never fit, but a 20 GiB step could run beside a 31. This rekeys nothing: `bin/gate-lane` and `bin/gate` are in no
  check's logic lines. (b) Keep the budget rule for the clean run's record, which is easier to compare between runs.
  *Recommended: (a) for `--full --concurrent`, (b) for the clean run until its first run in the lanes.*
- **GTS250 The night's declarations.** The four steps' declarations (31, 22, 20, 21) are the largest peaks of the clean
  runs, which have cold caches and are audited. The nights' warm peaks were 21, 17, 14 and 10. With these declarations only
  two run at once. (a) Keep them: the lane is safe by construction. (b) A `:mem-gib-warm` for the ordinary gate, taken from
  the store's passes alone and checked by mem-check like `:mem-gib`, would let three run at once: about 3 minutes less
  in the essential gate, and a second number to keep true. *Recommended: (a).*
- **GTS251 A heavy step waiting for the big lock keeps its room.** During the day a `:heavy true` step (suite-go, 14 GiB)
  admitted by the lane holds its declaration while it waits for another job's big lock. (a) Accept: the gate's own steps
  are what is delayed, and at night the gate holds the lock. (b) Take the lock first and then the lane, which holds the
  host's big lock while waiting for memory and so blocks other users. *Recommended: (a).*

**The night's commands** (main session, under the big lock as usual):
- `bin/gate` on `next` after the merge: the first gate in the lane. Expect every essential check to run, and "waited ... for
  room in the memory lane" on the big steps that follow diffcheck.
- `bin/gate --mem-check`.
- Then `.tmp/gate/lanes/events.tsv` and `.tmp/gate/mem.tsv`'s MemAvailable minimum, to confirm the margin.

## Decided (2026-11-08, the user): GTS248-GTS251

Late on 2026-11-08 the user accepted the four proposals of "As built: the essential memory lane":
- **GTS248 (a)**: one lane state for the host, in the main checkout's `.tmp/gate-lanes/`, shared by concurrent gates like the
  store of passes, each entry's order prefixed by its gate's start so that the earlier gate goes first. To be built now, as
  write-ahead, and turned on by default only after a night has proved the lane itself.
- **GTS249 (a)** for `--full --concurrent`: the free-memory rule in place of the fixed budget. **(b)** for the clean run: it
  keeps the fixed budget until its first run in the lanes.
- **GTS250 (a)**: the declarations stay the clean runs' largest peaks, with no warm second number. Nothing to build.
- **GTS251 (a)**: a `:heavy true` step that waits for another job's big lock keeps its room in the lane. Nothing to build:
  the runner already takes the lane first and the lock second.

## Decided (2026-11-08, the user, later): GTS252-GTS255

The user accepted the four proposals of "As built: GTS248, GTS249", each as recommended:
- **GTS252 (b)** now, **(a)** with the next runner change: day agents run no gates at night; the runner marks a lock-waiting
  step's entry as holding 0 when it is next changed (it rekeys every check, so it is batched). Nothing to build now.
- **GTS253 (a)**: the free rule becomes the clean run's default once the first clean run in the lanes has passed within its
  night. Waits for that run.
- **GTS254 (a)**: with GTS253 (a), the clean run shares the host's state (its `GATE_LANE_HOST_DIR` the invoking checkout's).
  Waits for the same run.
- **GTS255 (b)**: under `--concurrent` only, a big waiter must fit ROOM like every other step. Built (below).

## As built: GTS255 (b) (branch `gate-lane2`, 2026-11-08)

`bin/gate-lane`'s `lane_decide_free` and `test/gate/lanes.ae`'s `decide-free` take a strict flag. Strict drops the free rule's
third clause (a big waiter admitted when no big step runs and G <= A) and keeps the others: G <= ROOM, the alone rule and the
head big step's reservation, so the small steps ahead of it drain and it is not starved. Strict is on when `GATE_LANES=1`
(`--concurrent`, the clean run's included), off for the essential lane (`GATE_LANES=free`), where nothing changes (on there too
since 2026-12-31, the user: doc/GATE-DIET-SURVEY.md, its last section);
`GATE_LANE_STRICT=1|0` sets it by hand (the tests'). In `--plan` bin/gate passes no `GATE_LANES`, so the view takes strict
from the title `bin/gate` gives its `--concurrent` view (`GATE_LANES_TITLE`). Only `bin/gate-lane` and `lanes.ae` changed:
neither is in a key, so nothing is rekeyed. (The brief's name `GATE_LANE_MODE=free-strict` is not used: the mode is tested
for `= free` in the runner, which is in every key.)

- **The tests**: `lanes-test.bash` 50 checks, 4 new (7a): 50 GiB declared at 48.7 free, running R:3 R:3, waiting a 44 GiB
  big step and a 1 GiB one. Free rule: the big step is admitted (44 <= 48.7). Strict: nothing is admitted (ROOM 42.7, the
  big step holds its place and its reservation). Strict with a 40 GiB big step: it and the small one are admitted. Strict
  alone, 10 GiB free and a 40 GiB big step: admitted alone. Both implementations agree on each.
- **The plan**: `bin/gate --full --concurrent --plan` simulates 6:41 at 53.8 GiB free (peak declared 53 GiB), and with
  `GATE_LANE_STRICT=0` 6:48 at 51.7 GiB free: the host's free memory moved between the runs (the plan reads it live), so the
  two are not at one point. Both peaks are 53, which is the `java-interp.*` steps, each declaring 53 GiB and run alone
  (the alone rule, unchanged), not a big step beside small ones. The simulation holds declarations whole and RSS unknown, so
  it can show little of the effect; the night's `events.tsv` (declared sum at each admission) shows it.

## As built: GTS248, GTS249 (write-ahead, branch `gate-lane2` on `gate-lane`, 2026-11-08)

Not run as a gate: the light rules allowed only `--plan` and the gate's own tests. Changed: `bin/gate-lane`, `bin/gate`,
`test/gate/lanes.ae` (the view's title only) and `test/gate/lanes-test.bash`. The runner, `bin/lib/gate-run.bash`, is
unchanged from `gate-lane`, so nothing is rekeyed beyond what `gate-lane` rekeys already. These files are inputs of
`gate-tests` alone, so `gate-tests` reruns.

**GTS248 (a), the host's lane state** (`bin/gate-lane`, `bin/gate`).
- *The switch.* `GATE_LANE_SHARED=1` turns it on. The default is 0 until a night's gate has run the lane, which is the
  user's condition. Turning it on for good is one line in `bin/gate`: `"${GATE_LANE_SHARED:-0}" = 1` becomes
  `"${GATE_LANE_SHARED:-1}" = 1`, plus the matching grep in `lanes-test`'s check 8d. After that, `GATE_LANE_SHARED=0`
  gives each run its own state again, as before. The variable is kept through the gate's environment scrub. It decides
  only where the scheduler's state is kept, never what passes.
- *Where the state lives.* With the switch on, any gate whose lane uses the free rule exports
  `GATE_LANE_HOST_DIR=$(dirname STORE)/gate-lanes`: the essential memory lane, and since GTS249 (a) `--concurrent`'s lanes.
  STORE is the store of passes, so by default that is the main checkout's `.tmp/gate-lanes`. A store of the tests' own
  gets a lane directory of its own, so the gate's tests never touch the real one. `bin/gate-lane`'s free mode then keeps
  `run/`, `wait/`, `.lock` and `events.tsv` in that directory instead of `GATE_LANE_DIR`. The budget mode never reads
  `GATE_LANE_HOST_DIR`.
- *The order.* `bin/gate` also exports `GATE_LANE_GATE`, the gate's id: `%010d%07d` of its start time in seconds and its
  PID. Each entry is named `GATE-ORDER-NAME.PID`. Both rules take waiters in sorted name order, so an earlier gate's steps
  come before a later gate's, and each gate's own steps stay in plan order. An id that is not 17 digits is replaced by
  the waiter's own start time and PID.
- *The rule is unchanged.* It now sees every gate's running steps, and each of them holds back its declaration less its
  RSS, not just its RSS. "Nothing of the run runs and none was admitted" now means nothing of any gate. A step too big
  for the free memory therefore runs alone on the host, as it would serially. A later gate's head big step only holds
  back room from the waiters behind it.
- *Events.* The host's `events.tsv` gains a seventh column, the gate's id. Each run's own directory (`.tmp/gate/lanes`)
  still gets its own steps' events in the six columns of before, so a run's log is read as it was.
- *Display.* `--state` names the host's directory. A waiter's stderr line marks another gate's running steps as
  "(another gate)".
- *Not shared.* The clean run, which is a clone of its own under the big lock (GTS254 below), and the budget rule.
- *Pruning.* Entries are pruned by their process's start time, as before, so a killed gate's entries clear themselves on
  the next look.

**GTS249, the lanes' rule** (`bin/gate`). The new variable `lane_rule` records which rule the run uses:
- `free` for the essential memory lane.
- For `--concurrent` (GTS249 (a)), `free` unless `GATE_LANE_RULE=budget`. With the free rule `bin/gate` exports
  `GATE_LANE_MODE=free`. The runner's GTS227 (a) branch passes it to `bin/gate-lane` unchanged, so `--concurrent`'s steps
  are admitted against MemAvailable less `GATE_LANE_MARGIN_GIB` (2). Two big steps run together when their declarations
  fit. The rest is unchanged: the run holds the big lock once, the steps run with `ARBACE_HEAVY_HELD=1`, and nothing
  locks again.
- For the clean run (`--clean --concurrent`, GTS249 (b)), `budget` unless `GATE_LANE_RULE=free`. `clean_launch` passes
  `GATE_LANE_RULE` and `GATE_LANE_MARGIN_GIB` into the clone. The record's `:lanes` now names its rule:
  `{:rule :budget :budget-gib B :big-gib 16}` or `{:rule :free :margin-gib 2 :big-gib 16}`. Older records, which lack
  `:rule`, were budget runs.
- Any other value of `GATE_LANE_RULE` is refused with exit 2, before the environment is set up, so that the refusal reads nothing of the checkout. Checked by gate-reads-test: the first version ran `gate_env` first, which hashes the tree.
- `--plan` prints "the memory lane's rule: R; its state: S" before the simulated schedule. A free `--concurrent` plan is
  simulated by `decide-free` with the chains at once, under the title "the free memory lanes (GTS249 (a), --concurrent)".

**The plans** (light, from the worktree, against the main store's medians, on a busy host):

| plan | rule; state | free less 2 | simulated wall | the big steps one at a time | at once |
|---|---|---|---|---|---|
| `bin/gate --plan` | free; this run's | 50.7 GiB | 0:46 | 0:53 | 0:42 |
| `GATE_LANE_SHARED=1 bin/gate --plan` | free; the host's `/root/arbace/.tmp/gate-lanes` | 50.7 GiB | 0:46 | 0:53 | 0:42 |
| `bin/gate --full --concurrent --plan` | free (GTS249 (a)); this run's | 48.7 GiB | 6:22 | 6:41 | 5:33 |
| `GATE_LANE_RULE=budget bin/gate --full --concurrent --plan` | budget 58 GiB | - | 6:58 | - | - |
| `bin/gate --full --plan` (serial, the crops' chains beside) | free; this run's | 52.1 GiB | 9:54 | 10:01 | 9:51 |
| `bin/gate --full --clean --concurrent --plan` | budget 58 GiB (GTS249 (b)) | - | 7:02 | - | - |
| `GATE_LANE_RULE=free bin/gate --full --clean --concurrent --plan` | free | 52 GiB | 6:11 | 6:50 | 5:19 |

At about 49 GiB free, `--full --concurrent` on
the free rule is about 36 minutes shorter than on the fixed budget, because the budget rule never runs two big steps at
once. The free rule's declared sum reached 53 GiB at once on `--full --concurrent` and 73 on the free clean plan (GTS255). Most of the 62 unmeasured steps are the crops' newer
parts, counted at 0.

**The tests** (`test/gate/lanes-test.bash`, 46 checks, 8 of them new):
- **8a.** Entries prefixed by their gates' ids are decided earlier gate first, in both modes. Without the ids, the lower
  plan order wins.
- **8b.** Two gates on one temporary `GATE_LANE_HOST_DIR`, with 13 GiB free and two waiters of 8 GiB each. Gate A's
  blocker declares 10 GiB but holds a sleep's RSS. Gate B's step waits for the blocker, then A's later step goes first
  and B's after it. As a control, the same two gates on their own states overlap over the free memory: B's step starts
  beside A's blocker.
- **8b** also checks that the host's events carry the gates' ids, that each run's events hold its own steps alone, and
  that no state lands in the runs' directories.
- **8b** also checks the waiter's "(another gate)", and that `--state` names the host's directory and prunes the ended
  entries.
- **8c.** The runner's `GATE_LANES=1` branch with `GATE_LANE_MODE=free` is admitted by MemAvailable, with
  `ARBACE_HEAVY_HELD=1` inside.
- **8d.** `bin/gate`'s switches: shared off by default, the state beside the store, the rule's two defaults, and a third
  value refused.

`bin/gate-tests` was run whole. 35 of 36 passed. `gate-reads-test` failed, which caught 8d's first version: it read the
tree through `gate_env`. After the fix, `gate-reads-test`, which runs the whole of `bin/gate-tests` under strace, passes.

**How the night uses it.** The first night runs `gate-lane2`, which contains `gate-lane`, with the default
`GATE_LANE_SHARED=0`: one gate, its own lane state, exactly `gate-lane`'s behaviour plus `--concurrent`'s free rule.
That night proves the lane. One of the night's later gates, for example the `--full`, can then run with
`GATE_LANE_SHARED=1` to prove the host's state with one gate, which should behave the same. The default turns on the day
after.

**Proposed** (each needs the user; decided 2026-11-08, "Decided (2026-11-08, the user, later): GTS252-GTS255"):
- **GTS252 A lock-waiting step's room on the host's state.** With the state shared, GTS251 (a)'s cost is no longer the
  waiting gate's alone. A day gate's `:heavy true` step that waits for the big lock held by a night `--concurrent` run
  holds its declaration out of the night's room for as long as it waits. That can be 14 GiB for hours.
  - (a) The runner marks the entry while the step waits for the lock (bin/heavy-lock writing a file the rule reads as
    "holds 0"). This changes the runner, so it rekeys every check: batch it with the next runner change.
  - (b) Accept: day agents run no gates at night, by the rules.

  *Recommended: (b) now, (a) with the next runner change.*
- **GTS253 The clean run's rule after its first run in the lanes.** GTS249 (b)'s condition, decided by that run's record.
  - (a) Make the free rule the clean run's default once the first clean run in the lanes has passed within its night.
  - (b) Keep the budget rule for the records' comparability.

  *Recommended: (a); `GATE_LANE_RULE=free` already runs it.*
- **GTS254 The clean run in the host's state.** The clean run keeps a state of its own in its clone, so a gate beside it
  sees only its RSS.
  - (a) Once GTS253 (a) holds, share it too: its `GATE_LANE_HOST_DIR` would be the invoking checkout's.
  - (b) Keep it apart: it holds the big lock, so another gate's heavy steps wait anyway.

  *Recommended: (a) with GTS253 (a).*
- **GTS255 The free rule's big admission beside many small chains.** A big waiter is admitted when no big step runs
  and G <= A, the free memory less the margin. That test ignores what the running small steps may still take. With the
  essential lane's few chains this stays within a GiB: 51 declared at 50.7 free. With `--concurrent`'s many chains it
  does not:
  - `--full --concurrent --plan` simulates 53 GiB declared at 48.7 free.
  - `GATE_LANE_RULE=free --full --clean --concurrent --plan` simulates 73 GiB declared at 52 free (wall 6:11, against
    7:02 on the budget).

  The simulation holds every declaration whole, so the real use is lower: RSS so far, and cold peaks.
  - (a) For a big waiter, require G <= ROOM as for every other step. The head big step's reservation already drains the
    small steps ahead of it, so it is not starved. It costs the walls a little. It changes `bin/gate-lane` and
    `lanes.ae`'s `decide-free` alone, so nothing is rekeyed.
  - (b) (a) only under `--concurrent` (`GATE_LANE_MODE=free-strict`).
  - (c) Accept.

  *Recommended: (b) before GTS253 (a).*

**The night's commands** (main session, under the big lock as usual, after the merge of `gate-lane2` into `next`):
- `bin/gate` on `next`: the lane's first night, its own state, as in "As built: the essential memory lane".
- `bin/gate --mem-check`.
- Optionally `GATE_LANE_SHARED=1 bin/gate --full`: the host's state with one gate. Check
  `/root/arbace/.tmp/gate-lanes/events.tsv`: seven columns, one gate id. Check that `.tmp/gate/lanes/events.tsv` holds
  the same admissions.
- A `--full --concurrent` now uses the free rule; `GATE_LANE_RULE=budget` gives GTS227 (a)'s fixed budget.

## As built: GTS-A, a needed step of another chain waited for (branch `gate-gts`, 2026-11-13)

The user's decision of 2026-11-12. Night 12's `bin/gate --full --concurrent` reported three `haskell-lib-*` steps as "not run:
haskell-lib-check did not pass" while haskell-lib-check was still running in another chain: `run_one` checked a step's `:needs`
at once (`ok_status`, its status file) and never waited. gf-gate worked around it by giving the four steps one `:chain`.

- **The runners** (`bin/lib/gate-run.bash`): `run_queue ID STEP...` runs its steps one after the other as the runner ID, its
  queue in `LOGS/runners/ID.queue`, its PID in `ID.pid`, its end in `ID.end`. `run_chain PHASE CHAIN` is the runner
  `PHASE.CHAIN`; `bin/gate`'s serial loops are runners too (`essential.serial` in the clean run, `full.serial` beside GTS216 (a)'s
  crop chains). Every queue is written before any runner starts (`queue_chains PHASE`, `queue_write`), so no runner looks for
  a step whose runner has not started yet.
- **The wait** (`need_wait`): a needed step not done, in another runner's queue, is waited for (its `.done`, every
  `GATE_NEED_POLL` seconds, default 5), the wait in `ID.waits` ("STEP NEEDED") and `LOGS/runners/waits.log`. Then its status
  decides, as before.
- **No deadlock.** The step fails at once, its status `notrun NEEDED: WHY` and the report "not run: needs NEEDED: WHY", when:
  - the need is later in its own runner's queue ("later in its own chain");
  - its runner ended without it, or is gone without its end, a dead PID ("never run");
  - the waits make a cycle back to this runner (`need_cycle`: the needed step's runner waits at a step whose need's runner
    waits ... on a step of this runner, not done). A runner's steps run in order, so this also catches a cycle through
    the chains' order: a1 needs b2 and b1 needs a2.
  A need in no runner's queue (an earlier phase's, done; a later phase's, never started) and every need outside a runner (the
  builds, the oracle tier's loop) is decided at once, as before. `GATE_NEED_WAIT=0` restores the old behaviour; it exists
  for the test's demonstration.
- **The test**, `test/gate/needs-wait-test.bash` (seconds, run by `bin/gate-tests`), uses made-up steps through the real
  `run_one`, `run_chain` and `run_queue`:
  - night 12's case without the wait (the old failure) and with it (run after its need passed);
  - a need that fails still fails its dependant;
  - the serial runner and a chain beside it, each way;
  - a two-chain cycle, and the cycle through the order, both failing at once;
  - a need later in the step's own chain, and one of a later phase;
  - a runner ended without its step, and one killed.
- **Keys.** `bin/lib/gate-run.bash` is in every check's key (with the planner), so every check reruns once at its next
  gate. `gate_key`, the runtime key and the seed's keys do not move: `gate-run.bash` is out of `gate_key`.
- gf-gate's shared `:chain` for the haskell-lib steps stays. It is still right (they run in order on one host) and no longer
  needed for correctness.
- Considered:
  - having the planner order chains so that no need crosses one. That forbids the useful cases: a light crop chain needing
    one step of the serial run.
  - a global scheduler in place of the chains. Too large for this fix.

## As built: the CPU hosts, `:arm64` (batch B1, branch `b1-1115`, 2026-11-15)

The user (2026-11-15, with ARS94 (a) and ARS96 (a)): the steps whose reference is an arm64 CPU's own run (queue 301's a64i-goroot,
later a64i-arbace) must not pass on amd64 by a command that skips itself. Before, a64i-goroot's command was `case $(uname -m) in
aarch64|arm64) bin/a64i goroot-check ;; *) echo skipped ;; esac`: on the main host a pass recorded for a check that never ran.

- **The host.** `test/gate/steps.edn`'s `:host-ids` gains `:arm64 [[:arch "aarch64" "arm64"]]`. A recipe's `:arch NAME...` item
  (`test/gate/crops.ae`'s `ops`; `gate.crops check` requires a name) makes `bin/gate`'s `gate_host_id` print `none` unless this
  machine's CPU (`uname -m`; `GATE_HOST_ARCH` in its place, for the tests) is one of the names. On one, the identity is the hash
  of the items' lines, `arch NAME` among them. Like any `:host-ids` host, it is written into `hosts.edn` only when a step names it.
- **The planner.** `gate.plan/cpu-hosts` is the set of hosts whose recipe holds an `:arch` item. A step of any phase on one whose
  identity is `none` is `absent`, as the oracle tier's steps are where their toolchain is not (ORS1 (a)): no material, no key, no
  run, no failure, never a pass. The runner (`run_one`, `report`) handled `absent` already. A step on a host that is `none` here
  without an `:arch` item (`:gcc` on a host without gcc) is keyed and runs outside the oracle tier, as before.
- **The fixture.** The essential step `arm64-host` (`:hosts [:arm64]`) fails wherever it runs off arm64, so a planner that ran it on
  amd64 would fail the gate. It is absent on the main host and passes on an arm64 host.
- **The test.** `test/gate/arm64-host-test.bash` (in `bin/gate-tests`), 13 checks: `gate_host_id` on x86_64, aarch64 and arm64, with
  a recipe without `:arch` as its control; the planner on a made-up table, off and on arm64, both phases, with `:gcc none` and a
  plain step as its controls; the runner's absent status, report, and the absence of a recorded pass; the checkout's table. With
  the rule turned off, five checks fail, as they must.
- **Keys.** Only the steps naming `:arm64` hold its identity. `plan.ae` and `bin/gate`'s host functions are in no step's key
  (GD3's epoch stands for the planner), so the epoch is not bumped: the change alters nothing an existing step sees.

Not done here: queue 301's step (`mac/301-asm-arm64-goroot-step`) is not in this batch. When it merges, a64i-goroot declares
`:hosts [:stage0 :go :arm64]` and its command becomes `bin/a64i goroot-check` alone. a64i-arbace does the same when it is written.
A step that `:needs` an absent step still runs, because `ok_status` counts `absent` as done, as in the oracle tier. arm64's steps
each declare `:arm64` themselves.

## As built: the big lock's two slots (branch `heavy2-1123`, 2026-11-23)

The user's decision (2026-11-23): "Two slots, memory-gated". `bin/heavy-lock` keeps GTS32 (a)'s FIFO of tickets
(`LOCK.queue/TIME-PID`, holding the start time, the dead removed by the next waiter) and puts it in front of two flock
slots: slot 1 the plain flock on `big.lock` (so `flock big.lock CMD` still excludes it), slot 2 a flock on `big.lock.2`.
Each ticket has a state file beside it, `LOCK.queue/.s-TIME-PID` ("STARTTIME STATE NEED-KIB", STATE `wait`, 1 or 2,
written before the ticket; a dotfile, so the one-slot version's listing never sees it; one whose process is gone removed
by the next waiter). The first ticket in state `wait` is the head: it takes slot 1 when free, else slot 2. A job that would
run beside another (the other slot held, by a ticket or a plain flock) is admitted only when MemAvailable less 2 GiB, less
what the other holders declared and have not reached yet (their need less their process tree's RSS: a build just started
counts at its declared peak), exceeds its own need, `HEAVY_MEM_GIB` (default 24, a gate build's ~22 GiB; `all`: the host's
MemTotal, a job never run beside another); a job alone needs no memory. A head that does not fit releases the slot and
waits; no later ticket passes it. The command runs with `ARBACE_HEAVY_HELD=1` (the OOM protector's mark) and
`ARBACE_HEAVY_SLOT`, inheriting the held slot's descriptor as flock(1)'s child did; `HEAVY_LOCK_WAITS` as before.
`--queue` prints each ticket's slot or "waiting" and its need, and the plain flocks' holders without a ticket.

The gate declares its needs: a step's admission (`GATE_STEP_MEM_GIB`) is its `HEAVY_MEM_GIB` (`bin/lib/gate-run.bash`'s
`step`, also for an `:inner` step's tools), and `bin/gate --concurrent`'s whole-run hold declares `all`.

The change was deployed while six one-slot waiters were queued, so the new script reads their tickets (no state file) as
the old protocol's: an old ticket waits for every earlier ticket and then for slot 1. A new waiter after one takes slot 2
only, never slot 1 before it, and always under the memory rule (the old one will hold slot 1); an old ticket after a new
holder runs when the holder ends (slot 1 may sit idle meanwhile: transitional, until the old waiters drain). Deployed by
writing the new file beside the old one and renaming it over (the running instances keep the old inode).

Tested by `test/gate/heavy-lock-test.bash` (seconds, sleep jobs on a scratch lock, MemAvailable's stand-in
`HEAVY_LOCK_MEMAVAIL_KIB`): two jobs at once and the third waiting; a head that does not fit waiting while a later ticket
that would fit does not pass it; FIFO of five with room for one; a dead ticket and state file removed; plain flock beside a
slot-2 ticket, and waiting for a slot-1 one; and the one-slot version (`903b053e4`'s file) holding, waiting at the head, and
queued after a new holder.

## As built: N slots (branch `hl-slots-1129`, 2026-11-29)

The user (2026-11-29): "up to 8 agents and more lock slots"; the host (64 cores, 62 GB) sat at load 10 with 46 GB free
while jobs queued behind two slots. `bin/heavy-lock` takes N slots: `HEAVY_LOCK_SLOTS`, else the file `LOCK.slots`, else 2,
now read again on every look (a change reaches the waiters already queued); slot 1 is `big.lock` (plain `flock big.lock`
users still hold it), slot k `big.lock.k`. A ticket at its turn takes the lowest free slot; it runs alone, with no memory
rule, only when every other slot is free, else the memory rule holds with every other holder's unreached need counted at
its cap (state files' STATE is the slot, 1..N). Backfill is the same rule over N slots: a later ticket passes the waiting
head only when no earlier waiting ticket fits at its cap, and only beside a holder; the earlier waiters are checked again
against the room `fits()` found, after the slot is taken (a holder ending during the look let a later ticket pass a head
that then fitted). One look at a time: a flock on `LOCK.admit` covers a look from reading the queue to the state written
(without it two tickets taking two free slots at once each found the memory free of the other). The job holds its own
slot's descriptor alone (`ARBACE_HEAVY_SLOT` 1..N); `--queue` lists the tickets, then every free slot. Unchanged: one slot
with its small second slot, the one-slot version's tickets, the cgroup caps.

The transition: each ticket now writes a mark, `LOCK.queue/.v-TIME-PID`, before its state, so a ticket with a state and no
mark is the two-slot version's (the waiters queued when the file was replaced, bash keeping the old file open, and any
worktree whose `bin/heavy-lock` predates this). Such a waiter takes slot 1 or 2 alone, reads a holder of slot 3..N ahead of
it as a one-slot ticket (it then leaves slot 1), counts only slots 1 and 2's holders in its memory rule and runs alone when
those two are free: beside holders of slots 3..N it can over-admit, until the old waiters run out. The new file counts its
holders as any other and lets an earlier two-slot waiter stop a backfill only when slot 1 or 2 is free to it.

Deployed with `big.lock.slots` 4; the memory rule still gates admission, and the user's memory watchdog stays on. Tested by
`test/gate/heavy-lock-test.bash`'s cases 9-14 (the earlier cases unchanged, at two slots): three jobs at once at three
slots; four at once at four, each holding its slot's descriptor alone, and `--queue`'s free slots; a head held out by slot
3's holder's unreached need with slot 4 free, a later ticket backfilling into slot 4; backfill at three slots past a head
that fits only raw; FIFO with room for one beside two holders; a two-slot waiter (`f9374cfdf`'s file) passed into slot 3,
then run in slot 1. Each fails on `f9374cfdf`'s file (`HEAVY_LOCK_TEST_HL`).

## As built: --only needed (2026-12-20)

The user, 2026-12-20: "find all the redundant or unnecessary tests that can be dropped without real cons, then shorten the path towards
the tag". `changed` goes by what a step *declares*: one line of a shared script, a record or a declaration corrected selects steps that
never open it, and a step that passed with an undeclared read was run again for its declaration alone. `bin/gate --full --clean
--concurrent --tag TAG --only needed` goes by what each step *read* in the run it passed at, which the clean run's audit has kept:

- **Selected**: a step that did not pass at the base; whose command, environment, `:uses`, outputs, rotated list, pin, epoch or
  toolchain host differs; that read, ran or hashed a file of the checkout whose content is not that run's, listed a directory a file came
  to or left, or loaded a namespace that changed; with no path log, whose material changed. Closed over `:uses` both ways, as before.
- **Stands**, the reason in `only-checks.tsv` and in the record's `:stands`: every other step, at its run. A program host that differs
  is no reason by itself: its namespaces are judged by what the step loaded, its other sources by what its build opened.
- **The audit judged again**: a pass whose only fault was its audit stands when `gate.audit`, on its kept path log against this
  checkout's declarations, is ok; the record keeps `:audit-was` and `:audit-rejudged`, the commit.
- **The accept table**, `test/gate/clean-accept.edn`: steps that opened changed files and stand all the same, each with its files and the
  reason, reviewed by hand. A file more than the entry's and the step runs; an entry, step or file that holds nothing up is an error.
- **The lanes** with `--only`: the steps not selected are done before the lanes start. Two big steps at once: `GATE_LANE_BIG_GIB=30`
  under the budget rule (the steps of 30 GiB or more one at a time, the rest while their declarations fit the budget).
- **A step absent on the host** (`arm64-host`, `a64i-goroot` on amd64) fails the merged record no more than a whole run's.

What the rule does not see: a product an earlier step left in `.tmp/` for a later one outside `:uses` (a later step may find it missing
and fail, never pass wrongly), and a file that is not there when a step asks for it, unless it came since. The record still means: every
step passed in a fresh clone with empty caches, audited, and nothing it read has changed since but what the table names.
`test/gate/clean-only-test.bash` holds every rule beside its control.

## As built: the memory floor (branch `gate-mem-1217`, 2026-12-17; the user's rulings of 2026-12-15)

The cause. This VM's MemTotal and MemAvailable follow its host's auto-balloon governor (`nr_balloon_pages` in
/proc/vmstat): on 2026-12-15 MemTotal went 56 → 40 → 32 → 28 GiB within a run. GG5's second clean run capped its group
at MemTotal less 2 GiB, a watcher moving the cap with the balloon, and `javad-build` was killed at 12:14 UTC by a cap of
about 27 GiB against its 40 declared; `bin/gate`'s own budget was likewise MemTotal less 4 (`GATE_MEM_RESERVE_GIB`),
`bin/gate-lane`'s too, and `bin/heavy-lock`'s `HEAVY_MEM_GIB=all` MemTotal. The host now keeps a RAM floor of 56 GiB for
the VM (`ram_floor_mib`, deployed 18:04 UTC with a restart), the only memory guaranteed; the third run pinned its cap at
54 GiB and `GATE_MEM_BUDGET_GIB=52` by hand (`.tmp/gg3/run-gg5.bash`).

**One number** (ruling 1). `bin/lib/mem-floor.bash` holds it: `mem_floor_gib` 56 (`ARBACE_MEM_FLOOR_GIB` for another host:
the Mac, a test), `mem_budget_gib` the floor less 4, 52 (`GATE_MEM_BUDGET_GIB` when given), `mem_all_gib` the floor less 2,
54. `bin/gate` computes the budget from it for every run and plan and exports it (the lanes', the clean run's, handed to the
clone whatever its mode, and the planner's refusal below); `bin/gate-lane`'s default budget is the library's;
`bin/heavy-lock`'s `all` is 54 GiB (its cap of its own: GM-1 (b), below). `GATE_MEM_RESERVE_GIB` is gone. The clean record's `:host` names the floor and the budget
beside `:mem-kib`, the MemTotal seen at the end (a record of the balloon's state, never a size).

Live memory still read, each deciding only whether to wait now or logging: `bin/heavy-lock`'s admission of a job beside
other holders and its backfill (MemAvailable less 2 GiB less the holders' unreached need), `bin/gate-lane`'s free mode (the
essential memory lane and `--concurrent`'s free rule: MemAvailable less the margin), the sampler's `mem.tsv` and the
summary's lowest MemAvailable, `--plan`'s simulation of the free rule, the record's `:mem-kib`, `bin/night`'s opening line,
and the tools' own GOMEMLIMIT defaults (`bin/lib/repr-rust/gomem.bash`, `bin/rust-front`: a quarter of MemAvailable within
1800-4500 MiB, capped by `bin/gate-policy mem` at the step's admission under the gate). A balloon that shrinks makes them
wait or start smaller; none of them sizes a cap or a budget. `test/gate/mem-floor-test.bash` holds it: the library's
figures and overrides, `bin/gate-lane`'s budget, `bin/heavy-lock`'s `all` on a scratch lock (54 GiB whatever MemTotal is),
and a scan of `bin/gate`, `bin/gate-lane`, `bin/heavy-lock` and `bin/lib/gate-run.bash` in which every MemTotal and
MemAvailable read is one of the classes above (its control: a copy of `bin/gate-lane` with the old budget is found).

**`all` capped by the lock** (the user's ruling GM-1 (b) of 2026-12-17). `bin/heavy-lock` holds a job of `HEAVY_MEM_GIB=all`
(`bin/gate --concurrent`'s whole run, the clean run's among them) in a cgroup of its own, `arbace-lock/TICKET` as every
capped job's, with `memory.max` exactly `mem_all_gib` (the floor less 2, 54 GiB; never a percentage of it), `memory.oom.group`
0 (a process past the cap is killed by the kernel, never the whole job: a clean run's step fails and the run goes on) and
`pids.max` `HEAVY_LOCK_ALL_PIDS` (40000; `+pids` enabled in `arbace-lock`'s subtree). That is what `.tmp/gg3/run-gg5.bash`'s
own group `arbace-capped/gg5` did around GG5's clean runs, now unnecessary: a clean run is `bin/gate --full --clean
--concurrent`, the lock its group. It refuses an `all` job (status 2, before its ticket) on a host whose MemTotal is below
the cap (`HEAVY_LOCK_MEMTOTAL_KIB`, its stand-in): a check whether to start, never a size (`run-gg5.bash` refused below 56;
the cap is the figure that matters, and a guest at the floor shows a MemTotal a little below 56, its kernel's reserve);
without the controllers (`HEAVY_LOCK_CGROUP=0`, another host) it runs uncapped and says so. A counted `oom_kill` or a
`pids.events` max is reported at the end, the job's status kept. `all` still runs alone, now explicitly (a mark
`LOCK.queue/.a-TICKET` beside the state, whose format stays the older versions'): its ticket is never admitted beside a
holder, and no ticket beside a holder of `all`, whatever the memory (before, with no cgroup, the 100% rule let 54 GiB fit
beside a small holder on a host with 56 GiB available). The other jobs' groups are as before (125% of the declaration,
`oom.group` 1). The tools inside take no lock (`ARBACE_HEAVY_HELD=1`) and so make no group: the lanes' run stays in the cap.
`HEAVY_LOCK_CGROUP_ROOT` names the cgroup root (default `/sys/fs/cgroup`) for the tests. `test/gate/heavy-lock-test.bash`'s
case 15 holds it on a fake root (plain files): 54 GiB exactly, `oom.group` 0, `pids.max` 40000, `+pids` in the parent; 18 GiB
at a floor of 20 and `HEAVY_LOCK_ALL_PIDS` 500; a faked `oom_kill` reported, the job's status kept; refused at a MemTotal of
53 GiB; uncapped with a word at `HEAVY_LOCK_CGROUP=0`; a 24 GiB job's group as before; `all` alone both ways with 100 GiB
available (the control, `HEAVY_LOCK_TEST_OLD_ALL` naming the version before, runs it beside both ways); and on the real
kernel, at a floor of 3, a 2 GiB process killed in a 1 GiB cap while the job's shell goes on. The test's cgroups (cases 2b,
8, 12 and 15) are its own since: a parent `/sys/fs/cgroup/arbace-lock-test-PID` (`+memory +pids`, removed at its end), never
the host's `arbace-lock/` where the live jobs' groups are.

**Refusal at plan time** (ruling 2). The planner (`test/gate/plan.ae`'s `over-budget`, with the budget `bin/gate` exports)
refuses a step whose decision lets it run (run, after, build, always) and whose `:mem-gib` exceeds the budget: `gate plan:
REFUSED: N step(s) ...` and a `REFUSED  NAME: declares :mem-gib G GiB (test/gate/steps.edn), over the budget of B GiB
(decision D)` line each, exit 1, no `plan.tsv`, so `bin/gate` stops with "no plan" before its first step (the second
clean run spent 355 min before the step that could not fit). A step skipped on its pass is not refused (it does not run);
the planner called without `GATE_MEM_BUDGET_GIB` (its tests) refuses nothing. The refusal reads the declaration, not the
admission: a step admitted above the budget by 1.1 x an old pass's peak (the larger of the two, GDS13 (a)) still runs,
alone when nothing else fits, as before. `gate.plan budget-check ROOT` checks the whole table, every step and part with
`GATE_ALL_PARTS=1` and each parted step's own figure, as a clean run plans them (each one runs).

The declarations over the budget, corrected first (the evidence in each step's comment):

| step | was | now | evidence |
|---|---|---|---|
| `java-compiled` | 58 | 41 | j2g's `GOMEMLIMIT` 36GiB (`bin/j2g`, the user 2026-12-10) plus 5 GiB, the least that keeps j2g's limit (`bin/j2g` caps it at the declaration less 5); 35.8 GiB in GG5's third clean run (`240e8b5ee`), 35.6-36.0 in the store's five passes since 2026-12-11 (19.7 in arbace-reaps-4-crops-v1's record, under j2g's 20GiB then). Three passes of 2026-11-17..20 reached 44.6-52.0 GiB (tree peaks, none since): the planner admits it by 1.1 x 52.0 until the store's prune drops them |
| `java-interp` (the step's own; its parts declare 3-16) | 53 | 16 | the parts' largest, jdk-run's 16 (15.8 GiB in the store's passes; 0.9-6.3 in the third clean run); the whole level's 47.7 GiB of arbace-reaps-3-crops-v2 (one process then) passed over by `test/gate/mem-since.edn`'s new entry (the parts in place by `59f546ada`) |

`test/gate/admit-test.bash` holds it: at a budget of 8 a step declaring 8 is admitted; at 7.5 it is refused, named with its
declaration and the budget, no `plan.tsv`, a 2 GiB step beside it not named; skipped on its pass it is not refused; no
budget, nothing refused; `test/gate/steps.edn` within the default budget, all 594 steps and parts; its control, the table
with the two old figures put back, refused at 52 naming exactly those two. `test/gate/lanes-test.bash`'s mem-check holds the
new figures to the committed clean records.

**Resumable failed clean runs** (ruling 3). What existed: GT7's fix round, `bin/gate --clean --tag TAG --only
STEP,...|failed|changed`, reruns steps against the record `test/gate/clean-TAG.edn` and merges (each step's `:run`, an index
of `:runs`); a check that fails does not stop a clean run, which writes its record (`:status :failed`) at its end. What was
missing: a run that stopped before its end (a build or a pre-step failed: `bin/gate` exits at once; the plan refused;
`--only`'s selection refused; a signal) wrote no record, so its passes were lost (GG5's second run: 11 passed steps, no
record, no `--only`). Now the inner gate's EXIT trap (beside the sampler's end) calls `clean_stop`: when the record is not
written yet it writes it, `:status :failed`, `:stopped "the run stopped (exit N | by a signal) before its end, DATE; the
steps not in :steps never ran"`, each step so far with its outcome (a measure a step did not leave is `nil`, where the
record had an empty value that misread the map), and under `--only` merges it into the base as the normal end does
(`clean_write`, called once from either place; `gate.clean merge` carries a run's `:stopped` into its `:runs` entry). The
launcher copies it to `test/gate/clean-TAG.edn` as before and names the next step, `bin/gate [--full] --clean --tag TAG
--only failed`, which stays the user's word. That selection is unchanged: the steps that did not pass clean with their
audit ok and those the record lacks (every step after the stop), closed over `:uses`, the builds the selected checks need
made fresh in the new clone (a build is never resumed: the clone is fresh), every other check skipped on its clean pass
and the run refused when one of them changed since; the merged record names the run each pass came from (`:run`). A
SIGKILL (the cgroup's OOM killer on the gate's shell, the host's reboot) still leaves no record. `test/gate/clean-resume-test.bash`
runs `bin/gate`'s clean-record block (between its markers) and its EXIT trap on fabricated logs: a run stopped by a signal
after c0 passed and c1 failed (its record :failed and :stopped, c2 absent, missing measures nil; the control: the old trap
writes nothing), `--only failed` on it (c1 and c2 with their builds rerun, c0 skipped; c0 changed since: refused), the
rerun's normal end merged (:passed, c0 at run 0, the rest at run 1, run 0 :stopped), and a stopped `--only` run merged too.

**A failed build does not end a clean run** (the user's ruling GM-3 (b) of 2026-12-17). Before, `bin/gate`'s builds loop (every
`:kind :build` step, in the plan's order, before the checks: go-build, javac-tool, javad-build, cpp-runtime, cpp-ppref,
pyi-aot-runtime) exited at the first failed build, and ruling 3's trap wrote a record with every check missing, so `--only
failed` reran the whole table. Now, in the clean run (`GATE_CLEAN_INNER`; the ordinary gate still stops at once, where a
fast failure is the point), the loop says `the clean run goes on past NAME` and goes on: the later builds, then every phase's
checks, as planned. What ties a step to a build is the plan's NEEDS column (`:needs` and the producers of its `:uses`):
`run_one`'s need check, the one that already held a failed check's consumers, writes `notrun NAME` for a step whose need did
not pass, a build behind a build too (javad-build behind javac-tool), and the steps behind those in turn. The record names
it: a `:not-run` step carries `:behind "NAME"`, the step it waited on. The checks that need nothing that failed run and are
recorded as ever. The second plan (GT5's, after the builds) keeps the first one when it fails past a failed build (the
clean run reruns every check; its keys only name the passes) and stops the run otherwise, as before. Stage 0 and the other
pre-steps still end the run (the planner and every tool run on stage 0). `--only failed` on such a record selects the
`:not-run` checks with the builds they need, and since GM-3 (b) `gate.clean`'s builds are closed over the builds' own
`:needs` (before, a selection whose checks needed javad-build alone made javad-build and declared javac-tool `none`, so that
javad-build was not run behind it; `--only c3` in the test, with the old `clean.ae`: `none b2`, `run b3`). Ties by `:hosts`
alone are not followed: in the tiers a clean run runs, every step on `:gate`, `:prog`, `:javac`, `:javac-prog` or `:javad`
declares the build in its `:needs` closure; the five that do not (`j2g-edge-jvm`, `javac-edge-jvm`, `javac-classes`,
`oracle-go-jvm`, `repr-java-suite-jvm`) are the oracle tier's. `test/gate/clean-resume-test.bash` 6-8 runs the builds block
(between its markers) with the runner library's `run_one`, `report` and `step` on a fabricated plan: b2 fails, b3 a build
on b2, c0 and c2 on b1, c1 on b2, c3 on b3: c0 and c2 run and pass, b3 and c1 `:not-run :behind "b2"`, c3 behind b3, the
record `:failed` and not `:stopped`; the control, the loop as it was, stops at b2 with no check run; `--only failed` on that
record makes b2 and b3 (not b1) and reruns c1 and c3 alone; `--only c3` makes b2 with b3.

**The review of 2026-12-17** (`.tmp/keep/REVIEW-tools-1217.md` in the main checkout, G1-G3 and two older items). (G1) A
signal to the clean run's whole process group (TERM from a supervisor, HUP when a session drops) killed the launcher, the
outer `bin/gate` running `inner gate | tee`, with no trap: the inner gate's stop record never reached
`test/gate/clean-TAG.edn` nor its logs `SHA.logs`, and under HUP the inner trap died of SIGPIPE writing to the dead tee.
Now `clean_inner_run` (the clean-record block): the launcher notes TERM, HUP and INT (bash runs its trap once the pipeline
ends) and goes on to its copies; tee ignores the three and SIGPIPE; `clean_stop` ignores SIGPIPE (the record written
first). A run so stopped copies its record and logs but publishes nothing (`clean_may_publish`, the user's ruling of
2026-12-17: its passes, rotation runs and executables stay in the kept clone). (G2) A stopped `--only` run that reran a producer merged its new pass and kept the base pass of a consumer it had
not reached, so the merge could say `:passed` with that consumer never run against the new output. `gate.clean merge` now
reads the run's plan (`clean_write` passes its logs): a base pass the run did not rerun whose `:uses` name a producer it ran
(to a pass or a failure) becomes `:not-run` at this run with `:stale {:passed-at RUN :producers [P]}`, and `--only failed`
reruns it. (G3) An `ARBACE_MEM_FLOOR_GIB` that is not a whole number (`28G`, `28.5`) printed the default 56 with status 0
through `mem_budget_gib` and `mem_all_gib`; both fail now (also under `GATE_MEM_BUDGET_GIB`), and `bin/gate` (before
anything), `bin/gate-lane` and heavy-lock's `all` refuse with status 2. The older items: a clean run stopped by a signal to
the inner gate's PID alone left its background chains and their steps running (the big lock's slot and tee's pipe held);
`clean_stop` now sends TERM to the inner gate's living descendants. heavy-lock's `exit 143` trap skipped the removal of the
job's cgroup; the signal is now noted and the group removed before 143. Tests: `clean-resume-test.bash` 9 (TERM, HUP and
INT to a stand-in inner gate's group: the launcher goes on and copies; the old pipeline copies nothing), 10 (the chains;
control without the kill), 11 (the stale consumer; control: the merge without the plan says `:passed`);
`mem-floor-test.bash` (six checks); `heavy-lock-test.bash` 16 (TERM and HUP on a fake root; `HEAVY_LOCK_TEST_OLD_SIG`, the
version before, leaves the group; `HEAVY_LOCK_TEST_CGROUP=0` makes no cgroup of the test's own). `bin/gate-tests` sets
`HEAVY_LOCK_TEST_CGROUP=0` only when another holder of the host's big lock is active (the user's ruling of 2026-12-17), found
read-only from the lock's tickets: a ticket whose state names a slot and whose process lives at its start time, the run's own
ancestors left out; a caller's value stands (`test/gate/heavy-holders-test.bash`).

## As built: --steps (branch `gate-steps-1223`, 2026-12-23)

`bin/gate --steps NAME,...` runs the named steps with what they need and records each pass, so that a check run by hand
before the final proofs is not run again by them. Before it a hand run (`bin/heavy-lock CMD`) left no pass, and a pass came
only from a whole gate. Which steps run is its one choice; the rest is the gate's.

- **A name** is a step, a part (`NAME.PART`), a parted step (all its parts), a weekly step or a build; an oracle step with
  `--oracle`, and only such with it. The needs are followed through `:needs` and `:uses`' producers; a needed step that the store
  skips needs nothing in its turn, as in a whole gate.
- **The plan** is a `--weekly` one, made by the same planner, so its keys are those of `--full`, `--weekly` and `--nightly`'s whole
  steps. Two choices of what runs are off for that one call, `GATE_SUBSUME` (a named essential step runs though a full one covers
  it) and `GATE_CANARY`; no key holds either and no step sees them.
- **The run** is the runner's: the pre-steps, stage 0, the builds, the second plan, the memory lane, the big-job lock, the disk
  floor, the ENOSPC rule, the outputs, the judgment. It is not audited, as no gate but the clean run and `--audit` is. Its logs are in
  `.tmp/gate-steps`. A whole gate and a `--steps` share one lock, `.tmp/gate-run.lock`: the second in a checkout is refused. The store is
  not pruned at its end.
- **Refused, status 2, before anything runs**: a name the plan has not; a step absent here (another CPU's host, a missing toolchain, a
  pin not made); a pre-step; a tree that is not HEAD's commit, an untracked file and an ignored one outside `.tmp`, `target` and `.claude`
  too, since the planner keys every file it finds, and one git is told not to look at (assume-unchanged, skip-worktree); a variable the
  tree's code reads and no key holds, which a whole gate drops and says (a run asked for with `J2G_CORE=1` must not record a pass of a
  step that ran without it); a declared one that no selected step declares; a `GATE_HEAVY_CMD` other than bin/heavy-lock, but over a
  test's own store (`true` made a heavy step run nothing), which a whole gate refuses too.
- **No pass**: a step that failed; one behind a need that did not pass; one deferred for the disk (the run is INCOMPLETE, status 3); one
  during which any file of the tree, or HEAD, changed (and, as in every gate, its inputs: below). Every step's line at the end says `pass NAME at KEY`
  or `no pass NAME: WHY`; a step that passed and whose pass is not in the store fails the run, where a whole gate warns.
  A step over the memory budget is refused by the plan; there is no deferral for memory (the lane waits).
- Its last line is `== gate --steps passed`, never `== gate passed`: it is not a gate of the commit.

**What a clean run takes from the store: nothing, before and after this.** `--clean` runs in a clone with an empty store of its own and
reads no pass (`rerun=1`); it publishes its passes, marked `:clean`, into the shared store. `--clean --only` takes steps from the
committed record `test/gate/clean-TAG.edn` and its runs' logs, never from the store. So a `--steps` pass spares work to `--full`,
`--weekly` and the essential gate, not to a clean run. That a clean run should take it is not ruled, and is not built.

**The store, in every gate.** A pass is recorded only when the step's inputs are what the plan keyed: the same digests, none changed and put
back meanwhile (a ctime later than the step's start, `NAME.start`; so a test must copy the checkout's files, not hard-link them, a link moving
the ctime), none added under its rules (`plan/NAME.rules`), no pin absent in the plan there now. A pass's kept output has a digest (`:out-sha256`),
read by the planner and again when it is restored; a record without it, or without its log's, is no pass. A step that ends with status 0 and
whose log has no line of its `:summary` fails (status 65): it did not say what it judged. The bytes of stage 0 and of Go's own tools are held to
their digests at the gate's start (bin/lib/seed-go.bash's `seed_go_exes_whole` and `seed_go_tools_check`, when the checkout has them).

**The environment.** A step starts from an empty one, `env -i`, with

- the names of one written list, `step_env_names` in bin/lib/gate-run.bash: who and where (`HOME`, `PATH`, `TMPDIR`, `USER`, `TERM`), the locale and
  zone fixed (`LANG=C.UTF-8`, `TZ=UTC`, no `LC_*`), what the gate itself sets for it (its executables, its lock, the pins);
- the names it declares in `:env`, whose values its key holds;
- nothing else. The proxies and `SSL_CERT_*` go to the pins' and stage 0's fetches alone; a step that fetches would declare them.

The gate itself starts again the same way, with the names it judges. What the caller had set and no step gets is said in a line. The search for
the names our code reads (`gate_env_read`) decides that line, and `--steps`' refusal, never what a step sees. Before this a scrub dropped names: first
listed families, 1,041 of the 1,715 names the tree reads being in none (`CORE_OCAML_FIBERS`, `GOAMD64`, ...), then every name found in the code, which
still let through `BASH_ENV`, exported functions, `LD_PRELOAD`, `MAKEFLAGS` and what only jdk/ reads.

**A test has a step.** `test/gate/elsewhere-test.bash` (in gate-tests) fails for a `*-test.bash` outside test/gate/ that no step's command names and that has no
row in `test/gate/elsewhere.txt`, and runs the short ones itself; those of a minute or more are weekly steps: `c2j-tests`, `core-resume`, `c-musl-lock`,
`goi-retry`, `repr-go-controls`, `java-runner`, `mliri-aot-cache`. One stays by hand, `test/python/aot-lock-test.bash`, which removes the checkout's own
extracted CPython. On 2026-12-23 no step ran 29 of them. Run again, six failed: `rv64i-go-check-lock` counted two runs where go-check makes four, `judge-parse` and
`java/audited` judged records that had moved on, `gcref` (a pipe into `grep -q`) and `mlir/aot-cache` (the first file `find` gives) were at fault now and then, all cured;
`java/runner` fails seven of its ten fixtures on stage 0 ("not an object of a class made at run time") and passes all ten on a gate's build of 5259424ce3
(2026-12-20), so its weekly step runs it on the gate's executable.

**The builds' keys** (branch `gate-steps-keys-1223`: it moves every executable's key by its files' own bytes, so it lands just before a run that
builds anyway). `J2G_CORE=all bin/arbace-go --gate-build` by hand kept its executable at the key the next gate takes: `gate_key` hashes files, and
the switch was in none of them. Now the one who builds asks `arbace_switched` (`bin/lib/version.bash`) for the key: the plain one when no switch is set, a hash with
the switches' values otherwise. The one who looks an executable up asks for the plain key as before, and so never takes one built under a switch. Seven places keep a
build: the gate's build, its cover build, the fixpoint's G1, javac's tool twice, a program, the compiled namespaces (c2j's switches alone, since j2g's do not reach them).
`first_env_vars` is the same list now, `J2G_CORE` in it. javac's tool's key also gets `arbace_core_key`, which only `gate_key` held. The kept classes of j2g
(`ARBACE_J2G_CLASSES`, off by default) are not used under `J2G_CORE` or `J2G_SOURCES`, which their keys do not name. `switches-test` holds the lists to the 138 names the build's code reads.

Tests: `test/gate/steps-test.bash` runs the whole `bin/gate` in a made-up repository (its own store, Go root and table, stand-ins for the
builds), a control for each refusal above, and mutants of `bin/gate`, each caught by its control. `test/bin/switches-test.bash`, the full gate's step
`switches`, holds the written list, with the declared names, to every name the steps' commands use, bin/ requires and the gate exports.

## As built: the light tests in the essential gate (branch `gate-light-1223`, 2026-12-23)

Approved by the user, 2026-12-23. `gate-tests-light` (`bin/gate-tests --light test/core/kernel/run-judging-test.bash`) is an essential step, a chain of
its own: the tests of `test/gate/` marked `# gate-tests: light`, which plant a fault before the core's and the crops' own judges
and scripts (`fail-open-*` but ci's and cpp-dg's, `judge-audit`, `control-lists`, `core-kernel-help`), and run-judging-test, until then the
full step core-run-judging. `gate-tests` runs `--but-light`, so each runs in one step; by hand `bin/gate-tests` runs them all.
Measured on 2026-12-23 at a load of 33 on 64 cores, under the lock: 134 s with four at once, 5 min 14 s one after another; its largest process 1.22 GiB.
`core-cures-test` was proposed with them and stays in `gate-tests`: alone it takes more than a minute (82 s).

**A test's names lie in its step's inputs.** `test/gate/test-inputs-test.bash` (in `gate-tests`) reads each test that a step runs, those of `test/gate/`, the
rows `here` and `untraced` of `test/gate/elsewhere.txt` and every `*-test.bash` a step's command names, for the paths of the checkout in its text,
and asks the planner whether the step declares each: a rule (`test/gate/test-inputs.ae`, which says what it does not see), not a list, its
exceptions with their reasons in `test/gate/test-inputs-exceptions.edn`. On its first run five steps besides `gate-tests` lacked a path: `switches`
(`jdk/`), `pipefail-grep-llvm-rust` (`bin/lib/core/named.bash`), `repr-clojure` (`bin/lib/arbace2026.bash`), `c2j-tests` (`go/arbace/jrt/`,
`test/core/c2j-core.edn`), `java-runner` (`bin/lib/repr-java/host.bash`, `bin/lib/java26.bash`); `gate-tests` lacked `test/core/bound/` and
`test/diffcheck/known.edn`. `bin/go-whim test`, which no step ran, is `test/gate/go-whim-test.bash`.

## As built: the planner follows `source` (branch `planner-source-1224`, 2026-12-24; as recommended, not the user's ruling)

A step's key held the files its `:inputs` name, not what its scripts source: a shared library no input named changed under
an old pass (by plans before and after a changed line, `bin/lib/atomic-build.bash` left 590 of 697 such steps unmoved;
fail-open-4-1224). Now every step's key also takes in the files its shell scripts source, transitively (`test/gate/sourced.ae`,
read by the planner and by `bin/gate --audit`), as `file` lines, so `--why` names the library that changed.

- Read from the text: a path written out (after `$root` or another variable), one beside the script (`$(dirname ...)`,
  `${BASH_SOURCE%/*}`), one through a variable or a `for` loop of the same file, a written directory with an unknown name.
- Anything else must be listed in `test/gate/source-judged.edn`, with its reason and what it does source, else the plan is
  refused by script, argument and step. 36 were judged when the rule came, 34 of them in tests.
- `bin/lib/gate-run.bash` and `bin/lib/gate-cache.bash` are left to the epoch, as before.
- Not seen: a script run (not sourced) as a program of its own is still the inputs' business, and `bin/gate --audit`'s.
- Cost: about 2 s of a plan's time on a loaded host (`--full`, 567 checks, load 60 of 64 CPUs).
- **The price.** A change to `bin/lib/root-guard.bash` or `tmpdir.bash` now makes all 567 checks of a `--full` plan run
  again, `host.bash` 566, `tools.bash` 565. From the cut (2026-12-14) to 2026-12-24 `git log` has 4 commits of
  `tmpdir.bash`, 2 of `tools.bash`, 1 each of `host.bash` and `root-guard.bash` (the trim's own commit among them);
  of the other shared libraries `version.bash` 16, `program.bash` 7, `atomic-build.bash` 3.
