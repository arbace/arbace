# JavaScript forms: the spec of repr/js (JS0)

Status: JS0, 2026-12-10, written ahead of JS1 and kept in step with it as built (JS1, queue 658) (doc/js/JS-SURVEY.md §4, §5; the user's rulings of
2026-12-10: JSS4 (a) the forms take ESTree's names, JSS5 (a) the parser lives in Go forms and serves read and run-time `eval`,
JSS7 (a) ES2026 plus what the 2027 draft has at stage 4 at test262's pin). TypeScript (JS2, queue 658): §9, written ahead of JS2's
grammar and kept in step with it as built. The page build (JS3, queue 662): §10, written ahead of `bin/js page` and kept in step
with it as built.

Words: *JS forms* are data the Clojure reader (`read`) reads; *the front end* is `go/arbace/js` (Go forms: the lexer, the parser,
the early errors, the dump); *the driver* is `go/arbace/jsi` (`jsi dump`); *repr/js* is `arbace.repr.js` (Arbace: the forms' checks,
the layout, the printer, the round trip). *ESTree* is the ESTree specification (github.com/estree/estree, es5.md to es2022.md and
its stage-4 additions) as acorn writes it.

## 1. What a form is

A JavaScript source text (a Script or a Module, ECMA-262 §16.1) is one form, `(js/Program GOAL [STATEMENT...])`. Every node of
the tree is a list whose head is the symbol `js/` followed by the node's ESTree type name (`js/Identifier`, `js/CallExpression`,
`js/ArrowFunctionExpression`, ...). Its fields follow in ESTree's names: the node's principal children positionally, in ESTree's
order, then its flags and optional fields as keyword and value pairs named as ESTree names them (`:computed true`, `:async true`),
written only when they are not the default (`false`, absent). A list of nodes is a vector; an absent node is `nil` where it is
positional (`(js/ForStatement nil nil nil body)`), and an array hole is `nil` in its vector.

