# The core's semantic inventory: the report (CR0.5)

2026-12-15, on the branch `core-1215` (core work joins main after the tag, doc/core/PLAN.md rule 6). This is CR0's exit document
(doc/core/PLAN.md §2): what the eighteen crops' heads are, what the core needs for them, and the questions they put to D1. Sections
1 to 8 are written; section 9 is generated (`bin/core-inventory report`) and is regenerated, not edited.

**Ruled (D1, the user, 2026-12-15):** every recommendation of §3, §4 and §5's classification, with the survey's CRS3 (b), CRS8 (b),
CRS9 (b), CRS13 (b) and the kernel's two families (doc/CORE-SURVEY.md, "Decided (the user, 2026-12-15)"). The vocabulary and the
inventories follow: the proposals adopted (`mach/intrinsic` and `mach/target-op` one, `place/ref` over both worlds), the axes'
values of §4 added and the heads that used the nearest value moved to them, the transcendentals on `num/transcendental`, C++'s `new`,
`delete` and allocation functions on `flat/alloc` and its references on `place/ref`. Sections 1 to 8 are the report as written
before the ruling; section 9 is regenerated after it.

**Corrected (D4, the user, 2026-12-17; doc/core/PLAN.md §4):** the decision brief found two errors of data, and section 9 is
regenerated with them fixed. The report merged a candidate's default axes into every entry, so an entry's own value counted beside
the default it contradicts: OCaml's one-shot effect captures and C++'s coroutine frame counted as `dc/capture`'s default
`:multi-shot`. By the user's ruling (b), an entry's value replaces its candidates' defaults only on the axes where a head has one
value, declared as data (`exclusive-axes` in test/core/inventory.ae): `:concurrency`, `:evaluation`, and `:control`'s shots
(`:one-shot`, `:multi-shot`, `:generators`); every other axis still joins the entry's values to the defaults (a vector integer
operation is `:vector` and still `num/int`'s `:wrap`). Three controls of the report's own guard the rule. And x86-64's `pause`,
`monitor`, `mwait` and their kin were classed `:concurrency :go-mm`: they are the machine's waits under `:x86-tso`. The changes in
§9, crops before and after: `:control :multi-shot` 4 to 2 (Haskell and Scheme alone), `:one-shot` 8 to 6 (Python's generators
and C++'s coroutines count as `:generators`); `:concurrency :go-mm` 3 to 1 (Go), `:c11` 13 to 11, `:global-lock` 1 to none,
`:x86-tso` asm-amd64's 49 heads to 57; `:evaluation :call-by-need` 5 to 2. Separately, Rust's intrinsics level gained `va_arg`,
`va_copy` and `va_end` (K2's C-variadic definitions), now one entry: 40,368 heads. The counts of sections 1 to 8 are left as
written.

The inventory itself is data: `test/core/axes.edn` (the paradigm axes), `test/core/candidates.edn` (the candidate core operations)
and `test/core/inventory/CROP.edn` (one a crop). `bin/core-inventory` checks it against the crops' own sources: every head of every
level has exactly one entry, no entry is stale, every candidate and axis value exists, every universe's file is an input of the gate
step `core-inventory` (the full tier, 2 GiB, 2 m 54 s for the eighteen crops), and eight negative controls a crop fail as they must
(144 of 144; since D4, 2026-12-17, three more for the report's merge of axes: 147 of 147).

## 1. How it was made

| step | who | what |
|---|---|---|
| CR0.1 | the main session | the vocabulary: eleven axes (83 values), 133 candidates in 17 dialects |
| CR0.2 | the main session | the format, the check, its controls, the gate step |
| CR0.3 | the main session | the pilot: Scheme, Wasm and C (1,344 heads); the vocabulary grew to 140 |
| CR0.4 | ten agents in worktrees, each reviewed and merged by the main session | Go, LLVM IR, the JVM's class files, MLIR, the three assembly crops and Python (Sonnet, medium); Clojure with Java, C++, Rust, OCaml, Haskell and JavaScript (Opus, medium) |
| CR0.5 | the main session | this report, and the generator of its tables |

The reviews changed what the agents brought, and the check grew with them:

- **LLVM IR's tables were read as lines.** Its intrinsics and debug-info levels took every line of the generated files as a head
  (the comments, the `ns`, the `def`, each intrinsic's type signature). They now evaluate the tables' defs and take each line's first
  word (`:take :first-words`): 16,423 intrinsics by name, 30 debug-info node kinds (507 lines before).
- **A definer's name was a computed family.** C++'s runtime functions, Clojure's core functions and macros, the Java forms' macros
  and x86i's routines were named "FILE TOP: NAME", because the extractor took a bare symbol for a computed argument. `:calls` now
  takes `:symbols true`, and the heads are the names.
- **Python's check took 2 m 9 s**, reading all 29 MB of `go/arbace/py` for builtins registered in ten files. The check now skips a file
  whose text never names the call's head: 28 s, the directory universe still complete.
- **A single const** (a64i's `OpSYS`, outside the const blocks) was out of reach; `:consts` reads it now.
- **Two duplicates merged:** `str/concat` (proposed by Go and by Python), x86i's `nop` (a routine of two files).

The universe shapes, in the end: `:def`, `:edn`, `:calls`, `:fields`, `:case`, `:switch`, `:consts`, `:spec-table`, `:spec-spans`,
`:lines` and `:list` (the check's docstring).

## 2. In numbers

Every count here is summed from §9's generated tables, the entries counted from test/core/inventory/; regenerate §9, then this.

Eighteen crops, 115 levels, **40,456 heads**: 37,246 core (92%), 1,221 front, 956 syntax, 1,033 library. They take about 3,070
entries; the large levels are tables classified by family patterns (LLVM's 16,423 intrinsics, arm64's 7,484 instruction records,
MLIR's 3,460 operations, RISC-V's 3,122 records, x86-64's 2,591 mnemonics). Only 276 heads (0.7%) come from explicit lists, each
with its reason; three entries are catch-all patterns (§6).

| crop | levels | heads | core | front | syntax | library | the survey's estimate (§1.1), for the forms |
|---|---:|---:|---:|---:|---:|---:|---|
| Clojure | 5 | 762 | 320 | 51 | 3 | 388 | 25 special forms: 24 measured (`analyze.ae`'s `clojure-specials`) |
| Java | 5 | 197 | 167 | 29 | 1 | | 13 special forms, 19 macros: 16 and 20 |
| Go | 8 | 837 | 786 | 13 | 31 | 7 | about 107: 123 (declarations, statements, expressions, builtins, types), with goi's 51 node kinds and 663 operations |
| C | 5 | 270 | 232 | 26 | 11 | 1 | about 115: 148, with the node program's 122 |
| C++ | 8 | 382 | 306 | 59 | 16 | 1 | C's plus about 70: 203 (its printer takes C's heads too), sema's 114 |
| LLVM IR | 8 | 16,825 | 16,640 | 43 | 80 | 62 | about 85: 76 instructions and 17 items |
| Rust | 17 | 350 | 297 | 35 | 18 | | about 65: 139, with MIR's 130 and 81 intrinsics |
| Scheme | 2 | 514 | 274 | 5 | | 235 | 10 core forms: 10, and 504 primitives |
| OCaml | 9 | 331 | 257 | 53 | 7 | 14 | about 108: 118, Lambda's 22, 191 primitives and externals |
| Python | 4 | 392 | 257 | 5 | 9 | 121 | 112 ASDL nodes, about 80 IR operations: 88 and 100 |
| Haskell | 8 | 962 | 824 | 81 | 26 | 31 | about 30 top heads, STG about 36: 124, STG's 38, 762 primops |
| WebAssembly | 4 | 601 | 592 | 4 | 5 | | 15 items, 493 instructions: 23 and 567 |
| x86-64 asm | 4 | 2,757 | 2,713 | 11 | 33 | | open: 2,591 mnemonics |
| arm64 asm | 4 | 7,712 | 7,664 | 11 | 37 | | open: 7,484 records, a64i's 128 operations |
| RISC-V asm | 4 | 3,292 | 3,070 | 194 | 28 | | open: 3,122 records, 72 pseudo-instructions |
| MLIR | 6 | 3,523 | 2,370 | 441 | 603 | 109 | per dialect: 3,460 operations |
| JVM class files | 5 | 278 | 164 | 77 | 37 | | the opcodes: 202 |
| JavaScript | 9 | 471 | 313 | 83 | 11 | 64 | about 70 node kinds: 73, TypeScript's 77, the IR's 125 |

**The vocabulary.** 140 candidates and the 32 proposed (§3, adopted by D1): 172. `core/const` serves all eighteen crops; `num/int`, `num/float`,
`num/conv` and `core/call-indirect` seventeen; 26 candidates serve one crop, and three serve none (`bound/lift`, `bound/lower`,
`type/handle`). Of the 94 axis values two are touched by no head: `concurrency global-lock` and `undefined no-ub`.

## 3. The proposals: the vocabulary's growth, for D1

The crops proposed 32 candidates. None is adopted until the user rules (PLAN §4); they sit in `candidates.edn` under each crop's
`;; CR0.4 proposals` comment so that the inventories can name them now. The report's recommendations:

| proposal | by | in crops now | recommendation |
|---|---|---:|---|
| `mach/intrinsic`, `mach/target-op` | MLIR, LLVM IR | 1, 1 | **merge** into one: a target instruction reached as an operation from a crop that is not assembly, its meaning the ISA crop's instruction |
| `place/ref` | Go | 3 | adopt, **widened to both memory worlds**: Rust's borrows (a flat address the front checks, then erases), C++'s references (classed `type/ptr` for want of it), JavaScript's mapped `arguments` |
| `flat/alloc` | MLIR | 1 | adopt; C++'s `operator new` and `delete` and C's `malloc` are `:library` today for want of it, and move to it |
| `obj/equal`, `obj/compare`, `obj/hash` | Go, OCaml | 5, 1, 1 | adopt as one family: equality, total order and hash by the value's own rule (`obj/eq` and `obj/identity-hash` stay for identity) |
| `obj/map`, `obj/persistent` | Go, Clojure | 2, 1 | adopt both: a mutable keyed collection, and the persistent collections sharing structure |
| `obj/slice`, `str/concat`, `str/compare`, `str/slice` | Go (`str/concat` also Python) | 1, 5, 4, 2 | adopt: views and the string operations the minimal `str/` lacked |
| `dc/recover` | Go | 1 | adopt: valid only in a deferred call, a call away from any `dc/try` |
| `scf/iterate` | Python | 1 | adopt, and offer it to JavaScript's `for-of` and Rust's `for` |
| `obj/property`, `obj/proto`, `place/lookup` | JavaScript | 1 each | adopt: the descriptor model, the replaceable prototype link, name lookup through run-time records (`with`, sloppy direct `eval`) |
| `place/dynamic` | Clojure | 2 | adopt: a dynamic binding over an extent, conveyed to futures and agents (Scheme's `parameterize` is a candidate user) |
| `conc/monitor`, `conc/once`, `conc/thread-local`, `conc/interrupt`, `conc/job`, `conc/kernel` | JVM, C++, LLVM IR, Haskell, JavaScript, MLIR | 3, 2, 4, 1, 1, 1 | adopt all six: an object's reentrant monitor, a guarded first-use initialization, a per-thread place, an asynchronous exception with masking, a run-to-completion job, a grid launch |
| `flat/discriminant` | Rust | 1 | adopt: an enum's variant index through its layout (a tag or a niche) |
| `obj/tensor`, `scf/nest`, `scf/parallel` | MLIR | 1 each | adopt; `scf/parallel` is also OpenMP's and OpenACC's loop |
| `num/crypto`, `unit/reloc`, `mach/capability` | the assembly crops | 3, 3, 1 | adopt; LLVM's crypto intrinsics, now on the target operation, could name `num/crypto` too |

## 4. The values the axes lack, for D1

- **`:concurrency`** has no value for x86-TSO, arm64's other-multi-copy-atomic model or RISC-V's RVWMO (the assembly crops left the
  axis off), for an event loop's run-to-completion (JavaScript used `:single-thread`), or for OCaml 5's model (local data-race
  freedom; OCaml used `:global-lock`, oi's own).
- **`:typing`** has no value for TypeScript's erased, gradual typing (used `:structural`).
- **`:state`** has nothing for Haskell's `State#` token: effects ordered by a data dependency, erased at run time (in notes only).
- **`:undefined`**: arm64's and RISC-V's division by zero is a defined result, not a trap (used `:defined-or-trap`, the nearest).
- **`:numerics`** lacks saturating arithmetic (LLVM's `*.sat` and `*.fix` intrinsics); **`type/vector`** lacks scalable vectors
  (`vscale`).
- **`num/math`** is documented IEEE-exact, but the transcendentals are not correctly rounded, and the crops disagree: LLVM IR classes
  `llvm.sin` and its kin `:library`, MLIR (`math.*`) and Rust `num/math`, Scheme `num/generic`. A value, or a candidate of their own,
  and one classification for all.

## 5. What the inventory says about the survey's questions

- **Control (CRS7).** Every crop's non-local control lands on `dc/`. Scheme's conditions are effects (a handler runs in the raiser's
  context); C's `setjmp` is a prompt; OCaml 5's effects are one-shot (`runstack` a prompt, `perform` a perform with a capture,
  `resume`); Haskell's `control0#` and `prompt#` are multi-shot (hsi copies the frames); Go's `defer`, `panic` and `recover` are a
  finally, a throw and the recover above; JavaScript's async is a suspension and a job; C++'s coroutines are lowered to state machines
  (a one-shot capture); Rust's and C++'s unwinding is flat, a pending flag checked after calls; OCaml's static exceptions are local
  jumps. This is evidence for delimited control as the one mechanism, with one-shot against multi-shot as an attribute.
- **The memory worlds (CRS3).** References cross the worlds (`place/ref`, §3); C++'s RTTI, closures and `new` live in flat memory;
  Rust's discriminant is read through the layout; Wasm's GC sits on `obj/` and its linear memory on `flat/`; MLIR's memref is
  `bound/view`; OCaml's uniform representation (an immediate or a tagged block) is exposed through `Obj` (`:manual-in-managed`), and
  Go's `unsafe.Pointer` is a managed pointer retyped (`:pointer-into-managed`).
- **Types (CRS8).** No crop has a type-level head the core must execute beyond run-time tests and casts (`obj/is`, `obj/tag`,
  `obj/cast`) and dispatch: OCaml's types are all `:front`, Haskell's 17 of 20, TypeScript's 77 of 77; Rust's and C++'s generics are
  monomorphized by the front; Java's are erased; the Haskell crop's Core is untyped.
- **Numerics and undefined behaviour (CRS9).** The crops need wrapping (Java, OCaml's 63-bit ints), checked arithmetic (Rust's Assert
  over the overflow flag), flags as results (x86 always, arm64 in its S forms, RISC-V never), saturation (§4), IEEE, and poison
  against undef (LLVM IR; both `core/undef`, a difference only an optimizer sees). Division by zero is a trap on x86, a defined result
  on arm64 and RISC-V, and a catchable exception on the JVM (no `core/trap` there).
- **Objects and dispatch.** `obj/send` carries Python's dunder protocol, JavaScript's thirteen internal methods (which Proxy reifies),
  Clojure's reflective `.` and OCaml's `Lsend`; its message set must name them. Python's descriptor protocol and `with` (an exit that
  may swallow the exception) are compositions today and may want candidates of their own. Clojure's keyword-invoke sites and protocol
  caches are relinked inline caches (`disp/link`), as `invokedynamic` is for the class files.
- **The kernel's shape (CRS2 (b)).** LLVM's `phi` has no core operation (classed `cf/br` with a note): MLIR's blocks take arguments,
  and the kernel's should. MLIR's region terminators (`scf.yield`, `linalg.yield`) are `:syntax` here; in a kernel with regions they
  are its structure.
- **Where crops disagree on the same thing**, for one ruling each: the transcendentals (§4); mutexes (`:library` in OCaml and Go, the
  JVM's monitor core); Haskell's `MVar` on `conc/chan` with `:stm`; RAII's `dc/finally` at C++'s scope ends against MIR's explicit
  drop calls on every exit edge.

## 6. The inventory's weak spots

- **Explicit lists:** 276 heads, each with its reason; MLIR's `builtin.ae` cannot be read by the Clojure reader (`::ck/none`), so its
  scalar types are listed, and a `:calls` universe over `arbace/repr/mlir/ops/*.ae` failed (`::et/unknown`).
- **Catch-alls:** Clojure's macros (`:front`) and functions (`:library`) each end in `.*`, after entries for the language-level ones;
  a new language-level var would be classed without notice. LLVM's debug info is one `:syntax` pattern, by design.
- **Coarse families:** arm64's and RISC-V's vendor, P-extension and SME families; MLIR's 3,460 operations are patterns of exact names
  generated by a script the agent did not keep.
- **Out of reach:** x86i's AVX families (`avxFamilies`); `Compiler.ae`'s `specials` (field symbols), so the universe reads
  `analyze.ae`'s copy and nothing keeps the two in step; a `:def` is evaluated without its file's aliases, so LLVM's `intr.ae`
  (`str/split`) and Python's IR table (closures over a private counter) are read through other shapes.
- **The emulators against the tables:** a64i executes none of SVE, SME, MTE, PAC, MOPS or GCS, most of arm64's 7,484 records; rv64i's
  174 operations and x86i's 72 routines are subsets of their tables.

## 7. Findings for the crops' owners

Reported by the pilot and the agents, not fixed:

- **C:** ci's `iBuiltins` and `fBuiltins` are consulted but filled nowhere; `doc/c/CI.md`, which `go/arbace/ci/load.ae` cites, is
  not in the tree.
- **C++:** `arbace/cpp/lower.ae`'s `inst-stmts*` has no case for `ptrtoaddr` and refuses debug records, and its
  `extractelement-dynamic` case is reached by no instruction word; its docstring cites `doc/cpp/LLVM.md`, not in the tree;
  `types.ae`'s `builtin-words` holds `__ibm128`, which x86-64 cannot represent.
- **Rust:** doc/rust/MIR.md §2 says the MIR forms come only from the helper, but the front builds them (`build.ae`, `passes.ae`); §3
  lacks `BoxDerefTransmute`, the `:unique` borrow, the callee kinds and `aggregate_raw_ptr`'s `rawptr`; `run.ae`'s docstring on C++'s
  CX8 may be stale.
- **Haskell:** `tools/hsprimops/primops.awk` leaves the SIMD `<VECTOR>` templates uninstantiated (25 template names stand for about
  1,000 primops); `convert.ae` has no case for arrows or `TransStmt`, which SPEC §5.1 and §5.5 list; STG-SPEC §9 lists Core's `type`,
  `coercion` and `tick`, which the native front never makes.
- **OCaml:** `typer/lambda.ae`'s docstring omits `Lsend` and `Lifused`.
- **JavaScript:** doc/js/SPEC.md §11.2.2 and §11.2.5 say 111 IR operations, the table has 125; `test/js/inventory.edn` holds the
  crop's own inventory in its own vocabulary, kept until CR0 (§11.2.5): to retire or rebase on `js.edn`.
- **Clojure, Java:** the survey's table says 13 Java special forms, `analyze.ae`'s `arbace-specials` has 16.
- **The assembly crops:** neither arm64's nor RISC-V's table holds TME records, which the surveys may mention.

Python, Go, the JVM, Scheme, Wasm and MLIR's agents found nothing broken beyond §6.

## 8. What comes next

D1 (PLAN §4) brings the user, in one message, the survey's questions with this report's evidence: CRS13 (provenance), CRS8 (types),
CRS9 (numerics and undefined behaviour), CRS3 (the memory worlds), the kernel's two families, and this report's own: the 32
proposals (§3), the axes' values (§4) and the classifications to make one (§5's last item). What the user rules folds into the
vocabulary (the adopted proposals move out of their comments, the rejected are removed, the inventories follow, and the check keeps
them honest), and CR1 starts from it.

## 9. The tables (generated)

`bin/core-inventory report` as regenerated on 2026-12-25 (main at 5f8cae372e); §2's counts are summed from them, the counts of
§1 and §3 to §8 are left as written.

<!-- generated: bin/core-inventory report (test/core/inventory.ae); regenerate, do not edit -->

### The levels

| crop | level | universe | heads | core | front | syntax | library |
|---|---|---|---:|---:|---:|---:|---:|
| clojure | special-forms | def | 24 | 22 | 0 | 2 | 0 |
| clojure | exprs | case | 40 | 39 | 0 | 0 | 1 |
| clojure | code | calls | 43 | 42 | 0 | 1 | 0 |
| clojure | core-macros | calls | 80 | 32 | 47 | 0 | 1 |
| clojure | core-fns | calls | 575 | 185 | 4 | 0 | 386 |
| java | members | case | 7 | 7 | 0 | 0 | 0 |
| java | code | case | 36 | 27 | 9 | 0 | 0 |
| java | macros | calls | 20 | 0 | 19 | 1 | 0 |
| java | operators | def, list | 81 | 81 | 0 | 0 | 0 |
| java | nodes | calls | 53 | 52 | 1 | 0 | 0 |
| go | decls | case, list | 10 | 5 | 2 | 3 | 0 |
| go | statements | case, list | 28 | 24 | 1 | 3 | 0 |
| go | expressions | case, def, list | 46 | 44 | 1 | 1 | 0 |
| go | builtins | case | 26 | 21 | 3 | 0 | 2 |
| go | types | case, list | 13 | 8 | 4 | 1 | 0 |
| go | nodes-expr | case | 28 | 23 | 1 | 4 | 0 |
| go | nodes-stmt | case | 23 | 20 | 1 | 2 | 0 |
| go | ops | calls | 663 | 641 | 0 | 17 | 5 |
| c | expressions | case, list | 57 | 49 | 7 | 1 | 0 |
| c | statements | case | 20 | 19 | 0 | 1 | 0 |
| c | declarations | case | 18 | 8 | 9 | 1 | 0 |
| c | types | case, def, list | 53 | 47 | 6 | 0 | 0 |
| c | nodes | switch | 122 | 109 | 4 | 8 | 1 |
| cpp | expressions | case, list | 83 | 60 | 19 | 4 | 0 |
| cpp | statements | case, list | 26 | 21 | 4 | 1 | 0 |
| cpp | declarations | case, list | 41 | 17 | 21 | 3 | 0 |
| cpp | types | case, def, list | 53 | 37 | 15 | 1 | 0 |
| cpp | sema-expressions | case | 81 | 76 | 0 | 5 | 0 |
| cpp | sema-statements | case | 20 | 19 | 0 | 1 | 0 |
| cpp | sema-initializers | case | 13 | 12 | 0 | 1 | 0 |
| cpp | runtime | calls | 65 | 64 | 0 | 0 | 1 |
| ocaml | expressions | case | 34 | 28 | 6 | 0 | 0 |
| ocaml | patterns | case | 19 | 13 | 5 | 1 | 0 |
| ocaml | types | case | 14 | 0 | 14 | 0 | 0 |
| ocaml | modules | case | 18 | 6 | 12 | 0 | 0 |
| ocaml | classes | case | 15 | 9 | 5 | 1 | 0 |
| ocaml | items | case | 18 | 8 | 9 | 1 | 0 |
| ocaml | lambda | switch | 22 | 19 | 0 | 3 | 0 |
| ocaml | primitives | switch, calls | 128 | 123 | 2 | 1 | 2 |
| ocaml | externals | calls | 63 | 51 | 0 | 0 | 12 |
| scheme | core-forms | spec-table | 10 | 10 | 0 | 0 | 0 |
| scheme | primitives | calls, fields | 504 | 264 | 5 | 0 | 235 |
| haskell | decls | case | 44 | 5 | 28 | 11 | 0 |
| haskell | expressions | case, list | 41 | 16 | 23 | 2 | 0 |
| haskell | patterns | case | 19 | 6 | 12 | 1 | 0 |
| haskell | types | case | 20 | 1 | 17 | 2 | 0 |
| haskell | core | case | 10 | 8 | 1 | 1 | 0 |
| haskell | stg | switch | 38 | 35 | 0 | 3 | 0 |
| haskell | machine | consts, calls | 28 | 28 | 0 | 0 | 0 |
| haskell | primops | def | 762 | 725 | 0 | 6 | 31 |
| rust | items | case, list | 20 | 8 | 12 | 0 | 0 |
| rust | statements | case | 6 | 1 | 1 | 4 | 0 |
| rust | expressions | case | 44 | 38 | 4 | 2 | 0 |
| rust | operators | case | 31 | 31 | 0 | 0 | 0 |
| rust | patterns | case | 19 | 12 | 1 | 6 | 0 |
| rust | types | case | 19 | 10 | 7 | 2 | 0 |
| rust | mir-places | case | 8 | 5 | 3 | 0 | 0 |
| rust | mir-operands | case | 4 | 4 | 0 | 0 | 0 |
| rust | mir-rvalues | case | 14 | 13 | 1 | 0 | 0 |
| rust | mir-aggregates | case | 6 | 6 | 0 | 0 | 0 |
| rust | mir-statements | case | 12 | 6 | 3 | 3 | 0 |
| rust | mir-terminators | case | 15 | 13 | 2 | 0 | 0 |
| rust | mir-unwind | case, list | 4 | 4 | 0 | 0 | 0 |
| rust | mir-asserts | case | 10 | 10 | 0 | 0 | 0 |
| rust | mir-operators | def, list | 46 | 46 | 0 | 0 | 0 |
| rust | mir-callees | list | 11 | 9 | 1 | 1 | 0 |
| rust | intrinsics | case, calls | 81 | 81 | 0 | 0 | 0 |
| llvm | instructions | def, list | 76 | 69 | 0 | 7 | 0 |
| llvm | constants | def, list | 57 | 57 | 0 | 0 | 0 |
| llvm | types | case, def, list | 23 | 20 | 0 | 3 | 0 |
| llvm | items | case, list | 17 | 10 | 0 | 7 | 0 |
| llvm | attributes | def | 112 | 78 | 5 | 29 | 0 |
| llvm | properties | def, list | 87 | 87 | 0 | 0 | 0 |
| llvm | intrinsics | def | 16423 | 16319 | 38 | 4 | 62 |
| llvm | debug-info | def | 30 | 0 | 0 | 30 | 0 |
| python | forms | def | 88 | 79 | 5 | 4 | 0 |
| python | ir | consts | 100 | 95 | 0 | 5 | 0 |
| python | builtin-functions | calls | 46 | 31 | 0 | 0 | 15 |
| python | builtin-types | calls | 158 | 52 | 0 | 0 | 106 |
| asm-amd64 | instructions | edn | 2591 | 2591 | 0 | 0 | 0 |
| asm-amd64 | directives | case | 78 | 48 | 0 | 30 | 0 |
| asm-amd64 | items | list, def | 17 | 3 | 11 | 3 | 0 |
| asm-amd64 | x86i-families | calls | 71 | 71 | 0 | 0 | 0 |
| asm-arm64 | instructions | edn | 7484 | 7484 | 0 | 0 | 0 |
| asm-arm64 | a64i-operations | consts | 128 | 124 | 0 | 4 | 0 |
| asm-arm64 | directives | case | 83 | 53 | 0 | 30 | 0 |
| asm-arm64 | items | list, def | 17 | 3 | 11 | 3 | 0 |
| asm-riscv64 | instructions | edn | 3122 | 3011 | 111 | 0 | 0 |
| asm-riscv64 | pseudos | edn | 72 | 0 | 72 | 0 | 0 |
| asm-riscv64 | directives | case | 81 | 56 | 0 | 25 | 0 |
| asm-riscv64 | items | list, def | 17 | 3 | 11 | 3 | 0 |
| wasm | items | spec-table | 23 | 20 | 0 | 3 | 0 |
| wasm | structured | def | 4 | 4 | 0 | 0 | 0 |
| wasm | instructions | def | 567 | 562 | 4 | 1 | 0 |
| wasm | wai-code | consts | 7 | 6 | 0 | 1 | 0 |
| mlir | top | case | 4 | 0 | 0 | 4 | 0 |
| mlir | structure | list | 2 | 1 | 0 | 1 | 0 |
| mlir | types | case, list | 32 | 29 | 0 | 3 | 0 |
| mlir | attributes | case, list | 21 | 17 | 0 | 4 | 0 |
| mlir | locations | case | 4 | 0 | 0 | 4 | 0 |
| mlir | operations | edn | 3460 | 2323 | 441 | 587 | 109 |
| jvm | pool | case | 17 | 9 | 8 | 0 | 0 |
| jvm | items | list | 16 | 6 | 2 | 8 | 0 |
| jvm | attributes | case | 36 | 8 | 1 | 27 | 0 |
| jvm | frames | case | 7 | 0 | 7 | 0 | 0 |
| jvm | opcodes | def | 202 | 141 | 59 | 2 | 0 |
| js | forms | switch, list | 73 | 60 | 6 | 7 | 0 |
| js | typescript | switch | 77 | 0 | 77 | 0 | 0 |
| js | ir | fields | 125 | 124 | 0 | 1 | 0 |
| js | operators | consts | 22 | 22 | 0 | 0 | 0 |
| js | completions | consts | 8 | 6 | 0 | 2 | 0 |
| js | values | consts | 8 | 8 | 0 | 0 | 0 |
| js | object-protocol | list | 13 | 13 | 0 | 0 | 0 |
| js | jobs | consts | 4 | 4 | 0 | 0 | 0 |
| js | intrinsics | consts | 141 | 76 | 0 | 1 | 64 |
| all | 115 levels | | 40456 | 37246 | 1221 | 956 | 1033 |

Crops with an inventory: 18 of 18. Heads taken from an explicit list (the weakest kind), 276 of 40456, by level: java operators 18 of 81, go decls 5 of 10, go statements 2 of 28, go expressions 4 of 46, go types 1 of 13, c expressions 4 of 57, c types 4 of 53, cpp expressions 4 of 83, cpp statements 2 of 26, cpp declarations 4 of 41, cpp types 12 of 53, haskell expressions 1 of 41, rust items 1 of 20, rust mir-unwind 1 of 4, rust mir-operators 20 of 46, rust mir-callees 11 of 11, llvm instructions 5 of 76, llvm constants 25 of 57, llvm types 2 of 23, llvm items 1 of 17, llvm properties 54 of 87, asm-amd64 items 11 of 17, asm-arm64 items 11 of 17, asm-riscv64 items 11 of 17, mlir structure 2 of 2, mlir types 24 of 32, mlir attributes 6 of 21, jvm items 16 of 16, js forms 1 of 73, js object-protocol 13 of 13.

### The candidates and the crops whose heads lower to them

| candidate | crops | crops (heads) |
|---|---:|---|
| `bound/copy` | 2 | mlir (26), haskell (3) |
| `bound/foreign-call` | 2 | go (17), haskell (3) |
| `bound/handle` | 2 | haskell (3), wasm (2) |
| `bound/pin` | 1 | haskell (8) |
| `bound/view` | 1 | mlir (19) |
| `cf/br` | 13 | asm-amd64 (10), jvm (5), c (4), cpp (4), llvm (4), mlir (4), go (3), rust (2), asm-arm64 (2), haskell (1), python (1), asm-riscv64 (1), wasm (1) |
| `cf/cond-br` | 8 | asm-arm64 (51), asm-amd64 (29), asm-riscv64 (29), jvm (16), python (4), mlir (3), rust (1), llvm (1) |
| `cf/indirect-br` | 7 | asm-amd64 (13), asm-arm64 (6), asm-riscv64 (3), jvm (3), c (2), llvm (1), mlir (1) |
| `cf/switch` | 4 | mlir (3), jvm (2), rust (1), llvm (1) |
| `conc/atomic` | 12 | asm-arm64 (510), asm-riscv64 (270), wasm (63), asm-amd64 (44), llvm (32), mlir (30), haskell (29), ocaml (6), c (5), js (3), cpp (2), rust (1) |
| `conc/chan` | 2 | go (20), haskell (9) |
| `conc/fence` | 9 | asm-riscv64 (29), mlir (15), asm-arm64 (6), asm-amd64 (5), c (1), cpp (1), rust (1), llvm (1), wasm (1) |
| `conc/interrupt` | 1 | haskell (6) |
| `conc/job` | 1 | js (12) |
| `conc/kernel` | 1 | mlir (81) |
| `conc/lock` | 1 | mlir (4) |
| `conc/monitor` | 3 | clojure (5), java (2), jvm (2) |
| `conc/once` | 2 | cpp (4), haskell (1) |
| `conc/select` | 1 | go (4) |
| `conc/spawn` | 6 | mlir (23), clojure (6), go (3), cpp (2), haskell (2), ocaml (1) |
| `conc/thread-local` | 4 | ocaml (4), llvm (3), haskell (1), rust (1) |
| `conc/wait` | 7 | asm-amd64 (8), clojure (4), mlir (4), haskell (3), wasm (3), asm-riscv64 (2), js (1) |
| `conc/yield` | 2 | ocaml (2), haskell (1) |
| `core/call` | 16 | llvm (18), cpp (17), rust (14), clojure (11), go (10), asm-amd64 (9), mlir (9), c (6), java (5), jvm (5), asm-arm64 (2), haskell (1), python (1), asm-riscv64 (1), wasm (1), js (1) |
| `core/call-indirect` | 17 | clojure (24), js (21), asm-amd64 (12), go (8), python (7), c (6), ocaml (6), asm-arm64 (6), haskell (4), cpp (3), scheme (3), rust (3), wasm (2), java (1), llvm (1), asm-riscv64 (1), mlir (1) |
| `core/const` | 18 | asm-arm64 (39), asm-riscv64 (36), mlir (33), asm-amd64 (31), jvm (26), haskell (17), cpp (14), llvm (14), python (11), go (10), clojure (9), c (8), scheme (8), rust (8), wasm (8), js (7), java (5), ocaml (5) |
| `core/eval` | 6 | js (10), ocaml (6), clojure (5), python (3), scheme (1), haskell (1) |
| `core/fn-ref` | 11 | go (4), haskell (2), rust (2), clojure (1), c (1), cpp (1), scheme (1), python (1), wasm (1), mlir (1), jvm (1) |
| `core/freeze` | 2 | llvm (1), mlir (1) |
| `core/func` | 15 | mlir (9), c (7), cpp (6), haskell (5), python (5), js (5), ocaml (4), java (3), go (3), llvm (2), jvm (2), clojure (1), scheme (1), rust (1), wasm (1) |
| `core/hint` | 12 | llvm (103), asm-riscv64 (51), asm-amd64 (49), asm-arm64 (49), mlir (27), haskell (21), rust (6), c (4), go (3), cpp (3), js (2), ocaml (1) |
| `core/params` | 6 | python (9), ocaml (3), haskell (3), js (3), clojure (1), scheme (1) |
| `core/return` | 14 | asm-amd64 (17), asm-arm64 (12), mlir (9), c (6), jvm (6), rust (5), cpp (4), js (4), java (2), go (2), python (2), llvm (1), asm-riscv64 (1), wasm (1) |
| `core/select` | 12 | asm-amd64 (111), asm-riscv64 (36), asm-arm64 (16), c (5), go (4), mlir (3), cpp (2), scheme (1), rust (1), llvm (1), python (1), wasm (1) |
| `core/tail-call` | 7 | wasm (3), ocaml (2), rust (2), js (2), scheme (1), haskell (1), llvm (1) |
| `core/trap` | 11 | asm-amd64 (9), asm-arm64 (8), mlir (8), cpp (7), rust (7), llvm (5), asm-riscv64 (5), c (1), ocaml (1), wasm (1), js (1) |
| `core/tuple` | 10 | rust (16), llvm (12), go (6), python (6), cpp (5), scheme (5), haskell (5), mlir (5), wasm (4), c (2) |
| `core/undef` | 3 | mlir (4), llvm (2), haskell (1) |
| `core/varargs` | 10 | c (6), rust (4), llvm (4), mlir (4), cpp (3), js (3), clojure (2), go (2), python (2), scheme (1) |
| `dc/abort` | 4 | c (2), llvm (2), go (1), haskell (1) |
| `dc/capture` | 4 | ocaml (2), scheme (2), cpp (1), haskell (1) |
| `dc/finally` | 9 | cpp (31), js (12), python (7), clojure (6), java (5), go (3), scheme (1), rust (1), llvm (1) |
| `dc/perform` | 2 | ocaml (2), scheme (2) |
| `dc/prompt` | 7 | js (8), python (7), ocaml (4), haskell (4), llvm (3), c (2), scheme (1) |
| `dc/recover` | 1 | go (3) |
| `dc/resume` | 3 | js (4), ocaml (3), cpp (1) |
| `dc/suspend` | 5 | python (20), mlir (16), js (6), cpp (5), rust (5) |
| `dc/throw` | 11 | rust (12), cpp (9), js (7), python (6), java (5), go (5), haskell (5), ocaml (4), clojure (2), wasm (2), jvm (1) |
| `dc/try` | 12 | cpp (17), python (15), ocaml (4), haskell (4), java (3), clojure (2), llvm (2), wasm (2), js (2), rust (1), mlir (1), jvm (1) |
| `dc/unwind-check` | 4 | llvm (21), cpp (8), rust (4), mlir (3) |
| `disp/by-type` | 4 | clojure (21), go (8), java (4), jvm (1) |
| `disp/link` | 2 | jvm (4), clojure (2) |
| `disp/multi` | 1 | clojure (8) |
| `disp/table` | 6 | cpp (15), rust (7), clojure (6), ocaml (3), java (2), jvm (2) |
| `flat/alloc` | 2 | mlir (15), cpp (7) |
| `flat/copy` | 10 | asm-arm64 (128), asm-amd64 (25), mlir (13), cpp (10), llvm (9), c (6), rust (4), asm-riscv64 (4), wasm (4), haskell (3) |
| `flat/discriminant` | 1 | rust (8) |
| `flat/global` | 9 | mlir (11), cpp (10), c (8), llvm (4), haskell (3), rust (1), asm-amd64 (1), asm-arm64 (1), asm-riscv64 (1) |
| `flat/grow` | 1 | wasm (2) |
| `flat/int-ptr` | 8 | go (4), cpp (3), rust (3), llvm (2), c (1), ocaml (1), haskell (1), mlir (1) |
| `flat/load` | 10 | asm-arm64 (715), asm-riscv64 (306), asm-amd64 (229), haskell (60), wasm (31), mlir (28), cpp (22), c (19), llvm (15), rust (5) |
| `flat/memory` | 3 | llvm (1), wasm (1), mlir (1) |
| `flat/offset` | 11 | cpp (35), mlir (23), c (18), llvm (12), rust (11), go (6), asm-amd64 (5), asm-arm64 (4), haskell (3), ocaml (1), asm-riscv64 (1) |
| `flat/ptr-int` | 7 | llvm (6), cpp (4), mlir (4), rust (3), go (2), c (2), haskell (1) |
| `flat/stack-alloc` | 4 | cpp (15), c (9), llvm (9), mlir (6) |
| `flat/store` | 10 | asm-arm64 (447), asm-riscv64 (222), asm-amd64 (205), haskell (30), mlir (28), wasm (14), c (13), cpp (13), llvm (13), rust (2) |
| `lazy/force` | 4 | haskell (11), ocaml (4), clojure (3), scheme (1) |
| `lazy/thunk` | 5 | haskell (10), python (5), ocaml (4), clojure (3), scheme (1) |
| `mach/capability` | 1 | asm-riscv64 (21) |
| `mach/fetch` | 3 | c (2), asm-amd64 (1), asm-riscv64 (1) |
| `mach/flags` | 2 | asm-amd64 (597), asm-arm64 (431) |
| `mach/inline-asm` | 5 | llvm (4), c (2), cpp (1), rust (1), mlir (1) |
| `mach/intrinsic` | 2 | llvm (15905), mlir (885) |
| `mach/reg` | 2 | asm-amd64 (185), asm-arm64 (19) |
| `mach/special` | 5 | asm-amd64 (289), asm-riscv64 (65), asm-arm64 (56), llvm (17), c (2) |
| `mach/syscall` | 3 | asm-amd64 (8), asm-arm64 (4), asm-riscv64 (1) |
| `mach/undefined` | 1 | asm-amd64 (83) |
| `num/big` | 5 | scheme (17), clojure (7), js (4), python (2), haskell (1) |
| `num/bits` | 10 | asm-amd64 (128), asm-riscv64 (109), asm-arm64 (39), haskell (34), mlir (18), rust (11), llvm (11), wasm (10), cpp (2), ocaml (2) |
| `num/cmp` | 16 | asm-arm64 (442), asm-amd64 (439), asm-riscv64 (119), haskell (86), llvm (80), go (61), mlir (58), wasm (34), rust (27), ocaml (23), jvm (17), c (13), java (12), cpp (12), python (3), scheme (2) |
| `num/complex` | 6 | go (30), mlir (30), cpp (6), scheme (6), c (2), python (2) |
| `num/conv` | 17 | asm-amd64 (250), asm-arm64 (185), asm-riscv64 (113), llvm (80), mlir (51), haskell (49), go (47), wasm (38), java (16), jvm (15), clojure (14), rust (14), c (13), scheme (8), cpp (7), ocaml (4), js (4) |
| `num/crypto` | 3 | asm-arm64 (96), asm-amd64 (65), asm-riscv64 (56) |
| `num/float` | 17 | asm-arm64 (1118), asm-amd64 (293), llvm (154), asm-riscv64 (140), mlir (55), go (30), rust (29), scheme (23), java (22), c (17), cpp (13), haskell (12), jvm (10), wasm (8), ocaml (6), python (2), js (2) |
| `num/fp-env` | 5 | asm-arm64 (1339), asm-riscv64 (251), asm-amd64 (93), llvm (59), mlir (12) |
| `num/generic` | 4 | scheme (55), clojure (25), js (24), python (6) |
| `num/int` | 17 | asm-arm64 (2845), asm-riscv64 (1012), asm-amd64 (408), go (290), llvm (151), mlir (138), haskell (121), rust (54), java (41), scheme (31), wasm (30), ocaml (28), clojure (26), cpp (25), jvm (25), c (24), js (7) |
| `num/math` | 12 | asm-amd64 (282), mlir (125), asm-riscv64 (104), llvm (72), asm-arm64 (65), wasm (20), haskell (18), rust (5), go (4), cpp (2), jvm (2), js (1) |
| `num/ratio` | 1 | clojure (4) |
| `num/transcendental` | 7 | mlir (75), asm-amd64 (72), haskell (34), llvm (20), scheme (11), rust (3), js (1) |
| `num/vector` | 10 | asm-arm64 (5959), asm-riscv64 (1837), asm-amd64 (1251), wasm (255), llvm (164), mlir (128), rust (31), haskell (23), cpp (2), c (1) |
| `obj/array-copy` | 6 | haskell (19), go (9), wasm (8), scheme (6), ocaml (2), clojure (1) |
| `obj/array-get` | 8 | go (8), jvm (8), scheme (5), haskell (4), wasm (4), ocaml (3), java (2), clojure (1) |
| `obj/array-len` | 9 | haskell (8), scheme (4), ocaml (3), java (2), go (2), wasm (2), clojure (1), rust (1), jvm (1) |
| `obj/array-new` | 11 | scheme (10), js (8), haskell (7), wasm (7), python (6), ocaml (5), clojure (4), java (3), go (3), jvm (3), mlir (1) |
| `obj/array-set` | 9 | scheme (9), jvm (8), js (4), java (2), ocaml (2), haskell (2), wasm (2), clojure (1), go (1) |
| `obj/box` | 4 | ocaml (10), go (6), wasm (3), java (1) |
| `obj/bytes-get` | 4 | haskell (60), js (32), ocaml (14), scheme (8) |
| `obj/bytes-set` | 4 | js (32), haskell (30), ocaml (8), scheme (8) |
| `obj/cast` | 6 | go (7), wasm (4), cpp (3), java (2), clojure (1), jvm (1) |
| `obj/class` | 10 | go (17), clojure (10), ocaml (7), java (6), jvm (6), python (5), haskell (4), js (4), scheme (1), wasm (1) |
| `obj/closure` | 10 | python (18), js (13), clojure (12), go (7), haskell (7), java (6), ocaml (6), rust (4), llvm (2), scheme (1) |
| `obj/compare` | 1 | ocaml (5) |
| `obj/eq` | 8 | java (6), scheme (4), jvm (4), clojure (2), ocaml (2), haskell (2), python (2), wasm (1) |
| `obj/equal` | 5 | js (8), go (6), clojure (3), java (2), ocaml (2) |
| `obj/finalize` | 2 | haskell (4), js (3) |
| `obj/get` | 8 | ocaml (19), clojure (6), java (6), scheme (6), wasm (3), go (2), jvm (2), js (2) |
| `obj/hash` | 1 | ocaml (2) |
| `obj/identity-hash` | 3 | haskell (3), ocaml (2), python (1) |
| `obj/is` | 10 | scheme (39), python (20), go (11), js (11), wasm (10), java (6), ocaml (5), rust (3), clojure (2), jvm (1) |
| `obj/map` | 2 | go (27), js (8) |
| `obj/new` | 9 | python (30), ocaml (26), js (19), haskell (7), clojure (6), wasm (6), java (4), scheme (3), jvm (1) |
| `obj/persistent` | 1 | clojure (37) |
| `obj/property` | 1 | js (27) |
| `obj/proto` | 1 | js (20) |
| `obj/send` | 5 | python (89), js (29), ocaml (3), clojure (2), java (1) |
| `obj/set` | 7 | ocaml (12), js (5), java (4), scheme (4), clojure (2), wasm (1), jvm (1) |
| `obj/slice` | 1 | go (35) |
| `obj/tag` | 9 | haskell (6), cpp (3), ocaml (3), js (3), clojure (2), java (2), wasm (2), scheme (1), python (1) |
| `obj/tensor` | 1 | mlir (304) |
| `obj/weak` | 2 | js (6), haskell (4) |
| `place/cas` | 6 | asm-arm64 (34), asm-amd64 (25), asm-riscv64 (24), ocaml (3), haskell (3), clojure (1) |
| `place/cell` | 10 | go (17), mlir (11), js (6), clojure (5), python (5), haskell (4), scheme (2), ocaml (1), wasm (1), jvm (1) |
| `place/dynamic` | 2 | clojure (13), java (1) |
| `place/get` | 11 | go (27), rust (25), python (14), js (12), haskell (3), mlir (3), clojure (2), ocaml (2), scheme (1), wasm (1), jvm (1) |
| `place/lookup` | 1 | js (14) |
| `place/ref` | 4 | go (25), rust (5), cpp (2), js (1) |
| `place/set` | 12 | python (31), go (21), rust (15), js (13), mlir (5), clojure (4), java (4), wasm (3), ocaml (2), haskell (2), scheme (1), jvm (1) |
| `place/swap` | 4 | asm-arm64 (28), clojure (7), haskell (3), ocaml (1) |
| `place/tx` | 3 | haskell (8), clojure (7), asm-amd64 (4) |
| `scf/block` | 8 | mlir (3), java (2), go (2), wasm (2), js (2), ocaml (1), haskell (1), rust (1) |
| `scf/break` | 10 | wasm (11), go (3), cpp (3), js (3), java (2), rust (2), mlir (2), c (1), ocaml (1), python (1) |
| `scf/continue` | 9 | java (3), cpp (3), js (3), clojure (2), go (2), wasm (2), c (1), rust (1), python (1) |
| `scf/if` | 13 | c (13), js (11), java (10), go (10), cpp (8), python (7), mlir (7), ocaml (6), rust (5), clojure (4), wasm (3), scheme (1), haskell (1) |
| `scf/iterate` | 1 | python (14) |
| `scf/loop` | 11 | go (14), mlir (9), js (8), cpp (7), python (7), java (4), c (4), ocaml (4), rust (3), wasm (2), clojure (1) |
| `scf/nest` | 1 | mlir (97) |
| `scf/parallel` | 1 | mlir (15) |
| `scf/scope` | 12 | clojure (12), ocaml (12), cpp (7), js (5), java (4), c (4), haskell (4), python (4), go (2), scheme (2), rust (1), mlir (1) |
| `scf/seq` | 9 | go (8), c (7), cpp (4), clojure (2), java (2), ocaml (2), scheme (2), python (2), js (1) |
| `scf/switch` | 12 | go (10), haskell (7), cpp (6), c (4), ocaml (4), clojure (3), rust (3), mlir (3), java (2), python (2), js (2), wasm (1) |
| `str/compare` | 4 | go (14), js (6), ocaml (2), haskell (1) |
| `str/concat` | 5 | python (5), js (5), go (4), clojure (2), java (2) |
| `str/const` | 13 | python (6), go (4), cpp (3), asm-amd64 (3), asm-arm64 (3), asm-riscv64 (3), js (3), ocaml (2), haskell (2), clojure (1), c (1), rust (1), jvm (1) |
| `str/index` | 3 | go (9), ocaml (2), scheme (1) |
| `str/length` | 3 | go (3), ocaml (2), scheme (1) |
| `str/slice` | 2 | go (7), clojure (1) |
| `str/transcode` | 3 | scheme (8), go (7), python (3) |
| `sys/call` | 3 | scheme (5), mlir (3), python (1) |
| `type/any` | 3 | js (8), go (1), haskell (1) |
| `type/array` | 7 | rust (2), go (1), c (1), cpp (1), llvm (1), wasm (1), mlir (1) |
| `type/decimal` | 1 | c (4) |
| `type/float` | 4 | mlir (18), c (14), cpp (13), llvm (7) |
| `type/fn` | 8 | go (1), c (1), cpp (1), rust (1), llvm (1), wasm (1), mlir (1), jvm (1) |
| `type/int` | 4 | c (18), cpp (17), mlir (4), llvm (1) |
| `type/opaque` | 5 | llvm (4), c (1), cpp (1), rust (1), mlir (1) |
| `type/ptr` | 4 | cpp (4), rust (4), llvm (2), c (1) |
| `type/ref` | 3 | go (4), wasm (1), js (1) |
| `type/struct` | 7 | cpp (6), go (5), llvm (5), c (4), rust (4), wasm (3), mlir (2) |
| `type/vector` | 2 | llvm (3), mlir (1) |
| `unit/export` | 6 | ocaml (4), js (4), cpp (1), haskell (1), wasm (1), jvm (1) |
| `unit/import` | 12 | clojure (10), python (8), js (7), mlir (4), ocaml (3), cpp (2), c (1), haskell (1), rust (1), llvm (1), wasm (1), jvm (1) |
| `unit/init` | 11 | ocaml (15), python (7), clojure (5), java (4), c (4), js (4), mlir (2), jvm (2), go (1), cpp (1), wasm (1) |
| `unit/macro` | 3 | haskell (7), clojure (2), rust (1) |
| `unit/module` | 11 | clojure (5), jvm (3), go (2), mlir (2), js (2), cpp (1), ocaml (1), haskell (1), rust (1), llvm (1), python (1) |
| `unit/reloc` | 3 | asm-arm64 (2), asm-amd64 (1), asm-riscv64 (1) |
| `unit/section` | 4 | asm-riscv64 (11), asm-amd64 (8), asm-arm64 (8), llvm (1) |
| `unit/symbol` | 7 | llvm (25), asm-arm64 (13), asm-riscv64 (13), asm-amd64 (12), cpp (3), mlir (3), c (2) |
| `unit/var` | 7 | clojure (15), python (10), go (5), js (5), scheme (3), java (2), jvm (2) |

Candidates no head lowers to: `bound/lift`, `bound/lower`, `type/handle`.

### The axes: which crops' heads touch each value

| axis | value | crops | crops (heads) |
|---|---|---:|---|
| evaluation | strict | 2 | python (3), ocaml (2) |
| evaluation | explicit-laziness | 4 | python (48), ocaml (7), clojure (6), scheme (2) |
| evaluation | call-by-need | 2 | haskell (21), ocaml (1) |
| evaluation | order-specified | 10 | go (37), c (11), cpp (9), python (7), java (6), clojure (2), ocaml (2), scheme (2), rust (1), js (1) |
| evaluation | order-unspecified | 2 | ocaml (2), scheme (2) |
| evaluation | unsequenced | 2 | c (17), cpp (15) |
| control | structured | 14 | mlir (134), go (45), js (34), cpp (32), ocaml (28), java (27), c (27), python (27), clojure (21), wasm (18), rust (15), haskell (13), llvm (7), scheme (3) |
| control | unstructured | 13 | asm-arm64 (66), asm-amd64 (42), asm-riscv64 (33), jvm (23), mlir (11), c (10), cpp (8), llvm (6), python (5), rust (4), go (3), haskell (1), wasm (1) |
| control | exceptions | 14 | python (87), jvm (36), js (27), cpp (26), haskell (15), rust (13), ocaml (9), java (8), go (8), scheme (8), clojure (6), wasm (4), llvm (2), mlir (1) |
| control | flat-unwinding | 4 | cpp (31), llvm (24), rust (9), mlir (4) |
| control | nonlocal-jump | 4 | llvm (3), c (2), go (1), haskell (1) |
| control | multi-shot | 2 | haskell (4), scheme (3) |
| control | one-shot | 6 | ocaml (9), scheme (3), llvm (3), c (2), haskell (1), js (1) |
| control | generators | 6 | llvm (41), python (22), mlir (16), js (14), cpp (7), rust (7) |
| control | green-threads | 3 | haskell (6), mlir (3), ocaml (2) |
| control | threads | 8 | llvm (4417), mlir (104), clojure (8), go (7), cpp (2), haskell (2), jvm (2), ocaml (1) |
| control | tail-calls | 8 | llvm (6), wasm (3), clojure (2), ocaml (2), rust (2), js (2), scheme (1), haskell (1) |
| control | defer | 9 | cpp (31), js (12), python (7), clojure (6), java (5), rust (4), go (3), scheme (1), llvm (1) |
| control | trap | 11 | asm-amd64 (28), wasm (17), asm-arm64 (8), mlir (8), cpp (7), rust (7), llvm (5), asm-riscv64 (5), c (1), ocaml (1), js (1) |
| memory | managed | 14 | go (130), js (76), clojure (64), ocaml (56), python (54), llvm (48), haskell (43), jvm (29), wasm (27), scheme (21), java (16), rust (9), cpp (2), mlir (1) |
| memory | flat | 13 | asm-arm64 (1773), asm-riscv64 (812), asm-amd64 (311), haskell (121), mlir (113), llvm (89), cpp (70), rust (47), go (35), c (35), wasm (30), ocaml (6), js (1) |
| memory | ownership | 1 | rust (15) |
| memory | pointer-into-managed | 3 | haskell (11), go (2), wasm (2) |
| memory | manual-in-managed | 2 | go (12), ocaml (10) |
| memory | layout | 10 | asm-riscv64 (25), asm-arm64 (24), cpp (22), rust (21), asm-amd64 (21), mlir (13), c (11), go (9), llvm (8), wasm (3) |
| memory | stack | 8 | asm-amd64 (30), cpp (15), asm-arm64 (10), c (9), llvm (9), mlir (6), asm-riscv64 (3), rust (2) |
| memory | finalization | 2 | haskell (10), js (9) |
| typing | dynamic | 12 | scheme (73), js (45), clojure (30), python (27), go (12), wasm (12), java (8), haskell (7), ocaml (6), cpp (3), rust (3), jvm (1) |
| typing | nominal-erased | 6 | jvm (11), java (8), go (7), wasm (5), cpp (3), clojure (1) |
| typing | structural | 2 | go (39), wasm (3) |
| typing | layout-bearing | 2 | llvm (15940), mlir (900) |
| typing | hindley-milner | 1 | ocaml (40) |
| typing | type-classes | 1 | haskell (34) |
| typing | templates | 1 | cpp (24) |
| typing | traits | 1 | rust (7) |
| typing | untyped | 8 | asm-amd64 (474), asm-arm64 (75), asm-riscv64 (65), llvm (21), c (6), cpp (1), rust (1), mlir (1) |
| typing | erased-gradual | 1 | js (54) |
| dispatch | direct | 16 | go (30), llvm (19), cpp (17), rust (15), clojure (12), asm-amd64 (9), mlir (9), java (6), c (6), jvm (6), haskell (4), asm-arm64 (2), python (1), asm-riscv64 (1), wasm (1), js (1) |
| dispatch | indirect | 18 | clojure (25), js (21), asm-amd64 (17), asm-arm64 (12), go (8), python (7), c (6), ocaml (6), rust (6), haskell (4), cpp (3), scheme (3), asm-riscv64 (3), llvm (2), wasm (2), mlir (2), java (1), jvm (1) |
| dispatch | virtual | 6 | cpp (21), clojure (7), rust (7), java (4), jvm (4), ocaml (3) |
| dispatch | interface | 4 | go (31), clojure (30), java (7), jvm (4) |
| dispatch | protocol | 1 | clojure (17) |
| dispatch | trait-object | 1 | rust (6) |
| dispatch | dictionary | 1 | haskell (24) |
| dispatch | by-name | 6 | python (97), js (81), clojure (6), jvm (4), ocaml (3), java (1) |
| dispatch | method-table | 1 | ocaml (10) |
| linking | late-bound | 7 | clojure (33), jvm (20), python (12), go (5), js (5), scheme (4), java (2) |
| linking | closed-world | 2 | go (5), java (4) |
| linking | symbols | 9 | asm-riscv64 (31), llvm (29), asm-arm64 (29), asm-amd64 (27), cpp (5), mlir (5), rust (4), c (3), haskell (3) |
| linking | phases | 3 | haskell (7), clojure (4), rust (1) |
| linking | functors | 1 | ocaml (26) |
| linking | lazy-modules | 1 | haskell (4) |
| linking | executed-imports | 11 | ocaml (15), js (13), python (9), clojure (5), java (4), c (4), mlir (2), jvm (2), go (1), cpp (1), wasm (1) |
| linking | instantiation | 2 | mlir (4), wasm (2) |
| linking | run-time-code | 6 | js (10), clojure (8), ocaml (6), python (5), scheme (1), haskell (1) |
| numerics | wrap | 17 | asm-arm64 (2958), asm-riscv64 (1068), asm-amd64 (522), go (334), llvm (173), mlir (142), haskell (121), rust (54), java (49), jvm (44), clojure (31), scheme (31), wasm (30), ocaml (28), cpp (25), c (24), js (7) |
| numerics | assume-no-overflow | 5 | llvm (36), c (14), cpp (13), mlir (13), rust (8) |
| numerics | checked | 4 | scheme (28), clojure (16), java (15), rust (13) |
| numerics | overflow-flag | 8 | asm-amd64 (597), asm-arm64 (431), mlir (10), haskell (9), llvm (6), rust (4), scheme (3), cpp (2) |
| numerics | arbitrary-precision | 5 | scheme (46), js (18), python (15), clojure (7), haskell (1) |
| numerics | rational | 2 | scheme (29), clojure (4) |
| numerics | ieee | 18 | asm-arm64 (1385), asm-amd64 (545), asm-riscv64 (369), mlir (273), llvm (248), go (90), haskell (64), scheme (53), rust (36), jvm (36), c (35), java (31), wasm (28), cpp (26), ocaml (19), js (16), clojure (3), python (2) |
| numerics | ieee-strict | 5 | asm-arm64 (1339), asm-riscv64 (251), asm-amd64 (207), llvm (59), mlir (12) |
| numerics | complex | 6 | scheme (35), go (30), mlir (30), cpp (6), c (3), python (2) |
| numerics | vector | 10 | asm-arm64 (5959), llvm (4915), asm-riscv64 (1899), asm-amd64 (1361), mlir (1014), wasm (256), rust (31), haskell (23), cpp (2), c (1) |
| numerics | saturating | 2 | llvm (23), wasm (8) |
| numerics | scalable-vector | 3 | asm-arm64 (3280), asm-riscv64 (759), llvm (53) |
| strings | utf-16 | 5 | js (14), scheme (6), clojure (4), java (2), jvm (1) |
| strings | utf-8 | 3 | go (22), scheme (6), rust (1) |
| strings | code-points | 2 | scheme (13), python (11) |
| strings | bytes | 10 | ocaml (30), asm-riscv64 (23), asm-arm64 (22), asm-amd64 (20), python (6), cpp (3), haskell (3), scheme (2), c (1), llvm (1) |
| strings | char-list | 1 | haskell (1) |
| concurrency | go-mm | 1 | go (28) |
| concurrency | jmm | 3 | clojure (13), java (2), jvm (2) |
| concurrency | c11 | 11 | wasm (67), mlir (53), llvm (36), haskell (34), c (6), cpp (6), ocaml (5), js (3), rust (2), asm-riscv64 (2), clojure (1) |
| concurrency | stm | 3 | haskell (21), clojure (8), asm-amd64 (4) |
| concurrency | single-thread | 1 | js (5) |
| concurrency | event-loop | 1 | js (7) |
| concurrency | ocaml5 | 1 | ocaml (14) |
| concurrency | x86-tso | 1 | asm-amd64 (57) |
| concurrency | arm64-mca | 1 | asm-arm64 (516) |
| concurrency | rvwmo | 1 | asm-riscv64 (299) |
| undefined | gcc-O0 | 6 | llvm (119), c (14), cpp (13), rust (5), mlir (5), haskell (1) |
| undefined | defined-or-trap | 4 | go (216), wasm (20), rust (7), java (4) |
| undefined | modelled-bits | 1 | asm-amd64 (173) |
| undefined | defined-result | 2 | asm-riscv64 (8), asm-arm64 (4) |
| state | value | 18 | asm-amd64 (473), mlir (346), haskell (173), asm-riscv64 (133), rust (112), go (97), asm-arm64 (91), llvm (73), clojure (70), jvm (70), ocaml (62), python (46), scheme (33), cpp (26), js (26), java (22), wasm (17), c (16) |
| state | place-read | 18 | asm-arm64 (715), asm-riscv64 (314), asm-amd64 (229), haskell (127), js (49), ocaml (40), wasm (39), mlir (37), go (34), rust (32), python (28), cpp (22), scheme (21), c (19), llvm (15), clojure (12), jvm (11), java (9) |
| state | place-write | 18 | asm-arm64 (448), asm-riscv64 (222), asm-amd64 (205), haskell (68), js (64), go (43), python (43), mlir (41), scheme (35), clojure (33), wasm (28), ocaml (25), rust (21), c (13), cpp (13), llvm (13), jvm (11), java (10) |
| state | place-rmw | 13 | asm-arm64 (523), asm-riscv64 (268), asm-amd64 (50), haskell (35), llvm (31), mlir (30), clojure (11), cpp (8), ocaml (6), c (5), rust (2), js (2), python (1) |
| state | io | 10 | scheme (104), asm-amd64 (20), llvm (16), python (5), clojure (4), asm-arm64 (4), go (3), haskell (3), mlir (3), asm-riscv64 (1) |
| state | token | 1 | haskell (34) |

Values no head touches: concurrency global-lock, undefined no-ub.
