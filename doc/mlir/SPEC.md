# MLIR forms: the reader, the printer and mode :full

repr/mlir is the bridge between MLIR's textual form and MLIR forms (doc/mlir/MLIR-SURVEY.md, MLS4 (a)): `arbace.repr.mlir`
(`arbace/repr/mlir.ae`, `arbace/repr/mlir/*.ae`), `bin/repr-mlir read|print|roundtrip|check` (`bin/lib/repr-mlir/read.bash`).
The grammar is MLIR's at the pin, llvm-project 23.1.5 (`llvm-project-23.1.5.src.tar.xz`, test/mlir/corpora.edn's pin):
`mlir/lib/AsmParser/{Lexer,Token,Parser,TypeParser,AttributeParser,AffineParser,LocationParser,DialectSymbolParser}.cpp`
ported rule for rule, `mlir/lib/IR/AsmPrinter.cpp`'s generic form for the print, `mlir/lib/Support/ToolUtilities.cpp`'s
splitter by C1's port (`arbace.mlir.corpus.split`, doc/mlir/CORPUS.md). §1-§5 are the forms (ML1's spec of them), §6 mode
`:full`, §7 the levels and their verdicts, §8 as built (ML3).

## 1. Principles

The principles are LLVM forms' (doc/llvm/SPEC.md §1):

- **One vocabulary for every encoding.** The forms say what an operation is, not how it was spelled: the generic text, a
  custom (pretty) text and, later, bytecode (survey §5) read to the same forms. ML3 reads the generic form; ML4's format
  engine will read the custom forms into the same vocabulary, and print them back.
- **Plain data for the Clojure reader.** Lists, vectors, maps, symbols, strings, numbers, booleans, keywords; no data reader
  and no tagged literal. MLIR's sigils are spelled so the Clojure reader keeps them readable: SSA values are symbols `%x`,
  `%x#1` (the reader takes `%` and `#` inside a symbol), block names bare symbols `bb0` (no `^`), aliases and dialect symbols
  heads with a string name (`(attr-alias "map0")`, `(opaque-type "llvm" "ptr")`), never a `#` or `!` that the reader would
  take for a dispatch.
- **Syntactic, not semantic.** The reader is MLIR's parser without its context: no dialect is registered, no SSA value is
  resolved to its definition, no verifier runs, no type is inferred, an attribute with no type keeps no type (MLIR's parser
  gives an integer `i64`, a float `f64`: the print does not write what was not written). What the parser itself rejects
  (a malformed token, an undefined alias, a result count that does not match the type, a
  block defined twice) the reader rejects with the parser's message.
