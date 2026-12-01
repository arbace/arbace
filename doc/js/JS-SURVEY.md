# JavaScript and TypeScript as a crop: survey and plan

Status: survey and plan, 2026-12-01, at the user's request: JavaScript (with TypeScript) as a new crop, read, eval, AOT and print,
scoped by the user to two targets. This is a design document only. No code under `arbace/`, `go/`, `bin/`, `tools/`, `wasm/` or
`test/` changed. The only files written are this one, a journal entry and one AGENDA line. Nothing here is adopted: the decisions
are the user's, as proposals JSS1-JSS28 (§16). The milestones are JS0-JS12 (§15), with five optional ones.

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
19 Sources.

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

### 10.3 The sandbox (JSS19 (a))

The user called the server side "a dangerous scaffolding". A Bun app on Arbace runs with the page world's discipline: the file
system only through declared mounts (WAS45 (a)'s lexical sandbox, read-only mounts EROFS), the network loopback only unless a flag
opens it, no child processes but declared ones, no environment but declared variables. Checks always run so; a person running an
app opens what it needs (`--allow-net`, `--mount`), as Deno's flags do. This costs little (the hosts are Arbace's code) and is a
selling point Bun itself does not have.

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

- **JSS1 The crop.** (a) one crop `:js` "JavaScript", TypeScript a dialect inside it, the two targets its hosts and corpora; (b) two
  crops, JavaScript and TypeScript (TS's eval and AOT would repeat JS's after stripping); (c) three (core, page, Bun). *Recommended:
  (a)*.
- **JSS2 When it enters `cells.edn` and `crops.edn`.** (a) at JS12, in one commit, scored apart before (MLS2 (a), RVS2 (a)); (b) at
  JS1, eval and AOT 0 until JS9; (c) a `:status :building` outside the goal's mean (a crops-score change). *Recommended: (a)*.
- **JSS3 The engine's route.** (a) Arbace's own, spec-shaped Go forms from wai's value model; (b) goja or Sobek vendored as Go forms
  through repr/go; (c) QuickJS through the C crop as the engine; (d) engine262. *Recommended: (a)* (§6.1); (c) as the optional second
  engine JS-Q, (d) as reading and JS-E.
- **JSS4 The forms.** (a) ESTree's names, typescript-estree's for TS; (b) the spec's productions; (c) esbuild's or TypeScript's
  internal trees. *Recommended: (a)*.
- **JSS5 Where the parser lives.** (a) in jsi (Go forms), `jsi dump` feeding repr/js; (b) esbuild's parser vendored as a second
  reader; (c) a parser in Arbace and another in jsi for `eval`. *Recommended: (a)*: one parser serving read and run-time `eval`, as
  repr/go's native reader serves goi.
- **JSS6 TypeScript's meaning.** (a) type stripping with Bun's (esbuild's) lowering of enums, namespaces, parameter properties and
  legacy decorators; no checking; (b) erasable syntax only (Node's default), enums refused; (c) type checking via typescript-go now.
  *Recommended: (a)*; (c) as JS-T later.
- **JSS7 The language's pin.** (a) ES2026 plus what the 2027 draft has at stage 4 at test262's pin; stage-3 features not recorded;
  (b) everything test262 has. *Recommended: (a)*.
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
  over the forms; (c) a QuickJS-style bytecode. *Recommended: (a)*.
- **JSS14 AOT.** (a) js2g: the IR to Go forms, built by TamaGo's go; (b) no AOT cell; (c) through Java forms and j2g. *Recommended:
  (a)*.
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
  --oracle`; (b) none. *Recommended: (a)*.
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
