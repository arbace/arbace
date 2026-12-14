# The custom-syntax API: the contract between tracks D, E1, E2 and F (queue 633, ML4)

Written by the coordinator before the tracks start, so that the four can work at once. **D owns it**: D implements it
(`arbace/repr/mlir/asm.ae`), copies it into `doc/mlir/ASM-API.md` in its first commit and keeps that file current. The
section "As built" at the end lists what D added or settled since, each change announced on the board. D may change a name or a shape only by announcing it on
the board (`/root/arbace-mac/.tmp/mlir2/board.md`, a dated line). E1, E2 and F code against these names from the start and merge
D's branch `mlir2-D-asm` when the board says its API is in. Everything else (how D implements it, the forms' details, the `:full`
items) is D's to decide.

The rule for every name: **MLIR's C++ method, in kebab-case, with the same arguments in the same order**. The result is returned,
not written to an out parameter. `parse-optional-X` returns nil when X is absent, consuming nothing. A required `parse-X` fails
with MLIR's own message, through `arbace.repr.mlir.lex`'s `fail!`/`wrong-token!`, at the token, as generic.ae does. Each port cites
its source as `;; FILE: Class::method` (paths under `mlir/` at the pin, llvmorg-23.1.5).

## Namespaces and owners

| namespace | owner | what |
|---|---|---|
| `arbace.repr.mlir.asm` | D | the parser and printer API below, OperationState, the registries, the dispatch (default dialects, the `builtin.` fallback) |
| `arbace.repr.mlir.format` | D | the declarative op format engine (OpFormatGen.cpp's semantics, read from `mlir/ods.edn`): both directions |
| `arbace.repr.mlir.dialects` | D creates it | requires every port namespace (one line each, appended by each track): loading it registers everything |
| `arbace.repr.mlir.ops.builtin`, `.func`, `.llvm`, `.memref`, `.vector`, `.bufferization`, `.directives` | E1 | the hand ports of those dialects' C++ custom ops, `function_interface_impl` (FunctionImplementation.cpp), and the core's `custom<...>` directives |
| `arbace.repr.mlir.ops.scf`, `.affine`, `.linalg` | E2 | the hand ports of those dialects' C++ custom ops (affine's map-of-SSA-ids syntax, linalg's named-op and generic parsers) |
| `arbace.repr.mlir.attrs` | F | the declarative attribute and type format engine (AttrOrTypeFormatGen.cpp's semantics), the enum attributes (EnumAttr, EnumInfo, bit enums) |
| `arbace.repr.mlir.attrs.<dialect>` | F | the hand ports of dialects' C++ attribute and type syntax (LLVMTypeSyntax.cpp, the dialects' `parseAttribute`/`parseType`) |

## The parser (`p`): the reader's state

`p` is the parser state of `arbace.repr.mlir.lex` (`state`), the same object generic.ae and builtin.ae take. The functions:

- Punctuation, each with its `parse-optional-` twin: `parse-arrow`, `parse-colon`, `parse-comma`, `parse-equal`, `parse-less`,
  `parse-greater`, `parse-lparen`, `parse-rparen`, `parse-lsquare`, `parse-rsquare`, `parse-lbrace`, `parse-rbrace`,
  `parse-question`, `parse-star`, `parse-plus`, `parse-vertical-bar`; also `parse-optional-ellipsis`.
- Keywords: `(parse-keyword p "kw")`; `(parse-optional-keyword p)` returns the keyword's string or nil; `(parse-optional-keyword p "kw")`
  returns true or nil; `(parse-optional-keyword p ["a" "b"])` returns the one found or nil (the ArrayRef overload);
  `parse-keyword-or-string`, `parse-optional-keyword-or-string`.
- Lists: `(parse-comma-separated-list p delim f)`, where `delim` is one of `:none :paren :square :lt :brace :optional-paren
  :optional-square :optional-lt :optional-brace` (AsmParser::Delimiter) and `f` is called with no arguments for each element.
- Values: `parse-integer`, `parse-optional-integer`, `parse-decimal-integer`, `(parse-float p)`/`(parse-float p type)`, `parse-string`,
  `parse-optional-string`, `parse-symbol-name`, `parse-optional-symbol-name` (each returns the symbol's string: a SymbolNameAttr
  is a string attribute in the forms).
- Attributes and types: `(parse-attribute p)`/`(parse-attribute p type)`, `parse-optional-attribute`,
  `(parse-custom-attribute-with-fallback p type cpp-class)`, `parse-optional-attr-dict`, `parse-optional-attr-dict-with-keyword`
  (each returns `[[name value] ...]` in written order), `parse-type`, `parse-optional-type`, `parse-colon-type`, `parse-colon-type-list`,
  `parse-optional-colon-type-list`, `parse-type-list`, `parse-arrow-type-list`, `parse-optional-arrow-type-list`,
  `(parse-custom-type-with-fallback p cpp-class)`, `(parse-dimension-list p allow-dynamic with-trailing-x)`, `parse-affine-map`,
  `parse-integer-set`, `parse-optional-location-specifier`. The values are the forms of doc/mlir/SPEC.md §3-§4, as builtin.ae makes them.
- Operands and arguments: `parse-operand` returns an UnresolvedOperand, the SSA use's form (`%x`, `%x#1`) as generic.ae's `ssa-use`;
  `parse-optional-operand`; `(parse-operand-list p)`/`(parse-operand-list p delim)`/`(parse-operand-list p n delim)`;
  `parse-trailing-operand-list`; `(parse-argument p allow-type allow-attrs)` and `parse-optional-argument` return
  `{:ssa %x :type T :attrs [[name value] ...] :loc L}` (OpAsmParser::Argument; absent keys absent); `(parse-argument-list p delim
  allow-type allow-attrs)`; `parse-optional-assignment-list` returns `[[lhs-argument rhs-operand] ...]` (scf's `iter_args(%a = %b)`).
- Successors and regions: `parse-successor` returns the block's form, `parse-optional-successor`, `parse-successor-and-use-list` returns
  `[block [operands] [types]]`; `(parse-region p arguments)`, `(parse-region p arguments enable-name-shadowing)` and
  `parse-optional-region` return a region form (doc/mlir/SPEC.md §5), its entry block's arguments the `arguments` given (each an
  Argument map, as above, with its type).
- `(parse-generic-operation p)`: the generic form, as generic.ae reads it.
- Resolution: `(resolve-operand p operand type state)` and `(resolve-operands p operands types state)` (the ArrayRef and the
  single-type overloads: `types` a vector, or one type for all) add the operands and their types to `state`.

## OperationState (`state`)

What a custom parser fills, as mlir::OperationState: `(add-attribute! state name value)`, `(add-types! state [T ...])` (the results'
types), `(add-region! state region)`, `(add-successors! state [block ...])`, and for properties
`(set-property! state name value)`. Operands enter through `resolve-operand(s)`. `state-name` gives the op's full name. D turns a
finished state into the `(op ...)` form of doc/mlir/SPEC.md §5: the same form the op's generic text gives (MLS4 (a): one
vocabulary), the op's inherent attributes split into `:props` as the ODS record says (OpDefinitionsGen's properties), the
`operandSegmentSizes`/`resultSegmentSizes` computed where the op has them.

