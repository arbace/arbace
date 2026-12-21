# Journal

An append-only log of important decisions and actions, oldest first. Never edit past entries; add
a new entry to correct or supersede one. The goal is that the progress could be recreated from this
log.

This journal starts over at the cut (the great-great milestone, doc/GREAT-GREAT-SURVEY.md, GGS18 (a)): this repository began
with no history. Everything before it is arbace-2026's (https://github.com/arbace/arbace-2026): its journal at the tag
`arbace-2026-final` (2026-12-08 to the cut), then the journals at its milestone tags `arbace-reaps-15-crops-v1` (2026-11-07 to
12-08), `arbace-reaps-4-crops-v1`, `arbace-reaps-3-crops-v2`, `arbace-reaps-3-crops-v1`, `arbace-interprets-go1.27.1-v1` and
`arbace-inside-itself-v1`, and on the frozen branches `arbace-for-golang` and `arbace-for-java-26` (doc/AGENDA.md, "History").

## 2026-12-14: the cut, this repository from arbace-2026's `arbace-2026-final`, and the trim (GG4)

**What.** The fresh repository arbace/arbace, after GG3's freeze (the final tag on arbace-2026's last main commit) and the user's
rename of the old repository to arbace/arbace-2026 (doc/GREAT-GREAT-SURVEY.md §1, §8; GGS1-GGS24 all ruled (a) by the user,
2026-12-09, with the corrections of queue 654 and the rulings F3 (a), F4 (a) of 2026-12-10).

- **arbace-2026**: https://github.com/arbace/arbace-2026, the whole history. Its final tag `arbace-2026-final` (GG3, GGS2 (a))
  is commit `f24b1345a3526401bb435204737429e77f9d41b3`, tree `955ca43229fb95baf7f20da1b4c025ac796c6215`.
- **The root** `3fc09232b8965f5c268b101e36567ce56a37487b`: `git commit-tree 955ca43229fb95baf7f20da1b4c025ac796c6215` with no parent (§1.2), so its tree object is the final tag's, byte for
  byte. Checked: `git rev-parse 3fc09232b8965f5c268b101e36567ce56a37487b^{tree}` is `955ca43229fb95baf7f20da1b4c025ac796c6215`, and `git log -1 --format=%P 3fc09232b8965f5c268b101e36567ce56a37487b` is empty. Anyone can
  check it in a clone of this repository with one shallow fetch of the tag:
  `git fetch --depth 1 https://github.com/arbace/arbace-2026.git tag arbace-2026-final`, then compare
  `git rev-parse "$(git rev-list --max-parents=0 HEAD)^{tree}"` with `git rev-parse 'arbace-2026-final^{tree}'`.
- **The trim**: the root's one child, the commit this entry is part of (a commit cannot name its own id: `git rev-list --reverse
  3fc09232b8965f5c268b101e36567ce56a37487b..HEAD | head -1` names it). Its diff against the root is every removal and every forced edit below
  (`git diff --stat 3fc09232b8965f5c268b101e36567ce56a37487b TRIM`).
- **The rule for old SHAs**: a commit SHA cited in a kept document, record or code comment names an arbace-2026 commit. Read it
  at https://github.com/arbace/arbace-2026/commit/SHA, or `bin/arbace-2026 show SHA:PATH` (GGS10 (a)). A cited path this tree
  lacks is listed in doc/ARBACE-2026.md (a document) or is one of the box's (same file). The kept tree cites old commits about
  3,700 times in `doc/`, 300 in records and 61 in code comments (the survey's §1.3, an estimate): none is rewritten.

**The milestone's tag: the user's amendment (2026-12-13).** GGS2 (a) named the fresh repository's first tag, on the proved trim
commit, `arbace-great-great-v1`. The user amended it on 2026-12-13: the tag is **`arbace-reaps-18-crops-v1`**, on the commit GG5
proves (the clean run cloned from GitHub, §7), in place of `arbace-great-great-v1`; arbace-2026's own tag stays
`arbace-2026-final`, at GG3. The survey's ruled text is left as written (GGS2 still reads `arbace-great-great-v1`); this entry
and the documents the trim writes (CLAUDE.md, README.md, doc/AGENDA.md) name `arbace-reaps-18-crops-v1`.

**The removals** (GGS13 (a): §4.2 whole, measured against the root; `git diff --stat
--diff-filter=D`), 488 files and 2,485,241 bytes of blobs, by top-level directory:

| Directory | Files | Bytes | What |
|---|---:|---:|---|
| `tamago/` | 297 | 882,536 | `tamago/goos/`: TamaGo's `goos` module as Go forms, the guest's board |
| `box/` | 151 | 787,757 | the monitor, the launcher, the board, the test guests, purego (`box/go/`, 146), `box/mac/` (4), `box/README.md`; its 7 arm64 `.s` moved, below |
| `doc/` | 11 | 524,243 | the box's surveys (go/BOX-SURVEY, go/HOST-VM-SURVEY, go/KERNEL-USER-SURVEY, go/PROCESS-SPEC), the UI's (IOS-REPL-SURVEY), and the uncited histories (GO-FORMS-REPL-SURVEY, REPR-HASKELL-SURVEY, classes/COMPILER-NOTES, classes/NATIVE-ATTR, cpp/CC1PLUS-SURVEY, go/MARMOT-SURVEY) |
| `bin/` | 8 | 123,174 | `bin/box-{arm64-vm,convert,mac-bundle,rebuild,smoke,suite,tools,vendor}` |
| `test/` | 8 | 62,037 | `test/arbace-box-results.edn`, `test/oracle/known-go-box-amd64.edn`, `test/goi/box.txt`, `test/goi/check-box-{amd64,arm64,known,known-arm64}.edn`, `test/box-build/hello/main.go` |
| `overlay/` | 2 | 34,208 | `overlay/go/syscall.ae` and `overlay/go/syscall/fs_tamago.ae` (TamaGo's file system patched for the guests; the package's only file) |
| `go/` | 4 | 32,471 | `go/arbace/jrt/{hostbox,netbox,spawn,management}_tamago.ae` (jrt for `GOOS=tamago`) |
| `arbace/` | 3 | 31,981 | `arbace/box/{elf,print,rebuild}.ae` (the box's rebuild; embedded, required by no kept namespace) |
| `tools/` | 4 | 6,834 | `tools/chrootrun`, `tools/elfsyms` |

Moved, not removed: the box's seven arm64 assembly files (`box/go/arbace/box/{board/boot_arm64.s, guest/cmd/bare/bare_arm64.s,
purego/sys_arm64.s, purego/sys_unix_arm64.s, purego/zcallback_arm64.s, purego/internal/fakecgo/{asm,trampolines}_arm64.s}`) to
`test/asm/corpora/a64-box/` with the same relative paths, so the corpus `:a64-box`'s ids and arm64's REAP rows are unchanged
(`bin/repr-asm --arch arm64 roundtrip a64-box`: 7 files, 7 pass).

**The forced edits.**

- `bin/arbace-go`: `--build --box`, `--smoke --box`, `--box` and their functions (`box_build`, `box_append`, `box_smoke`,
  `box_key`), the `ARBACE_BOX_*` lines of the header, the source of `bin/lib/box-overlay.bash` (no caller left in it).
- `bin/goi`: `check --box` (with `--arch` and `--bundle`), `box_run`, `box_input`, the box's branches of `check_one`, `check_dir`,
  `check_err_gc`, `controls_of` and `check`; `check_divergences` loses its BOX argument (`test/goi/judge-test.bash` follows);
  `test/goi/divergences.ae` judges linux/amd64's reference alone; `test/goi/divergences.edn` loses the box-only classes
  `:arch-constraint` and `:box-console`.
- `go/arbace/jrt.ae`: the four `_tamago` files out of the package's `:files` and loads; jrt's comments name them as
  arbace-2026's (`programhost`, `store`, `spawn`, `thread`, `tls`, `vm`, `natives`, `net_linux`; `arbace/j2g/jrt.ae`,
  `arbace/lang/Compiler.ae`, `overlay/go/runtime/arbace_local.ae` likewise).
- `test/gate/steps.edn`: `repr-go-native` loses its clean-only parts `goos-amd64`, `goos-arm64`, `box` and `purego`;
  `asm-arm64-essential`'s input `"box/"` dropped (the moved corpus is under `:asm`'s `test/asm/`), in
  `test/gate/crops/asm.edn` too; the `claude-md` step reads doc/LAYOUT.md, doc/ARBACE-2026.md and doc/ALPINE.md.
  `test/gate/loads.edn`: the three removed namespaces out of every closure. `test/gate/caches.edn`: the row `.tmp/box*` (owner
  `bin/box-*`) removed.
- `bin/repr-go` and `bin/lib/repr-go/native-corpus`: the corpora `box` and `purego` (they printed `box/` with `bin/box-vendor`).
  `goos-amd64` and `goos-arm64` stay in the tool (they read Go's module cache by `bin/tamago-vendor`'s pins, not `tamago/goos/`).
- `test/asm/corpora.edn`: `:a64-box`'s `:dir` is `test/asm/corpora/a64-box`; `bin/repr-asm`'s header says so.
- The Makefile: the box's 13 targets (`box`, `box-smoke`, `box-oracle`, `box-suite`, `box-goi`, `box-tools`, `box-rebuild`,
  `box-convert`, `mac-bundle`, `mac-bundle-convert`, `arm64-vm-check`, `arm64-vm-goi`, `box-vendor-verify`), out of `.PHONY`
  and `VERIFY` too; `tamago-verify`'s line says it is entangled.
- LICENSE.md: go-whim's box entry narrowed to the two moved go-whim files, purego's to its five moved `.s`; `overlay/go/syscall`'s,
  `tamago/goos/`'s and the box distribution's entries and "TamaGo's goos module" text removed.
- `bin/lib/fresh.bash`: `arbace_guest_key_fresh` (the box's guest image key; no caller left) removed, its header updated.
- `bin/lib/arbace2026.bash` (queue 654's correction, §2.3, §3.2): the fourth place `https://github.com/arbace/arbace` dropped,
  the header's paragraph with it, and the pin `arbace-2026-final f24b1345a3526401bb435204737429e77f9d41b3 955ca43229fb95baf7f20da1b4c025ac796c6215` added.
