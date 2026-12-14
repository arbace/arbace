# MLIR's corpus: as built (ML1, queue 631, burst 1, track C)

What `bin/repr-mlir corpus` does and why, as it stands at the commit that adds it. The plan is `doc/mlir/MLIR-SURVEY.md` (§10, §4.3,
§14's ML1); the forms' spec is `doc/mlir/SPEC.md` (not this file's). Sources are the pinned `llvm-project-23.1.5.src.tar.xz`
(`test/mlir/corpora.edn`, `:pins :llvmorg-23.1.5`, the same tarball and digests as `test/cpp/corpora.edn`'s entry of that name; `bin/repr-mlir
corpus check` compares the two). Nothing of `mlir/test` is in the tree: it is read in place from the extraction.

## The pieces

| piece | where |
|---|---|
| the pin and the corpora | `test/mlir/corpora.edn` |
| the verbs | `bin/repr-mlir corpus src\|check\|passes\|list\|classify`, the shell half in `bin/lib/repr-mlir/corpus.bash` |
| the splitter | `arbace.mlir.corpus.split` (`arbace/mlir/corpus/split.ae`) |
| the RUN-line reader | `arbace.mlir.corpus.runs` (`arbace/mlir/corpus/runs.ae`) |
| the classifier, the corpora, the records, the controls | `arbace.mlir.corpus` (`arbace/mlir/corpus.ae`), its `-main` the Arbace half of the verbs |
| the pass table | `test/mlir/corpus-passes.edn` (made by `corpus passes --record`) |
| the records | `test/mlir/corpus-tier.tsv` (a row a section of the core tier), `corpus-conversion.tsv` (a row a section of the core conversions' inputs, queue 633 D5), `corpus-files.tsv` (a row a file of every corpus), `corpus-counts.edn` |
| the splitter's own-verdict cases | `test/mlir/split-cases.edn` |
| the negative controls | `test/mlir/controls-corpus.edn` |
| Makefile | `mlir-corpus-src`, `-verify-src`, `-check`, `-passes`, `-passes-record`, `-list`, `-classify`, `-record` |

`corpus check`: the tarball's SHA-256 and SHA-512 against the pin (0.7 s), nothing extracted. `corpus src`: the parts `:extract` names (28
paths: `mlir/` whole, the FileCheck, lit, TableGen and Regex sources of `llvm/`) extracted into `${REPR_MLIR_SRC:-MAIN/.tmp/mlir/src}` after the
digest check; idempotent: it is current when every `:extract` path is there and, if a stamp (`.corpus-src.stamp`, the pin's digest and the path list)
is there, it names this pin and list (the coordinator's extraction has no stamp: it is judged by its paths, and nothing is written into it).
`corpus src --verify` lists the tarball's members under the `:extract` paths and compares every file's size with the extraction's: the main
checkout's extraction matches (8,545 files), and a fresh extraction into another directory (3.4 s) gives the same records.

## The corpora (`test/mlir/corpora.edn`)

| corpus | what | files | sections | survey |
|---|---|---:|---:|---|
| `core-tier` | `mlir/test/{Dialect/{Builtin,Func,Arith,Math,SCF,ControlFlow,MemRef,Tensor,Vector,Affine,Linalg,LLVMIR,LLVM,Index,Complex,UB,Bufferization},IR,Bytecode,Target/LLVMIR}`, every `.mlir` file below them | **1,136** | **9,343** | 1,136 files, 9,337 sections |
| `core-bytecode` | the `.mlirbc` files below the same directories (24 in `Bytecode/invalid`, 9 in `Bytecode/versioning`, 1 in `Dialect/Builtin/Bytecode`) | 34 | | 34 |
| `llvmir-import` | the `.ll` files of `Target/LLVMIR/Import` (`; RUN:`, markers `; // -----`) | 67 | 375 | 67 import `.ll` |
| `core-conversion` | `Conversion/{AffineToStandard,ArithToLLVM,BufferizationToMemRef,ComplexToLLVM,ComplexToLibm,ComplexToStandard,ControlFlowToLLVM,ControlFlowToSCF,FuncToLLVM,IndexToLLVM,LLVMCommon,MathToFuncs,MathToLLVM,MathToLibm,MemRefToLLVM,ReconcileUnrealizedCasts,SCFToControlFlow,TensorToLinalg,UBToLLVM,VectorToLLVM,VectorToSCF}` (the survey's "to count at ML1") | 70 | 785 | "part of Conversion's 395" |
| `integration-cpu` | `Integration/Dialect`'s core-tier CPU programs with no target-specific requirement (rule `:portable-cpu`) | 118 | 118 | 117 |
| `mlir-runner` | `mlir/test/mlir-runner`'s `.mlir` files | 23 | 23 | 23 |
| `mlir-test-all` | all `.mlir` files of `mlir/test`: tier 2, listed, not owed | 2,937 | 21,103 | 2,937 files, about 21,100 sections |

All the directory names of the survey's list exist at the pin (checked, each one). The tier's files: 1,136 `.mlir`, and 103 others in the same directories
(67 `.ll`, 34 `.mlirbc`, 2 `lit.local.cfg`).

**The rule `:portable-cpu`** (survey §7.5: "no target-specific requirement"): a `.mlir` file of the listed `Integration/Dialect` directories, outside the
`ArmSVE`, `ArmSME`, `ArmNeon` and `X86` directories, whose RUN, DEFINE and REQUIRES text (the DEFINE substitutions expanded) names none of `-march`,
`-mattr`, `-mcpu`, `mlir_arm`, `arm-emulator`, avx, amx, sve, sme, neon, x86, gpu, cuda, rocm, vulkan, sycl, and which runs a program with `mlir-runner` (a test
that needs `lli` only, `LLVMIR/CPU/test-vp-intrinsic.mlir`, is out). The result is **118, not 117**: every directory equals the survey's (Linalg 23, Arith 18,
MemRef 11, Tensor 4, Math 3, LLVMIR 3, Standard 2, Tosa 1, ControlFlow 1, Complex 1) but `Vector/CPU`, 51 where the survey says 50. The survey's classifier is gone; which file it left
out is not known (`gather.mlir`, whose RUN lines name `mlir-runner` only through DEFINE, is the likeliest, but the four Linalg files that do the same are in the survey's 23).

## The section splitter

`arbace.mlir.corpus.split/split-sections TEXT MARKER`, a port of `mlir/lib/Support/ToolUtilities.cpp`'s `splitAndProcessBuffer`
(`mlir-opt`, `mlir-translate` and `mlir-reduce` call it; default marker `// -----`, `kDefaultSplitMarker`). The file is read as ISO-8859-1, so every offset is
a byte offset. Exactly:

1. The text is split (`StringRef::split`, empty pieces kept) at every non-overlapping occurrence of the marker less its last two chars, `// ---`,
   **wherever it is in a line**, not at line starts only; `// ------` and longer runs of dashes split too.
2. A piece after an occurrence closes the section before it when it starts with `--`, is longer than two chars and its third char is not `0` (the source
   tests `'0'`, meant as `'-'`, so a piece `--0...` is a near miss and `---...` is not). The section then goes on from the piece's third char.
   Otherwise the occurrence is a **near miss** (mlir-opt warns `near miss with file split marker`) and the section goes on across it, marker included.
3. The quirk: an empty first piece (a file that starts with the marker) leaves `prev` empty, and then the next piece is taken whole, its `--` kept
   (`if (prev.empty())` is tested at every piece). No file of the tier starts with the marker.
4. A final empty section is dropped; an empty split buffer has no section.

A section is `{:index :start :end :line}`: its text is `[start, end)` of the file, starting right after the marker's 8th char (the rest of the marker line is
the section's first line, usually empty) and ending at the next marker's `//`. **Nothing is renumbered.** In the pinned sources `MlirOptMain.cpp`'s `processBuffer`
gives each chunk's `SourceMgr` two buffers, the original and the chunk (a window on the same memory), and `Lexer.cpp` parses the last buffer as the main one
when the first contains it; `SourceMgr::FindBufferContainingLoc` (`llvm/lib/Support/SourceMgr.cpp`, extracted into the worktree's `.tmp/extra/` for this)
returns the first buffer that holds a location, the original; so `FileLineColLoc`s carry **the original file's name and line numbers**
(`lower_bound` over the `\n`s). `SourceMgrDiagnosticVerifierHandler` is built on the original buffer once and finds `expected-*` directives in the
whole file (`@+N`, `@-N`, `@above` and `@below` counting lines of the file; a `@below` dangling at the file's end takes the file's last line, across sections).
So a section is judged with its first line at line `:line` of the file, and `expected-*` lines keep their file line numbers. `:line` is the 1-based line of
the section's first char.

**Which RUN lines split a file** (`runs/run-lines` and `corpus/run-info`): a RUN line whose stage reads the test file (an `mlir-opt`, `mlir-translate`, ...
with `%s` among its file arguments) and carries `-split-input-file` (with `=MARKER`, the marker; none in the tier) splits it. `mlir-opt %s | mlir-opt -split-input-file`
splits the output of the first, not the file. A file is split when some RUN line splits it, with the first such line's marker. **Mixed files** (a split
RUN line and others that do not): the sections are the split ones, each judged by the RUN lines that split; the others judge the file as one buffer,
and their strongest kind is the file's `:whole-kind`. Three files of the tier are mixed: `Bytecode/bytecode_callback.mlir` (two whole-file lines, one split), `Dialect/Bufferization/Transforms/one-shot-bufferize-empty-tensor-elimination.mlir`
(one split, one whole), `Dialect/SCF/loop-unroll.mlir` (seven whole, one split). Their section counts are the split lines'; the whole-file lines are not sections.
Three files use `split-file` (`Target/LLVMIR/openmp-{iterator,target-generic-spmd,target-spmd}.mlir`, `//--- name` parts of another tool, not `-split-input-file`): flagged
`split-file`, not split into sections here.

**The count: 9,343, not the survey's 9,337.** The survey's number is the lines that start with the marker (`^// -----`) plus one a split file; `mlir-opt`'s rule
(above) also splits at marker text inside a line. Six more sections in five files of the tier: `Dialect/Arith/canonicalize.mlir` (two `// // -----` lines),
`Dialect/Linalg/invalid.mlir` (one `// // -----`), `Dialect/Linalg/vectorization/extract-with-patterns.mlir` and `extract.mlir` (one ` // -----` each, indented),
`IR/invalid-builtin-attributes.mlir` (a `"J// -----` inside a line). All other files agree. Both counts are in the records (`:sections` and `:survey-sections`);
the survey's rule is a negative control. In the `.ll` files of `Target/LLVMIR/Import` the markers are `; // -----`, so the survey's rule gives 108 and mlir's 375.
Over all of `mlir/test`: 21,103 (the survey's rule 21,097; the survey said "about 21,100").
**Near misses** in the tier: 17, in three files (`Dialect/Linalg/convert-elementwise-to-linalg.mlir` 1, `Dialect/Linalg/elementwise/named-to-elementwise.mlir` 3,
`Target/LLVMIR/omptarget-device.mlir` 13).

**The splitter's own verdict** (`test/mlir/split-cases.edn`): `mlir/test/mlir-opt/split-markers.mlir` tests the splitter by FileCheck: its `CHECK-CUSTOM` lines expect
three modules under the marker `// CHECK-DEFAULT: ----`, and its `CHECK-DEFAULT` lines two near-miss warnings under the default marker, each followed by a line
showing `----`. The cases state that the custom marker gives 3 sections and no near miss, and that the default marker gives 2 sections and near misses at lines 8
(the RUN line's `-output-split-marker="// ---- next split ----"`), 24, 33 and 37 (the last the "No error flagged at the end for a near miss"): the two the CHECK lines
expect are the first two with `----` after them. A control runs the first case with the default marker and it differs.

## The RUN-line reader

`arbace.mlir.corpus.runs` is on lit's reader (queue 633, track J; before it the corpus had a reader of its own, `arbace.mlir.lit` being written at the same time).
It is a thin layer over `arbace.mlir.lit.script` and `arbace.mlir.lit.shell` (doc/mlir/LIT.md): the keywords and their continuations are `parse-script`'s
(`TestRunner._parseKeywords`: one regex over the whole file, `END.`, a `RUN:` ending in a backslash continued by the next `RUN:`, DEFINE: and REDEFINE:), the
`%{name}` substitutions are `apply-substitutions`', a RUN line is split by lit's shell lexer and parser (`shell/parse`: quotes, backslashes, `| || && & ;`, the redirections,
globs), and `env`, `not` and `!` before a tool are taken off by `shell/strip-prefix`, the function the runner itself uses. Three things a classifier asks that a run does not,
as options of lit's functions: a trailing backslash on the last line of a script is read as it stands (`:unterminated-ok?`; lit calls the test UNRESOLVED), every
`%if COND %{ A %} %else %{ B %}` takes A (`:first-branch`: the kind a line has when its feature holds), and no suite substitution is applied, so `%s` stays. `REQUIRES:` is not
evaluated, nothing is run.

Where the old reader and lit disagreed (measured over the 3,038 files of all corpora by a harness comparing the two layer by layer: directives, RUN lines after substitution,
commands, the tool and `not` count of each): (1) the RUN text kept a leading space (lit trims it); (2) `UNSUPPORTED:` lines are split at commas, as lit does (2 files,
`mlir-runner/global-constructors.mlir` and `Integration/Dialect/SparseTensor/CPU/sparse_tanh.mlir`: `target=aarch64{{.*}}, target=arm64{{.*}}` is two terms); (3)
`Integration/Dialect/XeGPU/WG/simple_mxfp_gemm.mlir`, whose first RUN line ends in a backslash with only `RUN-DISABLED:` lines after it: lit says UNRESOLVED, the old tokenizer
dropped the trailing backslash and lit's lexer keeps it as a last word of the command (its tool and options are the same, so the file's kind stays `pass`). No record changed: `corpus-tier.tsv`, `corpus-files.tsv`,
`corpus-counts.edn` equal, the split cases and the controls as before, and `test/mlir/run-cases.edn`'s seven cases (continuation, define, not with a split, env and `!`,
`%if`, `END.`, the unterminated line) are judged too, with two controls against each other's expectation. `test/mlir/testlib-sections.tsv` is also reproduced byte for byte.
The pinned `TestRunner.py`'s keyword parsing is byte for byte the VM's lit 23.1.7dev's (compared by hand).

**Standard input** (queue 633 M7, after J): a stage of an mlir tool given no input file (or `-`) reads its standard input (`MlirOptMain`'s `inputFilename`
defaults to `-`), and lit substitutes `%s` in a redirection's target as in a word, so a stage with `<%s` reads the test file: its files are `%s`, and its
`-split-input-file` splits the file (`stage-info`). Three files of the suite have one: `Dialect/Shape/remove-shape-constraints.mlir` (two RUN lines,
`-split-input-file`), `Dialect/Shape/bufferize.mlir` (`-split-input-file`) and `Conversion/ShapeToStandard/convert-shape-constraints.mlir` (no split). Before,
the first two were one section each; now 4 and 2, as mlir-opt splits them. No core-tier list changed (`corpus-tier.tsv`, `corpus-conversion.tsv` equal); the
whole suite's records did (`corpus-files.tsv`'s two rows, `corpus-counts.edn`'s mlir-test-all: 21,103 sections to 21,107, 1,355 split files to 1,357).
Two run cases state it (`stdin-file`: `<%s` with `-split-input-file` splits; `stdin-other-file`: `< %t.in` does not), with a control judging the first
against the second's expectation.

## The classifier

**A pass** is anything registered as one in the pinned sources: `corpus passes` scans `mlir/include/**/*.td` (`Pass<"name"`, `InterfacePass<`, `OpPass<`), and `mlir/lib/**`,
`mlir/include/**`, `mlir/test/lib/**` (`getArgument() ... return "name"`, `#define PASS_NAME "name"`, `PassRegistration<...>("name"`, `PassPipelineRegistration<...>("name"`,
`registerPassPipeline("name"`): **525 names** (`test/mlir/corpus-passes.edn`, each with its source file). **A non-pass option** is one declared by a `cl::opt`, `cl::list`, `cl::alias` or
`PassNameCLParser` in the same sources (102 names: `MlirOptMain.cpp`'s `split-input-file`, `verify-diagnostics`, `allow-unregistered-dialect`, `emit-bytecode`, `verify-roundtrip` ...,
`mlir-print-*`, `mlir-pass-statistics`, `o`), plus six the sources do not declare, with where each comes from (`non-pass-extra`: llvm's `-help`, `-help-hidden`, `-debug-only`,
the LoopInterchange pass's `-enable-loopinterchange` that links into mlir-opt, the alias `-p`). `-pass-pipeline` and `-p` count as passes when the pipeline names one (`func.func(foo,bar{x=1})`: the
elements not followed by `(`). An option of neither table is **unknown**, and the file's `flags` column names it: one in all of `mlir/test`, `-pass-test` in
`mlir-reduce/reduction-tree/single-function.mlir`, a `not mlir-opt` line that expects the unknown option to be rejected.
The scan found a name for every option of the tier's RUN lines but that one `debug-only`; a table made from the sources is the answer to "how do you know": the
survey's classifier took every option outside a list of non-passes for a pass.

**A RUN line's kind** (`corpus/run-info`), by its stages (`not`, `env` and the like stripped): a stage that is `mlir-runner`, `mlir-cpu-runner` or `lli`: **execution**; else an `mlir-translate`:
**translation**; else an `mlir-opt` with `-show-dialects`, `-list-passes` or `-help` (no input): **other**; else an `mlir-opt`: with a pass and (`-verify-diagnostics` or a `not` before an mlir tool) **pass-diagnostics**,
with a pass **pass**, with the diagnostics only **diagnostics** (the survey's "invalid at read"), else **parse-print** (with or without a FileCheck stage; the section's `filecheck` column says); anything else (`split-file`, `diff`, `cmp`, `llvm-strings`...): **other**.
A section's `kind` is the strongest kind of the RUN lines that judge it, in the order execution, translation, pass-diagnostics, pass, diagnostics, parse-print, other; `kinds` is all of them, strongest first; a file with no RUN line is **no-run**
(seven in the tier: the transform libraries `Dialect/{Linalg,Vector}/td/*.mlir` that other tests load). The directives: `expected` counts the `expected-(error|note|remark|warning)` directives of the section by
`SourceMgrDiagnosticVerifierHandlerImpl::expected`'s pattern (`expected-KIND(-re)? *(@(+N|-N|above|below|unknown))? *{{TEXT}}$`, a line's first match, each line right-trimmed, the file's lines split at `\n`), by the directive's
offset; directives that fall between sections (in the marker's own 8 chars) are counted for the file (`outside`, none in the tier).

### Sections of the core tier by kind and directory

| directory | execution | translation | pass-diag | pass | diagnostics | parse-print | other | no-run | sections | files |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Bytecode | 0 | 0 | 14 | 9 | 8 | 12 | 0 | 0 | 43 | 30 |
| Dialect/Affine | 0 | 0 | 143 | 528 | 77 | 42 | 0 | 0 | 790 | 71 |
| Dialect/Arith | 0 | 0 | 103 | 129 | 145 | 2 | 0 | 0 | 379 | 28 |
| Dialect/Bufferization | 0 | 0 | 117 | 289 | 24 | 1 | 0 | 0 | 431 | 54 |
| Dialect/Builtin | 0 | 0 | 0 | 1 | 3 | 5 | 0 | 0 | 9 | 7 |
| Dialect/Complex | 0 | 0 | 0 | 2 | 5 | 1 | 0 | 0 | 8 | 5 |
| Dialect/ControlFlow | 0 | 0 | 3 | 18 | 6 | 1 | 0 | 0 | 28 | 7 |
| Dialect/Func | 0 | 0 | 8 | 16 | 28 | 0 | 0 | 0 | 52 | 4 |
| Dialect/Index | 0 | 0 | 0 | 3 | 4 | 1 | 0 | 0 | 8 | 5 |
| Dialect/LLVM | 0 | 0 | 0 | 3 | 0 | 1 | 0 | 0 | 4 | 4 |
| Dialect/LLVMIR | 0 | 39 | 19 | 276 | 451 | 39 | 0 | 0 | 824 | 74 |
| Dialect/Linalg | 0 | 0 | 310 | 1,137 | 471 | 12 | 0 | 4 | 1,934 | 174 |
| Dialect/Math | 0 | 0 | 0 | 64 | 0 | 2 | 0 | 0 | 66 | 11 |
| Dialect/MemRef | 0 | 0 | 126 | 290 | 137 | 2 | 0 | 0 | 555 | 32 |
| Dialect/SCF | 0 | 0 | 130 | 394 | 66 | 1 | 0 | 0 | 591 | 45 |
| Dialect/Tensor | 0 | 0 | 39 | 381 | 77 | 21 | 0 | 0 | 518 | 31 |
| Dialect/UB | 0 | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 3 | 3 |
| Dialect/Vector | 0 | 0 | 56 | 861 | 257 | 2 | 0 | 3 | 1,179 | 103 |
| IR | 0 | 0 | 19 | 99 | 620 | 54 | 1 | 0 | 793 | 113 |
| Target/LLVMIR | 0 | 1,117 | 5 | 6 | 0 | 0 | 0 | 0 | 1,128 | 335 |
| **all** | 0 | 1,156 | 1,092 | 4,508 | 2,379 | 200 | 1 | 7 | **9,343** | **1,136** |

Files of the tier by kind: pass 476, translation 336, pass-diagnostics 133, parse-print 97, diagnostics 86, no-run 7, other 1 (`IR/check-help-output.mlir`: `mlir-opt --help`). `expected-*` directives: 3,560 in 193 files.
By section: what read and print owe first are the 2,379 `diagnostics` sections (read must reject each with its directives' messages), the 200 `parse-print` ones (read, print, judged by CHECK lines
on the canonical print) and the 4,508 + 1,092 pass sections' inputs (read, print; their CHECK lines judge passes the REAP row does not owe); 1,156 translation sections are `mlir-translate` tests (§9).

### Against the survey's whole-suite kinds (files, all 2,937)

| kind | survey (approximate) | here |
|---|---:|---:|
| pass | 1,261 | 1,274 |
| pass with diagnostics | 367 | 380 |
| translation | 509 | 496 |
| execution | 243 | 362 |
| parse and print | 188 | 184 |
| diagnostics | 176 | 187 |
| other | 180 | 45 |
| no RUN line | 13 | 9 |

The survey's classifier did not expand `DEFINE:` substitutions (the execution tests that name `mlir-runner` only through `%{run}` are execution here and were "other" there; 119 more), did not join
every continuation (its "other 180") and took any option off its list of non-passes for a pass. The tier's kinds were also computed independently
(scratch, by hand: a small Python reader with a hand-made non-pass list over the RUN lines): 1,135 of the 1,136 files agree, `IR/check-help-output.mlir` aside; the sections' offsets, lines and directive counts of
all 9,343 rows agree with a second implementation of the splitter.

## The records and the judging

`corpus classify --record` writes `corpus-tier.tsv` (file, section, line, start, end, kind, kinds, expected, filecheck, split, whole-kind: 9,343 rows), `corpus-files.tsv` (file, the corpora holding it, bytes, kind,
sections, expected, marker, RUN lines, flags: 3,038 rows over every corpus) and `corpus-counts.edn` (per corpus: files, sections, the survey's rule's sections, split files, near misses, directives, sections and files by kind,
sections by directory and kind, unknown options), and since queue 633's D5 `corpus-conversion.tsv` (the same columns as `corpus-tier.tsv`, a row a section of
`core-conversion`: 785 rows of 70 files; the read level's corpus `core-conversion`, doc/mlir/FORMAT.md "D5"). A plain `corpus classify` runs all corpora again (12.5 s, 0.84 GB), compares row by row (a row's key: file and section) and count by count, runs the splitter's cases and the controls, and
exits non-zero on any difference. `bin/repr-mlir corpus classify NAME...` runs some corpora and prints counts only. A later step judges a rerun against the counts: `corpus-counts.edn`'s `:core-tier` entry is the ML1 exit figure.

### The controls (`test/mlir/controls-corpus.edn`)

Each runs the core tier again with one thing changed and compares with the real judge's comparators: the marker `// ----` (the run differs in 8,226 rows), the marker `// ------` (8,757), no file split (8,864), the classifier knowing no
pass (4,856 rows' kinds), the survey's rule's count in place of the splitter's (`:core-tier :sections` differs), one file's rows against another's record (`canonicalize.mlir` against `ops.mlir`), the splitter's case under another marker; every one
must differ. The positive check, the run against its own records, must not.

## The 23.1.7 oracle against the pin

None found. The only tool of the VM that overlaps is lit (23.1.7dev): its keyword reader and `RUN:` continuation functions are identical to the pin's. `mlir-opt` is not on the host, so the splitter has no oracle; its verdict is the pinned
`split-markers.mlir`'s own CHECK lines.

## What is left

- `REQUIRES:` and `%if` are not decided by features in the classifier (lit's `evaluate` is there for it, with `test/mlir/lit-host-features.edn`).
- The read judge (ML3) takes sections and their `expected` directives from the records; its `@below`-across-sections rule (the verifier's whole-file scan) should be tested on a file where it matters.
- `split-file` parts (three `Target/LLVMIR/openmp-*.mlir` files) are not split.
- `Vector/CPU` 51 against the survey's 50 is not explained.
