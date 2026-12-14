# JavaScript and TypeScript as a crop: survey and plan

Status: survey and plan, 2026-12-01, at the user's request: JavaScript (with TypeScript) as a new crop, read, eval, AOT and print,
scoped by the user to two targets. This is a design document only. No code under `arbace/`, `go/`, `bin/`, `tools/`, `wasm/` or
`test/` changed. The only files written are this one, a journal entry and one AGENDA line. Nothing here is adopted: the decisions
are the user's, as proposals JSS1-JSS28 (§16). The milestones are JS0-JS12 (§15), with five optional ones.

**The user's decisions (2026-12-10; queue 658):** JSS1 (a), JSS2 (a), JSS4 (a), JSS5 (a), JSS6 (a) and JSS7 (a), as recommended;
JS0-JS2 (read and print) started. JSS3, JSS13 and JSS14 (the engine's route, eval's representation, AOT) are to be revised before
JS4 against the core's rulings of 2026-12-08 (doc/CORE-SURVEY.md, CRS1 (c), CRS2 (b)): no eval or AOT code until the user rules on
the revised options. §20, the refresh of 2026-12-10, restates the route (JSS29-JSS32), the facts and the keys, and adds JSS33-JSS35.

**The user's rulings on the refresh (2026-12-10, about 19:00 UTC; queue 658):** JSS29 (c), JSS30 (c), JSS31 (a), JSS32 (a), JSS33 (a),
JSS34 (a) and JSS35 (b), as recommended: eval and AOT go route (c), a core-shaped jsi, from JS4; JS1-JS3 first; Temporal is JS6T.