- Comments naming removed scripts: `bin/gate`, `bin/jrt`, `bin/lib/{store,tls}-checks.bash`, `bin/x509roots-vendor`,
  `x509roots/README.md`, `tools/tlsserver/main.go`, `test/arbace-go-rlwrap.py`. `test/crops/independence.edn`'s two evidence
  strings that quoted CLAUDE.md name doc/LAYOUT.md (the sentences moved; no score reads them).
- Links: README.md, doc/ARBACE.md, doc/G2C-SURVEY.md, doc/STANDALONE-SURVEY.md and doc/VENDOR-NOTES.md's
  `github.com/arbace/arbace/{blob,tree}/...` links name arbace-2026 (§1.3: the redirect stops once this repository holds the
  name). The release URLs stay: the seed's asset is published again here (§2.3), and the frozen jar's places
  (`test/oracle/frozen-jar.url`) list arbace-2026's release too.

**Kept, as ruled.** The entangled box (GGS14 (a), §4.3), recorded in CLAUDE.md as "entangled, deferred" with the rule that no new
code depends on `arbace.box.*` or `tamago/` beyond it: `tamago/goroot/`, `tamago/cmd/`, the store and spawn, `arbace.box.plan`,
`arbace.box.convert` with `bin/tamago-vendor` and `bin/toolchain-vendor`, `bin/lib/box-overlay.bash`, `tools/goplan`,
doc/go/BOX-NOTES.md; and `arbace/box/build.ae`, which §4.2 listed as leaving but `arbace.box.convert` requires. Their texts name
parts that left (`bin/tamago-vendor`'s goos module and `check`, `bin/toolchain-vendor check`'s tool guests, `plan-check`'s
`bin/box-vendor print`, `box-overlay.bash`'s `overlay/go/syscall.ae`): dead until the box's resolution, left unchanged by GGS14.
The harnesses in no gate step (GGS15 (a)). The clean records of arbace-2026's milestones in `test/gate/` (no code reads them;
§4.4 lists them as leaving, unruled). `test/repr/go/native-check-results.edn`'s `box` and `purego` rows (Go's read cell's record;
they go at its next `bin/reap record-native-check`, so no REAP row moves in the trim).