- **Custom forms are never guessed.** A custom operation's syntax is its ODS `assemblyFormat` or its C++ `parse` method
  (ML4's). ML3 stops at a section's first operation in a custom form and lists it with its name, dialect and line (§7.1).
- **Dialect attributes and types are opaque.** `#dialect.x<...>`, `#dialect<...>`, `!dialect.x<...>` and `!dialect<...>`
  keep their body as text, exactly as DialectSymbolParser takes it (a balanced-bracket scan): `(opaque-attr "d" "x<...>")`,
  `(opaque-type "d" "x<...>")`. ML4 gives the registered ones forms of their own.

## 2. Names

| MLIR | form |
|---|---|
| `%x`, `%42`, `%x#2` (a use) | the symbols `%x`, `%42`, `%x#2` |
| `%x:3` (a definition of 3 results) | the symbol `%x:3` (no `:1`, which a definition never needs: the layer keeps a written `:1`) |
| `^bb0`, `^"odd name"` | `bb0` (a symbol when a bare identifier), else the string `"odd name"` |
| `"test.op"`, `"foo bar"` (an operation's name) | `test.op` (a symbol when a bare identifier but `nil`, `true`, `false`), else a string |
| `@sym`, `@a::@b`, `@"x y"` | `(sym "sym")`, `(sym "a" "b")`, `(sym "x y")` |
| `#map` (alias use), `!ty` | `(attr-alias "map")`, `(type-alias "ty")` |
| a dictionary key `k`, `"k k"` | the keyword `:k` when a bare identifier, else the string |

Strings are read as MLIR reads them (`\"`, `\\`, `\n`, `\t`, `\XX`), one char a byte (the files are read as ISO-8859-1), and
printed by `printEscapedString` (`\XX` upper case for every other byte).

## 3. Types

| MLIR | form |
|---|---|
| `i32`, `si8`, `ui16` (width up to 2^24-1) | the symbols `i32`, `si8`, `ui16` (`i007` reads as `i7`; the layer keeps `i007`) |
| `index`, `none`, `bf16`, `f16`, `tf32`, `f32`, `f64`, `f80`, `f128`, the f8/f6/f4 kinds | the symbols of their names |
| `complex<T>`, `tuple<T...>` | `(complex T)`, `(tuple T ...)` |
| `vector<4x[8]xf32>` | `(vector [4 [8]] f32)` (a scalable dimension a vector of one) |
| `tensor<?x4xf32, ENC>`, `tensor<*xi8>` | `(tensor [? 4] f32 ENC)`, `(tensor * i8)` |
| `memref<4x?xf32, LAYOUT, SPACE>` | `(memref [4 ?] f32 LAYOUT SPACE)` (the attributes as written, unranked `*`) |
| `(A, B) -> (C)`, `() -> C` | `(fn [A B] [C])`, `(fn [] [C])` (the print writes one result without parentheses unless it is a function type) |
| `!d.x<...>`, `!d<"...">` | `(opaque-type "d" "x<...>")`, `(opaque-type "d" "\"...\"")` |

## 4. Attributes and locations

| MLIR | form |
|---|---|
| `1`, `-1 : i8`, `0x10 : i32` | `(int 1)`, `(int -1 i8)`, `(int "0x10" i32)` (a hexadecimal spelling a string; decimal a number of any size) |
| `1.5`, `-2.0e-3 : f32`, `0x7FC00000 : f32` | `(float "1.5")`, `(float "-2.0e-3" f32)`, `(int "0x7FC00000" f32)` (the spelling kept, as MLIR keeps the value exactly) |
| `true`, `false`, `unit` | `true`, `false`, `unit` (a dictionary's key without `=` has the value `unit`) |
| `"s"`, `"s" : T` | `"s"`, `(str "s" T)` |
| `[a, b]`, `{k = v, u}` | `[A B]`, `{:k V :u unit}` (MLIR sorts a dictionary's keys; the forms' map, the print sorted) |
| a type in attribute position | the type's form |
| `dense<LIT> : T`, `dense<> : T` | `(dense LIT T)`, `(dense nil T)`; LIT's elements numbers, `(int "0x..")`, `(float "..")`, booleans, strings, `(cplx re im)`, nested vectors; a hexadecimal blob the string |
| `dense<T : [..]>` (the type first) | `(dense-typed T [ATTR ...])` |
| `dense_resource<k> : T` | `(dense-resource "k" T)` |
| `sparse<I, V> : T`, `sparse<> : T` | `(sparse I V T)`, `(sparse nil nil T)` |
| `array<i32: 1, 2>` | `(array i32 [1 2])` |
| `affine_map<(d0)[s0] -> (d0 + s0)>` | `(affine-map 1 1 [(+ d0 s0)])`: the dimension and symbol counts, the results with positional `dN`/`sN` (named dimensions renamed, as MLIR's map does; the layer keeps the names) and the heads `+ - * floordiv ceildiv mod neg` |
| `affine_set<(d0) : (d0 >= 0, d0 == 1)>` | `(affine-set 1 0 [(>= d0 0) (== d0 1)])` (`<=` too) |
| `strided<[1, ?], offset: ?>` | `(strided [1 ?] ?)` (without offset `(strided [1 ?])`) |
| `distinct[N]<A>` | `(distinct N A)` (`distinct[N]<>`: `(distinct N)`) |
| `loc(L)` | `(loc L)` |
| `#d.x<...>`, `#d<...> : T` | `(opaque-attr "d" "x<...>")`, `(opaque-attr "d" "..." T)` |

Locations: `unknown` `unknown-loc`; `"f":1:2` `(file-loc "f" 1 2)` (`"f":1` `(file-loc "f" 1)`; a range `"f":1:2 to 3:4`
`(file-loc "f" 1 2 3 4)`, `to :9` `(file-loc "f" 1 2 nil 9)`); `"n"` and `"n"(L)` `(name-loc "n")`, `(name-loc "n" L)`;
`callsite(A at B)` `(callsite-loc A B)`; `fused[L...]`, `fused<M>[L...]` `(fused-loc [L ...])`, `(fused-loc [L ...] M)`;
`#loc0` `(attr-alias "loc0")` (a trailing location's alias may be defined later in the section, as MLIR allows).

## 5. Operations and the top level

```
(op [RESULTS] NAME [OPERANDS] :succ [BLOCK ...] :props P :regions [REGION ...] :attrs {..} :type T :loc L)
(region (block NAME [[%a T] [%b T L] ...] OP ...) ...)
```

The keys after the operands are present only when written, in that order: `:succ` the successors, `:props` the properties
`<{...}>` (an attribute, usually a dictionary), `:regions` the regions, `:attrs` the attribute dictionary (a written `{}` is
`{}`), `:type` the function type (or `(type-alias "n")` naming one), `:loc` the trailing location. A region with no block is
`(region)`; an unlabeled entry block's name is `nil`; a block argument with a location carries it third. A successor with
arguments is not generic syntax (the generic form has none), and is not read.

The top level: `(attr-alias-def "n" A)` for `#n = A`, `(type-alias-def "n" T)` for `!n = T`, and the file metadata
`{-# k: {name: {key: v}} #-}` (`dialect_resources`, `external_resources`) as `(file-metadata [[:k [[:name [["key" v] ...]]
...]] ...])`, a value a string (a resource blob `"0x..."`), a boolean or `(token "text")` for any other token.

A file's `.ae` (`bin/repr-mlir read`): the header `(mlir/unit {:format :text :sections N})`, each section after
`(mlir/section I)`, its forms one a line (an operation with regions over lines, indented), and in mode `:full` a last line
`#_(mlir/layer {...})` (§6), which the Clojure reader skips: the forms read alone are the forms.

The parse's nesting is bounded (queue 847, after-tag 74): each of these opens a level in the parser's state, given back
however it ends: a region's body (the generic and the custom forms' regions alike), an attribute, a type, a location, a dense
literal's nested list or complex element, an affine expression's operand and each operator of its chains (upstream's
recursive descent: `d0 + d0 + ...` nests one level an operator), and LLVM's types (dispatchParse). Past `lex/*max-nest*`,
1,000, the parse is refused by name: an ex-info "L:C: the parse nests D deep, past MAX-NEST (M)", ex-data
`{:mlir/refused :nest :depth D :max-nest M :at P :line L :col C}`, never an `:mlir/error` (MLIR has no such error).
`REPR_MLIR_MAX_NEST` names another bound: decimal digits naming 1 to 2^63-1, anything else refused naming the variable at the
namespace's load. The bound only refuses: a text it reads reads to the forms it read to before.

A level is charged what it costs the evaluated reader (queue 847's review, H1; `lex/charged`, as 835 charges repr/clojure's
syntax-quote levels): a region's body, an attribute, a type and an LLVM type (dispatchParse) 2, a dialect type's or
attribute's custom parse (the `!emitc.ptr<...>` kind) 2, the test dialect's recursive type in itself (`test_rec<a, test_rec<b, ...>>`, 3 calls) 1, a custom operation 1 beside its region's 2; a dense list, a
location, an affine operand or operator 1. The two margins, measured on this tree:

- From the corpus to the bound: the deepest charged nesting of mlir/test's 2,937 files (21,126 sections) is 56
  (Dialect/OpenACC/acc-specialize-for-host-deep-nesting.mlir), 18 times under 1,000; every section reads to the same forms,
  the same errors and the same messages as before the bound.
- From the bound to the evaluator's stack (10,000 evaluated calls): each kind's calls a level against its charge, the
  ratio the levels the stack holds over the levels the bound takes: dialect types (`!emitc.ptr<`) 17 calls for 4, 2.35;
  dense lists, fused locations and sparse literals 4 for 1, 2.50; function types 7 for 2, 2.85; custom modules
  (`builtin.module {`) 10 for 3, 3.00; generic operations in custom regions 16 for 5, 3.12; `func.func` in modules 19 for
  6, 3.15; regions, arrays, dictionaries, types and typed attributes 6 for 2, 3.33; `scf.if` and `scf.execute_region` 8 for
  3, 3.74; LLVM arrays (`!llvm.array<`) 17 for 8, 4.70; affine expressions 4.99 or more; locations, LLVM structs and
  shaped types 6.65 or more; a dialect attribute's parameter parsed by its own definition's parser (below) 22 for 6 a loop
annotation's level (2 parses), 2.72, and 11 for 3 a nested alias's, 2.72; an alias chain's link (each alias a form
  of the last, below) 3 for 1, 3.33, a `tuple<>`, an array or a dictionary, 7 for 2, 2.86, an LLVM struct, and 4 for 1, 2.50, the least
  (LLVM arrays, `!emitc.ptr`, loop annotations); `test_rec` 3 for 1, 3.34. Every kind is refused by name at the bound with at least twice the stack's room; the review's
  1,200 nested modules and 1,200 generic regions through `bin/repr-mlir read` are refused, "the parse nests 1002 deep".

The open levels are counted on the thread as well as in the state: a text parsed again from a string through a fresh state
(format's dialect-type parameters, wrap-dialect-type, smt's function parts) starts at the levels open around it, and a
refusal inside such a re-parse propagates (format's catches rethrow it) rather than falling back to an opaque form. A
dialect symbol's `<...>` body is scanned once (the ends of the brackets it passes kept in the state), so that a million
nested dialect types are refused in seconds.

The custom forms' recursions and the aliases (queue 857, after-tag 166):

- A dialect attribute's or type's parameter written stripped is parsed by the definition the schema names (attrs'
  `parse-field`), which may be its own (test's `nested_alias`) or one that names it back (LLVM's `loop_annotation` and its
  `loop_vectorize`, `loop_unroll`, `loop_unroll_and_jam` and `loop_distribute`, the `followup*` parameters): such a parse is
  charged 3, so that `#llvm.loop_annotation<vectorize = <followupAll = <...>>>` (6 a level) and `#test.nested_alias<"a", <...>>`
  (3 a level), which died of the evaluator's StackOverflowError at 2,000 deep, are refused by name. The other recursions on a
  schema (props' values, parse-field's lists and optional attributes) are bounded by the schema itself: of the 537 definitions
  and the properties' families, the deepest nests 3 (props) and 2 (fields), no text deeper.
- names/canon, which compares a type through its aliases (a function type's alias checked against its use), opens a level a
  list of the form it expands, the vectors and maps directly in it with it, and a level any other vector or map (a nested array, a
  struct's body, a dictionary): a chain of N aliases each wrapping the last (`!tK = tuple<!tK-1>`), which overflowed at 20,000,
  nests N + 1 and is refused at the bound. No kind of type or attribute is charged more there than its parse charged it (with every
  map and vector charged, four were: LLVM structs 332 to 495 deep, data layouts, fused locations and `test_rec` were refused through
  an alias and read when written), so a type that reads where an alias of it stands is not refused for the alias; bounds_test's
  written-and-by-alias holds it kind by kind.
- An alias whose value is another alias (`!t2 = !t1`) is followed in a loop by one resolver, `lex/alias-end` (after-tag 193), up to
  `lex/*max-nest*` links; past that, the refusal by name "L:C: an alias chain of more than MAX-NEST (M) links (!NAME)", ex-data
  `{:mlir/refused :alias-chain :links N :max-nest M :at P :line L :col C}`: the alias the text uses, at its use, where a nesting
  refused in canon's expansion stands too (the alias's form has its place as metadata, `:mlir/at`); a printer's refusal has no place. A
  chain cannot cycle (an alias is defined before its use). Every path that looks through an alias goes by it (`lex/resolve-alias`,
  and `resolve-type-alias` and `resolve-attr-alias` of lex, asm and ops/common); each had its own loop, which stopped silently, after 64
  links (names, ops/common, ops/build), 32 (builtin_checked), 16 (format's transformers, ops/infer) or 1 (builtin's type-first dense
  and sparse literals, format's and attrs' checks of a kind or a class, format's functional type, the generic tail of a custom
  operation, xegpu's layouts, a map printed bare): two links were enough for a valid text's wrong error, or for a wrong text
  read. The walks that apply a whole section's definitions go by it too (the `resolve-aliases` of asmprinter, bytecode_write and
  ops/verify_util, and arbace.mlir.verify's, which stopped at 64): they recursed a link at a time and died of the evaluator's stack between
  4,000 and 12,000 links.
- Where a type or an attribute is looked at, it is seen through its aliases (task 876; 193's review, findings 1 to 6, and the places
  the task lists); the forms keep the alias as written. The aliases in scope are the parser's while a section is read
  (`lex/*alias-scope*`, bound by generic's `parse-section`), and the section's definitions while its forms are walked or verified
  (asm's `section-items` and `verify-result`). `lex/seen` sees one form through its chain (a check of a kind, a width, a shape);
  `lex/seen-all` sees the whole form (two types compared as MLIR's uniqued objects compare, `ops/common/same-type?`). An opaque
  dialect body's `!name` and `#name` are expanded by the section walks (`print/opaque-aliases-expanded`; MLIR's dialect parser
  sees the aliases' values), not in the forms. Proposed by the author, not ruled: the scope as a dynamic binding rather than an
  argument through every check (the checks' signatures unchanged); the judge's PRINT differences of `emitc.load : !w` and
  `async.runtime.store : !v` are the judge's substitution, not the reader's (MLIR prints the alias where the forms keep it).
- A custom form's trailing function type through an alias (after-tag 218; proposed, not ruled; MLIR's sources read, not an
  oracle's answer): llvm.alloca, tosa.while_loop,
  tosa.cond_if and the ops of parseWithEnumHandling (tosa.argmax), test.pretty_printed_region's `start` form and generic tail
  and toy's binary ops read since task 876 (ops/common's `fn-type?`, `fn-inputs` and `fn-results` through `lex/seen`), as the
  format's `functional-type`, spirv's one-result ops in parentheses, emitc.expression, scf.while, transform's
  MultitileSizesTypes and func.call_indirect did before (bounds_test's rows "218 C" and "218 R"). The op's form holds the
  operand and result types its parse takes from the function type (getInputs, getResults: MLIR's OperationState holds no
  function type), not the alias; the alias is the layer's spelling (§6), so the text prints back byte for byte. MLIR's
  printer keeps no alias of the text (its aliases are the dialects' getAlias, and BuiltinDialect.cpp:61-69 gives one only to
  a tuple of more than 16 types): by AllocaOp::print (LLVMDialect.cpp:391-407, building `FunctionType::get` from the operand's
  and the result's types), mlir-opt prints `llvm.alloca %arg0 x i32 : (i32) -> !llvm.ptr`, as the canonical print does. Holding
  `(type-alias "q")` as the op's `:type`, as the generic form does, would need the ports of toy's printBinaryOp and spirv's
  printOneResultOp to print otherwise than MLIR's (`!q` for their one type, the parenthesized form); the author recommends
  against it. The sources cited are LLVM 23.1.5's (`mlir/`, the pinned extraction); no mlir-opt ran (MLS18 (b)). The
  bundle of after-tag 218's 15 probes for the by-hand oracle (doc/mlir/ORACLE.md; `mlir-oracle-bundle-218.tar.xz`, SHA-256
  `ff40aaac831d83bb8673af647489e91f03ed641ed6b7f0de5ec7e80b636dce40`, the cases' expectations in its README) is not run
  yet: this note and the next stand on the sources until its results, the pin winning where 23.1.7 differs (class
  `:version-23.1.7`). Open for that run: whether Homebrew's mlir-opt registers the test dialect (mlir/test/lib), which the
  probes of test.pretty_printed_region need.
- An attribute or a type the form keeps as an alias is printed as written where MLIR's printer writes a value taken from it
  (after-tag 218; proposed, not ruled; MLIR's sources read, not an oracle's answer, pending the bundle above):
  spirv.GlobalVariable's `built_in(#q)` (MLIR writes the string's value: SPIRVOps.cpp:133-154, printVariableDecorations, and
  SPIRVParsingUtils.cpp:42-48 parses a string attribute there, an alias too) and a quant type's storage `!q` (MLIR writes
  `i8`, from the width: Quant/IR/TypeParser.cpp:558-563, printStorageType; its parseStorageType takes any type, :28), as the
  generic print writes them; else the round trip's canonical print reads again to another form. Where MLIR's printer leaves
  out a default seen through its alias (task 876's genNonDefaultValueCheck, OpFormatGen.cpp:1987, comparing the attribute's
  value), the round trip's judge takes the alias as the default (format's `drop-elided-defaults`, DECISION 633-D2).
  bounds_test's `:plain` rows pass the round trip (bin/repr-mlir roundtrip's judge) at 1 and 1,000 links.
- One expansion for every walk (after-tag 194, 219, 220; proposed, not ruled): `lex/expand-aliases` expands each alias once a call
  and shares it, counts the levels inside the aliases' expansions and refuses past `lex/*max-nest*` by name
  (`{:mlir/refused :nest}`), a memo's hit charged its height. names/canon keeps its own walk, its expansions memoized in the
  parser's state (slot 17, `lex/alias-memo`) with their heights: `!tN = tuple<!tN-1, !tN-1>`, which doubled at every alias (16
  in 1.6 s, 22 in about 100 s at 2b57210ca), reads 40 in 28 ms. asmprinter's, verify_util's, bytecode_write's and
  arbace.mlir.verify's walks, and arbace.mlir.llvm's, verify-ods's, held-ir's and def-invariants' resolvers go by it (the last
  three stopped at 64 links or levels, a cycle or `::unresolved` for a valid text).
- The bytecode reader's regions (after-tag 198; proposed, not ruled) are charged as the text reader charges a region's body, 2
  against `lex/*max-nest*`, so that the bytecode of every text the reader reads reads back (mlir-opt's module around 499
  nested regions is the 500th, 1,000 charged); past it, "repr/mlir bytecode: the regions nest D deep, past MAX-NEST (M)",
  ex-data `{:mlir/refused :nest :depth D :max-nest M :at BYTE :bc/refuse {:what :nest ...}}`. They recursed uncounted and died
  of StackOverflowError between 1,600 and 1,800 nested regions (3.2 to 3.6 times the bound). A lazily loaded op's regions are
  read at its depth. MLIR's reader keeps its own stack and has no bound.

Every section of mlir/test reads to the same forms, errors and messages with these as before them (21,126 sections). Held by
`bin/repr-mlir bounds`
(test/mlir/bounds_test.ae: every kind 1,000,000 deep refused, as deep as the bound takes read, one level more refused),
which mlir-essential runs.

## 6. Mode :full

Mode `:full` keeps beside the forms what makes the text byte for byte, as repr/llvm's and repr/wasm's do. The canonical
print is a list of items: a top-level alias or metadata, an operation without regions, and for one with regions its head
(up to its `({`), each block label, each `}, {` between regions and its tail (`})` with the attributes, type and location);
items join with the canonical gap (none before the first, then a newline and two spaces a depth), the text ends with one
newline. The reader records each item's span; the layer keeps, item by item:

- the **gap** before it when it is not the canonical one: comments, blank lines, the RUN and CHECK lines, `// -----`'s line's
  rest (a section starts after the marker's 8th char: C1's windows, never renumbered), spacing and indentation;
- the item's **text** when it is not the canonical print, with the mark of the canonical print it replaces (`arbace.repr.kept`: the print
  itself, or a long one's SHA-256): a custom spacing,
  a hexadecimal spelling, `i007`, a named affine dimension, attributes out of order, a written `%r:1`, a comment inside an
  item. An item whose form changed since (an edited `.ae`) prints canonically, its text dropped (the mark no longer matches);
  a section whose item count changed prints canonically whole, its first gap kept;
- the **end**: the text after the last item when it is not one newline.

A file's layer is `{:sections [LAYER ...] :head H :seps [S ...] :tail T}`: the text before the first section, the text
between sections (the marker and what the splitter leaves out) and after the last. Everything the forms do not say is the
layer's: custom or generic is kept per item by its text (an item read is always generic in ML3), SSA and block names are
the forms' own, aliases' definitions and uses are forms (`attr-alias-def`, `attr-alias`), and the `// -----` separators the
file layer's.

`bin/repr-mlir print --generic` (the default) prints the forms without the layer; `--full` with it.

Metadata is no part of the forms. The reader marks the operations it builds in their forms' metadata (`:mlir/form`, which
`asm/op-flags` reads into the layer's `:ops`), but a printer asks the flags (`asm/written-as`), never the metadata: forms read back
from text (the `.ae` text; the core's units, doc/core/SPEC.md) have none, and must print as the reader's forms do (CR1 found
`linalg.map`'s and `linalg.reduce`'s short forms chosen by metadata, doc/core/SPEC.md §9).

## 7. The levels and their verdicts

Each section of a corpus is a case `FILE#N` (test/mlir/corpus-tier.tsv's file and 0-based index; the samples
`samples/read-samples.mlir#N`). Every non-pass is in a class of test/mlir/divergences-read.edn (goi's format: `:ids`, else the
first `:match` on the reason); the judge is test/mlir/read_judge.ae (wasm's shape: a recorded `:pass` must pass, every case
recorded, `--record` rewrites the run's corpora's rows).
Since queue 633's D5 the core conversions' inputs are a corpus of the read level's default too, `Conversion/FILE#N`
(test/mlir/corpus-conversion.tsv's; DECISION 633-D8 in doc/mlir/FORMAT.md).

**Queue 871, ruled (the user, 2026-12-21, "accept with the additions"):** 871's decisions (a)-(f) stand, each with the
review's addition: (a) the known-row form `{:status S :reason R}`, plus an optional `:detail RE` that the result's detail must
match (F4, item 300); (b) a bare reason excuses nothing, Go's forms converted (f); (c) rule 1's exemptions (the source itself,
the sides of one process), plus a "no form" guard where the read always yields a wrapper form (Haskell, Rust, C++; Java since
item 324, doc/classes/PRINTER-NOTES.md); (d) each judge's plan as built, with the floor against an empty plan; (e) C's and
Python's class -> levels tables moved into the known files, each class's `:levels`; (f) Go's level -> status map, with reap's
reader, a reap self-test case and a check of the listed levels and statuses. F5, ruled "in each crop's fragment":
`test/judges/mlir.bash` runs as the gate step `mlir-rt-judges` (test/gate/crops/mlir.edn and test/gate/steps.edn), when the
crop's paths change.

Queue 871's rules (after-tag 214 and 215; ruled by the user (2026-12-21, "accept with the additions")): every planned case has
its row (the run's list, read.bash's run.tsv, and the ids of `--only`'s list: an id the corpora's lists lack, or a check
that died without its line, fails as `no line: ID`; a run that planned cases and wrote no row fails; `--record` writes no
record from such a run), and a recorded non-pass keeps its class (the class of its recorded reason): a non-pass of another
class fails as `recorded as C, now C2`. Two empty sides cannot meet here: the judge compares in one process the source
section with its print and reread, and an empty section is an empty program. Planted cases: test/judges/mlir.bash.

### 7.1 The read level (`bin/repr-mlir roundtrip`)

A section passes when it reads in `:full`, its `.ae` text reads back to the same forms and layer, they print back byte for
byte, and its generic print reads again to the same forms and prints the same. Otherwise the row's reason is:

- `custom: OP (dialect D) at line L:C`: the first operation in a custom form (class `:custom-syntax`, deferred to ML4);
- `read error at line L:C: MESSAGE`, with `(the section expects errors)` when the section is an invalid case (it has
  `expected-error` lines, or its file's RUN line runs the tool under `not`; class `:expects-errors`, by design: what the parser
  rejects the reader rejects, its messages the diagnostics level's, survey §6.3); a read error in a section that does not
  expect one is unclassed: a failure;
- `ae: ...`, `full: ...`, `generic: ...`: the judge that failed (unclassed).

Lines are the file's (C1's windows). Records: test/mlir/read-results.edn.

### 7.2 The negative controls (test/mlir/controls-read.txt)

The check's own judges on wrong inputs (doc/GATE-SURVEY.md, GTS81 (a)): `full`, a section's `:full` print against another
section's bytes; `attr`, a section's forms with one attribute (or property, or alias value) changed, printed generic and read
again, against its forms; `lex`, a section's lexical print against another's bytes. Each `_control/...` must differ and each
`_check/...` (the same comparison on the right input) be the same, else the verb fails.

### 7.3 The lexical level (`bin/repr-mlir check`)

Every section lexed by the Lexer port, a dialect symbol's body taken whole (as the parser takes it), its tokens and the
trivia between them (white space and comments, nothing else) printed back byte for byte, whatever its operations' syntax.
A lexer error is `lex error: L:C: MESSAGE`, classed as in §7.1. Records: test/mlir/lex-results.edn.

### 7.4 The census (`bin/repr-mlir check --census`)

For ML4, over the sections the read level lists as custom: test/mlir/custom-census.edn counts the sections that use each
custom operation, each dialect and each dialect attribute or type, and orders the operations greedily by the sections every
custom operation of which is then taken (`:unlock`, cumulative). The rule is lexical (`census-section`): a statement's first
bare or keyword token at a line's start, or after the `=` of a statement that starts with `%`, whose name has a dialect
prefix or is `module`, `return` or `unrealized_conversion_cast`; dialect symbols are the `#`/`!` tokens with a `.` or a `<`.
It is an estimate for ordering, not a reader.

## 8. As built: ML3 (queue 631, burst 1, track C, 2026-12-08)

The pieces: `lex.ae` (Lexer.cpp, Token.cpp: the on-demand lexer with its resets, `4xf32`'s `x` and `0x` dimensions, `@a:`,
the `{-#`/`#-}` tokens, the keywords), `builtin.ae` (TypeParser.cpp, AttributeParser.cpp, LocationParser.cpp,
DialectSymbolParser.cpp: every builtin type, attribute and location, the extended symbols' alias, pretty and opaque forms
and an attribute's trailing `: type`), `affine.ae` (AffineParser.cpp and the printer's precedence), `generic.ae`
(Parser.cpp: the generic operation, regions, blocks and their arguments, successors, properties, the attribute dictionary,
the function type, the trailing location, the top level's aliases and file metadata), `print.ae` (the generic print's items),
`full.ae` (the layer), `mlir.ae` (the file, the sections, the `.ae` text, the levels and the command). The sections are C1's:
`arbace.mlir.corpus.split` for a file, test/mlir/corpus-tier.tsv for the tier (the reader's own splitter, written first, gave
the same 9,343 windows on the 1,136 files and was replaced by C1's).

Results at the pin (`bin/repr-mlir roundtrip`, `bin/repr-mlir check --census`):

| level | sections | pass | classed |
|---|---|---|---|
| read, core tier | 9,343 | 171 | 9,098 `:custom-syntax`, 74 `:expects-errors` |
| read, samples | 10 | 10 | |
| lexical, core tier | 9,343 | 9,332 | 11 `:expects-errors` |
| lexical, samples | 10 | 10 | |

No section of the tier that does not expect errors fails to read: every non-pass is a custom form (ML4's) or an invalid
case the parser rejects. The custom forms start with `func.func` (7,047 sections' first), `llvm.func` (1,266), `module`
(448), `llvm.mlir.global` (79), `omp.declare_reduction` (50), `gpu.module` (41), ...; 1,790 distinct custom operations in
9,098 sections; taking `func.func`, `return`, `llvm.func`, `llvm.return` and `module` alone unlocks 940 sections, and the
census's next 35 operations 2,200 (test/mlir/custom-census.edn's `:unlock`).

Speed and memory (the host's arm64 VM, 4 threads in one process, GOMEMLIMIT 2500 MiB): the read level over the tier 1-2 s
in the process, 4.7 s for the verb with its start, the controls and the judge, peak RSS 0.85 GiB; the lexical level with the
census 9.1 s, 1.0 GiB.

The oracles: `/usr/lib/llvm23/bin` (23.1.7) holds no `mlir-opt`, so no case was compared with a live MLIR; the pin's sources
decide every rule, and no 23.1.7 difference was met.

What is left: ML4 (the custom forms, through the format engine over ODS and the hand ports), bytecode (survey §5), the
diagnostics level (the invalid cases' messages against `expected-error`), the other corpora (Conversion, the whole suite).
