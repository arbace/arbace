# ML9: the llvm dialect translated to LLVM IR (as built, first and second parts; Q3: the other dialects)

Queue 633, tracks Q and Q2 (MLIR burst 2), 2026-12-08, branch `mlir2-Q-translate`. Plan: doc/mlir/MLIR-SURVEY.md §9, §14 ML9,
MLS12 (a). This note covers what is built, Q4's OpenMP translation (O2-O4) included, and ends with the plan for the OpenMP
translation that Q4 followed (the survey of Q2, kept as written). The survey is the plan and is not edited here.

## What it is

`mlir-translate -mlir-to-llvmir` for the llvm dialect. Every port is from llvm-project at llvmorg-23.1.5, the pin
(`.tmp/mlir/src/llvm-project-23.1.5.src/`). The translation works in three steps:

1. A section's forms, as arbace.repr.mlir reads them, become an LLVM module as data (`arbace.mlir.llvm`, `arbace.mlir.llvm.ir`);
   since mlir-verify-road-1224 the forms are verified first, as mlir-translate verifies after its parse (Translation.cpp:150): a
   module the verifier refuses is the chunk's error (doc/mlir/VERIFY.md, "The roads"; `REPR_MLIR_VERIFY_OFF=translate`).
2. The module becomes repr/llvm's forms plus a `:full` layer whose gaps are AsmWriter's (`arbace.mlir.llvm.writer`).
3. repr/llvm's `print-full` prints the text.

repr/llvm (`arbace.repr.llvm`, another crop's code) is used and not changed. Nothing of it needed a change.

| Namespace | File | What it ports |
|---|---|---|
| `arbace.mlir.llvm` | `arbace/mlir/llvm.ae` | See "arbace.mlir.llvm" below. |
| `arbace.mlir.llvm.ir` | `arbace/mlir/llvm/ir.ae` | The types and constants. See "arbace.mlir.llvm.ir" below. |
| `arbace.mlir.llvm.writer` | `arbace/mlir/llvm/writer.ae` | `llvm/lib/IR/AsmWriter.cpp`. See "arbace.mlir.llvm.writer" below. |
| `arbace.mlir.llvm.tool` | `arbace/mlir/llvm/tool.ae` | The mlir-translate driver of `arbace.mlir.lit`'s tool table. See "arbace.mlir.llvm.tool" below. |
| `arbace.mlir.llvm.debug` | `arbace/mlir/llvm/debug.ae` | `DebugTranslation.cpp` (Q2). See "Debug info" below. |
| `arbace.mlir.llvm.intrinsics` | `arbace/mlir/llvm/intrinsics.ae` | The intrinsics' names and attributes (Q2). See "Intrinsics" below. |
| `arbace.mlir.llvm.intrinsics-td` | `arbace/mlir/llvm/intrinsics_td.ae` | The generator of `mlir/llvm-intrinsics.edn` (Q2). See "Intrinsics" below. |
| `arbace.mlir.llvm.{vcix,nvvm,gpu,omp,ptr}` | `arbace/mlir/llvm/{vcix,nvvm,gpu,omp,ptr}.ae` | The other dialects' translations (Q3). See "Q3: the other dialects" below. |

### arbace.mlir.llvm

From `mlir/lib/Target/LLVMIR/ModuleTranslation.cpp`:
- `translateModuleToLLVMIR`, `prepareLLVMModule` (the module's dialect attributes, `llvm.ident`, `llvm.commandline`,
  `llvm.dependent-libraries`);
- the globals, aliases, ifuncs and comdats (`convertComdats`);
- `global_ctors` and `global_dtors` (`appendToGlobalArray`, from `llvm/lib/Transforms/Utils/ModuleUtils.cpp`);
- the function signatures with their attributes: passthrough, the int kinds, allocsize, vscale_range, memory effects,
  `denormal_fpenv` (`DenormalFPEnv::print`), frame pointer, target cpu and features, uwtable, the kernel attributes'
  metadata, `function_entry_count`, CodeView;
- the bodies: blocks in dominance order and the phi nodes connected after;
- `getLLVMConstant`, with dense and complex constants and the float types through `arbace.repr.mlir.apfloat`;
- the module flags, `llvm.linker_options` and `named_metadata`;
- the access groups, alias scopes (`getOrCreateAliasScope`), TBAA (`createTBAAMetadata`) and dereferenceable metadata;
- `convertUnresolvedBlockAddress`.

From `mlir/lib/Target/LLVMIR/LoopAnnotationTranslation.cpp`: the loop annotations, without their locations.

From `mlir/lib/Target/LLVMIR/TypeToLLVM.cpp`: the types.

From `mlir/lib/Target/LLVMIR/Dialect/LLVMIR/LLVMToLLVMIRTranslation.cpp` and the builders in
`mlir/include/mlir/Dialect/LLVMIR/LLVMOps.td`, the llvm dialect's operations:
- arithmetic, casts and compares with their flags;
- load and store with their attachments;
- getelementptr;
- call and invoke with argument and result attributes;
- branches, switch and indirectbr;
- atomicrmw, cmpxchg and fence with sync scopes;
- `inline_asm`;
- `blockaddress` and `blocktag`;
- `llvm.mmra`;
- branch weights.

### arbace.mlir.llvm.ir

- Types and the default DataLayout's sizes and alignments, from `llvm/lib/IR/DataLayout.cpp`.
- Constants uniqued as in `llvm/lib/IR/Constants.cpp`.
- Types and the module's DataLayout (Q2: the pointers' index widths, the non-integral address spaces, the program address space).
- IRBuilder<TargetFolder>'s folds, from `llvm/include/llvm/Analysis/TargetFolder.h` and `llvm/lib/IR/ConstantFold.cpp`:
  - the binary operators, casts, compares and select of simple constants;
  - insertvalue and extractvalue;
  - freeze is never folded;
  - Q2: GEPs of constants and the binary operators of constant expressions. See "Folding" below.
- The attribute order: `llvm/lib/IR/Attributes.cpp`'s `AttributeImpl::cmp`.
- Constant spelling: `AsmWriter.cpp`'s `writeConstantInternal`.

### arbace.mlir.llvm.writer

From `llvm/lib/IR/AsmWriter.cpp`:
- SlotTracker: the local slots, numbered before the print so that a blockaddress can name a block of another function, then
  attribute groups (globals' then functions') and metadata slots.
- AssemblyWriter's layout:
  - comdats as the global objects' SetVector, the functions' first;
  - `; preds =` at column 50;
  - `; Function Attrs:`;
  - named metadata, the module flags at their creation point.

### arbace.mlir.llvm.tool

`MlirTranslateMain.cpp`'s driver as a tool of `arbace.mlir.lit`'s table. It covers `-split-input-file` as
`splitAndProcessBuffer` does (`mlir/lib/Support/ToolUtilities.cpp`) and a chunk's error on stderr with status 1.

## The verb and the record

- `bin/repr-mlir translate FILE [--split-input-file]`: the LLVM IR on stdout. A construct the port does not take yet is refused,
  with status 3.
- `bin/repr-mlir translate check [--record] [--only F,...] [--no-files] [--no-controls] [--outputs DIR] [--part K/N --save OUT]
  [--judge OUT...]`: the check, `test/mlir/translate_check.ae`. Make target: `make mlir-translate-check` (with `RECORD=1`).
- `bin/repr-mlir translate intrinsics [--record]` (Q2): `mlir/llvm-intrinsics.edn` made again from the pin and compared, with
  its control. Make target: `make mlir-translate-intrinsics` (with `RECORD=1`).

The check's level is the files of `test/Target/LLVMIR` whose RUN lines pipe `mlir-translate -mlir-to-llvmir %s` (with or without
`-split-input-file`) into FileCheck: 285 files. Two verdicts go to `test/mlir/translate-results.edn`:
- each section's: its output judged by `arbace.filecheck` against the section's own CHECK lines;
- each file's: lit's run (`arbace.mlir.lit`, with `arbace.mlir.llvm.tool` as mlir-translate).