**The documents** (GGS16 (a), GGS17 (a), GGS18 (a); §5). A document stays when code, a record, CLAUDE.md, README, the agenda's open
work cites it, or it is a vendoring record; measured on this tree (149 Markdown documents but alliin's record): the 4 box and UI
surveys and 7 cited by nothing left, listed with their URLs in the new doc/ARBACE-2026.md. CLAUDE.md is the contract of §5.2,
151 lines (it was 882), its layout and history moved to doc/LAYOUT.md, which says it is a reference and not binding;
`test/docs/claude-md-test.bash` holds the contract's rules and counts and the reference's lists against the code, with 17
negative controls (8 on CLAUDE.md, 9 on doc/LAYOUT.md). The journal starts over with this entry; the agenda is rewritten;
README says where the history is and drops "Arbace in the box" to a paragraph.

**Checks on the trim** (light, no gate: the user's rule of 2026-12-14, no redundant tests; GG5 runs everything): `bin/markers-check`,
`make check-makefile`, `test/docs/claude-md-test.bash`, `bin/records-check` (0 problems), `gate.crops check` (0 problems) and
`test/goi/judge-test.bash` pass; `bin/reap` (72 of 72 cells) and `bin/crops-score --judge --strict` (18 crops, 0 problems) print the
same at the final tag and after the trim, byte for byte.

**Next**: GG5, the proof (§7, shortened by §7.2): `bin/gate --full --clean --from https://github.com/arbace/arbace.git`, the one whole
run, on the commit it proves the tag `arbace-reaps-18-crops-v1`. GG6 after.

**Alternatives** (the survey's §9, each ruled (a)): the root already trimmed (GGS1 (c): loses the byte-for-byte root); the trim in
two commits (GGS1 (b): the first would not pass alone); only the unkeyed part of the box (GGS13 (b): saves the key move, which the
proof's fresh build pays anyway); the stricter document rule (GGS16 (b)); CLAUDE.md unchanged or its detail left in arbace-2026
alone (GGS17 (b), (c)).

## 2026-12-14: the clean run's pinned inputs, checked as its clone will check them

**What.** GG3's rehearsal found that `bin/gate --pins`, the clean run's first step, failed in a clone of its own. Run again here as the
clean run runs it (a clone with no shared objects under `.tmp/gate-clean/`, its environment, an empty `.tmp/`): two faults.

- **The platform.** Since the own platform (JOP3 (a), 2026-12) it is no input from outside: the `javac-tool` step builds it from
  jdk26u's sources and holds it to `jdk/javac/platform.sha256`. The clean run checks its pins before any build, so it would have
  stopped there. `bin/gate`'s `clean_pins` now says that it is not built yet; a platform that is there and is not the pin's still
  fails. The builds run before every check, so no check meets a missing platform.
- **Inputs never fetched on this host:** JavaScript's corpora `typescript-cases`, `typescript-baselines` and `typescript-go`, and
  Unicode 17.0.0's files (`bin/repr-js corpus fetch ID`, `bin/jsi ucd fetch`; all as pinned). Nothing to change in the tree.

The rehearsal's other two failures (`bin/repr-asm corpus check`, `bin/repr-mlir corpus check`) were of its clone's place: under
`.tmp/gate-clean/` both find the main checkout's corpora.

**Checked.** Every line of `bin/gate --pins` in such a clone holds; JavaScript's was run by itself after the fetch.

## 2026-12-14: GG4 done: the repository published, this host and the server moved to it

**What**, on the user's approval of each outward step:

- **GitHub.** `main` pushed to the empty https://github.com/arbace/arbace: the root `3fc09232b`, the trim `e45db5107`, the pins' fix
  `fe11a04dd`; one pack of 120 MB (§4.5 estimated 100). The seed published again as the release `seed-c8aea390`, with the command
  `bin/seed --publish-commands` prints and the same asset as arbace-2026's. The frozen jar was not: `test/oracle/frozen-jar.url`
  lists arbace-2026's release.
- **Checked in a fresh clone of GitHub:** one root, whose tree is `955ca4322`, equal to the tree of `arbace-2026-final` fetched from
  arbace-2026 by one shallow fetch; the seed's asset as pinned; `bin/arbace-2026 fetch` and `check` of the final tag by pin;
  `bin/seed --check`, `bin/markers-check`.
- **This host** (GGS19 (a)): `origin` is the fresh repository; the remote `arbace-2026` the old one, its tags not fetched; `/root/arbace`
  and `.tmp/` stay, `main` and `next` on the new history. The old local branches and tags are there until GG6, so nothing is pushed
  with `--tags` or `--follow-tags` until then.
- **The bare repository the Mac works with** (GGS20 (a)): `main` (it was `f24b1345a`) and `next` (it was `2e9583def`) replaced once by
  `fe11a04dd`, the one exception to never forcing; both old heads are ancestors of `arbace-2026-final`. Its work branches are as they
  were. The Mac's session was told how to move its clone.

**Next**: GG5, whose extent the user decides (doc/AGENDA.md).

## 2026-12-15: GG5's first clean run stopped at its second build; the fixes, found without another run

**The run** (the user's approval of 2026-12-14, the subsets: `GATE_CLEAN_ROTATION=0`): `bin/gate --full --clean --concurrent --from
https://github.com/arbace/arbace.git --tag arbace-reaps-18-crops-v1` on `a9dadc1c9`, from 20:24 UTC. The pins, makefile, markers,
seed, stage 0 and the plan (501 steps: 4 always, 6 builds, 443 checks, 46 after them, 2 absent) passed. `go-build` built (91 min
under strace, 634 min of CPU, peak 35.3 GiB), its audit one undeclared read. `javac-tool` failed after 65 min: the first own
platform built from the committed pack in a clean clone matched its pin in all 68 compiled modules but one line. A build that fails
ends the run with no record (`bin/gate`), so no `--only` can follow it: the next run is a whole one. 190 min. The logs are in
`.tmp/gate-clean/a9dadc1c9df21fc4e50bae0af1f967f87551c931.logs/`, and the clone is kept beside them.

**The platform.** The pin's line `gensrc/jdk.hotspot.agent` is the empty listing's: that module generates no `.java` file
(sa.properties alone), the pack holds `.java` files alone, so tar never made its directory, while the pin was written from the
generated sources themselves. `own_gensrc_unpack` (test/javac-platform/own.bash) makes a directory for each of the build's 16
generated modules; `test/gate/javac-platform-test.bash` checks the pin's lines against the sources packed, with tar alone as the
control. Built cold again in the kept clone (572 s): the platform's `pin.sha256` and the ct.sym (11076142 bytes) are the pins'.

**The audit's gaps.** A step's audit runs only in the clean run, and the planner skips a step that passed at its key; a read that
nobody declared moves no key, so nothing read for the first time since the last clean audit (2026-11-07) had been looked at. Found
here, each of which fails its step's audit (a passed step whose audit fails is no pass, so it would have taken another round):

- **The builds' own traces**: `go-build`'s from the run, and the other five built cold again in the kept clone with the gate's own
  runner and audit (`bin/lib/gate-run.bash`'s `step` and `audit_compare`), each alone under the big lock. `bin/gate-policy` (go-build
  and javac-tool; environment only, in no key by design: an implicit file of the audit, as `bin/heavy-lock` is);
  `scheme/psyntax/psyntax.pp.ae` (javac-tool: a cold build's first tool, the host that compiles repr/java's reader, is j2g's program
  without `--embed`, so it holds si's generated resource); `bin/repr-java` (javac-tool: the own ct.sym's read of
  CreateSymbols.java); `arbace/lang/RT.ae` (cpp-runtime: `bin/cppi rt_closure` reads RT.toolSource's prefixes); and the check
  `pyi-aot-runtime`'s command runs (one sample against the goldens: `test/python/`, `arbace/repr/python/`, `bin/build-go`; 176
  files; cold, `bin/repr-go` too), which its declaration, the runtime alone, did not cover.
- **The oracle toolchains' pins** (the user's ruling of 2026-12-10), which the crops' scripts read when they start: each step's
  declaration (gate.audit's own functions) against the pins its command's scripts read (strace of each pin library's `*_pin_path`).
  202 steps read GCC's pin undeclared, 206 `bin/lib/crops/apk-pin.bash`, 26 LLVM's, a few Python's, Scheme's, rustc's, RISC-V's
  and GHC's. New groups `:apk-pin`, `:gcc-pin` and `:llvm-pin`, joined to the crops' groups and to six steps' own lists.
- **The libraries a crop's script sources at its top level**, read whenever it runs: each step's command, its scripts and their
  top-level sources closed over, written as a made-up trace and judged by gate.audit in the kept clone, all 479 steps. 103 failed,
  on 12 files: go-whim's resolver `bin/lib/crops/gowhim.bash` (2026-12-10; `bin/repr-c`, `bin/repr-ocaml` and `bin/repr-scheme`: 78
  steps), `bin/lib/heavy.bash`, `bin/lib/repr-c/sysroot.bash`, `tools/pydump/records.bash`, `test/oracle-records/oracle.bash` and
  `cpp.bash`, `test/javac-platform/`, `bin/lib/limit.bash`, `bin/lib/repr-java/platform.bash` and `bin/repr-mlir`. Each declared
  where its script is: the groups `:c`, `:scheme`, `:ocaml`, `:ocaml-capi`, `:hsi`, `:rsi`, `:rust`, `:pyi` and `:wai`, and seven
  steps' own lists.

Afterwards every build's trace and all 479 made-up traces pass gate.audit. Not covered this way: a read behind a function (a
library sourced on one path, a data file), and the checks' own verdicts; only a whole run tests those.

**Measured**, cold, under strace, each alone: `cpp-runtime` 133 min (7.2 h of CPU, 8.8 GiB in one process); `javad-build` 26 min
(4.3 h of CPU, 34.6 GiB); `cpp-ppref` 1 s (the main checkout's shared cache, by design); `pyi-aot-runtime` 22 min (6.5 GiB in one process, 7.4 GiB
anonymous in its cgroup: the 6 GiB it declared was killed at heavy-lock's 7 GiB cap, now 9; one attempt's trace aborted in its Go
build, `ptrace(PTRACE_LISTEN): I/O error`, which `bin/gate` reruns, twice at most). The builds run one after
another, so a whole run spends about 5.5 hours on them before its first check.

**Alternatives.** `--only` after the fix (impossible: the failed build left no record); `:audit-known` entries for the gaps (each
is a real input: a change to one would pass at a stale key); `bin/lib/` whole in `:lib-tools` (every key would move with every
library, which GTS23 (a) ruled out); every check run cold by hand now (that is the clean run itself, and the user's rule is one
whole run).

**Next**: the fixes (branch `gg5-fix-1214`, on our own server) go to GitHub's main and a whole clean run starts, both on the user's
word.

## 2026-12-15: the core's plan, and its first step beside the clean run

The user asked for doc/CORE-SURVEY.md to be read thoroughly and made into an executable plan, and remembered its first step as
light enough to start beside GG5's clean run. It is: CR0, the semantic inventory (CRS22 (a)), needs no build and no lock.

**The plan**: doc/core/PLAN.md, on branch `core-1215` (from main `240e8b5ee`).

- Seven rules every stage keeps. The two new ones beside the survey's invariants: each stage records its bounds, time and peak memory
  against the crop's present machine, with GG5's clean record as the baselines (the user's challenge of 2026-12-13); and core work
  stays on branches until the tag `arbace-reaps-18-crops-v1`.
- CR0 in five steps:
  - CR0.1-CR0.3 in the main session: the axes and the candidate core operations; the inventory's format and its check, with negative
    controls; a pilot on Scheme, C and WebAssembly.
  - CR0.4: the other fifteen crops, by agents in three batches.
  - CR0.5: the report.
- The check reads each crop's heads from the crop's own table or SPEC section (its "universe"), so completeness is not the
  inventory's own claim.
- Four measurements the survey left open (§8): M1 the lowered representations' sizes; M2 goi on cf2g's output; M3 go-whim's graph
  over Arbace's namespaces; M4 the baselines. They run after the clean run.
- The open questions in four batches, D1-D4, each brought to the user before the stage that needs it. CRS24 is overtaken (MLIR and
  JavaScript were built as today's crops) and is not asked again.

**Alternatives**:

- Nothing until the tag (the agenda's order). The user chose to start the light step now.
- Starting with CR1, the kernel. Without the inventory its operations would be chosen from the survey's estimates, and D1 would have
  no evidence.
- All eighteen crops by agents at once. The pilot comes first, because a vocabulary fixed before three crops have tried it would be
  revised in fifteen files instead of three; and the week's allowance (55% used at 34% elapsed) argues for batches.

## 2026-12-15: CR0 done on the branch: eighteen inventories and the report

The user said "Go on" with CR0 beside the clean run, the week's allowance now 144% over two subscriptions, shared with the Mac, until
2026-12-19 21:00 UTC.

**The pilot** (CR0.3, the main session): Scheme, WebAssembly and C, 11 levels, 1,344 heads; seven candidates added (140). Findings in
doc/core/PLAN.md §2.3.

**CR0.4**, the other fifteen crops: ten agents, each in its own worktree and branch from `core-1215`, pushed to `mac`, each writing one
inventory, one block of proposals at the end of `candidates.edn` and its universes' files in the gate step's inputs:

- Sonnet, medium: Go, LLVM IR, the JVM's class files, MLIR (batch 1); the three assembly crops together, Python (batch 2).
- Opus, medium: Clojure with Java, C++, Rust, JavaScript, OCaml, Haskell (batch 3, started as slots freed; up to six agents at once).

The main session reviewed each report, merged each branch into `core-1215` (the conflicts in `steps.edn` and `candidates.edn` resolved
as unions by `.tmp/cr0/union.py`, scratch) and reran the check on every merged crop. What the reviews changed:

- LLVM IR's intrinsics and debug info read the generated files line by line, so the heads held comments, the `ns`, the `def` and each
  intrinsic's type signature. The check gained `:take :first-words`, and the levels read the tables' defs: 16,423 intrinsic names
  (the patterns' trailing ` .*` removed, one lookahead rewritten), 30 debug-info node kinds instead of 507 lines.
- C++'s runtime, Clojure's and the Java forms' definers and x86i's routines were named "FILE TOP: NAME": `:calls` gained
  `:symbols true`, and the heads and patterns were renamed. `__cxa_call_unexpected` became one head, x86i's `nop` one entry.
- Python's check took 2 m 9 s over 29 MB of `go/arbace/py`: `:calls` and `:fields` now skip a file whose text never names their head
  (28 s, the same heads).
- a64i's `OpSYS` is a single const: `:consts` reads those too, and it has its entry.
- Go and Python both proposed `str/concat`: one entry, both named.

**The result**: `bin/core-inventory` passes on all eighteen crops: 115 levels, 40,365 heads (37,130 core, 1,220 front, 937 syntax,
1,078 library), about 3,070 entries, 276 heads from explicit lists, 144 of 144 controls failing as they must, 2 m 54 s and 1.3 GB
(the step's `:mem-gib` raised to 2). 32 candidates proposed (172 with the 140).

**CR0.5**: doc/core/INVENTORY.md, its tables generated by `bin/core-inventory report` (new): the counts against the survey's
estimates, the proposals with recommendations (merge `mach/intrinsic` and `mach/target-op`; widen `place/ref` to flat memory; adopt the
rest), the axes' missing values (the hardware memory models, an event loop, OCaml 5's model, TypeScript's typing, saturation, scalable
vectors, the transcendentals' place), the evidence for D1's questions, the inventory's weak spots and the crops' owners' findings. The
exit waits for the user's reading; D1 follows it.

**Alternatives**:

- Sending each faulty inventory back to its agent. The fixes were mechanical renamings and a new extractor option, cheaper in the
  merge than in a second agent run.
- Listing Python's ten registering files instead of its directory: faster without the prefilter, but a registration in an eleventh file
  would go unseen.
- Reading LLVM's intrinsics with `:lines` and patterns over whole lines, as the agent did: the heads would be table rows, not names.

## 2026-12-15: D1 ruled, and the vocabulary and the inventories follow

The user read CR0's report (doc/core/INVENTORY.md: "The inventory is absolutely marvellous. Ask the decidables, please") and ruled
D1 in two dialogs of four questions, each with the survey's options, its recommendation and the inventory's evidence. Every
recommendation was taken:

- CRS3 (b), two memory worlds with explicit boundary operations, lifetime an attribute of allocation; CRS8 (b), representation types
  checked, source types as attributes; CRS9 (b), one defined result or a trap, the UB flags checked in a checked mode; CRS13 (b),
  locations and go-whim's stable ids with the record of superseded ids; the kernel's two families, values pure and places as effects
  with a declared ordering. Recorded in doc/CORE-SURVEY.md, "Decided (the user, 2026-12-15)", and doc/core/PLAN.md §4.
- The inventory's own: the 32 proposals adopted (their comment headers now say so), `mach/target-op` merged into `mach/intrinsic`,
  `place/ref` widened to the flat world (a candidate's axis may now hold a set: the check's vocabulary rule reads each member); the
  axes' values added (`:erased-gradual`; `:saturating`, `:scalable-vector`; `:event-loop`, `:ocaml5`, `:x86-tso`, `:arm64-mca`,
  `:rvwmo`; `:defined-result`; `:token`); the transcendentals a candidate of their own, `num/transcendental`.

What moved in the inventories: the transcendentals of LLVM IR and Haskell (from `:library`), MLIR's `math.*`, `llvm.intr.*` and
`spirv.CL.*` (split from their exact neighbours), Rust's intrinsics, Scheme's tower and `fl` functions, JavaScript's `Math`, x87's;
the assembly crops' 34 atomic and fence entries given their ISA's model; arm64's and RISC-V's division `:defined-result`;
JavaScript's jobs `:event-loop` and TypeScript's types `:erased-gradual`; OCaml's atomics and domains `:ocaml5`; Haskell's 12 primop
families that touch places or the world `:state :token`; LLVM's saturating intrinsics and conversions and Wasm's `trunc_sat`
`:saturating`; arm64's SVE, RISC-V's V and LLVM's scalable types and vector intrinsics `:scalable-vector`; C++'s `new`, `delete` and
allocation functions `flat/alloc`, its references `place/ref`. `bin/core-inventory` passes on all eighteen crops (115 levels, 0
problems, 144 of 144 controls); the report's tables were regenerated (37,189 core heads, 59 more than before the ruling), its sections
1 to 8 kept as written, with a note of the ruling.

**Next**: CR1, the kernel, from the ruled vocabulary (doc/core/PLAN.md §5), after the clean run's record and the tag.

## 2026-12-15: CR1 built on the branch: the kernel, its reader and printer, MLIR's corpus as units

The user: "Go ahead with CR1, please". CR1 is doc/core/PLAN.md §5's first stage after D1: the kernel's spec, its reader and its
printer, proved by core forms printing back byte for byte and by MLIR's generic-form corpus read and printed as core forms byte
for byte. Built on branch core-1215 (rule 6: nothing on main before the tag), beside GG5's clean run, light (no build, the light
cap, stage 0 of the clean run's clone as the tools' host).

**The spec**, doc/core/SPEC.md:

- **The kernel's forms are the MLIR crop's, unchanged** (doc/mlir/SPEC.md §2-§5, doc/mlir/ATTRS.md's `dialect-attr` and
  `dialect-type`). CRS2 (b) took MLIR's generic shape on the condition that the crop's forms double as the kernel's; they do, and
  the kernel adds three things: a unit's header `(core/unit {:next-id N :source S})`, every operation's `:id`, and `:from`, the ids
  it supersedes (CRS13 (b), go-whim's rule: an id survives every edit, is never given twice, `:next-id` never goes down).
  Considered: a shape of the core's own with MLIR as one printer (against CRS2 (b)'s condition, and two vocabularies to keep in
  step); go-whim's `#N` marks (a `#` dispatch, which the forms' plain-data rule excludes; `:id N` is a key); ids on blocks and
  values too (blocks are addressed by their operation's id and an index, values by their names, as go-whim ids lists and the atoms
  edges start from); ids unique beyond a unit (left to D3's CRS21; units name each other by symbol).
- **One canonical text, no layer**: the crop forms stay the source of truth and only transpiled or rewritten code prints from the
  core (CRS13 (b)), so keeping a writer's spacing is the crops' business. Maps and sets print in their members' printed order.
- **Types, numerics, memory** as D1 ruled: representation types in signatures, a crop's source type an attribute in its dialect
  (CRS8 (b)); one defined result or a trap, licences such as `nsw` attributes the checked mode traps on (CRS9 (b)); two worlds,
  the world a value lives in its type's, crossing an operation of the boundary (CRS3 (b)).
- **Definitions and the two families** (§7): an operation's definition as data, `:family` `:value` or `:place`, a place
  operation's effects `[KIND RESOURCE ON]` or `:unknown`, `:recursive`, `:speculatable`; ordering rules for place operations
  under the crop's memory model (the axis `:concurrency`); no definition means place with unknown effects (MLIR's rule). MLIR's
  dialects' definitions derived from mlir/ods.edn by the traits and decorators MLIR's `MemoryEffectOpInterface` reads.

**Built**: `arbace.kernel` (arbace/kernel.ae: reader, printer, checks of shape, data and identity, samples and controls),
`arbace.kernel.mlir` (arbace/kernel/mlir.ae: MLIR's forms as units and back, the corpus run, the definitions, the census, the
record), `bin/core-kernel` (`make core-kernel`), test/core/kernel/ (three samples, 21 controls, the record mlir-results.edn); the
full tier's step `core-kernel` (`:mem-gib 2.5`); the kernel's paths out of every key like a crop's until a stage embeds them
(bin/lib/version.bash, arbace/j2g/embed.ae, test/gate/audit.ae; test/gate/gate-key-crops-test.bash passes); the caches row
`.tmp/core-kernel`; test/gate's costs, chain-needs, crops and caches coverage tests pass; `make check-makefile` passes.

**Results**: the samples read and print back byte for byte, the 21 controls are rejected each with its message. MLIR's read
corpora (the core tier, the core conversions' inputs, the samples: 10,138 sections): 9,573 pass as units (91,389 operations), 565
are not read by MLIR's reader (all read errors, the invalid cases), 0 fail, and all of the read level's 9,569 passes pass; the 12
controls of that level (an operation renamed, `:next-id` lowered, a space added, the layer dropped, on three sections) are rejected
by their judges.

**A finding, fixed in the MLIR crop**: the first run failed 8 sections (Linalg's and Tensor's) at the last judge, their forms equal
to the reader's and their text not. MLIR's reader marks the operations it builds (a short form's payload) in the forms' metadata,
and `linalg.map`'s and `linalg.reduce`'s printers chose the short form by it; no text keeps metadata, the crop's own `.ae` text
included (its round trip compares forms by equality, which ignores metadata, and prints from the reader's forms). The printers now
ask the printer's flags (`arbace.repr.mlir.asm/written-as`, mode `:full`'s `c`, `i`, `g`), which equal the metadata whenever the
forms come from the reader, so the crop's records cannot move (rule 1). Checked: `bin/repr-mlir roundtrip` holds its record (6 min
13 s, peak 2.5 GiB); print-check binds `*mlir-opt*` and never reaches the test. doc/mlir/SPEC.md §6 states the rule: metadata is no
part of the forms. Alternatives: printing metadata into the units (`^{...}`: not plain data, and not what equality sees); judging by
equality alone (it was equality that hid the bug).

**The two families on MLIR** (§9's table): of mlir/ods.edn's 3,460 operations, 1,501 are value operations and 1,959 place; of the
corpus's 91,389 operations, 56.6% are value operations, 5.9% place operations with declared effects, 10.5% with effects computed in
C++ (LLVM's load and store, vector transfers, Linalg, the transform dialect: their `getEffects` to port), 17.6% definitions
(`func.func`, `llvm.func`, `builtin.module`: unknown only by MLIR's rule, counted apart), 7.3% undeclared (calls, NVVM's and
OpenMP's intrinsics), 2.0% unregistered. No operation needed a third family.

**Bounds** (rule 4): the MLIR level 62 to 70 s for 10,138 sections, the step 98 s, peak 1.6 GiB; the crop's read level on the same
host and day 6 min 13 s, peak 2.5 GiB (with its attributes' level and controls). GG5's record, the plan's baseline, is not yet
taken; the kernel's own share of the 62 to 70 s was not measured apart.

Not run: no gate (none asked). The step's proof is at the merged head, after the tag. **Next** by the plan: D2 (CRS23, CRS17,
CRS18, CRS14 with CRS15) before CR2.

## 2026-12-15: D2 ruled, and K2 moves beside CR3

After the restart (18:05 UTC) and with GG5's third clean run started, the user ruled D2 in two dialogs, each question with the
survey's options and its recommendation. Every recommendation was taken:

- CRS23 (a), the flat hub first (C, then LLVM IR, C++ and Rust), then Scheme, then Clojure and Java; CRS17 (c), one evaluator from
  staged definitions, each crop's machine its oracle; CRS18 (a) now, core → Go forms, with (c), the own back end, as the horizon;
  CRS14 (c) now and (b) as the aim, with CRS15's pairs C → Rust, then C → Go, then Java → Go made idiomatic. Recorded in
  doc/CORE-SURVEY.md, "Decided (the user, 2026-12-15)", and doc/core/PLAN.md §4.
- The choice the plan's §5 left to D2: with c2r written as core passes, its passes need C in the core's structured flat dialect,
  which the plan had in CR4, after CR3. Asked with three options: the structured dialect right after CR2 and K2 over it beside CR3
  (recommended); K2 waits for CR4, as the plan's calendar had it (K2 about 1.5 to 2 months away); c2r over C forms now, its shared
  passes ported in CR4 (K2 at once, a port later, and c2r not core passes from its first line). The user took the first.

The plan's stages follow: CR4 splits into CR4a (C forms raised into the structured flat dialect; judged by C forms printed back from
the core and by lowering to the node program, which ci runs with per-test verdicts equal to C's records) and CR4b (C → Go printed
idiomatically, K3 onwards); K2 becomes a row of its own, over CR4a, beside CR3, with the kernel-demo survey's K2 proof (GCC's
torture `execute` through c2r by its own verdicts) and the idiom counted. The order: CR2, CR4a, then CR3 and K2 side by side, CR4b,
CR5.

**Next**: CR2, the flat dialect by raising C's node program (doc/core/PLAN.md §5).

## 2026-12-15: CR1's review: ten findings fixed, and blocks take ids (the user)

The Mac reviewed CR1 (`8212a2be2`) on its arm64 host: `bin/core-kernel` reproduced the record (33 s, peak 2.0 GB; 9,573 sections
pass, 565 unread, 0 fail; the 12 MLIR controls rejected) and ten findings came with probes. One finding was a design question, put
to the user: blocks and their arguments had no stable identity (addressed by an operation's id with region and block indexes, which
shift when a pass inserts or splits a block; go-whim gives every node an id for that reason). Options: blocks take ids (recommended),
block names unique and never reused, or positions kept with supersession at operation grain. **The user: blocks take ids.**

The fixes, by an agent on branch core-cr1fix-1215 (one commit, `94ee229c1`, fast-forwarded into core-1215):

- **Blocks take ids**: `(block NAME ARGS :id N :from [N ...] OP ...)`, keys as an operation's, from the unit's one id space, given
  after the block's operation and before its own operations; block arguments are a block's id with an index, values stay named,
  regions positional. `strip-ids` gives back the MLIR crop's forms exactly (all 9,573 sections pass).
- **Identity across versions**: `succession-problems OLD NEW` (the new `:next-id` not below the old; a live id live before or new;
  never given again nor resurrected; `:from` naming ids the old version gave, live or superseded there), `bin/core-kernel succession
  OLD NEW`, two pairs of samples (flat-0 → flat → flat-2) and seven controls. A unit's versions share one id space; a split keeps
  its parent's and names it in `:source`'s `:parent` (SPEC §6).
- **The checks**: the MLIR level's `:next-id` control expected only the prefix every unit judge prints, so it passed with the
  identity judge stubbed out; it now expects that judge's message, and each of the four MLIR controls was proved by stubbing its
  judge (the six judges are vars for that). The header is plain data too, and `:source` checked by its contents. Names must read
  back equal to themselves. Numbers are integers only: the corpus holds 236,263 numbers, all integers, and a double breaks the forms'
  equality judge either way (`(= ##NaN ##NaN)` is false, `(= 0.0 -0.0)` true); floating values are MLIR's `(float "TEXT" T)`.
  Empty `:succ`, `:attrs` and `:regions` refused (MLIR never yields them); `:props {}` kept (MLIR's `<{}>`, twice in the corpus).
- **The census where each operation stands**: a recursive operation is place when its regions hold a place operation (MLIR's
  `getEffectsRecursively`: only recursive operations' regions entered, definitions not). Value operations are 48,466 (53.0%), not
  51,746 (56.6%): 1,063 recursive value, 3,280 recursive place. The reviewer's 3,304 also entered pure operations' regions (24
  occurrences apart). Definitions widened to a `Symbol` that is isolated, a symbol table, or has no operands and regions (33 → 53;
  `memref.global` and five others, 73 occurrences, from undeclared). Effects keep ODS's full/partial and stage when not the defaults
  (20 definitions, e.g. `memref.copy`'s full read); `[:operand I]` is ODS's operand group, resolved through `operandSegmentSizes`.

**Results**: `bin/core-kernel check`: 5 samples, 2 succession pairs, 45 controls (21 kept, their messages made exact; 24 new), each
rejected with its message, about 3 s. The MLIR level against the new record: 0 fail, 76 to 97 s for the sections, the whole 110 to
140 s, peak 1.9 GB (the step's 2.5 GiB holds), on a host shared with the clean run. test/gate's coverage tests and `make
check-makefile` pass. The MLIR crop's records did not move (rule 1).

**Next**: core-1215 merged into CR2's branch (its raising gives blocks their ids); the Mac re-reviews the fixes.

## 2026-12-15: CR1's re-review: an id's kind across versions, and no split before D3 (the user)

The Mac re-reviewed the fixes (`94ee229c1`): all ten addressed, its arm64 run giving the same counts (37 s, 2.1 GB), the census rule
confirmed as MLIR's `getEffectsRecursively`. Three new gaps in what the fixes added: an id that changes kind between versions (an
operation's id given to a block) passed the succession judge; split siblings sharing their parent's id space could each give the
same new id, which no judge sees; a child's `:parent` was not tied to the old unit's `:source`. The second is D3's question (CRS21:
a unit's granularity, keys and ids beyond a unit), put to the user with four options (defer to D3, recommended; disjoint ranges;
a fresh id space per child; a judge over siblings). **The user: no stage splits a unit before D3**; CR2 raises one unit per program.

The round (by the same agent, `ec214c2df`, fast-forwarded into core-1215): the succession judge requires an id live in both
versions to name an operation in both or a block in both (a control, proved against the previous kernel, which passes it); the
reader refuses `:source`'s `:parent` until D3, with the Mac's case as the reason in SPEC §6, and D3 to tie a child to its parent;
§6 states that `:from` names what an operation replaced in the version before, so the chain back to the import holds over the
versions (a log of passes, go-whim's acts: D3's or CR6's); the definitions rule takes a symbol with no operand, result or region
(`test.symbol_with_result` stays undeclared: one occurrence moves); the name cache is bounded (200,000); and, the Mac's suggestion,
`bin/core-kernel mlir` runs its four controls again with each judge stubbed, none of which may be rejected as it names (so the
controls' property is checked by the step, not once by hand).

**Results**: `bin/core-kernel`: 5 samples, 2 pairs, 46 controls, 9,573 sections pass, 565 not read, 0 fail, the 4 stubbed controls
as required; the census 48,466 value (53.0%), definitions 16,165 and undeclared 6,634; 92 to 110 s, peak 1.87 GB.

## 2026-12-15: CR2 built on the branch: C's node program as the flat dialect

CR2 (doc/core/PLAN.md §5) by one agent on branch core-cr2-1215, beside GG5's third clean run: light (6 GiB caps, no lock, no build,
no corpus run), core-1215 merged in twice as the kernel's review rounds landed, fast-forwarded into core-1215 (`589349e59`).

**The dialect** (doc/core/SPEC.md §10, test/core/flat.edn): 60 operations in 9 dialects (core, flat, place, num, scf, cf, dc, mach,
unit), covering every kind ci's loader takes (the inventory's `:nodes` universe), each defined in §7's shape. The commands are
definitions (place, effects unknown: functions, code, statics and their aliases, machine code, the entry), `unit.init` recursive;
22 value operations with no effect (constants, addresses, arithmetic by class, comparisons, `cf.label`, `cf.br`, `return`, `trap`),
10 recursive structured ones (`scf.scope`, `if`, `and`, `or`, `elvis`, `seq`, `stmt-expr`, `loop`, `switch`, `yield`), 14 places
with declared effects (slots on `:frame`, loads, stores, bit-fields, copies on `:default`, alloca and the VLAs on `:stack`, the
varargs), and four with unknown effects (calls, `setjmp` as `dc.capture` and `dc.prompt`). All effects partial (a flat address
names no whole object).

**The choices** (§10.2, each with its rejected alternative): the representation types are ci's three classes (`i64`, `f64`, a wide
type), the C type the attribute `:ty` (CRS8 (b)): a pointer type would be a guess the node program cannot check, and per-C-type
values would need conversions it never writes; overflow is the operation's (`num.int` wraps to its `:ty`, its division traps:
CRS9 (b)); the flat world is ci's one memory, the frame's slots places, the stack pointer a resource (CRS3 (b)); an unused result
is the effect (no discard operation for ci's `ei`, `ef`, `ew`); the labels and jumps stay operations with their codes, not a graph
of blocks (C's `goto` into a scope is no CFG without restructuring: CR4a builds the graph); one operation per evaluation rule, the
kinds of one rule told apart by their classes. One unit a program, musl's part included, as the user ruled; ids given in creation
order as the raising makes each operation and block (the sample proves it equal to `assign-ids`), no `:from` (an import is the
first version). Its check enforces the ruling beyond the reader's `:parent` refusal (the Mac's note): exactly one unit a program,
whose `:source` names it, and no two units with one `:source`.

**Results** (8 programs of C's run corpora: binary-trees, atomic-gcc, fft, bitint-122, c23-float-7a, lacc's long-double-load,
tcc's asm test with machine code, torture's 20000112-1; and the sample): every node program raised, printed, read back, lowered and
printed by `program-text` byte for byte; 13,348 commands, 199,063 operations, by family where they stand: value 54.3% with no
effect plus 1,165 recursive; place 50,083 declared, 19,445 recursive, 7,106 unknown, 13,119 definitions. The sample and four of the
programs lowered from their printed core text and run by stage 0's ci: status and output equal to the originals and to gcc's
recorded runs. 11 controls (9 judges, 2 for the one-unit rule), each rejected with its message. `bin/core-kernel check`, the
inventory's check (144 controls) and test/gate's coverage tests pass. C's records did not move.

**Bounds** (rule 4): 47 s for the 8 programs on 4 threads (278 s with the controls and the start), peak 4.2 GiB under GOMEMLIMIT
4GiB (without it, out of memory at the 6 GiB cap: the run now sets it); for binary-trees the judge 25-30 s (the kernel's read 8-11
s, its print 5-6 s), the raise 1.5 s; the core text about 11 times the node text. ci's own build of the same programs was not timed
apart. The whole-corpus proof (about 2,100 programs) is estimated at 1.25-1.5 h on 4 threads, peak about 4.5 GiB; the corpora's
largest programs were not measured.

**Findings for the C crop's owners**: ci's loader accepts a bare integer as an effect the builder never writes (the raising refuses
it); `static` carries a sixth element, the name, which the loader ignores (kept as `:name`); the node program has no source
locations, so an operation's location is its command's line in the node text.

**Next**: the Mac's review; `bin/core-kernel c --record`, the proof at the merged head, after the clean run (rule 7); then CR4a.

## 2026-12-15: CR2's review: the lowering judges where an operation stands; control operations ordered

The Mac reviewed CR2 (`589349e59`): five findings, two important.

- **The lowering ignored where an operation stands**: it rebuilt each node tree from its values' uses, with the values shared by
  every block of a command, so two mutations of the sample, a read swapped before the write it depends on and a read hoisted out of a
  loop's condition, lowered to the node text byte for byte and passed every judge. It would have hidden from CR3 an evaluator's order
  and from CR4a a hoisted value. Options: a stack discipline in the lowering (chosen: it states the rule CR3's evaluator also needs),
  or the lowering's result raised again and compared (simpler, but it refuses every unit that is not the raising's own). Now each
  block keeps the values defined and not yet used; an operation's operands must be the top of that stack in ci's order (a call's
  callee, then its arguments right to left); a value from another block is refused; a value left pending at a block's end is an
  effect, lowered as ci's `ei`, `ef`, `ew` where it stands. The two mutations are controls, applied to every program. SPEC §10 states
  CR4a's contract: values block-local, each used once, in ci's order; a shared or hoisted value needs a spill to a fresh slot, a later
  lowering's work; §7's merging of equal operations gives units this dialect refuses.
- **`core.return`, `cf.br`, `cf.indirect-br`, `cf.label` and `core.trap` were values with no effect**, so §7 let a pass move a store
  across them or remove them (a trap in statement position, and its exit 132, lost). MLIR's terminators are pure only because they
  end a block; here they stand mid-block. Options: place with unknown effects now (chosen: D1's two families kept, MLIR's rule for an
  operation without the interface), or a control mark in §7 (D4's, CRS7).
- `unit.init` is a definition: ci runs the inits at program start, after every command has loaded, in their commands' order; the
  one-unit rule can now fire in a run (the rows kept by list line: a list naming one program twice fails on its shared `:source`);
  the `:next-id` control names its judge's message. In §10 for later stages: slot accesses all conflict on `:frame` (a target by
  slot is a later pass's); a loop whose condition is empty or constant is never removed as dead (C11 6.8.5p6); the entry block's
  arguments are unused (parameters go through slots); CR3's structured nodes need ci's re-entry at a label (Has/Enter).

The round (`7c0cd99d6`, the same agent, fast-forwarded into core-1215): the sample 19 judged, 0 failed; `bin/core-kernel check` and the
coverage tests pass; the 8 programs pass with 35 controls rejected, 50 s for the programs, 318 s in all, peak 4.2 GiB. By family where
they stand: value 53.0% (104,830 with no effect, 627 recursive), place unknown 10,421 (3,315 labels, jumps and returns more),
definitions 13,348 (the 229 inits). The raising did not change.

**Next**: the Mac's look at its two mutations against the new lowering (the morning); CR2's proof, `bin/core-kernel c --record`,
after the clean run.

## 2026-12-17: GG5's third clean run, and the fixes before the fourth

**The run.** The third whole clean run of `240e8b5ee` ran from 18:22 UTC on 2026-12-15 to 10:07 UTC on 2026-12-17 (39 h 37 min),
with the 56 GiB floor, a fixed 54 GiB cap and `GATE_MEM_BUDGET_GIB=52`: 500 steps, 357 passed, 64 failed, 79 not run behind a
failure, the 2 arm64 steps absent, 58 deferred and retried at the end; oom_kill 2 (javad, below); 65 passing steps' audits not
recorded. It could not give the tag: `j2g-edge` was stale after the trim (below). The second whole run of the same commit
(2026-12-15, 06:17 to 12:14 UTC) had stopped at its sixth build, `javad-build`, with no fault of the code: the host's balloon held
MemTotal at 28 GiB and the run's cgroup (26 GiB) killed j2g (dmesg: anon-rss 27.9 GB; 11 steps passed; logs
`.tmp/gate-clean/gg5-1215-0617.logs/`). From it came the floor (a run starts only at MemTotal 56 GiB or more) and the cap fixed at
54 GiB; the user approved the third run on those terms. The user's rulings of the morning: let it finish; then ONE fix commit on
main, pushed to GitHub, and the fourth whole run (same floor and cap); the backlog fixed before it, by agents in worktrees doing
light work; `repr-java-roundtrip`'s jdk part re-recorded (about 1 h) and every non-pass classed; then, to need no fifth run: a GT7
fix round (`--clean --tag ... --only failed`) may complete the tag's record when the fourth run's remaining fixes touch no shipped
code (arbace/, go/, overlay/, jdk/), so every core-touching fix lands before it; the fourth run starts right after the third ends
and the re-record, with no heavy pre-proofs, the host frozen (no apk upgrade) while it runs. Logs:
`.tmp/gate-clean/240e8b5ee8607c327638e4eeb049e73d1b2013f4.logs/` (the step logs in its gate/).

**What failed, by cause** (each fixed on `gg5-fix-1216`, fast-forwarded onto main with this entry):
- *The trim's leftovers.* `j2g-edge`: jdk/edge.edn still asked for java.nio.ByteOrder (re-recorded, 7ae4fed80; provenance's
  :jdk-edge). `fixpoint`: j2g's embed scan read a constructor call as an import list, so edge-asked.edn differed by a gensym
  (056b623e4).
- *The rotation's subsets.* Six java-interp and six java-compiled-full parts: "N tests' forms not in the read's cache". Their
  subsets ran files java-read's subset had not read. `java-read` now rotates the union of its fed steps' subsets (`:rotate :feeds`,
  `feed-problems` in test/gate/plan.ae; 5 new rotation cases, 73 pass; +288 reads, about 75 s) (jinterp-1216, 19d6ffdb2).
- *The host moved under the pins.* At 06:51 UTC the host's libxml2 went 2.13.9 → 2.15.4 and broke the libLLVM of the pinned trees
  (rsi-runtime). libxml2 2.13.9 pinned beside LLVM 23.1.5, Chromium, rustc and std's clang 23.1.6 (8e701961e, cf27edf5b); the shared
  trees re-taken after the run (`bin/repr-llvm llvm take`, `bin/jsi chromium take`, `bin/repr-rust rustc take`, `bin/rsi std-clang
  take`, 2026-12-17 ~10:20 UTC, each tree's compiler running). The fourth run holds the host frozen.
- *A fresh clone is not a worktree.* The main checkout looked up only from a linked worktree (GCC's tarball, 051f995d0; rsi's UI
  pack); the clone's Go cache a directory of its own, never trimmed under a live build (1c2a4cc83, 7a515343d); tests that inherited
  the gate's environment (f5a48cd9e, be536edbf, 8451d9009, b4960e6a6, 907a80c6d).
- *Undeclared inputs.* 33 steps' audits found inputs their keys lacked (320d52c98).
- *The crops' backlog.* Java (repr-java-roundtrip.jdk's compile, javac-platform-rebuild's StAX, javac-verify's records: fced1c644;
  repr-java-attr.jdk: 45f8ba03a; java-project's A15 and programs-full.classpath: 0f3cb6dcf; suite-aot's java.xml outside classes
  from the platform's class files, the user's D343-1 (a) amendment: 518576b94); Haskell (5037bc459); C++ (cpp-selftest's
  concepts-diag, 03623f993); Rust (rsi's std IR as an oracle pack, `bin/rsi std-record|std-verify|std-ir`, recorded at its pin:
  cf27edf5b, the user's "record it now").
- *Races in a fresh clone*, found by a read-only sweep of the 286 steps the run had not reached (four read-only agents by crop):
  unlocked unpacking shared by steps that start together (repr-c's GCC tests 2c3cb3f6b, repr-jvm's pack, javad's variant builds,
  mlir's corpus, ci's musl, repr-c's sysroots and ccdump, repr-llvm's rt pack, llvmi's trees: 41e03fdcc, 62ff1d9cc, each a lock, a
  recheck and a publish by rename, proved by concurrent runs from an empty .tmp); x86i's lockstep under the audit's tracer (its
  PTRACE_TRACEME refused: those rows keep their record under a tracer, judged by the nightly); jvmi-aot-b2j's jls corpus made by no
  step; jvm-weekly's jvmi work apart from jvm-full's; rv64i-torture after rv64i-essential.
- *A pin behind its ruling.* Rust's UI IR pack (`test/rust/ir/ui.sha256`) predated C3X-1 (b) (2026-11-23: std re-pinned, 110 → 120
  units, the samples' and synthetic packs re-made, the UI pack on the "Left:" list): against the current std 91 of 93 programs'
  x.ll differ, and 34 of 93 reference std symbols the new std keeps internal. The user: re-pin. The pack re-made against the current
  std, made twice in two places byte for byte (b5f1c75f…), link-ir's thin-LTO ModuleID cut to the file's name (039b7a68f).

**Overnight (12-16/17), by cause.**
- *Stage 0 behind the checkout.* Stage 0 is seed c8aea390 (printed at arbace-2026 a53c2f839, 2026-11-30); a step that evaluates
  a namespace changed since reloads it from source on stage 0's older runtime: gcc's limits-*.c and two mutants of them overflowed
  the evaluated C parse (c-parse, c-roundtrip, their mutants: 411e7bd91, bc328b449), and goi's stub table, compiled into stage 0,
  warned on every pyi wheel ("no stub left for methods of type func() int", c0c9b0261). Each now runs on the gate's own
  executable; a re-seed after the tag ends the skew.
- *The lanes.* Every step runs with the lock held for it (ARBACE_HEAVY_HELD=1): `bin/jvmi night` refused that (6666afb35, it now
  runs as it is); javad's decompiler over java.base, outside the big lock and with no Go memory limit, grew to 55.7 GB in 53 s and
  the run's cgroup killed it, in jvm-source.nine and again in jvm-source-weekly (a26bec649: javad at GOMEMLIMIT 30GiB, capped at the
  gate's admission; the steps' :mem-gib 34 and 44; the nine modules proved under the lanes' settings, 9,857 of 9,857 as the record,
  peak 30.5 GiB; the limit moves no output, since the decompiler rethrows OutOfMemoryError and jrt throws it only for array and
  native limits).
- *Real bugs.* pyi's runtime (feed11d23): the shutdown's set mirror (pyctypes' seqLen looked up `len` after builtins had left
  sys.modules), `object.__new__()`'s arguments checked on unchecked builtins (a regression of queue 587, dae9ea687), MAP_32BIT,
  an abstract socket's name, SIGINT's default in the smoke runs; repr/rust's printer put an item-less file's end one line past
  (93 comment-only files in three corpora, c05fbafd7); hsi's heap-goal floor (75387f07a); cppi (23a2e5f32, fe3ceb8ab); oi's C
  API intrinsics (196028abf); llvmi's x86_fp80 (f6a3d21d3, the Mac's 671 confirmed on x86_64: unfixed 0 of 5, fixed 5 of 5).
- *Records behind the tree.* MLIR's quantile control (6c0c16931) and verifier census (eab794036); wai's Go rows
  (00b3a539f, 4d90cc560: REAP and crops-score); OCaml's rollup and class texts (6aa52f2de, 9c03dffb6, acaa75b07); Python's
  q-id-keeps-nothing outcome at CPython's pin (09dbab0c0); Haskell's AsyncRerun (e12b9866b); C's run-level budgets measured
  alone (d781cfdaa, 85a57f62d).
- *A record made on arm64.* mliri-synth-aot, never run on amd64 since its record (2026-12-08, the arm64 VM, where gc fuses m2g's
  products): pre-run on the fix branch, 566 of 566 passing but 45 rows' stdout digests other (arith-float's and arith-smallfloat's
  addf, subf, mulf and divf, complex div, mul and sub, math's sqrt, vector's fma); re-recorded on amd64, the records' target, only
  those digests changed (e3c5930dc; its message names the rows loosely, this list is exact).
- *Load.* Bun's seven rows that moved with the host's load, classed by measured times (3b17e2aef, 113cdb961). Two TLS idle-timeout
  rows hang about one run in ten alone, a real jsi hang: left unclassed (the user's RISK-1 (a)), classed in a GT7 round only if
  they fail.
- *Disk.* 13 GB free at 02:04; 58 steps deferred at 02:58 (22.4 GiB, under the 25 GiB floor) and retried at the run's end. Freed
  without touching a running step's trees: the Ghidra demo's and kernel-demo's work archived (9.6 GB → 2.08 GB, 1.9 GB → 244 MB,
  their entries counted), kernel-demo's Linux trees (the tarball kept), merged worktrees (their logs in .tmp/keep/worktrees-1217).
- *Pre-runs.* The steps the run left notrun were run on the fix branch: jvmi-essential 911/911, ocaml-judges and oi's AOT, and the
  whole Haskell chain (haskell-iface-own alone 3 h 45 min), all passing.

**Alternatives.** A fifth run (the user: a GT7 fix round instead, when nothing shipped changes); heavy pre-proofs of the fixes
(the user: start at once); the UI pack left out of the clean run (the user: re-pin); moving std's pin back (would undo C3X-1 (b)).

**Disk.** Free disk fell to 26, 24 and 20 GB as java-compiled-full built (the clone's Go cache 19 GB, its TMPDIR 15 GB). Freed: the
shared /root/.cache/go-build (18 GB → 6 MB: no running build used it, each go process's environment checked), merged worktrees
(their logs kept in .tmp/keep/worktrees-1216), the finished flat record's work. Later the floor did defer: at 02:04 (13 GB free) and
from 08:20 (the disk at 0 GB while jvm-aot's shard builds and a pre-run's MLIR AOT work shared it; no step logged ENOSPC) 58 steps
waited and were retried at the end, one at a time; the gate's cheap prune freed 12 → 40.9 GB at 09:03. Freed by hand: queue and
seed-source scratch clones, worktrees' Go-host and MLIR caches (11 GB).

**The run's end, and what it still showed (12-17).** The end-of-run retry ran the 58 deferred steps one at a time; its last
chain, JavaScript's, failed at jsi-check and left eight notrun. Not the tracer, though strace aborted thrice (PTRACE_LISTEN):
jsi check's two default shards of 46,190 runs each spent 1,379 s of CPU against their 1,200 s limit and reached `ulimit -v`'s 4 GiB
(jsi's heap grows over a batch), and the thousands of runs then retried alone are where the trace aborted. Measured: 6,000 runs take
49 s of CPU untraced and 52 s under the audit's own strace, with two shards and the agent shards beside. At `--jobs 8`: 248 s, each
shard 320-361 s of CPU and about 1 GB (ee5ea46b6, its :mem-gib 3.5 → 8).

The JS chain's full steps had never passed through the gate on this host (the crop was built on the Mac). Pre-run on the fix branch,
capped: jsi-check and jsi-aot pass (246 s, 7.5 GiB; 985 s, 6.4 GiB), jsi-ucd passes; js-read was killed at a 4 GiB cap (declared
1.5) and ran again at 16 GiB: rc 0, 681 s, the tree's peak 7.1 GiB (four shards of about 1.2 GB); js-ts (3.7 GiB), js-page, jsi-page
(1.6 GiB), jsi-shim and jsi-programs (at its 4 GiB cap) pass, their declarations raised to what they took (js-read 7, js-ts 4,
jsi-page 2, jsi-programs 4, jsi-bun 3); jsi-bun, its controls grown to 686 since JS11 (a few held only at their 300 s timeout),
passes too: 396 of 396 rows, 686 of 686 controls, 3,325 s. jsi-bun-aot (4,893 s) filled an 8 GiB cap, two rows unclassed at it, a
leak measure and a timeout (declared 8 GiB now; classed in a GT7 round only if they fail); wai-aot and wai-go-aot pass.

**The steps' table.** The planner and the audit read test/gate/steps.edn; a crop's fragment is spliced into it once and kept beside
it. Compared as data, two of the fix branch's fixes had reached only the fragments: jvm-source's memory (a26bec649: at the table's
4 GiB, javad's limit, capped at the admission, would have been 4096 MiB) and rv64i-torture's :needs (cafa0f400); both now in the
table (ee5ea46b6). What still differs is what differed at 240e8b5ee. The 65 passing steps whose audits found undeclared inputs
were judged again against the fix branch (gate.audit over the run's own traces, JDK and GATE_ALL_PARTS as the gate sets them): 62
passed as they stood, three were declared (javad-check's :jdk, its P1 reference run on jdk26u's JVM; ocaml-read's checks part, whose
embed-check loads arbace.j2g.embed; jsi-ucd's platform pin), so all 65 pass. (ee5ea46b6's message counts 61 and four, with
rv64i-torture among the four: its audit already passed, its :needs a separate fix.) The loads, every audited step's closure,
made again from the run (9eef011bb: 538, 406 of them this run's).

**The jdk round trip re-recorded** (the user's ruling, made with the third run's javac tool by the user's choice, 12-17; f1ca70a5d):
4,860 s. Its forms level crashed once the originals compiled: classify-classes described each class file's
difference with the host's `javap`, which this host lacks and the contract keeps out of check time; it now reads repr/jvm's symbolic
forms (one line an instruction, the pool by its entries), loaded only when a class differs, and the forms level's comparison was
recorded again from the same trees (205 s). Every non-pass is in the known files with its reason: forms 56 and 62 missing (the 62
files javac rejects), ae 321 and 62 missing, classes 1,449 (each with what differs), anew 88 (each javac's rejection); 17 known
differences now pass. Both levels pass in check mode against the new records. The fix branch's repr/java decls change may move
rows under the fourth run's tool; if so, a record fix in a GT7 round.

Also before the fourth run: the pinned toolchain trees re-taken (LLVM 23.1.5, Chromium, rustc 1.99.1, std's clang 23.1.6, each
compiler run), mliri-synth-aot's record made on amd64 (e3c5930dc).

**Next**: this commit on main, pushed to GitHub (the user's approval of 2026-12-16); the fourth whole clean run on it, the host
frozen from its start to its end.

## 2026-12-17: the core's D3 ruled; the Mac's next tasks

The user ruled the core plan's third batch (doc/core/PLAN.md §4, D3, before CR6 and CR10), each on the survey's recommendation
(doc/CORE-SURVEY.md, CRS19-CRS21): CRS20 (b), a binary encoding of forms after MLIR's bytecode, the text canonical and text <->
binary byte for byte; CRS21 (b) now and (c) after, a content key per unit at every stage with per-unit summaries in place of
whole-program analyses, then structural sharing in memory (stable ids the identity, hashes the keys: go-whim's measured design);
CRS19 (c), readers and printers as separately compiled crop programs attached over a pipe ((a) kept for development, (b) for the
core and its evaluator, (d) research after the own back end). Alternatives: text only, an off-the-shelf format (CBOR, Transit,
Fressian: none knows the reader's symbols, metadata and positions); whole-program builds as now; every crop compiled into the
executable (858 MB, every crop's change moving the keys) or evaluated (the Rust front 81% in the evaluator).

The same morning the user confirmed the night's 35 decisions taken on their recommended options (675's goi, scm, py, oi and jsi
slices; 670-D10 to D22; RISK-1 (a)) and ruled 676's three (D1 (b), D2 (a), D3 (b)). New tasks for the Mac (queue at e048af66a): 677
(jsi's TLS idle-timeout hang and the loop's stalls), 678 (crt's half-precision NaNs; ldexpl into x87's subnormals), 675's slices 6
and 7, 679 (CR6). All of it on branches, merged after the tag.

Later that day the Mac finished and the user ruled, each on the recommendation unless named: CR6 (the core's binary forms and units,
task 679) D1-D13, its phase 2 P1-P10 (cr6-p2-1217: the `.aeb` container, every committed forms tree, 11,802 files, round trip byte
for byte at 91% of the text's size; 56 C programs split, linked and lowered per unit byte for byte) and P11-P12 (cr6-cr4a-1217:
CR4a's per-program corpus judge, `--units`); 678-D1/D2 (crt-f16-678-1217); 675's FMA slices: F1-F3, M1-M5 and M6 (d)
(fma-goimath-1217: goi's math made gc-amd64's bits on every host, amd64's Exp and Log ported into gomath/gcamd64, S9-1..S9-6), slice
8 (fma-wai-1217, W8-1..W8-3), js/bun's follow-up (fma-jsi-bun-1217, B1-B3) and slice 10 (fma-ci-1217: fmacheck honours //go:build,
ci's four products and crt's one, C10-1..C10-5); 670-D23..D40 and 680-D1..D4 (c-sx-680-1217); 677, jsi's TLS idle-timeout hang (the
fourth run's RISK-1): D1 (a) the wait for a request yields to the loop's turns first, D2 (a) a timer late by 100 ms runs before the
next completion, D3 (a) both rules guarded by driver faults and samples, D3-E (a) in --essential (jsi-tls-677-1217, jsi-tls-d3-1217;
7 hangs in 32 runs before, none in 255 after), D4 (a) glob-walk-speed's limit to 1,500 ms once x86_64 is measured; wai's forms
re-read to today's reader (wai-forms-1217): WF-1 (b), the 203 dropped comments put back by hand rather than lost, WF-2..WF-6; K2's
statement-expression jumps (k2-sxj-1217: four ways c2r printed wrong Rust, fixed): sxj-1 (b), ci's stmt-expr-jumps.c as a derived
fixture, sxj-2 (a). All on branches, merged after the tag.

## 2026-12-17: the core's D4 ruled

The core plan's fourth batch (doc/core/PLAN.md §4, D4, before CR7-CR9; the plan and survey on the core branches, mac/cr6-cr4a-1217
c3dfc96ca), brought to the user with a brief written from doc/CORE-SURVEY.md (CRS4-CRS7, CRS10-CRS12), doc/core/INVENTORY.md and
what CR1-CR6 built (doc/core/SPEC.md); the brief is kept in the queue (reports/d4/d4-brief-1217.md). The user ruled each on the
brief's recommendation:
- CRS7 (b), delimited control the one control primitive, with two additions CR2 left waiting: a `:control` mark in the operations'
  definitions (terminator, may unwind, may suspend, may capture), without which no pass may move anything across a return, jump,
  call or setjmp; and one-shot or multi-shot an attribute of `dc/capture`, one-shot compiled on Go's public `iter.Pull` as jsi's
  coroutines already are (go/arbace/js/rt/coro.ae), not on a runtime patch as the survey had it. Only Scheme and Haskell need
  multi-shot.
- CRS12 (a), split: what `lazy/thunk` and `lazy/force` mean (a thunk a write-once place) now, since CR7 meets Scheme's promises and
  CR9 Clojure's delay and lazy sequences; blackholing and STG's update frames at CR11.
- CRS11 (a), Go's memory model, with a boundary operation declaring the locks it holds and releases (oicapi's deadlock rule made
  general) and a place two crops share under Go's model, any difference a recorded class. The facts the survey left out: crt runs
  C threads one at a time on a deterministic baton (go/arbace/crt/sched.ae), pyi, oi and wai serialise too; only goi and jrt (Go,
  Java, Clojure) and hsi with -N above 1 run in parallel.
- CRS4 (b), interface types at boundaries, values CR6's encoding carries, so CR8's boundary and CR10's pipe share one vocabulary;
  CRS5 (b), adapters generated per signature, keyed by the declaration's unit (CR6).
- CRS10 (b), each side's encoding explicit, the boundary's string type WTF-8 with a separate bytes type and a defined trap when a
  crop that requires scalar values receives a lone surrogate: the survey's "Unicode scalar values" cannot carry the lone surrogates
  CR6 found in jdk/forms (its string table WTF-8 for that reason, SPEC §16.4), and Go's strings are unvalidated bytes.
- CRS6 (a), handles in the boundary's table, of two kinds as in WebAssembly's component model, `own` (freed explicitly) and
  `borrow` (released when the call returns; pyi's C API proxies already work so), pinned byte arrays the zero-copy case.
Alternatives: per-crop control kept (a), with the core only marking it; laziness decided whole at CR11; one logical thread at the
core (crt's baton for all); one universal value model or calling convention; one string type for every crop; raw pointers across
the boundary with the collector told. The brief also found data to correct: the inventory's report merges a candidate's default
axes into each entry (test/core/inventory.ae), so OCaml's one-shot effect captures and C++'s coroutine frame count as multi-shot;
asm-amd64.edn classes monitor/mwait as Go's memory model (a hardware wait under x86-TSO); the inventory sees no boundary or lock
(the bridges and the GIL, baton and oi lock are runtime code, not form heads). Those go with the core's next work, after the tag.
