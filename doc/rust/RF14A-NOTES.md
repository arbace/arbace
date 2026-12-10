# RF14a: the Rust front run compiled (speed), opt-in

Branch `rf14a-compiled-front` (from `mac/rust-threads-1207`, 1967be4e8: the code the threads record uses). Worktree
`/root/arbace/.tmp/worktrees/rf14a-compiled-front`. The first, smallest step of doc/rust/FRONTEND-SURVEY.md's RF14 ("the front end
compiled (ARBACE_AOT=1), lazy std data").

## Why

perf of `bin/rust-front rsi-build --native-lib vectors` (the main session, 2026-12-08): 81% of the mutator thread's samples under an
evaluator frame (arbace/lang `Compiler_CodeOp*`, `Compiler_Frame`, `Compiler_EvalFn`), no `aot_arbace_rust*` code: the front's
namespaces (arbace/rust, arbace/repr/rust{.ae,/}: 57 files, 55,050 lines) are `arbace_crop_paths`', which no executable embeds, so stage 0
evaluates them from the checkout.

## Design: a user's program of `bin/arbace-go --build-program`

Two patterns were read:

- `bin/arbace-go --build-java` (javac's tool: `arbace/repr/java` embedded by j2g's `--embed` and compiled by c2j on a first tool build,
  `target/arbace-go/aot-reader`): specific to repr/java and javac's world; reusing it for Rust needs edits to `bin/arbace-go` (keyed).
- `bin/arbace-go --build-program DIR` (REAP7, `bin/lib/program.bash`): a program directory whose `src/` namespaces are compiled by c2j on
  the base's executable, embedded (j2g `--resources src`), translated by j2g with the shipped build's compiled namespaces, built by
  `bin/build-go`, cached by key in `target/arbace-go/programs/NAME/`. Called, not edited: **no keyed file changes**. Chosen.

What it takes (all in the crop's own paths, out of every key):

- `bin/lib/repr-rust/compiled.bash` (new): `rf_exe_prog DIR` writes the program directory: `program.edn`
  `{:main rfexe.main :name "rust-front"}`, `src/` a copy of `arbace/rust`, `arbace/repr/rust`, `arbace/repr/rust.ae`, and the dispatcher
  `src/rfexe/main.ae`, whose `-main` is `(apply arbace.main/main args)`. The program's entry is `Main -m rfexe.main` (j2g's `--entry-arg`),
  so `rust-front -m NS ARG...`, `-e EXPR`, a script run exactly as on the arbace executable: `arbace_tool` is unchanged.
  `rf_exe_build` builds it (when the store has none at the key) and keeps it by the key of the front's sources (`rf_exe_srckey`: every
  file of arbace/rust, arbace/repr/rust, arbace/repr/rust.ae and compiled.bash itself) in the main checkout's `.tmp/rust-front-exe/KEY24/`
  (shared by the worktrees; `.tmp/rust*` is caches.edn's row for bin/rust-front). `rf_exe_path` resolves `RF_EXE`.
- `bin/rust-front`: `exe-build` (the build; heavy) and `RF_EXE=compiled` (or an executable's absolute path): `arbace_tool` is wrapped
  so that its host (`ARBACE_HOST_EXE`) is the compiled front, for every Arbace process the script starts (the batch processes of
  rsi-build, core-attrs, lib-unit, ...). Unset (the default): unchanged, evaluated on stage 0. `RF_EXE=compiled` refuses an executable
  whose source key is not the checkout's.

Why the key needs only the front's sources: the executable's other namespaces are the base's (arbace.c.*, arbace.cpp.*, arbace.repr.c*,
arbace.repr.llvm, arbace.string, arbace.walk, arbace.pprint: the only non-front namespaces the front names, all embedded in every
executable), as stage 0's are its own; RT.load's `toolSource` reloads from the checkout, evaluated, an embedded tool namespace whose
checkout source differs (arbace/repr/, arbace/c/, arbace/cpp/, ...: arbace/repr/rust is among them), on the compiled front as on stage 0.
arbace/rust is not toolSource's, so a stale compiled executable would run its own arbace/rust: hence the refusal by key.

Notes:

- `(load "expand_format")`, `(load "parse/expr")`, ...: sub-files of a namespace (in-ns); c2j compiles them as units (usrc lists every
  `.ae` of src/). `arbace/rust/rt/*.c.ae` are C forms data (no `ns`), read by path from the checkout, not loaded.
- `resolve`/`requiring-resolve` of arbace.c.*, arbace.cpp.lower, arbace.rust.front.*: vars of compiled namespaces, found as before.
- The probe-state key of rsi-build (`env | grep '^RF_'`) takes `RF_EXE` as a setting: a compiled run's kept state is not an evaluated
  run's (conservative; left so).
- The build: no base at the checkout's aot key (no gate build of this branch, stage 0's runtime not the checkout's), so
  `program_base` does a `--build` for amd64 first (two Go-hosted runs: the host is stage 0 of another runtime), then the program's c2j,
  a whole-program j2g run and Go's build. `ARBACE_GOCACHE_TRIM_DRY=1`: Go's build cache is not trimmed by this build.

## c2j's refusals (phase 1)

The survey (light, no heavy lock): the program directory's 58 `.ae` files prepared by stage 0 (the main checkout's
`target/seed/amd64/arbace`) as build_program's compile step does (`ARBACE_COMPILE=1 ARBACE_PATH_FIRST=1`, every `ns` file required),
then `arbace.c2j.main/run` over the units whose source is the program's: 56 units (the two `rt/*.c.ae` C forms files are not loaded),
**55 compiled, 11,898 classes (69 MB of Java forms), 1 refused**: 5 m 10 s wall, 470 s CPU, peak RSS 8.1 GiB (GOMEMLIMIT 8GiB, GOGC 400).