Every non-pass is in a class of `test/mlir/divergences-translate.edn` (goi's format).

### DECISION 633-Q1: refuse, never print a partial module

When a construct is not ported, the translation refuses with no verdict. Each refusal is classed by what blocks it:

| Class | Kind | Rows now |
|---|---|---|
| `:reader` | deferred | 0 |
| `:other-dialects` | deferred | 690 |
| `:llvm-constructs` | deferred | 0 |
| `:cross-section-checks` | design | 5 |
| `:no-check-lines` | na | 5 |

Q2 removed the classes `:data-layout`, `:debug-info`, `:folding` and `:intrinsics`: what they held is ported, and no row is left
in them. `:llvm-constructs` stays, with no row, for what the port still refuses in the llvm dialect (an intrinsic op with a
builder of its own not ported, a target intrinsic outside the table, the folding of vectors and of floats' NaNs, functions in a program
address space other than 0, and the like): a new section that meets one is classed, not lost.

The alternative was to print what is translated and let FileCheck fail. That would mix "wrong" with "not done" and hide real
failures.

### DECISION 633-Q2: sections by their own CHECK lines, files by lit

A section's verdict is judged against its own lines. The file's verdict is lit's. openmp-llvm.mlir#81-84 split one test's
CHECK lines across five chunks, with `// -----` inside comments, so their section verdicts are the `:design` class
`:cross-section-checks`. attribute-tbaa.mlir#1 joins it in Q2: its CHECK-DAG names `[[I64T]]`, which only section 0's lines
define; the file passes under lit. (Revised by Q8: a section whose own lines fail takes lit's verdict, its file's CHECK lines
over the whole output, and the class is gone: "Q8's fourth step".)

The check reads FileCheck's `{LITERAL}` modifier (`CHECK{LITERAL}:`) as a directive (Q2: llvmir-le-specific.mlir).

### The negative controls

The controls are data, in `test/mlir/controls-translate.edn`. Q2 had twenty, all holding. Q3 adds fifteen (see "Q3's controls"), so there are now 35, and all hold.

Ten positive controls must pass: nsw_nuw#0, comdat#0, llvmir#1, ifunc#0, loop-metadata#0, and since Q2 llvmir-debug#0,
arm-neon#0, alias#2, llvmir#41, llvmir-le-specific#0.

Ten negative controls must fail:

| Control | Kind | What it does |
|---|---|---|
| `:wrong-instruction` | broken rule | `arbace.mlir.llvm/*broken*` `:instruction-mapping`: add↔sub, and→or |
| `:wrong-linkage` | broken rule | `:linkage`: internal↔private, external→weak |
| `:wrong-debug-line` (Q2) | broken rule | `:debug-line`: every DILocation a line further (llvmir-debug#0) |
| `:wrong-intrinsic-name` (Q2) | broken rule | `:intrinsic-overload`: the overload types joined by `_`, not `.` (arm-neon#0) |
| `:wrong-folding` (Q2) | broken rule | `:folding`: add, sub and xor of a constant expression with their operands swapped (alias#2) |
| `:no-distinct-successors` (Q2) | broken rule | `:distinct-successors`: ensureDistinctSuccessors not run (llvmir#41) |
| foreign checks | a section's output against another's CHECK lines | llvmir#1 against #2 |
| foreign checks | same | ifunc#0 against alias#0 |
| foreign checks | same | loop-metadata#0 against #1 |
| foreign checks (Q2) | same | llvmir-debug#0 against #1 |

The rules live in `arbace.mlir.llvm/*broken*`; the translation binds `arbace.mlir.llvm.ir/*broken*` to it, so that the debug,
intrinsics and folding namespaces see them. A broken rule must make the subject fail, not refuse: the first intrinsic rule
(the last overload type dropped) made two overloads one name and the port refused, so the rule became the `_` join.

The data layout has no control here: `data-layout.mlir` runs with `-verify-diagnostics`, outside the check's level, and every
other section with a `dlti.dl_spec` is blocked by omp. Its proof is by hand (see "Measured").

## Q2: as built

### Debug info

`arbace.mlir.llvm.debug` ports `mlir/lib/Target/LLVMIR/DebugTranslation.cpp`:
- each DI attribute's node, the recursive types' placeholders, the distinct nodes by their `DistinctAttr`;
- `translateLoc` of every location kind, with `FusedLoc::get` (`mlir/lib/IR/Location.cpp`) and `DILocation::getMergedLocation`
  (`llvm/lib/IR/DebugInfoMetadata.cpp`; scopes in different files are refused);
- `translateExpression`, with `DIExpressionLegalization.cpp`'s MergeFragments applied as each expression is translated;
- the functions' subprograms, every instruction's and phi's `!dbg`, the globals' DIGlobalVariableExpressions with the compile
  units' globals and the subprograms' static locals;
- `llvm.intr.dbg.value`, `dbg.declare` and `dbg.label` as `#dbg` records; the loop annotations' start and end locations.

The writer prints DI nodes with AsmWriter's `writeDI*` (the fields of each kind, in their order, with their defaults) and
numbers them in SlotTracker's operand order. A uniqued node is data and equal when its fields are; a distinct node lives in a
registry and is referenced by id, so fields set after its creation (a compile unit's globals, a subprogram's retained nodes)
reach every use.

### Intrinsics

The choice (the coordinator offered two): a table of the translation's own, `mlir/llvm-intrinsics.edn`, read from the .td files
by `arbace.mlir.llvm.intrinsics-td` with `arbace.tablegen`'s evaluator, the way `mlir/bytecode-llvm.edn` is made. Not
`mlir/ods.edn`. The reasons:
- the LLVM side (Intrinsics.td's names, properties and parameter attributes, which `Intrinsic::getAttributes` turns into the
  declaration's attributes) is not ODS. It needed a table either way.
- the MLIR side (each `LLVM_IntrOpBase` op's enum, overloaded results and operands, immargs, and whether its `llvmBuilder` is the
  base one) comes from the same records, read in the same 25 s pass.
- `arbace/mlir/ods.ae` and `mlir/ods.edn` stay untouched, so P2's and D4's changes there do not meet this one.

The table has 735 ops (665 with the base builder, 70 with a builder of their own) and the intrinsics they name, plus every
target-independent one. `bin/repr-mlir translate intrinsics` makes it again from the pin and compares it byte for byte, with a
negative control: a copy with one intrinsic's memory effects changed must differ. `--record` writes it. `REPR_MLIR_LLVM_INCLUDE`
names another `llvm/include`. `test/mlir/corpora.edn`'s `:extract` gains `llvm/include/llvm/IR/Intrinsics*.td` and the two
CodeGen .td files they include.

`arbace.mlir.llvm.intrinsics` ports, over the table:
- `getMangledTypeStr` and `getIntrinsicNameImpl` (the overloaded names);
- `Intrinsic::getAttributes` (IntrinsicEmitter's emitted code: the default properties, nounwind unless Throws, the memory
  effects, the argument attributes);
- `getOrInsertDeclaration`: declarations appended at the module's end, a function of an intrinsic's name given the
  intrinsic's attributes under its own, as `Function`'s constructor does;
- `Intrinsic::printImmArg` (IntrinsicEmitter's `EmitPrettyPrintArguments`, from the table's `:pretty`, each intrinsic's
  `ArgInfo`): AsmWriter prints a comment before a constant argument of such a call, `/* (none) */ i32 0` for
  `llvm.is.fpclass`'s mask (`printFPClassMask`). Only `is.fpclass` has one among the table's intrinsics; another printer is
  refused. The writer puts the comment into the call's text as an item override.

`arbace.mlir.llvm` ports `createIntrinsicCall` (the base builder, with immargs, access groups, alias analysis, argument and
result attributes, fast-math flags and operand bundles), `llvm.call_intrinsic`, and by hand the builders of their own that the
level meets: `noalias.scope.decl`, `masked.load`, `masked.gather`, `masked.store`, `masked.scatter`, the matrix intrinsics
(`MatrixBuilder.h`), and the constrained FP intrinsics (`CreateConstrainedFPCall`: the rounding and exception MDStrings and
`strictfp`). Any other builder of its own is refused. An intrinsic call's metadata operands are numbered before its attachments,
as `processInstructionMetadata` does. Operand bundles are ported on calls and invokes.

### Folding

IRBuilder<TargetFolder>, as LLVM folds:
- `FoldGEP`: a constant base with constant indices goes through `ConstantExpr::getGetElementPtr`'s `ConstantFoldGetElementPtr`
  (poison and undef bases; all indices null gives the base), then `ConstantFoldConstant`'s `SymbolicallyEvaluateGEP`:
  - the indices cast to the index type (`CastGEPIndices`);
  - a GEP of a GEP merged;
  - a null or integer base becomes an `inttoptr` (not for a non-integral address space);
  - otherwise one `getelementptr i8` of the offset, inbounds inferred from a global variable's size
    (`getPointerDereferenceableBytes`) and nuw from nusw over a non-negative offset.
- The binary operators: `ConstantFoldBinaryInstruction`'s identities, poison, absorbers and commuting. add, sub and xor
  (`isDesirableBinOp`) of a constant expression become a constant expression; `ConstantFoldBinaryOpOperands` drops its flags, and
  `SymbolicallyEvaluateBinop` folds the difference of two offsets from one global. The other operators keep the instruction.
- The float operators and casts of scalar constants (mlir-ops-1225; `arbace.mlir.llvm.ir`'s fold-fp-binop, fold-fneg, fold-fcmp,
  fold-fp-cast): fadd, fsub, fmul, fdiv and frem (APFloat's mod, exact) to nearest, ties to even; fneg the sign flipped; fcmp by
  IEEE's order, unordered with a NaN; fpext and fptrunc to nearest; fptosi and fptoui toward zero, poison out of range, for an
  infinity or a NaN; sitofp and uitofp to nearest; bitcast between an integer and a float of one width. half, bfloat, float,
  double, x86_fp80 and fp128, by `arbace.kernel.asm.float`'s exact IEEE operations (f16, bf16 and f128 added to its formats).
- Refused: vector GEPs, `and` with a constant expression (its known bits), a GEP index cast that is not a ConstantInt; the
  folding of vectors; of ppc_fp128; a float operator or cast of a NaN, or one whose result is a NaN (which NaN APFloat makes,
  its sign and payload, is not ported).

The oracle is by hand: `test/mlir/translate-fold.mlir` (15 GEPs, 6 operators) and `test/mlir/translate-fold.ll`, the same
function in LLVM IR. `opt -passes=instsimplify` folds the .ll as the TargetFolder does, and its 21 store and instruction lines equal
the translation's. The floats': `test/mlir/translate-fold-fp.{mlir,ll}` (27 stores over the six types), their translation's
lines in `test/mlir/translate-fold-fp.expected`, each worked by hand from IEEE 754 (the host's opt not yet run on the .ll: the
oracle tier's); with `*broken*` holding `:fp-folding` (rounding toward zero) three lines differ.

### The llvm constructs

- Operand bundles on `llvm.call`, `llvm.invoke` and the intrinsic calls.
- `dense_resource` constants (`convertDenseResourceElementsAttr`): the section's builtin blob after its 4-byte alignment, as
  ConstantDataArray or ConstantDataVector, then `buildSequentialConstant`.
- Sparse constants, the `ElementsAttr` fallback: each element is its value or the zero.
- The byte type (`!llvm.byte<N>` as `bN`).
- `ensureDistinctSuccessors` (`LegalizeForExport.cpp`): a block with arguments named twice by one terminator gets a new block
  for each later use. Two such blocks in one terminator are refused, because their order is a SmallDenseMap's.
- A call's `addrspace(N)` (`maybePrintCallAddrSpace`), and `nofpclass` printed by its names (`FPClassTest`'s print).
- `TypeToLLVM.cpp`'s `translate(PtrLikeTypeInterface)`: `!ptr.ptr` whose memory space is an `LLVMAddrSpaceAttrInterface`,
  `#llvm.address_space<N>` or `#nvvm.memory_space<...>` (its enum's value, NVVMOps.td), is `ptr addrspace(N)`. ptr.mlir
  then refuses at its first ptr op, `:other-dialects`, not with the type's error.

### The data layout

`translateDataLayout` (ModuleTranslation.cpp) of the module's `dlti.dl_spec`, when `llvm.data_layout` is absent:
- the string keys in order: endianness, mangling, `P`, `G`, `A`, `S` (0 skipped), `F`, `n`;
- the type entries in order, through MLIR's DataLayout queries:
  - an integer's ABI and preferred alignment from `findEntryForIntegerType`'s entry (its first and last values);
  - a float's from its own entry;
  - a pointer's size, ABI, preferred and index from `getPointerDataLayoutEntry` (the index is the size when absent);
- the index type skipped.

The errors are MLIR's: a non-signless integer, a type outside the list, an unknown key. The module's data layout is now bound
while the module is converted, not only while it is written, so that the folds see it.

A program address space other than 0 is refused: `Function::Create` would put every function there. That refusal comes after
the dialect attributes, so openmp-target-default-as.mlir refuses on omp first.

## Measured (2026-12-08, mlir2-Q-translate with mlir2-1208 927aa2bf5 merged)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 247 |
| fail | 5 (openmp-llvm#81-84 and attribute-tbaa#1, `:cross-section-checks`) |
| unchecked | 5 |
| refused | 450, all by other dialects (by the first refusal: omp 346, nvvm 68, vcix 17, gpu 10, acc 4, a module flag of another dialect 3, ptr 1, rocdl 1); none by the reader |

Every section that no other dialect blocks now translates: 257 of them. 247 pass, and the other 10 are the judge's classes
(`:cross-section-checks`, `:no-check-lines`).

**Files: 285.** 45 pass, 240 refused.

**Rows changed by Q2: 141** (from the record at mlir2-1208 6d621e8ff, before the merge of 927aa2bf5):

| Change | Sections | Files |
|---|---|---|
| refused → pass | 61 | 13 |
| refused → refused, the data layout's 66 rows now blocked by omp alone | 33 | 33 |
| refused → fail (attribute-tbaa#1, `:cross-section-checks`) | 1 | 0 |

The passes by feature, sections and files together: debug info 27, intrinsics 36 (with mmra.mlir's rocdl intrinsic), folding 6,
dense_resource 2, operand bundles 1, the byte type 1, ensureDistinctSuccessors 1. The rows blocked only by the data layout: 0.

**Rows changed by the merge of mlir2-1208 927aa2bf5** (its reader reads `llvm.intr.coro.suspend`, `gpu.launch_func` and
`ptr.ptr_add`), 10 against Q2's record:
- llvmir-intrinsics.mlir#0 and its file: refused (the reader) → pass;
- gpu.mlir#0, #4-#7 and its file: the reader's refusal → `the top-level operation gpu.binary`, `:other-dialects`;
- ptr.mlir#0 and its file: the reader's refusal → `the operation ptr.ptr_add`, `:other-dialects`. At the merge's own record it
  was an error of the ptr type (`:error`, `:fail`), which `translate(PtrLikeTypeInterface)` removes.

**Time and memory.** `--record` with files and controls: 26.3 s wall (20.2 s inside the check), peak RSS 1.57 GB
(1,568,232 KB), under GOMEMLIMIT=2500MiB on stage 0. `bin/repr-mlir translate intrinsics`: 21 s, peak 1.32 GB.

**The oracle, by hand.** Host LLVM 23.1.7, /usr/lib/llvm23/bin. The pinned sources win.
- `llvm-as` accepted all 257 outputs of the record run, and `llvm-dis` printed all 257 back byte for byte (the ModuleID apart).
  llvmir-intrinsics.mlir's output is what found `printImmArg`'s comment, which FileCheck's lines do not check.
- Intrinsic declarations: in the 32 outputs that declare intrinsics, the 473 declarations equal those `llvm-as` makes itself
  when they are removed (LLParser declares a called intrinsic with `Intrinsic::getAttributes`).
- `printImmArg`: a hand file of four `is.fpclass` calls (masks 3, 519, 1023, 144, one through `llvm.call`) printed back by
  `llvm-dis` byte for byte.
- Folding: `test/mlir/translate-fold.{mlir,ll}` against `opt -passes=instsimplify`, 21 of 21 lines.
- Data layout: data-layout.mlir's sections 0 and 1 pass the host FileCheck, and its three errors are the ones it expects. The
  35 data layout strings that test/Target/LLVMIR's `dlti.dl_spec`s translate to are accepted by `llvm-as` and printed back
  unchanged.

## Q3: the other dialects (as built, 2026-12-08)

Track Q3 (queue 633, burst 2), on `mlir2-Q-translate` after mlir2-1208 94eed29a9. It covers the other dialects'
`LLVMTranslationDialectInterface`s, smallest first by the sections each unblocks, then OpenMP's O1. DECISION 633-Q1 holds
throughout: a construct not ported is refused and classed, never printed partially.

**The dispatch.** `arbace.mlir.llvm`'s `dialect-namespaces` maps a dialect to its namespace: nvvm, vcix, gpu, omp and ptr.
`amending-dialects` lists the dialects whose interface has an `amendOperation`: llvm, nvvm, rocdl, omp, xevm and ptr. A
namespace defines whichever of these hooks its interface has:
- `convert-op!` (convertOperation);
- `amend-module!` (amendOperation on the module, in the order of the attribute dictionary);
- `amend-function`, which returns the changes to the function's record: `:fn-attrs`, `:cconv`, `:visibility` and `:erase`;
- `amend-global!`;
- `amend-op!`;
- `param-attr` (convertParameterAttr).

An amending dialect with no namespace is refused, as are its attributes. `top-level-dialects` (gpu) lists the dialects whose
ops may sit in the module body. They are converted in the module's order after the metadata, as `convertOperation(*module)`'s
walk does.

**Builders for dialects** (in `arbace.mlir.llvm`):
- `get-or-insert-function!`, `call-function!`, `add-global!`, and `add-function!` (with a named entry block);
- `append-to-global-array!` (`appendToGlobalArray`);
- `add-module-flag!` (`Module::addModuleFlag`);
- `call-intrinsic!` (`createIntrinsicCall` by enum; a non-overloaded intrinsic declared by its own type, `intr/fixed-type`);
- `cast!`, `binop!`, `extract-value!`, `insert-value!` and `zext-or-trunc!`, IRBuilder<TargetFolder>'s.

`arbace.mlir.llvm.ir` gains `anonymous-struct!` (an unnamed identified struct, `%0`, numbered before the named ones), and the
folder gains ptrtoint and ptrtoaddr of an inttoptr of an integer (`ConstantFoldCastOperand`, `isEliminableCastPair`'s case
11). The writer prints a named block (an entry block called `entry`) by its name and leaves it out of the slots.

| Namespace | File | What it ports |
|---|---|---|
| `arbace.mlir.llvm.vcix` | `arbace/mlir/llvm/vcix.ae` | `VCIXToLLVMIRTranslation.cpp` and `VCIXOps.td`'s llvmBuilders (`getXlenType`, `createVL`, the `riscv_sf_vc_*` intrinsics) |
| `arbace.mlir.llvm.nvvm` | `arbace/mlir/llvm/nvvm.ae` | `NVVMToLLVMIRTranslation.cpp`, `NVVMOps.td`'s llvmBuilders, `NVVMDialect.cpp`'s `getIntrinsicIDAndArgs` tables, `NVVMIntrinsicUtils.cpp`'s ImmArgPrinters |
| `arbace.mlir.llvm.gpu` | `arbace/mlir/llvm/gpu.ae` | `GPUToLLVMIRTranslation.cpp` and `SelectObjectAttr.cpp` |
| `arbace.mlir.llvm.omp` | `arbace/mlir/llvm/omp.ae` | `OpenMPToLLVMIRTranslation.cpp`'s `amendOperation`, `convertFlagsAttr`, `convertDeclareTargetAttr` on functions; `OMPIRBuilder::createGlobalFlag` |
| `arbace.mlir.llvm.ptr` | `arbace/mlir/llvm/ptr.ae` | `PtrToLLVMIRTranslation.cpp` |

### The dialects

- **NVVM** (69 sections). The interface's `amendOperation`:
  - the kernel attributes become function attributes, and `nvvm.kernel` becomes the `ptx_kernel` convention;
  - `nvvm.managed` adds `nvvm.annotations`;
  - `convertParameterAttr` takes `nvvm.grid_constant`;
  - a global's dialect attributes now pass through their dialect's `amendOperation` (before Q3 they were ignored).

  The llvmBuilders of every op the corpus meets: the TMA family, mbarrier, barriers, fences, clusterlaunchcontrol, bulk copies,
  the special registers with their ranges, the narrow float conversions (`convert.*` and `convert.f32x4.to.f{8,6,4}x4`), tcgen05
  (alloc, commit, cp, ld, st, ld.red, shift, mma and its `.sp`, `.block_scale`, `.ws` variants), and mma.sync with its
  `.sp`/`.block_scale` variants. The last four are MMA_SP_SYNC_INTR's first supported combination, MMA_BLOCK_SCALE_INTR,
  MMA_SP_BLOCK_SCALE_INTR and MMA_SIGNATURE, ported with `inferOperandMMAType`. `mlir/llvm-intrinsics.edn` now holds every
  `nvvm_*` and `riscv_sf_vc_*` intrinsic (`builder-enum-prefixes`), and `bin/repr-mlir translate intrinsics` still makes it
  again equal. Every section of `test/Target/LLVMIR/nvvm/` passes, and so does external-func-dialect-attr#0 (`nvvm.minctasm`).
- **VCIX** (17). `vcix.v.iv` and `vcix.v.sv`, with the xlen of the opcode's width.
- **GPU** (9: gpu.mlir's sections). These are the target-independent parts:
  - `gpu.module` is ignored.
  - `gpu.binary`, through `#gpu.select_object`, picks an object by index or by target (the last equal one).
    `embedBinaryImpl`'s `_binary` and `_module` globals are created, with the load and unload functions in `.text.startup`,
    registered as constructor and destructor at priority 123. The offload, assembly (`mgpuModuleLoadJIT` with its `O` level),
    bin and fatbin formats are handled.
  - `gpu.launch_func` makes the kernel's argument struct and array and the `mgpu*` calls: cooperative, cluster or plain;
    synchronised and destroyed unless async.

  A target comparison that cannot be decided, an `A` alloca address space, and any other gpu op are refused.
- **ROCDL's module flags** (3: rocdl-module-flags). `ModuleFlagAttrInterface`'s `#rocdl.buffer_oob_mode_flag` and
  `tbuffer_oob_mode_flag` become `llvm.mlir.module_flag`s. `IntrinsicIntegerAttrInterface`'s `#rocdl.buffer_oob_mode` gives
  their i32. rocdl.mlir (one section, 402 ops, `rocdl.kernel` and many builders of their own) stays refused.
- **OpenMP, O1** (13). `amendOperation`:
  - `omp.is_target_device`, `omp.is_gpu`, `omp.requires` and `omp.target_triples` set the configuration (the module's
    `:omp`);
  - `omp.flags` adds the `openmp-device` module flag (Max, on the device) and, on a GPU without `no_gpu_lib`, the five
    `__omp_rtl_*` globals (weak_odr hidden constant i32, created before the module's globals as
    `convertOperation(*module)` runs first);
  - `omp.version` adds the `openmp` module flag;
  - `omp.declare_target` on a function: on the device a `host` function is erased after its conversion (refused when another
    op uses it), and a definition of external linkage and default visibility is made hidden.

  Refused, all as dialect attributes and so classed `:other-dialects`: every omp op (O2-O6), `omp.declare_target` on a global
  (its offload entries are O5's), and `omp.host_ir_filepath` (it reads a file's offload metadata). These pass:
  openmp-llvm.mlir #93-#104 and omptarget-declare-target-func-visibility.mlir. #109 (only `omp.requires`) translates and has
  no CHECK line.

  The plan's other O1 items (the mutable IR, value names, `mlir/omp-runtime.edn` from OMPKinds.def, the simple runtime calls)
  unblock no section by themselves. Every section with barrier, flush, taskwait or taskyield also has a parallel region, a
  loop or a target, so they belong to O2 with `createParallel`.
- **Ptr** (1: ptr.mlir). `ptr.constant` (null, or an address cast by inttoptr), `ptr_add` (GEP i8 with its no-wrap flag),
  `ptr_diff` (ptrtoaddr, sub with nuw/nsw, the signed integer cast), load and store (atomic orderings, syncscope, volatile,
  nontemporal, invariant, invariant_group), `type_offset` (the folded GEP of null), gather, masked_load, masked_store and
  scatter. A negative address, and an address wider than the pointer, are refused: the attribute's APInt width is not in the
  form.

Not unblocked: **ACC** (4 sections of openacc-llvm.mlir) needs OpenMPIRBuilder's `getOrCreateIdent`,
`getOrCreateRuntimeFunctionPtr`, `createMapperAllocas` and `emitMapperCall`, which is O2-O5's ground. rocdl.mlir is described
above. No section of the level is blocked by ArmNeon, ArmSVE, ArmSME, AMX, X86 or XeVM. arm-neon, arm-sve, arm-sme and xevm pass,
because their ops' builders are the base one from Q2's table. amx.mlir and x86.mlir are outside the level, because their RUN
lines run mlir-opt's conversions first.

### Q3's controls

Fifteen, five dialects with three each. All hold, 35 of 35 with Q2's twenty:

| Dialect | Positive | Broken rule | Foreign CHECK lines |
|---|---|---|---|
| VCIX | vcix-rv32#0 | `:vcix`: vcix.v.sv's scalar float and integer intrinsics exchanged | vcix-rv32#0 against #1 |
| NVVM | nvvm/tcgen05-alloc#0 | `:nvvm`: the tcgen05 ops' CTA groups exchanged | tcgen05-alloc#0 against tcgen05-commit#0 |
| GPU | gpu#0 | `:gpu`: a synchronous launch's stream destroyed before it is synchronized | gpu#0 against gpu#8 |
| OpenMP | openmp-llvm#99 | `:omp`: the teams' and threads' oversubscription globals exchanged | openmp-llvm#99 against #93 |
| Ptr | ptr#0 | `:ptr`: ptr_diff's operands exchanged | ptr#0 against openmp-llvm#99 |

### Measured (2026-12-08T15:20Z, mlir2-Q-translate 58424a805)

**The curve, sections passing out of 707:**

| Step | Passing | Gain |
|---|---|---|
| Q2 | 247 | |
| NVVM | 316 | +69 |
| VCIX | 333 | +17 |
| GPU | 342 | +9 |
| ROCDL's flags | 345 | +3 |
| OpenMP O1 | 358 | +13 |
| Ptr | 359 | +1 |

No pass was lost.

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 359 |
| fail | 5 (`:cross-section-checks`, as at Q2) |
| unchecked | 6 (`:no-check-lines`; openmp-llvm#109 new) |
| refused | 337: omp 331, acc 4, rocdl 1, functions in the program address space 4 (openmp-target-default-as#0, now past `omp.is_gpu`, `:llvm-constructs`) 1 |

**Files: 285.** 119 pass, 166 refused: omp 162, acc 1, rocdl 1, the program address space 1, and nvvm/barrier.mlir's
mlir-opt RUN line (`:other-tools`) 1.

Unclassed: 0. `--record` wrote `test/mlir/translate-results.edn`. The check with `--outputs` took 48.7 s wall, peak RSS 1.83 GB
(1,825,536 KB), under the guard's GOMEMLIMIT. `translate intrinsics` makes the table again equal in 48.5 s, and its control
differs.

**The oracle, by hand.** The host's `llvm-as` (23.1.7) accepts all 370 outputs of the run (pass, fail and unchecked).

**The other levels.** check, eval and roundtrip load none of the files Q3 changed. Only `bin/lib/repr-mlir/translate.bash` and
`test/mlir/translate_check.ae` require `arbace.mlir.llvm*`, and only translate reads `mlir/llvm-intrinsics.edn`. So those levels
are unchanged by construction.

## Q4: OpenMP (as built, 2026-12-08)

Queue 633, track Q4, branch `mlir2-Q-translate` (worktree `.tmp/worktrees/m2-q`). It ports O2, O3 and most of O4 from the plan
below, together with the parts of O3b (collapse, the static chunked schedule) the sections asked for. Everything is ported at
the pin: `mlir/lib/Target/LLVMIR/Dialect/OpenMP/OpenMPToLLVMIRTranslation.cpp`, `llvm/lib/Frontend/OpenMP/OMPIRBuilder.cpp`,
the parts of `llvm/lib/Transforms/Utils/CodeExtractor.cpp` that the outlining calls, and the parts of `BasicBlockUtils` and
`IR/BasicBlock.cpp` the builder uses. O5 (target offloading) and O6 (the loop transformations) are not started.

### The files

| File | Lines | What |
|---|---|---|
| `arbace/mlir/llvm/omp_kinds.ae` | 259 | `arbace.mlir.llvm.omp-kinds`: a reader of `OMPKinds.def`'s macros and `Attributes.td`'s attribute names; makes and checks the table |
| `mlir/omp-runtime.edn` | 233 | the table: 9 struct types, 192 runtime functions with their types and attribute sets, the ident flags, the cancel kinds and the proc_bind kinds |
| `arbace/mlir/llvm/cfg.ae` | 345 | the mutable IR (below) |
| `arbace/mlir/llvm/ompb.ae` | 2,609 | OpenMPIRBuilder: `arbace.mlir.llvm.ompb` |
| `arbace/mlir/llvm/omp.ae` | 1,732 | the omp dialect's interface: O1's `amendOperation`, and `convertOperation` for the constructs |

`bin/repr-mlir translate omp-runtime [--record]` makes the table from the pinned `OMPKinds.def` and `Attributes.td`, the same
way `translate intrinsics` makes `mlir/llvm-intrinsics.edn`. Without `--record` it checks the committed table against the
table made again, and it checks that a control (the table with one value changed) differs. The pin's LLVM headers are under
`llvm/include`. When the shared tree lacks them, `REPR_MLIR_LLVM_INCLUDE` names them. `ompb`'s `getOrCreateRuntimeFunction`
declares from the table. It adds `addAttributes`, with TargetLibraryInfo's integer extensions by triple.

**The mutable IR (`arbace.mlir.llvm.cfg`).** It works on the module's data, as LLVM's API does:
- Each block keeps its instructions in an ArrayList and a use list of its predecessors, newest first, as LLVM keeps it.
- The builder's insertion point is `[block before-id]`. `resolve-ip` makes a saved point follow its instruction into the block
  that holds it now, as an `InsertPoint` does.
- It provides splitBasicBlock (`split-block!`, `split-bb!`), splice, moveBefore, eraseFromParent,
  User::replaceUsesOfWith (`replace-uses-in!`), replaceSuccessorsPhiUsesWith and MergeBlockIntoPredecessor.
- A replaced use is the record's `:repl`, which the writer applies.
- Locals are named by ValueSymbolTable's uniquing, so `omp_loop.header`, `omp_loop.header2` and so on come out as LLVM writes
  them.

**OpenMPIRBuilder (`ompb`), by part:**
- runtime functions; source location strings and `%struct.ident_t` idents, as private unnamed globals numbered in LLVM's order;
  thread ids; barrier, flush, taskwait and taskyield;
- the finalization stack and `finalize()`;
- outlining, which is CodeExtractor's extractCodeRegion as finalize() calls it: inputs in LLVM's order, aggregate arguments,
  one exit or none, allocas hoisted. Regions that CodeExtractor would reject are refused, each by name;
- `createParallel` with hostParallelCallback, which emits `__kmpc_fork_call` (with an if clause, `__kmpc_fork_call_if`),
  `__kmpc_push_num_threads`, `__kmpc_push_proc_bind`, and `.omp_par` functions;
- canonical loops: CanonicalLoopInfo, createLoopSkeleton, createCanonicalLoop and calculateCanonicalLoopTripCount;
- collapseLoops: redirectTo, redirectAllPredecessorsTo, and removeUnusedBlocksFromParent's DeleteDeadBlocks;
- worksharing loops: applyWorkshareLoop with the static, static chunked (the omp_dispatch loop) and dynamic schedules, and
  ordered loops;
- createDistribute; reductions (createReductions on the host, the reduction function, the critical lock);
- inlined regions: master, masked, critical, single with copyprivate, ordered, scope;
- atomics: read, write, update, capture and compare, with AtomicInfo's libcalls for structs;
- tasks: createTask, createTaskgroup and the dependences. IRBuilder's CreateMalloc and CreateFree hold the context struct of a
  task's or taskloop's private values (MLIR's TaskContextStructManager, `omp.task.context_ptr`);
- createTeams, applySimd's access groups and loop metadata, and the task reductions' helpers;
- createTaskloop, with its duplication function and the bounds' fake values.

**The translation (`omp.ae`).** It is OpenMPToLLVMIRTranslation's `convertOperation` for these ops: omp.parallel, wsloop,
loop_nest, sections, single, master, masked, critical, ordered, ordered.region, scope, atomic.read, write, update, capture
and compare, task, taskgroup, taskwait, taskyield, barrier, flush, teams, distribute, simd, taskloop.context and
taskloop.wrapper. These come with the clauses' helpers:
- private variables: PrivateVarsInfo, allocate, initialize, copy the firstprivate ones with their barrier, clean up;
- reductions: by value and by reference, the declare_reduction regions inlined, task reductions with
  `__kmpc_taskred_modifier_init` and `__kmpc_taskred_init`;
- the linear clause, through LinearClauseProcessor;
- regions: inlineConvertOmpRegions, and the scope of an isolated region's values.

### The curve

The omp files are the 163 files in which a section uses omp; they have 356 sections. Each step's run was compared with the one
before, and no section that passed was lost.

| Commit | Step | omp sections passing |
|---|---|---|
| d1f88f702 | Q3's end (O1) | 12 |
| c04690fb2 | O2: the builder's base, createParallel and outlining | 16 |
| b6ed5ce68 | O2: the private clause | 23 |
| b5e35d42d | O3: wsloop and loop_nest, static and dynamic schedules | 53 |
| f1b7837a6 | O3: the reductions of parallel and wsloop | 69 |
| 35df42663 | O4: the inlined constructs (master, masked, critical, single, sections, scope) | 90 |
| 6650ecb16 | O4: ordered, the atomics on scalars | 104 |
| fdab88b56 | O4: the atomics complete (structs by libcalls, compare) | 115 |
| 272e0e3bf | O4: tasks, taskgroup, dependences | 134 |
| 3b11ab0b6 | O4: teams | 145 |
| 8e9e03c35 | O4: distribute | 151 |
| 4aef36586 | O4: simd | 160 |
| d1ebe085f | O4: the linear clause | 170 |
| 75dbd5fef | O4: task reductions | 182 |
| 2fd559271 | O4: taskloop | 203 |
| aa22f3e55 | O3b: collapse | 209 |
| aa22f3e55 | O3b: the static chunked schedule | 215 |

The whole check, 707 sections:

| Commit | Sections passing | Files passing |
|---|---|---|
| d1f88f702 (Q3) | 359 | 119 |
| c04690fb2 | 363 | 120 |
| 6650ecb16 + mlir2-1208 | 451 | (not run) |
| 1669d406c | 462 | (not run) |
| 75dbd5fef (recorded at 74cc03676) | 530 | 160 |
| 2fd559271 | 551 | 176 |
| aa22f3e55 (mlir2-1208 408e09002 merged) | 563 | 178 |

### The controls

Every step has three controls. The positive control passes. The broken-rule control fails under `:omp`. Its subject's CHECK
lines name the very thing that step's break point changes, so the control fails through its own break point, whatever the
others change. The foreign-CHECK control judges the subject against another section's CHECK lines, and fails.

There are 42 new controls, 14 steps of three; all 77 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| O2 | openmp-llvm#0 | every barrier made a cancellation barrier | #1 |
| O3 | openmp-llvm#12 | a dynamic schedule without its nonmonotonic modifier | #13 |
| reductions | openmp-reduction-init-arg#0 | `__kmpc_reduce` and `_nowait` exchanged | openmp-reduction-array-sections#0 |
| inlined | openmp-llvm#42 | critical's lock named without `_user_` | #2 |
| atomics | openmp-llvm#63 | atomicrmw add and sub exchanged | #64 |
| tasks | openmp-llvm#79 | a tied task's flag 0 | #108 |
| teams | openmp-teams#2 | `__kmpc_fork_teams`' argument count off by one | #0 |
| distribute | openmp-llvm#110 | a distribute's static loop unordered | #111 |
| simd | openmp-llvm#23 | vectorize.enable before the parallel accesses | #24 |
| linear | openmp-llvm#24 | the linear update's operands exchanged | #4 |
| task reductions | openmp-taskgroup-task-reduction#0 | the taskred entry's flags 1 | openmp-reduction-task-modifier#1 |
| taskloop | openmp-taskloop#0 | `__kmpc_taskloop`'s nogroup 0 | openmp-taskloop-grainsize#0 |
| collapse | openmp-llvm#43 | the collapsed trip count's product without nuw | #44 |
| static chunked | openmp-dist_schedule#0 | a distribute's chunked schedule initialized twice (CHECK-NOT) | openmp-llvm#9 |

### Measured (2026-12-08T18:12Z, mlir2-Q-translate aa22f3e55, with mlir2-1208 408e09002 merged)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 563 |
| fail | 6, all `:cross-section-checks`: attribute-tbaa#1 as before, openmp-llvm#81-#85 |
| unchecked | 6, all `:no-check-lines` |
| refused | 132: omp 126, acc 4, rocdl 1, the program address space 1 |

openmp-llvm#81-#84 were fails before Q4. #85 now translates, and its CHECK lines use `DEP_ARR_ADDR4` from an earlier
section.

**Files: 285.** 178 pass, 107 refused.

**The proofs.**
- Unclassed: 0. `--record` exited 0, wrote `test/mlir/translate-results.edn`, and all 77 controls hold.
- A plain run with `--outputs` took 51.6 s wall under the guard's GOMEMLIMIT. The host's `llvm-as` (23.1.7) accepts all 575 of
  its outputs (pass, fail and unchecked). Every step's omp-files run was also checked by llvm-as, and every output was clean.
- `translate omp-runtime` makes the table again, equal, in 102 ms, and its control differs.
- `translate intrinsics` makes the table again, equal, in 26.3 s, and its control differs.
- The host's FileCheck (23.1.7) was run by hand on each of the 215 omp sections that pass in the last omp-files run (aa22f3e55),
  against the pinned test file's section. It passes all 215.

**What omp still refuses (126 sections).** By the refusal's message:
- **O5, target offloading: 96.**
  - omp.target on the host: 38.
  - Constructs on the target device: 35. That is omp.target 29, wsloop 2, and parallel, teams, alloc_shared_mem and
    groupprivate 1 each. Their builders' device paths (`applyWorkshareLoopTarget`, targetParallelCallback, the device's
    runtime) are not ported.
  - target_data: 12.
  - The declare_target globals' offload entries: 7.
  - target_enter_data: 2.
  - target_update: 1.
  - A SPIR-V module's runtime calls: 1.
- **O6: 10.** omp.canonical_loop and the loop transformations. `omp.loop_nest`'s tile sizes are refused too.
- **allocate_dir: 6.**
- **Cancellation: 6.** omp.cancel 3, cancellation_point 2, a cancellable wsloop 1.
- **O4b's rest: 6.**
  - A simd loop's if clause (createIfVersion): 2.
  - A simd loop's aligned variables: 1.
  - Task affinity: 1.
  - A taskloop's collapse: 1.
  - A teams reduction that a distribute may capture: 1.
- **Others: 2.** omp.threadprivate (createCachedThreadPrivate) 1, and omp.groupprivate on the host 1.
- acc is not ported (4 sections: acc.create, getdeviceptr, update_device, copyin). Its translation runs on OpenMPIRBuilder's
  target data mapping (createTargetData, the offload arrays and the mapper calls). That is O5's ground, not O2-O4's.

## Q5: OpenMP's target offloading, and acc (as built, 2026-12-09)

Queue 633, track Q5, branch `mlir2-Q-translate` (worktree `.tmp/worktrees/m2-q`). It ports O5 from the plan below: the target
data mapping, target regions on the host, the declare_target globals, the user-defined mappers, and the kernel on the target
device. It also ports OpenACC's four sections, which run on the same data mapping. Everything is ported at the pin:
- `mlir/lib/Target/LLVMIR/Dialect/OpenMP/OpenMPToLLVMIRTranslation.cpp`: convertOmpTargetData, convertOmpTarget,
  convertDeclareTargetAttr, the map helpers (collectMapDataFromMapOperands, genMapInfos), createDeviceArgumentAccessor,
  initTargetDefaultAttrs and initTargetRuntimeAttrs, getOrCreateUserDefinedMapperFunc;
- `llvm/lib/Frontend/OpenMP/OMPIRBuilder.cpp`: createTargetData, emitOffloadingArrays, createTarget, emitTargetCall,
  emitKernelLaunch, emitTargetTask, createOutlinedFunction, createTargetInit and createTargetDeinit,
  registerTargetGlobalVariable, createOffloadEntriesAndInfoMetadata, emitUserDefinedMapper;
- `mlir/lib/Target/LLVMIR/Dialect/OpenACC/OpenACCToLLVMIRTranslation.cpp`: acc.data, enter_data, exit_data and update.

### The files

| File | Lines (Q4's end) | What changed |
|---|---|---|
| `arbace/mlir/llvm/ompb.ae` | 3,767 (2,609) | the target data mapping, createTarget on the host and on the device, the offload entries, the mappers |
| `arbace/mlir/llvm/omp.ae` | 2,657 (1,732) | omp.target, target_data, enter, exit, update, declare_target and declare_mapper |
| `arbace/mlir/llvm/acc.ae` | 226 (new) | `arbace.mlir.llvm.acc`: the OpenACC dialect's interface |
| `arbace/mlir/llvm/debug.ae` | 653 (626) | the kernel's `dyn_ptr` variable |
| `arbace/mlir/llvm/omp_kinds.ae`, `mlir/omp-runtime.edn` | 261, 233 | AllocKindAttr written as `Attribute::getAsString` writes it, `allockind("alloc,uninitialized")`; the table made again |

### The curve

The omp files, 356 sections, before and after each step. No step lost a section that passed before.

| Commit | Step | omp sections passing |
|---|---|---|
| aa22f3e55 | Q4's end | 215 |
| 1917e860f | the target data mapping on the host: target_data, enter, exit, update | 228 |
| 71da795c3, 6419a39c3 | acc (openacc-llvm #0-#3); target regions on the host (the outlined function, the kernel launch, the fallback, the if clause, the offload entries, `.requires`) | 251 |
| b6b82b0a9 | a target region's private clause, host_eval, has_device_addr | 260 |
| e7ced9a66 | emitTargetTask: nowait and depend | 264 |
| f74e0d012 | target regions in functions with debug info | 267 |
| 9613141f7 | omp.declare_target on the host's globals | 269 |
| 49725fe44 | user-defined mappers (`.omp_mapper.NAME`) | 271 |
| c67c66001 | the kernel on the target device | 278 |

The whole check: 563 of 707 sections and 178 of 285 files at aa22f3e55. Now it is 626 sections and 226 files, at 911bde93a
(c67c66001 with mlir2-1208 040da55e8 merged), recorded at 2657292df.

### The device side

`omp.target` on a target device (`omp.is_target_device`) builds the kernel as the pin does:
- **The outlined function.** A non-pointer input becomes i64. `KERNEL_exec_mode` (weak protected i8) goes in
  `llvm.compiler.used`. `createTargetInit` comes at the entry, then the splits to `user_code.entry`, `outlined.body` and
  `target.exit`. `createTargetDeinit` comes before the return. The constant-count allocas are raised into the entry block at
  finalize (raiseUserConstantDataAllocasToEntryBlock).
- **createTargetInit.**
  - The kernel and dynamic environments are `KERNEL_kernel_environment` and `KERNEL_dynamic_environment`, weak_odr protected.
    The configuration holds the generic state machine, the mode and the thread and team bounds.
  - The bounds' attributes: `omp_target_thread_limit`, `amdgpu-flat-work-group-size` or `nvvm.maxntid`, `omp_target_num_teams`
    and the maximum number of workgroups or cluster rank. The grid's default workgroup size is AMDGPU's 256 or NVPTX's 128.
  - `exec_user_code`'s branch to `user_code.entry` or `worker.exit`.
- **The kernel itself.**
  - Linkage weak_odr, visibility protected.
  - Calling convention `amdgpu_kernel` or `ptx_kernel`.
  - On a GPU (`omp.is_gpu`), the entry's attributes `kernel`, `uniform-work-group-size` (amdgcn) and `mustprogress`. A device
    that is not a GPU writes `.offloading.entry` as the host does. `.requires` is the host's alone.
- **createDeviceArgumentAccessor.** Each input is found by its map:
  - by reference, an alloca in the alloca address space, cast to the program's, stored, then loaded at the preferred alignment
    with `!align` for a pointer;
  - by copy, the stored copy;
  - the shared-memory path, `__kmpc_alloc_shared` and `__kmpc_free_shared`, when a generic kernel's use of the block argument
    needs it (allocaUsesRequireSharedMem).
- **initTargetDefaultAttrs on the device.** The teams' and parallel's clauses are read in the region. The kernel type sets the
  exec flags: bare 0, generic 1, spmd 2, spmd_no_loop 6.
- **FixupDebugInfoForOutlinedFunction.** On the device it adds the artificial `dyn_ptr` parameter variable, declared in the
  entry block.

**The address spaces.** A new OpenMP global takes the data layout's globals address space when it names none, as
`new GlobalVariable(M, ...)` does (Globals.cpp:595-597). AMDGPU's `G1` puts it in addrspace(1). getOrCreateIdent casts the
string's pointer inside the ident's initializer, and casts the ident to IdentPtr. The environments are cast likewise. emitUsed
casts its values to `ptr`. All of these are `ptr addrspacecast (ptr addrspace(1) @N to ptr)` in the output, as the pin writes
them.

Every operation in a kernel other than the target region's own is refused on the device by name: omp.parallel, teams, wsloop,
simd, groupprivate, alloc_shared_mem. So are a declare_target global on the device (handleDeclareTargetMapVar) and a target
region's depend clause there.

**The GPU reductions** are classed `:gpu-reductions` (`:deferred`, 10 sections by id). On a GPU, `createReductions` hands every
reduction to `createReductionsGPU` (OMPIRBuilder.cpp:4968). That and its helpers are OMPIRBuilder.cpp:3173-4960, about 1,800
lines of C++ from shuffleAndStore to createReductionsGPU. The sections are allocatable_gpu_reduction, allocatable_gpu_reduction_teams,
omptarget-device-shared-memory, omptarget-multi-block-reduction, omptarget-multi-reduction,
omptarget-teams-distribute-reduction-array-descriptor #0 and #1, omptarget-teams-distribute-reduction, omptarget-teams-reduction
and openmp-target-private-shared-mem. Each kernel holds a reduction under `omp.is_gpu`. Five refuse at the reduction; the other
five refuse earlier, at the device's parallel or teams, or at the private variable's address space.

### The controls

Each step has the three controls Q4's have. There are 27 new ones, 9 steps of three; all 104 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| target data | omptarget-llvm#0 | the mappers array's element by i32 indices | #1 |
| acc | openacc-llvm#0 | acc's mapper call on device 0 | #1 |
| target on the host | omptarget-region-llvm#0 | the kernel launch's branch arms exchanged | omptarget-if#0 |
| host_eval | openmp-target-launch-host#0 | the teams' host-evaluated thread_limit dropped | openmp-teams-clauses-trunc-ext#0 |
| target task | omptarget-depend-host-only#0 | the undeferred target task completed before its proxy's call | omptarget-nowait-host-only#0 |
| debug info | omptarget-debug-var-2#0 | the outlined function's variables numbered from 0 | omptarget-debug2#0 |
| declare_target | omptarget-declare-target-llvm-host#0 | a link variable's reference pointer registered as To | omptarget-declare-target-to-host#0 |
| mappers | omptarget-llvm#9 | the mapper's alloc and to map types swapped | omptarget-mapper-combined-entry#0 |
| device | omptarget-region-device-llvm#0 | `__kmpc_target_init`'s branch arms swapped | omptarget-byref-bycopy-generation-device#0 |

### Measured (2026-12-09T07:43Z, mlir2-Q-translate 2657292df: 911bde93a's run)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 626 |
| fail | 6, all `:cross-section-checks` as before |
| unchecked | 7, all `:no-check-lines`: omptarget-debug-record-pos#0 is new (its RUN line has no FileCheck) |
| refused | 68: omp 67, rocdl 1 |

**Files: 285.** 226 pass, 59 refused.

**The proofs.**
- Unclassed: 0. The whole run, saved, took 57.6 s under the guard. `--record --judge` recorded it, ran the controls on the
  tree, exited 0, and all 104 controls hold.
- Against aa22f3e55's record: 63 sections went from refused to pass and 1 from refused to unchecked; 48 files went from
  refused to pass. None is worse.
- The host's `llvm-as` (23.1.7) accepts all 639 outputs.
- The host's FileCheck (23.1.7) was run by hand on every one of the 626 passing sections, against the pinned file's section,
  and passes all 626. llvmir-debug's sections 1-21 were run with the file's prefixes, `CHECK,RECORDS`, with unused prefixes
  allowed.
- Each step's omp-files run was compared with the step before (no loss), checked by llvm-as, and FileChecked by hand.
- `translate omp-runtime` makes the table again, equal, and its control differs.

**What omp still refuses (67 sections).** Of the 100 sections Q4 counted for O5 and acc, 63 pass now, 1 is unchecked, and
36 are refused:
- **O5's device side: 33.**
  - Operations inside a kernel: omp.teams 8, parallel 7, wsloop 2, groupprivate 2, simd 1, alloc_shared_mem 1.
  - A teams reduction on a GPU: 5 (with the five above, the 10 of `:gpu-reductions`).
  - omp.declare_target's globals on the device: 5.
  - A private variable's addrspacecast: 1.
  - A SPIR-V module's runtime calls: 1.
- **Outlining a region of a function with debug info: 3.** These are fixupDebugInfoPostExtraction, CodeExtractor's part:
  omptarget-debug-147063, omptarget-debug-nowait and omptarget-parallel-llvm-debug. Each is a parallel region inside a host
  target region in a function with debug info.
- **The rest, as Q4 left them: 31.**
  - O6, omp.canonical_loop: 10.
  - allocate_dir: 6.
  - Cancellation: 6.
  - O4b's rest: 5.
  - The teams reduction a distribute may capture: 1.
  - omp.threadprivate: 1.
  - omp.groupprivate on the host: 1.
  - The program address space 4 (openmp-target-default-as): 1.

## Q6: cancellation, allocate_dir, and declare target on the device (as built, 2026-12-09)

Queue 633, track Q6, branch `mlir2-Q-translate` (worktree `.tmp/worktrees/m2-q`). This is Q6's first group: cancellation,
the allocate directive, and two of the bounded device refusals Q5 left (declare_target globals on the device, the private
variable's address space). Everything is ported at the pin:
- `OpenMPToLLVMIRTranslation.cpp`: convertOmpCancel, convertOmpCancellationPoint, pushCancelFinalizationCB and
  popCancelFinalizationCB, convertAllocateDirOp and convertAllocateFreeOp (with getBaseValueForTypeLookup and
  getGlobalOpFromValue), convertDeclareTargetAttr's device branch, getRefPtrIfDeclareTarget and
  getDeclareTargetRefPtrSuffix, handleDeclareTargetMapVar, allocatePrivateVars' and cleanupPrivateVars' device paths;
- `mlir/lib/Dialect/OpenMP/Utils/Utils.cpp`: opInSharedDeviceContext;
- `OMPIRBuilder.cpp`: createCancel, createCancellationPoint, emitCancelationCheckImpl, FinalizationInfo::mergeFiniBB,
  createOMPAlloc, createOMPAlignedAlloc, createOMPFree, getAddrOfDeclareTargetVar and registerTargetGlobalVariable on the
  device, OffloadEntriesInfoManager::registerDeviceGlobalVarEntryInfo's device branch.

### The files

| File | Lines (Q5's end) | What changed |
|---|---|---|
| `arbace/mlir/llvm/ompb.ae` | 3,901 (3,767) | the cancellation builders and mergeFiniBB's splice; the device's reference pointers and handleDeclareTargetMapVar; getOrCreateInternalVariable's null for a pointer type |
| `arbace/mlir/llvm/omp.ae` | 2,847 (2,657) | omp.cancel, omp.cancellation_point, the cancellable wsloop, task and taskloop; omp.allocate_dir and omp.allocate_free; declare_target globals on the device; the private variables' shared memory and address space cast |
| `arbace/mlir/llvm.ae` | 2,520 (2,515) | the cast ops: a value already of the result type is the result, as IRBuilder's CreateCast returns it (a same address space's addrspacecast) |

### The curve

The omp files, 356 sections. No step lost a section that passed before.

| Commit | Step | omp sections passing |
|---|---|---|
| 0775a130c | Q5's end | 278 |
| 03d707b75 | cancellation: openmp-cancel, openmp-cancellation-point, openmp-barrier-cancel, openmp-cancel-distribute-parallel-loop, openmp-taskloop-cancel, openmp-taskloop-cancellation-point | 284 |
| 024d1c78f | allocate_dir: openmp-allocate-directive #1-#6 | 290 |
| 0bb311f32 | declare target on the device: omptarget-declare-target-{all-device-types-device, llvm-device, llvm-device-2, to-device}; the private variables' device paths | 294 |

omptarget-debug-map-link-loc is translated now too. Its RUN line has no FileCheck, so it is `:no-check-lines` (unchecked),
and llvm-as accepts its output. openmp-target-private-shared-mem now gets past the private variable and refuses at the
device's omp.parallel. Its first kernel, cut out with its own CHECK lines, passes FileCheck by hand: `__kmpc_alloc_shared(i64 4)`,
the call, `__kmpc_free_shared`.

### What each step does

- **Cancellation.**
  - emitCancelationCheckImpl makes the blocks `NAME.split` (or `NAME.cont` at a block's end) and `NAME.cncl`, the check
    `icmp eq flag, 0`, and the branch to the finalization stack's getFiniBB.
  - createBarrier checks for cancellation in a cancellable parallel region.
  - createCancel with an if clause uses SplitBlockAndInsertIfThenElse; its else block holds a cancellation point.
  - FinalizationInfo::mergeFiniBB splices a finalization block that a cancellation made.
  - On the MLIR side, push and pop of the cancel finalization callback are ported for wsloop (no longer refused when
    cancellable), task and taskloop.
- **allocate_dir.** Each variable's size is that of its type: a global's type when the variable is a global's address, an
  array's element count times its element's size, else the store size. It is rounded up to the align clause, or the ABI
  alignment, by an add nuw, a udiv and a mul nuw. Then `__kmpc_aligned_alloc` or `__kmpc_alloc` is called, named
  `..void.addr` after the platform's separator, each call with its own thread id. The allocator is an integer's inttoptr, a
  pointer's cast, or null. omp.allocate_free calls `__kmpc_free` in reverse order on the recorded allocations.
- **declare_target on the device.**
  - A to or enter variable promoted to external loses its dso_local flag.
  - registerTargetGlobalVariable does nothing on the device. Every path ends in a lookup of the host's offload metadata,
    which `omp.host_ir_filepath` would load, and that attribute is refused.
  - A link variable, or any declare target variable under unified shared memory, gets its reference pointer
    `NAME[_FILEID]_decl_tgt_ref_ptr`: weak, `ptr null`, with no initializer on the device. The variable becomes internal.
  - A device_type(host) to or enter variable becomes an external declaration.
  - A map of such a variable takes the reference pointer as its base pointer, on the host too.
  - After createTarget on the device, handleDeclareTargetMapVar expands the constant users of each declare target map. For a
    variable reached through its reference pointer, it puts a load of the pointer before each user in the kernel, at the
    user's debug location.
- **The private variables on the device.** In a shared device context (opInSharedDeviceContext: a generic omp.target on the
  device), a private variable whose block argument needs shared memory (allocaUsesRequireSharedMem) gets
  `__kmpc_alloc_shared` and, after its dealloc region, `__kmpc_free_shared`. Otherwise its alloca is cast to the program's
  address space when the alloca address space differs.

### The controls

Each step has the three controls Q4's have: 9 new, all 113 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| cancellation | openmp-cancel#0 | the cancellation check's branch arms swapped | openmp-cancellation-point#0 |
| allocate_dir | openmp-allocate-directive#5 | omp.allocate_free's variables freed in allocation order | #2 |
| declare target on the device | omptarget-declare-target-all-device-types-device#0 | the reference pointer itself in the link variable's place, no load (on omptarget-declare-target-llvm-device#0) | omptarget-declare-target-to-device#0 |

The private variables' device paths have no control of their own: no section that passes reaches them yet (the one that
does refuses later, at the device's parallel). Their check is the hand FileCheck of that section's first kernel above.

### Measured (2026-12-09T08:13Z, mlir2-Q-translate 9d292e591: 0bb311f32 with mlir2-1208 60981d63b merged)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 642 |
| fail | 6, all `:cross-section-checks` as before |
| unchecked | 8, all `:no-check-lines`: omptarget-debug-map-link-loc#0 is new (its RUN line has no FileCheck) |
| refused | 51: omp 50, rocdl 1 |

**Files: 285.** 238 pass, 47 refused.

**The proofs.**
- Unclassed: 0. The whole run, saved, took 58.8 s under the guard. `--record --judge` recorded it, ran the controls on the
  tree, exited 0, and all 113 controls hold.
- Against 2657292df's record (Q5's): 31 rows differ. 16 sections and 12 files went from refused to pass, 1 section from
  refused to unchecked, and openmp-target-private-shared-mem (section and file) refuses later. None is worse.
- The host's `llvm-as` (23.1.7) accepts all 656 outputs.
- The host's FileCheck (23.1.7) was run by hand on every one of the 642 passing sections, against the pinned file's section,
  and passes all 642. llvmir-debug's sections 1-21 were run with the file's prefixes, `CHECK,RECORDS`, with unused prefixes
  allowed.
- Each step's omp-files run was compared with the step before (no loss), checked by llvm-as, and FileChecked by hand.

**What omp still refuses (50 sections).**
- **Inside a kernel on the device: 28.** These are omp.parallel 8 (openmp-target-private-shared-mem is the eighth now),
  omp.teams 8, wsloop 2, groupprivate 2, simd 1 and alloc_shared_mem 1. There are also a teams reduction on a GPU 5 (with
  five of those above, the 10 of `:gpu-reductions`) and a SPIR-V module's runtime calls 1.
- **O6, omp.canonical_loop and the loop transformations: 10.** These are openmp-cli-canonical_loop, -fuse01, -fuse02,
  -tile01, -tile02, -tile03, -unroll-heuristic01, -unroll-heuristic02, openmp-unroll-partial01 and -partial02.
- **Outlining a region of a function with debug info: 3** (fixupDebugInfoPostExtraction).
- **O4b's rest: 5.** These are a simd loop's if clause 2, its aligned variables 1, task affinity 1 and a taskloop's
  collapse 1.
- **Others: 4.** These are the teams reduction a distribute may capture 1, omp.threadprivate 1, omp.groupprivate on the
  host 1, and the program address space 4 (openmp-target-default-as) 1.

## Q6's second group: O6's loop transformations, and debug info in outlined regions (as built, 2026-12-09)

Queue 633, track Q6, branch `mlir2-Q-translate`, on mlir2-1208 9fa837055 (Q6's first group merged). It ports O6,
omp.canonical_loop and the loop transformations on canonical loop infos, and the 3 sections that outlined an OpenMP region
of a function with a subprogram. Everything is ported at the pin:
- `OpenMPToLLVMIRTranslation.cpp`: convertOmpCanonicalLoopOp, applyTile, applyFuse, applyUnrollHeuristic,
  applyUnrollPartial, and the CLI mapping (mapOmpLoop, lookupOMPLoop, invalidateOmpLoop);
- `OMPIRBuilder.cpp`: tileLoops, fuseLoops, unrollLoopHeuristic, unrollLoopPartial (the metadata path),
  restoreIPandDebugLoc in emitOffloadingArrays and createTargetData, and finalize's adoptDbgRecords of the extractor's
  root branch;
- `CodeExtractor.cpp`: fixupDebugInfoPostExtraction, applyFirstDebugLoc, eraseDebugIntrinsicsWithNonLocalRefs, and the
  replacer call's location in emitReplacerCall;
- `DIBuilder.cpp` (createFunction, createSubroutineType, createAutoVariable, insertDeclare, insertDbgValueIntrinsic,
  finalizeSubprogram), `DebugInfoMetadata.cpp` (DILocalScope::cloneScopeForSubprogram, cloneAndReplaceParentScope),
  `DebugLoc.cpp` (replaceInlinedAtSubprogram), `DebugInfo.cpp` (updateLoopMetadataDebugLocations), and `BasicBlock.cpp`
  (splitBasicBlockBefore).

### The files

| File | Lines (Q6's first group) | What changed |
|---|---|---|
| `arbace/mlir/llvm/ompb.ae` | 4,167 (3,901) | tileLoops, fuseLoops, the unroll metadata, splitBasicBlockBefore; fixupDebugInfoPostExtraction and the extractor's locations; restoreIPandDebugLoc's uses |
| `arbace/mlir/llvm/omp.ae` | 2,923 (2,847) | omp.canonical_loop, omp.tile, omp.fuse, omp.unroll_heuristic, omp.unroll_partial; the CLI mapping |
| `arbace/mlir/llvm/debug.ae` | 702 (653) | the extracted function's subprogram, a scope cloned for it, replaceInlinedAtSubprogram, the recreated variables and labels |
| `arbace/mlir/llvm/cfg.ae` | 354 (345) | restoreIPandDebugLoc |
| `arbace/mlir/llvm.ae` | 2,526 (2,520) | a dbg_label record keeps its label and location as data, as a variable record does |

### The curve

The omp files, 356 sections. No step lost a section that passed before.

| Commit | Step | omp sections passing |
|---|---|---|
| 0bb311f32 | Q6's first group | 294 |
| 53e62e701 | O6: openmp-cli-canonical_loop, -fuse01, -fuse02, -tile01, -tile02, -tile03, -unroll-heuristic01, -unroll-heuristic02, openmp-unroll-partial01, -partial02 | 304 |
| 6b77300b1 | debug info in outlined regions: omptarget-parallel-llvm-debug | 305 |

omptarget-debug-147063 and omptarget-debug-nowait translate now too. Their RUN lines have no FileCheck, so they are
`:no-check-lines` (unchecked). llvm-as accepts both outputs without the "ignoring invalid debug info" warning, so their
debug info verifies, as mlir-translate's verifyModule requires.

### What each step does

- **omp.canonical_loop.** createCanonicalLoop with the trip count, named `omp.loop`, its region converted as
  `omp.loop.region`. When the op defines a CLI (omp.new_cli), its canonical loop info is mapped by that value in the
  function; a transformation looks it up and invalidates it.
- **tile.** tileLoops computes each loop's floor trip count at the outermost preheader: udiv, urem, icmp ne, zext, then
  add nuw. It builds the floor loops and the tile loops (each tile's trip count the full size or the remainder), sinks the
  code between the original headers into the innermost tile body, and sets each original induction variable to
  size * floor + tile. The generatees map to the floors, then the tiles.
- **fuse.** fuseLoops puts `omp.fuse.comp.tc` before the first loop's header. It computes the largest trip count there
  (icmp sgt and select) and builds the fused skeleton. Each body gets `omp.fused.inner.cond` (icmp slt of the fused
  induction variable against its own trip count), and `omp.fused.pre_latch` is made by splitBasicBlockBefore. A looprange
  fuses its range alone: the loops before and after it stay, and the generatees map as the pin maps them.
- **unroll.** unrollLoopHeuristic adds `llvm.loop.unroll.enable`. unrollLoopPartial without an unrolled loop asked for adds
  `llvm.loop.unroll.enable` and, with a factor, `llvm.loop.unroll.count`. Both go through addLoopMetadata, a new distinct
  self-referencing node on the latch's branch.
- **Debug info in an outlined region.** When the outer function has a subprogram, the region is extracted as
  CodeExtractor does it:
  - The root's branch takes the region's first location (applyFirstDebugLoc), and the replacer call takes the branch's.
    Without one, the call gets line 0 of the old subprogram.
  - The new function gets a subprogram of its own: createFunction with its name as name and linkage name, the old one's
    file and unit, line 0, an empty subroutine type, and Definition|Optimized|LocalToUnit. It is distinct, with no scope and
    no retained nodes.
  - Each input's debug records are found (findDbgUsers). One in the new function is located at the input's new value. One
    in the old function is copied into the new entry before its terminator, with its variable and location and an empty
    expression.
  - In the new function, a record located at another function's value is deleted. The other records whose location is
    not inlined get a variable recreated in the new subprogram (createAutoVariable: the scope cloned, no argument number,
    no flags); a label is recreated likewise.
  - Every location of the new function, on its instructions, its records and its loop IDs (property tuples included), is
    moved onto the new subprogram (replaceInlinedAtSubprogram; a lexical block is cloned uniqued, as
    cloneAndReplaceParentScope does).
  - The old function's records located at an instruction that moved are erased.
  - finalize's merge of the extractor's root puts the root branch's records before the entry's terminator
    (adoptDbgRecords). The other instructions keep their records (moveBeforePreserving).
- **restoreIPandDebugLoc.** emitOffloadingArrays and createTargetData restore the point together with the location: at
  the end of a block, the location of the block's last instruction. The port had used a plain restoreIP. A host kernel
  launch inside a parallel region therefore lost its location: the alloca point's terminator has none. The fallback call
  then had no `!dbg`, which the verifier rejects ("inlinable function call in a function with debug info must have a !dbg
  location").

Two records of one input in the outer function are refused: findDbgUsers gives them in reverse creation order, which the
port does not keep. No section has such a pair.

### The controls

Each step has the three controls Q4's have: 12 new, all 125 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| canonical_loop and unroll | openmp-unroll-partial02#0 | unrollLoopPartial's llvm.loop.unroll.count left out (on openmp-unroll-partial01#0) | openmp-cli-unroll-heuristic01#0's, on partial01#0 |
| tile | openmp-cli-tile02#0 | the floor trip count's add without nuw (on openmp-cli-tile01#0) | openmp-cli-tile02#0's, on tile01#0 |
| fuse | openmp-cli-fuse02#0 | the inner conditions by icmp sle (on openmp-cli-fuse01#0) | openmp-cli-fuse02#0's, on fuse01#0 |
| debug info in an outlined region | omptarget-parallel-llvm-debug#0 | the recreated variable put in the old subprogram | omptarget-debug-var-2#0's |

### Measured (2026-12-09T08:46Z, mlir2-Q-translate 4876cef8f: on mlir2-1208 9fa837055 merged at 7cb4365e4)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 653 |
| fail | 6, all `:cross-section-checks` as before |
| unchecked | 10, all `:no-check-lines`: omptarget-debug-147063#0 and omptarget-debug-nowait#0 are new |
| refused | 38: omp 37, rocdl 1 |

**Files: 285.** 251 pass, 34 refused.

**The proofs.**
- Unclassed: 0. The whole run, saved, took 60.6 s under the guard. `--record --judge` recorded it, ran the controls on the
  tree, exited 0, and all 125 controls hold.
- Against a6eb68850's record (Q6's first group): 26 rows differ. 11 sections and 13 files went from refused to pass, and 2
  sections from refused to unchecked. None is worse. Every output produced by both runs is byte for byte the same.
- The host's `llvm-as` (23.1.7) accepts all 669 outputs.
- The host's FileCheck (23.1.7) was run by hand on every one of the 653 passing sections, against the pinned file's section,
  and passes all 653. llvmir-debug's sections 1-21 were run with the file's prefixes, `CHECK,RECORDS`, with unused prefixes
  allowed.

**What omp still refuses (37 sections).**
- **Inside a kernel on the device: 28.** These are omp.parallel 8, omp.teams 8, wsloop 2, groupprivate 2, simd 1 and
  alloc_shared_mem 1. There are also a teams reduction on a GPU 5 (with five of those above, the 10 of `:gpu-reductions`)
  and a SPIR-V module's runtime calls 1.
- **O4b's rest: 5.** These are a simd loop's if clause 2, its aligned variables 1, task affinity 1 and a taskloop's
  collapse 1.
- **Others: 4.** These are the teams reduction a distribute may capture 1, omp.threadprivate 1, omp.groupprivate on the
  host 1, and the program address space 4 (openmp-target-default-as) 1.

## Q7: the kernels' regions on the device (as built, 2026-12-09)

Queue 633, track Q7, branch `mlir2-Q-translate`, on mlir2-1208 392fa9a8a (Q6's second group merged). It ports the
OpenMP constructs inside a kernel on the target device: omp.parallel, omp.teams, omp.wsloop, omp.distribute, omp.simd and
the atomics. Everything is ported at the pin:
- `OpenMPToLLVMIRTranslation.cpp`: convertOperation's check for a host operation in device code ("unsupported host op
  found in device"), extractAtomicControlFlags, and convertOmpWsloop's no-loop kernel (`spmd_no_loop`);
- `mlir/lib/Dialect/OpenMP/Utils/Utils.cpp`: opInSharedDeviceContext, in full (the nearest omp.target and omp.parallel
  among the parents, else the function's declare target device type);
- `OMPIRBuilder.cpp`: createParallel's device path, targetParallelCallback (`__kmpc_parallel_60`),
  createTargetParallelWrapper, the DeviceSharedMem outline info, getTargetKernelExecMode and isGenericKernel,
  applyWorkshareLoopTarget, workshareLoopTargetCallback, createTargetLoopWorkshareCall, getKmpcForStaticLoopForType,
  createTeams' and createDistribute's device paths, emitAtomicUpdate's AMDGPU metadata, and
  OffloadEntriesInfoManager::registerTargetRegionEntryInfo on the device;
- `CodeExtractor.cpp`: the argument struct in address space 0 (ArgsInZeroAddressSpace) and isAlignmentPreservedForAddrCast;
- `Value.cpp`: the walk of stripPointerCasts; `LLVMContext.cpp`: getMDKindID's registration order.

### The files

| File | Lines (Q6's second group) | What changed |
|---|---|---|
| `arbace/mlir/llvm/ompb.ae` | 4,448 (4,167) | the device's parallel, workshare loops, teams and distribute; the extractor's struct in address space 0 and shared memory; the atomics' AMDGPU metadata; no target region entry on the device |
| `arbace/mlir/llvm/omp.ae` | 2,987 (2,923) | the ops ported on the device, the host-op check, opInSharedDeviceContext, the atomic control flags, the no-loop kernel |
| `arbace/mlir/llvm.ae` | 2,533 (2,526) | the function op being converted (`*func-op*`), register-md-kind! |
| `arbace/mlir/llvm/writer.ae` | 446 (441) | the registered metadata kinds ranked after the fixed ones, in their order |

### The curve

The omp files, 358 sections. No step lost a section that passed before.

| Commit | Step | omp sections passing |
|---|---|---|
| d79fb1f92 | Q6's second group | 307 |
| 9b73d3bad | omp.parallel in a kernel: omptarget-parallel-llvm, openmp-private-allloca-hoisting, openmp-target-spmd-num-threads-i64 | 310 |
| 6484056c4 | omp.wsloop in a kernel: omptarget-wsloop, -wsloop-collapsed, -parallel-wsloop | 313 |
| 3494cd87c | omp.teams and omp.distribute in a kernel: omptarget-teams-llvm, -debug-loop-loc, -private-llvm, -memcpy-align-metadata, openmp-target-launch-device | 318 |
| e6b3ae377 | omp.simd and the atomics in a kernel: openmp-target-simd-on_device, omptarget-atomic-update-control-options, -capture-control-options | 321 |

### What each step does

- **The host-op check.** On the device, an operation other than omp.target, omp.map.info, a terminator or omp.yield
  fails with "unsupported host op found in device" when isHostDeviceOp holds for it. The operations the port does not take
  on the device yet are still refused (O5).
- **omp.parallel in a kernel.** createParallel always takes the thread ID on the device and pushes no thread count.
  The thread ID and zero addresses are cast to address space 0 after their allocas (`tid.addr.ascast`) when allocas live in
  another space. If the kernel is generic (no `__kmpc_target_init` in its entry, or an execution mode with the generic bit),
  the region's shared values use device shared memory: the argument struct and the `.reloaded` values go through
  `__kmpc_alloc_shared`, and are freed at the region's deallocation blocks. After the outlining, targetParallelCallback
  puts the `[N x ptr]` argument array at the outer alloca point, then calls `__kmpc_parallel_60` with its 10 arguments. The
  wrapper `NAME.wrapper` (i16 zeroext, i32) is built by createTargetParallelWrapper. The outlined function's argument
  struct is a `ptr` in address space 0 (ArgsInZeroAddressSpace), and the struct's alloca is cast to it
  (`structArg.ascast`).
- **omp.wsloop in a kernel.** applyWorkshareLoopTarget splits the latch (`omp.prelatch`) and outlines the body. Its
  counter is a fresh alloca loaded at the preheader, replacing the induction variable in the region. Then
  workshareLoopTargetCallback splices the replacer's setup into the preheader and branches it to the exit. It deletes the
  loop's blocks from the header, erases the call, and calls `__kmpc_{for,distribute,distribute_for}_static_loop_{4u,8u}`.
  Except for distribute, the call passes the thread count (`omp_get_num_threads`, `num.threads.cast`). A distribute-for
  passes the no-loop flag of a `spmd_no_loop` kernel when the loop is the kernel's captured one.
- **omp.teams and omp.distribute in a kernel.** createTeams on the device pushes no team count and adds no post-outline
  step: the fake global and thread ID allocas stay, and the outlined function is called directly. createDistribute on the
  device outlines its region (the outer alloca block, the region's deallocation blocks).
- **No target region entry on the device.** On the device, registerTargetRegionEntryInfo returns at once for an entry that
  the host's offload metadata did not initialize. That metadata comes only from omp.host_ir_filepath, which is refused. So
  a device module has no `omp_offload.info`, no offloading entry, and its kernels lack createOffloadEntry's attributes
  (`kernel`, `uniform-work-group-size`, `mustprogress`). openmp-target-launch-device's CHECK lines name the kernel's
  attribute group exactly, without them. The place's count is not incremented on the device either.
- **The extractor's `!align` on AMDGPU.** An input's alignment is taken after stripPointerCasts (its bitcasts,
  addrspacecasts and all-zero GEPs), because AMDGPU's casts keep it (isAlignmentPreservedForAddrCast).
  omptarget-memcpy-align-metadata names those values.
- **omp.simd and the atomics in a kernel.** Neither has a device path in the builder. An atomic update's or capture's
  atomicrmw on AMDGPU carries the atomic control's metadata, each an empty node: `amdgpu.ignore.denormal.mode` when asked,
  `amdgpu.no.fine.grained.memory` and `amdgpu.no.remote.memory` unless fine-grained or remote memory is asked. These kinds
  are not fixed: LLVMContext numbers them as they are first set, and an instruction's attachments print in their IDs' order.
  The module now records them in that order (`register-md-kind!`), and the writer ranks them after the fixed kinds.

### The controls

One step's three, as Q4's: 3 new, all 128 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| the device's workshare loops | omptarget-parallel-wsloop#0 | createTargetLoopWorkshareCall's thread count passed as 0 (on omptarget-wsloop#0) | omptarget-teams-llvm#0's, on omptarget-wsloop#0 |

### Measured (2026-12-09T09:16Z, mlir2-Q-translate aac188101: 62823bd12 with mlir2-1208 392fa9a8a merged)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 667 |
| fail | 6, all `:cross-section-checks` as before |
| unchecked | 10, all `:no-check-lines` as before |
| refused | 24: omp 23, rocdl 1 |

**Files: 285.** 265 pass, 20 refused.

**The proofs.**
- Unclassed: 0. The whole run, saved, took 67.3 s under the guard. `--record --judge` recorded it, ran the controls on the
  tree, exited 0, and all 128 controls hold.
- Against the base head's whole run (392fa9a8a's tree, saved the same way): 38 rows differ. 14 sections and 14 files went
  from refused to pass, and 5 sections and 5 files are refused for another reason further on. None is worse.
- Of the 669 outputs both runs produced, 656 are byte for byte the same. The other 13 are device modules. Each differs
  only in what the pin's device leaves out: the offloading entries, `omp_offload.info`, `llvm.offloading.symbols`, and the
  kernel's `kernel`, `uniform-work-group-size` and `mustprogress`. With those taken out and the metadata renumbered, each
  is the same.
- The host's `llvm-as` (23.1.7) accepts all 683 outputs without a warning.
- The host's FileCheck (23.1.7) was run by hand on every one of the 667 passing sections, against the pinned file's
  section (or the whole file when its RUN line does not split it), and passes all 667. llvmir-debug's sections 1-21 were
  run with the file's prefixes, `CHECK,RECORDS`, with unused prefixes allowed.

**What omp still refuses (23 sections).**
- **The GPU reductions: 10** (`:gpu-reductions`). 5 reach createReductionsGPU. 3 stop before it, at a reduction
  variable's addrspacecast. 2 stop at the teams reduction a distribute may capture.
- **Other device work: 4.** These are omp.groupprivate on the device 2, omp.alloc_shared_mem 1 and a SPIR-V module's
  runtime calls 1.
- **O4b's rest: 5.** These are a simd loop's if clause 2, its aligned variables 1, task affinity 1 and a taskloop's
  collapse 1.
- **Others: 4.** These are the teams reduction a distribute may capture on the host 1, omp.threadprivate 1,
  omp.groupprivate on the host 1, and the program address space 4 (openmp-target-default-as) 1.

## Q7's second step: the GPU reductions, shared memory and groupprivate on the device (as built, 2026-12-09)

Queue 633, track Q7, branch `mlir2-Q-translate`, on mlir2-1208 063184d1c (392fa9a8a with next 60510e7a9) merged at f3604e291.
It ports the reductions of a kernel on a GPU, the 10 sections of `:gpu-reductions`, which is gone, then omp.alloc_shared_mem,
omp.free_shared_mem and omp.groupprivate on the device. Everything is ported at the pin:
- `OMPIRBuilder.cpp`: createReductionsGPU and its helpers, 3102-4891: getGPUThreadID, getGPUWarpSize, getNVPTXWarpID and
  getNVPTXLaneID, castValueToType, createRuntimeShuffleFunction, shuffleAndStore, emitReductionListCopy,
  emitInterWarpCopyFunction, emitShuffleAndReduceFunction, generateReductionDescriptor and createReductionDescriptorCopy,
  emitListToGlobalCopyFunction, emitGlobalToListCopyFunction, emitGlobalToListReduceFunction, createReductionFunction and
  createReductionsGPU itself (emitListToGlobalReduceFunction, 4050, is not called at the pin); getGridValue (181) for the
  warp size; finalize's EmitLLVMUsedMetaInfo (the transfer medium in a second `llvm.compiler.used`);
- `OpenMPToLLVMIRTranslation.cpp`: allocReductionVars' and initReductionVars' shared-memory and cast private copies,
  collectReductionInfo's data pointer generator (`omp.data_ptr_ptr.body`), allocated type and by-ref element type,
  createReductionsAndCleanup's createOMPFreeShared, getDistributeCapturingTeamsReduction (2339) with convertOmpTeams' and
  convertOmpDistribute's halves, getReductionDataSize (8250) with getTypeByteSize;
- `mlir/lib/Interfaces/DataLayoutInterfaces.cpp` and `LLVMTypes.cpp`: the sizes and ABI alignments of integers, floats,
  pointers, arrays and literal structs under a module's `dlti.dl_spec` (`arbace.mlir.llvm/mlir-type-size`);
- `AsmWriter.cpp`: printLLVMNameWithoutPrefix's quotes for a name with a `$`;
- `OpenMPToLLVMIRTranslation.cpp` again: getAllocationSize (9203), convertAllocSharedMemOp, convertFreeSharedMemOp and
  convertOmpGroupprivate (9270, 9431, 9443); `OMPIRBuilder.cpp`: createOMPAllocShared and createOMPFreeShared of a size (8084,
  8105).

### The files

| File | Lines (Q7's first step) | What changed |
|---|---|---|
| `arbace/mlir/llvm/ompb.ae` | 5,059 (4,448) | createReductionsGPU and its helpers; createReductions split into the host's and the GPU's; finalize's `llvm.compiler.used`; the device's argument struct freed at the region's exit; the shared allocations of a size |
| `arbace/mlir/llvm/omp.ae` | 3,114 (2,987) | the shared and cast reduction variables, the by-ref fields, createOMPFreeShared after the cleanup, the distribute's capture of a teams reduction, getReductionDataSize; opInSharedDeviceContext of an op that is not the innermost; alloc_shared_mem, free_shared_mem and groupprivate |
| `arbace/mlir/llvm.ae` | 2,583 (2,533) | `mlir-type-size`, MLIR's DataLayout queries |
| `arbace/mlir/llvm/writer.ae` | 473 (446) | `$` names quoted |

### The curve

The omp files, 358 sections. No step lost a section that passed before.

| Commit | Step | omp sections passing |
|---|---|---|
| e6b3ae377 | Q7's first step | 321 |
| a411a4501 | the GPU reductions: the 10 of `:gpu-reductions`, openmp-teams-distribute-reduction on the host | 332 |
| 8fb2c9491 | alloc_shared_mem, free_shared_mem and groupprivate on the device: omptarget-device-shared-mem, omptarget-groupprivate, openmp-llvm#113 | 335 |

### What it does

- **The dispatch.** createReductions hands a GPU's reductions to createReductionsGPU (`create-reductions-gpu!`) and the host's
  to the port Q4 made (`create-reductions-host!`). A function with debug info is still refused there: the reduction
  function's debug locations are not ported.
- **The private copies.** In a shared device context (opInSharedDeviceContext of the reduction's op: for a teams reduction
  that a distribute captures, the teams op, asked with only its own parents) a by-value copy is `__kmpc_alloc_shared`, freed
  after the cleanup by `__kmpc_free_shared` of the decl's type. Otherwise it is an alloca cast to `ptr`, unnamed. An alloc
  region's yield is cast likewise (castPhi), and that cast is what the deferred store and the block argument get. A by-ref copy
  without an alloc region is `__kmpc_alloc_shared` or a plain alloca, not cast.
- **createReductionsGPU.** The finalize block (`reduce.finalize`), the reduction function
  (`NAME_omp$reduction$reduction_func`, its allocas hoisted), the `.omp.reduction.red_list`, the shuffle-and-reduce and
  inter-warp copy functions. A parallel's or loop's reduction calls `__kmpc_nvptx_parallel_reduce_nowait_v2`. A teams
  reduction builds `struct._globalized_locals_ty`, the list-to-global copy, global-to-list copy and global-to-list reduce
  functions, the per-thread scratch and list, and calls `__kmpc_gpu_xteam_reduce_nowait`. Its result compared with 1 leads to
  `.omp.reduction.then`, where the combiners run on `red.value.I` and `red.private.valueI`. The warp size is 64 on AMDGPU
  when the function's target features hold `+wavefrontsize64`, else 32. The transfer medium,
  `__openmp_nvptx_data_transfer_temporary_storage`, is a weak `[N x i32]` in address space 3.
- **The distribute's capture.** A teams reduction whose block arguments are used only inside the teams' one omp.distribute is
  allocated, initialized and created by that distribute, around createDistribute, with the teams' clause. A debug use of
  those arguments, which the pin erases then, is refused.
- **getReductionDataSize.** The kernel environment's last field: the MLIR data layout's size of a literal struct of the decls'
  types (the by-ref element type when set), when the captured op is or is inside a teams with reductions on a GPU.
  omptarget-multi-reduction's 24 and the array descriptor's 16 come from it.
- **alloc_shared_mem and free_shared_mem.** getAllocationSize: the element type's store size aligned to `align` (else its ABI
  alignment), an i64 constant, times the array size zero-extended to i64. Then `__kmpc_alloc_shared` of it (its return aligned
  8), or `__kmpc_free_shared` of the pointer and it.
- **groupprivate.** The symbol must name an llvm.mlir.global. device_type (any when absent) decides the allocation: any on
  both sides, host on the host, nohost on the device. Allocated on the device, it is a new internal global of the global's
  type and name, renamed as LLVM renames (`global_any.1`), poison, in address space 3 (AMDGCN's LOCAL_ADDRESS, NVPTX's
  ADDRESS_SPACE_SHARED; another target is the pin's error). Otherwise the op is the original global. On the host the pin's
  allocation only warns (emitWarning) and uses the original. The tool prints no warnings, so that case is refused
  (openmp-llvm#114).

### Three finds

- **OuterDeallocBBs is always empty at the pin.** createParallel, createTaskloop, createTask and createDistribute fill it with
  `OI->OuterDeallocBBs.reserve(N); copy(OuterDeallocBlocks, OI->OuterDeallocBBs.end());` (OMPIRBuilder.cpp:1942-1943,
  2352-2353, 2705-2706, 11776-11777). `llvm::copy` is `std::copy` to the iterator it is given. Writing past `end()` into the
  reserved space leaves the size 0. So DeviceSharedMemOutlineInfo always gives the extractor `{ExitBB}`, and
  `__kmpc_free_shared` of the argument struct lands in the region's exit block right after the call. The port had freed it at
  the outer deallocation blocks, and that is what made omptarget-device-shared-memory's distribute look like a region with
  outputs. Four outputs moved their free (omptarget-parallel-llvm, openmp-private-allloca-hoisting, the two atomic control
  options); their CHECK lines take either place. The `.reloaded` values still use the parameter, which is not empty.
- **`$` in a name is quoted.** repr/llvm's printer, like LLVM's grammar, takes `$` in a plain name. AsmWriter quotes any name
  with a character outside letters, digits, `-`, `.` and `_`. omptarget-multi-block-reduction and allocatable_gpu_reduction
  check `@"{{.*}}$reduction$reduction_func"`. The writer quotes those names in an item's text, outside quoted strings
  (`asm-quote-names`); repr/llvm is unchanged.
- **The second `llvm.compiler.used`.** A kernel's exec mode already made one, so finalize's appending global for the transfer
  medium is named `llvm.compiler.used.1`, as LLVM's symbol table names it.

### The controls

Two steps' three: 6 new, all 134 controls of the check hold.

| Step | Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|---|
| the GPU reductions | omptarget-multi-reduction#0 | createReductionsGPU's runtime result compared with 0, not 1 (on omptarget-teams-distribute-reduction#0) | omptarget-multi-reduction#0's, on omptarget-teams-reduction#0 |
| shared memory and groupprivate | omptarget-device-shared-mem#0 | convertOmpGroupprivate's shared global in address space 0, not 3 (on omptarget-groupprivate#0) | openmp-llvm#113's, on omptarget-groupprivate#0 |

Both broken subjects were also translated by hand under `*broken* #{:omp}`. The host's FileCheck stops at the intended lines,
`icmp eq i32 %[[MASTER]], 1` and `@[[SHARED_ANY:global_any.*]] = internal addrspace(3) global i32 poison`. The foreign pair
stops at openmp-llvm#113's first line, `@any = internal global i32 undef`.

### Measured (2026-12-09T10:10Z, mlir2-Q-translate 8fb2c9491: f3604e291 with the two steps)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 681 |
| fail | 6, all `:cross-section-checks` as before |
| unchecked | 10, all `:no-check-lines` as before |
| refused | 10: omp 9, rocdl 1 |

**Files: 285.** 277 pass, 8 refused.

**The proofs.**
- Unclassed: 0. The whole run at 8fb2c9491, saved, took 59.7 s under the guard. `--record --judge` recorded it, ran the
  controls on the tree, exited 0, and all 134 controls hold.
- The GPU reductions' step, against Q7's first step's whole run: 21 rows differ. 11 sections and 10 files went from refused
  to pass: the 10 of `:gpu-reductions` and openmp-teams-distribute-reduction on the host. None is worse. Of the 683 outputs
  both runs produced, 679 are byte for byte the same. The other 4 differ only in where the argument struct's
  `__kmpc_free_shared` stands (the first find above). That run was made before the broken control's hook was added, which
  changes nothing unless `*broken*` holds `:omp`: a run of the omp files after it was byte for byte the same.
- The second part, against the GPU reductions' whole run: 6 rows differ. 3 sections and 2 files went from refused to pass
  (omptarget-device-shared-mem, omptarget-groupprivate, openmp-llvm#113), and openmp-llvm#114 is refused for its warning
  rather than as an operation not ported. None is worse. All 694 outputs of that run are byte for byte the same.
- The omp files alone, with the final code: 335 of 358 pass (321 before Q7's second step).
- The host's `llvm-as` (23.1.7) accepts all 697 outputs without a warning.
- The host's FileCheck (23.1.7) was run by hand on every one of the 681 passing sections, with the first RUN line's
  prefixes and unused prefixes allowed, as the judge does, and passes all 681. omptarget-teams-distribute-reduction-array-
  descriptor's two outputs were also checked together against the whole file with lit's FILECHECK_OPTS (`--allow-unused-
  prefixes=false`), and pass.

**What omp still refuses (9 sections).**
- **A SPIR-V module's runtime calls: 1** (omptarget-runtimecc).
- **O4b's rest: 5.** These are a simd loop's if clause 2, its aligned variables 1, task affinity 1 and a taskloop's
  collapse 1.
- **Others: 3.** These are omp.threadprivate 1, groupprivate on the host (its warning) 1, and the program address space 4
  (openmp-target-default-as) 1.

## Q7's third step: mlir-translate's warnings (as built, 2026-12-09)

Queue 633, track Q7, branch `mlir2-Q-translate`, 76e96561b on 4af1ad63a. The coordinator's correction: where the pin warns
and goes on translating, the port does too, prints the warning as mlir-translate prints it, and the section is judged on its
CHECK lines. A tool that prints no warnings is a gap, not a reason to refuse. Groupprivate on the host (openmp-llvm#114) was
the one refusal of that kind; the other warnings of the export path were not refused but silent, and print now too.

### The pieces

- **The channel.** `arbace.mlir.llvm/*diagnostics*` holds a chunk's diagnostics in the order emitted, and `emit-warning!` is
  Operation::emitWarning (Operation.cpp:276): a warning at the op's location, `op-loc`. `translate-chunk` binds it and
  returns them as `:diags`, with the chunk's forms.
- **The handler.** `arbace.mlir.llvm.tool` prints them as MlirTranslateMain's SourceMgrDiagnosticHandler does
  (Diagnostics.cpp:445-586). The chunk is a buffer of its own. With `-split-input-file` it is named
  `within split at FILE:LINE offset `, LINE the chunk's first line in the file (ToolUtilities.cpp:84-87), and its locations
  are the chunk's lines. Without, it is the input's name. The location shown is findInstanceOf<FileLineColLoc>, the first file
  location of the location's walk in pre-order. When its buffer is known (the chunk's, or another file read as AddIncludeFile
  reads it), SourceMgr::PrintMessage writes `NAME:LINE:COL: warning: MSG`, the source line and the caret, through
  `arbace.filecheck.sm`. Else it writes `NAME:LINE:COL: warning: MSG` alone. With no file location it writes `<unknown>:0:`
  and the location. A call site's callers follow as `called from` notes, at most 10.
- **The op.** printOpOnDiagnostic is on (no `-verify-diagnostics`), so the warning carries the note `see current operation: `
  at the op's own location. A note at the location just shown gets no source line. The op is printed as Diagnostic::appendOp
  prints a warning's: Operation::print with useLocalScope and elideLargeElementsAttrs (16), in the custom form, without
  locations, a newline before it when it takes several lines. useLocalScope numbers from the nearest IsolatedFromAbove
  ancestor, the op included (AsmPrinter.cpp's findParent), so an op in a function is numbered as in its function
  (`op-diag-text`: the chunk's forms with their aliases resolved, the op found by its name and position, repr/mlir's
  `rename` on the ancestor, its printer on the op).
- **The near misses.** splitAndProcessBuffer's warning, `near miss with file split marker`, at the original buffer, before
  any chunk. The port split the same way but printed nothing.
- **A reader's error** is printed at its own location with its source line. It was always printed at 1:1:
  `translate-chunk` read the line and column from the message, not the exception's data.

### The warnings of the export path

The pin's export path warns in four places. Each now warns and goes on.

| Where | The pin | The port before |
|---|---|---|
| convertOmpGroupprivate (OpenMPToLLVMIRTranslation.cpp:9500-9504) | allocated on the host: `groupprivate directive is currently ignored on the host, using original global`, the original global | refused (openmp-llvm#114) |
| checkHint (362-365, for the five atomics, 512-515) | a hint other than 0: `hint clause discarded` | silent |
| setTBAAMetadata (ModuleTranslation.cpp:2261-2265) | more than one tag: `TBAA access tags were not translated, because LLVM IR only supports a single tag per instruction`, no attachment | silent |
| translateConstantOp (PtrToLLVMIRTranslation.cpp:327-339) | an APInt wider than the pointer: `Truncating address value to fit pointer size`, then truncated | refused when the value did not fit, silent otherwise |

The pointer's APInt has the width the parser gives it (Parser.cpp:324-357, StringRef.cpp:502-590): 4 bits a significant digit
in its radix (16 after `0x`, else 10), 64 for zero, one bit more when the top bit is set, negated afterwards when the value is
negative. The forms keep the value, not its spelling, so the port computes both radixes. It refuses only when they disagree on
the value or the warning, as for 10^16 to 2^63 - 1 on a 64-bit pointer, which warns when written in decimal and not in hex.
A negative address, refused before, is now zero-extended from that width, as the pin does.

Run by hand (`bin/repr-mlir translate`, `.tmp/q8/w1` and `.tmp/q8/w2`): openmp-llvm#114 prints, for device_type(any) and
(host), but not (nohost),

```
.../ol114.mlir:8:8: warning: groupprivate directive is currently ignored on the host, using original global
  %2 = omp.groupprivate @any1 device_type(any) : !llvm.ptr
       ^
.../ol114.mlir:8:8: note: see current operation: %1 = omp.groupprivate @any1 device_type (any) : !llvm.ptr
```

A split file with one site of each warning printed the near miss at the original buffer, then each warning at its chunk's
`within split at FILE:LINE offset :L:C`. omp.atomic.update's note took several lines, after a newline, its region's block
argument numbered on from its function's (`^bb0(%arg3: i32):`).

### The controls

| Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|
| openmp-llvm#114 | convertOmpGroupprivate on the host given a new global (as on the device, address space 0), not the original | openmp-llvm#113's, on openmp-llvm#114 |

The broken subject was translated by hand under `*broken* #{:omp}`: the stores go to `@any1.1` and `@host1.2`, and FileCheck
stops at `store i32 1, ptr @any1, align 4`. The foreign pair stops at openmp-llvm#113's first line,
`@any = internal global i32 undef`.

### Measured (2026-12-09T10:34Z, mlir2-Q-translate 76e96561b's tree)

- Sections 707: 682 pass, 10 unchecked, 9 refused (omp 8, rocdl 1), 6 fail (`:cross-section-checks`). Files 285: 277 pass,
  8 refused. Unclassed: 0. The whole run, saved, took 127.7 s under the guard; `--record --judge` recorded it, ran the
  controls on the tree and exited 0; all 137 controls hold.
- Against the second step's whole run: one row differs, openmp-llvm#114, refused to pass. All 697 outputs of that run are byte
  for byte the same; the run made 698.
- The host's `llvm-as` (23.1.7) accepts all 698 outputs without a warning. The host's FileCheck (23.1.7), by hand on every one
  of the 682 passing sections with the first RUN line's prefixes and unused prefixes allowed, passes all 682.

### Seen on the way, outside the level

Three files of Target/LLVMIR check mlir-translate's stderr with their output (`2>&1 | FileCheck`): omptarget-nowait-llvm,
omptarget-nowait and omptargetdata-nowait-llvm. The level leaves them out (a RUN line with a redirection). Run by hand, none
prints a diagnostic, so stderr is no obstacle now. The first two fail on the order of the named struct types
(`%struct.kmp_task_ompbuilder_t` is checked after `%struct.task_with_privates`), and the third is refused (a nowait target
data construct, emitTargetTask). Taking them into the level is left to the coordinator.

## Q7's fourth step: the omp refusals left (as built, 2026-12-09)

Queue 633, track Q7, branch `mlir2-Q-translate`, 6ef16483e on f3f24b343 (mlir2-1208 8faf00ae2 merged). The coordinator's list,
in its order: O4b's five (simd's if clause twice, simd's aligned variables, task affinity, taskloop collapse), then
threadprivate, the program address space 4 (openmp-target-default-as) and SPIR-V's runtime calls. All eight sections pass
now. The level refuses one section, rocdl.mlir#0 (`:other-dialects`).

### What each piece does

- **simd's aligned variables** (convertOmpSimd, OpenMPToLLVMIRTranslation.cpp:4899-4925; applySimd, OMPIRBuilder.cpp:7289-7330).
  For each aligned variable whose alignment is a power of 2 (APInt::isPowerOf2 of the I64Attr, its 64 bits unsigned), an
  unnamed `load ptr` of the variable is placed at the end of the block the builder was in, before the region is converted.
  applySimd then puts `call void @llvm.assume(i1 true) [ "align"(ptr %load, i64 N) ]` right after each load, in the
  MapVector's order (CreateAlignmentAssumption: the operand bundle, the alignment as given, i64). Another alignment (257 in
  openmp-simd-aligned) gives neither load nor assumption.
- **simd's if clause** (createIfVersion, OMPIRBuilder.cpp:7184-7259, and the rest of applySimd). The loop's blocks are taken
  as LoopInfo had them before the versioning, in Loop::getBlocks' order (`loop-rpo`: the header, then the reverse post-order
  of a walk from it). The body is split before its first non-phi by `br i1 %if, label %simd.if.then, label %simd.if.else`.
  The rest of the body goes into simd.if.then (spliceBB, its successors' phis retargeted). simd.if.else is made before the
  exit. The then block and the loop's blocks, less the preheader, latch, header, condition and body, are cloned before the
  exit (CloneBasicBlock: each block named as its original and made unique, then its instructions in order; the then block's
  clone renamed simd.if.else, hence simd.if.then4 and simd.if.else5 in openmp-composite-simd-if). Their uses are remapped,
  and simd.if.else branches to the first clone at the split's location. The latch is split before its start as
  simd.pre_latch (splitBasicBlockBefore: each predecessor's branch in the latch's use order, its phis). The access group goes
  on the original blocks and the then block only, not on the clones. The loop's metadata is llvm.loop.parallel_accesses
  alone: no vectorize.enable and no width. A block with debug records or phis among the clones is refused.
  One find on the way: taken after the split, the order put the then block's clone after the region's, and llvm-as said
  `Instruction does not dominate all uses`. LoopInfo's order is the one from before.
- **task affinity** (buildAffinityData, storeAffinityEntry and fillAffinityLocators, OpenMPToLLVMIRTranslation.cpp:2744-2985;
  createTask's registration, OMPIRBuilder.cpp:2797-2802). The list `omp.affinity_list` is an alloca of
  kmp_task_affinity_info, `{intptr, intptr, i32}`, with an i64 count, at the allocation point (the count is a constant). After
  the firstprivate copies, each entry `omp.affinity.entry` (an in-bounds GEP by its index) gets the address as intptr, the
  length zero-extended and the flags 0. The count is folded to `i32 N`, and the list is cast to address space 0 when it is in
  another. `__kmpc_omp_reg_task_with_affinity(ident, gtid, task, count, list)` follows __kmpc_omp_task_alloc. omp.affinity_entry
  translates to nothing; its results are noted for the task. The iterated affinities (omp.iterator) stay refused.
- **taskloop collapse** (computeTaskloopBounds, OpenMPToLLVMIRTranslation.cpp:3451-3560; createTaskloop's collapsed iv,
  OMPIRBuilder.cpp:2587-2610). With collapse_num_loops > 1, lb and step are 1. ub is the product of the collapsed loops' trip
  counts, each `|(lb < ub ? ub - (lb - 1) : lb - (ub - 1))|` divided by the step and rounded up by its remainder, all at the
  builder. The builder is IRBuilder<TargetFolder>: the constants fold, abs included (ConstantFoldIntrinsic). But
  CreateBinaryIntrinsic declares `llvm.abs.i32` before folding, so the output keeps an unused declaration, as the pin's does.
  In the task, `iv + (lb - 1)` is computed at the collapsed body's first insertion point, and the iv's urem and udiv users take
  it. The trip count is the uncollapsed case's. openmp-taskloop-collapse's six functions pass, with ub 50, 200, 55, 20, 28 and
  30.
- **threadprivate** (convertOmpThreadprivate, OpenMPToLLVMIRTranslation.cpp:6002-6036; createCachedThreadPrivate,
  OMPIRBuilder.cpp:8208-8226). The symbol's address must be an llvm.mlir.addressof, through one llvm.addrspacecast; otherwise
  the error is `Addressing symbol not found`. The global's store size is taken. Then the ident, the thread id, the cache
  `NAME.cache` (getOrCreateInternalVariable: common, `ptr null`, align 8) and `__kmpc_threadprivate_cached(ident, gtid, @NAME,
  i64 SIZE, @NAME.cache)`, under an InsertPointGuard. The result is the call.
- **SPIR-V's runtime calls** (ModuleTranslation.cpp:2456-2459's setRuntimeCC; OMPIRBuilder.cpp:762, 846, 3443, 3704, 4405,
  8487; OMPGridValues.h's SPIRVGridValues). On a SPIR-V triple (Triple::isSPIRV), `runtime-cc` is spir_func, and it goes on
  three things. First, every runtime declaration made. Second, the calls createRuntimeFunctionCall makes (`runtime-call!`).
  Third, the reduction, shuffle-and-reduce and inter-warp copy functions. The pin's other runtime calls are a plain
  IRBuilder::CreateCall and keep C (`runtime-call-plain!`): OMPIRBuilder's taskloop (__kmpc_taskgroup, __kmpc_omp_task_alloc,
  __kmpc_taskloop, __kmpc_end_taskgroup), __kmpc_aligned_alloc, __kmpc_alloc_shared, __kmpc_free_shared and
  __kmpc_get_shared_variables, and MLIR's task reduction calls (__kmpc_taskred_init, __kmpc_taskred_modifier_init,
  __kmpc_task_reduction_modifier_fini, __kmpc_task_reduction_get_th_data twice) and the taskloop's taskgroup pair. Every site
  was checked against the pin. The kernel takes spir_kernel. SPIRVGridValues gives a warp of 64 and a default work group of
  256. As on NVPTX, the kernel's thread bounds are `nvvm.maxntid` (writeThreadBoundsForKernel's else).
- **The program address space** (Function::Create; AsmWriter's printFunction and maybePrintCallAddrSpace). Every function's
  constant is in the data layout's program address space: `fn-ptr-type` and `fn-global`, for the module's functions, the
  intrinsics, getOrInsertFunction, add-function! and the OpenMP builder's 33 sites. The runtime table's `:fnptr` parameters
  were already of that type. The writer prints `addrspace(N)` after a function's signature when the program address space is
  not 0, and the calls already printed theirs. createTargetInit casts the launch environment, the kernel's last argument, to
  KernelLaunchEnvironmentPtr when it is not one (OMPIRBuilder.cpp:8338-8346): `addrspacecast ptr %1 to ptr addrspace(4)`.
  The global ctors and dtors in a non-zero program address space are refused (appendToGlobalArray's entry type).

openmp-target-default-as's kernel, as translated:

```
define weak_odr protected spir_kernel void @__omp_offloading_..._omp_target_region__l16(ptr %0, ptr %1) addrspace(4) #0 {
entry:
  %2 = alloca ptr, align 8
  %3 = addrspacecast ptr %2 to ptr addrspace(4)
  store ptr %0, ptr addrspace(4) %3, align 8
  %4 = addrspacecast ptr %1 to ptr addrspace(4)
  %5 = call spir_func addrspace(4) i32 @__kmpc_target_init(ptr addrspace(4) addrspacecast (ptr @..._kernel_environment to ptr addrspace(4)), ptr addrspace(4) %4)
```

### The controls

| Positive (subject) | `:omp`'s break point | Foreign CHECK lines |
|---|---|---|
| openmp-composite-simd-if#0 | createIfVersion's arms swapped (the vectorizable version run when the clause is false) | openmp-llvm#31's, on openmp-composite-simd-if#0 |
| omptarget-runtimecc#0 | createRuntimeFunctionCall's calls in C on a SPIR-V module | openmp-target-default-as#0's, on omptarget-runtimecc#0 |

Both broken subjects were translated by hand under `*broken* #{:omp}`. FileCheck stops at
`omp.loop_nest.region: ; preds = %[[SIMD_IF_THEN]]` (the branch reads `br i1 %5, label %simd.if.else, label
%simd.if.then`) and at `call spir_func i32 @__kmpc_target_init` (the call is `call i32`, its declaration still spir_func).

### Measured (2026-12-09T11:11Z, mlir2-Q-translate 6ef16483e's tree)

- Sections 707: 690 pass, 10 unchecked, 1 refused (rocdl#0), 6 fail (`:cross-section-checks`). Files 285: 283 pass, 2 refused
  (rocdl.mlir and nvvm/barrier.mlir's other tool). Unclassed: 0. The whole run, saved, took 102.8 s under the guard.
  `--record --judge` recorded it, ran the controls and exited 0; all 143 controls hold.
- Against the third step's whole run on the merged tree: 14 rows differ, the eight sections and their six files, every one
  refused to pass. All 698 outputs of that run are byte for byte the same; the run made 706. A first run, before the
  controls' break points and the alignment's unsigned test, made the same rows and the same 706 outputs.
- The host's `llvm-as` (23.1.7) accepts all 706 outputs without a warning. The host's FileCheck (23.1.7), by hand on every one
  of the 690 passing sections with the first RUN line's prefixes and unused prefixes allowed, passes all 690.
- `:llvm-constructs` no longer names functions in a non-zero program address space; it names the global ctors' refusal.
  `:openmp-stages` no longer names SPIR-V's runtime calls. Both classes are empty in this run.

## Q8's first step: the three `2>&1` files (as built, 2026-12-09)

Queue 633, track Q8, branch `mlir2-Q-translate`, on 0378934f5 (Q7's fourth step). The coordinator's item 1: the three files
whose RUN line pipes mlir-translate's stderr with its stdout into FileCheck, judged as that RUN line judges them.
omptarget-nowait-llvm and omptarget-nowait (`mlir-translate -mlir-to-llvmir %s 2>&1 | FileCheck %s`) and
omptargetdata-nowait-llvm (the same with `-split-input-file`) are in the level now, their 5 sections and 3 files passing.

### What each piece does

- **`2>&1` in the level** (`test/mlir/translate_check.ae`). `translate-runs` takes a RUN line whose mlir-translate stage
  carries exactly `2>&1` (arbace.mlir.corpus.runs gives it as `[["[\">&\" 2]" "1"]]`) and nothing else redirected, and marks it
  `:merge`. The section's FileCheck then reads the chunk's stderr, then its stdout, as lit's shell merges them
  (`arbace/mlir/lit/shell.ae`'s `merged?`, `cat-bytes err out`). The stderr is what `arbace.mlir.llvm.tool` prints for that
  chunk: `chunk-stderr`, factored out of the tool's loop, prints the translation's warnings with their ops and the chunk's
  error. The buffer is named `within split at PATH:LINE offset ` with `-split-input-file` (LINE the section's first line,
  `corpus-tier.tsv`'s third column, now kept by `tier-sections`), else PATH, lit's `%s`. The file's near misses of the split
  marker (`near-miss-stderr`) go before section 0's. None of the three files prints a diagnostic, and none of their CHECK
  lines reads stderr. The file level already merged `2>&1` (lit's own shell): the three files' rows are new.
- **The named struct types' order** (`arbace/mlir/llvm/writer.ae`'s `find-struct-types`, a port of TypeFinder::run,
  llvm/lib/IR/TypeFinder.cpp:34-213). printTypeIdentities prints the struct types TypePrinting::incorporateTypes keeps
  (AsmWriter.cpp:613-637): those the module uses, in the order the finder meets them (the globals' value types and
  initializers, the aliases', the ifuncs' value types; each function's type, attributes and operands; each instruction's type,
  its operands that are not instructions, a GEP's source type, an alloca's type, a call's type attributes, its metadata but
  !dbg, its debug records' values; the named metadata), the numbered ones first. Before, the writer printed every struct type
  created, in creation order, used or not. Measured on Q7's last whole run against the host's `llvm-as | llvm-dis` (23.1.7):
  103 of 706 outputs' type blocks differed (order, and unused types such as `%struct.kmp_task_ompbuilder_t`); now 711 of 711
  are equal. omptarget-nowait-llvm checks `%struct.kmp_task_ompbuilder_t` after `%struct.task_with_privates`, as the finder
  meets them. An unnamed identified struct (`ir/anonymous-struct!`) whose number the finder would give otherwise is refused.
  The broken rule `:type-order` prints the old creation order with the unused types.
- **The sizes buffer's alignment** (emitOffloadingArrays, OMPIRBuilder.cpp:10578-10589). When some map sizes are constant and
  some are not, `.offload_sizes` is an alloca aligned to the data layout's ABI alignment of i64
  (getABIIntegerTypeAlignment(64)), and the memcpy from the constant global takes that alignment as its source's and the index
  width of address space 0 as its size's type. The port aligned both to 8. Under the default data layout, i64's ABI alignment
  is 4, which omptarget-nowait checks (`alloca [5 x i64], align 4`).
- **A nowait target data construct** (createTargetData's TaskBodyCB and its emitTargetTask, OMPIRBuilder.cpp:8613-8641).
  The standalone enter, exit and update with nowait call `__tgt_target_data_{begin,end,update}_nowait_mapper` with four more
  arguments (`i32 0, ptr null, i32 0, ptr null`, the dependences), then emit `omp_offload.cont`. They do it in a target task:
  emitTargetTask (Q5's port, `emit-target-task!`) with the device id, the ident, no dependences and the runtime arguments. Its
  offloading arrays that are not constants (here `.offload_baseptrs` and `.offload_ptrs`) become the task's privates and the
  outlined body's parameters. Without nowait the mapper is called at once, as before. It was refused before.

### The controls

| Positive (subject) | Break point | Foreign CHECK lines |
|---|---|---|
| omptarget-nowait-llvm#0 | `:type-order`: the creation order, the unused types kept | omptarget-nowait#0's, on omptarget-nowait-llvm#0 |
| omptargetdata-nowait-llvm#0 | `:omp`: the nowait mapper called without its four dependence arguments | omptargetdata-nowait-llvm#1's, on #0 |

Both broken subjects were translated by hand (`.tmp/q8/broken.sh`). FileCheck stops at
`%struct.kmp_task_ompbuilder_t = type { ptr, ptr, i32, ptr, ptr }` (it comes before `%struct.task_with_privates` in creation
order) and at the CHECK-SAME `ptr @{{.*}}, ptr @{{.*}}, ptr @{{.*}}, ptr null, i32 0, ptr null, i32 0, ptr null)` (the call
has nine arguments).

### Measured (2026-12-09T11:36Z, mlir2-Q-translate's tree on f8166d1bc)

- Sections 712: 695 pass, 10 unchecked, 1 refused (rocdl#0), 6 fail (`:cross-section-checks`). Files 288: 286 pass,
  2 refused. Unclassed: 0. The whole run, saved, took 78.8 s under the guard. `--record --judge` recorded it, ran the controls
  and exited 0; all 149 controls hold (6 new).
- Against Q7's last whole run (6ef16483e), two runs. The first, with the type order alone (f8166d1bc): the same rows, and
  exactly the 103 outputs whose type blocks differed changed, only in their type blocks. The second, with the rest: 8 new rows
  (the 5 sections and 3 files, all pass), 9 outputs changed, each only in the `.offload_sizes` buffer's alignment and its
  memcpy's source alignment (8 to 4; omptarget-data-use-dev-ordering, omptarget-host-ref-semantics,
  omptarget-mapper-combined-entry, three record-type mapping files on the host, omptarget-nullary-record-ptr-member-map,
  omptarget-overlapping-record-member-map, omptarget-record-type-with-ptr-member-host); the run made 711 outputs.
- The host's `llvm-as` (23.1.7) accepts all 711 outputs without a warning, and each output's type block equals
  `llvm-as | llvm-dis`'s. The host's FileCheck (23.1.7), by hand on every one of the 695 passing sections, passes all 695.

## Q8's second step: omp.iterator's affinities and dependences (as built, 2026-12-09)

Queue 633, track Q8, branch `mlir2-Q-translate`, on Q8's first step. The coordinator's item 2: the iterated affinities
(omp.task's `affinity` with an omp.iterator) and the iterated dependences (omp.task's and omp.target's `depend` with one), refused
before ("omp.task's iterated dependences (O4b)", "a target region's iterated depend clause").

### What each piece does

- **IteratorInfo** (OpenMPToLLVMIRTranslation.cpp:2600-2667, `iterator-info`). For each dimension of the omp.iterator, its
  lower bound, upper bound and step as i64 (lookUpAsI64: another integer width sign-extended or truncated), and its trip count
  `(ub - lb) / step + 1` (sub, sdiv, add; the upper bound inclusive, the step assumed positive, `loop_inclusive` not read, as the
  pin). The total is the product of the trip counts from 1 (`mul i64 1, %trips` when not constant). All at the builder,
  constants folded.
- **The iterator loop** (createIteratorLoop, OMPIRBuilder.cpp:12362-12410, `ompb/create-iterator-loop!`). The builder's block is
  split at its point without a branch (`omp.it.cont`; at the block's end, before its terminator). A loop skeleton `omp_NAME`
  (createLoopSkeleton) goes before it, entered from the block (redirectTo). The body's branch is erased, the body generated, then
  ended by a branch to the latch, and the after block by a branch to `omp.it.cont`. The builder ends at its start.
- **The body** (fillIteratorLoop and convertIteratorRegion, 2782-2859, `fill-iterator-loop!`). From the last dimension: `idx =
  tmp urem trip`, `tmp = tmp udiv trip`, `omp.it.phys_iv = lb + idx * step`, mapped to the region's block argument. Then the
  region's block is converted (omp.affinity_entry and omp.yield translate to nothing), the entry stored for the linear
  induction variable and the omp.yield, and the region's mapping forgotten.
- **The affinities** (buildAffinityData, 2862-2980, `build-affinity-data!`). The affinity_vars' list as before, then one list per
  iterator of its total trip count, filled by its loop `omp_iterator` (storeAffinityEntry at the linear induction variable). A
  list is allocated at the allocation point when its count is a constant or an argument, else at the builder (the dynamic trip
  count's alloca after its computation). Each count is truncated to i32 and the total is their sum from 0. With more than one
  list, one more list of the total is allocated, and each is copied into it at its offset (memcpy of count times the info's
  allocation size, align 1). That list and the total go to createTask.
- **The dependences** (buildDependData, 2983-3064, `build-depend-data!`). Without an iterated dependence, the locators as before.
  Else one heap array of kmp_dep_info: its count is the locators' number plus each iterator's total, all computed first, then
  `.dep.arr.addr = malloc(%mallocsize)` (IRBuilder::CreateMalloc with the array size: the count times sizeof, `mallocsize`).
  The locators' entries go at 0.. (emitTaskDependency, an in-bounds GEP by an i64 index). Then each iterator's loop
  `omp_dep_iterator` stores its yielded address at `offset + iv` with its kind (`depend_iterated_kinds`), the offset advanced
  by its total. DependenciesInfo's DepArray is the array, and NumDeps the count truncated to i32. createTask and emitTargetTask
  use them in place of emitTaskDependencies (`task-dep-array!`), and the array is freed (`tail call void @free`) after the task
  (convertOmpTaskOp, 3370-3371) or the target construct (8848-8849).

### The test, outside the level

openmp-iterator.mlir is the only test with omp.iterator here. Its RUN lines are `split-file %s %t`, then `mlir-translate
--mlir-to-llvmir %t/host.mlir | FileCheck %s --check-prefix=CHECK` and the same of `%t/target.mlir` with TARGET. The level takes
only runs of `%s`, so the file is outside it (DECISION 633-Q8-1 asks whether to take split-file inputs into the level; two other
files of that shape, openmp-target-generic-spmd and openmp-target-spmd, would enter failing). Checked by hand:

- arbace.mlir.lit's run of the file (`judge-file`, with split-file and `arbace.mlir.llvm.tool` as mlir-translate): pass.
- The host's FileCheck (23.1.7), `-enable-var-scope`, on both outputs with their prefixes: pass. The host's `llvm-as` accepts both.
- The break point `:omp` (an iterated dependence stored at the linear induction variable, the offset not added) makes FileCheck
  stop at `CHECK: %[[IDX:.*]] = add i64 0, %[[IV]]`. The host part's output against the TARGET lines stops at
  `TARGET-LABEL: define void @omp_target_depend_iterator`.

### Measured (2026-12-09T11:47Z, mlir2-Q-translate's tree on Q8's first step)

- The level: the same 712 sections and 288 files as the first step, the same rows; all 711 outputs byte for byte the same.
  `--record --judge` exited 0, 0 unclassed, 149 of 149 controls hold. llvm-as 711 of 711, FileCheck by hand 695 of 695.

## Q8's third step: rocdl.mlir (as built, 2026-12-09)

Queue 633, track Q8, branch `mlir2-Q-translate`, on Q8's second step. The coordinator's item 3: rocdl.mlir#0, the level's last
refusal of another dialect (`the dialect attribute rocdl.kernel`). nvvm/barrier.mlir stays as it is: its other tool is mlir-opt
(`:other-tools`).

### What was ported

`arbace.mlir.llvm.rocdl` (`arbace/mlir/llvm/rocdl.ae`), the ROCDL dialect's namespace beside nvvm's, listed in
`dialect-namespaces`:

- **amendOperation** (ROCDLToLLVMIRTranslation.cpp:49-245). On an llvm.func: `rocdl.kernel` gives the AMDGPU_KERNEL calling
  convention and, unless the function has them already, `"amdgpu-flat-work-group-size"="1,256"` and `"uniform-work-group-size"`;
  `rocdl.max_flat_work_group_size` `"1,N"`; `rocdl.waves_per_eu` `"amdgpu-waves-per-eu"`; `rocdl.flat_work_group_size` its
  string; `rocdl.uniform_work_group_size` adds or removes `"uniform-work-group-size"`; `rocdl.unsafe_fp_atomics`
  `"amdgpu-unsafe-fp-atomics"`; `rocdl.reqd_work_group_size` the `!reqd_work_group_size` node of its three i32 and the flat work
  group size `P,P` of their uint64 product, with the two mismatch errors against the flat and max attributes. Each with its
  emitOpError: on another op than llvm.func, or a value of the wrong kind. On any op: `rocdl.last_use`,
  `rocdl.no_remote_memory`, `rocdl.no_fine_grained_memory` and `rocdl.ignore_denormal_mode` set an empty node of their kind
  (`!amdgpu.last.use`, ...) on every instruction the op's conversion inserted.
- **The builders of their own** (ROCDLOps.td). ROCDL_SpecialIdRegisterOp's (the base builder, then setRangeRetAttrCode's
  `range` return attribute) and ROCDL_BarrierOp's (a workgroup release fence, `llvm.amdgcn.s.barrier`, a workgroup acquire fence).
  The rest of the 391 rocdl ops of the file have the base builder, converted from `mlir/llvm-intrinsics.edn` as before.
- **IntrinsicIntegerAttrInterface's immargs** (ModuleTranslation.cpp:985-994). An immarg whose attribute has the interface is
  passed as its getIntegerAttr: the enum's value at its storage's width (LLVMInterfaces.td's default). `intrinsic-integer-attrs`
  holds all twelve of ROCDLAttrs.td's ROCDL_IntrinsicIntegerEnumAttr with their widths (`wmma_c_modifier` i16, the rest i32)
  and their cases (ROCDLEnums.td), a bit enum's cases or'ed, a group as its bits' union. The module flags' value reads the
  same table (its i32 as before).

Shared code, for faithfulness to ModuleTranslation's order:

- `function-amendments` now starts from the function's own attributes (the intrinsic's, convertFunctionAttributes', the
  passthrough and convertOneFunction's): convertDialectAttributes runs last (ModuleTranslation.cpp:1684, 2098), so
  `hasFnAttribute` sees them. An amendment may remove attributes (`:remove-fn-attrs`, removeFnAttr) and set function metadata
  (`:md`, setMetadata: a kind's node replaced, else added). Each dialect's `amend-function` gets the attributes so far as a
  fourth argument.
- `amend-operation!` passes the op's inserted instructions to the dialects' `amend-op!` (convertDialectAttributes'
  `instructions`); nvvm's, omp's and ptr's take and ignore them.

### Checked

- rocdl.mlir#0 passes: the level's FileCheck, the host's FileCheck 23.1.7 by hand, llvm-as, our lit's run of the file.
- rocdl-invalid.mlir, outside the level (`-verify-diagnostics`, which our lit refuses): its two sections by hand give the
  expected errors' texts, `'llvm.func' op rocdl.flat_work_group_size must match rocdl.reqd_work_group_size` and the max one, at
  `<unknown>:0` (a translation's error does not carry its op's location yet, as for every other one).
- The control triple: `:rocdl-passes`, `:wrong-rocdl-kernel` (rule `:rocdl`: rocdl.kernel without `"uniform-work-group-size"`;
  the CHECK-DAG of the kernels' attribute groups stop it), `:foreign-rocdl` (rocdl-module-flags.mlir#0's CHECK lines).
- `:dialect-builders` takes `the ROCDL operation ...` (a rocdl op with a builder of its own not ported) as it takes NVVM's.

### Measured (2026-12-09T11:57Z, mlir2-Q-translate's tree on Q8's second step)

- The level: 712 sections, 696 pass, 10 unchecked, 6 fail (`:cross-section-checks`), 0 refused; 288 files, 287 pass, 1 refused
  (nvvm/barrier.mlir, `:other-tools`). The rows that moved: rocdl.mlir#0 and its file, refused to pass. The other 711 outputs
  are byte for byte the previous run's; rocdl.mlir#0's is new.
- `--record --judge` exited 0, 0 unclassed, 152 of 152 controls hold. llvm-as 712 of 712, FileCheck by hand 696 of 696, every
  type block equal to llvm-dis's (712).

## Q8's fourth step: CHECK lines across sections, judged over the whole output (as built, 2026-12-09)

Queue 633, track Q8, branch `mlir2-Q-translate`, on Q8's third step. The coordinator's item 4: the six `:cross-section-checks`
rows (attribute-tbaa#1, openmp-llvm#81-#85), judged as lit plus FileCheck judge them. This revises DECISION 633-Q2 for the
sections whose own CHECK lines cannot pass alone.

### The rule

`mlir.translate-check/judge-sections` judges a file's sections one by one, as before (`judge-section`: the section's own CHECK
lines over its own output). When FileCheck fails a section that way, the section takes lit's verdict
(`whole-output-verdict`): the whole file's CHECK lines over the file's whole output. That is FileCheck's stage of the RUN line,
as lit runs it:

- the output is what `mlir-translate -split-input-file` prints, each chunk's output joined by a newline
  (`arbace.mlir.llvm.tool/mlir-translate`, splitAndProcessBuffer's);
- the RUN line's FileCheck options apply, with lit.cfg.py's `FILECHECK_OPTS` (`-enable-var-scope --allow-unused-prefixes=false`);
- every checked run must pass.

A pass keeps the section's own failure as its reason (`its file's CHECK lines over the whole output; alone: ...`). A failure is
the whole output's first error. No whole-output verdict is taken when lit's would differ, so the section keeps its own:
- a section refused, or one with an error (the RUN line fails before FileCheck);
- a `2>&1` run (stderr in the pipe);
- a file without `-split-input-file`, or whose sections are not its chunks.

A section that passes alone is not judged again. The controls judge their subject the same way (`judge-one`): the file's other
sections are translated only when the subject fails alone.

The class `:cross-section-checks` is gone: none of its rows is a non-pass now. A cross-section failure would show as an
unclassed row.

### Checked

- The six rows: fail → pass. The other 706 sections' rows and all 288 files' rows are unchanged. The 712 outputs are byte for
  byte the previous run's.
- By hand, the host's FileCheck 23.1.7 with lit's `FILECHECK_OPTS`: the whole file's CHECK lines over the chunks' outputs joined
  by a newline pass for openmp-llvm.mlir (116 chunks) and attribute-tbaa.mlir (2 chunks). Alone, the six still fail
  (`hand.sh`: 702 pass, 6 fail, as expected).
- The control triple:
  - `:cross-section-passes` on openmp-llvm#85, positive.
  - `:wrong-depend-kinds`, the new rule `:depend-kinds`: a depend clause's mutexinoutset and inoutset kinds exchanged
    (`arbace.mlir.llvm.omp/depend-kinds`). The fourth chunk's `store i8 4` line, read only over the whole output, stops it.
  - `:foreign-cross-section`, against attribute-tbaa#1's lines.

### Measured (2026-12-09T12:01Z, mlir2-Q-translate's tree on Q8's third step)

- The level: 712 sections, 702 pass, 10 unchecked (`:no-check-lines`), none failing or refused. 288 files, 287 pass, 1 refused
  (nvvm/barrier.mlir, `:other-tools`).
- `--record --judge` exited 0, with 0 unclassed and 155 of 155 controls holding. Every type block equals llvm-dis's (712).

## Q8's fifth item: the ten unchecked rows (a report, 2026-12-09)

The coordinator's item 5: what would check the ten `:unchecked` rows (class `:no-check-lines`). Nothing was invented and
nothing recorded; each row's file passes under lit.

**Four files whose RUN line has no FileCheck** (`// RUN: mlir-translate -mlir-to-llvmir %s` alone): omptarget-debug-147063,
omptarget-debug-map-link-loc, omptarget-debug-nowait, omptarget-debug-record-pos. Lit checks only that mlir-translate exits 0,
and mlir-translate's own end, `llvm::verifyModule` in translateModuleToLLVMIR, is part of that. Here, the file rows (exit 0) and
the host's llvm-as on the four outputs (the verifier, debug info included) are that check. The files give no reason. The name
147063 reads as an issue number, so they look like crash regressions with debug info (the git history of the pin is not in the
tarball). omptarget-debug-record-pos.mlir has three CHECK lines (`CHECK-LABEL: user_code.entry`, a `load ptr`, the
`#dbg_declare` after it) that no RUN line reads. By hand, the host's FileCheck passes them on our output. That is information
only: running them would add a pipe the authors did not write.

**Six sections with no CHECK line**, all in files whose CHECK lines run over the whole output:
- openmp-allocate-directive#0, openmp-simd-linear#0 and openmp-wsloop-linear#0: the header before the file's first `// -----`
  (comments and the RUN line). Each is an empty module.
- openmp-llvm#115: the empty chunk after the file's last `// -----`.
- openmp-llvm#109: a module holding only `omp.requires = #omp<clause_requires reverse_offload|unified_shared_memory>`. Its
  output is an empty module: the requires flags reach the IR only through offloading entries, and there are none here.
- llvmir#18: `llvm.mlir.global internal constant @taker_of_address` initialised by `llvm.mlir.addressof @address_taken`.

For all six, lit's checks are the chunk's translation succeeding (pipefail) and its output being part of the whole output that
the file's CHECK lines read (a CHECK-NOT or CHECK-NEXT of a neighbouring section could see it). The file rows hold both, and the
outputs pass llvm-as. The files say nothing more about why these sections are unchecked. For four, the reason is where the split
markers fall. llvmir#18 and openmp-llvm#109 check only that the translation succeeds.

## DECISION 633-Q8-1 (a): split-file's inputs in the level (as built, 2026-12-09)

The coordinator's ruling on DECISION 633-Q8-1 was (a): a gap is work owed, never by design. Done on mlir2-Q-translate after the
merge of mlir2-1208 074c22a0f.

### What changed

- `translate-runs` takes a RUN line `mlir-translate ... %t/NAME` that comes after a RUN line `split-file %s %t`. The run is
  marked `:part NAME` (a `2>&1` run on a part is left out: none exists).
- `judge-section` writes the test's parts with the ported tool, `arbace.mlir.lit.tools/tool-split-file`, under the work
  directory. It translates each part once. Each run is judged on its own part's translation: a refused part gives that run's
  `:refused`, an erroring one `:error`, and the other runs keep their FileCheck verdicts (fail over error over refused over
  pass, as before).
- The section is the whole file (corpus-tier's one window), so its CHECK lines are the file's under each run's prefix.
- The outputs are kept as `FILE.N.PART.ll`.
- The foreign-checks control translates a split-file subject's first part.

### Rows

Three files enter the level, with one section each:
- openmp-iterator.mlir passes, as its section and as its file.
- openmp-target-generic-spmd.mlir and openmp-target-spmd.mlir fail, as their sections and as their files, on the host part's
  `HOST: %[[TRIPCOUNT:.*]] = zext i32 %omp_loop.tripcount to i64`.

Those two are in the new deferred class `:split-file-target-spmd`, named for what each lacks:
- on the host, the host_eval loop trip count's name;
- on the device, CodeExtractor's outputs (generic-spmd) and a host_eval value as a kernel input (spmd).

### Checked (2026-12-09T12:33Z)

- The level: 715 sections, 703 pass, 10 unchecked, 2 fail (`:split-file-target-spmd`). 291 files, 288 pass, 2 fail, 1 refused
  (`:other-tools`).
- The 712 outputs that were already in the level are byte for byte the merge's re-proof run's. Four outputs are new.
- `--record --judge` exited 0, with 0 unclassed and 158 of 158 controls holding.
- openmp-iterator's two outputs pass the host's FileCheck with lit's `FILECHECK_OPTS` (CHECK on host, TARGET on target), and
  the host part is byte for byte the hand translation of Q8's second step. llvm-as accepts all four new outputs.
- The control triple:
  - `:split-file-passes`, positive.
  - `:wrong-iterator-offset`, rule `:omp`: the second step's break point stops the host part at `add i64 0, %[[IV]]`.
  - `:foreign-split-file`: the host part against openmp-llvm#85's lines.
- `.tmp/q7/hand.sh` reads `FILE.N.ll` alone, so the new rows were checked by hand as above.

### 633-Q8-1 (a), port 1: the host's loop trip count (2026-12-09T12:40Z)

initTargetRuntimeAttrs' host_eval trip count (OpenMPToLLVMIRTranslation.cpp:8466) calls `calculateCanonicalLoopTripCount`
without a name, so it gets the header's default `"loop"` (OMPIRBuilder.h:913) and the value is `omp_loop.tripcount`. The port
passed `""` (`omp_.tripcount`). The new broken rule `:host-trip-count` restores the old name.

- Both target SPMD tests' host parts now pass HOST, checked by hand with the host's FileCheck (lit's `FILECHECK_OPTS`) and
  llvm-as. Their section and file rows go from fail (the host's FileCheck) to refused (the device's refusals, which the fail had
  covered). They stay in `:split-file-target-spmd`, whose host half is done.
- Four outputs changed, by the name alone (each old output with `omp_.tripcount` renamed equals the new one): the two host parts,
  openmp-teams-clauses-trunc-ext#0 and openmp-nested-task-target-parallel#0 (their rows still pass). The other 712 are byte for
  byte the same.
- `--record --judge` exited 0, with 0 unclassed and 158 of 158 controls holding.
- This port's control waits for the device ports. No section of the level that passes reads the name, and the two subjects are
  refused on their device parts until then. By hand, `:host-trip-count` stops openmp-target-spmd's host part at
  `HOST: %[[TRIPCOUNT:.*]] = zext i32 %omp_loop.tripcount to i64`.

### 633-Q8-1 (a), port 2: the device side (2026-12-09T12:55Z)

**openmp-target-generic-spmd: CodeExtractor's outputs, ported.** On a generic kernel, createParallel's device path gives a
non-pointer input a `__kmpc_alloc_shared` at its outer allocation point and frees it at the outer deallocation blocks. Here
those are distribute's: `distribute.alloca` (inside the distribute region) and `distribute.exit` (after it). When finalize
extracts the distribute region, the allocation is defined inside it and used after it, which is a CodeExtractor output.
`extract!` used to refuse that. It now follows CodeExtractor.cpp (AggregateArgs, no output excluded):
- the outputs are the region's instructions used outside it, in block and instruction order;
- each output gets a slot of the aggregate after the inputs;
- in the new function, `gep_NAME` and a store follow each output's definition (a phi stores at its block's first insertion
  point, an invoke at its normal destination's), with no debug location;
- after the call in codeRepl come `gep_reload_NAME` and the load `NAME.reload`;
- every use of an output left in the old function takes its reload.

createParallel's own outputs are still refused: the pin asserts there are none.

Results:
- generic-spmd's device part passes DEVICE, and llvm-as accepts it.
- The section and file rows go from refused to pass, and leave `:split-file-target-spmd`.
- One output is new (the device part), byte for byte the hand translation. The other 716 are byte for byte unchanged.
- `--record --judge` exited 0, with 0 unclassed and 162 of 162 controls holding. The new controls:
  - `:generic-spmd-passes`, positive.
  - `:wrong-host-trip-count`, rule `:host-trip-count`: port 1's control, stopped at the host part's zext line.
  - `:no-outputs`, rule `:outputs`, expects `:refused`. No CHECK line reads the aggregate's output slots, so the break shows
    only as the refusal. `run-controls` now takes a broken control's `:expect`.
  - `:foreign-generic-spmd`: the host part against openmp-llvm#85's lines.

**openmp-target-spmd: a host_eval value as a kernel input on the device, still refused.** On the device, the kernel's inputs
are the host_eval values that are not constants: `%x`, an i32 argument of @main, three times. For such an input,
createDeviceArgumentAccessor finds no map, so it keeps its defaults (ByRef, alignment 0, no block argument;
OpenMPToLLVMIRTranslation.cpp:8029-8059):
- an alloca of the i64 kernel argument;
- a store of the argument;
- a load of the alloca's own type, a `ptr addrspace(5)`, as the copy.

createOutlinedFunction's ReplaceValue then puts that copy into the loop's i32 uses of `%x` (`icmp slt i32 %loadgep_, 0`).
Ported as written, this passes DEVICE, whose lines only read the kernel's globals. llvm-as rejects the module, and
mlir-translate's own `verifyModule` would reject it too. Some step of the pin's path is therefore not yet understood, so the
refusal stays rather than a row passing on a module the verifier rejects. The attempt is kept outside the tree. The rows stay
refused in `:split-file-target-spmd`, owed.

**The coordinator's lead, checked (2026-12-09, time-boxed; DECISION (b), owed).** The lead: does the pin's convertOmpTarget,
on the device, leave the host_eval operands out of the kernel's inputs? If it did, `%x` would have no accessor and the ptr
load would never arise. It does not hold. What I read in the pin:
- OpenMPToLLVMIRTranslation.cpp:8765-8776, the one place kernelInput gets the host_eval operands, is not guarded by
  isTargetDevice. For each pair of host_eval block argument and operand it maps the argument to the operand's LLVM value
  (`mapValue(arg, lookupValue(var))`) and pushes every non-constant value. On the device that is @main's `%x`, three times.
- Only `initTargetRuntimeAttrs` (8761) is host-only.
- `initTargetDefaultAttrs` (8288-8300) skips extractHostEvalClauses on the device, but only for num_teams, thread_limit and
  num_threads. It touches neither the inputs nor the loop bounds.
- `extractHostEvalClauses` (8150) is the only other reader of getHostEvalVars.
- No code replaces the host_eval block arguments inside the region on the device. The loop nest looks its bounds up through
  that same mapping (5050-5054).
- At the accessor's call site (8742-8749), the device branch calls createDeviceArgumentAccessor for every input.
- One more fact: `mlir/lib/Dialect/OpenMP/Transforms/HostOpFiltering.cpp:208` asserts "unexpected host_eval in target device
  module". So the pipeline never hands the device a target with host_eval, and this test's device.mlir is an input outside
  it. What the pin does with that input is still the path described above, and where the verifier's objection goes away is
  still not found.

## Limits known

- Metadata attachments print in the order of the fixed kind table, `md-kind-order`, which is LLVM's fixed kinds. The custom
  kinds come after them: in their registration order when the module registers them (`register-md-kind!`, Q7's AMDGPU
  atomics), else in the order of the instruction's list. No test met a difference.
- A translation's error carries no op yet. The tool prints it at an unknown location, `<unknown>:0: error: MSG`, where the
  pin prints it at the op, with the op in the generic form. No section of the level ends in one.
- No verifier runs on the produced module. MLIR's own verifier errors come from `arbace.mlir.verify` (track M), not here.
- The data layout's effects reach sizes, alignments, index widths and the folds. A program address space other than 0 puts
  the functions there (Q7's fourth step); the global ctors and dtors there are refused. The alloca and global address spaces (`A`, `G`) only matter to the OpenMP translation. Q4 refuses an OpenMP value
  that would need an addrspacecast, except task_reduction's and in_reduction's originals, which it casts as MLIR does (Q7
  casts a reduction's private copy and an alloc region's yield to `ptr` as allocReductionVars does). Q5
  casts as the pin does: the kernel's arguments (alloca to program address space), the idents, the source location strings,
  the kernel environments and `llvm.compiler.used`'s values (globals to the default target address space). Q6 casts a private
  variable's alloca to the program's address space as allocatePrivateVars does. A declare target variable in another address
  space is still refused.

## What is left (where the next part starts)

1. The other dialects' `LLVMTranslationDialectInterface`s. Q3 ported NVVM, VCIX, GPU (target-independent), ROCDL's module flags,
   Ptr and OpenMP's O1. Q4 ported OpenMP's O2-O4 and O3b's collapse and static chunked schedule. Q5 ported O5's host side,
   the kernel on the device and acc. Still left:
   - Nothing of omp in the level. Q7 ported the device's parallel, teams, wsloop, distribute, simd and atomics, then the GPU
     reductions, alloc_shared_mem, free_shared_mem and groupprivate ("Q7: the kernels' regions on the device", "Q7's second
     step: the GPU reductions, shared memory and groupprivate on the device"), groupprivate on the host with its warning
     ("Q7's third step: mlir-translate's warnings"), then O4b's rest, threadprivate, SPIR-V's runtime calls and the program
     address space ("Q7's fourth step: the omp refusals left"). Q6 ported allocate_dir, cancellation and the declare_target
     globals on the device, then O6 and fixupDebugInfoPostExtraction ("Q6's second group: O6's loop transformations, and
     debug info in outlined regions"). Q8 took the nowait target data construct (emitTargetTask, "Q8's first step"). Q8 ported the
     iterated affinities and dependences (omp.iterator, "Q8's second step"; its test outside the level, DECISION 633-Q8-1).
     Outside the level: the cases the port refuses rather than guess.
   - Nothing of rocdl in the level: Q8 ported ROCDL's amendOperation and its custom builders ("Q8's third step: rocdl.mlir").
2. What `:llvm-constructs` would hold: the intrinsic ops with a builder of their own beyond the ported ones, the folding of
   vectors and floats, the global ctors and dtors in a non-zero program address space.
3. The import direction (`--import-llvm`) is track R's.

## The OpenMP translation: a plan (survey only, Q2 item 5)

**What it blocks.** A section is blocked by omp alone when its ops and dialect attributes, besides llvm's and builtin's, are only
omp's. fir's and adapt's module attributes are ignored, because no translation interface reads them. Counted over the
record's refused sections, by walking their forms:
- **346 sections** and **164 files** are blocked by omp alone. For 4 of those files, their other non-passing sections are the
  judge's classes.
- 104 sections are blocked by other dialects (nvvm, vcix, gpu, acc, ptr, rocdl); none by the reader (the census again at
  the merge of mlir2-1208 927aa2bf5: the same 346 and 164).

The 346, by family:

| Family | Sections |
|---|---|
| target offloading and device code | 104 |
| loops (wsloop, loop_nest, simd, distribute, the loop transformations) | 94 |
| other host constructs (parallel, sections, single, critical, ...) | 59 |
| tasks and taskloop | 56 |
| atomics | 24 |
| module attributes only | 9 |

The 57 omp ops these sections use, with the number of sections using each: terminator 243, yield 188, loop_nest 129,
parallel 82, map.info 79, wsloop 79, target 76, private 67, declare_reduction 54, teams 34, task 27, simd 26, distribute 24,
taskloop.context 24, taskloop.wrapper 24, atomic.update 15, taskgroup 14, map.bounds 13, atomic.read 12, target_data 12, sections 11, canonical_loop 10,
new_cli 10, and 34 more under 10.

**What is to port.** All at the pin:

| Source | Lines |
|---|---|
| `mlir/lib/Target/LLVMIR/Dialect/OpenMP/OpenMPToLLVMIRTranslation.cpp` | 9,775 |
| `llvm/lib/Frontend/OpenMP/OMPIRBuilder.cpp` | 12,943 |
| `OMPIRBuilder.h` | 4,577 |
| `OMPKinds.def` (370 runtime entries: types, functions, attributes) | 1,435 |
| `llvm/lib/Transforms/Utils/CodeExtractor.cpp` | 2,167 |

Beyond those come parts of `BasicBlockUtils`, `Cloning`, `UnrollLoop` and `LoopPeel`, and the analyses they ask for:
DominatorTree, LoopInfo, ScalarEvolution, CodeMetrics.

**What the port needs that the llvm dialect's did not.**
1. **A mutable IR.** OpenMPIRBuilder builds with insertion points. It splits blocks, moves instructions and blocks, replaces
   uses, and in `finalize()` outlines regions into new functions with CodeExtractor (inputs, outputs, aggregate arguments). The
   translation's module-as-data needs LLVM's API: blocks with parents, `splitBasicBlock`, `moveBefore`,
   `replaceAllUsesWith`, use lists and predecessors. Then OMPIRBuilder can be ported function for function.
2. **Names.** OpenMPIRBuilder names its values and blocks (`omp.par.entry`, `omp_loop.header`, `.omp_par`, ...), and the CHECK
   lines read them. The writer needs LLVM's ValueSymbolTable uniquing (`name1`, `name2`, ...) beside today's numbered slots.
3. **The runtime's table.** `__kmpc_*` and `__tgt_*` declarations with their types and attributes, generated from
   `OMPKinds.def` by a reader of its macros, the way `mlir/llvm-intrinsics.edn` is made: `mlir/omp-runtime.edn`, with a
   `--record` verb and a control. The oracle: host clang 23 `-fopenmp` declares the same runtime functions through
   OpenMPIRBuilder's `getOrCreateRuntimeFunction`.
4. **The configuration.** `amendOperation` for `omp.flags`, `omp.is_target_device`, `omp.is_gpu`, `omp.requires`,
   `omp.version`, `omp.target_triples` and `omp.declare_target`: OpenMPIRBuilderConfig, the module flags, the `__omp_rtl_*`
   globals, and the ident strings and `%struct.ident_t` globals of every runtime call.

**Stages.** Each stage is a track of this burst's size, judged by the same check and record, with its controls and the host
`llvm-as`/`llvm-dis`:
- **O1. The base.** The mutable IR, names, the runtime table, the configuration, and the simple runtime calls (barrier, flush,
  taskwait, taskyield). Rows: the 9 attribute-only sections, a handful more.
- **O2. Parallel.** CodeExtractor and `finalize()`, then `createParallel` with privatization (`omp.private`) and reductions
  (`createReductions`). It is the first big unlock (parallel is in 82 sections).
- **O3. Loops and the host constructs.** `createCanonicalLoop`, `applyWorkshareLoop` (static, dynamic and ordered schedules),
  simd (its loop metadata), distribute, sections, single, critical, masked, master, ordered, scope, cancel. Rows: about 150.
- **O4. Atomics and tasks.** `createAtomicRead`, `Write`, `Update`, `Capture` and `Compare` (atomicrmw, or a cmpxchg loop), then
  `createTask` and taskloop with depend clauses and affinity. Rows: about 80.
- **O5. Target offloading.** The host's offload arrays, kernel arguments, offload entries and `omp_offload.info`; the device's
  kernels (`__kmpc_target_init` and `deinit`, the kernel environment, the AMDGPU and NVPTX conventions), GPU reductions, and
  `target_data`, `enter`, `exit` and `update`. Rows: about 104.
- **O6. The loop transformations.** tile, fuse and unroll, through ScalarEvolution and UnrollLoop. Rows: about 7.

**Risks.**
- CodeExtractor's argument order and the outlined functions' names must match LLVM's exactly.
- The target stages need the AMDGPU and NVPTX data layouts and conventions, which today pass only as strings.
- The omp tests run with `-verify-diagnostics` (`openmp-llvm-invalid.mlir`) are outside this level.
