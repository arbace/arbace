# JavaScript onto the core: a brief (CR11, queue 758)

Status: a brief with a pilot, 2026-12-18, branch `core-js-brief-758-1218` from 335e703a6 (the core chain's tip), this host
(arm64, stage 0, light runs). **Ruled (the user, 2026-12-18): CR11-J1 to CR11-J12, all (a)**, "start now" (§11); J-S1 is queue
782 (doc/core/SPEC.md §29.1-§29.7), J-S2 queue 797 (§29.8-§29.13: the twin below is go/arbace/corejs, tools/jscore removed). As the brief was written, what was built carried the recommended option, was marked EXPERIMENTAL, and nothing ran it: no
check, gate step or key. The model is queue 706's CR9b
brief. CR11 has put OCaml, Python, Go, Wasm and Haskell onto the core (doc/core/SPEC.md §22-§28), each crop's machine its
oracle. JavaScript is not in doc/core/PLAN.md yet. The user's scope for the crop is single-page HTML+WebGPU apps and Bun apps.

A file of its own, not a SPEC section, for three reasons:

- A brief comes before its slices. What the SPEC records is built and specified; this file is mostly a plan and open
  decisions.
- Its plan, corpora and costs have no place in the SPEC.
- The SPEC's tail (§26-§28) is where the five crops' branches meet. A new file conflicts with none of them.

When the user rules, slice 1's SPEC section takes over what was ruled, as §26-§28 did for the five crops, and this file stays as
the record of the brief.

## 0. Measured (2026-12-18, this host)

**Slice 1's round trip** ran on stage 0 through the pilot's `test/core/jspilot.ae` (since J-S1, queue 782, it is
`arbace.kernel.js`, doc/core/SPEC.md §29, and the pilot's file is gone):

- The steps: jsi's IR, lowered onto the core, printed, read back by `arbace.kernel` with no problem, printed again to the same
  bytes, lifted back to the js dialect, and printed by `arbace.js.dialect` byte for byte as jsi printed it.
- **All 10 own cases and all 1,029 units of the essential corpus pass.** The corpus is `test/js/essential-eval.txt`'s IDs
  deduplicated, plus test262's harness files.
- jsi lowers in 0.7 s for the batch; the judge takes 56 s on stage 0.
- Another 25 units (QuickJS's per-function files and strict runs of both-mode files) were lowered in their run's own mode for
  slice 2. All 25 pass, in 36 s.

**The census** of the 1,029 units: 174,544 core operations, of which **16,172 (9.3 %) are operations no core table defines**.
These are listed in §5.

**Slice 2's evaluator**, `tools/jscore`, is a twin over jsi's machine attached through jsi's AOT registry (§8). It ran test/js's
essential eval plan of 1,027 runs, test262's and QuickJS's:

- 42 runs are syntax-negative tests that jsi's front end rejects, so they have no unit to lower.
- **970 runs had every function of their unit on the core.**
- **15 were refused** and ran on jsi's machine, all class `:op`. The 15 units hold:
  - `js.module-body` (11 units);
  - `js.import-call` (4 units, one of them also a module);
  - `scf.loop :copy-record` (1 unit).
- **All 1,027 verdicts (outcome and missing column) equal jsi's** in all 3 rounds with the final twin and index, and in the 9
  rounds of earlier builds after the index was keyed right (§10).
- **All 10 own cases print their `.out` byte for byte with `interp-static 0`**, so no function ran on the machine.
- 493 of the 970 runs also ran test262's harness on the core. The other runs are strict runs, whose harness units were lowered
  sloppy only, so the harness ran on the machine.

**Generators and async functions** run on the core: 309 `dc.capture :shots :one` operations in the census. This is the first
crop to lower one-shot captures (SPEC §19.8 notes that none had). Their suspension is jsi's own `iter.Pull` coroutine, reached
as a leaf (§4.3).

**The controls.** Each changes the core unit and none changes jsi's IR, and each changes the run:

- a binary operator flipped (`===` to `!==`);
- two operands of `+` swapped;
- a finally's region emptied;
- `:tail` dropped (the result is a RangeError, Maximum call stack size exceeded).

Two other controls are refused and the unit then runs on jsi's machine, equal:

- an operation the twin does not know (`core.constant`), class `:op`;
- a header saying strict for a sloppy run, class `:key`.

Two semantics-preserving edits (operands of `i + ''`, a break's label to an equivalent one) printed the same, as they should; the
script's controls avoid them.

**Times** (least of N, on a loaded host: load average 8 to 12 on 8 cores, seven agents):

- The batch's per-run time summed over the 970 attached runs (least of 3): jsi 3,477 ms and the final twin 3,303 ms. A
  build before the key check gave 2,893 ms.
- The units one by one: from 0.16x to 1.2x of jsi's, all within the noise.
- The heaviest unit, own:tail-calls: 326 ms on jsi and 378 ms on the twin. An earlier round gave 732 ms and 602 ms.
- Registering all 992 units at start costs the twin 0.55-0.71 s, and its batch peaks at 200 MB against jsi's 113 MB.
- The twin counts no steps (§8, J9), which favours it.
- The verdict: **the same order of speed**. A quiet measurement is the main host's (§12).

**The jsi that judged** is this tree's (335e703a6): built into `.tmp/758/jsi` (`jsi_key` 00ba2ddaf1989b2e…, a light Go build
of the crop, 4.7 s on a warm cache), checked on closures.js and control.js before use. It is not queue 699's build.

## 1. jsi's IR and machine

### 1.1 The IR

The IR is the `js` dialect (doc/js/SPEC.md §11.2), with **125 ops** (`test/js/dialect.edn`, `go/arbace/js/ir`'s table).
`jsi lower FILE` prints a unit.

- **Structure.** One `js.func` a function, in preorder, the script or module body first. Each func carries:
  - `:kind` (21 kinds: normal, arrow, method, the constructors, generator, async and their combinations, class-fields,
    static-block, eval, script, module);
  - `:strict`, `:slots`, `:regs`, `:captures`.
- **Values.** The IR is structured: regions with no branches, and every SSA value a JS value numbered per function.
- **Bindings.** lower's scope analysis resolves them:
  - static slots (`get-local`, `set-local`);
  - cells for captured bindings (`new-cell`, `get-cell`, `get-captured`);
  - the global record (`global-*`);
  - and, only where `with` or a sloppy direct `eval` can intervene, a lookup by name through run-time records (`name-*`,
    `ref-*`, `scope-record`, `with`).
- **Completions.** Abrupt completions are control ops:
  - `break` and `continue` to a label's, loop's or switch's `:id`;
  - `return`;
  - `throw`;
  - `try` with handler and finally regions;
  - `result`, a value region's value.

### 1.2 The machine

The machine is closure compilation over heap frames (doc/js/SPEC.md §11.4):

- **Completions.** Each op is compiled to a Go closure returning a value and a completion `Ctl`: normal, break, continue,
  return, throw, or tail. A throw's value sits in the agent's register (`ag.Abrupt`, `Catch`, `ThrowValue`).
- **Calls.** Strict tail calls return `CtlTail` to a trampoline in `[[Call]]`.
- **Suspension.** Generators and async functions run their whole body on a Go coroutine (`iter.Pull`, `rt/coro.go`), and
  `js.yield` and `js.await` suspend it.
- **The object model.** ECMA-262's internal methods (`[[Get]]`, `[[Set]]`, `[[DefineOwnProperty]]`, …), with Proxy and
  accessors running user code (§11.5).
- **Staged definitions** (§11.6). Each op's case is a function `op_X(ag, f, static, operands…, regions…)`, and rt exports it as
  `AOTCase_X` with its statics' maker `AOTStatic_X` for js2g, the AOT compiler.
- **The AOT registry** (`rt.AOTRegister`, `rt.AOTRegisterShape`, `aotattach.go`) attaches compiled bodies to known units, all
  or nothing per unit. The pilot's twin reuses it unchanged (§8).

## 2. The lowering (test/core/jspilot.ae, EXPERIMENTAL)

As the pilot built it. J-S1 (queue 782) made it `arbace.kernel.js` (arbace/kernel/js.ae): the same table, the suspensions as
§19.1's suspend, the header's `:key`; doc/core/SPEC.md §29 is its record.

The unit's shape follows Python's slice 1 (SPEC §26.2):

- one core unit per source text, with header `{:source {:crop :js :unit ID :goal G :strictness S}}`;
- each `js.func` becomes a `unit.js` operation carrying the func's attributes;
- every operation carries `:js NAME`, the op it came from and the lift's key;
- a control op's `:id` and `:target` become `:label`;
- doubles become `(float "TEXT" f64)`, since kernel data has no doubles;
- `:loc` is `[:js START END]`.

The table, by family:

| js ops | core operation | fit |
|---|---|---|
| const | `core.const` | defined |
| concat | `str.concat` | defined |
| get-local, set-local, init-local, completion, this, param, rest, new-target, callee | `place.get` / `place.set` | defined (frame places) |
| new-cell, get-cell, set-cell, init-cell, get-captured, set-captured | `place.cell` / `place.cell-get` / `place.cell-set` | defined (CR7-M3's cells) |
| global-get, global-typeof, global-set, global-init | `unit.global-get` / `unit.global-set` | defined |
| global-declare | `unit.global-declare` | **new** (`unit/var`) |
| name-*, ref-*, var-set, annexb-set | `place.lookup` | **new** (`place/lookup`) |
| eval, eval-declare | `core.eval` | **new** (`core/eval`, 6 crops) |
| binary, unary, to-numeric, get-named, get, set-named, set, delete*, super-get*, super-set*, iteration's ops, array-append, copy-data-properties, object-rest, using | `obj.send` | defined (dispatch by name; user code may run) |
| typeof | `obj.tag` | defined |
| inc, dec | `num.generic` | **new** (`num/generic`) |
| define-field, define-method, set-function-name, class-fields | `obj.property` | **new** (`obj/property`) |
| set-prototype, super-base, super-constructor | `obj.proto` | **new** (`obj/proto`) |
| class, class-extends | `obj.class` | **new** (`obj/class`, 10 crops) |
| object, array, arguments, regexp, template-object, private-name | `obj.new {:class …}` | defined |
| private-get, private-set, private-in, private-*-add | `obj.get` / `obj.set` / `obj.is` | defined (brand-checked fields) |
| closure, method | `obj.closure {:apply :js}` | defined |
| call, new, super-call | `core.call-indirect {:apply :js}` | defined |
| if, cond | `scf.if {:truth :js}` | defined |
| and, or, coalesce, default, optional | `scf.and` / `scf.or` / `scf.elvis` | defined |
| loop, for-in, for-of | `scf.loop` | defined (`scf/iterate` for for-of, J10) |
| switch | `scf.switch {:match :strict-equal}` | defined |
| label, break, continue | `scf.block` / `scf.break` / `scf.continue` | defined |
| block, scope-record, with | `scf.scope` | defined |
| try (catch) | `dc.prompt {:tag "js"}`, handler region | defined (CR9b-7 (a)) |
| try (finally); try (both) | `dc.wind` (before, body, after); its body one `dc.prompt` | defined |
| iterator-guard, dispose-scope | `dc.wind` | defined |
| throw, throw-error | `dc.abort {:tag "js"}` | defined |
| return, derived-return | `core.return` | defined |
| result | `scf.yield` | defined |
| generator-start, yield, await | `dc.capture {:shots :one :tag "js-gen"/"js-async"}` | defined (one-shot) |
| import-call, import-meta / module-body | `unit.import` / `unit.init` | defined |
| debugger | `core.hint` | defined |
| pending | `core.trap` | defined |
| func | `unit.js` | **new** (the crop's unit, as `unit.python`) |

## 3. What the core needs for JS: the fit

### 3.1 Closures and cells

The cells fit as they stand:

- A captured binding is a cell held in a frame slot, and a closure carries its captured cells by index. That is CR7-M3's
  `place.cell` and `obj.closure` as defined.
- The TDZ is a hole value: `:tdz` on the read raises a ReferenceError.
- `:per-iteration` slots get fresh cells each loop turn, which is CreatePerIterationEnvironment.

The one thing the core lacks is `:copy-record`: a loop whose per-iteration environment is a run-time record, because a sloppy
direct `eval` sits in the loop. The pilot refuses it (one unit). Its fit is `place/lookup`'s (§3.5).

### 3.2 Exceptions

- **Catch.** `try`/`catch` is one `"js"` prompt with a handler region given the exception, CR9b-7 (a)'s form for Java.
- **Finally.** A finally is `dc.wind`. Its after region runs on every exit of the body: normal, break, continue, return and
  throw.
  - The pending exit resumes unless the after region exits itself. That covers finally overriding a return (own:control's
    `over`) and swallowing a throw by a break (`swallow`).
  - `:keep-completion` keeps the completion value across a normal finally.
- **Both.** A try with both is a wind whose body is exactly the prompt.
- **Throwing.** `throw` is `dc.abort` to the `"js"` tag.

The pilot's evaluator runs all of these itself, not as leaves. The finally control is one of its controls.

### 3.3 Generators and async

These are one-shot control.

- A generator's or async function's body is the region of a one-shot prompt:
  - `generator-start` hands out the object and suspends;
  - `yield` and `await` are captures whose continuation is resumed once by `next`, `return`, `throw` or a promise's reaction.
- This is SPEC §19.3's compiled one-shot route, on Go's `iter.Pull`, which jsi already uses (§19.3 took the route from jsi).
- In the pilot the suspension is a leaf. jsi starts the coroutine and runs the function's body on it, and the body is the core's
  region. So the core evaluator's prompt, capture and resume (§19.8) are not exercised by JS yet. Slice 2 can keep it that way
  (J6).
- An async generator, `for await` and `await using` all ran equal.

### 3.4 The object model

- **Property access.** Access by key goes through the prototype chain, accessors and Proxy traps. It is `obj.send`, a dynamic
  dispatch that may run user code, never `obj.get` (a fixed field). The inventory says the same (test/core/inventory/js.edn).
- **Private names** (`#x`) are the only fixed, brand-checked fields: `obj.get`, `obj.set` and `obj.is`.
- **Gaps.** The descriptor model (data and accessor properties, attributes, extensibility, ordered own keys) and the
  replaceable prototype link are what the core lacks. They are the inventory's proposed `obj/property` and `obj/proto`: 3,330
  and 14 operations in the census.
- **Classes.** A class's constructor and prototype pair is `obj/class`, which 10 crops propose. Here it covers 43 operations.

### 3.5 Scopes by name and eval

- `with`, sloppy direct `eval` and Annex B's function-in-block make some names a run-time lookup through a chain of records.
  That is `place/lookup`: **7,448 operations, the largest new family**. It is dense in test262's sloppy and Annex B tests and
  absent from strict code.
- A direct eval compiles new code in the caller's context. That is `core/eval` (830 operations), which 6 crops propose. In the
  pilot the code eval makes runs on jsi's machine, as an unregistered unit.

### 3.6 Numbers and strings

- A numeric is an IEEE double or a BigInt, decided by its operands. `inc` and `dec` are `num/generic` (462 operations); the
  operators are `obj.send`, because ToPrimitive may call user code.
- Strings are UTF-16 code units (queue 699's branch works on their UTF-8 boundary). They are values the core never inspects.

### 3.7 The event loop is a host boundary

- **The model.** One thread runs each job to completion, and the queue drains when the stack empties. The inventory proposes
  `conc/job` for it (:concurrency :event-loop, D1).
- **jsi's split.** jsi keeps the loop in the host:
  - `ag.RunJobs` drains promise jobs;
  - `ag.RunEvents` runs timers, async waiters and agents' holds;
  - the page's world (JS7) and Bun's (JS10) add I/O and timers of their own.
- **In the pilot**, promise reactions are enqueued inside leaves (`await`'s case, Promise's built-ins), and the loop runs in
  jsi's driver around the core's code.
- **The recommendation** (J7): the core marks only the enqueue (`conc.job`, when a lowering needs one). The loop and its
  policy stay the host's, because the page's and Bun's loops differ, and neither is a language construct.

## 4. The gaps as candidates

The census of the 1,029 essential units, with each new operation's family in the inventory's terms:

| operation | count | candidate | in the inventory |
|---|---:|---|---|
| `place.lookup` | 7,448 | `place/lookup` | proposed, js only (INVENTORY.md: adopt) |
| `unit.js` | 3,499 | `unit/module` (the crop's unit) | as `unit.python`, `unit.ocaml`, `unit.go`, `unit.haskell` |
| `obj.property` | 3,330 | `obj/property` | proposed, js only (adopt) |
| `core.eval` | 830 | `core/eval` | 6 crops |
| `unit.global-declare` | 546 | `unit/var` | 7 crops |
| `num.generic` | 462 | `num/generic` | 4 crops (Scheme, Clojure, JS, Python) |
| `obj.class` | 43 | `obj/class` | 10 crops |
| `obj.proto` | 14 | `obj/proto` | proposed, js only (adopt) |

The other 158,372 operations (90.7 %) are operations the core's tables define:

- `test/core/flat.edn`, `cstruct.edn`, `managed.edn`, `control.edn` and `cr11.edn`;
- the largest are `core.const` 48,276, `obj.send` 26,710, `core.call-indirect` 21,825, `unit.global-get` 18,520,
  `place.get` 12,451 and `place.set` 11,182.

Two candidates are named but not yet used:

- `scf/iterate`, which Python proposed: JS's `for-of` maps to `scf.loop` with an iterator record kept in a slot. `scf/iterate`
  fits if adopted (J10).
- `conc/job` (§3.7).

## 5. The oracle

The oracle is **jsi per test**, as each CR11 crop has its machine:

- **The round trip** is held to jsi's own bytes. `jsi lower` prints the IR, and the lifted unit must print identically.
- **The run** is held to jsi's verdict for the same run, under the same driver (`run-batch`), and to each test's own verdict
  where the user ruled one (`test/js/check-eval.edn`, 92,614 rows, 92,587 :pass).
- The twin is jsi's driver with the core attached, so the outcome line has the same columns and harness. A difference is the
  core's.
- **What counts as on the core.** As queue 743 counts: a row is on the core only when the evaluator ran, meaning the unit
  registered, every function attached, and `interp-static 0` for it.

## 6. The corpora and their slices

All are read in place at the crop's pins (`bin/lib/repr-js/corpora.bash`, `test/js/corpora.edn`).

| corpus | size | slice |
|---|---|---|
| jsi's own run cases (`test/js/jsi/run/`) | 10 units | both slices; the twin's controls are built on two of them |
| the essential eval subset (`test/js/essential-eval.txt`) | 1,112 IDs; 1,029 units lowered; 1,027 runs | slice 1's and slice 2's essential step |
| QuickJS's tests (5 files, test_builtin.js split per function) | 26 runs | inside the essential subset |
| test262 at the pin | 57,601 files; the eval record's 92,614 rows | the nightly tier: round trip and run, main host |
| the AOT essential subset (`test/js/essential-aot.txt`) | 1,045 | not the core's (js2g's), named for contrast |
| the page programs (JS7, `test/js/essential-page.txt`) | 8 | slice J-S4, the event loop's boundary with the page |
| Bun's tests and apps (JS10-JS11, `test/js/essential-bun.txt`) | 15 (+13 AOT) | slice J-S4, with Bun's host |

## 7. The pilot

The pilot, function by function. Unit times are least of 7 for the whole unit, which is the time jsi's driver measures. The
host was loaded, so the times are only an order of magnitude.

| function (unit) | core ops | lowered | on the core | equal to jsi | unit time jsi / twin (µs) |
|---|---:|---|---|---|---|
| `sw` (own:control) | 33 | yes: `scf.switch`, `scf.break` | yes | yes | 2,965 / 1,086 |
| `fin` (own:control) | 7 | yes: `dc.wind` | yes | yes | (same unit) |
| `over` (own:control): finally's return wins | 5 | yes: `dc.wind` | yes | yes | (same unit) |
| `swallow` (own:control): finally's break swallows a throw | 9 | yes: `dc.wind`, `scf.loop`, `dc.abort` | yes | yes | (same unit) |
| `even` (own:tail-calls): strict tail call | 16 | yes: `core.call-indirect :tail` | yes; CtlTail to jsi's trampoline | yes | 326,074 / 378,395 |
| `viaAnd` (own:tail-calls): tail call in `||` | 14 | yes: `scf.or` | yes | yes | (same unit) |
| `counter` (own:closures) | 13 | yes: `place.cell`, `obj.closure`, `obj.property` | yes | yes | 6,550 / 1,025 |
| `test_for_in` (quickjs test_loop.js) | 260 | yes: for-in's `scf.loop`, `obj.property` | yes | yes | 2,380 / 2,343 |
| `test_try_catch8` (quickjs test_loop.js) | 39 | yes: `dc.prompt`, `dc.wind`, `dc.abort` | yes | yes | (same unit) |
| `g` (quickjs test_language.js): a generator | 3 | yes: `dc.capture :shots :one` | yes, its suspension jsi's coroutine | yes | 5,650 / 6,053 |
| `test_eval_closure` (quickjs test_closure.js) | 93 | yes | **refused, class `:op`**: `scf.loop :copy-record` (a sloppy eval in the loop); the unit ran on jsi's machine | yes | 3,172 / 2,015 |
| `test_cyclic_import.js` (quickjs, module) | — | yes | **refused, class `:op`**: `unit.init` (`js.module-body`) and `unit.import` (`js.import-call`) | yes | — |

Over the corpus, the unit counts for slice 2 are:

- 970 runs on the core and 15 refused:
  - 11 units holding `js.module-body` (the modules);
  - 4 holding `js.import-call` (one of them a module too);
  - 1 holding `:copy-record`.
- 42 have no unit (syntax-negative).

What the twin's evaluator decides itself:

- the dataflow: the SSA values in the frame's registers, numbered as jsi's;
- `scf.if`, `scf.and`, `scf.or`, `scf.elvis`, `scf.loop` (with per-iteration cells), `scf.block`, `scf.break`,
  `scf.continue`, `scf.switch`, `dc.prompt`, `dc.wind`, `dc.abort`, `core.return` and `scf.yield`.

Everything else is a leaf, jsi's case:

- The case's statics are rebuilt from the core operation's attributes through the js table's attribute kinds, never from jsi's
  IR.
- `scf.scope` and the region-taking leaves (`for-in`, `for-of`, `iterator-guard`, `with`, `scope-record`, `dispose-scope`,
  `derived-return`, `optional`) are jsi's cases with the core's region as their body.
- `js.block` goes through `AOTCase_block`, because the hole value is unexported.

`tools/jscore/pilot.sh JSI-DIR WORK` reruns the own cases and the six controls by hand, in about 4 s on a warm cache.

## 8. The twin (tools/jscore/main.go, EXPERIMENTAL)

The twin is jsi's command, with its package main printed as the library `aotjsi` (as `bin/lib/jsi/aot.bash` makes it for
js2g's programs), plus a driver.

At start, the driver reads an index of (source, goal, core unit) entries. For each entry it:

1. parses and lowers the source as jsi does;
2. computes the unit's key and each function's shape;
3. registers them (`rt.AOTRegister`, `rt.AOTRegisterShape`);
4. compiles the core unit's regions into `rt.Region`s.

Each function's body is the dispatcher, which finds its compiled region by the unit's key and the function's `:sym`. jsi is
unchanged; its key and records stay.

A unit with any function the evaluator cannot take is not registered, so it runs on jsi's machine and is logged as refused
with its class. The checks at registration:

- that the header's goal and strictness are jsi's unit's (class `:key`);
- that the core unit's functions are jsi's, in jsi's order;
- that no function uses more values than its frame holds.

Two of rt's internals are unexported:

- **the step counter (`ag.step`)**: the twin counts no steps, so a runaway loop meets only the CPU limit, not jsi's step limit
  (J9);
- **the hole value**: the twin enters blocks through jsi's case.

## 9. A staged plan with costs

The costs are in working days, as PLAN.md's CR11 is "L each".

| slice | what | cost | proof |
|---|---|---|---|
| **J-S1**, the round trip | `arbace.kernel.js` from jspilot.ae, under `arbace/kernel/`; the new operations defined in `test/core/cr11.edn` (§4); the round trip of the 10 own cases and the essential 1,029 units as a designed gate step; the census as a record | 2 | 1,029 of 1,029 byte for byte (done in the pilot) |
| **J-S2**, the evaluator | the twin as `go/arbace/corejs` with `bin/core-kernel js-run`; the index made by the step; per-(source, goal, strictness) lowering of the essential runs and test262's harness in both modes; the controls as a gate fragment; module bodies and `import()` through jsi's cases (J11) | 3 | 1,027 verdicts equal, `interp-static 0` on the own cases, controls differ (done in the pilot but for modules) |
| **J-S3**, test262 whole | the round trip and the run over test262's 57,601 files and the eval record's 92,614 rows, on the main host, nightly | 1 + machine time | every row equal to jsi's, each refused unit in a recorded class |
| **J-S4**, page and Bun | the page's programs and Bun's tests on the twin: the host's APIs (WebIDL bindings, Bun's layer) as leaves, the event loop at the host (J7) | 3-5 | the essential page and Bun rows equal |
| later (no row in PLAN §5) | the core's own evaluator taking families from jsi's leaves, `obj.send`'s property protocol first | XL | not costed here |

## 10. Risks

- **The leaves are jsi's cases**, so what they compute is equal by construction. The evidence that the core decides is the
  control and dataflow that the evaluator owns, plus the controls, as in CR11-P15 (a). A later evaluator of its own (no row in PLAN §5) is
  where the object model's fit is truly tested.
- **The census's new families** are 9.3 % of the operations. Most of them (`place.lookup`, 46 % of the new) live in sloppy and
  Annex B code. If `place/lookup` is not adopted, every sloppy test with `with` or a direct eval stays refused.
- **Keys.** A unit's key is its source, goal and strictness. The pilot's first index paired 27 strict runs of both-mode files
  with their sloppy lowerings, and jsi's own lowering of the run made the key. The twin attached the sloppy core functions to
  strict runs, and 4 verdicts differed: a strict tail call, and three strict-only errors.
  - The twin now holds each core unit's header (`:goal`, `:strictness`) to jsi's unit for the run and refuses a mismatch,
    class `:key`. On the first index it refuses 6 and differs on none.
  - The step must lower per (source, goal, strictness). jsi's strictness includes a `"use strict"` directive (QuickJS's files
    run in sloppy mode but are strict units).
- **jsi moves.** Queue 699's branch changes 840 lines of jsi. The core's table follows the dialect's 125 ops: a new js op is a
  refused op (class `:op`) until the table grows, never a silent fall-back.
- **Speed and memory.**
  - Deep recursion costs the twin more Go stack per JS call, because its regions are nested closures.
  - Registration is 0.55-0.71 s for 992 units.
  - The batch peaks at 200 MB against jsi's 113 MB.
- **The step limit** (J9).
- **The event loop's policy** differs between the page and Bun. Putting it in the core would freeze one of them (J7).

## 11. Decisions for the user (CR11-J1 to CR11-J12): ruled, all (a) (the user, 2026-12-18)

The user ruled every decision (a) on 2026-12-18; what was built already carried the recommended option.

**DECISION CR11-J1: JavaScript in CR11.**
- (a) **The sixth crop of CR11, now: slices J-S1 and J-S2 as the five crops had, jsi its oracle.**
- (b) After the core's own evaluator (no row in PLAN §5), so that JS lands once on an evaluator of the core's own. [As put to
  the user, 2026-12-18: "After CR12's own evaluator, so that JS lands once on an evaluator of the core's own." CR12 is PLAN §5's
  native back end for the flat dialect, not an evaluator.]
- (c) Not on the core: JS stays on jsi alone.
- *Recommended: (a).* The pilot shows the fit costs little: 90.7 % of the operations are defined today, and slice 1's round
  trip is already whole on the essential corpus.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J2: the unit.**
- (a) **One core unit per source text, each `js.func` a `unit.js` operation (the crop's own unit, `unit/module`, as
  `unit.python`), every operation's `:js` the lift's key.**
- (b) `js.func` as the core's `core.func` with parameters: FunctionDeclarationInstantiation (arguments, defaults, TDZ) spelled
  in the core. It is a larger lowering with no oracle gain at slice 1.
- (c) One unit per function: the unit's key no longer jsi's.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J3: property access and the object model.**
- (a) **`obj.send` for every access that may run user code (get, set, delete, operators, iteration's steps); adopt
  `obj/property` (descriptors, defines) and `obj/proto` (the prototype link) and `obj/class` as definitions.**
- (b) A JS family of its own (`obj.js.*`): no sharing with Python's and Clojure's dynamic dispatch.
- (c) Everything through `obj.send`, defines included: no new operation, but `obj.send` no longer says whether user code may
  run.
- *Recommended: (a)*, as the inventory proposed.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J4: names looked up at run time.**
- (a) **Adopt `place/lookup` for `with`, sloppy direct eval's bindings and Annex B (`name-*`, `ref-*`, `var-set`,
  `annexb-set`, `scope-record`'s records).**
- (b) Desugar them to `obj.send` over record objects. The records become objects the program never sees, which is wrong for
  `with`'s unscopables and eval's var hoisting.
- (c) Refuse them, class `:lookup`. Every sloppy test with `with` or a direct eval stays on jsi.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J5: exceptions and finally.**
- (a) **A `"js"` prompt with a handler region for catch (CR9b-7 (a)'s form), `dc.wind` for finally, a both-try as a wind
  whose body is exactly the prompt, `dc.abort` for throw.**
- (b) Completions as dataflow (a completion record value threaded through regions), as jsi's `Ctl`: closer to the spec's
  text, but a second control channel beside the core's.
- *Recommended: (a).* The pilot's evaluator runs it, and the finally control shows the after region is the core's.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J6: generators and async.**
- (a) **`dc.capture :shots :one` (tag `"js-gen"` or `"js-async"`), its suspension jsi's coroutine at slice 2 (a leaf), the
  core evaluator's one-shot route (§19.8) only when the core's own evaluator (no row in PLAN §5) replaces the leaves.** [As
  put to the user, 2026-12-18, and ruled: "... the core evaluator's one-shot route (§19.8) only when CR12 replaces the leaves."
  CR12 is PLAN §5's native back end for the flat dialect, not an evaluator.]
- (b) At slice 2, the core's own `dc.prompt`/`dc.capture`/`dc.resume` on iter.Pull, with jsi's generator objects driving
  them: two coroutine owners for one body.
- (c) A state-machine lowering of generator bodies into `scf` (as regenerator does): no control dialect, a much larger
  lowering.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J7: the event loop.**
- (a) **A host boundary: promise jobs and events enqueued inside leaves, `RunJobs` and `RunEvents` the host's (jsi's driver,
  the page's world, Bun's layer), `conc/job` adopted as the enqueue's name only when a lowering needs it.**
- (b) The queue in the core (`conc.job` to enqueue, a drain operation at the unit's end): one loop policy for page and Bun.
- (c) Nothing named: jobs stay entirely inside leaves.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J8: where the evaluator meets jsi.**
- (a) **Its own package and driver over jsi's AOT registry (`rt.AOTRegister`, `rt.AOTRegisterShape`), jsi unchanged, as
  CR11-P13 (a).**
- (b) A hook in jsi's machine: jsi's key moves for nothing the registry does not give.
- (c) The evaluator inside package rt: rt's internals reachable, but jsi's key carries the core's code.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J9: the step counter.**
- (a) **Export `rt.AOTStep(ag)` (one line in rt; jsi's key moves once, its records unchanged); the twin counts a step where
  the machine does.**
- (b) No count, as the pilot does: a runaway loop meets only the CPU limit.
- (c) The twin's own counter and limit: different numbers from jsi's.
- *Recommended: (a)*, at J-S2.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J10: `for-of`.**
- (a) **`scf.loop` with the iterator record in a slot, as the pilot does; `scf/iterate` left to Python's ruling.**
- (b) Adopt `scf/iterate` with Python's: one iteration operation for both.
- *Recommended: (a)* until Python's `scf/iterate` is ruled, then (b) if it is adopted.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J11: modules.**
- (a) **`unit.init` (`js.module-body`) and `unit.import` taken by the twin through jsi's cases at J-S2 (the module's region
  the core's), linking and loading the host's.**
- (b) Modules stay on jsi's machine, a recorded class.
- *Recommended: (a).* It is the 15 refused units' main class, and it is cheap.
- *Ruled: (a), the user, 2026-12-18.*

**DECISION CR11-J12: the essential step and the tiers.**
- (a) **The essential gate: the round trip of the 10 own cases and the 1,029 essential units (about a minute on stage 0) and
  the twin's run of the 1,027 essential runs (seconds), each with its controls; test262 whole nightly on the main host.**
- (b) Test262 whole in every gate: about 56x the round trip's time.
- *Recommended: (a).*
- *Ruled: (a), the user, 2026-12-18.*

## 12. What the main host owes

- The same runs on x86_64: the round trip, the twin's 1,027 runs and the controls.
- A quiet speed measurement: the twin against jsi, with the step count (J9).
- J-S3's whole test262 round trip and run, which this VM's 8 GiB cap and loaded cores do not suit.
- The gate's wiring of J-S1 and J-S2, after the user rules.

## 13. Not settled

- Whether TypeScript's units, which the strip makes into JavaScript before lower, need anything beyond JS's.
- WGSL is read and printed, never executed (JSS67 (a)), so it has no core semantics until a crop executes shaders.
- Where `arguments`' mapped object (parameters aliased to its indices) belongs: `obj.new {:class "Arguments"}` with cells, or
  a candidate of its own.
