# Provenance of wasm/web/arbace.js against Go's lib/wasm (TamaGo go1.27.1)

Question: LICENSE.md:197-200 says `wasm/web/arbace.js`'s part 1 is "derived from ... `lib/wasm/wasm_exec.js` and
`lib/wasm/wasm_exec_node.js` ... Copyright 2018 and 2021". Answer: accurate for wasm_exec.js (taken almost line for line,
condensed). Not accurate for wasm_exec_node.js: nothing of it is in arbace.js.

History: one commit, `a03d63fd1` (2026-11-14, "wasm WA11, WA12 (WIP)"), added the file at 526 lines. It was not copied or
renamed from anything (`--diff-filter=A` gives only that commit) and has not changed since (`git diff a03d63fd1 HEAD` is empty).
That commit also added wai's `gojsnode.ae`, the Go port of Node's part. doc/wasm/WASM-SURVEY.md:1229 credits that file, not
arbace.js, to "wasm_exec.js and wasm_exec_node.js". JS7.4 deleted gojsnode.ae, but the joint wording stayed in the arbace.js
entry. arbace.js's own header (lines 3-4) and doc/wasm/WEB.md:17 name only wasm_exec.js, "Copyright 2018".

## Per part (arbace.js line : wasm_exec.js line, "x.js" = wasm_exec.js)

| arbace.js | Source | Evidence |
|---|---|---|
| 13-14 `encoder`/`decoder` | x.js 100-101 | identical lines (shared idiom) |
| 22 `enoent` | neither | Arbace's own |
| 23 `enosys` | x.js 8-12 | the same body on one line: `new Error("not implemented")`, `code = "ENOSYS"` |
| 24-127 `globalThis.fs` (memory tree, stdin) | mostly neither | The method set and signatures are Node's callback API, which `syscall/fs_js.go` calls: an ABI fact. x.js's are ENOSYS stubs. Traces of x.js: `writeOut` 46-51 is x.js's `writeSync` 19-25 (`outputBuf += decoder.decode(buf)`, `lastIndexOf("\n")`, flush up to nl), sent to `print` with the newline kept. `constants` 52 has x.js 17's seven keys, but with real Linux values instead of -1. |
| 128-133 `globalThis.process` | x.js 62-73 | the same stub: `getuid/getgid/geteuid/getegid` -1, `getgroups` and `umask` throw enosys, `pid: -1, ppid: -1`. `cwd`/`chdir` are real here, enosys in x.js |
| 134 `globalThis.path.resolve` | neither (shape of x.js 77-81) | x.js only joins the segments; arbace.js normalizes them |
| 136-143 input line, 16-19 `print` | neither | Arbace's own |
| 146 `class Go`, constructor 147-154 | x.js 103-117 | the same fields in the same order: `argv=["js"]`, `env`, `exit`, `_exitPromise`, `_pendingEvent`, `_scheduledTimeouts`, `_nextCallbackTimeoutID=1`. `exit` prints instead of `console.warn`; `globalThis.Go = class` becomes `class Go` |
| 156-220 `setInt64`, `setInt32`, `getInt64`, `loadValue`, `storeValue`, `loadSlice`, `loadSliceOfValues`, `loadString` | x.js 119-217 | Taken: the same names, order, algorithm and text, with block braces collapsed. The NaN-boxing (`nanHead = 0x7FF80000`, type flags 1-4, `f === 0` is undefined) and the 8-byte slots are the ABI. The *code* is x.js's: id pool `this._idPool.pop()` / `this._values.length`, `_goRefCounts[id] = 0` then `++` |
| 221 `timeOrigin` | x.js 224 | identical |
| x.js 219-222, 226-229 `testCallExport`, `_gotest` | (dropped) | test-only imports |
| 222-369 `importObject.gojs`, 25 entries | x.js 230-474 | The same 25 names in the same order (`diff` of the key lists: equal), and every body taken, often joined onto one line. Dropped: x.js's block comment 231-234, the per-import `// func ...` signature comments and the `// see comment above` tails. Changed: `wasmWrite` calls `globalThis.fs.writeSync` (x.js `fs.writeSync`, 255). Comment 253-254 is copied verbatim from x.js 287-288 ("for some reason Go failed to register the timeout event ... golang/go/issues/28975") |
| 373-404 `run` | x.js 479-553 | Taken, minus the `instanceof WebAssembly.Instance` check (480-482) and the comments: value table `[NaN, 0, null, true, false, globalThis, this]`, `fill(Infinity)`, `_ids` map, `offset = 4096`, `strPtr` with 8-byte alignment, argv/env pointer table, `wasmMinDataAddr = 4096 + 8192` and its error text |
| 406-410 `_resume`, 412-420 `_makeFuncWrapper` | x.js 555-563, 565-573 | identical but for braces (`const go = this; ... return event.result;`) |
| 423-424 `go`, `memory` | neither | The only common line is `const go = new Go();` (node.js 24): the usage idiom |
| 426-460 frame loop, input ring | neither | Arbace's own |
| 462-510 WebGPU bridge (`exec`, `handles`, `globalThis.arbace`) | neither | Arbace's own |
| 512-526 start | neither | `instantiateStreaming(fetch(url), go.importObject)` then `go.run` is the usage pattern of Go's `misc/wasm/wasm_exec.html` (31, 41), which LICENSE.md does not credit. These lines are generic, not taken text. Node's version (node.js 28-40) uses `fs.readFileSync`/`instantiate`/`process.exit` and differs |
| Node-specific parts | none present | arbace.js has nothing of wasm_exec_node.js's `process.argv` check, `require("fs"/"path"/"util"/"performance"/"crypto")`, `require("./wasm_exec")`, `go.env = Object.assign({TMPDIR...}, process.env)`, `go.exit = process.exit`, or the `process.on("exit")` deadlock handler (`_pendingEvent = { id: 0 }`) |