- `arbace/rust/front/build.ae`: `recur arg for primitive local: m is not matching primitive`: `capture-mutability`'s
  `(loop [m m ...] ... (recur true ...))` where `m` was `(boolean ...)`, a primitive boolean local, recurred with the literal `true`
  (boxed): the evaluator lets it pass, c2j (as Clojure's compiler) refuses. Fixed by `m (if (...) true false)`, a boxed Boolean of
  the same value (semantics unchanged). Again with build.ae alone: 1 compiled, 735 classes, 0 failed (2 m 48 s, 3.0 GiB).
- The evaluator's "recur arg for primitive local ... Auto-boxing loop arg" warnings (lex.ae:500, typeck.ae, lower.ae, ...) are
  not refusals: c2j compiled those files (the analyzer boxes the local).
- `image: ... not recorded` lines: the prepare image cannot hold the units; irrelevant (build_program also sets ARBACE_NO_IMAGE).

The fix changes arbace/rust (the keys over arbace/rust: rsi-build's probe-state pin, core_pass_cache's key; not core_attrs' or
alloc-check's deps key, which do not hash build.ae): evaluated and compiled are compared on this branch's code, both with the fix.

## State / next / commands

See "Log" at the end, newest last.

## Log

- 2026-12-08 (after the 08:10 reboot): worktree made; design chosen (--build-program); compiled.bash and the RF_EXE hook written;
  `RF_EXE=compiled` without a build refuses with the command; `RF_EXE=bogus` refused; `RF_EXE=/root/arbace/target/seed/amd64/arbace
  bin/rust-front pack-compare-test` passes (7 m 43 s): the wrapper runs. `test/gate/gate-key-crops-test.bash`: PASS (the paths
  changed, bin/rust-front, bin/lib/repr-rust/, arbace/rust/, are arbace_crop_paths': out of gate_key, the runtime and javac keys).
  c2j survey: 1 refusal, fixed (above). The kit copied (read only from rust-threads-1207's .tmp): .tmp/rust-front, .tmp/c2kit,
  .tmp/rsi/std.
- Next: phase 2, the build under the heavy lock:
  `cd /root/arbace/.tmp/worktrees/rf14a-compiled-front && export TMPDIR=$PWD/.tmp/tmp ARBACE_HOST_EXE=/root/arbace/target/seed/amd64/arbace ARBACE_GOCACHE_TRIM_DRY=1 HEAVY_MEM_GIB=26 && setsid nohup /usr/bin/time -v /root/arbace/bin/heavy-lock bin/rust-front exe-build > .tmp/exe-build.out 2> .tmp/exe-build.time &`
  (no base at the checkout's aot key: a --build for amd64 first, then the program; logs: target/arbace-go/*.log,
  target/arbace-go/programs/rust-front/*.log, the main checkout's .tmp/rust-front-exe/KEY24.build.log)
- 08:31 UTC: phase 2 queued (the command above; .tmp/exe-build.out, .tmp/exe-build.time). 08:40: the evaluated validation runs queued
  (`HEAVY_MEM_GIB=18 /root/arbace/bin/heavy-lock .tmp/val/eval-all.sh`: .tmp/val/run.sh eval SAMPLE for panics, intrinsics, unwind;
  RF11_WORK .tmp/val/eval-SAMPLE, the record configuration of rust-threads-1207's .tmp/p1/measure.sh with the kit's copies,
  RF11_GOMEMLIMIT 16GiB, GOGC 200, RF11_PROCS 12, RF11_BATCH 1). After the build: the same with `comp` (RF_EXE=compiled), then
  `.tmp/val/cmp.sh SAMPLE` (every file of the two work dirs byte for byte; a file that differs again with each run's work path
  replaced). .tmp/val/ is scratch (gitignored); copy it before removing the worktree.
- 08:33 UTC (the coordinator): both queued jobs withdrawn (their heavy-lock waiters killed by PID, before admission): a base build at
  this branch's key would cost 26 GiB and 28 GB of disk the milestone path needs. Merged `jb5-host-1208` (fe751bc2e, the milestone
  line: next + 622 + RISC-V) into the branch (928735935; doc/JOURNAL.md's conflict: both sides' entries kept, this branch's first; the
  merge changes no file of arbace/rust or arbace/repr/rust, only bin/rust-front's and front-records.bash's lines from jb5). Checks:
  `bin/arbace-go --gate-key` (ARBACE_HOST_EXE unset) = 321c57ec093123cef791..., jb5-host-1208's; arbace_aot_key d2b9e199d930... and
  arbace_runtime_key 1f8fd557855f... equal to jb5-host-1208's worktree's, so program_base takes the gate's build
  /root/arbace/.tmp/gate-exe/321c57ec093123cef791/amd64 (its aot.key must read d2b9e199d930...) once 622's gate build publishes it;
  gate-key-crops-test PASS; stage 0 without ARBACE_HOST_EXE is the main checkout's, hard-linked (bin/seed --link), and `bin/jrt overlay`
  works with it. ARBACE_HOST_EXE must stay unset for exe-build: gate_key hashes its bytes, so program_base would miss the gate's build.
- Phase 2 now: `.tmp/queue-after-gate.sh` (RF_EXE_MEM_GIB=24) waits for `gate-build rc=0` in jb5-host-1208's .tmp/gate-build.log,
  then, with at least 35 GB of disk free, runs `HEAVY_MEM_GIB=24 /root/arbace/bin/heavy-lock bin/rust-front exe-build` (unset
  ARBACE_HOST_EXE, ARBACE_GOCACHE_TRIM_DRY=1); its decisions in .tmp/queue-after-gate.out. Then phase 3: `.tmp/val/eval-all.sh` and the
  same with comp, under heavy-lock (HEAVY_MEM_GIB=18), then `.tmp/val/cmp.sh SAMPLE`.
- 12:02 UTC: 622's gate build passed (`gate-build rc=0 seconds=13434`); /root/arbace/.tmp/gate-exe/321c57ec093123cef791/amd64 holds
  arbace, aot/, aot.key = d2b9e199d930... (this branch's arbace_aot_key) and an executable whose :runtime is 1f8fd557855f... (this
  branch's arbace_runtime_key): program_base's choice is that build, no base build. But the disk had 24 GB free (< 35): the watcher
  queued nothing (.tmp/queue-after-gate.out). Waiting for the coordinator's go-ahead; to queue by hand then:
  `cd /root/arbace/.tmp/worktrees/rf14a-compiled-front && export TMPDIR=$PWD/.tmp/tmp ARBACE_GOCACHE_TRIM_DRY=1 HEAVY_MEM_GIB=24 && unset ARBACE_HOST_EXE ARBACE_HEAVY_CMD && setsid nohup /usr/bin/time -v /root/arbace/bin/heavy-lock bin/rust-front exe-build > .tmp/exe-build.out 2> .tmp/exe-build.time < /dev/null &`
- 2026-12-09 08:58 UTC: the coordinator's go-ahead (the disk 81 GB free; the user removed 321c57ec0931's build). Merged main
  (bb3b4b54e, the journal reset after the milestone `arbace-reaps-15-crops-v1`) into the branch (695383568; doc/JOURNAL.md: main's
  new journal kept, the branch had no entry of its own). Checks (ARBACE_HOST_EXE unset): `bin/arbace-go --gate-key` =
  be3d7933e0b62a1d2e18..., main's; arbace_aot_key d2b9e199d930... = `.tmp/gate-exe/be3d7933e0b62a1d2e18/amd64/aot.key`;
  arbace_runtime_key 1f8fd557855f... = its aot.runtime and its executable's :runtime. The branch's diff against main: RF14A-NOTES.md,
  arbace/rust/front/build.ae, bin/lib/repr-rust/compiled.bash, bin/rust-front (all `arbace_crop_paths`' or outside every key).
- 09:02 UTC: phase 2 started (the command above, HEAVY_MEM_GIB=24); program_base took the gate's build (no base build). 09:02: the
  evaluated validation runs started beside it (`HEAVY_MEM_GIB=18 heavy-lock .tmp/val/eval-all.sh`).
- 10:06 UTC: phase 2 done. `bin/rust-front exe-build`: exit 0, 1 h 4 m 20 s wall (admitted at once), 86,340 s user + 1,711 s system
  CPU, peak RSS 25.7 GiB (26,958,976 kB; HEAVY_MEM_GIB=24 under-declared: 28 next time). The base the gate's build at
  be3d7933 (no base build); the program's c2j 195 s (56 sources, 12,641 classes, 0 failed), j2g 2,180 s, build-go 428 s. The
  executable `/root/arbace/.tmp/rust-front-exe/3036f334cec8a2456c7297be/rust-front` (1,523,814,560 bytes; the key file beside it;
  the log `3036f334cec8a2456c7297be.build.log`).
- The evaluated validation runs (stage 0, 09:02-09:41): panics 418 s (8.6 GiB peak), intrinsics 1,535 s (11.4 GiB), unwind 358 s
  (8.6 GiB); each `1 of 1 programs from Arbace's MIR`. 10:07: the compiled ones queued (`HEAVY_MEM_GIB=18 heavy-lock
  .tmp/val/comp-all.sh`, run.sh comp SAMPLE), waiting for memory behind the other slots' jobs.
- The timing's script `.tmp/p1c/measure-comp.sh` (rust-threads-1207's .tmp/p1/measure.sh with RF_EXE=compiled, RF11_GOMEMLIMIT
  40960MiB, RF11_PROCS 8, its own RF11_WORK and probe state), to run as `HEAVY_MEM_GIB=40 heavy-lock .tmp/p1c/measure-comp.sh`
  after the validation.
- 11:19-11:42 UTC: the compiled validation runs (RF_EXE=compiled; admitted after javac's tool build): panics 178 s (eval 418),
  intrinsics 1,008 s (eval 1,535), unwind 207 s (eval 358); user CPU 246 / 1,544 / 259 s (eval 593 / 2,238 / 468); peaks 7.9 /
  10.7 / 8.0 GiB (eval 8.6 / 11.4 / 8.6). `.tmp/val/cmp.sh`: every file of the work dirs equal (21, 22, 22: the IR `SAMPLE.ours.ll`,
  the record, build-run.log, the captures, std-iface.edn, std-names.edn, front.tsv, mono.log, upstream-defs.txt) but the expected:
  `std-crates-native.log` (the line `rust-front: RF_EXE: the front compiled, ...`), `batch.log` (the probe state's name: its key
  holds `setting RF_EXE=compiled`, by design, above) and panics' `core-attrs.log` (the first run regenerated the kit's
  core-attrs.edn, the later found it current). The kept probe states (`.tmp/val/*.state/SAMPLE.KEY.edn`) equal with the key replaced;
  their inputs differ by that setting alone. **Equal: no fix needed.**
- Found on the way, the kit's, not RF14a's: core-attrs.edn was regenerated (its key moved: arbace/rust/front/mono.ae changed through
  the merges since 1967be4e8) to `{}` ("0 functions' attributes", every file "not a module file"), because the kit's
  `.tmp/rust-front/core/modules.txt`, copied from rust-threads-1207, names that worktree's paths. The validation ran on the empty
  attributes on both sides (equal); for the timing both files are made afresh here, evaluated then compiled and compared
  (`.tmp/val/attrs.sh`, HEAVY_MEM_GIB=8; the kit's earlier files kept in `.tmp/val/kit-before/`).
- 11:47-12:30 UTC: `.tmp/val/attrs.sh`: core/modules.txt and core-attrs.edn made afresh, evaluated (2,000 s, 2.6 GiB) then compiled
  (589 s, 2.3 GiB): modules.txt equal (380 modules, this worktree's paths), core-attrs.edn equal (10,598 functions' attributes,
  764,730 bytes, byte for byte rust-threads-1207's kit copy too) and its key equal; modules.txt.err differs by the evaluator's
  warnings alone (`recur arg for primitive local`, `Reflection warning`: the compiled front prints none). A second equality.
- 12:31 UTC: the timing queued (`HEAVY_MEM_GIB=40 heavy-lock .tmp/p1c/measure-comp.sh`; .tmp/p1c/run.out, threads.time), behind a
  gate build, javac's tool build and two repr-java jobs.
- 14:15-16:35 UTC: **the timing**, threads' whole front compiled (`.tmp/p1c/measure-comp.sh` under `HEAVY_MEM_GIB=40 heavy-lock`,
  admitted 14:15 after 1 h 44 m in the queue; RF11_GOMEMLIMIT 40960MiB, GOGC 200, RF11_PROCS 8, RF11_BATCH 1, the kit's copies with
  core-attrs made afresh): exit 0, **2 h 19 m 22 s wall (8,362 s), 16,170 s user + 64 s system CPU (194%), peak RSS 33.8 GiB**
  (35,403,616 kB). front.tsv: `own facts ... vtables 40/40; core's bodies from the pack 0, built natively 3258`;
  `threads/threads.ours.ll` sha256 **163e8572e9af...**, byte for byte the Mac's evaluated run of queue 632b (2026-12-08, at
  c084e662a, the callonce fix this branch holds through main): a third equality, on the whole front.
- The references: the Mac's evaluated runs at 40960MiB and 8 procs, 632 (N 13) 1 h 53 m, 18,065 s user, 40.8 GB, and 632b (the same
  code and output as this run) **2 h 11 m 33 s, 17,631 s user, 40.6 GB**; 12-07's 6 h 34 m (75,031 s user) at 7000MiB was GC-bound.
  Against 632b: wall +6%, user CPU -8%, peak -17%, across two machines (the Mac VM's 8 cores against this host's EPYC 7763). On this
  host, evaluated against compiled at one configuration, the samples gained 1.5x to 3.4x in wall (panics 418/178 s, intrinsics
  1,535/1,008, unwind 358/207, core-attrs 2,000/589). threads' run is one batch process at 194% CPU, 2 h 18 m in build-run.
- 16:41-16:47 UTC: why threads gained less than the samples: `perf record -F 99` of a compiled panics run (`.tmp/val/perf.sh comp
  panics`, HEAVY_MEM_GIB=12; the executable is stripped, its functions resolved by `go tool addr2line` from the pclntab at
  +0x400000; `.tmp/val/perf-comp-panics.summary`): **the evaluator's frames 0%** (Compiler_CodeOp, _Frame, _EvalFn; 81% of the
  evaluated front's samples on 12-08); Go's runtime 42.9% (GC mark and scan 23.1%), arbace/lang 16.3% (the compiled functions' calls
  `Compiler_AOTF*`, casts, `InstanceOf`, the persistent maps, seqs), arbace/jrt 13.0% (monitors, CurrentThread, String), the front's
  own packages `aot_arbace_rust*` under 0.1% of self time. The compiled front is now bound by the runtime and the collector, which
  threads' 34 GiB heap weighs more on.
- No evaluated rerun of threads on this host: the result is ambiguous across machines (the Mac's 2 h 11 m against this host's
  2 h 19 m), but the profile answers the question it would ask (the evaluator is gone; what is left is the runtime's and the GC's),
  and it would hold a 40 GiB slot for about 3 to 5 hours into the night shift's gate build, gate and Ghidra re-judge. Left as an
  option for a quiet day slot (`.tmp/p1c/measure-comp.sh` with RF_EXE unset and ARBACE_HOST_EXE the main checkout's stage 0).
- Next: RF14's further steps (doc/rust/FRONTEND-SURVEY.md): the runtime's share (GC: the heap, the allocation rate; the reader's
  EDN parsing of std-iface.edn and the record, lazy std data), not the front's code. The branch is ready to merge into next: its
  changes are arbace/rust/front/build.ae (the boxed loop local), bin/lib/repr-rust/compiled.bash and bin/rust-front (opt-in, the
  default unchanged), all `arbace_crop_paths`', and this file (to drop or move into doc/rust/ at the merge).