**The user's rulings of 2026-12-11 (queue 663; doc/js/SPEC.md §12.5):** JSS36 (a), JSS37 (b), JSS38 (a), and on the read level
JSS39 (a) (`CanBlockIsFalse` files not recorded: jsi's main agent can block), JSS40 (a) (test262's fixtures that read in neither
goal are input to their tests, not read cases), JSS41 (a) (TypeScript's read judged by the verdict, accept or reject; accept-grammar
n/a; the strip's invalid-js units count as passes) and JSS42 ((i) the strip's 127 decorator units n/a; (ii) its 49 other refusals
built as a transform, those TypeScript itself rejects verdict agreements), as recommended. Then on the read level's last classes
JSS43 (a) (the strip's invalid-ts refusals verdict agreements), JSS44 (a) (the 4 refusals whose tsc emit is invalid JavaScript n/a),
JSS45 (c) (of the strip's 7 other known units, the 3 that depend on the module options built, the 4 early errors tsc does not report
n/a) and JSS46 (a) (TypeScript's cases judged and read at their options, `@target` and `@strict`, each option-driven judgment with a
control; the 2 JSDoc types typescript-go's parser rejects too n/a), as recommended. Then on what those left JSS47 (a) (the 14
`unicodeExtendedEscapes` units n/a, the port following typescript-go), JSS48 (a) (the 4 TS2880 units and the 2 `duplicatePackage`
units n/a) and JSS49 (a) (the strip's 2 module-emit units n/a, as JSS44 (a)), as recommended. Then on JS5.8's two JSS50 (a) and
JSS51 (a) (QuickJS's `test_json` reading `stack` and `test_weak_ref` asserting reference counting, both n/a), as recommended. Then
on JS5.9's two JSS52 (a) (the `using` test without its `.js` extension out, as test262's runners leave it) and JSS53 (a) (QuickJS's
`test_line_column_numbers` n/a, as JSS50 (a)), as recommended.

The user's scope (2026-12-01, condensed in the brief): "Javascript is a mixed bag: the browser side is a markup mess imho, while it
is a thriving ecosystem for visually attractive pitches, supporting as a crop may yield funding. The server side is a dangerous
scaffolding, while the bun framework made this harness possible and indeed being excellent. So maybe the two areas of js i am
interested in at first are single page html+webgpu apps and bun applications." So two targets, in this order:

1. **Single-page HTML+WebGPU apps**: a canvas, `requestAnimationFrame`, input events, WebGPU and WGSL, assets by `fetch`, no
   framework, the DOM kept tiny. Visual pitches.
2. **Bun applications**: JavaScript and TypeScript as Bun runs them (TypeScript natively, by type stripping), Bun's own APIs
   (`Bun.serve`, `Bun.file`, `bun:sqlite`, `bun test`, its module resolution), Node's API only as far as Bun apps need it.

Not a general Node/npm crop, not DOM frameworks. Both targets sit on one shared core, an ECMAScript engine with read, eval, AOT
and print; this survey's main job is that core, and how thin each target's layer above it can be (§9, §10).

Base: branch `js-survey-1201` from `mac/next` `e5408d79a`. The work was reading and read-only host commands:

- this repo's CLAUDE.md, doc/wasm/WASM-SURVEY.md (§9 the browser side, §10.3, WAS15-WAS17, "As built: WA11, WA12"),
  doc/wasm/WAI.md §10 (the headless `gojs` world: the JavaScript value model, `jsrt`, the small `eval`, the page's fakes),
  doc/python/PYTHON-SURVEY.md (the summary, §6, "the design" of `go/arbace/clib`), doc/mlir/MLIR-SURVEY.md and
  `mac/riscv-survey-1201`'s doc/asm/RISCV64-SURVEY.md (the form), doc/CROPS-SCORE.md (the stages and their scores),
  `test/reap/cells.edn`, `test/crops/crops.edn`, `wasm/web/arbace.js`, `go/arbace/wai/{js,jsrt,jseval,gojs,gojspage,gojsnode}.ae`,
  `test/c/corpora.edn`'s `:quickjs`, `go/arbace/clib*`;
- QuickJS 2025-09-13, already on the host as the C crop's corpus (`modernc.org/ccorpus2@v1.6.0/assets/github.com/bellard/quickjs/`
  in the Go module cache, pin `:ccorpus2-v1.6.0`): its `test262.conf`, `test262_errors.txt`, `tests/`, `doc/quickjs.texi`,
  `Changelog`, the sizes of its parts;
- TamaGo's go1.27.1 tree (`/root/tamago-go`, pinned by `seed/goroot.sha256`): `src/unicode/tables.go`'s version,
  `src/vendor/golang.org/x/text/unicode/`;
- the host, read only: `command -v`, `node --version`, `node --help`, `node -p process.versions`, `apk info`, `apk search
  --no-network`, `free`, `df`;
- public web pages, read only (§19 lists each with its URL and the date): ECMA-262's draft, test262's README, INTERPRETING.md and
  LICENSE, goja's README and `tc39_test.go`, Sobek's README, engine262's README, Bun's LICENSE.md and docs (TypeScript, test runner,
  APIs) and its `test/` directory, esbuild's content-types page, the TypeScript 7.0 announcement and `microsoft/typescript-go`,
  test262.fyi (empty without its scripts), W3C's WebGPU Candidate Recommendation Draft, `gpuweb/cts`. Sourcegraph's anonymous
  search was tried for test262's file counts by directory and returned nothing (its backends were unavailable that hour); the counts
  below are therefore the README's and QuickJS's, marked **to verify** on the fetched pin.

No Arbace executable was built or run, nothing was built at all, no lock was taken, nothing was installed, cloned or downloaded.
A number from memory and not from a page or the host is marked **to verify**.

Words used throughout:

- **JS forms**: a JavaScript or TypeScript program as Arbace forms (§4), after ESTree's node names (JSS4), TypeScript's nodes after
  typescript-estree's.
- **repr/js**: the bridge between JS and TS text and JS forms (`bin/repr-js read|print|roundtrip|check`), one namespace
  `arbace.repr.js` with TypeScript as a dialect of it (JSS1).
- **jsi**: the engine, a light driver in hand-written Go held as Go forms (`go/arbace/js`), as oi, si, pyi and wai are: the lexer,
  parser, early errors, the IR compiler, the frame machine and the runtime (JSS3, JSS5, JSS13). The name follows goi, oi, si, pyi.
- **js2g**: AOT, the IR translated to Go forms and built by TamaGo's go (JSS14).
- **The page world**: jsi's host for target 1: `window`, a tiny `document`, one canvas, `requestAnimationFrame`, input events,
  `fetch` over mounts, `navigator.gpu` as recording fakes, a virtual clock: wai's `gojspage` world (WA11) made jsi's (JSS16).
- **The Bun layer**: jsi's host for target 2: Bun's globals and `bun:` modules, Bun's resolution, the WHATWG and Node pieces Bun
  apps use (JSS19).
- **Own verdict**: a test's verdict that no toolchain made (the user's ruling of 2026-11-07): test262's harness asserts and negative
  metadata, a test's `expect` calls, a program's exit status and output, a demo's stated frames.

Contents: Summary · 1 What parity means · 2 JavaScript and TypeScript, precisely · 3 The host, the sources and prior art · 4 The
forms · 5 Read and print · 6 eval: jsi · 7 AOT · 8 The corpora and the judges · 9 Target 1: the page · 10 Target 2: Bun · 11 What
the pitch can show, and when · 12 Independence and the oracle tier · 13 Layout, keys, row, gate and budget · 14 The standing goal
and when the crop enters the scores · 15 Plan (JS0-JS12) · 16 Proposals (JSS1-JSS28) · 17 What to decide first · 18 Risks ·
19 Sources · 20 Refresh, 2026-12-10 (write-ahead).

## Summary

- **One crop, one engine, two thin hosts.** `:js` ("JavaScript", TypeScript a dialect inside it): repr/js reads and prints JS and
  TS; jsi evaluates ECMAScript 2026 (the language, without ECMA-402's Intl); js2g compiles it to Go. Above the engine, two hosts:
  the page world (target 1) and the Bun layer (target 2). The REAP row is the core's (test262 by its own harness, QuickJS's own
  tests, the round trips) plus each target's corpus judged by its own verdicts (the demos' stated frames, Bun's `expect` calls).
- **The engine is Arbace's own (JSS3 (a)).** Spec-shaped Go forms, the abstract operations under ECMA-262's names, as wai's
  `jsrt` already is (4,585 lines of a JavaScript value model, a realm and a small evaluator exist in `go/arbace/wai`, WA11). The
  alternatives were weighed (§6.1): goja (MIT, pure Go) has no ES modules, no async generators, no WeakRef, no `v` flag and a .NET
  regex engine, which are the centre of both targets; QuickJS (MIT, on the host, near-complete test262) through the C crop has no
  AST for repr/js, keeps its objects in C memory behind a copying boundary, and would make the crop's semantics C's; engine262
  (MIT) needs a JavaScript engine to run, so it is a reading reference, and a later stress test once jsi runs it.
- **The parser lives in the engine (JSS5 (a)).** JavaScript's `eval`, `new Function` and dynamic `import()` need a parser at run
  time, and Bun runs `.ts` files directly, so the lexer, parser, early errors, TypeScript's stripping and the IR compiler are Go
  forms in jsi; `jsi dump` hands repr/js the trees as data, and repr/js (Arbace) owns the forms, mode `:full` and the printer. One
  parser, two consumers, no helper.
- **TypeScript is type stripping, as Bun does it (JSS6 (a)).** Types read into forms and printed back byte for byte; erased for
  eval; enums, namespaces, parameter properties and legacy decorators lowered as esbuild (and Bun's port of it) lowers them. No type
  checking; TypeScript 7 is now Go (`microsoft/typescript-go`, Apache-2.0, 7.0 released 2026-07-08), so a checker as Go forms is a
  later option (JS-T, optional).
- **Every judge at check time is an own verdict (§8, §12).** test262 (BSD-3, over 50,000 files, its harness and `negative:`
  metadata), QuickJS's six self-asserting test files (on the host, no fetch), Bun's test files by their `expect` calls, the demos by
  their authors' stated frames (WAS49 (a)'s two levels). node (on the host), bun (not on the host, not in apk) and a browser
  (Chromium with SwiftShader, in apk, not installed) only at the oracle tier. Independence 1 on every stage is reachable.
- **The pitch (§11).** Three demos, each a stage's exit: **JS3** (about 15-27 days in): a TypeScript + WGSL WebGPU scene built into
  a page by Arbace (read, stripped, printed), running in Chrome or Safari on the browser's own engine, with its source and its forms
  side by side; **JS8** (about 63-109 days in): the same page with a switch "engine: browser | Arbace", jsi built for js/wasm
  (alone, by TamaGo's go, no key window) running the same scene on the real GPU, the headless check proving both command streams
  equal frame by frame; **JS11**: a Bun app (`Bun.serve` + `bun:sqlite`) compiled by Arbace into one static executable, serving that
  page.
- **Plan (§15): JS0-JS12, about 96 to 168 working days**: the core 61-105 (JS0-JS2, JS4-JS6, JS9), target 1's layer 12-22 (JS3,
  JS7, JS8), the Bun layer 21-37 (JS10, JS11), the row 2-4. Read and print alone (JS0-JS3, 15-27 days) need no engine commitment and
  give the first pitch.
- **The scores (JSS2 (a)).** As MLIR's MLS2 (a) and RISC-V's RVS2 (a): built on a branch line, scored apart, entering
  `cells.edn` and `crops.edn` only at JS12, at or near 100.
- **To fetch, with the user's OK (JSS24)**: test262 at one commit; TypeScript's test cases (or typescript-go's); `webgpu.idl` and a
  pinned subset of webgpu-samples; Bun's repository at a tag (its `test/` and its own TypeScript, read only); optionally engine262,
  gpuweb/cts. For the oracle tier only: Chromium with SwiftShader (apk), a bun binary (GitHub release; Alpine has none), optionally
  esbuild, typescript, deno and quickjs-ng (apk).
- **To decide first (§17)**: JSS28 (parked or started), JSS3 and JSS5 (the engine and where the parser lives), JSS1-JSS2 (the
  crop and its entry), JSS6 (TypeScript's meaning), JSS18 (the pitch path), JSS24 (the fetches).

## 1. What parity means

As for the other crops (REAP): **read** turns source text into forms and rejects what the language rejects with the language's
error class and phase; **print** turns forms back into text, mode `:full` byte for byte, mode `:lines` read again to equal forms;
**eval** runs forms with the language's meaning; **AOT** compiles forms to a native executable with the same meaning. For JavaScript
the meaning is ECMA-262's, and the language's own conformance suite, test262, states it case by case: a JavaScript crop can be
judged by own verdicts from its first day, as WebAssembly's was.

What parity does **not** mean here:

- **Not Node, not npm.** No `npm install`, no lifecycle scripts, no `node_modules` populated from a registry at check time; the
  Bun layer resolves what a test or app carries with it.
- **Not the DOM.** Target 1's document is a canvas and a few elements (§9.2); layout, CSS, events beyond input, and HTML parsing are
  not modelled. A page's HTML is a template the build writes, not a language the crop reads.
- **Not the GPU.** No pixels at check time: a WebGPU app is judged by its command stream and by what its authors state (§9.4).
- **Not Intl.** ECMA-402 is parked (JSS8 (a)); `toLocaleString` and its kin take ECMA-262's non-Intl behaviour.
- **Not type checking.** TypeScript's meaning at run time is its stripped JavaScript (JSS6 (a)).

## 2. JavaScript and TypeScript, precisely

### 2.1 ECMA-262

- The living draft at tc39.es/ecma262 is "ECMAScript 2027 Language Specification" (read 2026-12-01: clauses 6-14 seen, Data Types
  and Values, Abstract Operations, Syntax-Directed Operations, Execution Contexts, Ordinary and Exotic Objects, Source Text, Lexical
  Grammar, Expressions, Statements and Declarations; the page's text is about 566,000 characters). The edition of June 2026 is
  ES2026 (**to verify**: the 17th edition's number and contents). The rest of the outline from memory (**to verify**): 15 Functions
  and Classes, 16 Scripts and Modules, 17 Error Handling, 18-19 the built-ins and the global object, 20 Fundamental Objects, 21
  Numbers and Dates, 22 Text Processing (String, RegExp), 23 Indexed Collections, 24 Keyed Collections, 25 Structured Data
  (ArrayBuffer, SharedArrayBuffer, DataView, Atomics, JSON), 26 Managing Memory (WeakRef, FinalizationRegistry), 27 Control
  Abstraction (iteration, Promise, generators, async functions), 28 Reflection (Reflect, Proxy, module namespaces), 29 the memory
  model; Annex B (web compatibility: legacy octal, `__proto__`, HTML comments, RegExp's legacy grammar, block-level functions in
  sloppy mode).
- The spec is **algorithmic**: every built-in and every runtime semantics is numbered steps over abstract operations. That is the
  shape jsi copies (names kept: `ToPrimitive`, `OrdinaryGet`, `EvaluateCall`, `PerformPromiseThen`), as wai's `jsrt` already does
  for its subset; a spec change maps to a function.
- What makes it big is breadth, not depth: about 1,600 built-in properties (**to verify**), two grammars per goal symbol (Script and
  Module, strict and sloppy, with `[Yield, Await, In, Return]` parameters), early errors as static semantics, Annex B's carve-outs.

### 2.2 test262

- `tc39/test262`, BSD-3-Clause ("Copyright (C) 2012 Ecma International", read 2026-12-01). The README: "as of May 2025 the suite had
  over 50,000 individual test files". QuickJS's manual: "the 77000 tests" (its runs, sloppy and strict counted apart). By directory
  (from memory, **to verify** on the pin): `test/built-ins` about 33,000, `test/language` about 17,000, `test/intl402` about 3,500,
  `test/annexB` about 1,100, `test/staging` about 2,500 (staging holds tests not yet reviewed; QuickJS's 45 of 54 known failures are
  in `staging/sm`).
- Each file carries YAML front matter (INTERPRETING.md, read 2026-12-01): `negative: {phase: parse|resolution|runtime, type:
  SyntaxError|...}`; `includes:` (files of `harness/`, evaluated after `assert.js` and `sta.js`); `flags:` `onlyStrict`, `noStrict`,
  `module`, `raw`, `async` (loads `doneprintHandle.js`; the test calls `print('Test262:AsyncTestComplete')` or a string starting
  `Test262:AsyncTestFailure:`), `generated`, `CanBlockIsFalse`, `CanBlockIsTrue`, `non-deterministic`; `features:` (gate tests by
  proposal); `locale:`. A test without `noStrict`, `onlyStrict`, `module` or `raw` runs twice, the second time with `"use strict";`
  prepended.
- The host defines `print` and `$262`: `createRealm`, `detachArrayBuffer`, `evalScript`, `gc`, `global`, `IsHTMLDDA` (optional),
  `AbstractModuleSource`, `agent` (`start`, `broadcast`, `getReport`, `sleep`, `monotonicNow`; in the agent `receiveBroadcast`,
  `report`, `leaving`): Atomics' tests run several agents (threads) at once.
- **Every case states its verdict**: a harness assertion throws `Test262Error`, a negative test names the phase and the error's
  constructor, an async test prints. No reference engine is needed to judge any of it.

### 2.3 TypeScript, as Bun runs it

- Bun's docs (read 2026-12-01; "Install Bun v1.4.5" in the page header): Bun runs `.ts`, `.tsx`, `.mts`, `.cts` directly,
  top-level await, JSX, imports with `.ts` extensions; the recommended tsconfig has `"moduleResolution": "bundler"`,
  `"allowImportingTsExtensions": true`, `"verbatimModuleSyntax": true`, `"noEmit": true`. Bun's LICENSE.md: "Bun's JS transpiler,
  CSS lexer, and Node.js module resolver source code is a port of Evan Wallace's esbuild project".
- esbuild's content-types page (read 2026-12-01): types are removed, no type checking; namespaces, enums, const enums and
  experimental decorators are converted to JavaScript; `emitDecoratorMetadata` and `.d.ts` emission unsupported; each file in
  isolation (`isolatedModules`); `useDefineForClassFields` decides class fields' define or assign semantics; only some tsconfig
  fields are read (`experimentalDecorators`, `target`, `useDefineForClassFields`, `baseUrl`, `paths`, `jsx*`, `alwaysStrict`,
  `strict`, `verbatimModuleSyntax`, `extends`); `.ts` and `.tsx` parse generics differently.
- Node 26.13.1 on the host strips types itself (`--experimental-strip-types`, `--no-strip-types` in `node --help`;
  `process.versions.amaro` 1.1.11): Node's default refuses non-erasable syntax (enums, namespaces with values, parameter
  properties) unless transformation is asked for (**to verify** on Node 26's docs). Bun's (esbuild's) behaviour, which lowers them,
  is the one this crop follows (JSS6).
- TypeScript 7.0 (2026-07-08, the announcement) is "a native port of TypeScript built in Go" (`microsoft/typescript-go`,
  Apache-2.0, the staging repository closed and to be archived in September 2026; development back in `microsoft/TypeScript`).
  It removes `target: es5`, `moduleResolution: node10`/`classic`, AMD/UMD/System output and more. It matters here for two reasons:
  its parser is the reference grammar for TS syntax, and a type checker as Go forms is no longer a translation job (JS-T).

### 2.4 WebGPU and WGSL

- W3C's WebGPU is a Candidate Recommendation Draft of 16 November 2026 (`https://www.w3.org/TR/2026/CRD-webgpu-20261116/`), its
  conformance suite `gpuweb/cts` (BSD-3-Clause, TypeScript, runnable standalone or inside WPT). WGSL's draft is at
  `gpuweb.github.io/gpuweb/wgsl/`. The API is given as WebIDL (`webgpu.idl`), which WAS16 (c) already proposed to read as data.
- The single-page pattern is WASM-SURVEY §9.1's (one canvas, `requestAdapter`, `requestDevice`, `configure`, one command encoder a
  frame, `queue.writeBuffer`, input into a key map, assets by `fetch`); for a JavaScript app the same, with no linear memory: the
  JS holds the GPU objects directly.

### 2.5 Bun

- Bun is MIT; it statically links JavaScriptCore and WebCore (LGPL-2) and a table of MIT, BSD, Apache-2.0 and ICU-licensed
  libraries (LICENSE.md, read 2026-12-01). This crop reads only Bun's own MIT code and tests, never WebKit's.
- Its APIs (docs, "Bun APIs", read 2026-12-01): `Bun.serve`, `$` (shell), `Bun.build`, `Bun.file`/`Bun.write` (and
  stdin/stdout/stderr), `Bun.spawn`/`spawnSync`, `Bun.listen`/`connect`, `Bun.udpSocket`, WebSocket (client and in `Bun.serve`),
  `Bun.Transpiler`, `Bun.FileSystemRouter`, `HTMLRewriter`, `Bun.WebView` (a headless browser), `Bun.password`, `Bun.hash`,
  `Bun.CryptoHasher`, `Bun.sha`, `Bun.CSRF`, `bun:sqlite`, `Bun.SQL`, `Bun.redis`, `bun:ffi`, `bun:test`, `Worker`, `Bun.plugin`,
  `Bun.Glob`, `Bun.Cookie`/`CookieMap`, Node-API, `import.meta`, utilities (`Bun.version`, `Bun.sleep`, `Bun.randomUUIDv7`,
  `Bun.gzipSync`, `Bun.semver`, `Bun.TOML.parse`, `Bun.markdown`), `bun:jsc`.
- `bun test` (docs, read 2026-12-01): Jest-compatible (`describe`, `test`, `expect`, `mock`/`jest.fn`, `beforeAll`...`afterAll`,
  `aroundEach`/`aroundAll`, snapshots), files `*.test.*`, `*_test.*`, `*.spec.*`, `*_spec.*`; a failing test makes a non-zero exit;
  `--timeout` (5,000 ms default); `--check` type-checks test files first.
- Bun's repository `test/` (read 2026-12-01): `js/bun/` (Bun's APIs), `js/node/` (Node's), `js/web/` (Web APIs such as `fetch`),
  `js/first_party/`, `js/third_party/`; beside them `bundler`, `cli`, `napi`, `v8`, `regression`, `integration`, ...; `harness.ts`
  (helpers imported as `"harness"`), `expectations.txt`, `flaky-tests.txt`. The tests import `bun:test`: **each test states its
  verdict by its `expect` calls**.

## 3. The host, the sources and prior art

### 3.1 The host (read only, 2026-12-01)

| item | state |
|---|---|
| `node` | v26.13.1 (`nodejs-26.13.1-r0`), V8 14.6.202.34-node.40, ICU 78.3, Unicode 17.0, amaro 1.1.11 (its type stripper) |
| `bun` | absent; Alpine has no `bun` package (`apk search --no-network -e bun`: nothing) |
| in apk, not installed | `deno-2.7.4-r6`, `esbuild-0.27.1-r8`, `typescript-6.0.3-r0`, `quickjs-0.20260604-r0`, `quickjs-ng-0.18.0-r0`, `chromium-158.0.8127.88-r0` with `chromium-swiftshader` and `chromium-headless-shell`, `mesa-vulkan-swrast-26.3.1-r0` (lavapipe), `vulkan-tools` |
| QuickJS sources | 2025-09-13, in the Go module cache as `modernc.org/ccorpus2@v1.6.0`'s asset (MIT; the C crop's `:quickjs` corpus): `quickjs.c` 56,029 lines, `libregexp.c` 3,280, `libunicode.c` 2,123, `dtoa.c` 1,620, `run-test262.c` 2,302, `test262.conf` (style new, async and module yes; 41 features skipped: Temporal, decorators, ShadowRealm, the Intl features, `explicit-resource-management`, `iterator-sequencing`, `json-parse-with-source`, `upsert`, `import-defer`, `source-phase-imports`, ...), `test262_errors.txt` (54 known failures: 45 `staging/sm`, 7 `annexB/language`, 2 `built-ins/Atomics`), `tests/` (13 files, 4,864 lines), `repl.js` (1,292 lines) |
| Go's Unicode | TamaGo go1.27.1's `unicode` tables are Unicode 17.0.0; `src/vendor/golang.org/x/text/unicode/{norm,bidi}` (normalization) |
| memory, disk | 62 GB, about 38 GB available; `/` 82% used, 38 GB free |

### 3.2 Engines and tools (prior art; licences as read)

| project | what | licence | conformance (as read) | role here |
|---|---|---|---|---|
| **QuickJS** (Bellard), 2025-09-13 | C engine, bytecode, refcount + cycle GC; no AST (parses straight to bytecode) | MIT | near-complete test262 bar its skipped features; 54 known failures; RegExp `v` flag, modifiers, `RegExp.escape`, Float16Array, `Promise.try`, JSON modules in its last release | design reference (shapes, atoms, `libregexp`, `dtoa`); its tests a first corpus (on the host); a second engine through the C crop optional (JS-Q) |
| **QuickJS-ng** | QuickJS's community fork | MIT | about 94 known failing tests (a third-party mirror of its docs; **to verify**) | none, the oracle tier optionally (apk) |
| **goja** (`dop251/goja`) | ES5.1(+) in pure Go, "most of ES6, still work in progress" | MIT | its test262 run skips: modules (by flag and path), async iteration but `for-await-of`, `built-ins/Async*`, WeakRef, FinalizationRegistry, SharedArrayBuffer, Atomics, `regexp-unicode-property-escapes`, `regexp-v-flag`, `regexp-modifiers`, `regexp-duplicate-named-groups`, `regexp-match-indices`, resizable ArrayBuffer, decorators, ShadowRealm, Temporal, import attributes, `import.meta`, dynamic import (its `tc39_test.go`); regexp2 (.NET semantics) with known incompatibilities | Go-side design reference (values as Go interfaces, the compiler to closures); not vendored (JSS3) |
| **Sobek** (`grafana/sobek`) | goja's fork for k6 | MIT | adds "experimental ESM support", no event loop | as goja |
| **engine262** | ECMA-262 in JavaScript (`.mts`), "100% Spec Compliance", speed a non-goal | MIT | the spec's own shape | reading reference; run on jsi later (JS-E) |
| **Boa** (Rust) | | MIT/Unlicense | 94.12% of test262 at v0.21 (2025-10-22) | none |
| **esbuild** (Go) | bundler, TS stripping | MIT | | reading reference for TS lowering; its Go as forms an option (JSS5 (b)) |
| **typescript-go** (Go) | TypeScript 7's compiler | Apache-2.0 | TypeScript's own suite | reference grammar for TS; a checker as Go forms optional (JS-T) |
| **Bun** (Zig + JavaScriptCore) | the target 2 runtime | MIT (JSC LGPL-2) | | the semantics of the Bun layer; its tests the corpus; a reference run at the oracle tier |
| **V8 in node 26** | on the host | | | the oracle tier's reference runs (`:node`) |

### 3.3 What Arbace already has

- **wai's headless `gojs` world** (WA11, doc/wasm/WAI.md §10; `go/arbace/wai`, 4,585 lines of Go forms): a JavaScript value model
  (`js.ae`: undefined, null, booleans, numbers, strings counted in UTF-16 units, symbols, objects with ordered own properties,
  prototypes and class slots), a realm after ECMA-262's algorithms with their names (`jsrt.ae`: Object, Function, Array, three typed
  arrays, Number, Boolean, String, Symbol, the errors, Date, Promise with microtasks, Math, console, timers, TextEncoder/Decoder,
  crypto), a small JavaScript evaluator (`jseval.ae`, WAS43: "It is not a JavaScript engine"), Node's `fs` callback API over mounts
  (`gojsnode.ae`), **the page's recording fakes** (`gojspage.ae`: `window`, `document` with one canvas, `navigator.gpu` and every GPU
  object, `requestAnimationFrame`, input events, the bridge's decoder), and an event loop on a virtual clock (WAS44 (a)). The scene
  (`wasm/demo/scene`, Go) runs 90 frames on it against its authors' stated frames (WAS49 (a)).
- **The shim** (`wasm/web/arbace.js`, 526 lines, and `index.html`): Arbace's own JavaScript, today checked only by its import list
  (WAS17 (a): "No JavaScript runs at check time"). With jsi, it runs at check time: WAS17 (b) comes for free (§9.5).
- **The light-driver pattern**: oi, si, pyi, wai, x86i, a64i: hand-written Go held as Go forms, built alone by TamaGo's go, in
  `arbace_crop_paths` (no key moves), judged by own verdicts. pyi is the closest model: an IR compiled from the forms and a frame
  machine with heap frames (PYS7), a runtime of about 142,000 lines of Go forms (`go/arbace/py`), an AOT from the IR to Go forms
  (`arbace/python/aot.ae`).
- **C libraries through the C crop** (`go/arbace/clib`, PYTHON-SURVEY "The design"): SQLite 3.50.4's amalgamation (public domain),
  bzip2, xz, zstd as ci's node programs, interpreted or compiled by cf2g, called from Go glue. `bun:sqlite` sits on the same SQLite.
- **The C crop already reads QuickJS** (read and print, 10 units; three of them at eval): the C crop's corpus, not a JS engine.
- **Go's own `net/http`, `crypto`, `compress`, `time` (with embedded tzdata), `math/big`, `strconv`, `unicode` (17.0) and vendored
  `x/text/unicode/norm`**: the Bun layer's and the engine's libraries, in TamaGo's tree, no new dependency.

## 4. The forms (to settle in `doc/js/SPEC.md`, JS0)

- **Node names after ESTree** (JSS4 (a)): `Program`, `VariableDeclaration`, `FunctionDeclaration`, `ArrowFunctionExpression`,
  `ClassBody`, `PropertyDefinition`, `PrivateIdentifier`, `ImportDeclaration`, `ChainExpression`, ... as keywords: `(js/program
  :module [...])`, `(js/call (js/member (js/id "console") "log") [(js/str "hi")])`. ESTree is what acorn, Babel, ESLint and
  typescript-eslint share; its TypeScript extension (typescript-estree: `TSTypeAnnotation`, `TSInterfaceDeclaration`,
  `TSEnumDeclaration`, `TSModuleDeclaration`, `TSAsExpression`, `TSSatisfiesExpression`, ...) covers TS. The spec's grammar
  productions (b) are too fine (cover grammars, `[Yield, Await]` variants) and esbuild's or TypeScript's internal trees (c) are
  their implementations' choices.
- **What the forms keep**: every syntactic distinction that changes meaning or that a printer needs to give the text back: the
  goal (script or module), a directive prologue (`"use strict"` with its quote), parenthesized expressions where they matter
  (`(a, b)` against a sequence, `(function(){})` against a declaration, optional chains broken by parens), numeric literals'
  spellings (`0x10`, `1_000`, `1e3`, legacy octal), string escapes, template raw strings, regular expressions' source and flags,
  ASI (where a semicolon was inserted), `let` as an identifier in sloppy code, Annex B's forms. TypeScript's types as forms under
  `ts/`.
- **Modes** (as repr/go and repr/python): `:lines` (positions, no layout: read back to equal forms), `:full` (comments, spacing,
  semicolons, quotes, trailing commas: printed back byte for byte).
- **Early errors** (static semantics: duplicate lexical declarations, `await` in the wrong context, invalid assignment targets,
  octal in strict code, label sets, `super` outside methods, regular expression syntax) are the reader's; a test262 negative test
  of `phase: parse` passes the read level when the reader rejects it with that constructor (SyntaxError; ReferenceError for the
  early ones Annex B names).

## 5. Read and print

### 5.1 The pipeline (JSS5 (a))

1. **jsi's front end, in Go forms**: the lexer (Unicode identifiers from Go's 17.0 tables, the regexp-or-division context, template
   nesting, HTML-like comments, hashbang), the parser (recursive descent over ECMA-262's grammar with cover grammars, ASI, the
   TypeScript grammar after typescript-go's parser), early errors, TypeScript's stripping and lowering (§5.3). Fast and small: the
   same code serves `eval` at run time.
2. **`jsi dump FILE`**: the tree as data (node kind, fields, positions, the `:full` layer's tokens and trivia), as `go/arbace/repr/go/
   godump` dumps go/ast for repr/go's native reader.
3. **repr/js** (`arbace.repr.js`, Arbace): the dump to JS forms, the `.ae` layout, the printer (forms to JS or TS text), the
   round trip and the checks. It never parses JavaScript itself.

Alternative (b), esbuild's parser vendored as Go forms through repr/go: a second, independent reader at check time (it would count
as Arbace's, as go/parser does for repr/go), at the cost of vendoring and following a large Go program whose AST is built for
bundling (it drops comments and parentheses: no `:full` layer). Alternative (c), typescript-go's parser as forms: the reference for
TS syntax itself, but a Go module of the size of the whole compiler. Both stay readings; a cross-check reader can come later at the
oracle tier (node with acorn or TypeScript's own parser, recorded as packs).

### 5.2 Print

Forms to text in Arbace (`arbace.repr.js.print`): `:full` byte for byte from the layer; `:lines` with a canonical layout (as
Prettier's choices: two spaces, double quotes, semicolons; the user's taste can decide). Parentheses inserted where precedence
needs them; ASI hazards (a line starting with `(`, `[`, `` ` ``, `+`, `-`, `/`) guarded. TypeScript printed as TypeScript, and
stripped JavaScript printed from the stripped forms (the page build, §9.1).

### 5.3 TypeScript's stripping (JSS6 (a))

A forms-to-forms transformation in jsi's front end (Go) mirrored by `arbace.repr.js.strip` (Arbace), the two compared on every TS
file of the corpora (the same output forms): types, interfaces, type aliases, `declare`, `abstract`, access modifiers, `!`, `as`,
`satisfies`, non-null assertions, type-only imports and exports, `this` parameters, overload signatures and generics removed;
enums (numeric with reverse mapping, string, `const enum` inlined within the file and otherwise kept as an object, as esbuild does
under `isolatedModules`), namespaces with values, parameter properties, and legacy decorators (`experimentalDecorators`) lowered;
class fields under `useDefineForClassFields` from tsconfig (define by default). `.d.ts` files read and printed only. JSX parked
(JSS1: no framework target).

### 5.4 The read judge (own verdicts)

- Every positive test262 file read in both goals its flags name, printed in both modes, `:full` byte for byte, `:lines` read
  again to equal forms; every `negative: {phase: parse}` file rejected with its constructor (`phase: resolution` is eval's: module
  linking).
- TypeScript's corpus (TypeScript's `tests/cases/conformance` and `compiler`, Apache-2.0, or typescript-go's `testdata`; JSS24) read
  and printed the same way; its error baselines give the files TypeScript rejects syntactically (own verdicts: the expected
  diagnostics are written in the suite); the semantic diagnostics are not this crop's (no checker).
- The stripping judged by eval: a stripped program's run (its own asserts) is the verdict; Node's and esbuild's stripped text are
  the oracle tier's comparison only.

## 6. eval: jsi

### 6.1 The route (JSS3)

| | (a) own engine | (b) goja/Sobek as Go forms | (c) QuickJS through the C crop | (d) engine262 |
|---|---|---|---|---|
| conformance to reach | all of ES2026 by test262, built in order | ES5.1 + most of ES2015 at once; modules (Sobek's ESM experimental), async generators, WeakRef, FinalizationRegistry, Atomics, the newer RegExp flags and property escapes still to build | near-complete at once (54 known failures, skipped features) | the spec's own |
| licence | Arbace's | MIT | MIT (on the host) | MIT |
| independence (crops-score) | 1 (TamaGo's go, Arbace's forms) | 1 (vendored Go forms, as `tamago/cmd`) | 1 (ci, cf2g, TamaGo's go) | 0 at check time (needs node) unless run on jsi |
| repr/js | its parser is the engine's (§5.1) | goja's parser (otto's lineage) gives an AST with positions; a converter | QuickJS has **no AST**: a parser needed anyway | engine262's parser, in JS |
| interop with Go hosts (page world, Bun layer, WebGPU fakes) | native: values are Go values | native, in goja's representation | through clib's boundary: objects in C memory, copies, a C API (`JS_NewObject`, `JS_SetPropertyStr`...) for every host function | n/a |
| performance (estimates) | an IR interpreter in Go, 20-60x V8's optimizing tiers, near goja's; AOT 2-5x better | goja's (6-7x otto's, "not a replacement for V8") | cf2g's Go of a fast C interpreter: perhaps 2-10x native QuickJS; ci interpreted: unusable for test262 | far too slow |
| spec-shaped | yes (§2.1) | no (goja's own structure) | no | yes |
| what the crop proves | an ECMAScript engine in Arbace's own pipeline | that repr/go vendors goja | that the C crop runs a 56,000-line C program (the C crop's showcase, not JavaScript's) | |

**Recommended: (a)**, starting from wai's value model and realm (moved to `go/arbace/js`, wai's `gojs` then a host of jsi, §9.5).
(b)'s head start covers what is easy and leaves exactly the two targets' centre (modules, async, weak references, Unicode RegExp)
to be built inside a design that is not Arbace's and not the spec's, behind upstream's moves (goja or Sobek). (c) is attractive as
a second engine (optional JS-Q: QuickJS 2025-09-13 through ci and cf2g, its test262 run as a differential, and the C crop's
largest program) but not as the crop's engine: it gives no AST, its objects live behind a copying boundary that every WebGPU call
and every `Bun.file` would cross, and the JavaScript crop's semantics would be C code's. (d) is read, and run on jsi as a stress test
once jsi is complete (optional JS-E: engine262's own runner on jsi running test262 on engine262).

### 6.2 Shape (JSS13 (a))

- **The IR**: jsi's front end compiles the forms' tree (in Go, so that `eval` works at run time) into a register-or-stack IR per
  function (scope analysis done: each binding a slot, a closure cell, a global or a with/eval dynamic lookup; TDZ checks where not
  provably needed; `arguments` mapped or unmapped), cached by the source's digest.
- **The frame machine**: heap frames, so a generator, an async function and an async generator are a suspended frame (pyi's PYS7);
  `yield*` and `await` resume by re-entering the frame. Completion records as Go returns plus an exception channel (a thrown JS value
  is a Go panic only across host boundaries, as wai's `*JSThrow`).
- **Objects**: ordered own properties with a shape (hidden class) shared by objects built alike, indexed elements in a dense
  array when possible, exotic objects (Array's `length`, String, arguments, integer-indexed typed arrays, module namespaces, bound
  functions, Proxy) as Go types implementing the internal methods (`[[GetOwnProperty]]`, `[[DefineOwnProperty]]`, `[[Get]]`,
  `[[Set]]`, `[[Delete]]`, `[[OwnPropertyKeys]]`, `[[Call]]`, `[[Construct]]`).
- **Strings** (JSS9 (a)): UTF-16 code units, a Latin-1 compact form when every unit fits a byte, ropes for concatenation; lone
  surrogates representable (Go strings cannot hold them as UTF-8, so (b) WTF-8 would need care at every boundary).
- **Numbers**: float64; Number::toString's shortest round trip (Go's `strconv` gives the digits, the spec's format is ported),
  `toFixed`/`toPrecision`/`toExponential` exact (QuickJS's `dtoa.c` as reference); `parseFloat` and literals correctly rounded;
  BigInt over `math/big`.
- **Memory** (JSS11 (a)): Go's GC; `WeakRef` over Go's `weak.Pointer`, `FinalizationRegistry` over `runtime.AddCleanup` (both in
  Go since 1.24, **to verify** in TamaGo's 1.27.1 tree), WeakMap as an ephemeron table swept at a host hook; `$262.gc` runs
  `runtime.GC` and drains the cleanups. KeepDuringJob (WeakRef's liveness until the end of the job) by the job queue.
- **The job queue and the clock** (JSS12 (a)): one agent a goroutine with its own loop: microtasks (promise jobs), then a macrotask
  (timers, I/O completions, a frame); the virtual clock of WAS44 (a) under checks, the real clock when a person runs an app;
  test262's agents and SharedArrayBuffer over Go memory with `sync/atomic`, `Atomics.wait` on a condition.
- **Modules**: ECMA-262's records (Source Text Module Records, cyclic module records with Tarjan's DFS, top-level await's async
  evaluation, import attributes and JSON modules, dynamic `import()`, `import.meta`), the host's resolution hook (the page's URLs,
  Bun's resolution).
- **RegExp** (JSS10 (a)): an own backtracking engine in Go forms after the spec's pattern semantics (22.2.2: the matcher
  continuations), compiled to a small bytecode as QuickJS's `libregexp` does (its 3,280 lines a design reference): flags `dgimsuvy`,
  lookbehind, named groups (duplicates in alternatives), modifiers `(?i:)`, `\p{...}` and the `v` flag's set operations and string
  properties, Annex B's legacy grammar for sloppy patterns. pyi's `sre.ae` is the precedent of a regex engine written as Go forms.
- **Unicode**: identifiers, case mapping (with SpecialCasing), property escapes and `String.prototype.normalize` from Go's 17.0
  tables and the vendored `norm`; the properties Go's tables lack (Script_Extensions are there; the emoji sequence properties of the
  `v` flag and some binary properties are not, **to verify**) from the UCD 17.0 files, generated into a table as data (a fetch, or
  derived from QuickJS's `libunicode-table.h` if its Unicode version matches: **to verify**).
- **Date**: the spec's time values, local time from Go's `time` with embedded tzdata, `Date.parse` for the spec's format and the
  formats V8 accepts that test262 does not test (an implementation-defined class).

### 6.3 Breadth, in order

1. JS4 (the core): values, objects, functions, closures, `this`, scopes and TDZ, strict and sloppy, exceptions, the operators and
   coercions, labelled control flow, `with`, direct and indirect `eval`, getters and setters, Object, Function, Array, String,
   Number, Boolean, Symbol, Error and its kin, Math, JSON; test262's host (`print`, `$262` but agents).
2. JS5 (the rest of the language): iterators, generators, destructuring, spread, classes (private names, static blocks,
   accessors, `super`), tagged templates, Promise, async functions and generators, `for await`, Proxy and Reflect, Map, Set, WeakMap,
   WeakSet, WeakRef, FinalizationRegistry, ArrayBuffer (resizable, transfer), the typed arrays (Float16Array), DataView, Atomics and
   SharedArrayBuffer with `$262.agent`, BigInt, modules, `globalThis`, iterator helpers, `Array.fromAsync`, `Promise.try`,
   `Error.isError`, `Math.sumPrecise`, `Uint8Array`'s base64, explicit resource management (`using`) if in ES2026 (**to verify**).
3. JS6: RegExp, Unicode, Date, the number conversions' exact corners.
4. Out (JSS7 (a), JSS8 (a)): test262's stage-3 features (decorators, ShadowRealm, `import-defer`, source phase imports, Temporal if
   not stage 4 at the pin: **to verify**), `intl402/`. Not recorded, so not counted (RVS2's rule).

### 6.4 The hosts

- **test262's** (`arbace.js.test262`'s runner, jsi's `$262`): §2.2.
- **QuickJS's tests**: their `assert.js` (43 lines) and a `print`; `test_language`, `test_builtin`, `test_closure`, `test_loop`,
  `test_bigint`, `test_cyclic_import` need nothing of `qjs`'s `std` and `os` (4,864 lines with the rest; `test_std`, the two worker
  tests and `test_bjson` are out: QuickJS's own modules). Available today, no fetch.
- **The page world** (§9) and **the Bun layer** (§10).

## 7. AOT (JSS14 (a))

- **js2g**: jsi's IR translated to Go forms, a function a Go function over jsi's runtime (a compiled interpreter at first, as pyi's
  AOT and w2g began), then the cheap wins: inline caches keyed by shape at property sites, small-integer fast paths, direct calls to
  known closures. Built by TamaGo's go with jsi's runtime; `eval` and `new Function` in an AOT program fall back to jsi's
  interpreter in the same process (it is linked in).
- **Units**: a test262 file (its harness included) a program, cached by key; GT8's shape packages (WAS50 (a)'s precedent) once the
  cost is measured. A Bun app a program; a page's script a program built for `GOOS=js` (JS8's route, §9.6).
- **`--build-program` with `js/`** (JSS21 (a)): REAP7's user programs gain a JavaScript and TypeScript directory, compiled by js2g
  into the program: a Bun app as one static Linux executable (`bun build --compile`'s analogue), and later mixed programs (an Arbace
  namespace calling a JS module) at a key window.
- **Judge**: the same verdicts as eval, case for case; controls: an AOT program built with its translated functions detached must
  be refused by the AOT judge (WA's `as-interpreted` control).
- (b) no AOT cell (n/a by design) would cap completeness without by design at 75% of the row's cells' worth; (c) JS through Java forms
  and j2g would make every dynamic operation a Java one, then a Go one.

## 8. The corpora and the judges

| corpus | where | size | levels | own verdict | licence |
|---|---|---:|---|---|---|
| **test262** | fetch, one commit (JSS24) | over 50,000 files (README, May 2025); 77,000 runs (QuickJS) | read, print, eval, AOT | harness asserts, `negative:`, `print` for async | BSD-3 |
| **QuickJS's tests** | on the host (`:ccorpus2-v1.6.0`) | 6 runnable files, about 2,700 lines; `repl.js`, `microbench.js`, `examples/*.js` read and printed | all four | their `assert.js` | MIT |
| **Arbace's own JS** | `wasm/web/arbace.js`, Go's `wasm_exec.js` (TamaGo's tree) | 526 + 575 lines | read, print; eval at JS7 (§9.5) | the shim's checks; wai's js corpus | Arbace's; BSD-3 |
| **TypeScript's cases** | fetch: `microsoft/TypeScript` `tests/cases` at a tag, or typescript-go's `testdata` | tens of thousands of files (**to verify**) | read, print; the stripping by eval on the subset that runs | error baselines (syntax), runs | Apache-2.0 |
| **The demos** | `test/js/web/` (Arbace's own, TS + WGSL) | 3-5 scenes | all four | the authors' stated frames and digests (WAS49 (a)) | Arbace's |
| **webgpu-samples** | fetch, a pinned subset (helloTriangle, rotatingCube, texturedCube, computeBoids, gameOfLife, particles: **to verify**), with the npm modules they import (wgpu-matrix: **to verify**) | 6-12 samples | read, print; eval in the page world | none stated: the browser's recorded streams at the oracle tier (0.5), §9.4 | BSD-3 (**to verify**) |
| **Bun's tests** | fetch, a pinned tag's `test/js/bun/{http,sqlite,io,test,util,...}`, `test/js/web/{fetch,url,encoding,timers,...}` (JSS20) | a few hundred files (**to verify**) | read, print, eval, AOT | each test's `expect` calls; `expectations.txt` and `flaky-tests.txt` say what Bun itself does not pass | MIT |
| **Bun samples** | `test/js/bun-apps/` (Arbace's own: a server, a SQLite app, a CLI, a test suite) | 4-8 | all four | their `bun:test` files and stated outputs | Arbace's |
| **engine262** | fetch, optional | | read, print (an `.mts` corpus); JS-E | its runner | MIT |
| **gpuweb/cts** | fetch, optional | | read, print (a large TS corpus) | | BSD-3 |

The judges, every one an own verdict at check time:

- **test262**: a run passes when no `Test262Error` (or other) escapes, or when the named error escapes in the named phase, or when an
  async test prints the completion string; double runs counted apart (the `-strict` row); a test whose `features` are out of scope is
  not recorded (JSS7). Messages are not judged (test262 states none).
- **QuickJS's tests**: the file completes without an exception.
- **Bun's tests**: `bun:test`'s report, per test (`describe` path and name), from Arbace's own `bun:test` (written in TypeScript
  after Bun's documented semantics, §10.4); a file that needs something parked (napi, ffi, a child `bun` process, the network beyond
  loopback, `bun install`) is classed by reason, not recorded.
- **The demos**: two levels (WAS49 (a)): the authors' stated values (a matrix at frame N, a uniform written, the commands' count)
  and every frame's command digest from a run.
- **Controls** (GTS81 (a)): a test262 case judged against another case's metadata (a negative test run as positive must fail; an
  async test with its `print` removed must time out); a QuickJS test with one assertion inverted; a Bun test file with one `expect`
  flipped; the scene one frame off and without its key press (WA12's); a stripped TS file judged against another's run; an AOT
  program with its functions detached.

## 9. Target 1: the page

### 9.1 The page build (JS3)

`bin/js page DIR` (a person's tool and a check): reads the app's `.ts`/`.js` (and its WGSL as text), strips TypeScript, resolves
its imports (relative URLs and a small import map for vendored modules; no bundler, no npm), prints the JavaScript, and writes
`index.html` (a canvas filling the window, a `<pre>` console, `<script type="module">`), the assets and a development server's
manifest. Served by `bin/wasm serve` (WA12's, `net/http` on 127.0.0.1) by hand. The build is repr/js alone: no engine needed. The
browser runs the result on its own engine, so the first pitch needs only read, strip and print.

### 9.2 The page world (JS7, JSS16 (a))

wai's `gojspage` fakes (`window`, `document` with one canvas `screen`, `navigator.gpu`, `GPUAdapter` ... `GPUCanvasContext`, a
`CanvasRenderingContext2D` for text, `HTMLElement` for the rest; `requestAnimationFrame` stepped by the world; input events from the
driver's script; every call a line of the recording) become jsi's host, shared with wai (one model, two users). Added: `fetch` and
`Response` over the driver's mounts (`arrayBuffer`, `json`, `text`, `blob`), `createImageBitmap` from PNG and JPEG (Go's
`image/png`, `image/jpeg`), `ResizeObserver` and `devicePixelRatio` fixed per run, `performance.now` on the virtual clock,
`localStorage` in memory. The document stays tiny: `getElementById`, `createElement`, `appendChild`, `textContent`, `style`,
`addEventListener`, `classList`: what the pitches use, nothing of layout.

### 9.3 The WebGPU surface (WAS16 (c))

`webgpu.idl` (fetched, W3C licence: **to verify**) read as data into the fakes' table (every interface, method, attribute,
dictionary and enum), replacing `gojspage`'s hand-written `fakeSpec`: each call is checked against its IDL signature (argument
count, dictionary members known, enum values valid), which is WebIDL's conversion, not WebGPU's validation. **WebGPU's validation
rules** (a bind group matching its layout, a buffer's usage, a pass's attachments' formats) are a further, optional layer (JS-V):
the spec's validation algorithms for the objects the pitches use, so a broken pipeline is caught at check time rather than as a
blank canvas in a browser.

### 9.4 The judge with no GPU and no browser

- At check time: the app runs on jsi in the page world for N frames with a scripted input; its command stream per frame, the
  uniforms and buffers written (as bytes), the console and the fetched files are recorded. Arbace's own demos are judged by what
  their authors state (WAS49 (a)) and by digests; WGSL is judged as text (read and printed back, §9.7), not executed.
- **The recording wrapper**: a small JavaScript module (`test/js/web/record.js`, Arbace's) that wraps the real `navigator.gpu`
  objects in a browser and records the same stream. At the oracle tier, headless Chromium (`chromium-headless-shell` with
  `chromium-swiftshader`, WebGPU on SwiftShader's Vulkan) runs each page with the wrapper and N frames, recording the stream and the
  canvas's frames (WAS17 (a)'s pack); check time compares jsi's stream with the pack for the samples that state nothing
  (webgpu-samples: 0.5) and the images not at all (tolerances are the oracle tier's).
- On the Mac by hand: Safari and Chrome on Metal, a checklist as the box's Mac bundle has.

### 9.5 The shim runs (WAS17 (b), for free)

With jsi in the page world, `wasm/web/arbace.js` itself runs at check time: the Go side on wai (as today), the shim on jsi, the
module's `gojs` imports answered by the shim's own JavaScript instead of wai's Go copy of `wasm_exec.js`. The scene's frames,
already stated, are then judged through the browser's real glue: the shim's code is no longer only reviewed (WAS17 (a)'s "No
JavaScript runs at check time").

### 9.6 jsi in the page (JS8, the second pitch)

jsi is a light driver: built alone for `GOOS=js GOARCH=wasm` by TamaGo's go (a few MB of Wasm, **to measure**), it needs none of
Arbace's executable and so no key window (unlike WA9). In the page it runs the app's script with `navigator.gpu` and the canvas
proxied to the browser's real objects through `syscall/js` (setup calls direct; per-frame calls batched into WA12's command buffer
when profiling says so). The page offers "engine: browser | Arbace": the same `scene.js` on V8 or JavaScriptCore, or on jsi inside
them. Performance (estimate): a WebGPU scene's per-frame JavaScript is small (tens to hundreds of API calls, a few matrices); an
interpreter in Go compiled to Wasm runs it perhaps 50-200 times slower than the browser's JIT, which leaves a 60 Hz frame for
scenes whose JavaScript takes under about 0.1 ms in V8; a CPU-heavy simulation in JavaScript would not fit, and moves to a compute
shader, which is the WebGPU way anyway.

### 9.7 WGSL (JSS17)

(a) WGSL read and printed (a grammar of about 200 productions, **to verify**; `:full` byte for byte) as a sub-reader of repr/js, its
programs found in the apps' template strings and `.wgsl` files, judged by round trip and by the WGSL spec's stated grammar; the
WebGPU CTS's `shader/validation` cases (TS with WGSL text) as its corpus later. (b) A WGSL interpreter on the CPU (compute shaders'
results judged, vertex and fragment stages for small frames) is a crop's worth of work and parked (JS-W). Not a REAP row: WGSL rides
in target 1's corpus.

## 10. Target 2: Bun

### 10.1 How thin

The Bun layer is jsi plus host objects in Go forms; most of its surface is someone else's standard (WHATWG `fetch`, `Request`,
`Response`, `Headers`, `URL`, `URLSearchParams`, `Blob`, `FormData`, streams, `TextEncoder`, `AbortController`, `structuredClone`,
`crypto.subtle` in part) and Go's `net/http`, `os`, `crypto` and `compress` do the work. Estimated by piece:

| piece | over | size (estimate) |
|---|---|---|
| module resolution: ESM and CommonJS (`require`, `module.exports`, interop, `import.meta.dir`), `.ts`/`.tsx` loaders, tsconfig `paths`, `package.json` `exports`/`imports`/`main`, `node_modules` as carried | jsi's module host | medium |
| `Bun.file`, `Bun.write`, stdin/stdout/stderr, `Bun.Glob` | `os`, mounts | small |
| `Bun.serve` (routes, `fetch` handler, `Request`/`Response`, streaming bodies, WebSocket upgrade), `fetch` client | `net/http`, the WHATWG classes | large (streams dominate) |
| `bun:sqlite` (`Database`, `query`, `prepare`, `run`, `all`, `get`, transactions) | `go/arbace/clib`'s SQLite 3.50.4 (cf2g) | small-medium |
| `bun:test` (§10.4) | TypeScript, Arbace's own | medium |
| `Bun.password`, `Bun.hash`, `CryptoHasher`, `sha`, `randomUUIDv7`, `gzipSync`, `sleep`, `version`, `semver`, `TOML.parse` | Go's libraries | small each |
| Node compatibility: `node:fs`, `node:path`, `node:events`, `node:buffer`, `node:process`, `node:url`, `node:util` (the parts Bun apps in the corpus use) | the above | grows with the corpus, capped by JSS19 |

### 10.2 What is parked

`Bun.build` (the bundler), `$` (the shell), `Bun.spawn` (allowed only for Arbace's own executables at first), `bun:ffi`, Node-API,
`Bun.Transpiler` (beyond exposing the stripper), `HTMLRewriter`, `Bun.WebView`, `Bun.SQL`, `Bun.redis`, S3, `Worker` (until agents
are solid), `bun install` and every package manager behaviour, JSX, `bun:jsc`, `Bun.plugin`.

Parked too, for the tag (the user, 2026-12-12, JSS81 (a); revisited after the milestone): HTTP/2, HTTP/3 and QUIC, `node:http2`,
`node:cluster`, `node:inspector`, `node:vm`, `Bun.password` and `worker_threads`, which doc/js/SPEC.md §17.4's "What stays out"
had kept out as a design choice. Their rows are n/a as Bun's parked APIs (`test/js/divergences-bun.edn`'s `:parked`), only a row
whose sole reason is one of them; a row that also fails for an in-scope reason stays pending.

Not counted either (the user, 2026-12-12): a row whose expectation is Bun's own bug or JavaScriptCore's internal representation is
n/a, each row listed with its evidence (Node's or the specification's behaviour), as JSS80's are (JSS84 (a)); a row that allocates
2 GiB or more, beyond the sandbox's 4 GiB cap and jsi's 2^28-byte ArrayBuffer bound, is in a budget class outside the denominator,
each row listed (JSS85 (a)).

Rows that construct objects by the million and check that the resident memory stays bounded, which an interpreter cannot finish
within the cap, are a budget class outside the denominator too, each row listed with its iteration count and its measured time an
iteration, revisited once Arbace's own native back end exists (the user, 2026-12-12, JSS86 (a)); a row that reads JavaScriptCore's
heap API is JSS84's.

Parked for the Bun layer too (the user, 2026-12-13, JSS8 (a)): ECMA-402, Intl. A row that needs Intl is n/a
(`test/js/divergences-bun.edn`'s `:intl402`, 101 rows at the re-record of 2026-12-13, fuzzy-wuzzy.test.ts's load among them);
sweep-U's en-US Intl stays out.

Budget classes outside the denominator (the user, 2026-12-13): rows that are correct but slower under the interpreter, about 7 to
8 times native, than Bun's 5 s test timeout or the file's cap, each row listed with its measured time, revisited with Arbace's own
native back end (JSS88 (a), `:speed`); rows whose result depends on the host's load (a cap that stops a file sooner or later, a
timer's race), each listed with its measured time and cap (JSS89 (a): eval's `:unstable`, AOT's `:aot-capped`, `:aot-timing`,
`:aot-load`, `:aot-clock` and `:aot-flaky-http2`).

Bun's own list of flaky files, test/flaky-tests.txt, is honoured as its expectations.txt is (JSS72 (c)): a failing row of a listed
file is n/a, each row listed (the user, 2026-12-13, JSS91 (a); `:bun-flaky`).

Narrowed (the user, 2026-12-13, JSS98 (a)): only a row that varies here, with a passing and a failing run measured, is n/a as
flaky; a row of a listed file that fails every time is fixed, or classed with its evidence under the other rulings.

### 10.3 The sandbox (JSS19 (a))

The user called the server side "a dangerous scaffolding". A Bun app on Arbace runs with the page world's discipline: the file
system only through declared mounts (WAS45 (a)'s lexical sandbox, read-only mounts EROFS), the network loopback only unless a flag
opens it, no child processes but declared ones, no environment but declared variables. Checks always run so; a person running an
app opens what it needs (`--allow-net`, `--mount`), as Deno's flags do. This costs little (the hosts are Arbace's code) and is a
selling point Bun itself does not have.

Outside its mounts the sandbox is absent (the user, 2026-12-12, JSS82 (a)): a path outside every mount does not exist (ENOENT, as
a container's view has it), `/` is a virtual directory listing the mount points, a symbolic link whose target is absolute is
allowed when it resolves inside a mount, and nothing of the host leaks; this replaces EACCES outside the mounts, `process.chdir`'s
included. Rows that need what the sandbox lacks by design (`/proc`, spawning `/bin/sh` or another host program, a writable
`/bun/test`, `os.userInfo`'s USER and SHELL) are n/a in a sandbox-by-design class, each row listed with its reason (JSS83 (a)).

Unix-domain sockets (the user, 2026-12-13, JSS87 (a)) are allowed inside a read-write mount, as a file is, by JSS82 (a)'s model of
the file system: a socket path outside every mount does not exist (ENOENT). Bun.serve, Bun.listen, Bun.connect, fetch's unix
option and node:net over them are work, not a class.

Abstract-namespace unix sockets (the user, 2026-12-13, JSS92 (a)) live in a namespace private to the sandboxed run, invisible to
the host and to other runs: a name the run binds is found by the run's own connects alone.

The sandbox emulates owner mode bits (the user, 2026-12-13, JSS94 (a)): every file in the mounts appears owned by the guest (uid
and gid 1000, as the prelude reports), and the sandbox applies the owner's bits itself on open, access, readdir, traversal,
create, unlink, rename and exec, whatever the host's uid; EROFS still wins in a read-only mount. A verdict is so the same on a
host that runs as root and on one that does not; it amends JSS83 (a)'s n/a for mode bits that refuse (main's slice P).

Two parts of the guest's own are in the sandbox though no mount holds them (the user, 2026-12-13, JSS99 (a), amending JSS83 (a)):
`/proc/self/fd`, the guest's virtual descriptors with the guest's paths and nothing of the host, no other `/proc` existing
(bun:sqlite's open files among them, by guest path alone, and no synthetic `/proc/cpuinfo`: the user, 2026-12-14, JSS101 (a),
JSS103 (a)); and `/dev/full` beside `/dev/null`, a write to it failing with ENOSPC.
A simulated `/dev/zero` stands beside them, its zeros made by Arbace's own code, the host's device never opened and no other
device added (the user, 2026-12-14, JSS104 (a)).

A certificate BoringSSL loads and Go's crypto/x509 refuses for its iPAddress names (an IPv4-mapped IPv6, 5 bytes) loads in the
Bun driver (the user, 2026-12-13, JSS100 (a)): a patch of Go's crypto/x509 in the Bun driver's build alone, as JSS93 (a)'s.

Seven pieces of the Bun driver follow Bun's own code and stay, as code from Bun under its MIT license, named in their files' headers
and in LICENSE.md (the user, 2026-12-14, JSS105 (a): doc/js/SPEC.md names them); any further port needs the user's yes first.
Printing React elements in Bun.inspect waits until after the tag (the user, 2026-12-14).

Three more rulings of 2026-12-14 (the user, on the final record's last rows; the classes in test/js/divergences-bun.edn):
**JSS106 (a)**: fetch-backpressure.test.ts's memory window (225 MB, 30 s) is in the memory budget of JSS97 (a) at both levels, for those two
limits alone (`:resident-edge`). **JSS107 (a)**: three tests with very short limits of their own (a child's 500 ms, two TLS aborts' 50 ms) count
with the slow tests of JSS88 (a), their times listed (`:speed-start`, `:speed-handshakes`). **JSS108 (a)**: the test that waits for Bun's
private native source to call a method it plants is n/a (`:bun-internal`); the alternative, an object of our own built for that test, declined.
**JSS109 (a)** (the user, 2026-12-14, later): Bun's macros (an import `with { type: "macro" }`, a function run while the file is loaded, its result
put in its place) are parked with the bundler and the transpiler, refused by name; the one selected row that uses one, build-error.test.ts's
"import whose transpile log holds a resolve error", is n/a (`:parked-listed`); the alternative, building them, declined for the tag.

### 10.4 `bun:test`

Arbace's own module in TypeScript (`arbace/js/bun/test.ts`): `describe`/`test`/`it` (with `.skip`, `.only`, `.todo`, `.each`,
`.failing`, `.concurrent`, `.serial`), hooks, `expect` with Jest's matchers as Bun documents them (`toBe`, `toEqual`, `toStrictEqual`,
`toMatchObject`, `toThrow`, `toHaveBeenCalled*`, `resolves`/`rejects`, asymmetric matchers, `toMatchSnapshot` against the test's
committed snapshot file), `mock`/`jest.fn`/`spyOn`, `--timeout` on the virtual clock. Its report is the judge's input. Bun's own
implementation is Zig and C++; the semantics are its docs' and its tests' (Bun's `test/js/bun/test/` tests `bun:test` itself: the
module is judged by them).

### 10.5 Bun's tests as a corpus (JSS20)

A pinned Bun tag (the docs show v1.4.5 on 2026-12-01; **to verify** the tag), its `test/` read only. Selected by directory and
file: what exercises the APIs of §10.1 in-process. Each test's verdict is its `expect` calls; `expectations.txt` and
`flaky-tests.txt` name what Bun itself fails or flakes (cases recorded as Bun's own divergences, not counted against jsi).
`harness.ts` is Bun's helper library (MIT): read and run as it is where it uses no parked API, else a thin Arbace replacement for
the helpers the selection uses (`gcTick`, `tempDirWithFiles`, `bunExe` refused).

## 11. What the pitch can show, and when (JSS18 (a))

| demo | stage | what a viewer sees | what it proves |
|---|---|---|---|
| **A TS WebGPU scene built by Arbace** | **JS3** (about 15-27 days in) | a compute-shader particle field or the WA12 cube in TypeScript and WGSL, opened in Chrome or Safari (the Mac's M2 Max), with a panel showing the TS source, its Arbace forms and the printed JavaScript side by side, and a slider that edits a constant in the forms and rebuilds | Arbace reads, transforms and prints a real web app's language byte for byte; no npm, no bundler |
| **The same scene on Arbace's engine** | **JS8** (about 63-109 days in) | the switch "engine: browser | Arbace": the scene unchanged on jsi in Wasm, real GPU; beside it the check's report: jsi's command stream equal to the browser's, frame for frame | an ECMAScript engine of Arbace's own runs a WebGPU app; the headless judge |
| **One Bun app, one executable** | **JS11** | a `Bun.serve` + `bun:sqlite` app (a guestbook or a scoreboard for the scene), compiled by Arbace into one static executable that serves the page of JS3 | target 2, the single-executable AOT, and the sandbox |

Option (b) of JSS18 waits for WA9 (Arbace's whole js build) so that the page can show Arbace's REPL beside the scene; WA9 needs a
key window, and the scene does not need the REPL. The REPL in the page is a later pitch on WA9's own schedule.

## 12. Independence and the oracle tier

| stage | pipeline (check time) | judge (check time) | score (proposed) |
|---|---|---|---|
| read | jsi's front end (TamaGo's go), repr/js | test262's negatives, round trips, TypeScript's syntax baselines | 1 |
| eval | jsi and its hosts | test262's harness, QuickJS's asserts, Bun's `expect`, the demos' statements; webgpu-samples' streams from the browser's packs (0.5 for those cases) | about 0.99-1 (case-weighted, CROPS-SCORE's mixed rule) |
| AOT | js2g, repr/go's print, TamaGo's go | the same | about 0.99-1 |
| print | repr/js's printer | `:full` bytes, re-read forms | 1 |
| judge | `arbace.js.check`, `test/reap/main.ae`'s readers | | 1 |

**The oracle tier** (`:phase :oracle`, `bin/gate --oracle`; JSS23): hosts `:node` (on the host: node v26.13.1 runs test262's
selection to confirm a disputed case, strips TS for the comparison of §5.4, and, with acorn or TypeScript fetched, parses for tree
comparison), `:bun` (a bun binary, fetched with approval: Bun's selected tests run on Bun, recorded as `js-bun-runs`; the apps'
reference runs), `:browser` (Chromium headless with SwiftShader: the frames and streams of §9.4, `js-browser-frames`; WAS18's host,
shared with Wasm). Each is a toolchain host for crops-score (GT9's list gains `:node` and `:bun`; `:browser` with Wasm's). Packs in
`test/js/records/` (ORS's tooling). No check-time step runs node, bun or a browser.

## 13. Layout, keys, row, gate and budget

### 13.1 Layout (JSS22 (a))

| piece | proposed |
|---|---|
| engine | `go/arbace/js` (values, realm, built-ins, the front end: `lex`, `parse`, `early`, `strip`; `ir`, `machine`, `regexp`, `unicode`, `date`, `module`, `agent`), `go/arbace/js/page` (the page world; wai's `gojspage` moved here, wai importing it), `go/arbace/js/bun` (the Bun layer's Go), `go/arbace/jsi` (the driver: `run`, `dump`, `test262`, `page`, `bun`) |
| Arbace | `arbace/repr/js{.ae,/}` (`arbace.repr.js`: forms, layout, print, strip's mirror, the checks), `arbace/js/` (`arbace.js.aot`: js2g; `arbace.js.check`, `arbace.js.test262`; `arbace/js/bun/*.ts`: `bun:test` and the Bun layer's TypeScript parts) |
| records | `test/js/` (`corpora.edn` with the pins, results per level, `divergences*.edn`, `controls-*.txt`, `subsets.edn`, `essential*.txt`, `web/` the demos, `bun-apps/`, `records/` the packs) |
| commands | `bin/repr-js read|print|roundtrip|check`, `bin/jsi run|check|test262|page|bun|aot`, `bin/js page`; Makefile `js-*`, `jsi-*` |
| docs | `doc/js/SPEC.md` (the forms), `doc/js/JSI.md` (the engine), this survey |

### 13.2 Keys

Every new path in `bin/lib/version.bash`'s `arbace_crop_paths` (`go/arbace/js*`, `arbace/repr/js*`, `arbace/js/`, `bin/lib/js*`),
as wai's and the asm crops' are: no executable's key moves (`test/gate/gate-key-crops-test.bash`). wai's move of `gojspage` into
`go/arbace/js/page` stays inside crop paths. A JS REPL inside Arbace's own executable (JS forms at the Arbace REPL, as goi's Go
forms) embeds jsi into the program and goi's table: a key window, parked (JSS22 (b)).

### 13.3 The row (at JS12; §14)

`test/reap/cells.edn` gains `:js` ("JavaScript") after `:wasm`: read (test262's read, QuickJS's files, TypeScript's cases, the
demos, Bun's tests), eval (test262 at eval, QuickJS's tests, the demos' frames, Bun's tests, the samples), AOT (the same at AOT),
print (the round trips). `test/crops/crops.edn` gains the crop (`:steps #"^(js|jsi)-"`, `:branches #"^mac/js-"`, a control per
check family); `test/crops/independence.edn` its five stages.

### 13.4 Gate steps (a GT9 fragment, `test/gate/crops/js.edn`)

On `[:stage0 :go]`, `:never-loads [arbace.j2g]`, the pins of `test/js/corpora.edn`, every check with its negative control.
Estimates (no measurement possible yet; pyi's and wai's steps as the scale):

| step | phase | command (sketch) | memory, time (estimates) |
|---|---|---|---|
| `js-essential` | essential (`:essential-when-changed :js`) | `bin/repr-js roundtrip --essential && bin/jsi test262 --only test/js/essential-test262.txt && bin/jsi check --only test/js/essential.txt && bin/jsi page --essential && bin/jsi bun --essential` | 2-3 GiB, 2-4 min (about 2,000 test262 files, QuickJS's six, one scene, a Bun app) |
| `js-read` | full | test262 whole and TypeScript's cases read, negatives rejected; parts per corpus | 1-2 GiB, 5-10 min |
| `js-roundtrip` | full | both modes over every corpus; parts per corpus | 1-2 GiB, 5-15 min |
| `jsi-test262` | full, `:rotate` (GT8.4, seven slices) | test262 at eval, the IR cached by digest | 1-2 GiB; whole 30-90 min (QuickJS does its 77,000 runs in under 2 minutes natively; jsi 15-40x slower plus the compile, **to measure**), a slice 5-13 min |
| `jsi-aot` | full, `:rotate` | test262 at AOT, shape packages | 2-3 GiB; whole several hours until packages amortize (w2g's history), a slice by budget |
| `jsi-page` | full | the demos' frames, the samples, the shim on jsi | under 1 GiB, 1-3 min |
| `jsi-bun` | full | Bun's selection and the apps | 1-2 GiB, 5-15 min |
| `jsi-programs` | weekly | the single executables built and run | 2-3 GiB, 10-20 min |
| `js-*-oracle` | oracle | §12 | by hand |

### 13.5 The budget (JSS25)

(a) A full crop's share, as Python's (GTS201 (a): a share of the essential 15 minutes, about 35 minutes nightly): JavaScript is a
source language with a 50,000-file suite and two targets, not an intermediate form; (b) half a share, as the IRs and the assembly
crops, with test262's rotation over fourteen nights. Recommended (a).

### 13.6 Licences

test262 BSD-3 (data); QuickJS MIT (data; and code if JS-Q); TypeScript Apache-2.0 (data); Bun MIT (data; its TypeScript code only if
vendored per module, JSS19); webgpu-samples and gpuweb/cts BSD-3 (**to verify**); `webgpu.idl` and the WGSL spec, W3C's document
licence (**to verify**); engine262 MIT (reading). LICENSE.md gains each when its first file enters the tree.

## 14. The standing goal and when the crop enters the scores

The user's goal since 2026-11-21: 100 on every crop's completeness and independence (memory: goal-comain). A crop listed in
`crops.edn` with a cell of no check scores that cell 0, so a `:js` row entered at JS1 would show eval and AOT at 0 for months.
**Recommended (JSS2 (a))**: as MLIR's MLS2 (a) and RISC-V's RVS2 (a), build JS0-JS11 on a branch line (`mac/js-*`), scored apart
(`bin/crops-score --ref`), and add the row and the crop at JS12 in one commit, when the four cells are checked with none failing and
each non-pass in a class, so that it enters at or near 100. Completeness is measured on the recorded corpora: what is out of scope
(intl402, stage-3 features, Bun's parked APIs) is not recorded rather than counted n/a, and §6.3 says so in the row's notes.

## 15. Plan (JS0-JS12)

Working days, as the other surveys give them. Each milestone ends with its check green and its records written. Every step light
(under 3 GiB), on stage 0 and TamaGo's go; no heavy lock, no re-seed, no key moved (§13.2).

| milestone | content | exit criteria (measurable) | days |
|---|---|---|---:|
| **JS0** spec and pins | `doc/js/SPEC.md` (the forms), `test/js/corpora.edn` (QuickJS's files on the existing pin; test262, TS's cases at their pins once fetched), the decisions | `bin/repr-js corpus list` lists QuickJS's `tests/` (13 files), `repl.js` and `examples/*.js`, and test262's once fetched | 1-2 |
| **JS1** JavaScript read and print | jsi's lexer, parser, early errors and `dump` (Go forms); repr/js's forms, `:lines`, `:full`, the printer | **every file of test262 (both goals as flagged) and of QuickJS printed `:full` byte for byte and read again to equal forms; every `phase: parse` negative rejected with its constructor** | 7-12 |
| **JS2** TypeScript | the TS grammar (typescript-go's parser as reference), `.d.ts`, the stripping and lowering in Go and its Arbace mirror | **TypeScript's cases read and printed both modes; the syntax-error baselines rejected; the two strippers equal on every file** | 5-9 |
| **JS3** the page build | `bin/js page`, the demo `test/js/web/scene` (TS + WGSL, the WA12 scene's arithmetic), its source-and-forms panel | **the page built byte for byte reproducibly; opened by hand on the Mac (Chrome, Safari) per a checklist: the first pitch** | 2-4 |
| **JS4** jsi: the core | values (wai's moved), realm, the IR compiler, the frame machine, exceptions, strict and sloppy, the core built-ins, test262's host | **QuickJS's `test_language`, `test_closure`, `test_loop` pass; test262's `language/` (bar modules, async, classes' private names, generators) and the core built-ins' directories: each case passes or is classed** | 15-25 |
| **JS5** jsi: the language | generators, async, Promise, classes, Proxy, Reflect, collections, weak references, typed arrays, Atomics with agents, BigInt, modules (dynamic import, TLA, JSON modules), iterator helpers | **test262 whole but `built-ins/RegExp`, `built-ins/Date`, `intl402`, the parked features: each case passes or is classed; QuickJS's `test_builtin`, `test_bigint`, `test_cyclic_import` pass** | 15-25 |
| **JS6** RegExp, Unicode, Date, numbers | the regex engine, the Unicode tables (the UCD fetch if needed), `normalize`, Date's local time and parse, `dtoa`'s corners | **test262 whole in scope: none failing, each non-pass classed** | 8-14 |
| **JS7** the page world | `go/arbace/js/page` (from wai's), `fetch` over mounts, images, `webgpu.idl` as the fakes' table, WGSL read and print; the shim on jsi | **the scene's 90 frames on jsi equal to the Go scene's stated frames and to its digests; wai's js corpus (47) unchanged with the shim on jsi; the samples' streams recorded** | 6-10 |
| **JS8** jsi in the page | jsi for js/wasm by TamaGo's go, the GPU proxied through `syscall/js`, the engine switch | **the page's two engines on the Mac by hand; at the oracle tier, Chromium's stream of jsi-in-Wasm equal to its stream of V8: the second pitch** | 4-8 |
| **JS9** AOT | js2g, the AOT judge, shape packages, `--build-program` with `js/` | **test262 at AOT: the same verdicts as eval case for case; the controls fail as they must** | 10-18 |
| **JS10** the Bun layer | resolution, `Bun.file`/`write`, `Bun.serve` and the WHATWG classes, `fetch`, `bun:sqlite`, `bun:test`, the sandbox, the Node pieces the corpus needs | **the Bun samples pass by their tests; Bun's selected `test/js/bun/test/` (bun:test's own tests) pass or are classed** | 15-25 |
| **JS11** Bun's tests and the single executable | Bun's selection whole, its AOT; a Bun app as one static executable | **Bun's selection at eval and AOT: none failing, each non-pass classed; the guestbook executable serves the JS3 page: the third pitch** | 6-12 |
| **JS12** the row | `cells.edn`, `crops.edn`, `independence.edn`, classes, controls, the fragment spliced, Makefile, the budget measured, AGENDA | `bin/reap`: four cells checked, none failing; `bin/crops-score --crop js` at or near 100/100/100 | 2-4 |
| *JS-Q* (optional) QuickJS on Arbace | QuickJS 2025-09-13 through ci and cf2g (`go/arbace/clib/quickjs`), its `run-test262` | its 54 known failures and no more; jsi and QuickJS agreeing on every in-scope case | 8-15 |
| *JS-E* (optional) engine262 on jsi | engine262's sources read, run on jsi, its test262 runner | engine262's own results reproduced on jsi | 3-6 |
| *JS-T* (optional) TypeScript's checker | typescript-go's checker vendored as Go forms through repr/go, `--check` for TS files | TypeScript's conformance baselines' diagnostics | 15-30 |
| *JS-V* (optional) WebGPU validation | the spec's validation rules for the pitches' objects | the CTS's `api/validation` cases for those objects (TS, run in the page world) | 8-15 |
| *JS-W* (optional) WGSL on the CPU | a WGSL interpreter for compute and small render passes | the CTS's `shader/execution` subset | 20-40 |
| *JS-I* (optional) Intl | ECMA-402 over CLDR data (a fetch) | `intl402/` in scope | 25-45 |

**Total JS0-JS12: about 96 to 168 working days.** The core (JS0-JS2, JS4-JS6, JS9) 61-105; target 1's layer (JS3, JS7, JS8)
12-22; the Bun layer (JS10, JS11) 21-37; the row 2-4. The least known: JS5 (the language's breadth; modules and agents), JS6 (the
regex engine and Unicode's tail), JS10 (the WHATWG streams under `Bun.serve`). Re-estimate at JS4's end. Sonnet for JS0, JS3, JS7's
plumbing and JS12; Opus for JS1's parser and early errors, JS4-JS6, JS9, JS10's streams and modules.

## 16. Proposals (JSS1-JSS28)

Each with options, the recommended one named. `JSS` was free on `mac/next` (`git grep -E '\bJSS[0-9]'`: nothing).

**Decided (the user, 2026-12-10; queue 658):** JSS1 (a), JSS2 (a), JSS4 (a), JSS5 (a), JSS6 (a) and JSS7 (a), each as recommended.
JSS3, JSS13 and JSS14 are to be revised before JS4 against the core's rulings CRS1 (c) and CRS2 (b) (doc/CORE-SURVEY.md, "Decided"):
§20.3 and §20.4, proposals JSS29-JSS32; no eval or AOT code until the user rules on them. JSS8-JSS12 and JSS15-JSS28 stay open;
§20.5 says which still hold as written and which changed. New proposals from the refresh: JSS29-JSS35 (§20.10).

**Decided (the user, 2026-12-10, about 19:00 UTC; queue 658's rulings on the refresh):** JSS29 (c), JSS30 (c), JSS31 (a), JSS32 (a),
JSS33 (a), JSS34 (a) and JSS35 (b), each as recommended (§20.10). JSS3, JSS13 and JSS14 are revised by them: JSS29 (c) for the
engine's route and eval's representation, JSS30 (c) for AOT; JSS23 (a) is replaced by JSS34 (a). Eval code may start at JS4.

- **JSS1 The crop.** (a) one crop `:js` "JavaScript", TypeScript a dialect inside it, the two targets its hosts and corpora; (b) two
  crops, JavaScript and TypeScript (TS's eval and AOT would repeat JS's after stripping); (c) three (core, page, Bun). *Recommended:
  (a)*. **Decided (the user, 2026-12-10): (a).**
- **JSS2 When it enters `cells.edn` and `crops.edn`.** (a) at JS12, in one commit, scored apart before (MLS2 (a), RVS2 (a)); (b) at
  JS1, eval and AOT 0 until JS9; (c) a `:status :building` outside the goal's mean (a crops-score change). *Recommended: (a)*.
  **Decided (the user, 2026-12-10): (a).**
- **JSS3 The engine's route.** (a) Arbace's own, spec-shaped Go forms from wai's value model; (b) goja or Sobek vendored as Go forms
  through repr/go; (c) QuickJS through the C crop as the engine; (d) engine262. *Recommended: (a)* (§6.1); (c) as the optional second
  engine JS-Q, (d) as reading and JS-E. **To be revised before JS4 (the user, 2026-12-10): §20.** Revised: JSS29 (c), decided 2026-12-10.
- **JSS4 The forms.** (a) ESTree's names, typescript-estree's for TS; (b) the spec's productions; (c) esbuild's or TypeScript's
  internal trees. *Recommended: (a)*. **Decided (the user, 2026-12-10): (a).**
- **JSS5 Where the parser lives.** (a) in jsi (Go forms), `jsi dump` feeding repr/js; (b) esbuild's parser vendored as a second
  reader; (c) a parser in Arbace and another in jsi for `eval`. *Recommended: (a)*: one parser serving read and run-time `eval`, as
  repr/go's native reader serves goi. **Decided (the user, 2026-12-10): (a)**: the parser lives in Go forms, one parser serving
  read and run-time `eval`.
- **JSS6 TypeScript's meaning.** (a) type stripping with Bun's (esbuild's) lowering of enums, namespaces, parameter properties and
  legacy decorators; no checking; (b) erasable syntax only (Node's default), enums refused; (c) type checking via typescript-go now.
  *Recommended: (a)*; (c) as JS-T later. **Decided (the user, 2026-12-10): (a).**
- **JSS7 The language's pin.** (a) ES2026 plus what the 2027 draft has at stage 4 at test262's pin; stage-3 features not recorded;
  (b) everything test262 has. *Recommended: (a)*. **Decided (the user, 2026-12-10): (a).** At test262's pin Temporal,
  explicit resource management and the other features of §20.6 are stage 4, so in scope (JSS35).
- **JSS8 Intl.** (a) ECMA-402 parked, `intl402/` not recorded, the `toLocale*` methods ECMA-262's fallback; (b) in the row. *Recommended:
  (a)*, JS-I optional.
- **JSS9 Strings.** (a) UTF-16 code units with a Latin-1 compact form and ropes; (b) WTF-8 Go strings with index caches. *Recommended:
  (a)*.
- **JSS10 RegExp.** (a) an own backtracking engine in Go forms after the spec, libregexp's design as reference; (b) libregexp and
  libunicode through clib; (c) regexp2 (goja's). *Recommended: (a)*: pyi's `sre.ae` precedent; (b) crosses the C boundary at every
  match; (c) has .NET's semantics.
- **JSS11 Memory.** (a) Go's GC, `weak.Pointer`, `runtime.AddCleanup`; (b) an own heap. *Recommended: (a)*.
- **JSS12 The loop and the clock.** (a) a loop per agent, the virtual clock under checks (WAS44 (a)), the real one by hand; (b) the
  real clock always. *Recommended: (a)*.
- **JSS13 eval's representation.** (a) an IR compiled by jsi's front end, a frame machine with heap frames (PYS7); (b) a tree walker
  over the forms; (c) a QuickJS-style bytecode. *Recommended: (a)*. **To be revised before JS4 (the user, 2026-12-10): §20.**
  (JSS29, JSS31, JSS32.) Revised: JSS29 (c)'s `js` dialect and its frame machine, decided 2026-12-10.
- **JSS14 AOT.** (a) js2g: the IR to Go forms, built by TamaGo's go; (b) no AOT cell; (c) through Java forms and j2g. *Recommended:
  (a)*. **To be revised before JS4 (the user, 2026-12-10): §20.** Revised: JSS30 (c), decided 2026-12-10.
- **JSS15 The judges.** (a) own verdicts only at check time (test262's harness, QuickJS's asserts, Bun's `expect`, the demos'
  statements), packs only for the samples that state nothing; (b) node's runs recorded as the reference for everything. *Recommended:
  (a)*.
- **JSS16 Target 1's world.** (a) wai's page fakes moved into `go/arbace/js/page`, one model for wai and jsi; (b) two models.
  *Recommended: (a)*.
- **JSS17 WGSL.** (a) read and printed, not executed; (b) a WGSL interpreter now; (c) WGSL as opaque strings. *Recommended: (a)*, (b)
  as JS-W.
- **JSS18 The pitch path.** (a) the build pitch at JS3, jsi in the page at JS8 (jsi alone for js/wasm, no key window), the Bun
  executable at JS11; (b) wait for WA9 so the page shows Arbace's REPL. *Recommended: (a)*.
- **JSS19 The Bun layer.** (a) Bun's APIs as jsi's hosts in Go forms over Go's libraries and clib's SQLite, the sandbox by default,
  Node's API a module at a time when the corpus needs it; (b) Node's API first, Bun on top; (c) Bun's own TypeScript builtins
  vendored where they sit on few internals (they use JavaScriptCore's intrinsics: **to verify** per module). *Recommended: (a)*, (c)
  case by case.
- **JSS20 Bun's corpus.** (a) a pinned tag's selected `test/js/bun` and `test/js/web` files by their `expect`, `expectations.txt`
  honoured; (b) Arbace's own Bun samples only. *Recommended: (a)* with the samples beside.
- **JSS21 The single executable.** (a) `--build-program` with `js/`: a Bun app as one static executable (JS9, JS11); (b) out of scope.
  *Recommended: (a)*.
- **JSS22 Layout and keys.** (a) §13.1's paths, all in `arbace_crop_paths`, no key moved; (b) jsi embedded in Arbace's executable
  now (JS forms at the REPL), at a key window. *Recommended: (a)*, (b) later.
- **JSS23 The oracle tier's hosts.** (a) `:node` now (installed), `:bun` and `:browser` with the user's approval, only in `bin/gate
  --oracle`; (b) none. *Recommended: (a)*. **Replaced by JSS34 (a), decided (the user, 2026-12-10).**
- **JSS24 The fetches.** (a) test262 at one commit before JS1's wide read (JS1 can start on QuickJS's files); TypeScript's cases
  (or typescript-go's testdata) before JS2; `webgpu.idl` and the webgpu-samples subset before JS7; the UCD 17.0 files if JS6 needs
  them; Bun's tag before JS10; engine262 and gpuweb/cts only with their optional stages; the oracle tier's Chromium (apk), bun (a
  release binary) and optionally esbuild, typescript, deno and quickjs-ng (apk) only when that tier is wanted; (b) everything now.
  *Recommended: (a)*, each pinned by SHA-256.
- **JSS25 The budget.** (a) a full crop's share; (b) half. *Recommended: (a)* (§13.5).
- **JSS26 The second engine.** (a) JS-Q optional, after the row, as the C crop's showcase and a differential for cases that state
  nothing; (b) before the row as a judge; (c) never. *Recommended: (a)*.
- **JSS27 The sandbox's defaults.** (a) checks always sandboxed (mounts, loopback, no processes); a person opens what an app needs by
  flags; (b) Bun's behaviour (everything open). *Recommended: (a)* (§10.3).
- **JSS28 When.** (a) parked until the user sets a start (the CoMaIn goal first), then JS0-JS3 first: 15-27 days, no engine
  commitment, the first pitch; (b) JS0-JS3 now beside the goal's work; (c) the whole plan now. *Recommended: (a)*; (b) if the pitch
  is wanted soon.

## 17. What to decide first

1. **JSS28**: parked or started, and if started, JS0-JS3 alone.
2. **JSS3, JSS5**: the engine's route and where the parser lives; everything else assumes (a) and (a).
3. **JSS1, JSS2**: one crop, entering the scores at JS12.
4. **JSS6**: TypeScript as Bun runs it.
5. **JSS18**: the pitch path.
6. **JSS24**: the fetches (test262 first; nothing is needed for JS0 and the start of JS1).

## 18. Risks

| risk | why | mitigation |
|---|---|---|
| **The spec's breadth** | about 1,600 built-in properties, two grammars, Annex B; test262 over 50,000 files | spec-shaped code (a step a line), test262 by directory, the essential subset early; re-estimate at JS4 |
| **The regex engine** | backtracking with lookbehind, named groups, modifiers, the `v` flag's string properties; catastrophic backtracking in tests | the spec's matcher semantics first, then a bytecode; a step budget per match under checks |
| **Unicode's tail** | the `v` flag's emoji sequence properties and some binary properties missing from Go's tables | UCD 17.0 files as pinned data (a fetch), generated tables checked by test262's generated tests |
| **Dates and time zones** | local time and `Date.parse`'s implementation-defined formats | tzdata embedded, the zone fixed under checks (UTC and one named zone), the formats beyond the spec a class |
| **Intl creep** | `toLocaleString` everywhere in real apps | ECMA-402 parked (JSS8), the fallback documented; JS-I with CLDR if a pitch needs it |
| **GC and weak references** | FinalizationRegistry's timing, WeakRef's KeepDuringJob, test262's `$262.gc` | Go's `weak` and `AddCleanup`, the job queue's hook; non-deterministic tests by their flag |
| **Async and the loop** | ordering of microtasks against macrotasks, async generators' queue, top-level await in cycles | the spec's job semantics on one loop per agent; the virtual clock makes runs repeatable |
| **Modules** | cyclic linking with TLA; Bun's ESM/CJS interop, `require` of ESM, `exports` conditions | ECMA-262's algorithms as written; Bun's resolution after its docs and tests; the corpus's apps carry their modules |
| **Performance** | an interpreter in Go, then in Wasm in a page; test262 at AOT costly to build | shapes and inline caches in JS9; AOT shape packages; the pitches' JavaScript kept small (the GPU does the work) |
| **WHATWG sprawl** | streams, `fetch`, `Blob`, `FormData` behind `Bun.serve` | only what the corpus's tests reach; streams after the spec's algorithms, one implementation |
| **Node creep** | Bun's tests lean on `node:*` | JSS19's rule: a module only when a selected test or app needs it; the rest classed |
| **Moving targets** | Bun releases monthly, WebGPU is a CR Draft, test262 moves daily | every corpus pinned; updates as decided changes |
| **Licences** | Bun links LGPL code; samples and specs under several licences | read only Bun's MIT code; each licence checked at fetch and recorded in LICENSE.md |
| **A host toolchain sneaking in** | node is installed and convenient | crops-score's refutation (a step on `:node` outside the oracle tier scores the stage 0) and `gate.crops check` |

## 19. Sources

Read 2026-12-01 unless noted; nothing fetched into the tree.

- ECMA-262 draft: https://tc39.es/ecma262/ ("ECMAScript 2027 Language Specification", clauses 6-14 read; no date shown).
- test262: https://github.com/tc39/test262 (README: "over 50,000 individual test files" as of May 2025),
  https://raw.githubusercontent.com/tc39/test262/main/INTERPRETING.md (front matter, flags, `$262`, async, strict double runs),
  https://raw.githubusercontent.com/tc39/test262/main/LICENSE (BSD-3-Clause, Ecma International). Commit: `main` on that date, no
  hash pinned (the fetch pins one, JSS24).
- test262.fyi: https://test262.fyi/ (its data needs scripts; no figures read). Boa v0.21's 94.12%:
  https://boajs.dev/blog/2025/10/22/boa-release-21 (from a search result, 2025-10-22).
- QuickJS 2025-09-13: the host's `modernc.org/ccorpus2@v1.6.0/assets/github.com/bellard/quickjs/` (`VERSION`, `Changelog`,
  `test262.conf`, `test262_errors.txt`, `tests/`, `doc/quickjs.texi`, `LICENSE`), pinned by `test/c/corpora.edn`'s
  `:ccorpus2-v1.6.0`.
- goja: https://github.com/dop251/goja (README) and https://raw.githubusercontent.com/dop251/goja/master/tc39_test.go (the skipped
  features), `master` on that date.
- Sobek: https://github.com/grafana/sobek (README).
- engine262: https://github.com/engine262/engine262 (README).
- Bun: https://github.com/oven-sh/bun/blob/main/LICENSE.md, https://github.com/oven-sh/bun/tree/main/test (and its README),
  https://bun.com/docs/runtime/typescript ("Install Bun v1.4.5"), https://bun.com/docs/test, https://bun.com/docs/runtime/bun-apis;
  `main` on that date.
- esbuild: https://esbuild.github.io/content-types/.
- TypeScript 7.0: https://devblogs.microsoft.com/typescript/announcing-typescript-7-0/ (2026-07-08); https://github.com/microsoft/typescript-go
  (Apache-2.0; closed, to be archived September 2026).
- WebGPU: https://www.w3.org/TR/webgpu/ (Candidate Recommendation Draft, 16 November 2026); https://github.com/gpuweb/cts
  (BSD-3-Clause).
- The host: `node --version` (v26.13.1), `node --help`, `node -p process.versions`, `apk info -W /usr/bin/node`, `apk info -e`, `apk
  search --no-network -e` (deno, esbuild, typescript, quickjs, quickjs-ng, bun, chromium, chromium-swiftshader, mesa-vulkan-swrast,
  vulkan-tools), `/root/tamago-go/src/unicode/tables.go` (`Version = "17.0.0"`), `free -g`, `df -h`.
- This repo at `mac/next` `e5408d79a`: doc/wasm/WASM-SURVEY.md, doc/wasm/WAI.md, doc/python/PYTHON-SURVEY.md, doc/mlir/MLIR-SURVEY.md,
  doc/CROPS-SCORE.md, `go/arbace/wai/*.ae`, `wasm/web/arbace.js`, `test/c/corpora.edn`, `test/reap/cells.edn`,
  `test/crops/crops.edn`, `go/arbace/clib*`; and `mac/riscv-survey-1201` `ba8b31903`'s doc/asm/RISCV64-SURVEY.md.
- Sourcegraph's anonymous stream search (`sourcegraph.com/.api/search/stream`, queries over `repo:^github\.com/tc39/test262$` by
  directory): no results, its backends reported unavailable; the per-directory counts of §2.2 are therefore from memory.

## 20. Refresh, 2026-12-10 (write-ahead)

The task (queue 658) calls this section "§17"; §17-§19 exist and the survey never renumbers, so it is §20.

Status: written on the Mac VM on 2026-12-10 (branch `js-1210` from `next` `e4316b396`, which holds this survey's commit
`363fd8cd6`), at the user's start of the read and print line (JS0-JS2). Write-ahead: each item says whether it is **decided** (the
user's word, with its date), **proposed** (JSS29-JSS35, §20.10: options, costs, a recommendation; nothing adopted) or **measured
today** (with its command). The work was reading and light commands: doc/CORE-SURVEY.md, doc/CROPS-SCORE.md, doc/GATE-DIET-SURVEY.md
("As built: the crops tier"), doc/mlir/ROW.md, doc/classes/CLASSFILE-CROP-SURVEY.md, doc/GREAT-GREAT-SURVEY.md, doc/AGENDA.md and
doc/JOURNAL.md as of `e4316b396`, `bin/lib/crops/apk-pin.bash` and its eight users, `bin/lib/version.bash`, `bin/lib/javac-key.bash`,
`bin/arbace-go`'s `gate_key` and `gate_rest_key`, `git show 8853f3255`; the corpora fetched today into the main checkout's
`.tmp/js-corpora/` (read only); the Mac's apk index (no network). No Arbace executable was run, nothing was built, no lock was
taken, nothing was fetched or installed. The keys were computed on uncommitted edits of this worktree, then reverted (§20.8).

**Decided since (the user, 2026-12-10, about 19:00 UTC; queue 658's rulings):** JSS29-JSS35 as recommended (§20.10). The user's
word covers the fetch of TypeScript's `tests/baselines/reference/*.errors.txt` at 4d4f005c (JSS33) and each JS oracle by its pin
when first needed, run only under `bin/gate --oracle` (JSS34).

### 20.1 What changed since 2026-12-01

- **The core: CRS1 (c) and CRS2 (b), decided (the user, 2026-12-08; doc/CORE-SURVEY.md, "Decided").** The core is multi-level:
  crop forms on top (unchanged: the readers' and printers' data), Go forms at the bottom, between them a kernel of operations with
  regions in MLIR's generic shape as Clojure data, carrying semantic dialects (flat memory, managed objects, control, numerics,
  laziness) that crops lower into. The kernel borrows MLIR's shape and is probably not MLIR; MLIR's own forms stay faithful to
  `doc/mlir/SPEC.md`, never bent toward the core. JavaScript counts as a crop. CRS3-CRS24 stay open as recommendations; among
  them the ones a JS engine meets: CRS4 (b) values at boundaries as messages over native representations, CRS7 (b) delimited
  one-shot control as the one control primitive, CRS10 (b) several string representations (UTF-16 among them), CRS11 (a)
  goroutines and C11-style atomics, CRS17 (c) a core evaluator from staged definitions with each crop's machine kept as its
  oracle, CRS18 (a) core to Go forms, CRS22 (a) a semantic inventory per crop, and **CRS24: "For JavaScript, (b) [built for the
  core] if the managed dialect exists when it starts, else (a) [as today's crops] with an inventory from its first day."** The
  roadmap puts the kernel at CR1, the core's evaluator and compiler for the flat dialect at CR3, the managed and control dialects
  (with Scheme) at CR7; the refocus on the core comes after the crops and the kernel-demo, at the great milestone (the user's
  sequence; doc/AGENDA.md's standing priorities: the milestone, then the crops completed, MLIR, class files and JavaScript, the
  kernel-demo, the great milestone, then the core). Effect here: the engine's route (JSS3), eval's representation (JSS13) and
  AOT (JSS14) predate the ruling; the user (2026-12-10) asks them revised before JS4 (§20.3, §20.4).
- **The oracle rule (the user, 2026-12-10): every oracle toolchain pinned as Alpine apks extracted into the main checkout's
  `.tmp`, never installed.** `bin/lib/crops/apk-pin.bash` (a pin file of `SHA256  ARCH/REPO/FILE` lines; the store
  `.tmp/pinned-apks/ARCH/`; `apk_pin_take` extracts into `HOME/root` under a lock with a marker; `apk_pin_fetch` downloads only
  in the main checkout, from dl-cdn then mirror.latigo.net, each file by its SHA-256). Its users: CPython 3.14.10, Chez 10.3.0,
  Chibi 0.12, LLVM/Clang/lld 23.1.5, GCC 15.2.0, GHC 9.14.1, OCaml 5.5.0 and riscv-none-elf-gcc 16.2.0
  (`bin/lib/{repr-python/python,repr-scheme/chez,repr-scheme/chibi,repr-llvm/llvm,repr-c/gcc,repr-haskell/ghc,repr-ocaml/ocaml,
  rv64i-torture/riscv-gcc}-pin.bash`, pins in `tools/*/*-apks.sha256`); then the system copies were removed and both hosts
  trimmed to the packages a project needs (doc/ALPINE.md; JOURNAL.md 2026-12-10). Effect here: §3.1's "node v26.13.1 on the host"
  and JSS23 (a)'s "`:node` now (installed)" no longer hold; the JS oracles are pinned the same way (§20.2, JSS34).
- **The crops tier (doc/GATE-DIET-SURVEY.md, "As built: the crops tier", the user 2026-11-17).** The essential gate is the core;
  a crop's essential subset carries `:essential-when-changed CROP` and runs only when the crop's own paths (`:crop-paths`) changed
  since its latest pass, else it is deferred to the night; `gate.crops check` refuses a new crop's essential check without the
  attribute, without `:mem-gib`, above 3 GiB, or without a negative control (or its waiver). §13.4's `js-essential` takes the
  attribute and `:crop-paths :js` (JS12's fragment).
- **CoMaIn's independence by stage (doc/CROPS-SCORE.md).** Five stages (read, eval, AOT, print, judge), each 1, 0.5 or 0; since
  2026-11-07 a test's own verdict is a judge no toolchain made (1), a mixed stage scores the case-weighted mean, and a pinned input
  corpus in the crop's own language counts 1 (LLS27 (a)); the tool refutes a stage's claim when a step of it runs on a toolchain
  host outside the oracle tier. Effect here: test262, TypeScript's cases and QuickJS's tests are inputs at 1; every check-time
  judge of §8 is an own verdict (JSS15 (a) holds, now with the score's rule behind it); `:node`, `:bun` and `:browser` stay
  `:phase :oracle` hosts only.
- **Two newer models of a row entering the scores.** MLIR's row (ML11, doc/mlir/ROW.md, landed on next 2026-12-09) and the class
  files' (JV9's machinery, doc/classes/CLASSFILE-CROP-SURVEY.md and queue 639-640: `test/jvm/row/{cells,crops,independence}.edn`
  drafts spliced by `row.ae`, a pinned pack of class files, controls as committed lists). What JS takes from them, from JS1 on:
  records as `[ID RESULT REASON]` rows read by an existing reader (`:asm-rows`, `:results`), no new reader and no new record field
  (DECISION 633-D9); the classes in `test/goi/divergences.edn`'s format with their kinds, n/a only by the user's ruling (D625-2
  (a)); a negative control per check family as a committed list; each step's `:mem-gib` measured and its machine noted; the row's
  files drafted on the branch and spliced in one commit (JSS2 (a)); the crop's paths out of every key first, in a commit of its
  own (MLIR's `8853f3255`; §20.8).
- **The great-great milestone (doc/GREAT-GREAT-SURVEY.md; GGS1-GGS24 (a), the user 2026-12-09).** A fresh repository from the tree
  of arbace-2026's final tag, trimmed of the box; "for the essentials of the Arbace common representation, with the crops as
  interfaces". At GG3 (the freeze) a branch lands or is ported after the cut (GGS21 (a): `git rebase --onto ROOT
  arbace-2026-final BRANCH`, exact because the trees are equal); this survey stays at the trim (its §4.4: "a crop to come").
  doc/AGENDA.md put JavaScript after the milestone; the user started JS0-JS2 on 2026-12-10 while the Mac was idle (queue 658).
  Effect here: `js-1210`'s crop-paths commit needs a key window before GG3, or the branch is ported after the cut; everything
  else on it is key-neutral (§20.8) and ports unchanged.

### 20.2 The facts the refresh relies on, as of the Mac on 2026-12-10

§3.1 was the main host's on 2026-12-01. Restated here as the Mac VM's or today's (measured 2026-12-10, `date -u` 18:19 UTC):

| item | state (Mac, 2026-12-10) | command |
|---|---|---|
| node, bun, deno, esbuild, tsc, qjs, chromium | **all absent** (none installed; the hosts were trimmed 2026-12-10) | `command -v node bun deno esbuild tsc qjs chromium` |
| Alpine's index (no network; refreshed 2026-12-10 14:31 UTC) | `nodejs-26.13.1-r1`, `nodejs-current-26.15.0-r0`, `npm-12.2.3-r0`, `deno-2.9.8-r0`, `esbuild-0.27.1-r8` (depends on musl alone), `typescript-6.0.3-r0` (depends on nodejs), `quickjs-0.20260604-r0`, `quickjs-ng-0.18.0-r2` (with `quickjs-ng-libs`), `chromium-158.0.8127.107-r0` with `chromium-swiftshader` and `chromium-headless-shell`, `mesa-vulkan-swrast-26.3.2-r0`, `vulkan-tools-1.4.360-r0`; no `bun`, no `acorn` | `apk search --no-network -e NAME` |
| nodejs's libraries (aarch64's index) | `ada-libs`, `brotli-libs`, `c-ares`, `libcrypto3`, `libssl3`, `libffi`, `hdrhistogram-c`, `icu-libs` (with `icu-data`), `llhttp`, `nghttp2-libs`, `simdjson`, `simdutf`, `sqlite-libs`, `zstd-libs`, `zlib`, `libstdc++`, `libgcc`: 18 library apks besides `nodejs`, fewer where the system's own copies serve (CPython's pin takes its apk alone and the system's libraries) | the index's `D:` and `p:` lines (`tar -xzOf APKINDEX.*.tar.gz APKINDEX`) |
| Go's Unicode and weak references | TamaGo's go1.27.1 (pinned by `seed/goroot.sha256`): `unicode` `Version = "17.0.0"`; `src/weak` (`weak.Pointer`) and `runtime.AddCleanup` present (§6.2's **to verify**, verified) | `grep '^const Version' src/unicode/tables.go`; `ls src/weak`; `grep '^func AddCleanup' src/runtime/mcleanup.go` |
| QuickJS 2025-09-13 | on the C crop's pin `:ccorpus2-v1.6.0`, in the Mac's module cache (the main checkout's `.tmp/q409/gomod`, `modernc.org/ccorpus2@v1.6.0/assets/github.com/bellard/quickjs/`): `VERSION` 2025-09-13, `tests/` 13 files (4,864 lines), 21 `.js` files in all, `quickjs.c` 56,029 lines | `cat VERSION`; `wc -l tests/*.js`; `find . -name '*.js' \| wc -l` |
| memory, disk | 62 GiB, 61 available; `/` 125 GB, 49 GB free (60% used); this VM's rule: every process under 3 GiB | `free -g`; `df -h /` |

**The corpora, pinned and fetched today** (shallow; the main checkout's `.tmp/js-corpora/NAME/COMMIT/`, read only; JS0 writes the
pins into `test/js/corpora.edn`):

| corpus | commit, tree | what (measured) | licence |
|---|---|---|---|
| test262 | `3cd87557820e`, tree `0542a9d2c0df` (commit date 2026-12-10) | 54,287 `.js` under `test/`: `built-ins` 23,906, `language` 24,262, `intl402` 3,421, `annexB` 1,086, `staging` 1,495, `harness` 117 (the harness's own tests); `harness/` 44 files; 294 `*_FIXTURE.js`; negatives by phase: parse 4,805, resolution 34, runtime 40; flags (one-line `flags:`): `module` 832, `onlyStrict` 668, `noStrict` 2,535, `raw` 32 | BSD-3-Clause |
| TypeScript's `tests/cases` | `4d4f005c8541`, tree `52d822feb4a8` (2026-06-29; the commit typescript-go's `_submodules/TypeScript` pins at `typescript/v7.0.2`), sparse to `/tests/cases/` and the licence files | 19,585 files: `compiler` 6,537, `conformance` 5,908, `fourslash` 6,568, `project` 316, `projects` 233, `transpile` 22, `unittests` 1; by extension `.ts` 18,876 (`.d.ts` among them), `.json` 351, `.tsx` 333, `.js` 24. **No `tests/baselines/`** in the sparse tree (JSS33) | Apache-2.0 |
| typescript-go | tag `typescript/v7.0.2`, `2bd066d87f5b`, tree `ed2c2c12c401`, sparse to `internal/{parser,scanner,ast,core,diagnostics}` and the licence files | JS2's grammar reference, not a corpus: `parser` 9,071 lines of Go (6 files, tests excluded), `scanner` 4,256, `ast` 20,847, `core` 2,669, `diagnostics` 9,423 | Apache-2.0 |

The commands (in each tree): `git log -1 --format='%H %T %cI'`; `find test -name '*.js' | wc -l` and per directory; `grep -rl
--include='*.js' -E '^\s+phase: parse' test | wc -l` (likewise `resolution`, `runtime`); `grep -rlE --include='*.js'
'^flags:.*\bmodule\b' test | wc -l` (likewise the other flags; 197 files list `features:` over several lines, so the one-line
counts are lower bounds); `find tests/cases -type f | wc -l` and per directory.

**What the oracle tier would pin (JSS34, proposed), by the apk-pin rule where Alpine has the tool:** `:node`, the `nodejs` apk
with its libraries above (a pin file `tools/jsdump/node-apks.sha256`, both architectures' lines, extracted into the main
checkout's `.tmp/nodejs-26.13.1/root`, run with the tree's libraries by `LD_LIBRARY_PATH` as CPython's pin is; a library
`bin/lib/repr-js/node-pin.bash`); `:esbuild`, the `esbuild` apk (one binary that depends on musl alone: JSS6 (a)'s reference
stripper, Bun's transpiler being its port); TypeScript's own parser, the `typescript` apk on that node; `:browser`, Chromium's apks
(`chromium-headless-shell`, `chromium-swiftshader`, `mesa-vulkan-swrast` and their libraries) only when JS7's browser packs are
made. Where Alpine has no package, a file by SHA-256, as jdk26u's and go-whim's trees are fetched by pin: acorn's npm tarball (the
ESTree reference, JSS4 (a)); Bun's release binary for musl (no apk: `apk search --no-network -e bun` gives nothing on the Mac today,
nor did it on the main host on 2026-12-01). Every fetch needs the user's word and runs in the main checkout.

### 20.3 The route, restated against CRS1 (c) and CRS2 (b) (proposed: JSS29-JSS32)

The question is no longer whose engine (§6.1's answer, Arbace's own after the spec, stands under every option) but **where the
engine's representation lives**: an IR of jsi's own, or a dialect of the core in the kernel's shape. The core does not exist yet:
no kernel SPEC (CR1), no core evaluator (CR3), no managed or control dialect (CR7).

| | (a) jsi as surveyed | (b) the core first | (c) a core-shaped jsi | (d) JS on mliri |
|---|---|---|---|---|
| what | §6's own IR and frame machine, the core absorbing them later (CR11's way) | JS waits for CR1, CR3 and CR7, then lowers into a JS-level dialect above the managed and control dialects, run by the core's evaluator | the IR is a JS dialect (`js.*` ops with regions, attributes and locations, CRS2 (b)'s shape) with a verifier, printed and read as data; jsi's frame machine its first evaluator; the runtime library behind an object protocol the managed dialect can later implement (JSS32); when CR7 lands the dialect lowers into the managed and control dialects and jsi's machine becomes the core's oracle for JS (CRS17 (c)) | JS lowered into MLIR's standard dialects plus a `js` dialect, evaluated by mliri |
| JS's own days, eval and AOT (estimates; Temporal not included, JSS35) | 48-82 now (JS4-JS6, JS9 as §15 gives them) | 44-73 after the core's CR1, CR3 and CR7: the dialect and its lowering 8-12, the runtime library 30-50 (most of JS4-JS6 is library, not machine), run-time eval's path 3-5, AOT through the core's compiler 3-6 | 54-93 now: (a)'s, plus the dialect's spec, verifier and data printer 3-5, the inventory (CRS22) 1-2, the object protocol 2-4 | n/a |
| the later move onto the core | 15-30 (a lowering from jsi's IR into the dialects, written then; CR11's "L each") | none | 8-15 (the `js` ops lowered into the managed and control dialects; the machine as oracle) | n/a |
| start of eval | at the user's ruling | after the refocus, the great milestone and CR1-CR7 (the CR sizes M, M-L, L: weeks to months; **estimate**: not before mid-2027) | at the user's ruling | at the user's ruling |
| fit with the rulings | builds one more lowered representation of its own (the core survey's §1.3 counts about ten), the duplication CRS24 warns of; the inventory can still be kept (CRS24 (a)) | CRS24 (b) literally; but JavaScript then cannot be completed before the core, against the priorities (crops completed, then the core) | CRS24 (a) with its inventory, and more: the JS dialect is a draft of the managed world's first dialect from real use, an input to CR7 | **against the ruling**: mliri evaluates MLIR's own dialects; JS's managed values, realms and jobs would be new ops in MLIR's evaluator, bending MLIR toward the core |
| risk | the core redoes the IR | JS's needs (an object protocol, realms, UTF-16, jobs, agents) reach CR7's design late; months with no JS eval | the JS dialect pre-empts the kernel's SPEC (CR1): mitigated by keeping it a dialect in MLIR's generic shape, re-spelled mechanically when CR1 fixes the kernel's data | |

**Recommended: (c)** (JSS29 (c)), with JSS30 (c), JSS31 (a) and JSS32 (a). It costs about 6-11 days more than (a) now and saves
about 7-15 at the move, so the totals are close (a: 63-112; c: 62-108). It starts at the user's ruling, keeps JavaScript completable
before the core, and gives CR7 a managed dialect drafted against a 50,000-file suite.

**What the core must provide, that the survey gave jsi** (under (b) at once; under (c) when the dialect moves onto it):

| need | jsi's design (§6.2) | the core's question | test262's weight at the pin (files: one-line `features:` counts, directories by `find`) |
|---|---|---|---|
| **values** | undefined, null, boolean, float64 numbers, BigInt (`math/big`), symbols, objects; strings as UTF-16 code units with a Latin-1 form and ropes (JSS9) | managed values answering messages (CRS4 (b)); UTF-16 as one of the managed dialect's string representations (CRS10 (b)); numerics with one defined result each (CRS9 (b): JavaScript has no undefined behaviour, an operation gives a value or throws) | every test |
| **objects** | ordered properties with attributes, prototypes, shapes, exotic objects as Go types implementing the internal methods (`[[Get]]`, `[[DefineOwnProperty]]`, ...), Proxy | a crop-supplied object protocol in the managed dialect (dispatch, §2.5 of the core survey), and the compiler's inline caches keyed by shape | `built-ins/Object` 3,411 files; `Proxy` 479, `Reflect` 480 |
| **realms** | several global environments and intrinsic sets in one agent (`$262.createRealm`, cross-realm `instanceof`, `[[Realm]]` of functions) | N instances of a crop's runtime library in one process: no process-global intrinsics | `cross-realm` 203 |
| **the job loop and the clock** | one loop per agent: promise jobs, then a macrotask (timers, I/O, a frame); the virtual clock under checks (JSS12) | a scheduler service per agent in the runtime library, the control dialect's resumption of suspended frames | `async` flag 5,624 files; `built-ins/Promise` 732 |
| **control** | heap frames: generators, async functions and async generators as suspended frames; exceptions as a channel | CRS7 (b)'s one-shot delimited continuations (exactly JS's generators and `await`); tail calls if in scope | `generators` 4,158, `async-functions` 719, `async-iteration` 5,008; `tail-call-optimization` 35 |
| **scopes** | slots, closure cells, TDZ checks; `with` and sloppy direct `eval` as dynamic environment records | both static slots and environment records as objects in one function's lowering | `language/` throughout; `language/statements/with` 181; `annexB` 1,086 |
| **the built-ins** | about 1,600 properties (**to verify**) in Go forms over the value model; RegExp (JSS10), Unicode, Date, Temporal (JSS35) | library code calling core operations through CRS5 (b)'s signatures; the same Go forms under JSS32 (a) | `built-ins/` 23,906 files |
| **agents** | a goroutine per agent, SharedArrayBuffer over shared Go memory, `Atomics` with `sync/atomic`, `Atomics.wait` on a condition, `$262.agent` | CRS11 (a)'s threads and atomics; a SharedArrayBuffer as flat memory shared between managed objects (CRS3 (b)'s explicit boundary) | `Atomics` 386, `SharedArrayBuffer` 467, `Atomics.waitAsync` 101 |
| **memory** | Go's GC, `weak.Pointer`, `runtime.AddCleanup` (both verified in the pinned tree, §20.2), KeepDuringJob by the job queue | weak references and finalization as managed-dialect operations | `WeakRef` 37, `FinalizationRegistry` 49 |
| **modules** | Source Text Module Records, cyclic linking, top-level await, import attributes and JSON modules, dynamic `import()`, `import.meta` | linking new units into a running program (§2.6 of the core survey), asynchronous evaluation | `module` flag 832 files; resolution negatives 34 |
| **run-time `eval`** | the Go front end (JSS5 (a), decided) and the IR compiler at run time, cached by digest; AOT programs link the interpreter | the parser **and the lowering to the dialect** in the program at run time: in Go forms beside the parser (JSS31 (a)), or the core's passes compiled into every JS program (Arbace's executable, key windows: JSS31 (b)) | `language/eval-code` 347 files; `built-ins/Function` 509 |

### 20.4 What of §6 and §7 survives

- **Under every option:** §6.1's comparison (an own engine after the spec; goja, QuickJS and engine262 as references, JS-Q and
  JS-E optional); §6.2's objects, strings (JSS9), numbers, memory (JSS11), job queue and clock (JSS12), modules, RegExp (JSS10),
  Unicode and Date, as the runtime library's design; §6.3's order of breadth, with Temporal and explicit resource management
  added (§20.6); §6.4's hosts (test262's, QuickJS's, the page world, the Bun layer); §7's units (a test262 file a program), the
  `--build-program` entry with `js/` (JSS21), the AOT judge and its control.
- **Under (c), changed:** §6.2's "register-or-stack IR" becomes the `js` dialect (functions as regions, structured control kept
  where the source has it, scope analysis as attributes); the frame machine stays as that dialect's evaluator; §7's js2g becomes
  the dialect's emitter, both generated from one staged definition per op (JSS30 (c), F1 (a)'s `defnode` method), which is what
  the core's evaluator and compiler are to be built from (CRS17 (c)).
- **Under (b), dropped:** §6.2's IR and frame machine and §7's js2g (the core's); JS8's jsi-in-the-page waits for the core's
  evaluator to build for js/wasm alone.

### 20.5 JSS8-JSS12 and JSS15-JSS28: which still hold

All stay open (the user, 2026-12-10).

| id | as written | what changed |
|---|---|---|
| JSS8 Intl | holds | `intl402/` is 3,421 files at the pin, `intl402/Temporal` 2,066 of them: out with ECMA-402 |
| JSS9 Strings | holds | it is CRS10 (b)'s UTF-16 representation, so it fits the core under every option |
| JSS10 RegExp | holds | a library in Go forms under every option (JSS32) |
| JSS11 Memory | holds | §6.2's "to verify" verified: `weak` and `AddCleanup` in TamaGo's go1.27.1 |
| JSS12 The loop and the clock | holds | under (b) a service the core's runtime gives per agent (§20.3) |
| JSS15 The judges | holds | strengthened: CROPS-SCORE's own-verdict rule (2026-11-07) scores them 1 |
| JSS16 Target 1's world | holds | wai's `gojspage` fakes move behind JSS32's protocol, not jsi's representation |
| JSS17 WGSL | holds | |
| JSS18 The pitch path | JS3 holds (read, strip, print only) | JS8 holds under JSS29 (a) and (c); under (b) it waits for the core's evaluator |
| JSS19 The Bun layer | holds | the hosts are written against JSS32's protocol |
| JSS20 Bun's corpus | holds | not fetched; Bun's tag to pin before JS10 |
| JSS21 The single executable | holds as an aim | `--build-program`'s `js/` would edit `bin/arbace-go` and `bin/lib/program.bash`, both in `gate_key`: a key window, not only for mixed programs; under (b) it is the core's compiler |
| JSS22 Layout and keys | holds, refined | exact spellings (§20.8: `go/arbace/js.ae 'go/arbace/js/*'`, not `go/arbace/js*`, which `find -path` would match against a later `go/arbace/json/`); the crop-paths commit itself moves the keys and lands only in a key window (verified, §20.8) |
| JSS23 The oracle tier's hosts | **changed** | node is installed nowhere (the hosts trimmed 2026-12-10) and every oracle is pinned as extracted apks: JSS34 replaces (a)'s "`:node` now (installed)" |
| JSS24 The fetches | partly done | test262, TypeScript's cases and typescript-go fetched today by pin (§20.2); TypeScript's error baselines not in the sparse tree (JSS33); the rest per stage as written; the four UCD 17.0.0 files jdk26u lacks (JS6.3b) fetched 2026-12-11 by the user's OK, pinned in `test/js/ucd.edn` |
| JSS25 The budget | holds | the crops tier (§20.1) runs `js-essential` only when the crop's paths change, so a full share costs the essential gate less than when JSS25 was written |
| JSS26 The second engine | holds | under the core, QuickJS through ci would sit on the flat hub (CR2-CR5): a differential across the two memory worlds |
| JSS27 The sandbox's defaults | holds | |
| JSS28 When | overtaken for JS0-JS2 | the user started JS0-JS2 on 2026-12-10 (queue 658), beside the milestone's work; eval and AOT wait for JSS29-JSS32 |

### 20.6 test262 at its pin: what JSS7 (a) puts in scope

`features.txt` at `3cd87557820e` lists under "Standard language features" (stage 4), among others: `Temporal`,
`explicit-resource-management`, `iterator-sequencing`, `joint-iteration`, `iterator-includes`, `upsert`, `json-parse-with-source`,
`Math.sumPrecise`, `uint8array-base64`, `RegExp.escape`, `Error.isError`, `Atomics.pause`, `canonical-tz`,
`tail-call-optimization`. Under "Proposed language features" (stage 3, not recorded by JSS7 (a)): `decorators`, `ShadowRealm`,
`source-phase-imports`, `import-defer`, `export-defer`, `import-text`, `import-bytes`, `immutable-arraybuffer`, `await-dictionary`,
`error-stack-accessor`, `Iterator.prototype.join`, `nonextensible-applies-to-private`, `legacy-regexp` and three Intl proposals.
Measured (`awk` over `features.txt`; one-line `features:` counts): Temporal 6,774 files (4,627 in `built-ins/Temporal`, 2,066 in
`intl402/Temporal`), explicit resource management 483, `upsert` 72, `iterator-sequencing` 40, `json-parse-with-source` 22,
`tail-call-optimization` 35; the stage-3 ones: `source-phase-imports` 253, `import-defer` 252, `decorators` 31, `ShadowRealm` 64.

- **For JS1 (read), now:** the grammar at the pin includes `using` and `await using` declarations (explicit resource management)
  beside import attributes, RegExp modifiers and duplicate named groups; `import defer`, `import source` and decorators are stage
  3 (their parse tests not recorded, JSS7 (a)). TypeScript's legacy decorators are JS2's (JSS6 (a)).
- **For JS5-JS6 (eval), later:** Temporal with the ISO 8601 calendar and time zones from Go's tzdata is in scope by JSS7 (a); the
  survey had it as "**to verify**" (§6.3). An estimate of 10-18 days (Temporal's built-ins are about a fifth of `built-ins/`'s
  files): JSS35.

### 20.7 JS0-JS2, re-estimated with today's tools

| milestone | §15 | today | why |
|---|---:|---:|---|
| JS0 | 1-2 | 1-2 | the three trees are fetched and pinned already (§20.2), QuickJS's resolver is the C crop's (`:ccorpus2-v1.6.0`), and the resolver follows `bin/lib/jdk26u.bash` and `bin/lib/crops/gowhim.bash`; the work left is the spec, the lists and the crop-paths commit |
| JS1 | 7-12 | 7-11 | the parser and the early errors are the same work (4,805 parse negatives, two goals); the harness is not: repr/python's native reader gives the token and tree checks' shape with seeded mutants and a known file (`arbace.repr.python.lexcheck`, `parsecheck`), repr/mlir's `:full` layer the item-by-item layout kept beside the forms (`arbace.repr.mlir.full`) and `--controls FILE` (`bin/lib/repr-mlir/read.bash`), si's and oi's light drivers the Go forms' build by TamaGo's go alone, and bin/reap's `:asm-rows` and `:results` readers the records' shape (§20.1) |
| JS2 | 5-9 | 6-10 | the TS grammar after typescript-go's parser (13,327 lines of parser and scanner) and the stripping in Go with its Arbace mirror as before; added: the cases' multi-file `// @filename:` units, 333 `.tsx` files (JSX parked: classed, or JSX read for them, about 1-2 days), and the syntax-error verdicts, whose baselines the sparse pin lacks (JSS33) |
| **JS0-JS2** | **13-23** | **14-23** | |

### 20.8 The keys (§13.2), verified

**Which keys hash the two files the crop-paths commit edits** (read in `bin/arbace-go` and `bin/lib/{version,javac-key}.bash`):

| key | hashes `bin/lib/version.bash` | hashes `arbace/j2g/embed.ae` | how |
|---|---|---|---|
| `gate_key` | yes | yes | its `find` roots include `bin/lib` (version.bash is not excluded), and it hashes `arbace_embedded_sources`' files (all of `arbace/` less repr/java and the crop paths: embed.ae among them) |
| `gate_rest_key` | yes | no | roots `overlay x509roots bin/lib`; no `arbace/` |
| `arbace_runtime_key` | no | no | roots `arbace/lang go overlay/jdk jdk`; the crop paths only as exclusions, so a new pattern moves it only when it drops an existing file |
| `arbace_embedded_sources` | no | lists it | a list of paths, not a hash; its files' contents are hashed by `gate_key` and `arbace_aot_key` |
| `arbace_javac_key` | yes | yes | roots `arbace go overlay jdk x509roots bin/lib tamago/goroot tools/godump` |
| `arbace_javac_rest_key` | yes | no | roots `overlay x509roots bin/lib` |

So the commit that adds the JS paths moves `gate_key`, `gate_rest_key`, `arbace_javac_key` and `arbace_javac_rest_key` (and
`arbace_aot_key` through embed.ae): one gate build and one javac tool build, so it lands only in a key window. Its model, MLIR's
`8853f3255`, touched four files: `bin/lib/version.bash` (`arbace_crop_paths`), `arbace/j2g/embed.ae` (the excluded namespaces),
`test/gate/audit.ae` (the hosts' `crop-rules`) and `test/gate/gate-key-crops-test.bash` (a file at each new path, checked absent
from the keys; it failed on the base's version.bash and passed with the commit). The two `test/gate/` files are outside every
key's roots.

**Measured**, 2026-12-10, on this worktree at `e4316b396`, each state an uncommitted edit, reverted after with `git checkout --
bin/lib/version.bash arbace/j2g/embed.ae` and the scratch files removed (`git status --short` empty). The script (in the
worktree's `.tmp`, not committed), run under `ulimit -v 8388608`, with `ARBACE_HOST_EXE` and `ARBACE_GOROOT` unset as the gate has
them:

```
root=$(pwd); export TMPDIR=$root/.tmp/tmp; unset ARBACE_HOST_EXE ARBACE_GOROOT
. bin/lib/version.bash; . bin/lib/javac-key.bash
bin/arbace-go --gate-key; bin/arbace-go --gate-rest-key; arbace_runtime_key "$root"
arbace_embedded_sources "$root" | sha256sum; arbace_javac_key "$root"; arbace_javac_rest_key "$root"; arbace_aot_key "$root"
```

The edit to `arbace_crop_paths` (after MLIR's lines):
`go/arbace/js.ae 'go/arbace/js/*' go/arbace/jsi.ae 'go/arbace/jsi/*' arbace/repr/js.ae 'arbace/repr/js/*' arbace/js.ae 'arbace/js/*'
'bin/lib/repr-js/*' 'bin/lib/jsi/*'`; to embed.ae's excluded: `"arbace/repr/js.ae" "arbace/repr/js/" "arbace/js.ae" "arbace/js/"`.
The scratch files, one line each: `go/arbace/js.ae`, `go/arbace/js/lex.ae`, `go/arbace/jsi.ae`, `go/arbace/jsi/main.ae`,
`arbace/repr/js.ae`, `arbace/repr/js/print.ae`, `arbace/js.ae`, `arbace/js/check.ae`, `bin/lib/repr-js/corpora.bash`,
`bin/lib/jsi/x`; outside the keys' roots: `test/js/corpora.edn`, `doc/js/SPEC.md`, `bin/repr-js`. No tracked file matches any of
the patterns at the base, nor of the broader globs `go/arbace/js*`, `arbace/js*`, `arbace/repr/js*`, `bin/lib/js*` and
`bin/lib/repr-js*` (`find arbace go bin/lib -path PATTERN`: 0 for each).

| state | gate_key | gate_rest_key | runtime | embedded (list) | javac | javac_rest | aot |
|---|---|---|---|---|---|---|---|
| 0. base `e4316b396` | `7ba746101d6c` | `f22272b255ab` | `1f8fd557855f` | `6bed6cdbf145` | `37873d70d2fa` | `46786a7cdc56` | `b063f31cd940` |
| 1. base + the scratch files under the new paths (no list) | `78acf0e7b7a3` | `bf2ef56d9a08` | `9cd77fcb16be` | `56eb174cf797` | `6cfb5d131f81` | `fb63cbf01418` | `ee036cb26d18` |
| 2. base + `test/js/`, `doc/js/`, `bin/repr-js` only | = 0 | = 0 | = 0 | = 0 | = 0 | = 0 | = 0 |
| 3. version.bash's list edited | `02ead64549ac` | `57508163cd0f` | = 0 | = 0 | `09790e904088` | `46a6e038c8b7` | = 0 |
| 4. 3 + embed.ae's excluded edited (the commit's tree) | `a7657dc3e9f2` | `57508163cd0f` | = 0 | = 0 | `b64c22d7ddc6` | `46a6e038c8b7` | `56abc2111d8c` |
| 5. 4 + every scratch file of 1 and 2 | = 4 | = 4 | = 4 | = 4 | = 4 | = 4 | = 4 |
| 6. reverted | = 0 | = 0 | = 0 | = 0 | = 0 | = 0 | = 0 |

The base's `gate_key` equals the one doc/AGENDA.md records for next at `07c99b139` (`7ba746101d6c14baf188`). **The task's claim
holds**: the list's edit moves the keys that hash `bin/lib/version.bash` and `arbace/j2g/embed.ae` (3, 4), so it is one separate
commit that lands only in a key window; with it in place, files under the new paths move no key (5 = 4), where without it they
would move every one of them (1); `test/js/`, `doc/js/` and the command `bin/repr-js` are outside every key's roots with or
without it (2). Two cautions for that commit (JS0's): the spellings must be exact (a `find -path` pattern's `*` matches `/`, so
`arbace/js*` would also take a later `arbace/json.ae`), and every Go package the crop adds must sit under a listed path (a
`go/arbace/jsdump/` would be keyed).

### 20.9 What to decide

1. **JSS29** (the route), with **JSS31** and **JSS32**: they fix jsi's shape before any eval code; JS0-JS3 need none of them.
2. **JSS33** (TypeScript's syntax verdicts): JS2's exit depends on it, and (a) is a fetch.
3. **JSS35** (Temporal's place) and **JSS30** (AOT): can wait for JS4's start and JS6's end respectively.
4. **JSS34** (the oracle tier's pins): when the tier is first wanted (JS1's ESTree cross-check is optional).

All seven decided as recommended (the user, 2026-12-10, about 19:00 UTC; queue 658's rulings).

### 20.10 New proposals (JSS29-JSS35)

`git grep -E '\bJSS(29|3[0-9])\b'` on `e4316b396`: nothing; the ids continue from JSS28.

- **JSS29 The eval route against the core** (revises JSS3 and JSS13; §20.3). (a) jsi as surveyed, its own IR and frame machine,
  moved onto the core later; (b) the core first: JS waits for CR1, CR3 and CR7 and lowers into a JS-level dialect run by the
  core's evaluator; (c) a core-shaped jsi: its IR a `js` dialect in the kernel's shape (CRS2 (b)) with its inventory (CRS22),
  jsi's machine its first evaluator and, once the managed and control dialects exist, the core's oracle for JS (CRS17 (c));
  (d) JS on mliri over MLIR's dialects. *Recommended: (c)*: it starts at the ruling, costs about 6-11 days more than (a) now and
  about 7-15 less at the move, keeps JavaScript completable before the core, and gives CR7 a managed dialect drafted against
  test262. (d) bends MLIR's evaluator toward the core, against the ruling of 2026-12-08.
  **Decided (the user, 2026-12-10; queue 658): (c).**
- **JSS30 AOT** (revises JSS14). (a) js2g, jsi's IR to Go forms; (b) only the core's compiler (CRS18 (a)), no JS AOT before CR7;
  (c) with JSS29 (c), each `js` op defined once as a staged definition giving the interpreter's node and the emitter's Go template
  (Futamura F1 (a)'s `defnode`, the shape CRS17 (c) asks of the core). *Recommended: (c)*, decided by JS6's end; (a)'s cost
  (10-18 days) plus 2-4 for the definitions' discipline.
  **Decided (the user, 2026-12-10; queue 658): (c).**
- **JSS31 Where the lowering to the dialect lives** (JSS5 (a)'s consequence). (a) in Go forms in jsi beside the parser: run-time
  `eval`, `new Function` and dynamic `import()` lower in the program, and AOT programs need no Arbace executable; the Arbace side
  reads the dialect as data for printing, the inventory and the checks; (b) in Arbace as passes over the JS forms (Nanopass's
  way), run-time `eval` only inside Arbace's executable (jsi embedded: a key window for every change, CRS19 (b)). *Recommended:
  (a)*, the same reason as JSS5 (a).
  **Decided (the user, 2026-12-10; queue 658): (a).**
- **JSS32 The object protocol the runtime library is written against.** (a) the built-ins, realms, jobs, agents and the hosts
  (page world, Bun layer) in Go forms against an explicit protocol, ECMA-262's internal methods as a Go interface (CRS4 (b)'s
  messages), so one library serves jsi now and the managed dialect later; (b) tied to jsi's own representation (as wai's `js.ae`
  is); (c) built-ins self-hosted in JavaScript (as engine262 and SpiderMonkey's self-hosting), compiled by the engine. *Recommended:
  (a)*; (c) would be slow on an interpreter and needs the engine first. Cost: 2-4 days inside JSS29 (c)'s estimate.
  **Decided (the user, 2026-12-10; queue 658): (a).**
- **JSS33 TypeScript's syntax verdicts** (JS2's exit "the syntax-error baselines rejected"). The pinned sparse tree holds
  `tests/cases/` only. (a) widen the same commit's sparse set to `tests/baselines/reference/*.errors.txt` (a fetch with the
  user's word): the suite's own expected diagnostics, of which the parser's (the codes typescript-go's pinned `internal/parser`
  reports, read from its source and `internal/diagnostics`' table; the checker's grammar checks use 1xxx codes too, so the code's
  range alone does not decide) are the read level's own verdicts; (b) typescript-go's scanner and parser
  vendored as Go forms through repr/go's native reader (a conversion for the main host: about 46,000 lines with `ast`) and run as a
  second reader at check time; (c) no syntax-error level at JS2: the accepted files read and printed, the rest classed until (a).
  *Recommended: (a)*: own verdicts, one fetch, no vendoring.
  **Decided (the user, 2026-12-10; queue 658): (a).** The fetch has the user's word.
- **JSS34 The oracle tier's pins** (replaces JSS23 (a)'s "`:node` now (installed)"; §20.2). (a) every JS oracle pinned, never
  installed: `:node` the `nodejs` apk with its libraries (up to 18 library apks, `bin/lib/crops/apk-pin.bash`), TypeScript's parser by the
  `typescript` apk on it, acorn's npm tarball by SHA-256 (no apk), `:esbuild` the `esbuild` apk, `:bun` Bun's musl release binary
  by SHA-256, `:browser` Chromium's apks, each fetched when first wanted and run only in `bin/gate --oracle`; (b) no JS oracle
  until JS12. *Recommended: (a)*, the rule every crop now follows; nothing fetched before the user's word.
  **Decided (the user, 2026-12-10; queue 658): (a).** The fetches, each when first needed, have the user's word.
- **JSS35 Temporal's place** (JSS7 (a)'s consequence; §20.6). Temporal is stage 4 at the pin: 4,627 files in `built-ins/Temporal`.
  (a) inside JS6 with Date (JS6's 8-14 days become about 18-32); (b) a milestone of its own, JS6T, between JS6 and JS9, its cases
  `pending` in the records until it ends; (c) a ruling that parks Temporal as ECMA-402 is (not recorded), which narrows JSS7 (a).
  *Recommended: (b)*: the scope JSS7 (a) set, with Temporal's cost visible and JS6's exit kept reachable.
  **Decided (the user, 2026-12-10; queue 658): (b).**