## Counts

Method (the script below): comments and whitespace are stripped from both files, and arbace.js lines of 1-2
tokens are ignored.
- **wasm_exec.js, exact:** 188 arbace.js lines equal a line of wasm_exec.js. 182 are in part 1 (lines 145-421, which have
  about 260 non-blank lines); 4 are in part 2 (13, 14, 53, 129); 2 are trivial (`} catch (err) {`, `})();`).
- **wasm_exec.js, near-identical:** 33 more part-1 lines equal 2-6 *consecutive* x.js lines joined together, i.e. a block with
  its braces collapsed. For example, 267 `"runtime.getRandomData": (sp) => { sp >>>= 0; crypto.getRandomValues(loadSlice(sp + 8)); },`
  = x.js 305-310. Another ~15 lines are the same statement with only `{ }` dropped, e.g. 168 `if (f === 0) return undefined;`
  vs x.js 136-138, and 400 vs x.js 544-546. There are also the 2 verbatim comment lines (253-254).
- **Part 1 lines with no counterpart:** only 145 (the section banner) and the deliberate edits 146, 150 and 236. In effect
  every line of part 1 is wasm_exec.js's.
- **Longest exact runs** (with the same order in both files):
  - 379-386 = x.js 503-513 (8 lines, `strPtr`)
  - 270-276 = x.js 315-321 (7, `finalizeRef`)
  - 412-417 = x.js 565-570 (6, `_makeFuncWrapper`)
  - 173-178 = x.js 147-153 (6, `storeValue`'s NaN case)
  - 290-305 = x.js 364-378 (`valueCall`)
  - 306-335 = x.js 382-412 (`valueInvoke`, `valueNew`): runs broken only by the dropped `// see comment above` tails

  Collapsed lines break the line runs. At the block level, arbace.js 146-420 follows x.js 103-573 in one order from start to
  end.
- **wasm_exec_node.js:** 3 lines: `const go = new Go();` (423 / 24), `go._resume();` (417 / 33), `console.error(err);` (524 / 38).
  All three are generic and come from different contexts. No run.

Sample pairs:
- arbace.js 187 `id = this._idPool.pop();` = x.js 167
- arbace.js 283 `sp = this._inst.exports.getsp() >>> 0;` = x.js 335 (less the comment)
- arbace.js 399 `const wasmMinDataAddr = 4096 + 8192;` = x.js 543
- arbace.js 255 `console.warn("scheduleTimeoutEvent: missed timeout event");` = x.js 289

## Conclusion per file

- **wasm_exec.js: derived.** Part 1 (the helpers, the 25 gojs imports, the `Go` class's constructor, `run`, `_resume` and
  `_makeFuncWrapper`) is wasm_exec.js's code, condensed. That is more than ABI compatibility: it keeps the same local names,
  the same statement order, the dropped-or-kept choices and a verbatim comment. Part 2 also follows wasm_exec.js's
  placeholders in a few places: `enosys`, the line-buffered `writeSync`, and the `process` stub's values. The credit stands.
  The licence is Go's BSD-3-Clause, the text of `$GOROOT/LICENSE` ("Copyright 2009 The Go Authors"); the file's own
  notice is "Copyright 2018 The Go Authors".
- **wasm_exec_node.js: unrelated** (not even ABI-related: it is Node glue, not imports). Its credit and "2021" should go. They
  are left over from wai's deleted `gojsnode.ae`.
- **Side finding:** LICENSE.md says "the notice is kept at the top of `arbace.js`". That is not literally true. arbace.js
  1-8 paraphrases the origin ("Copyright 2018 The Go Authors, BSD-3-Clause"); it does not reproduce wasm_exec.js's
  three-line notice. BSD-3 clause 1 asks source redistributions to retain the notice. Either add the three lines
  (`// Copyright 2018 The Go Authors. All rights reserved.` / `// Use of this source code is governed by a BSD-style` /
  `// license that can be found in the LICENSE file.`) at arbace.js's top, or reword LICENSE.md. Variant A below assumes the
  notice is added; variant B describes the file as it is.

## What was done (2026-12-12, queue 663)

Go's three-line notice from `lib/wasm/wasm_exec.js` was put at the top of `arbace.js`, verbatim (four lines above its own
header, so the line numbers above are this report's, before that commit: add 4 for the file after it); its header's path to the
Go tree became `$GOROOT/lib/wasm/wasm_exec.js`; LICENSE.md's entry names what was derived and from which file, and drops
`wasm_exec_node.js` and 2021, which were `gojsnode.ae`'s; the corpus `arbace-own`'s pins (`bin/lib/repr-js/corpora.bash`'s
`JSC_ARBACE_JS_SHA256`, `test/js/corpora.edn`) moved with it.

## The matching script

Run as `awk -f match.awk GO_FILE arbace.js` (GO_FILE `$GOROOT/lib/wasm/wasm_exec.js` or `wasm_exec_node.js`, at
`arbace.js`'s commit before the notice): each line of `arbace.js` with more than two tokens whose normalized text (comments,
whitespace and a final `;` removed) is a normalized line of the Go file, printed as `ARBACE-LINE<TAB>GO-LINE<TAB>TEXT`. Against
`wasm_exec.js` it prints 188 lines, against `wasm_exec_node.js` 3.

```awk
function norm(s){ gsub(/\/\/.*$/,"",s); gsub(/[ \t]+/,"",s); sub(/;$/,"",s); return s }
function ntok(s,  t){ t=s; gsub(/[A-Za-z0-9_$."]+/," W ",t); gsub(/[^A-Za-z0-9_$." ]/," P ",t); return split(t,a," ") }
FNR==NR { n=norm($0); if(n!="") { go[n]=go[n] ? go[n] : FNR }; next }
{ n=norm($0); if(n!="" && ntok(n)>2 && (n in go)) print FNR "\t" go[n] "\t" $0; }
```