## The printer (`q`)

`q` is an AsmPrinter over a StringBuilder (D's). The functions, MLIR's OpAsmPrinter in kebab-case: `print-operand`, `print-operands`,
`print-type`, `print-attribute`, `print-attribute-without-type`, `(print-optional-attr-dict q attrs elided)`,
`(print-optional-attr-dict-with-keyword q attrs elided)`, `(print-region q region print-entry-block-args print-block-terminators
print-empty-block)`, `print-successor`, `print-successor-and-use-list`, `print-symbol-name`, `print-keyword-or-string`,
`print-new-line`, `print-functional-type`, `print-arrow-type-list`, `print-optional-arrow-type-list`, `(print-string q s)` for raw
text. An op's parts come from its form through `op-name`, `op-operands`, `op-results`, `op-operand-types`, `op-result-types`,
`(op-attr o "name")` (the properties first, then the attributes), `op-attrs`, `op-regions`, `op-successors`.

## The registries

- `(register-op! "func.func" {:parse f :print g})`, where `(f p state)` parses the op's custom form after its name (Op::parse) and
  `(g q op)` prints it after the name (Op::print). Optional keys: `:default-dialect "func"` (OpAsmOpInterface::getDefaultDialect,
  used inside the op's regions), `:asm-result-names f`, `:asm-block-argument-names f` (the hooks ML7 needs; register them when cheap).
- `(register-directive! "DynamicIndexList" {:parse f :print g})`, where `(f p & args)` is the C++ `parseDynamicIndexList(OpAsmParser&, ...)`
  with the directive's parameters in the order the format writes them and returns their values as a vector in the same order, and
  `(g q op & args)` is the printer. The format engine (D) calls these for `custom<Name>(...)`.
- `(register-dialect! "llvm" {:parse-attribute f :print-attribute g :parse-type f :print-type g})`: a dialect's C++
  `Dialect::parseAttribute`/`parseType` hooks, called for `#llvm.x<...>`/`!llvm.x<...>` and for the stripped forms in op formats.
  `(register-attr-def! "llvm" "linkage" {...})` and `(register-type-def! "llvm" "ptr" {...})`: one definition's parser and printer
  (an AttrDef or TypeDef's `parse`/`print`, or its declarative format's, as F's engine makes them). A symbol of an unregistered
  dialect stays opaque, as today.

Lookups go through the registries only (no namespace requires D's code on E's or F's), so every branch runs without the others:
an op without a parser still throws `{:mlir/custom ...}`, and an attribute or type without one falls back to the generic parse.

## As built (D, `arbace.repr.mlir.asm`; the board's answers of 2026-12-08)

The contract above holds as written; these are its additions and the points it left open, settled.

**Parser.**
- `(get-name-loc p)`, `(get-current-location p)`: offsets in the section's text. `(emit-error p msg)`, `(emit-error p loc msg)`:
  fails at `loc` with MLIR's message prefixed `custom op 'NAME' ` inside a custom op (CustomOpAsmParser::emitError). Required
  `parse-X`s that MLIR fails through the AsmParser's emitError (`parse-keyword`, `parse-integer`, ...) carry the prefix; those that
  fail through Parser::parseToken (`parse-colon`, ...) do not, as in MLIR.
- `(parse-keyword p)`: AsmParser::parseKeyword(StringRef*), the keyword or `expected valid keyword`.
- `parse-integer`, `parse-optional-integer`: a long (a bigint past 64 bits), hexadecimal accepted; `parse-decimal-integer`.
- `(parse-float p)`, `(parse-float p type)`: the literal's spelling, a string (`"-1.5"`), as `(float "..")` keeps it.
- `(parse-attribute p type)`: with a type, an integer, float, string, elements literal or dialect attribute takes it and no
  `: TYPE` is read (Parser::parseAttribute(Type)): `5` with `i64` is `(int 5 i64)`, the form the generic `5 : i64` reads to.
- `parse-optional-attr-dict`, `parse-optional-attr-dict-with-keyword`: `[[NAME value] ...]`, NAME a string, `[]` when absent.
- `(attr-alias-value p "map")`, `(type-alias-value p "t")`: an alias's form (the section's aliases defined so far).
- `(parse-attribute-text p s)`, `(parse-attribute-text p s type)`, `(parse-type-text p s)`: a string parsed in p's alias
  context; `(attribute-text a)`, `(type-text t)`: a form's canonical text (the registered form printers included).
- `(parse-custom-attribute-with-fallback p type cpp-class)` and `(parse-custom-type-with-fallback p cpp-class)` look the class up
  in `(register-attr-class! "LinkageAttr" {:parse (f p type)})` / `(register-type-class! "LLVMPointerType" {:parse (f p)})`
  (an AttrDef's or TypeDef's own `parse`, after its mnemonic), else the generic parse.
- `(resolve-operands p operands types loc state)`: the five-argument form reports a count mismatch at `loc` (nil: the op's name,
  as an invalid SMLoc does; the four-argument form's).
- `(parse-generic-operation p)`: a nested op in the generic form.

**OperationState.** `state` is a mutable map. Beside the contract's: `add-type!`, `add-successor!`, `(add-attributes! state
[[name value] ...])`, `(state-attr state "name")`, `state-operands`, `state-types`. Names are strings (keywords accepted). The
conversion: every attribute ODS declares in the op's arguments (and `operandSegmentSizes`/`resultSegmentSizes` with
AttrSizedOperandSegments/AttrSizedResultSegments, and ODS properties) goes into `:props`, the rest into `:attrs`, as
Operation::setAttrs splits them (every dialect uses properties at the pin); duplicates fail `attribute 'X' occurs more than once in
the attribute list` at the op's name; the defaults of ODS's DefaultValuedAttr are filled in (Operation::create's
populateDefaultAttrs, the format engine's evaluator of their builder calls); the trailing `loc(...)` is read after the parser, then
the result count checked (`operation defines N results but was provided M to bind`).

**An op not written.** `(implicit-op form)` marks a form built by a parser (SingleBlockImplicitTerminator's yield). Equality is
unchanged (metadata); mode :full records per op whether it was written custom, generic or not at all (the layer's `:ops`), so
`print-region` with `print-block-terminators` false still prints in :full a terminator that was written, and never one that was not.

**Registries.**
- `(register-op! "builtin.module" {:default-dialect "builtin"})` without `:parse`/`:print`: the format engine reads and prints the
  op, its regions see the default dialect. D keeps OpAsmOpInterface::getDefaultDialect's table of the ops whose default dialect is
  C++ (`builtin.module`, `func.func`, `async.func`, emitc's, shape's, `transform.sequence`/`foreach`/`with_pdl_patterns`,
  `pdl.pattern`/`rewrite`); a registration's `:default-dialect` wins.
- `register-directive!`: looked up as `"DIALECT.Name"` (the op's dialect) first, then `"Name"`.
- `(op-def "scf.yield")`: the op's mlir/ods.edn entry; `(op-has-trait? "scf.yield" "::mlir::OpTrait::IsTerminator")` (the C++
  name or the def name).
- Dialect values: builtin's parseExtendedAttr/parseExtendedType call the registry as MLIR calls the dialect: an attribute's
  trailing `: T` is read first, then the lexer is reset to the symbol's data (after `#d.`/`!d.`, or inside `#d<...>`; the same text
  and aliases) and the dialect's `:parse-attribute (f p type)` / `:parse-type (f p)` runs; with no dialect hook but defs registered
  (`register-attr-def!`/`register-type-def!`), D reads the mnemonic and calls the def's `:parse` after it (generatedAttributeParser);
  an unknown mnemonic or no registration stays `(opaque-attr ...)`/`(opaque-type ...)`.
- `(register-form-printer! HEAD f)`: the printer of a form that is not builtin's, by its head; `f` of the form returns its whole
  text (`#llvm.linkage<internal>`). The generic print and every printer use it (print.ae's `attr-str`, `type-str`).

**Printer.** `q` is D's printer of a section's items. Beside the contract's: `(print-region-argument q arg attrs omit-type)`, `arg`
`[%a T]` or `[%a T L]`; `(print-optional-location-specifier q loc)`; `(print-operand q v)`; `op-props`, `op-discardable-attrs`,
`op-loc`, `op-name` (the full name, a string). `op-attrs` is Operation::getAttrs(): the properties and the attributes merged,
sorted by name, `[[NAME value] ...]`, NAME a string. The framework prints the results, the name (the default dialect's prefix
dropped, OpState::printOpName) and the trailing location; an op's printer prints what follows the name, its leading space
included. `print-region`'s `{` ends the op's current mode :full item and its `}` starts the next.

**Additions of 2026-12-08, after the first merge (the board's 09:09:54Z line).**
- Printer: `(attr-alias-value q "map")`, `(type-alias-value q "t")` work on a printer too (the section's alias definitions,
  collected when the printer is made). Mode :full's flags (how each op was written) are looked up by the op itself (its pre-order
  index in the section's forms, by identity), whatever order a printer visits the ops in or leaves out (scf.index_switch prints
  its case regions before the default region ODS lists first; linalg's named ops never print their built region); an op a
  printer makes itself counts as generic. `(nested-written? q)`: in :full, true when an op nested in the op
  being printed was written (custom or generic), nil canonically (a printer whose short form leaves its body out takes it in :full
  only when no nested op was written). `(print-custom-or-generic-op q op)`: OperationPrinter::printCustomOrGenericOp, the op inline in
  the current item (custom when it was read custom, canonically when a printer exists; generic otherwise, without regions).
- `(parse-comma-separated-list p delim f context-message)`: the message follows `expected ']'` as in Parser::parseCommaSeparatedList.
- `parse-affine-map`, `parse-integer-set`: the bare inline map or set (Parser::parseAffineMapReference, parseIntegerSetReference),
  its form the one inside `affine_map<...>`/`affine_set<...>`.
- A string attribute with type `none` is the plain string (StringAttr::get(val, NoneType) is StringAttr::get(ctx, val)), in the
  generic read too.
- Dialect values: a port's `(ex-info MSG {:mlir/unported WHAT})` thrown from a dialect or def parser keeps the symbol opaque (an
  `{:mlir/error ...}` stays an error). `register-attr-def!`/`register-type-def!` with `:cpp-class` and `:print-stripped (fn [form]
  text)`: `(attr-class-parser C)`, `(type-class-parser C)`, `(attr-class-printer C)`, `(type-class-printer C)` find them by class (with
  or without its namespaces); the format engine's parseCustomAttributeWithFallback and printStrippedAttrOrType use them.
- `(refuse! p why detail)`: stops the read at the custom op being parsed, the section listed with the reason (`why` :format,
  :custom-directive or :custom-cpp; the read level's row `custom format: OP: DETAIL`, `custom directive: OP: DETAIL`), never guessed.
- `(arbace.repr.mlir.format/register-infer-return-types! "dialect.op" (fn [p state] types))`: a port of an op's C++
  inferReturnTypes, for a declarative format whose results are inferred (InferTypeOpInterface) and that the traits do not decide;
  `state-operands`, `state-operand-types`, `state-attr`, `state-attrs` read the state.
- `(canonical-text forms flags)`: ML4's canonical print, the ops read custom printed custom, the others generic (`flags` the layer's
  `:ops`); `(section-items forms flags mode)`, mode `:full` or `:canonical`.

**Additions of 2026-12-08, the tracks' requests of 09:12-09:26 (`8fc06947a`).**
- Verification before the canonical print (AsmPrinter.cpp's verifyOpAndAdjustFlags: an op that fails `verify` prints generic, and all
  it holds with it): `register-op!` takes `:verify (fn [op] -> nil or the C++ message)`, and `asm/verify-hook` is an atom for a whole
  section's verifier (`(reset! asm/verify-hook (fn [forms] -> nil or MSG))`, track M's). `(verify-failure forms)` is the first
  message (the registrations in pre-order, then the hook); `canonical-text` prints the whole section generic when there is one.
- `parse-optional-assignment-list` allows the empty list `()` (parseCommaSeparatedListUntil's allowEmptyList).
- `(parse-operand p false)` and every argument read (`parse-argument`, block arguments): a `#N` after the name fails `result number not
  allowed in argument list` at the `#` (Parser::parseSSAUse).
- `(parse-float p)`, `(parse-float p type)`: Parser::parseFloatFromLiteral: a float literal, or a hexadecimal integer literal (the
  float's bits) without a leading minus (`hexadecimal float literal should not have a leading minus`) and at most the type's width
  (`hexadecimal float constant out of range for type`; `type` a float type's symbol, `f32`, `bf16`, `f80`, ..., nil IEEEdouble's 64:
  parseFloat(double&)); a decimal integer fails `unexpected decimal integer literal for a floating point value`, with or without type.
- Source positions as metadata (equality and the .ae unchanged): every op form carries `{:mlir/at N}`, N the section offset of its
  name token (generic and custom; MLIR's op location), and every SSA symbol the reader makes, uses (`ssa-use`, `parse-operand`),
  arguments (block arguments, `parse-argument`'s `:ssa`) and results, `{:mlir/at N}` at its token.

**Additions of 2026-12-08, the requests of 09:34-09:43 (E2's).**
- `resolve-operands` with a vector of types says what OpAsmParser::resolveOperands says at llvmorg-23.1.5 (OpImplementation.h:1691-1706):
  `number of operands and types do not match: got N operands and M types`, at `loc`, else at the op's name (the four-argument form
  passes none). The older `N operands present, but expected M` is gone.
- `(full? q)`: whether the printer prints mode :full (each op as written) rather than the canonical text.
- The builtin integer attribute (`parse-attribute`, with or without a type, and every generic attribute) checks what
  Parser::parseDecOrHexAttr and buildAttributeAPInt check (AttributeParser.cpp:361-444): a decimal literal of a float type (also a
  type after `:`) `unexpected decimal integer literal for a floating point value`; a negative literal of an unsigned type `negative
  integer literal not valid for unsigned integer type`; a value outside the type's width (index: 64), a positive one with the sign
  bit set for a signed or index type, or a negative one (`-0` included) whose negation does not set it: `integer constant out of
  range for attribute`, at the integer token. Dense elements are not checked yet (TensorLiteralParser's own message).

**Additions of 2026-12-08, D2 (queue 633: ODS properties, inferReturnTypes, the generic read's defaults).**
- `parse-optional-integer` and `parse-integer` take the keywords `false` and `true` as 0 and 1 (Parser::parseOptionalInteger), as
  BoolProp's parser needs.
- `arbace.repr.mlir.props` (D's): the ODS property families of `Properties.td` and `EnumAttr.td` interpreted from `mlir/ods.edn`'s
  property records (doc/mlir/FORMAT.md, "Properties"). `(family constraint-key)` and `(entry-family {:name :constraint})`: the family
  `{:kind :unit|:bool|:int|:string|:enum ...}` or `{:refuse REASON}`; `(parse-value p fam optional)` (the parser, or the optional
  parser: nil when absent), `(print-text fam v)` (the printer), `(to-attr fam v)` (convertToAttribute: the form a property holds in
  `:props`, as getPropertiesAsAttr gives it), `(from-attr fam a)` (convertFromAttribute; `:arbace.repr.mlir.props/fail` when it
  fails), `(init-attr fam)` (the storage's initial value as its attribute), `unit?`, `has-default?`, `optionally-parsed?`.
- `arbace.repr.mlir.ops.infer` (D's) registers the inferReturnTypes ports of vector.shuffle and bufferization.dealloc; a port that
  cannot decide calls `refuse!`, one that finds the C++ error fails at the op's name (emitOptionalError(result.location, ...)).
- Mode :full and empty regions: a region read as `{}` and kept without blocks in the op's form is part of the op's item (no `{`/`}`
  split; parse-region notes it, parse-custom-operation joins the two spans), and `print-region` prints such a region `{}` in the
  op's item in :full. A printer may so leave an empty region out (LLVMFuncOp's declaration) and :full still prints the text back.
  A region a parser gives a block after `{}` (SingleBlock's ensureTerminator, gpu.module) keeps the two items.
- The generic read holds Operation::create's defaults (DECISION 633-D4, doc/mlir/FORMAT.md): `arbace.repr.mlir.generic/populate-hook`
  (the format engine sets it) adds to a registered op's `:props` each non-optional DefaultValuedAttr and each property the text left
  out; the op form's metadata `:mlir/populated` lists the keys added (absent when none). Mode :full prints the op as written through
  the layer's item text.
- `state->op` follows Operation::setAttrs: the duplicate check (`attribute 'X' occurs more than once in the attribute list`) is over the
  attributes alone (Parser.cpp:1659), an inherent attribute the attribute dictionary writes overrides the property a parser set, and
  the segment sizes' setInherentAttr ignores an array of another length than the properties' (omp.target's 14 sizes of 15,
  Dialect/OpenMP/ops.mlir:2417), the computed sizes staying.

**Additions of 2026-12-08, D3 (the requests of M 10:46:19Z, K 633-K9 10:49:07Z, P 10:47:17Z).**
- `(parse-custom-operation-name p)`: OperationParser::parseCustomOperationName (Parser.cpp:2044): a bare identifier or a keyword
  (else `expected bare identifier or keyword`, the Parser's, no `custom op` prefix), consumed; the full name, a string: as spelled
  when an op is registered so, else prefixed by the default dialect, which while an op's parser runs is that op's own (`""` for an
  op with none: `.foo`, as MLIR gives it). `resolve-op-name` keeps a trailing dot (`foo.` -> `D.foo.`), as MLIR does.
- `(parse-generic-operation-after-op-name p state)`, `(... p state operands)`: OperationParser::parseGenericOperationAfterOpName
  (Parser.cpp:1416): the generic form's tail into the state, the operands parsed when `operands` is nil (else the given
  UnresolvedOperands), successors (`successors in non-terminator` at the `[` for a registered op without IsTerminator), `<{...}>`
  (each entry a property; the op noted :mlir/prop-dict), regions, the attribute dictionary, `: (T...) -> (U...)` (the results'
  types added, the operands resolved; `expected N operand type(s) but had M` at the type).
- The parser frame is `[name name-loc item-start depth empties results]`: index 4 D's (the regions read as `{}`), index 5 P's (the
  results as written; settled with P on the board, 11:15:02Z and D3's post).
- 633-K9: `(note-prop-dict! state at)` (the `<` of a `<{...}>` an op's parser read into OperationState::propertiesAttr: the format's
  prop-dict, linalg's parseCommonStructuredOpParts, the generic tail) and `(note-attr-dict! state at)` (getCurrentLocation before the
  attribute dictionary whose inherent attributes the parser verifies: the format's attr-dict, linalg's attrsLoc). The custom op's
  form carries `:mlir/prop-dict AT` and `:mlir/attr-dict AT` in its metadata; a generic op written with `<...>` carries
  `:mlir/prop-dict AT` too (a populated op's :props are not written: `:mlir/populated`).
- `arbace.repr.mlir.generic/op-parsed-hook`: an atom, `(fn [p op] -> nil | {:at OFFSET :message MSG} | other)`, called on each op
  once it is read (generic and custom, after its trailing location): an error map stops the read there with that message (the
  parse-time checks: verifyInherentAttrs, genParserTypeResolution's constraints, setPropertiesFromAttribute; track K's
  `arbace.mlir.verify-ods` ports them), anything else (a refusal) lets the read go on. nil by default: the reader runs none
  (DECISION 633-D5). `(asm/parser-aliases p)`: the alias definitions read so far, `{[:attr N] V, [:type N] V}`, verify-ods'
  `aliases` shape.
- `arbace.repr.mlir.builtin/*allow-unregistered-dialect*` (true by default): bound to false, a dialect symbol of a dialect mlir-opt
  does not register (`asm/registered-dialect?`: builtin, the ODS table's, those registered outside it) fails as OpaqueAttr::verify
  and OpaqueType::verify fail at parse time (`... attribute created with unregistered dialect ...`, at parseExtendedSymbol's loc),
  and since queue 633 P7, the reader's one flag as MLIRContext has one, a generic op neither registered nor of a registered
  dialect is refused at the token after its name (`operation being parsed with an unregistered dialect ...`, Parser.cpp:1541-1553;
  P5's `generic/*allow-unregistered*` before).
- The reader's errors (`{:mlir/error MSG :at N :line L :col C}`) follow Parser::emitError: at the end of the text one character back;
  an error token current means the lexer's error is reported in place of the parser's (Parser.cpp:240's abandon); `l/wrong-token!`
  is emitWrongTokenError (back over blank lines and line comments). `:mlir/notes [[AT MSG] ...]` the notes attached to the error
  (`l/fail!`'s fourth argument), `:mlir/more [[AT MSG] ...]` the errors emitted after it as the failure unwinds (`l/more-errors st e
  pos msg`: AttrOrTypeFormatGen's `failed to parse X parameter 'Y' which is to be a `T``, the struct's `expected a parameter name in
  struct`); AT a section offset.
- `(asm/more-errors p e loc msg)`: `l/more-errors` with CustomOpAsmParser::emitError's `custom op 'NAME' ` prefix inside a custom
  op (a generated or hand-written op parser's error after a callee's failure: OpFormatGen's `invalid value for property X,
  expected Y`, linalg.elementwise's `expected operation 'kind' attribute`); `(l/error-pos st)`: Parser::emitError(message)'s place.
  `arbace.repr.mlir.ops.common/chain-error!` (E1's) keeps its second error in `:mlir/also` [{:mlir/error :at :line :col}]; the
  contract's shape is `:mlir/more` (E1 may move to `asm/more-errors`; until then a check reads both).
- A dialect symbol's failed parse leaves the lexer after the symbol (resetToken(curLexerPos)), so a caller's chained error is at the
  next token, as MLIR's.
- `parse-float`'s errors are the Parser's (no `custom op` prefix), the decimal literal's with its note `add a trailing dot to make
  the literal a float`.
- `print-arrow-type-list` writes ` -> T` with its leading space, as printArrowTypeList (OpImplementation.h:260) does (P's request,
  11:40:11Z); before D3 it wrote `-> T` and its callers the space (test.region_if's printer in ops/test.ae changed with it; P's
  ops/tosa.ae and ops/sparse_tensor.ae drop theirs at their merge).

**Additions of 2026-12-08, D4 (the engine's remaining refusals; doc/mlir/FORMAT.md, "The engine's remaining refusals").**
- `arbace.repr.mlir.props` (shared with L4's bytecode, announced on the board): three more families, each interpreted when its code
  is Properties.td's template instantiated with its element's: `{:kind :array :elem FAM}` (ArrayProp), `{:kind :int-array :width 32|64
  :elem FAM}` (IntArrayProp of a signed I32/I64 property) and `{:kind :optional :elem FAM :delegate BOOL}` (OptionalProp; `:delegate`
  when its parser delegates to the element's optional parser). Their storage: an array's a vector of its elements' storage; an
  optional's `props/nullopt` (absent) or `(props/present v)` (present, so `some<none>` of a nested optional keeps its two levels).
  `to-attr`: an ArrayProp's attribute a vector of its elements' (ArrayAttr), an IntArrayProp's `(array i64 [...])` (DenseI64ArrayAttr,
  i32 likewise), an OptionalProp's `[]` or `[A]`; `from-attr` takes the same shapes back (`::fail` otherwise). A delegated optional
  parser that finds nothing throws an ex-info whose data has `:mlir/silent true` (MLIR's parser failing with no diagnostic of its
  own): the format engine then emits only its `invalid value for property X, expected SUMMARY`.
- `arbace.repr.mlir.ops.infer` also registers memref.distinct_objects, ptr.ptr_add, smt.bv.constant, smt.bv.concat, wasmssa.local,
  wasmssa.local_get and wasmssa.local_tee.
- `arbace.mlir.verify-ods/verify-inherent-attrs` (K's file, D4): a failure of an op read by its declarative format is at the op
  form's `:mlir/attr-dict` (OpFormatGen.cpp:1630's `loc`); a generic op's and a linalg structured op's stay at the op.

**Additions of 2026-12-08, D5 (the core tier's last refusals; doc/mlir/FORMAT.md, "D5").**
- `register-directive!`: a `custom<NAME>(...)` parameter that is a property (`$prop`, `ref($prop)`) is passed to the parser as the
  property's storage (`arbace.repr.mlir.props`' value: a long, a vector of longs, ...; the value bound so far, else the storage's
  initial value), and the value the parser returns for it is bound as the property (OpFormatGen.cpp:1030, the storage by
  reference; a `ref` parameter's returned value is ignored, as for the other kinds); the printer gets the storage
  (convertFromStorage, OpFormatGen.cpp:2200). Before D5 the engine refused such a directive (`custom<NAME>'s property parameter`).
- `arbace.repr.mlir.props`: an EnumPropWithAttrForm's family carries `:attr-form {:dialect :mnemonic :param :storage-type}` (its
  `attrForm`, an EnumAttr def) and `:store-custom true` when storeInCustomAttribute; `from-attr` takes the attribute form
  (`(dialect-attr D M {PARAM "case"})`, a bit enum's `{PARAM ["a" "b"]}`) besides the IntegerAttr, and `to-attr` gives it when
  `:store-custom`; every enum family's convertFromAttribute and convertToAttribute are now checked text for text too.
- New ports (loaded by `arbace.repr.mlir.dialects`): `ops/test_dynamic.ae` (test.dynamic_custom_parser_printer, a registration
  without ODS: :parse, :print, :verify), `ops/test_props.ae` (the directives test.UsingPropertyInCustom, test.IntProperty,
  test.SumProperty), `ops/test_tiling.ae` (transform.test.fuse_consumer's :verify alone, its syntax the format engine's).