The forms say nothing the text does not: they are the parse, not its meaning. Three additions to ESTree keep what a printer needs
and ESTree drops (§3): `js/ParenthesizedExpression` (acorn's `preserveParens`) for every pair of grouping parentheses, `:raw` on
an identifier spelled with escapes, and `:asi true` on a statement whose semicolon was inserted (ECMA-262 §12.10).

```js
console.log("hi");
```
```forms
(js/Program :script
  [(js/ExpressionStatement
     (js/CallExpression (js/MemberExpression (js/Identifier "console") (js/Identifier "log")) [(js/Literal "hi" :raw "\"hi\"")]))])
```

## 2. The nodes

| ESTree node | form |
|---|---|
| Program | `(js/Program :script\|:module [stmt...])`, `:hashbang "TEXT"` (the line after `#!`, ES2023's Hashbang) |
| Identifier | `(js/Identifier "name")`, `:raw "spelling"` when the source spells it with `\u` escapes |
| PrivateIdentifier | `(js/PrivateIdentifier "name")` (the name without `#`), `:raw` likewise |
| Literal (string) | `(js/Literal "value" :raw "'text'")`: the value as UTF-16 code units (a lone surrogate is `\uD800` in the form) |
| Literal (number) | `(js/Literal 16.0 :raw "0x10")`: the value a double (`##Inf` past the range) |
| Literal (bigint) | `(js/Literal :bigint "16" :raw "0x10n")`: ESTree's `bigint`, the value in decimal |
| Literal (regexp) | `(js/Literal :regex "pattern" "flags")`: ESTree's `regex`; the raw text is `/pattern/flags` |
| Literal (others) | `(js/Literal true)`, `(js/Literal false)`, `(js/Literal nil)` (`null`) |
| ExpressionStatement | `(js/ExpressionStatement expr)`, `:directive "use strict"` in a directive prologue (the string's text between its quotes), `:asi true` |
| BlockStatement, StaticBlock | `(js/BlockStatement [stmt...])`, `(js/StaticBlock [stmt...])` |
| EmptyStatement, DebuggerStatement | `(js/EmptyStatement)`, `(js/DebuggerStatement)` (`:asi`) |
| WithStatement | `(js/WithStatement object body)` |
| ReturnStatement | `(js/ReturnStatement)`, `(js/ReturnStatement argument)` (`:asi`) |
| LabeledStatement | `(js/LabeledStatement label body)` |
| BreakStatement, ContinueStatement | `(js/BreakStatement)`, `(js/BreakStatement label)` (`:asi`) |
| IfStatement | `(js/IfStatement test consequent)`, `(js/IfStatement test consequent alternate)` |
| SwitchStatement, SwitchCase | `(js/SwitchStatement discriminant [case...])`, `(js/SwitchCase test [stmt...])` (`test` nil for `default`) |
| ThrowStatement | `(js/ThrowStatement argument)` (`:asi`) |
| TryStatement, CatchClause | `(js/TryStatement block handler finalizer)` (either nil), `(js/CatchClause param body)` (`param` nil without a binding) |
| WhileStatement, DoWhileStatement | `(js/WhileStatement test body)`, `(js/DoWhileStatement body test)` (`:asi`) |
| ForStatement | `(js/ForStatement init test update body)` |
| ForInStatement, ForOfStatement | `(js/ForInStatement left right body)`, `(js/ForOfStatement left right body)`, `:await true` |
| FunctionDeclaration, FunctionExpression | `(js/FunctionDeclaration id [param...] body)`, `:async true`, `:generator true`; `id` nil for an anonymous expression or `export default function () {}` |
| ArrowFunctionExpression | `(js/ArrowFunctionExpression [param...] body)`, `:async true` (ESTree's `expression` is the body's kind) |
| VariableDeclaration, VariableDeclarator | `(js/VariableDeclaration "var"\|"let"\|"const"\|"using"\|"await using" [declarator...])` (`:asi`), `(js/VariableDeclarator id)`, `(js/VariableDeclarator id init)` |
| ThisExpression, Super | `(js/ThisExpression)`, `(js/Super)` |
| ArrayExpression | `(js/ArrayExpression [element...])`, a hole `nil` |
| ObjectExpression, Property | `(js/ObjectExpression [property...])`, `(js/Property "init"\|"get"\|"set" key value)`, `:computed`, `:shorthand`, `:method` |
| SpreadElement, RestElement | `(js/SpreadElement argument)`, `(js/RestElement argument)` |
| UnaryExpression | `(js/UnaryExpression "typeof" argument)` (ESTree's `prefix` is always true) |
| UpdateExpression | `(js/UpdateExpression "++" argument)`, `:prefix true` |
| BinaryExpression, LogicalExpression | `(js/BinaryExpression "+" left right)`, `(js/LogicalExpression "??" left right)`; `#x in o` has a PrivateIdentifier on the left |
| AssignmentExpression | `(js/AssignmentExpression "+=" left right)` |
| ConditionalExpression | `(js/ConditionalExpression test consequent alternate)` |
| CallExpression, NewExpression | `(js/CallExpression callee [argument...])`, `:optional true`; `(js/NewExpression callee [argument...])` |
| MemberExpression | `(js/MemberExpression object property)`, `:computed true`, `:optional true` |
| ChainExpression | `(js/ChainExpression expression)`: an optional chain, as ESTree |
| SequenceExpression | `(js/SequenceExpression [expr...])` |
| YieldExpression, AwaitExpression | `(js/YieldExpression)`, `(js/YieldExpression argument)`, `:delegate true`; `(js/AwaitExpression argument)` |
| TemplateLiteral, TemplateElement | `(js/TemplateLiteral [quasi...] [expr...])`, `(js/TemplateElement "raw" "cooked")` (raw the source's text between the delimiters, line ends as written; cooked `nil` for a tagged template's invalid escape; ESTree's `tail` is the last) |
| TaggedTemplateExpression | `(js/TaggedTemplateExpression tag quasi)` |
| ClassDeclaration, ClassExpression | `(js/ClassDeclaration id superClass body)` (`id` and `superClass` nil when absent) |
| ClassBody | `(js/ClassBody [element...])` |
| MethodDefinition | `(js/MethodDefinition "constructor"\|"method"\|"get"\|"set" key value)`, `:computed`, `:static` |
| PropertyDefinition | `(js/PropertyDefinition key value)` (`value` nil without an initializer), `:computed`, `:static` |
| MetaProperty | `(js/MetaProperty meta property)`: `new.target`, `import.meta` with two Identifiers |
| ImportExpression | `(js/ImportExpression source)`, `(js/ImportExpression source options)` |
| ParenthesizedExpression | `(js/ParenthesizedExpression expression)` |
| ObjectPattern, ArrayPattern | `(js/ObjectPattern [property...])` (Properties `"init"` and a RestElement), `(js/ArrayPattern [element...])` |
| AssignmentPattern | `(js/AssignmentPattern left right)` |
| ImportDeclaration | `(js/ImportDeclaration [specifier...] source)`, `:attributes [attribute...]` |
| ImportSpecifier, ImportDefaultSpecifier, ImportNamespaceSpecifier | `(js/ImportSpecifier imported local)`, `(js/ImportDefaultSpecifier local)`, `(js/ImportNamespaceSpecifier local)`; `imported` an Identifier or a string Literal |
| ImportAttribute | `(js/ImportAttribute key value)` (`with { type: "json" }`) |
| ExportNamedDeclaration | `(js/ExportNamedDeclaration declaration [specifier...] source)` (`declaration`, `source` nil when absent), `:attributes` |
| ExportSpecifier | `(js/ExportSpecifier local exported)` |
| ExportDefaultDeclaration | `(js/ExportDefaultDeclaration declaration)` |
| ExportAllDeclaration | `(js/ExportAllDeclaration exported source)` (`exported` nil for `export *`), `:attributes` |

Binding and assignment targets are patterns as in ESTree: a destructuring assignment's left side is an ObjectPattern or ArrayPattern
(the cover grammar resolved), an arrow's parameters likewise. `using` and `await using` (explicit resource management, at stage 4 at
the pin, §6) are VariableDeclarations of those kinds, as the ESTree proposal writes them.

## 3. What the forms keep

Every syntactic distinction that changes meaning, and every one a printer needs to give an equivalent text back:

- the goal (`:script`, `:module`), the hashbang line, a directive prologue (`:directive`, the string's own spelling);
- **grouping parentheses**: every `( expression )` that is not a call's, a statement's or a parameter list's is a
  `js/ParenthesizedExpression`, so `(a, b)` against a sequence, `(function(){})` against a declaration, `(a?.b).c` against a chain,
  `(a) = 1`, `(x) => 1`'s absence and `({}).x` are all in the forms, and no printer has to invent a parenthesis for a parsed form;
- **spellings**: a string's, a number's and a BigInt's text (`:raw`: quotes, escapes, `0x10`, `1_000`, `1e3`, legacy octal `010`), a
  template's raw text, a regular expression's pattern and flags as written, an identifier's escapes (`:raw`);
- **ASI**: `:asi true` where ECMA-262 §12.10 inserted the semicolon, so that the printer ends that statement with a line break;
- `let`, `yield`, `await`, `async`, `of`, `get`, `set`, `static` as identifiers where the grammar allows them (plain Identifiers);
- Annex B's forms: HTML-like comments are the layer's (§4), legacy octal literals and escapes in their `:raw`, a function declaration in
  an `if` or under a label as the statement it is, `__proto__` properties as Properties.

Not kept (the layer's, §4): comments, white space and line breaks, the choice between `;` and nothing inside a class body, trailing
commas, `new X` against `new X()`, `import {a as a}` against `import {a}`, `import {} from "m"` against `import "m"`, an arrow's
parameter with or without its parentheses.

## 4. Modes

- **`:lines`**: the forms of §2 and §3 alone, no positions. Printed by `arbace.repr.js.print` in its own layout (two spaces of
  indentation, a statement a line, a space around binary operators, `;` written unless `:asi`, the spellings of §3); the round
  trip's judge: the print read again gives equal forms.
- **`:full`**: the same forms with a layer in their metadata, so `=` between a `:full` and a `:lines` read of a file is true:
  - every node list carries `^{:pos [START END]}`, its range as UTF-8 byte offsets into the file, from 0, END exclusive (ESTree's
    `start`/`end`, counted in bytes);
  - the Program carries `:tokens`, the file as one flat vector `[KIND "TEXT" KIND "TEXT" ...]`, KIND one of `:ws` (white space),
    `:lt` (one line terminator: LF, CR, CRLF, LS or PS), `:comment` (`//`, `/* */`, and Annex B's `<!--` and `-->`), `:hashbang`, `:name`
    (an IdentifierName, keywords included), `:private`, `:punct`, `:num`, `:str`, `:template` (a template's head, middle or tail with
    its backquote, `${` or `}`), `:regex`; the concatenation of every TEXT is the file's text, exactly (a byte order mark, U+FEFF, is
    white space to ECMA-262 and a `:ws` token like any other).
  A TemplateElement's range is its token's, delimiters included (ESTree's excludes them), so that every range is on the tokens.
  The print of `:full` is the tokens' text, the original bytes. repr/js checks the forms against the tokens when it reads them (the
  weave): the Program spans the text, and every other `:pos` starts at a token's start and ends at a token's end (trivia aside),
  inside its parent's range, the children's starts in order (a shorthand property's key and value share a range).
- **The `.ae` text** (`bin/repr-js read`): the Program's head and goal on a line, then its statements a line each in a vector, the
  options after it; in `:full` the Program's metadata (positions and tokens) on the line before it and every node's `^{:pos ...}`
  printed with it. Read back, it gives the same forms with the same metadata. A string's unpaired surrogate is written `\uXXXX`.
- **The `:lines` layout** (`arbace.repr.js.print`): a statement a line, two spaces of indentation a block, a compound statement's body
  on its line when a block and on the next line one level deeper when not (so a statement ended by `:asi` is followed by a line
  break), `else`, `catch`, `finally` and `while` of a `do` after the block's `}`; a binary or assignment operator with a space each side
  (so `a - -b` and `a < !--b` stay apart), `new X()` with its parentheses, an arrow's parameters in parentheses but a lone identifier (after a statement ended by `:asi`, `(x) => 1` would continue it as a call), a space after a
  unary `-` or `+` whose operand starts with the same sign, `1 .x` for a member of an integer literal. An operand that binds looser
  than its place is parenthesized (for forms made by hand); a parse's forms never need it, their parentheses being their own.

## 5. Errors

A text the front end rejects is read to one form, `(js/error CONSTRUCTOR "message" :pos [START END])`: CONSTRUCTOR the symbol of the
error's constructor (`SyntaxError`; ECMA-262's early errors are all SyntaxErrors since ES2020's change to assignment targets), the
message the front end's own words (test262 states none and none is judged), the range of the offending token. Early errors
(ECMA-262's Static Semantics: Early Errors, and Annex B's changes to them) are the front end's: a text that parses but breaks one is
rejected as a syntax error is, before any evaluation. The front end implements:

- the lexical grammar's (an invalid escape, an unterminated literal, a numeric separator out of place, a legacy octal literal or escape
  in strict code or a template, an identifier part after a numeric literal, a reserved word spelled with escapes);
- the regular expressions' (§22.2.1: the pattern's grammar in its three modes, Annex B's for a pattern without `u` or `v`, group names
  and their duplicates, quantifier bounds, class ranges, `\p{...}`'s names, the flags);
- the declarations' (duplicate lexical names, a lexical name also var-declared in its scope, Annex B's sloppy duplicate functions in
  blocks, a catch parameter's, parameters' duplicates where not allowed, `"use strict"` with non-simple parameters, exported names
  duplicated or not declared, labels duplicated or missing, `break` and `continue` targets);
- the contexts' (`yield`, `await`, `arguments`, `super`, `new.target`, `import.meta`, `return` outside a function, strict mode's reserved
  words, `eval` and `arguments` as targets, `delete` of an identifier, `with`, a function declaration's position);
- the classes' (`#names` declared once but a getter and setter pair, every `#name` used declared in an enclosing class, a
  `constructor` that is not a plain method, `#constructor`, a static `prototype`);
- the cover grammars' (`({a = 1})` outside a pattern, an invalid assignment target, `??` beside `||` or `&&` unparenthesized, a unary
  operand of `**`, an arrow's parameters, optional chains with templates or as assignment targets). A call as the target of `=`, of a
  compound assignment but the logical ones, of `++`/`--` or of a `for`-`in`/`of` is not an early error in non-strict code (Annex B's
  web-compatible assignment target type: a ReferenceError when evaluated), and is one in strict code.

## 6. The language and its pin

ES2026 plus what the 2027 draft has at stage 4 at test262's pin (JSS7 (a)). test262's `features.txt` at the pin
(3cd87557820ed0ddc5570f4ce0db09b7dc45e8d9) lists stage-4 features under "Standard language features" and stage-3 proposals under
"Proposed language features" (its own rule, the file's header); the in-scope list is `test/js/features.edn`, made from that file, each
excluded feature with its reason. A test whose `features` names an excluded one is classed, not recorded (§8). For the front end the
excluded syntax is: decorators, source phase imports (`import source`), deferred imports and re-exports (`import defer`, `export defer`);
their tests are rejected or read as they fall, and not judged.

## 7. The front end and the driver

- `go/arbace/js` (package `js`): `lex.go` the lexer (the regexp-or-division choice and template continuation are the parser's: it asks the
  lexer to rescan a `/` or `/=` as a regular expression and a `}` as a template's middle or tail), `parser.go` (the parser's state, the
  program, the directive prologue's prescan), `stmt.go`, `expr.go`, `fn.go` (functions, arrows, methods, classes), `lval.go` (patterns and
  the cover grammars' reinterpretation) and `module.go` (imports, exports, attributes): the recursive descent over ECMA-262's grammar with
  its cover grammars as acorn resolves them (an expression read with a record of what is valid only in a pattern, then reinterpreted as a
  pattern or arrow parameters); `scope.go` the declarations' early errors, `regexp.go` the pattern's validator, `unicode.go` identifiers
  (Go's `unicode` tables, Unicode 17.0.0), `unicodeprops.go` the names `\p{...}` takes (General_Category and Script values from the UCD
  17.0.0's PropertyValueAliases.txt, the version test262's generated tests name; the binary properties ECMA-262's tables), `ast.go` the
  tree, `dump.go` the forms' text (ASCII: every other character a `\uXXXX` escape). One parser for the two goals, strict and sloppy, and
  later for run-time `eval` (JSS5 (a)).
- `go/arbace/jsi` (package `main`, the driver): `jsi dump [--module] [--strict] [--lines] FILE` writes the file's forms in mode `:full`
  (`--lines`: `:lines`) or its `js/error` on stdout; `jsi dump --batch LIST` reads lines `GOAL<TAB>INPUT<TAB>OUTPUT[<TAB>lines]` (GOAL
  `script`, `strict` or `module`) and writes each input's forms to its output, so one process serves a batch; `jsi parse --batch LIST`
  says of each `GOAL<TAB>INPUT` whether it reads (and that its layer is its text). `--strict` (and the goal `strict`) reads a script as
  strict code from its start, as test262's strict run (a `"use strict";` prepended) without changing the text.
- Both are written in Go in a module copy and converted to Go forms by repr/go's native reader in mode `:full` (`bin/repr-go read --full
  --goos linux --goarch amd64`, as mliri's and wai's are); only the forms are committed. They are built alone, printed by repr/go
  (`bin/build-go --print-only`) and compiled by TamaGo's go, not into Arbace's executable.

## 8. The checks (JS1)

- **The read level** (`bin/repr-js check`, `arbace.repr.js.check`): each test262 file read in the goals its flags name (`module`: the
  module goal; `onlyStrict`: strict; `noStrict` and `raw`: sloppy; otherwise both, sloppy and strict, as test262 runs it; the metadata
  from bin/repr-js corpus list's lister, or for a file it could not read, one with CR line ends, from its own front matter), its harness
  files as scripts; a positive file passes when it reads and round trips; a `negative: {phase: parse}` file passes when it is rejected
  with its `type`. A `_FIXTURE.js` (a module a test imports, or a script one loads) and QuickJS's and Arbace's own files are read in
  either goal: the first that reads (a fixture's module, then script; the others' script, then module, as QuickJS's `JS_DetectModule`
  takes a file with `import` or `export` as a module) must round trip, and one that reads in neither fails unless known. Arbace's own
  cases (`test/js/own/*.js`, the corpus `arbace-own`'s kind `case`) carry test262's front matter and are planned as its tests are (a
  `using` declaration in a block inside a case clause read, one directly in the clause rejected: queue 662). A file whose
  `features` names an excluded feature (§6) is classed `out-of-scope`, not run. The known divergences, each with its reason, are
  `test/js/read-known.edn`; the counts by corpus and verdict are recorded in `test/js/read-results.edn` (`--record`, from a passing
  run), which a later run must give again.
- **The round trip** (`bin/repr-js roundtrip FILE...`, and every case of the read level): the file read in `:full`, the weave checked,
  the tokens printed back byte for byte, the forms' `.ae` text read again to the same forms with their metadata, then printed in
  `:lines` and the print read again (the same goal and strictness) to forms equal to the first (compared as their text without
  metadata, by its SHA-256).
- **Negative controls**, which must fail: the first case expected to read, its `:full` print compared with a mutated copy of the
  original (one letter changed), and the same file judged as if its metadata were a negative test's (expected rejected with a
  SyntaxError). A control that passes fails the check.
- **The runs**: the cases split into shards (`--jobs`, default 4), jsi's batch dumps, then each pass a stage-0 process a shard; nothing
  but jsi's front end and repr/js judges: no engine and no other tool at check time.

## 9. TypeScript (JS2)

TypeScript's forms are ECMAScript's (§2) and typescript-estree's additions, by typescript-estree's names (the user's JSS4 (a), 2026-12-10;
`@typescript-eslint/typescript-estree`'s AST, the names `TSTypeAnnotation` to `TSSatisfiesExpression`). The front end is JS1's, extended
(JSS5 (a): no second parser): `go/arbace/js` reads TypeScript when its options say so (`Options.TS`), its grammar ported from
typescript-go's parser (`internal/parser/parser.go` at test/js/corpora.edn's pin), its verdicts typescript-go's parser's: TypeScript's
own error baselines give them (JSS33 (a)), so the ECMAScript early errors TypeScript reports in its binder or checker, not in its
parser (§5's declarations', contexts', classes' and most cover grammars'), are not reported in a TypeScript text.

### 9.1 Units and goals

A TypeScript case is one test file of `tests/cases/compiler` or `tests/cases/conformance`, split as TypeScript's harness splits it into
units at its `// @filename:` lines; each unit is read alone, to a `js/Program` of its own. The options of the harness (`// @target:`,
`// @module:` and the rest) are a case's and a unit's data, kept beside the forms in the units listing (`test/js/`'s), not in them. A
unit's goal is its extension's: `.ts`, `.mts`, `.cts` TypeScript (`Options{TS}`), `.d.ts`, `.d.mts`, `.d.cts` a declaration file
(`Options{TS, DTS}`: an ambient context throughout, read and printed only, never stripped), `.js` and its kin TypeScript's
JavaScript units, out of JS2's check (their verdicts are `checkJSSyntax`'s, 8xxx, the checker's; JS1 reads JavaScript); `.json`,
`.tsx`, `.jsx` and other extensions are out of scope too (`.tsx` and `.jsx` parked with JSX, JSS1). The check classes them and counts
them by extension (`out-of-scope`: 1,260 `.js`, 560 `.json`, 454 `.tsx`, 15 `.jsx`, 7 other). Every TypeScript unit is read with the Module goal's lexical
grammar (no HTML-like comments), as typescript-go's scanner reads it. A unit that is an external module (an import or an export at its
top level; typescript-go's `isFileProbablyExternalModule` but `import.meta`) and spells `await` is read again with its top level in the
await context, as typescript-go's `reparseTopLevelAwait` does (it reparses only the statements holding an `await` identifier; the whole
unit gives the same trees), `await` still a binding identifier there (`var await`, `import await`: the checker's TS1262, not the
parser's); a declaration file is not.

### 9.2 The nodes

ECMAScript's nodes take TypeScript's fields as keywords after their own parts, each only when present:

- `:typeAnnotation` (a `TSTypeAnnotation`) on `Identifier`, `RestElement`, `ArrayPattern`, `ObjectPattern`, `AssignmentPattern`'s left,
  `PropertyDefinition` and its kin, `TSPropertySignature`, `TSIndexSignature`; `:returnType` (a `TSTypeAnnotation`) on the functions
  (`FunctionDeclaration`, `FunctionExpression`, `ArrowFunctionExpression`, `TSDeclareFunction`, `TSEmptyBodyFunctionExpression`) and the
  signatures (`TSFunctionType`, `TSConstructorType`, `TSMethodSignature`, `TSCallSignatureDeclaration`, `TSConstructSignatureDeclaration`);
- `:typeParameters` (a `TSTypeParameterDeclaration`) on functions, classes, interfaces, type aliases and signatures; `:typeArguments`
  (a `TSTypeParameterInstantiation`) on `CallExpression`, `NewExpression`, `TaggedTemplateExpression`, `TSTypeReference`,
  `TSTypeQuery`, `TSImportType`, `TSInstantiationExpression`, `TSInterfaceHeritage`, `TSClassImplements`; `:superTypeArguments` and
  `:implements` (a vector of `TSClassImplements`) on classes; `:extends` (a vector of `TSInterfaceHeritage`) on interfaces;
- `:decorators` (a vector of `Decorator`); `:accessibility` ("public", "private" or "protected"); the flags `:optional`, `:definite`,
  `:declare`, `:abstract`, `:readonly`, `:override`, `:static`, `:const`, `:in`, `:out`; `:importKind "type"` and `:exportKind "type"`
  (`import type`, `export type`, a specifier's `type`); `:modifiers` (a vector of strings): the modifiers as written, when the fields do
  not say them (a modifier repeated, two accessibilities, `export` or `default` where no export wraps the node), the printer's source
  over the fields.

TypeScript's nodes, their positional parts in order:

- types: the keywords `(js/TSAnyKeyword)`, `TSUnknownKeyword`, `TSStringKeyword`, `TSNumberKeyword`, `TSBigIntKeyword`,
  `TSSymbolKeyword`, `TSBooleanKeyword`, `TSUndefinedKeyword`, `TSNeverKeyword`, `TSObjectKeyword`, `TSVoidKeyword`,
  `TSIntrinsicKeyword`, `(js/TSThisType)`; `(js/TSTypeReference NAME)` (NAME an `Identifier` or `TSQualifiedName`),
  `(js/TSQualifiedName LEFT RIGHT)`, `(js/TSArrayType T)`, `(js/TSTupleType [T...])`, `(js/TSNamedTupleMember LABEL T)`,
  `(js/TSOptionalType T)`, `(js/TSRestType T)`, `(js/TSUnionType [T...])`, `(js/TSIntersectionType [T...])`,
  `(js/TSFunctionType [PARAM...])` and `(js/TSConstructorType [PARAM...])` (`:abstract`), `(js/TSTypeLiteral [MEMBER...])`,
  `(js/TSMappedType KEY CONSTRAINT NAMETYPE T)` (`:readonly` and `:optional` true, "+" or "-"), `(js/TSConditionalType CHECK EXTENDS
  TRUE FALSE)`, `(js/TSInferType TYPEPARAM)`, `(js/TSTypeOperator "keyof"|"unique"|"readonly" T)`, `(js/TSIndexedAccessType OBJECT
  INDEX)`, `(js/TSTypeQuery NAME)`, `(js/TSImportType ARG QUALIFIER)` (`:options`), `(js/TSLiteralType LITERAL)` (a `Literal`, a
  negative number's `UnaryExpression`, a `TemplateLiteral`), `(js/TSTemplateLiteralType [QUASI...] [T...])`, `(js/TSTypePredicate
  PARAM ANNOTATION)` (`:asserts`), `(js/TSParenthesizedType T)` (kept: the print is the text's), and TypeScript's JSDoc types, which
  typescript-go's parser reads in any file: `(js/TSJSDocAllType)`, `(js/TSJSDocNullableType T)`, `(js/TSJSDocNonNullableType T)`
  (`:postfix`);
- members: `(js/TSPropertySignature KEY)` (`:value` an initializer, an error TypeScript's checker reports),
  `(js/TSMethodSignature KIND KEY [PARAM...])` (KIND "method", "get" or "set"), `(js/TSCallSignatureDeclaration [PARAM...])`,
  `(js/TSConstructSignatureDeclaration [PARAM...])`, `(js/TSIndexSignature [PARAM...])`;
- parameters: `(js/TSTypeAnnotation T)` (its range from the colon or arrow), `(js/TSTypeParameterDeclaration [P...])`,
  `(js/TSTypeParameter NAME)` (`:constraint`, `:default`, `:in`, `:out`, `:const`), `(js/TSTypeParameterInstantiation [T...])`,
  `(js/TSParameterProperty PARAM)` (a constructor's parameter with an accessibility, `readonly` or `override`);
- expressions: `(js/TSAsExpression E T)`, `(js/TSSatisfiesExpression E T)`, `(js/TSTypeAssertion T E)`, `(js/TSNonNullExpression E)`,
  `(js/TSInstantiationExpression E)` (`:typeArguments`);
- declarations: `(js/TSInterfaceDeclaration ID BODY)`, `(js/TSInterfaceBody [MEMBER...])`, `(js/TSInterfaceHeritage E)`,
  `(js/TSTypeAliasDeclaration ID T)`, `(js/TSEnumDeclaration ID BODY)` (`:const`, `:declare`), `(js/TSEnumBody [MEMBER...])`,
  `(js/TSEnumMember ID INIT)`, `(js/TSModuleDeclaration KIND ID BODY)` (KIND "module", "namespace" or "global"; ID an `Identifier`, a
  `Literal` or, for `namespace A.B`, a `TSQualifiedName`; BODY a `(js/TSModuleBlock [STATEMENT...])` or nil), `(js/TSDeclareFunction
  ID [PARAM...] nil)` (a function without a body: an overload, a declaration), `(js/TSImportEqualsDeclaration ID REFERENCE)`
  (`:isExport`, `:importKind`), `(js/TSExternalModuleReference STRING)`, `(js/TSExportAssignment E)`,
  `(js/TSNamespaceExportDeclaration ID)`;
- classes: `(js/Decorator E)`, `(js/AccessorProperty KEY VALUE)`, `(js/TSAbstractPropertyDefinition KEY VALUE)`,
  `(js/TSAbstractAccessorProperty KEY VALUE)`, `(js/TSAbstractMethodDefinition KIND KEY VALUE)`, `(js/TSEmptyBodyFunctionExpression
  nil [PARAM...] nil)` (a method's value without a body).

A declaration after `export` (and `export default`) is an `ExportNamedDeclaration` (`ExportDefaultDeclaration`) holding it, both from
the statement's start, typescript-estree's shape; `export import A = B` is a `TSImportEqualsDeclaration` with `:isExport`.

### 9.3 Modes and the layer

Mode `:full` keeps the text as §4 says, the layer's tokens typescript-go's: in a type a `>` is a token of its own (`A<B<C>>` has two
`>`, where an expression has `>>`), as typescript-go's scanner rescans it. Mode `:lines` reads back to equal forms. A declaration file
reads and prints like any unit.

### 9.4 Errors

A rejected unit is `(js/error SyntaxError "message" :pos [START END] :code N)`: N the TypeScript diagnostic code (`1005` for "'X'
expected.", `1109` "Expression expected.", `1128` "Declaration or statement expected." and the rest), its message typescript-go's text
with its arguments filled in. The codes the front end may give are those typescript-go's parser and scanner raise
(`test/js/ts-parser-codes.edn`: each code with its message and where it is raised). A unit is judged by its case's baseline
(`tests/baselines/reference/CASE.errors.txt` and its variants): rejected when the baseline holds an error of a parser code on that unit,
read otherwise; the code is checked, the line and column where typescript-go's parser stops at the first error. A text that parses is
then held to its comment pragmas as typescript-go's finishSourceFile processes them after the parse (processPragmasIntoFields): a
`/// <reference .../>` among the comments before the first token with no `path`, `types` or `lib` (and no `no-default-lib="true"`)
rejects it with 1084, a `types` reference whose `resolution-mode` is neither `require` nor `import` with 1453 (queue 662).

`test/js/ts-parser-codes.edn` is made from typescript-go's sources by `jsi ts-codes` (each code's message, kind `:parse` or not, and
its sites); a code of kind `:parse` in a baseline makes the unit's expectation a rejection with one of the unit's parse codes. JS2 stops at
its first error where typescript-go recovers and goes on, so a unit may be rejected with another of typescript-go's codes than the
baseline's, or accepted where the baseline's code is a recovery's or a grammar check typescript-go's parser makes outside its grammar:
`test/js/ts-known.edn`'s `:known` holds each such unit by `typescript:CASE|UNIT` with its reason (the case's own: its baseline's first
parse error, the typescript-go parser function that takes the construct or JS2's code and position against the baseline's), in the
classes accept-grammar (the baseline's code is the checker's, a grammar check made after typescript-go's parser has accepted the
construct), accept-bug (accepted where typescript-go's parser reports the baseline's code: JS2's port is wrong, the parser function
named), accept-regex (only regular expressions' errors, which typescript-go's scanner checks against the target), reject-othercode
(rejected with another parse code: same-pos, at a baseline parse error's position, js2-earlier or js2-later, before or after the
baseline's first), reject-es (an ECMAScript check JS2 keeps),
reject-stricter (rejected where the baseline has no parse error: JS2's grammar stricter than typescript-go's parser, the error the
checker's) and manual (a unit outside the program; an option's error). `bin/repr-js check typescript` holds every unit to its
expectation or its known entry, a known entry that passes or does not run reported, and the counts to `test/js/ts-results.edn`.

### 9.5 Stripping

`arbace.repr.js.strip` (and its Go twin in `go/arbace/js`, `Strip`; `jsi strip FILE`, `bin/repr-js strip`) turns a TypeScript Program's
forms into JavaScript's, as Bun (esbuild) does (JSS6 (a)): types, type-only imports and exports, interfaces, type aliases, `declare`d
declarations, overloads, `abstract` members, index signatures, `this` parameters, non-null assertions, `as`, `satisfies`, instantiation
expressions and type assertions removed; enums (numeric with their reverse mapping, string, `const enum` as esbuild under
isolatedModules), namespaces with values, parameter properties and legacy decorators lowered; class fields with useDefineForClassFields'
define semantics. Every TypeScript field of a kept node goes (§9.2's keywords, `:asi`, `:optional` but optional chaining's). The two
strippers give equal forms on every TypeScript unit, and the stripped forms print as JavaScript JS1's reader reads back to the same
forms (in the Module goal when they hold an import, an export or `import.meta`, else the Script goal). A declaration file is not
stripped. The shapes, those tsc emits for its ESNext target where it lowers:

- An assertion's removal (`<T>`, `as`, `satisfies`, `!`, an instantiation's type arguments) parenthesizes the object, function or
  class expression at the head of what it leaves, walked to as TypeScript's getLeftmostExpression walks (a member's object, a
  call's callee, a tag, a binary, logical or assignment expression's left, a conditional's test, a postfix update's operand, a
  sequence's first), and a `let` an index follows there: `<any>{}` → `({})`, `<unknown>{foo() {}}.foo();` → `({foo() {}}).foo();`,
  `<any>function () {}();` → `(function () {})();`, `() => <any>{}.a` → `() => ({}).a`, `<any>let[0];` → `(let)[0];`, which
  would otherwise read as a block, a declaration or a block body (queue 662); a parenthesized assertion leaves the parentheses it
  had. The parentheses are the strip's, a `ParenthesizedExpression` in its forms, not the printer's: the stripped forms print to a
  text JS1's reader reads back to the same forms (§9.6), and the page's app `test/js/web/heads` holds each shape (§10.5).
- `enum E { A = 1, B, C = "c" }` → `var E; ((E) => { E[E["A"] = 1] = "A"; E[E["B"] = 2] = "B"; E["C"] = "c"; })(E || (E = {}));`:
  a member's value folded when it is an integer (a safe integer, not -0) of literals, earlier members (`A`, `E.A`, `E["A"]`) and the
  arithmetic, bitwise and shift operators with JavaScript's semantics, else its initializer kept with earlier members' names as
  `E.A`; a member without one the previous plus one (`E.P + 1` after an unfolded one, `void 0` after a string).
- `namespace N { export let a = 1; ... }` → `var N; ((N) => { N.a = 1; ... })(N || (N = {}));`: an exported variable's references
  `N.a`, an exported function's or class's `N.f = f;` after it, a nested one's argument `N.B || (N.B = {})`, `A.B.C` nested
  namespaces; a namespace with no values is removed (a type's name). When the body declares the namespace's own name (`namespace m1 {
  export class m1 {} }`) the object is the first of `m1_1`, `m1_2`, ... no identifier of the stripped body spells, as tsc names it.
- A leading string-literal statement left first in a body (a removed declaration before it; a namespace's block become a function's
  body) is a directive, as JavaScript reads it.
- `constructor(private x, public y = 1)` → fields `x; y;` first in the class body and `this.x = x; this.y = y;` after the body's
  directives, or after its first `super(...)` statement.
- Legacy decorators (`experimentalDecorators`): `__decorate([d, __param(0, p)], C.prototype, "m", null)` after the class for a
  member (`void 0` the descriptor of a field, `C` the target of a static member), and a decorated class (or a constructor's decorated
  parameter) `let C = class C {...}; ...; C = __decorate([d], C);`. tslib's `__decorate` and `__param` are expected in scope.
- `import x = require("m")` → `const x = require("m")`; `import x = N.y` → `const x = N.y`, inside a namespace `N.x = ...` when
  exported; `export = x` → `module.exports = x`; `import<T>("m")` (a call of `import` with type arguments) → `import("m")`.
- Unused imports are elided by name (no type information: a name used only in a type is unused once the types go), and an import whose
  name a value of the file declares too (only a type's can be, or tsc rejects the clash); a module whose imports and exports were all
  types gets tsc's `export {};`.

Its divergences, by design: names are not resolved, so a shadowing local is rewritten with a namespace's exported variable or an
enum's member, and an import used only by a shadowed name stays; `assert` import attributes print as `with`. What it does not lower is
a `(js/error StripError "message")`, the same from both strippers: auto-accessors (`accessor`, which JS1 does not read), decorators on
class expressions, anonymous classes, private or computed-private members and static blocks, a decorator naming a private member,
parameter properties with patterns, destructuring or specifier exports and `export =` in a namespace, an enum member's computed name, a
`'use strict'` directive in a function whose parameters are not simple (ES2016's early error; tsc lowers the parameters), an import
call with other arguments than an ImportExpression holds, and an export of what cannot be exported.

### 9.6 The check

`bin/repr-js check typescript` reads every unit in its goal (jsi's dumps), round trips it in both modes, holds its verdict to §9.4's
expectation, and strips each `.ts` unit that reads (`jsi strip --batch`): jsi's strip against the mirror's, form for form (a refusal
the same StripError), the stripped forms printed in mode `:lines` and read again by JS1's reader to the same forms. A stripped print
JavaScript rejects (an ECMAScript early error JS2 leaves to the checker) is classed `invalid-js` when tsc reports on the unit, in its
baselines, a code that `test/js/ts-invalid-js.edn` pairs with that rejection, else it fails unless `test/js/ts-known.edn`'s
`:strip-known` holds it. The table maps each JavaScript message in a normal form (the names of declarations, exports, labels, private
names and reserved words replaced by `$`) to the tsc codes that state the same invalidity, each pair with tsc's message and what the
two describe; a pair stands only when tsc's message describes the construct JavaScript rejects. JavaScript's "Unexpected token" names
no construct, so its entries tell them by `:near`, a regular expression found in the rejected line of the stripped print. The judge
is the unit's, not the line's (the stripped print's lines are not the original's): a paired code on another line of the unit
satisfies it. The table's `:refused` lists the pairs seen on the units and not accepted, with the reason. Four negative controls
must fail: a unit's `:full` print against a mutated original, a unit that reads presented as rejected with TS1005, a unit's strip
against a perturbed mirror (an empty statement appended), and the first `invalid-js` unit that one code pairs and other codes of tsc's
do not, judged against the table with that code removed. The counts, the strip's among them, are `test/js/ts-results.edn`'s.

## 10. The page build (JS3)

`bin/js page DIR [OUT]` (doc/js/JS-SURVEY.md §9.1, §11's first pitch; `arbace.repr.js.page`, `bin/lib/repr-js/page.bash`) builds a
web page from an app's TypeScript, JavaScript and WGSL with repr/js alone: jsi's front end reads, the strip (§9.5) strips,
the page build resolves the imports and repr/js's printer prints. No engine runs and nothing is evaluated: the browser runs the
printed JavaScript on its own engine. No bundler and no npm: each module stays a module, loaded by the browser from its own
URL.

### 10.1 The app

An app is a directory holding `page.edn` (read with the Clojure reader) and its files:

- `:entry` (required): the entry module's path, relative to the directory (`"main.ts"`);
- `:title`: the page's title (default the directory's name);
- `:imports`: the import map, a map from a bare specifier to a module's path in the app (`{"greet" "vendor/greet.js"}`); a key
  ending in `/` maps every specifier it prefixes, the longest such key first (the HTML import maps' rule);
- `:assets`: the paths of files the page serves beside its WGSL (each must exist; its extension one of §10.3's table);
- `:panel`: true for the source-and-forms panel (§10.4); `:slider`: `{:module PATH :const NAME :values [N ...]}`, the panel's slider.

Its modules are its `.ts` files (TypeScript, read in the TypeScript goal: §9.1; a `.d.ts` is no module of the page) and its `.js`
and `.mjs` files (read in the Module goal: every file of a page is a module); its WGSL, every `.wgsl` file, is copied as text
byte for byte (WGSL's reader and printer are JS7's, §9.7 of the survey). The page holds the modules the entry reaches through its
static imports and exports and its `import()` of a string literal; the others are listed as not reached and not written.

### 10.2 The build

1. jsi dumps each module in mode `:lines` (`jsi dump --batch`), one process for the app.
2. One stage-0 process, `arbace.repr.js.page`, reads the dumps (a rejected module stops the build with its error and its code),
   strips each TypeScript module with `arbace.repr.js.strip` (a StripError stops it), sets every module's goal to `:module`, and
   resolves each specifier of a static import or export (`ImportDeclaration`, `ExportNamedDeclaration` with a source,
   `ExportAllDeclaration`) and of an `import()` of a string literal (an `import()` of anything else is left to the browser):
   - a relative specifier (`./`, `../`) against the importing module's directory, which it must not leave; the candidates: the
     path itself when it ends in `.ts` or `.mjs`; the path, then the same name in `.ts`, when it ends in `.js` (TypeScript's
     convention); else the path with `.ts`, with `.js`, then `/index.ts` and `/index.js`. The first that is a module of the app;
   - a bare specifier through the import map (§10.1), then as a path in the app the same way;
   - an absolute URL (`/x`, `https:`, `data:`, any scheme) is refused: the page is served alone, from the app's files.
   Each specifier becomes its target's printed module's URL relative to the importing module's (`./words.js`,
   `../vendor/greet.js`): a `.ts` module's printed name ends in `.js`. A specifier no candidate satisfies stops the build.
3. Each module's forms are printed by `arbace.repr.js.print` in mode `:lines` into `app/` under its path (a `.ts` as `.js`).
4. The WGSL and the assets are copied into `app/` under their paths, so a module fetches them by
   `new URL("./shaders/x.wgsl", import.meta.url)`.
5. `index.html`, the panel's files (§10.4) and `manifest.edn` are written; the tree is written into a work directory and then
   replaces OUT (default `.tmp/repr-js/page/NAME`, NAME the app directory's name; the work `.tmp/repr-js/page/NAME.work`).

### 10.3 The page

- `index.html`: a `<canvas id="screen">` filling the window, a `<pre id="console">` over its lower left corner, and one
  `<script type="module">`: the entry's printed module (`app/main.js`), or with the panel `panel.js`, which loads it.
- `app/`: the printed modules, the WGSL and the assets.
- `manifest.edn`, the development server's manifest: every other file of the page, sorted by path, with its size, SHA-256 and
  MIME type, by its extension as the development server (`bin/wasm serve`, `wasm/serve`: Go's `net/http` and `mime`, with `.js`
  and `.wasm` added) serves it: `.html` `text/html; charset=utf-8`, `.js` and `.mjs` `text/javascript; charset=utf-8`, `.json`
  `application/json`, `.wgsl` and `.txt` `text/plain; charset=utf-8` (Go's table has no `.wgsl`: it sniffs text; WGSL's registered
  `text/wgsl` is not what the server sends, and `fetch(...).text()` needs neither), `.css` `text/css; charset=utf-8`, `.png`
  `image/png`, `.jpg` `image/jpeg`, `.svg` `image/svg+xml`, `.wasm` `application/wasm`. Another extension stops the build. The
  page's digest is the manifest's SHA-256.

### 10.4 The panel and the slider (§11's first pitch)

With `:panel true` the page also holds `panel.js` (`bin/lib/repr-js/page/panel.ts`, read, stripped and printed by the same build)
and `panel/`: `page.json` (the title, the entry's printed name, each module's path, printed path and TypeScript source text, and
the slider) and one `DIR.json` for each build of the app (`app.json`, `v-0.json`, ...: each module's forms, the TypeScript forms as
read, and its JavaScript forms as stripped and resolved, both as text laid out a form a line when it fits in 96 columns, else its
parts a line each). The panel shows, for the module chosen, its TypeScript source, its forms and its printed JavaScript side by
side (the forms' pane switches between the TypeScript forms and the JavaScript forms), the slider's constant marked in each.

The slider edits a constant in the forms. A rebuild in the browser needs Arbace in the browser (JS8), so at JS3 **the build makes
the variants**: for each of the slider's values, `arbace.repr.js.page` edits the forms of the slider's module (its one top-level
`const NAME = NUMBER`, possibly exported, the number literal replaced by the value's, its `:raw` the value's spelling), strips,
resolves and prints the whole app again into `v/I/` (I the value's index), the WGSL and the assets beside it; the value that is
the source's own is `app/` itself (the slider's values must hold it). The JavaScript text is never edited: each variant is
printed from its forms. The slider switches between the builds: it reloads the page with `?v=I` and `panel.js` imports the
entry of `v/I/` (or of `app/` with no `v`), keeping the page's other query parameters (the panel's own: `panel=1` open, `file`
the module shown, `forms=js` the JavaScript forms). The panel opens and closes by its `forms` button or the key F; its module
is the page's script, which imports the app's entry first and builds the panel beside it.

### 10.5 Reproducibility and the check

The page is a function of the app's files and the build's sources alone: every list is sorted, every map written in a fixed
order, nothing reads the clock, the user, the host or a path outside the app (the modules' and assets' paths are written
relative to the app), and the files are written byte for byte the same; OUT and the work directory never appear in the page.

`bin/repr-js check page [DIR...] [--record]` (`make js-check-page`) checks each app of `test/js/web/` (a directory with
`page.edn`), or those named:

- two builds into other directories, from the app and from a copy of it at another path, a second apart and in another time
  zone, give equal trees (`diff -r`, and their digests);
- the page names no path of the host (the checkout, the main checkout, the work, `TMPDIR`, the home), the user, the host's name or
  the day's date (UTC, today's and yesterday's);
- the build equals the app's record `expected.sha256` (every file of the page and its SHA-256, as `sha256sum` writes them;
  `--record` writes it);
- two negative controls, each a copy of the app with one input changed, must change the manifest's digest and fail the record:
  the first `const NAME = DIGITS;` of the first `.ts` module that has one (the slider's const aside), its number plus one, and the
  first digit of the first `.wgsl` file, plus one modulo ten (an app with no such input has that control n/a); a control that
  passes fails the check;
- every printed module (the app's, the variants' and the panel's) is read back by JS1's reader (`jsi dump`, the Module goal) to
  the forms that printed it (compared by the SHA-256 of their canonical text, §8);
- the app's TypeScript modules, and the panel's, are stripped by jsi (`jsi strip --batch`) to the forms the mirror gave them
  (§9.5);
- the last two judges' controls: each judged against a record whose first digest is perturbed must fail.
