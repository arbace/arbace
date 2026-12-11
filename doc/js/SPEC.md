# JavaScript forms: the spec of repr/js (JS0)

Status: JS0, 2026-12-10, written ahead of JS1 and kept in step with it as built (JS1, queue 658) (doc/js/JS-SURVEY.md §4, §5; the user's rulings of
2026-12-10: JSS4 (a) the forms take ESTree's names, JSS5 (a) the parser lives in Go forms and serves read and run-time `eval`,
JSS7 (a) ES2026 plus what the 2027 draft has at stage 4 at test262's pin). TypeScript (JS2, queue 658): §9, written ahead of JS2's
grammar and kept in step with it as built. The page build (JS3, queue 662): §10, written ahead of `bin/js page` and kept in step
with it as built. jsi's core (JS4, queue 663): §11, written ahead of any of its code (write-ahead) and kept in step by its
slices (§11.8).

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

## 11. jsi's core (JS4)

**Write-ahead** (queue 663's first step, 2026-12-10): the design of JS4, jsi's core (doc/js/JS-SURVEY.md §15's JS4 row), written before
any of its code, against the user's rulings of 2026-12-10 (JSS29 (c) a core-shaped jsi, its IR a `js` dialect in the kernel's shape and
jsi's machine its first evaluator; JSS30 (c) each op defined once as a staged definition; JSS31 (a) the lowering in Go forms in jsi
beside the parser; JSS32 (a) the runtime library against an explicit object protocol, ECMA-262's internal methods as a Go interface)
and the core's (doc/CORE-SURVEY.md, "Decided": CRS1 (c), CRS2 (b), MLIR's generic shape as Clojure data, borrowed and not MLIR's). Each
part says what it decides and why; the slices (§11.8) build it, and each keeps this section in step with what it builds. Nothing here
asks the user: every question this design met was a design choice (§11.10). The home: this file, because the dialect is a form repr/js
reads and prints, as the JS forms are; the engine's notes as built go to doc/js/JSI.md (§13.1 of the survey) from JS4.2b on.

Words: *the dialect* is the `js` dialect (§11.2); *a unit* is one source text lowered (a Script, an eval's code, a function's body made by
`Function`; a Module at JS5); *lower* is the IR compiler (§11.3); *the machine* is the frame machine (§11.4); *rt* is the runtime library
with the machine (§11.5); *a case* is one op's staged definition (§11.6); *a run* is one test file in one mode (§11.7).

### 11.1 The decisions in brief

1. **The dialect** is ops with regions in MLIR's generic shape as Clojure data, spelled as its own (`(js.binary [%2] [%0 %1] :attrs {:op
   "+"})`), structured (regions, no branches), every SSA value a JavaScript value; functions are `js.func` ops in a unit's symbol table,
   closures name them; scopes are resolved to slots, cells and captures, the dynamic ones (`with`, sloppy direct `eval`, the global
   scope) to named records (§11.2).
2. **Lower** is Go forms in `go/arbace/js/lower`, from the front end's tree (`*js.Node`), run at load and by run-time `eval` and
   `Function` (§11.3).
3. **The machine** compiles each op to a Go closure over a heap frame whose registers hold the SSA values (closure compilation, not a
   tree walk and not a bytecode); abrupt completions are the closures' return values, a throw is the agent's exception register (the
   channel), suspension (JS5) is a one-shot coroutine (Go's `iter.Pull`, the runtime's `coroswitch`), strict tail calls are a
   trampoline (§11.4).
4. **Values** are a Go interface holding `Undefined`, `Null`, `bool`, `float64`, `*String` (UTF-16 with a Latin-1 form and ropes,
   JSS9), `*Symbol`, `*BigInt` and `Object`, the protocol's interface; ordinary objects keep their properties by shape; realms are
   values, many per agent (§11.5). **wai's values move at JS7, not JS4**: jsi's are new, after the spec and JSS32; wai keeps its own
   and its 47 rows untouched until the page world rehosts `gojs` on jsi's realm (§11.5.5).
5. **A case** is a top-level Go function `op_NAME` in rt of a fixed shape: the interpreter's node calls it now, the emitter (JS9)
   inlines it by mliri's m2g-cases method (doc/mlir/MLIRI.md §9); a check over its Go forms holds every case to the shape (§11.6).
6. **The checks** are own verdicts: jsi runs and reports each run's outcome, `arbace.js.check` judges it against the test's own
   metadata; records `test/js/check-eval.edn`, a row a run, and `test/js/check-lower.edn`, a census (§11.7.3); classes and
   negative controls as the other crops' (§11.7).
7. **Scope moved into JS4**: Proxy and Reflect (QuickJS's `test_loop` needs a Proxy, §11.7.2), proper tail calls (34 files of
   `language/`), Annex B's `language/` and its built-ins of the core's directories (987 files: sloppy mode's own semantics). Everything
   else JS5's or JS6's stays there, recorded as pending rows in JS4's record (§11.7.4).
8. **No key moves**: every new path is under `arbace_crop_paths`' JavaScript lines; no new top-level package or script library (§11.9).

### 11.2 The `js` dialect

#### 11.2.1 The shape

An op is a list: its name, its results, its operands, then its keyed parts, present only when not empty, in this order:

```
(NAME [RESULT...] [OPERAND...] :attrs {KEY VALUE ...} :loc [START END] :regions [REGION...])
(region (block LABEL [ARG...] OP ...) ...)
```

- NAME is a symbol `js.NAME` (a dot, not a slash: `js/Identifier` is a JS form's head, §2; a dialect's op is `js.get`); RESULTs and
  OPERANDs are SSA values, symbols `%0`, `%1`, ... numbered per function in definition order, so the print is deterministic.
- Every SSA value is a JavaScript value (§11.5.1): the dialect has one value type and writes none. Internal records (a Reference, an
  iterator record, a completion) are not values: a Reference is the op chosen for it (`js.get-named`, `js.name-get`, `js.super-get`),
  an iterator record two values (the iterator and its `next`), a completion the machine's control (§11.4.2). *As built (JS4.2a)*:
  an iterator record is kept in a frame slot (`js.get-iterator`'s `:slot`, read and closed by the `js.iterator-*` ops), not two
  values: the record's [[Done]] changes as the steps run, which two SSA values cannot say.
- `:attrs` is a map of static facts in Clojure data: keywords, strings (UTF-16 code units, a lone surrogate written `\uXXXX` as in §2's
  Literal), numbers (a double; `##NaN`, `##Inf`, `##-Inf`; `-0.0`), booleans, vectors and maps. Its keys are printed in the op's
  declared order (`test/js/dialect.edn`, §11.2.5), not a map's.
- `:loc` is the op's range in the unit's source, UTF-8 byte offsets as the JS forms' `:pos` (§4), so an op leads back to its form
  (CRS13 (b)'s provenance) and an error's position is the op's.
- A region is a list of blocks; a block has a label (`nil` for an unlabeled entry block) and arguments (SSA values the region's owner
  gives it: a catch's exception, a for-of step's value). The dialect is **structured**: a region has one block, and control leaves it
  only by its terminator or by an abrupt op (`js.break`, `js.continue`, `js.return`, `js.throw`, or any op that throws). Multi-block
  regions and successors are the kernel's shape and stay unused in JS4; the lowering into the control dialect (CR7) is where they appear.
- Visibility is MLIR's: a value defined in a block is visible in the regions nested below it; `js.func` is isolated from above (its body
  sees only its own values, and the outer bindings through its captures).
- A region that yields a value ends with `(js.result [] [%v])` (MLIR's `scf.yield`'s role; `js.yield` is JavaScript's `yield`).

**What is an op, what is an attribute**: an op is a step of evaluation (it happens in order, can throw, has an effect or makes a value);
an attribute is a fact fixed when the unit is lowered: an operator's kind, a slot's index, a dynamic name, a property key known
statically, a literal, the strictness, a function's kind, whether a TDZ check is needed, a label's id. A property key known statically
is an attribute of `js.get-named`; a computed key is an operand of `js.get`: two operand signatures are two ops, and an
attribute never changes what an op's operands are.

#### 11.2.2 The ops (the families; the names are the design's, `test/js/dialect.edn` the truth once JS4.2a lands)

| family | ops |
|---|---|
| constants | `js.const` (`:value` a number, a string, a boolean, `:undefined`, `:null`, `{:bigint "DIGITS"}`), `js.regexp` (`:pattern`, `:flags`), `js.template-object` (`:site`, `:cooked`, `:raw`: a tagged template's [[TemplateMap]] entry) |
| static bindings | `js.get-local`, `js.set-local`, `js.init-local` (`:slot`); `js.new-cell`, `js.copy-cell` (`:slot`: a captured binding's fresh cell, its per-iteration copy), `js.get-cell`, `js.set-cell`, `js.init-cell` (`:slot`); `js.get-captured`, `js.set-captured`, `js.init-captured` (`:index`); each read and assignment with `:tdz true` where the hole check stays (§11.3.3) and assignments with `:const true` (a TypeError) |
| dynamic bindings | `js.global-declare` (`:vars`, `:functions`, `:lexical`, `:consts`: GlobalDeclarationInstantiation's checks and bindings), `js.global-get`, `js.global-set`, `js.global-typeof`, `js.global-init` (`:name`); `js.scope-record` (a scope whose bindings live in a declarative record: `:names`, region), `js.with` (an object record around a region), `js.name-get`, `js.name-set`, `js.name-typeof`, `js.name-delete`, `js.name-callee` (two results: the callee and its this, a with-object's or undefined), `js.eval-declare` (EvalDeclarationInstantiation) |
| operators | `js.binary` (`:op` one of ECMA-262's binary operators but the short-circuit ones), `js.unary` (`:op`), `js.to-numeric`, `js.inc`, `js.dec`, `js.typeof`, `js.to-property-key`, `js.to-string` (a template's substitution), `js.require-object-coercible` |
| short-circuit and choice | `js.and`, `js.or`, `js.coalesce` (the right side a region), `js.cond` (two regions), `js.default` (a region run when its operand is undefined: defaults of parameters and patterns) |
| properties | `js.get-named`, `js.get`, `js.set-named`, `js.set`, `js.delete-named`, `js.delete` (`:strict`), `js.in`, `js.instanceof`, `js.super-get`, `js.super-set`, `js.optional` (an optional chain's short-circuit: its region runs unless the operand is nullish) |
| literals | `js.object`, `js.define-field` (CreateDataPropertyOrThrow), `js.define-method` (`:kind` `:method`, `:get` or `:set`, `:enumerable`, `:func`, `:home`), `js.set-prototype` (a literal's `__proto__:`), `js.copy-data-properties` (spread and rest, `:excluded` count), `js.array` (`:holes`), `js.array-append`, `js.array-spread` |
| iteration | `js.get-iterator` (two results), `js.iterator-step` (two results: done and value), `js.iterator-close`, `js.for-in-keys` (EnumerateObjectProperties' iterator) |
| control | `js.if`, `js.loop` (`:kind`, `:id`, `:per-iteration`: regions test, body, update), `js.for-in`, `js.for-of` (regions head and body: the binding's step and the iterator's close on an abrupt exit), `js.switch`, `js.label` (`:id`, `:name`, region), `js.break`, `js.continue` (`:target` an enclosing `js.label` or `js.loop` id), `js.block` (a scope: `:holes` slots set to the TDZ's hole, `:fresh` cells made at entry), `js.try` (regions body, catch with its block's argument, finally; an empty region for an absent part), `js.throw`, `js.return`, `js.result`, `js.completion` (`:empty`: a script's or eval's completion value, UpdateEmpty's rules applied by lower), `js.debugger` |
| functions | `js.func` (a definition, at the unit's top level, its body a region), `js.closure` (`:func`, `:captures`), `js.call` (`:spread`, `:tail`), `js.new`, `js.super-call`, `js.this`, `js.new-target`, `js.arguments` (`:mapped`), `js.rest` (`:from`), `js.eval` (a direct eval: `:strict` and the contexts §11.3.5 names), `js.class` (two results, the constructor and its prototype: `:func`, `:heritage`), `js.class-fields` (`:func`: the instance fields' initializer, ClassFieldDefinition records), `js.import-call` and `js.import-meta` (JS5) |
| suspension | `js.generator-start` (a generator's or async function's entry: the object made, the first suspension), `js.yield` (`:delegate`: its operand out, its result the value sent in), `js.await` (its operand awaited, its result the value) |
| later | `js.pending` (`:what`, `:milestone`: a construct whose ops come with a later milestone, private names at JS4; it aborts the run when executed, never when lowered) |

Size, an estimate: about 100 ops; the measured count is `test/js/dialect.edn`'s at JS4.2a.

**As built (JS4.2a)**: 111 ops, `test/js/dialect.edn` (each with its operands, results, attributes and their kinds, regions and
their kinds, traits and what it does; `jsi dialect`). Where the table above differs, and why:

- static bindings: no `js.copy-cell` and no `js.init-captured`: a loop's per-iteration copies are `js.loop`'s `:per-iteration` (and
  `:copy-record` when the head's scope is a record), and a captured binding is initialized by its declaring frame alone.
- dynamic bindings: `js.global-declare` takes the global functions' closures as operands (made first: unobservable) and `:vars`,
  `:functions`, `:lets`, `:consts`, `:annexb` (B.3.2.2's candidates); `js.scope-record`'s `:vars`, `:lets`, `:consts`, `:callee` (a
  named function expression's name) and `:var-scope` in place of `:names`; added `js.name-init`, `js.var-set` (B.3.2.1's copy into a
  record's var) and `js.annexb-set` (B.3.2.2's and B.3.2.3's copy, made when the instantiation found the name definable).
- `js.in` and `js.instanceof` are `js.binary`'s `:op` `"in"` and `"instanceof"` (the same signature); `#x in o` is `js.pending`.
- super: `js.super-get-named`, `js.super-get`, `js.super-set-named`, `js.super-set`, their operands the active function (its
  [[HomeObject]]) and this; delete of a super reference is `js.throw-error`.
- literals: `js.define-method`'s function is an operand (`js.method`'s closure, its home object the method's operand); `:kind` and
  `:enumerable` (an object literal's); `js.copy-data-properties` is the spread and `js.object-rest` a pattern's rest (the excluded keys
  its operands); `js.array` takes no `:holes`: `js.array-hole` adds one.
- iteration: `js.get-iterator` (`:slot`, `:async`), `js.iterator-step` (one result, undefined once done), `js.iterator-rest`,
  `js.iterator-close` (a normal completion) and `js.iterator-guard` (its region; the record closed on an abrupt completion), the record
  in a slot (§11.2.1); no `js.for-in-keys`: `js.for-in` holds EnumerateObjectProperties.
- control: `js.for-in` and `js.for-of` have one step region (its block's argument the key or value; the binding's TDZ scope around the
  operand is a `js.block`); `js.switch` a test region and a body region a clause, the default clause's test region empty and its
  index `:default`; `js.loop` `:copy-record`; `js.try` `:catch`, `:finally`, `:keep-completion`; `js.completion` takes no `:empty`
  (an op only where a statement's value becomes the completion value, §11.3.3); added `js.throw-error` (`:ctor`, `:message`: the
  errors lower places, §11.3.1) and `js.derived-return` (a derived constructor's return, its region giving this).
- functions: added `js.method` (a closure with a home object), `js.set-function-name` (a computed key's name, the closure marked
  `:computed-name`), `js.callee` (the active function), `js.param` (`:index`), `js.super-constructor` (GetSuperConstructor, before the
  arguments as SuperCall's order says), `js.init-fields`, `js.class-extends` (the heritage an operand) beside `js.class` (`:func` absent:
  the default constructor; no `:heritage`); `js.class-fields`' operands the constructor and the initializer's `js.method`;
  `js.arguments`' `:mapped` with `:cells` (the parameters' cells, -1 an index no parameter maps) or `:names` (in a record); `js.func`'s
  `:kind` also `:module`, `:static-block`, `:generator-method`, `:async-method`, `:async-generator-method`; `js.eval`'s contexts
  `:strict`, `:function`, `:method`, `:derived`, `:field`.

#### 11.2.3 How the constructs appear

- **A function** is `(js.func [] [] :attrs {...} :loc ... :regions [BODY])` with `:sym` (its name in the unit's table, `"f0"` the unit's
  own code, then the functions in source order), `:kind` (`:script`, `:eval`, `:normal`, `:arrow`, `:method`, `:get`, `:set`,
  `:constructor`, `:derived-constructor`, `:class-fields`, `:generator`, `:async`, `:async-generator`, `:async-arrow`), `:parent`,
  `:name`, `:length`, `:params`, `:strict`, `:this` (`:lexical` for an arrow, else `:strict` or `:sloppy`: OrdinaryCallBindThis' mode),
  `:arguments` (`nil`, `:mapped` or `:unmapped`), `:slots` (the frame's locals), `:regs` (its SSA values), `:captures` (how many cells
  its closure holds), `:source` (the range `Function.prototype.toString` returns). The body begins with FunctionDeclarationInstantiation
  as ops: the parameters bound, `arguments` made, vars set to undefined, functions' closures made, lexical slots set to the hole.
  *As built (JS4.2a)*: a frame's slots start holding the hole, so the body's own lexical slots need no op (a block's are `js.block`'s
  `:holes`); the parameters are `js.param` (`js.rest`) bound as their patterns say; the kinds also `:module`, `:static-block`,
  `:generator-method`, `:async-method`, `:async-generator-method`.
- **A closure capture** is a cell: a binding some inner function reads lives in a cell held by its declaring frame's slot
  (`js.new-cell`), and `js.closure`'s `:captures` lists where each of the new closure's cells comes from, `[:cell SLOT]` (the creating
  frame's) or `[:captured INDEX]` (the creating closure's own); the inner function reads it with `js.get-captured`. `this`,
  `new.target`, the home object and `arguments` that an arrow (or a direct eval) uses are cells of the enclosing function like any
  binding.
- **A block and a scope**: `js.block` with `:holes` (its lexical slots set to the hole) and `:fresh` (its captured lexical bindings'
  new cells), so a closure made in a loop's body captures that iteration's cell; `js.loop`'s `:per-iteration` copies the loop head's
  captured `let` bindings (CreatePerIterationEnvironment).
- **A loop and a label**: `js.loop` has three regions (test, ending with `js.result`; body; update), `js.label` one; each has an `:id`
  (a number unique in its function) and `js.break` and `js.continue` name the target by it: a label is an attribute, never a value.
- **try/finally**: `js.try`'s finally region runs on every completion of its body and catch region, then the completion resumes
  unless the finally region completes abruptly itself (§11.4.2).
- **A generator's suspension point** is `js.yield` in its `js.func`'s body (`:kind :generator`), after `js.generator-start`; the
  op's result is the value `next` sends, its possible completions (a `throw` or `return` sent in) are the op's, as a call's are. The
  machine runs it at JS5 (§11.4.4); JS4 lowers it and aborts the run as pending if it is reached.

The print of this file (`jsi lower`, as built at JS4.2a: the global function's closure made first, an operand of `js.global-declare`;
the parameter bound by `js.param`):

```js
var x = 1;
function f(a) { let y = a + x; return () => y; }
```
```
(js/ir {:goal :script :strict false :funcs 3})
(js.func [] [] :attrs {:sym "f0" :kind :script :strict false :slots 0 :regs 2} :loc [0 60]
  :regions [(region (block nil []
    (js.closure [%0] [] :attrs {:func "f1"} :loc [11 59])
    (js.global-declare [] [%0] :attrs {:functions ["f"] :vars ["x"]})
    (js.const [%1] [] :attrs {:value 1.0} :loc [8 9])
    (js.global-set [] [%1] :attrs {:name "x"} :loc [4 5])))])
(js.func [] [] :attrs {:sym "f1" :kind :normal :parent "f0" :name "f" :length 1 :params 1 :strict false :this :sloppy :slots 2 :regs 5 :source [11 59]} :loc [11 59]
  :regions [(region (block nil []
    (js.param [%0] [] :attrs {:index 0} :loc [22 23])
    (js.init-local [] [%0] :attrs {:slot 0} :loc [22 23])
    (js.new-cell [] [] :attrs {:slot 1})
    (js.get-local [%1] [] :attrs {:slot 0} :loc [35 36])
    (js.global-get [%2] [] :attrs {:name "x"} :loc [39 40])
    (js.binary [%3] [%1 %2] :attrs {:op "+"} :loc [35 40])
    (js.init-cell [] [%3] :attrs {:slot 1} :loc [31 32])
    (js.closure [%4] [] :attrs {:func "f2" :captures [[:cell 1]]} :loc [49 56])
    (js.return [] [%4] :loc [42 57])))])
(js.func [] [] :attrs {:sym "f2" :kind :arrow :parent "f1" :length 0 :params 0 :strict false :this :lexical :slots 0 :regs 1 :captures 1 :source [49 56]} :loc [49 56]
  :regions [(region (block nil []
    (js.get-captured [%0] [] :attrs {:index 0} :loc [55 56])
    (js.return [] [%0])))])
```

The arrow's read keeps no `:tdz`: the closure is made after `y`'s initialization in the same straight-line code (§11.3.3).

#### 11.2.4 The printed form and its readers

`jsi lower [--strict] [--module] FILE` prints a unit: a header `(js/ir {:goal G :strict B :funcs N})`, then its `js.func` ops one form
each, a block's ops a line each, regions indented two spaces. `arbace.js.dialect` (`arbace/js/dialect.ae`) reads it with the Clojure
reader, **verifies** it against `test/js/dialect.edn` (each op's name known, its operand, result and region counts, its attributes'
keys and kinds, a region's terminator, every SSA value defined before its use and visible, every `:target` an enclosing `js.label` or
`js.loop` of the function, every `:func` a symbol of the unit, slots and capture indices in range) and **prints it again** in the same
layout; the check (§11.7.5) holds the two prints equal byte for byte, as the two strippers are held equal (§9.6). The verifier is
Arbace's, not jsi's: the machine trusts lower, the check does not.

*As built (JS4.2a)*: `arbace.js.dialect`'s verbs `verify TABLE PRINTS OUT` (a `jsi lower --batch` output, each unit after a line
`;; unit ID`), `inventory TABLE INVENTORY` and `controls`; its rules also: the keyed parts in their order and present only when not
empty; the values numbered in print order (results before the op's regions, a block's arguments before its ops) and `:regs` of them;
an `:id` unique in its function; a `:target` also a `js.for-in`'s, `js.for-of`'s or `js.switch`'s (a `js.continue`'s a loop's); a
`:func`'s `:parent` the function that makes it and its `:captures` as many as the closure gives; a `:value` region ending with a
terminator, `js.result` only there; a terminator only last in its block; a `:step` region one block argument, a `:handler` one when
its `js.try` has `:catch`, else empty; the header's `:funcs` the count of `js.func` forms, `"f0"` first. Doubles print as the
Clojure reader's printer writes them (Java's `Double.toString`), strings ASCII with `\uXXXX` (upper-case hex) for every other code
unit. Over the check's 57,601 units (326 MB of prints) it takes about 37 s and 1.5 GB a shard of 14,400 units on stage 0.

#### 11.2.5 Its table and its inventory

The ops' signatures are one Go table in `go/arbace/js/ir` (each op's name, operands (a count, or variadic after N), results,
attributes (key, kind, required or not, in print order), regions (count, each's kind: statement, value or block-argument), traits
(`:throws`, `:pure`, `:terminator`, `:suspends`, `:scope`)). `jsi dialect` prints it as Clojure data, committed as
`test/js/dialect.edn` and compared with a fresh print by the lower check (a stale table fails, as `bin/generated-check` holds the
generated variants). The **inventory** (CRS22 (a), which JSS29 (c) asks from the first day) is `test/js/inventory.edn`: each op of the
table with its axes (doc/CORE-SURVEY.md §2: evaluation strategy, control, memory, typing, dispatch, modules, numerics, strings,
concurrency) and its candidate core ops (the managed dialect's property access and calls, the control dialect's prompts for the
suspension ops, the numerics' defined results), kept in the crop's own directory until CRS22 (a) places inventories
(`test/core/inventory/`); `arbace.js.dialect`'s `--inventory` check holds it complete against the table, with its negative control (an
op left out fails). *As built (JS4.2a)*: the table's region kinds are `:statement`, `:value`, `:step` (one block argument) and
`:handler` (one when the op's `:catch` is true), and `:repeat` marks `js.switch`'s list; the inventory's 111 ops each have the nine
axes as keywords (their values named in its header) and `:core`, a vector of candidate core op names (`managed.get-property`,
`control.prompt`, `cell.load`, ...: proposals for CR7, not decisions); the check is the verb `inventory` (no `--inventory` flag).

#### 11.2.6 Borrowed from MLIR, not MLIR's

The parts are MLIR's generic shape's (a dialect-qualified name, results, operands, attributes, regions of blocks with arguments,
locations, dominance, isolation from above, region terminators), so the kernel (CR1) can take the dialect by a mechanical re-spelling
when it fixes its data (JSS29 (c)'s mitigation). The spelling is not MLIR forms' (doc/mlir/SPEC.md §5): no `op` head (the name is the
head), no types (one value type), attributes as plain Clojure data and not MLIR's attribute forms (`(int 1 i8)`), locations as byte
ranges and not file locations, no successors. No MLIR tool reads or prints it, mliri never runs it, and MLIR's forms are not touched
(CRS1 (c), CRS2 (b): the kernel borrows the shape, MLIR stays faithful).

### 11.3 The IR compiler (JSS31 (a))

`go/arbace/js/lower` (Go forms, written in Go in a module copy and converted as §7 says) lowers the front end's tree (`*js.Node`, §7's
`ast.go`) to the dialect's Go structures (`go/arbace/js/ir`: `Unit`, `Func`, `Op`, `Region`, `Block`), which `jsi lower` prints and the
machine compiles. It runs when a script is loaded and at run time for a direct or indirect `eval` and for `Function`'s
CreateDynamicFunction, so an AOT program needs no Arbace executable to evaluate code (JSS31 (a)'s reason). A unit's lowering is cached
in the process by the SHA-256 of its text, goal and strictness (test262's harness files are lowered once a process, §11.7.2). TypeScript
is stripped first (`Strip`, §9.5) and lowered as the JavaScript it becomes.

*As built (JS4.2a)*: `lower.Lower(src, prog, Options{Module, Strict, Eval})` returns an `*ir.Unit` (its `Funcs` the `js.func` ops;
no `Func` type of its own: a function is its op), or an error for a fault; `Options.Eval` (`EvalContext{Direct, Strict}`) lowers an
eval's code (goal `:eval`: its references by name through the caller's records). The unit cache by digest comes with the machine
(JS4.2b), as does `arbace.js.cases` (§11.6's shape check, §11.7.5). Code after a terminator (a `return`, `break`, `continue`, `throw`)
in the same block is lowered and dropped. Every op made from a node has its `:loc`. The analysis (`scope.go`) runs over the whole
unit first (scopes, declarations, references, the eval and with sites, Annex B's candidates), then the storage is decided and each
function lowered (`func.go`, `stmt.go`, `expr.go`, `pattern.go`, `class.go`), an inner function when its closure is made.

#### 11.3.1 Early errors are the parser's

The front end rejects what ECMA-262's early errors reject (§5), so lower assumes a valid tree and has no error of its own but a fault
(a construct it does not know: an internal error, never a SyntaxError). The errors ECMA-262 raises later are ops' throws:
GlobalDeclarationInstantiation's and EvalDeclarationInstantiation's conflicts (`js.global-declare`, `js.eval-declare`), Annex B's
web-compatible assignment target (a ReferenceError when evaluated, §5's last item: `js.throw` of a ReferenceError at the target).
*As built (JS4.2a)*: that throw is `js.throw-error` (`:ctor :ReferenceError`, after the call is evaluated), also for `delete` of a
super reference.

#### 11.3.2 Scopes

Lower runs ECMA-262's static semantics (VarDeclaredNames, LexicallyScopedDeclarations, the instantiations) over each function and
block, then resolves every identifier to the innermost binding:

- a binding no closure captures and no dynamic scope can reach: a frame **slot** (`js.get-local`);
- a binding some inner function captures: a **cell** in its declaring frame's slot (`js.new-cell` when its scope is entered,
  `js.get-cell`), read by the inner function through its closure (**captured**, `js.get-captured`);
- a binding a **dynamic scope** can reach: a name in a declarative record (`js.scope-record`) or the global scope (`js.global-*`),
  read by name (`js.name-get`), so that `with` (an object record pushed by `js.with`), a sloppy direct `eval`'s var declarations
  (EvalDeclarationInstantiation adds them to the enclosing function's record) and a direct `eval`'s reads of any visible binding find
  it. A function that holds a direct `eval` or a `with` (or encloses one through arrows, which share its scope) keeps every binding
  visible from that point in records, its own and its enclosing functions' (QuickJS's way: the scope that `eval` can see is made of
  records, the rest stays in slots).
- an unresolved identifier: the global scope (`js.global-get`, a ReferenceError when absent; `js.global-typeof` for `typeof`).

*As built (JS4.2a)*: a scope is dynamic when a direct eval's site or a `with`'s body is inside it: every scope from the site's (the
`with`'s own scope's parent) out to the unit's, across the functions around it; a dynamic scope's bindings are names in its
`js.scope-record` (a function's parameters and its body's vars in records too, `:var-scope` the one a sloppy eval's vars go to). A
script's top-level bindings are the global scope's (`js.global-*`), a module's slots or cells (its imports `js.pending`, JS5's). A
mapped `arguments` object's parameters are cells. A call whose callee is a name resolved by records is `js.name-callee` (its this a
with-object's). The pseudo-bindings `%this`, `%new.target` and `%callee` (the home object is the active function's [[HomeObject]])
are bindings of each non-arrow function's parameter scope, so an arrow or an eval reaches them as any binding (a slot, a cell, or a
record's name: `js.name-get "%this"`); unresolved (a script's or an eval's code), their name is looked up at the chain's end, the
frame's or the realm's (the global this, undefined).

#### 11.3.3 TDZ, `this`, `arguments`, hoisting

- **TDZ**: a lexical binding holds the hole until its declaration runs (`js.block`'s `:holes`, `js.new-cell`); a read or assignment
  keeps `:tdz true` unless lower proves the binding initialized: the use follows the declaration in the same scope's straight-line
  code (no loop back-edge or `switch` case between), or the use is in a closure made after the declaration in that code. A captured
  binding read by a function declared before it (hoisted) keeps the check.
- **`this`** is a frame's (`js.this`) after OrdinaryCallBindThis (the function's `:this` mode: undefined becomes the global object
  and a primitive its wrapper in sloppy code); an arrow's and a direct eval's `this` is the enclosing function's, captured; a derived
  constructor's `this` is a cell holding the hole until `super(...)` returns (a ReferenceError before, `js.super-call`'s binding twice
  a ReferenceError after).
- **`arguments`**: `js.arguments` at entry when the body uses it (or holds a direct eval) and no parameter or lexical binding of that
  name shadows it; `:mapped` for a sloppy function with simple parameters, whose parameters are then cells the arguments exotic object
  aliases (§11.5.4); unmapped otherwise.
- **Hoisting**: the instantiations as ops at the start of a body (§11.2.3): `var` bindings set to undefined, function declarations'
  closures made and bound, lexical bindings set to the hole. **Annex B's function in a block** (B.3.2.1 for functions, B.3.2.2 global
  code, B.3.2.3 eval code): in sloppy code, when no conflict B.3.2 names exists, a `var` binding of the function's name is added to
  the function (or global, or eval) scope, and at the declaration's place in the block the block's binding is copied into it
  (`js.get-local` then `js.set-local`, or the record's ops): plain ops, the semantics being lower's.
- **Completion values** for a script, an eval's code and `Function`'s body none: `js.completion` ops placed by UpdateEmpty's rules, so
  `eval("1; if (true) {}")` gives 1 (94 files of test262's JS4 scope test completion values, their names `cptn-*`).
  *Corrected (JS4.2a)*: by ES2015's UpdateEmpty that eval gives undefined, not 1: an `if` statement's completion is
  UpdateEmpty(C, undefined), so the empty block's empty becomes undefined (test262's `cptn-if-*`, `S12.5_A9`'s kin). As built: an
  expression statement sets the value (`js.completion`); an `if`, a loop, a `switch`, a `with` and a `try` set it to undefined at their
  start (and a catch clause at its start), so a body that completes empty leaves undefined and one that sets a value leaves it; a
  `finally` block's normal completion keeps the value before it (`js.try`'s `:keep-completion`); `break` and `continue` keep the
  value set so far (the register's).
- **Tail position** (ECMA-262's IsInTailPosition, strict code only): `js.call`'s `:tail true`, which the machine honours (§11.4.3).
  *As built (JS4.2a)*: in strict functions that are not generators or async (and not a script's or module's code); a `return`'s
  expression, through `?:`, `&&`, `||`, `??`, comma and parentheses, and tagged templates; not inside a `try` block with a catch or
  finally, a catch block with a finally, or a `for-of` body (whose iterator is closed after the call would return; ECMA-262 names
  the `for-of` body a tail position: a decision to confirm at JS4.2b against test262's `tco` files, none of which use `for-of`).
  *Confirmed at JS4.2b* (§11.8's "As built: JS4.2b"); and a derived constructor's `return` is no tail position either (its
  value and `this` are [[Construct]]'s after it).
- *As built (JS4.2a)*, beside the above: a catch clause's parameters start in the hole too (`catch ({e = e})` throws); a derived
  constructor's `this` keeps `:tdz` on every read; a `switch`'s case bodies are lowered with their scope's bindings unproved at each
  case; Annex B's copy is `js.annexb-set` in a script's and a sloppy eval's code, `js.var-set` when the function's var scope is a
  record, else the plain set of the var's slot or cell.

#### 11.3.4 Classes and literals

Object literals become `js.object` and a `js.define-*` an element in order; classes ClassDefinitionEvaluation's order of steps as ops:
the heritage, `js.class`, each element's key (computed keys in order) and `js.define-method` on the constructor or its prototype with
the home object, the instance fields' initializer as a `js.func` of kind `:class-fields` named by `js.class-fields`, static fields and
static blocks as such functions called once. Private names (JS5's) lower to `js.pending`.

*As built (JS4.2a)*: `js.class` (or `js.class-extends` with the heritage, evaluated in the class's scope) gives the constructor and
its prototype; each method is `js.method` with its home object (the prototype, or the constructor for a static one) and
`js.define-method`; a computed field's key is evaluated in order and kept in a cell the initializer captures; the instance fields'
initializer is a `js.method` of kind `:class-fields` with the prototype as home, named by `js.class-fields`; the class's inner
binding is initialized; then the static fields' and blocks' initializer (home the constructor; a static block its own `js.func` of
kind `:static-block`) is called with the constructor as this. A derived constructor's `super(...)`: `js.super-constructor`, the
arguments, `js.super-call` with new.target, this bound (`:bind-this`), `js.init-fields`; its return is `js.derived-return`. An object
literal's method, getter and setter are `js.method`s defined enumerable, `__proto__: v` is `js.set-prototype`, a spread
`js.copy-data-properties`; NamedEvaluation gives an anonymous function its static name (`:name`) or, for a computed key,
`js.set-function-name` after it. `using` declarations (JS5's explicit resource management) are `js.pending`.

#### 11.3.5 `eval` at run time

A direct eval (`js.eval`, chosen by lower where the callee is the identifier `eval`, parenthesized or not (a Reference, EvaluateCall's test; `(0, eval)(s)` is indirect)) runs,
when the callee is the realm's %eval%: the front end parses the string with the context's options (strict when the caller is or the
code says so; `new.target`, `super` property and call, `arguments` and class-field restrictions as the caller's function allows,
the attributes of `js.eval` saying which), lower lowers it against the caller's records (the reachable bindings are records by
§11.3.2), and the machine runs it in a new frame whose record chain is the caller's. An indirect eval and `Function` lower against
the global scope.

*As built (JS4.2a)*: `js.eval`'s operands are the callee, its this (as a call's: `js.name-callee` when the name resolves through
records) and the arguments; `:strict` (the caller's code), `:function` (the nearest non-arrow function is not the unit's code),
`:method`, `:derived` and `:field` (that function is a method, a derived constructor, a class field initializer). An eval's code is
lowered with `Options.Eval`: its top-level vars and functions are `js.eval-declare`'s (`:vars`, `:functions` with their closures as
operands, `:annexb`) and set by name, its lexical bindings its own (slots, or a record when an eval inside it can see them). Its
parse options (`new.target`, `super`, ...) are the front end's at JS4.2b, which first runs it.

### 11.4 The frame machine

#### 11.4.1 Closure compilation over heap frames

The machine compiles each `js.func` once (when its first closure is made, cached on the unit's `Func`) into Go closures: one node per
op, `func(f *Frame) Ctl`, a block a slice of nodes run in order. An op's node reads its operands from the frame's registers, calls
its case (§11.6), writes its results into registers, and returns its control. A frame is a heap object: the agent, the function object
and its captured cells, the registers (`:regs` values), the slots (`:slots`), `this`, `new.target`, the arguments, the record chain,
the completion value and the return value.

Why closures: the node is exactly the case wrapped (the staged definition's interpreter half, §11.6), with no decode step (a bytecode
needs one per op) and no `switch` over the tree's kinds (a tree walk pays it per op and re-reads the attributes); the emitter's output
(JS9) has the same shape with registers as Go locals, so the two halves differ only by the step they make static. The alternatives:
a register bytecode (goja's family) is the faster interpreter in C, not clearly in Go, and needs its own encoder, decoder and
disassembler beside the dialect; a tree walk over the dialect is the slower. Why registers rather than passing values between nested
closures: an SSA value used twice, or across regions, needs a home anyway, and one convention keeps the node builders uniform; fusing
single-use operands into their user is an optimization the machine may add without changing the dialect.

**The speed it needs** (estimates, to measure at JS4.2b): JS4's test262 scope is 39,996 runs (§11.7.4). Each run makes a realm,
evaluates its harness files (lowered once a process and cached) and the test (parsed, lowered, run). At an estimated 2-10 ms of CPU a
run (the parse and the realm dominate; a test's own code is small) the whole scope is about 1.5-7 CPU minutes, under 2 minutes of wall
at `--jobs 4`; the bound the check is designed to is 60 ms a run on average (10 minutes of wall at `--jobs 4`). Each run has a step
limit (loop back-edges and calls counted, an abort past it) and each shard a CPU-time limit with a quiet retry (`bin/lib/limit.bash`'s
way), so a machine's bug that loops costs one row, not the run.

#### 11.4.2 Completions and exceptions as a channel

A node returns a `Ctl`: normal, break (target id), continue (target id), return (the value in the frame), throw. A **throw** is the
agent's exception register (`ag.exc`, a JavaScript value, and a flag, since `undefined` can be thrown): a case that throws sets it
and returns, and a node whose op has the `:throws` trait returns `Ctl` throw when it is set; a node whose op cannot throw tests
nothing. `js.try` runs its body's nodes; on throw it clears the register and runs the catch region with the value as its block's
argument; its finally region runs after either with the pending `Ctl` saved, which resumes unless the finally region's own `Ctl` is
abrupt. Loops and labels consume the break and continue that name them. No Go panic and no `recover` in JavaScript-to-JavaScript
execution, whose throws are frequent in test262 (4,941 of JS4's 21,329 files use `try` or `assert.throws`).

The built-ins (rt) throw the same way (`return ag.Throw(TypeError, "...")`, which sets the register and returns the zero value), and
ECMA-262's `?` is a test of the register after a call (`v := ToNumber(ag, x); if ag.Abrupt() { return nil }`): the spec's algorithms
keep their steps. A Go panic of `*Throw` exists only across host boundaries that cannot return a register (wai's `gojs` imports,
JS7), as wai's `*JSThrow` today. An **abort** (a `js.pending` reached, the step limit, an internal fault, the call depth past its limit
when the RangeError itself cannot be made) is a Go panic of `*Abort` recovered by the driver at the run's top: no `finally` runs, the
run's outcome is the abort with its reason. The call depth: a counter on the agent, a RangeError past a limit (implementation-defined,
set at JS4.2b, so a deep recursion is a RangeError and not Go's stack overflow). *As built (JS4.2b)*: the depth 4,000 calls, the step
limit 10,000,000 a run; `js.try`'s catch and finally are built with the register as above.

#### 11.4.3 Calls and proper tail calls

`js.call` on a function object enters [[Call]] (§11.5.2): an ordinary function makes its frame and runs its compiled body; a built-in
calls its Go function. A **tail call** (`:tail true`, strict code) returns `Ctl` tail-call with the callee and arguments in the frame,
and the [[Call]] loop of the caller's caller reuses its position (a trampoline), so a strict recursion in tail position runs in
constant Go stack: test262's 34 `tcoHelper.js` files of JS4's scope recurse 100,000 deep (`$MAX_ITERATIONS`). ECMA-262 makes proper
tail calls part of the language (stage 4, in scope by JSS7 (a)); none of the 34 calls through `Function.prototype.call` or `apply`.

#### 11.4.4 Suspension (JS5) and the job queue

A generator's, async function's or async generator's body runs on a one-shot coroutine (`iter.Pull`'s runtime coroutine, `newcoro` and
`coroswitch`, present in TamaGo's go1.27.1: `src/iter/iter.go` `Pull`, `src/runtime/coro.go`): `js.yield` and `js.await` switch to the
resumer with the frame (already on the heap) left as it is, and resume with the sent completion. This is CRS7 (b)'s one-shot delimited
control as Go gives it, and the lowering into the control dialect (CR7) maps `js.generator-start` to a prompt and `js.yield` to a
suspension. Rejected: a state machine made by the lowering (regenerator's way), which splits every region around a `yield`, `try` and
`finally` included, and gives up the structure the dialect keeps; CPS (CRS7 (c)). Whether coroutines work in a `GOOS=js` build is JS8's
to measure (an estimate: they are the runtime's, not the OS's). **The job queue's hook**: the agent's queue of jobs (HostEnqueuePromiseJob
and the cleanup of FinalizationRegistry, JS5), drained by the host after a script's evaluation and between macrotasks (JSS12 (a)); JS4
has the queue and the hooks and no job makes one.

### 11.5 Values and the object protocol (JSS32 (a))

#### 11.5.1 Values

`Value` is a Go interface; its concrete types: `Undefined` and `Null` (empty structs, one value each), `bool`, `float64` (Number; NaN
canonical, -0 kept), `*String`, `*Symbol` (its description, and its key when registered by `Symbol.for`; the well-known symbols shared
by every realm of the agent cluster), `*BigInt` (`math/big`; its operations JS5's), and `Object` (§11.5.2). A type switch is the
dispatch, CRS4 (b)'s messages over native representations, and wai's values have the same Go shape (§11.5.5). A float64 boxed into the
interface costs an allocation; small integers are kept in a table of boxed values made once (an optimization the slice may measure, not
a second number type: ECMA-262's Number is one type).

**Strings** (JSS9 (a)): `*String` is UTF-16 code units, stored as bytes (the Latin-1 form) when every unit is below 256, else as
`[]uint16`; a concatenation past a length makes a rope (left, right, length), flattened when indexed. A lone surrogate is a unit like
any other; a Go string (UTF-8) appears only at host boundaries, a lone surrogate there U+FFFD. Property keys are **interned**: a
`*String` key is the one atom of its units (a process-wide table, a mutex when JS5's agents share it), so a shape's lookup compares
pointers; an array index (a canonical numeric string up to 2^32-2) is a key of its own kind holding the number.

#### 11.5.2 The protocol

```go
type Object interface {
    GetPrototypeOf(ag *Agent) Object                    // [[GetPrototypeOf]] (nil: null)
    SetPrototypeOf(ag *Agent, proto Object) bool        // [[SetPrototypeOf]]
    IsExtensible(ag *Agent) bool                        // [[IsExtensible]]
    PreventExtensions(ag *Agent) bool                   // [[PreventExtensions]]
    GetOwnProperty(ag *Agent, k Key) (Desc, bool)       // [[GetOwnProperty]] (false: undefined)
    DefineOwnProperty(ag *Agent, k Key, d Desc) bool    // [[DefineOwnProperty]]
    HasProperty(ag *Agent, k Key) bool                  // [[HasProperty]]
    Get(ag *Agent, k Key, receiver Value) Value         // [[Get]]
    Set(ag *Agent, k Key, v Value, receiver Value) bool // [[Set]]
    Delete(ag *Agent, k Key) bool                       // [[Delete]]
    OwnPropertyKeys(ag *Agent) []Key                    // [[OwnPropertyKeys]]
}
type Callable interface { Object; Call(ag *Agent, this Value, args []Value) Value }                      // [[Call]]
type Constructor interface { Callable; Construct(ag *Agent, args []Value, newTarget Object) Object }   // [[Construct]]
```

Every method throws through the register (§11.4.2). The built-ins, the machine's property ops, the hosts (test262's now, the page world
and the Bun layer later) reach objects only through this interface and ECMA-262's abstract operations written over it (`Get`, `Set`,
`CreateDataPropertyOrThrow`, `OrdinaryGetPrototypeOf`, ...); the ordinary object's storage is reached only by its own methods and by
the machine's fast paths for ordinary objects (named in the machine's files, a list the case-shape check prints). So the managed dialect
can later implement the same interface (JSS32 (a)'s reason), and Proxy is the protocol's own test: every trap is one of its methods.

#### 11.5.3 Ordinary objects

`*Ordinary` holds the prototype, the extensible flag, a class tag for internal slots ([[ErrorData]], [[BooleanData]], ...), a
**shape** and the property values in a slice, and the **elements** (array indices) in a dense slice while dense, else in a map of
indices kept sorted for [[OwnPropertyKeys]]. A shape is an immutable node (parent, key, attributes, the value's index) with a table of
transitions, shared by objects built alike, so property order is creation order for free; an object with many properties or a deleted
one moves to a dictionary of its own. The order ECMA-262 asks (integer indices ascending, then strings, then symbols, in creation
order) is the elements' then the shape's. Accessors hold their getter and setter in the value slot. Inline caches keyed by shape at
property sites are the machine's later optimization (and AOT's, §7); JS4 measures before adding them.

#### 11.5.4 Exotic objects, functions and the realm

- **Exotic objects in JS4**: Array ([[DefineOwnProperty]] of `length` and indices), String (its indices and `length`), the arguments
  object (mapped: indices aliasing the parameters' cells until deleted or redefined), the bound function, Proxy (every method a trap
  with its invariants), and the global object (ordinary, the realm's). Integer-indexed typed arrays and module namespaces are JS5's.
  Each is a Go type embedding `*Ordinary` and overriding the methods ECMA-262 overrides.
- **Function objects**: an ordinary function (`*Function`: its compiled `Func`, its captured cells, its realm, `this` mode, home object,
  fields, kind, constructor kind, strictness, source range) and a built-in (`*Builtin`: a Go function `func(ag *Agent, this Value,
  args []Value, newTarget Object) Value`, its realm, `length` and `name`, made by CreateBuiltinFunction). `%ThrowTypeError%` once a realm.
- **The realm** is a value: its intrinsics (an array indexed by a Go enumeration of ECMA-262's well-known intrinsics, §6.1.7.4's table, plus the
  ones the algorithms name), its global object and global environment (the object record and the declarative record of
  GlobalDeclarationInstantiation), its [[TemplateMap]] and its host's hooks. `NewRealm(ag)` builds every intrinsic eagerly (a fresh
  realm per run is test262's rule; its cost, measured at JS4.1: about 18 µs for a fresh agent and realm of the skeleton on
  the arm64 host, 20,000 selfcheck cases in 0.35 s).
  An agent holds its current realm, the exception register, the job
  queue and the call depth; `$262.createRealm` is `NewRealm` on the same agent; every function knows its [[Realm]], so cross-realm
  `instanceof`, GetFunctionRealm and the prototypes of objects made by another realm's constructors are as ECMA-262 says.
- **The host's hooks** (an interface the host gives `NewRealm`): HostEnsureCanCompileStrings, HostEnqueuePromiseJob,
  HostMakeJobCallback, HostCallJobCallback, HostPromiseRejectionTracker, HostEnqueueFinalizationRegistryCleanupJob,
  HostLoadImportedModule, HostGetImportMetaProperties, HostHasSourceTextAvailable, and the globals the host defines (test262's `print`
  and `$262`, §11.7.1). JS4 calls the ones its built-ins reach; the others are declared and JS5's.

#### 11.5.5 wai's values: what moving means

wai has, for its headless `gojs` world (doc/wasm/WAI.md §10), 4,585 lines of JavaScript on its side (`go/arbace/wai/`: `js.ae` 365,
the values; `jsrt.ae` 1,248, a realm and the conversions; `jseval.ae` 1,152, a subset evaluator; `gojs.ae` 911, `gojsnode.ae` 475 and
`gojspage.ae` 434, the import ABI and the fakes). Its values are the same Go shape as jsi's (a bool, a float64, a string, a symbol, an
object) but their strings are Go strings (UTF-8, a lone surrogate not representable: against JSS9), their objects a map with a key
order and no shapes, their functions two Go fields rather than [[Call]] and [[Construct]], and their throws Go panics (`*JSThrow`).
Its 47 rows (`bin/wai js`, `test/wasm/js-results.edn`) judge it.

**Decided: jsi's values and realm are new, after ECMA-262 and the protocol; wai's move onto them at JS7, not at JS4.** JS4 ports the
pieces of wai that are ECMA-262's algorithms (Number::toString, StringToNumber, the conversions; Date's day arithmetic waits for JS6)
into rt over jsi's values, each file saying what it ports from (wai is Arbace's own: no licence entry). wai is not edited by JS4: its
files, its build, its 47 rows and its keys stay as they are. At JS7 the page world (`go/arbace/js/page`, §13.1 of the survey) takes
`gojspage`'s fakes as protocol objects, `gojs`'s 24 imports and reference table import `arbace/js/rt` (wai's build then prints
`go/arbace/js` beside its forms: both crop paths, no key moves), `js.ae`, `jsrt.ae` and `jseval.ae` are deleted (jsi's eval replaces
the subset, WAS17 (b)'s note), and the 47 rows, unchanged, are that move's judge (the survey's JS7 exit). Rejected: moving wai's
values into jsi now, which would give jsi Go strings, a map per object and panics for throws, against JSS9 and JSS32, and then rewrite
them in place; and a shared package now, which jsi would not use. The cost of the choice is two value models from JS4 to JS7, wai's
small and frozen.

### 11.6 Staged definitions (JSS30 (c))

Each op is **defined once**: its signature in `go/arbace/js/ir`'s table (§11.2.5: data, read by lower, the printer, the verifier, the
inventory and the machine) and its semantics in one **case**, a top-level Go function of rt's `ops_*.go` files:

```go
// op_binary is js.binary's case: s its statics (the operator, decided when the node is made), a and b its operands.
func op_binary(ag *Agent, f *Frame, s *static_binary, a, b Value) Value { ... }
func make_static_binary(op *ir.Op) static_binary { ... } // the statics, from the op's attributes
```

The shape every case keeps (F1 (a)'s and F7's discipline, `arbace.c2j.node`'s `defnode`: one text read twice):

- its parameters are the agent, the frame, its statics (a struct made by `make_static_NAME` from the attributes when the node is
  made: defnode's `(static T form)`), its operands (`Value`), its regions (`Region`, a function the case calls to run one: defnode's
  `(run ...)`) and nothing else; it returns a `Value` (an op with a result), a `Ctl` (a control op), or both for two-result ops;
- it reaches only its parameters, its locals, rt's functions and constants: no package variable but through the agent, no closure
  it keeps, no `recover`;
- an op whose case can throw has the `:throws` trait.

**The interpreter's half**: the machine's node for an op is its case called with the statics made once and the operands read from
registers: one line a op in rt's node table (`nodes[ir.Binary] = node2(make_static_binary, op_binary)`, a builder per arity), glue
the case-shape check holds complete (an op without a node, or a node without its case, fails). **The emitter's half** (JS9, JSS30
(c)'s "for AOT later"): the case's Go forms, read as data, inlined at each op with the operands replaced by the registers' Go locals,
the statics lifted as constants and a region's call replaced by its region's emitted code, as mliri's m2g-cases inlines its
registered closures (doc/mlir/MLIRI.md §9, DECISION 633-N6 (a); there the cases are closures run symbolically, here they are plain
functions whose shape is checked from the first day, so nothing is refused). **Now**: JS4 builds the interpreter's half only, and
`arbace.js.cases` (`arbace/js/cases.ae`) reads rt's Go forms (`go/arbace/js/rt/ops_*.ae`) and checks every case's shape against the
table, so that the emitter can be written at JS9 without touching a case. Structural ops (`js.if`, `js.loop`, `js.try`, `js.label`)
are cases like the others, their regions parameters: one discipline, no hand-written control in either half.

### 11.7 The checks: own verdicts

No engine runs at check time: no node, no bun, no QuickJS, no browser. jsi runs each run and prints its **outcome** (completed; threw,
with the value's constructor's name and its message as `ToString` gives it; rejected by the front end, with its constructor; aborted,
with the abort's reason); `arbace.js.check` (`arbace/js/check.ae`, on stage 0) plans the runs from each test's own metadata and judges
each outcome against it, so a control can judge one run's outcome against another case's metadata without running again (wai's `vs`
controls' way).

#### 11.7.1 test262's harness and host

- **The harness**: `harness/assert.js` (184 lines) and `harness/sta.js` (28: `Test262Error`, `$DONOTEVALUATE`) evaluated as scripts in
  the run's realm before the test, then each of the test's `includes:` in order, unless the test is `raw`; each a Script of its own
  (one ScriptEvaluation each, in the test's strictness, lowered once a process and cached by digest: `propertyHelper.js`, 575 lines,
  is included by 2,015 of JS4's files). The test is parsed before any harness file runs, so a parse negative evaluates nothing.
- **The host** (`go/arbace/jsi`'s test262 host): `print` (writes its argument's ToString to the run's output), and `$262` with
  `createRealm` (a new realm on the run's agent, its own `$262`), `evalScript` (ParseScript and ScriptEvaluation in that realm; a
  SyntaxError thrown into the caller), `global`, `gc` (Go's `runtime.GC`; its users are JS5's WeakRef and FinalizationRegistry tests),
  `IsHTMLDDA` (an object whose `typeof` is `"undefined"`, falsy, `== null`: Annex B's [[IsHTMLDDA]]), `detachArrayBuffer`
  and `agent` (JS5's: absent), `AbstractModuleSource` (stage 3's source phase imports: absent). In JS4's scope 99 files call
  `$262.createRealm`, 31 `$262.evalScript`, 24 use `$262.IsHTMLDDA`; none `detachArrayBuffer`, `agent` or `gc` (measured).
- **Flags**: no flag, two runs (sloppy, then strict: the text unchanged, the strictness the front end's option, §7's `--strict`, so
  positions stay); `onlyStrict` the strict run only; `noStrict` the sloppy run only; `raw` one sloppy run of the text alone, no
  harness; `module` and `async` (JS5's) not run; `CanBlockIsFalse`, `CanBlockIsTrue` (JS5's agents) not run.
- **The judge**: a positive run passes when it completes with nothing uncaught; a `negative:` run passes when it ends as its `phase`
  and `type` say: `parse`, rejected by the front end with that constructor (the 2,079 parse negatives of JS4's scope, all SyntaxError);
  `runtime`, an uncaught throw whose constructor's name is `type` (30: Test262Error 12, ReferenceError 11, SyntaxError 4, EvalError 3);
  `resolution` (modules') none in JS4's scope. Messages are not judged (test262 states none).

#### 11.7.2 QuickJS's tests by their own asserts

`test_language.js` (654 lines, 24 test functions called at its end), `test_closure.js` (221, 7) and `test_loop.js` (402, 18), at the
C crop's pin (`:ccorpus2-v1.6.0`, QuickJS 2025-09-13, `test/js/corpora.edn`'s `:quickjs`): each is a script that defines its own
`assert` (throwing an `Error` with "assertion failed: got |...|, expected |...|") and calls its test functions; it passes when it
completes with nothing uncaught. One row a file; a failure's reason names the test function whose call let the exception out (the
top-level call's position). What they need, measured in the files: `test_loop`'s `test_for_in_proxy` (line 170) a Proxy with
`ownKeys` and `getOwnPropertyDescriptor` traps, which moves Proxy into JS4 (§11.1, 7); `test_language`'s `test_regexp_skip` (380)
evaluates a regular expression literal as a destructuring default, so JS4 makes RegExp objects (`source`, `flags`, `lastIndex`,
`toString`; their matcher JS6's, a run that reaches it pending); its `test_parse_semicolon` (569) declares a generator and an async
function, so lower lowers both (§11.2.3), but making their function objects needs %GeneratorFunction.prototype% and
%AsyncFunction.prototype%, `test_destructuring` (421) calls a generator and `test_parse_arrow_function` (596-597) evaluates async
arrows, so `test_language` passes with JS5 (queue 663's item 19, ruled 2026-12-11; "As built: JS4.6"); `test_closure`'s `test_with`
(151) and its arrows' direct evals of `this`, `new.target` and `super.f()` (127-144) need JS4.4's records.

#### 11.7.3 The records

- `test/js/check-eval.edn`: one row a run, `[ID RESULT REASON]`, as bin/reap's `:results` reader reads them (header `;; (verdict own)`
  and `;; (directories ...)`, the directories the record covers), sorted by ID. ID `test262:PATH` (the sloppy run, or a flagged file's
  only run), `test262-strict:PATH` (a both-mode file's strict run), `quickjs:tests/FILE`; RESULT `:pass`, `:fail` (REASON the
  outcome against the expectation: `uncaught Test262Error: ...`, `expected SyntaxError at parse, completed`, `aborted: JS5: generators`)
  or `:skip` (planned and not run, REASON the milestone and the feature: `JS5: async-functions`). Written by `bin/jsi check --record`
  from a run whose every row is in a class.
  *As built (JS4.2b)*: ID also `own:NAME` (jsi's own run cases, `test/js/jsi/run/NAME.js` with its `.out` written from
  ECMA-262); a run that reached a built-in not built yet is that slice's whatever its verdict, REASON `SLICE: NAME (not built yet)`;
  an abort's REASON `JS4.N: WHAT (aborted)`; another failure `expected OUTCOME, OUTCOME`; a REASON at most 100 characters (the
  whole outcome in the work directory's `out.tsv`); 5.4 MB. The plan is `bin/lib/jsi/check.bash`'s from the list's metadata, the
  judge `arbace.js.check`'s `eval` verb; a shard under a CPU limit, the runs a stopped shard left retried alone.
- `test/js/divergences-eval.edn`: the classes, goi's format (`:id`, `:title`, `:kind`, `:why`, `:decided`, `:match` on the REASON):
  `:js5` and `:js6` (kind `:pending`, matching `^JS5: ` and `^JS6: `, the later milestones' rows, run or planned), `:js4-later`
  (kind `:pending`, matching `^JS4\.[0-9]`: a JS4 slice not yet built, **empty at JS4's exit**), and design classes as they are met,
  each with its reason and where it was decided (an implementation-defined result, ECMA-262's clause named).
- `test/js/check-lower.edn`: the lower level's record (§11.7.5), a census, not a row a unit (queue 663, after JS4.2a: 57,601 rows
  all `:pass` were 5.5 MB): `:units`, `:results`, `:digest` (the sha256 of every unit's `ID<TAB>RESULT` line sorted by ID, which
  any unit added, gone or changed moves), `:dirs` (`[DIR UNITS PASSES]` by the ID's kind and its path's first three parts, where a
  moved digest lands) and `:non-pass` (every row not `:pass`, `[ID RESULT REASON]`); the run's rows stay in its work directory. About
  7 KB.
- `test/js/controls-eval.txt`, `test/js/controls-lower.txt`: the negative controls (§11.7.6), wai's format (`ID SUBJECT MODE
  [OTHER]`, `_control/` lines that must fail, `_check/` lines that must pass). `test/js/controls-cases.txt` (JS4.2b): the case-shape
  check's (`ID OP MODE`, §11.7.5).
- `test/js/dialect.edn` (the table, §11.2.5), `test/js/inventory.edn` (§11.2.5);
  JS4.1's cases `test/js/jsi/values.txt` and `realm.txt`, their record
  `test/js/check-selfcheck.edn` and controls `test/js/controls-selfcheck.txt` (§11.8, "As built: JS4.1").

#### 11.7.4 What JS4's record covers (measured)

At test262's pin, the files of JS4's directories but `_FIXTURE.js` files (`find test/language test/built-ins/DIR test/annexB ...
-name '*.js' ! -name '*_FIXTURE.js'`), their front matter read for flags, features (multi-line lists too), includes and `negative:`
(an awk reader, not committed), each file classed by the first that applies: a feature of `test/js/features.edn`'s `:out-of-scope`
(not recorded, JSS7 (a)); the module goal (the `module` flag, `language/module-code`, `language/import`, `language/export`,
`dynamic-import`, `import.meta`); async (the `async` flag, the features `async-functions` and `async-iteration`, the `async-*`,
`for-await-of` and `await` directories); private names (the `class-*-private*` features); generators (the feature, the `generators`
and `yield` directories); a JS5 built-in's feature (Promise, Map, Set, the weak ones, the buffers and typed arrays, Atomics, BigInt,
the iterator helpers, explicit resource management, ...); a JS6 feature (RegExp's and Date's); else JS4's own.

| directories | files | not recorded (out of scope) | JS5, `:skip` | JS6, `:skip` | JS4's own (runs) |
|---|---:|---:|---:|---:|---:|
| `language/` | 23,979 | 532 | 12,823 (async 5,753, private names 2,881, generators 2,502, modules 1,292, built-ins 395) | 139 | 10,485 (19,333) |
| the core built-ins (below) | 10,310 | 35 | 299 | 119 | 9,857 (19,484) |
| `annexB/language`, `annexB/built-ins/{Array,Function,Object,String,escape,unescape}` | 999 | 0 | 6 | 6 | 987 (1,179) |
| **JS4's directories** | **35,288** | **567** | **13,128** | **264** | **21,329 (39,996)** |

The core built-ins' directories (JS4's own files): Object 3,370, Array 2,909, String 1,134, Function 480, Number 338, Math 312, Proxy
307, Reflect 153, JSON 139, NativeErrors 94, Symbol 79, Error 57, Boolean 51, AggregateError 25, ArrayIteratorPrototype 18,
ThrowTypeError 14, eval 9, StringIteratorPrototype 7, and the global functions and values 361 (parseInt 55, decodeURIComponent 56,
decodeURI 55, parseFloat 54, encodeURI 31, encodeURIComponent 31, global 29, isFinite 15, isNaN 15, undefined 8, Infinity 6, NaN 6).
JS4's own files by flags: 18,667 both modes, 2,093 `noStrict`, 539 `onlyStrict`, 30 `raw`. The other built-ins' directories
(Promise, Map, the typed arrays, RegExp, Date, Temporal, ...) are not in JS4's record: their milestones add them. A `:skip` row is
planned from its metadata, never run, so JS5 turns it into a run in place.

#### 11.7.5 The lower level

`bin/jsi lower-check`: every JS4-scope file (and the harness files and QuickJS's three) lowered by jsi in each mode it runs in,
printed, read by `arbace.js.dialect`, verified, printed again equal to jsi's print; `jsi dialect` equal to `test/js/dialect.edn`; the
inventory complete; `arbace.js.cases`' shape check. Its census in `test/js/check-lower.edn` (§11.7.3). Its controls: a print with one
operand dropped from an op must fail the verifier; a print with an op renamed to one the table lacks must fail; the two prints judged
against a perturbed one must fail; the inventory with an op left out must fail; a case with an extra parameter must fail the shape
check.

*As built (JS4.2a)*: `bin/lib/jsi/lower.bash`'s `jsi_lower_main lower-check [--record] [--jobs N] [--keep] [--work DIR]` (bin/jsi's
verb). Its units: the tests of §11.7.4's directories in test262's list (`bin/repr-js corpus list test262`) but those of an
out-of-scope feature and the parse negatives (the front end rejects them: no unit); JS5's and JS6's files are lowered too (they
lower: what JS4 cannot run is `js.pending` or lowered and not run), so the record covers 30,357 files, not JS4's own 21,329: each in
every goal it runs in (a both-mode file twice, `test262:PATH` sloppy and `test262-strict:PATH` strict, 27,155 of them; a module file
as a module, 505; the one file the lister could not read, CR line ends, both); the 43 harness files sloppy and strict
(`test262:harness/...`, `test262-strict:harness/...`); QuickJS's three (`quickjs:tests/FILE`): 57,601 units, all `:pass`. Shards
(default 4) each lowered by one jsi run, then verified by one stage-0 process each, two at a time. `arbace.js.cases`' shape check is
JS4.2b's, with the cases. The controls are `test/js/controls-lower.txt` (wai's format): `drop-operand` and `rename-op` must fail
the verifier, `perturb` (the first `:loc`'s end one more: it verifies, and printed again it differs from jsi's print) must fail
the judge, `inventory-drop` must fail the inventory; three `_check/` lines (`self`) must hold. Classes would be
`test/js/divergences-lower.edn` (goi's format); none is needed: every row passes.

#### 11.7.6 The negative controls (GTS81 (a)), each judged by the family's own judge

- a parse-negative run judged as positive (must fail); a positive run judged against a `runtime` TypeError negative's metadata (must
  fail); a runtime negative judged with another `type` (must fail);
- a `noStrict` file that uses `with` run strict (must fail: the strictness is applied); a file that includes `propertyHelper.js` run
  without it (must fail: the includes are loaded);
- a copy of `test_closure.js` with its first `assert`'s expected value changed (must fail: QuickJS's asserts are live);
- a run whose realm is shared with the run before it, that run having made a non-configurable global its test then redeclares (must
  fail: each run's realm is fresh);
- `_check/` lines: the same subjects judged against their own metadata (must pass).

### 11.8 The slices (in the task's order; estimates in working days)

Each slice is one agent's run: it lands with its check green against its record (rows of slices not done classed `:js4-later`, so
every row is in a class at every slice's end), its controls failing as they must, this section brought in step, and the seven keys
unchanged. A failure's reason names the slice that brings what it lacks (a node not built yet aborts with `JS4.N: WHAT`), so the
`:js4-later` rows say which slice they wait for.

| slice | adds | targets (measured) | its own check and controls | estimate |
|---|---|---|---|---:|
| **JS4.1** values and the realm | rt's values (§11.5.1: `*String` and its three forms, the atoms, `*Symbol`, `*BigInt`'s type), the protocol (§11.5.2), `*Ordinary` with shapes and elements, Array's and String's exotic methods, the realm with its intrinsics' skeleton (%Object.prototype%, %Function.prototype%, %ThrowTypeError%, the global object, the error constructors' shells), the conversions (ToNumber, ToString, Number::toString, StringToNumber, ToPropertyKey, SameValue, IsLooselyEqual) | none of test262 yet (no machine) | `jsi selfcheck values|realm` over `test/js/jsi/values.txt` (cases a line, `ID OP ARGS => EXPECTED`, the expected values ECMA-262's algorithms give, written from the spec: own verdicts) and the realm's checks (two realms' intrinsics distinct, the prototype chains, [[OwnPropertyKeys]]' order), judged by `arbace.js.check`; controls: a case with its expected value changed, a realm check against one intrinsic shared | 2-3 |
| **JS4.2a** the dialect and the IR compiler | `go/arbace/js/ir` (the structures, the table, the printer), `go/arbace/js/lower` (§11.3 whole: scopes, TDZ, closures, hoisting, Annex B's function in a block, classes but private names, generators and async lowered), `jsi lower`, `jsi dialect`, `arbace.js.dialect`, `test/js/dialect.edn`, `test/js/inventory.edn`, `arbace.js.cases`. *As built (queue 663)*: 111 ops (§11.2.2's as built); lower's seven files (the analysis, then the emitters), `go/arbace/jsi/lower.go` (`lower`, `lower --batch`, `dialect`), `arbace/js/dialect.ae` (`verify`, `inventory`, `controls`), `bin/lib/jsi/lower.bash` (`jsi_lower_main`); the unit cache and `arbace.js.cases` moved to JS4.2b | every file of JS4's scope lowered (21,329, in each mode: 39,996 units, and the harness's and QuickJS's). *As built*: 57,601 units of 30,357 files (JS5's and JS6's too, §11.7.5) with the harness's and QuickJS's, all `:pass` in `test/js/check-lower.edn`; lower's own time 4.7 s for them all (parse and lower, summed), one jsi process 5.5 s wall and 42 MB peak RSS over the whole scope, 326 MB of prints; the check 86 s wall (the stage-0 verifier about 37 s and 1.5 GB a shard of 14,400 units) | §11.7.5's lower level and its controls. *As built*: the 8 controls fail, the 3 checks hold | 4-6 |
| **JS4.2b** the frame machine | the closure compiler, frames, registers, the node table, calls ([[Call]], [[Construct]], `new`, super calls), proper tail calls, the step and depth limits, the aborts; the plain test262 host (`print`, the harness and includes as scripts, positive and parse-negative judging), `bin/jsi run|check`, the record | `language/` but the directories of JS4.3 and JS4.4: 9,356 files (classes 2,108 among them: `statements/class` 1,104, `expressions/class` 899, `super` 92, `new.target` 13), each passing or `:js4-later`. *As built*: 22,106 files planned (9,315 run, in 17,661 runs; 24,481 `:skip` rows of JS5's and JS6's features) and 11 own run cases: 15,550 pass, every other row in a class (`:js4-later` 1,976); 0.49 ms a run | the record's first write; controls: parse-negative as positive, the shared realm. *As built*: `test/js/controls-eval.txt`'s 7 controls fail and 4 checks hold; the case-shape check's 8 controls fail and 1 check holds | 3-5 |
| **JS4.3** exceptions | `js.try`'s catch and finally, `js.throw`, every throw site of the machine and rt as a realm's error object, the call depth's RangeError, completion values (`js.completion`), the runtime-negative judge | `language/statements/{try,throw}` (201) and every file whose `assert.throws` or `try` waited (4,941 use them); the completion values' 94 `cptn-*` files | controls: a positive run against a runtime negative's metadata, a runtime negative with another `type` | 2-3 |
| **JS4.4** strict and sloppy | records (`js.scope-record`, `js.with`, `@@unscopables`), direct and indirect eval, EvalDeclarationInstantiation, `Function`'s CreateDynamicFunction (189 files spell a call of `Function(`, a grep), OrdinaryCallBindThis' coercion, the mapped arguments object, Annex B's runtime semantics (function in a block, B.3.2.1-B.3.2.3), strict mode's runtime errors (assignment to an unresolvable or read-only binding, `delete` of a non-configurable property, `caller` and `callee`'s poison) | `language/{eval-code 293, function-code 217, global-code 38, arguments-object 128, directive-prologue 62, identifier-resolution 14}`, `statements/with` 176, `annexB/language` 841, `built-ins/eval` 9: 1,778; QuickJS's `test_closure` | control: a `noStrict` file with `with` run strict | 3-4 |
| **JS4.5a** core built-ins: objects and functions | Object, Function (but its constructor, JS4.4's), Reflect, Symbol, Boolean, Error, NativeErrors, AggregateError, %ThrowTypeError%; Annex B's `__proto__` and the legacy accessors | 4,323 (+7 of `annexB/built-ins`) | the record; control: propertyHelper's run without its include | 3-5 |
| **JS4.5b** Array | Array and its iterator, the array exotic's corners (`length` and species) | 2,927 (+1) | the record | 2-3 |
| **JS4.5c** strings, numbers, Math, JSON, the globals | String (but its RegExp methods, JS6's) and its iterator, Number (with `toFixed`, `toPrecision`, `toExponential` exact, QuickJS's `dtoa.c` as their reference), Math, JSON, `parseInt`, `parseFloat`, the URI functions, `isNaN`, `isFinite`; Annex B's string methods, `escape`, `unescape`; RegExp objects without the matcher | 2,291 (+138); QuickJS's `test_language` | the record; control: `test_closure.js` with an assert inverted | 2-4 |
| **JS4.5d** Proxy | Proxy's exotic object (every trap and invariant), `Proxy.revocable` | 307; QuickJS's `test_loop` | the record | 1-2 |
| **JS4.6** test262's host | `$262` (`createRealm`, `evalScript`, `global`, `gc`, `IsHTMLDDA`), `raw`, the whole judge, the record covering §11.7.4's directories, the classes with `:js4-later` empty, every control of §11.7.6, the essential subset (`test/js/essential-eval.txt`, for JS12's gate fragment), the Makefile's `jsi-*` targets, JS5's and JS6's re-estimate | the 99, 31 and 24 files of `$262`'s three, the 30 `raw` files; **JS4's exit**: QuickJS's three pass, every row of the record passes or is in a class, `:js4-later` empty | all of §11.7.6 and §11.7.5 | 2-3 |

**As built: JS4.1** (queue 663, 2026-12-10). `go/arbace/js/rt` (package `arbace/js/rt`, twelve files: `value`, `string`, `key`,
`object`, `shape`, `ordinary`, `exotic`, `ops`, `intrinsics`, `realm`, `conv`, `numconv`) holds §11.5.1-§11.5.4 as designed: `*String`
in its Latin-1, UTF-16 and rope forms (a rope from 64 units) with the process's atoms; `Key` a comparable struct (an atom, an array index,
a symbol); the protocol with `Desc` and the agent's register (`Throw`, `ThrowValue`, `Abrupt`, `Catch`; `Abort` declared); `*Ordinary`
with its storage behind `own`, `put` and `remove` (the agent's shape tree, a dictionary past 64 properties or after a delete or an
attribute change, dense elements while every one is a data property {writable, enumerable, configurable} within 1,024 of the end, else a
sparse map sorted when the keys are asked), `self` the outermost object for the exotic objects' overrides; Array, String and the
immutable prototype exotic objects; the realm's skeleton of 25 intrinsics (%Object.prototype%, %Function.prototype%, %ThrowTypeError%,
Error, the six NativeErrors and AggregateError with their prototypes, the five primitive wrappers' prototypes, %Array.prototype%) and its
global object (globalThis, Infinity, NaN, undefined, the error constructors); the enumeration names all 89 intrinsics (§6.1.7.4's 72 and
17 by path), the others nil until their slices. Number::toString is ported from wai's `jsNumStr`; StringToNumber and StringToBigInt are
written anew after the grammar (wai's trims Go's white space and reads no `0o`, `0b` or long hexadecimal). Not in JS4.1: the host's
hooks, the global environment and [[TemplateMap]] (JS4.2b, JS4.6), [[IsHTMLDDA]] (JS4.6), AggregateError's `errors` (JS4.5a). The check:
`jsi selfcheck` (`go/arbace/jsi/selfcheck.ae`, a statement language over rt, each case on a fresh agent and realm), `bin/jsi selfcheck`
(`bin/lib/jsi/selfcheck.bash`), judged by `arbace.js.check` on stage 0: 542 cases (`values.txt` 458, `realm.txt` 84), each EXPECTED
written from ECMA-262, all passing, in `test/js/check-selfcheck.edn`; ten controls in `test/js/controls-selfcheck.txt`, all held (three
cases judged against a changed expected value, three realm cases run with an intrinsic shared between their realms, `jsi selfcheck
--share`, each failing; four `_check/` lines passing). The seven keys unchanged.

**As built: JS4.5d's core, ahead** (queue 663, 2026-12-10). `go/arbace/js/rt/proxy.ae` holds the Proxy exotic object (§10.5) over
§11.5.2's protocol: `*Proxy`, `*CallableProxy` and `*ConstructorProxy`, ProxyCreate choosing the type from the target, so a proxy is Go's
`Callable` and `Constructor` as its target is; every internal method ValidateNonRevokedProxy, then GetMethod on the handler at each call,
the trap with §10.5's arguments and the invariant checks in §10.5's order; no ordinary storage (OrdinarySetPrototypeOf's loop stops at a
proxy, §10.1.2.1); `CreateListFromArrayLike` (§7.3.20); IsArray's and GetFunctionRealm's proxy steps (`ProxyIsArray`,
`ProxyFunctionRealm`, which rt's `IsArray` and `GetFunctionRealm` call); `ProxyCreateUnchecked`, a proxy that skips its invariant checks,
for the negative controls alone. `go/arbace/js/rt/reflect.ae` holds Reflect's thirteen functions (§28.1) as Go `BuiltinFunc`s, the
Proxy constructor and `Proxy.revocable` with its revoker (§28.2), and `InstallProxyReflect(ag, realm)`, which NewRealm calls: %Proxy%
(length 2, no `prototype`, `revocable`) and %Reflect% (the thirteen in §28.1's order, `@@toStringTag` "Reflect") in the realm's
intrinsics and on its global object, the skeleton 27 intrinsics. Found by it and fixed: CompletePropertyDescriptor's accessor branch
(§6.2.6.6) filled [[Get]] and [[Set]] without marking them present. The check: `test/js/jsi/proxy.txt`, 420 cases, each EXPECTED written
from ECMA-262 (each trap's arguments, every invariant violation, the order each method asks its target logged through a forwarding proxy,
revocation, a proxy of a proxy, [[Call]] and [[Construct]], QuickJS's `test_for_in_proxy`'s protocol part, Reflect on ordinary objects,
arrays and proxies; the notation's ops in `go/arbace/jsi/selfcheckproxy.ae`), 962 cases passing in `test/js/check-selfcheck.edn`;
fourteen more controls, all held (three changed expectations and four proxies with their invariant checks skipped, each judged against
its checked twin's TypeError, failing; seven `_check/` lines passing). Left to JS4.5d's slice: test262's `built-ins/Proxy` (307 files)
and `built-ins/Reflect` (153) on the machine, in the eval record. The seven keys unchanged.

**As built: JS4.5c's Number, Math and globals, ahead** (queue 663, 2026-12-10). `go/arbace/js/rt/lib_number.ae` holds Number
(§21.1): the constructor (ToNumeric, a BigInt's 𝔽(ℝ) to even; with `new` OrdinaryCreateFromConstructor and [[NumberData]]),
its value properties and statics, and `%Number.prototype%`'s methods. toExponential, toFixed and toPrecision follow §21.1.3's steps
on the Number's exact binary value (`math/big`, n = ⌊x·10^k + ½⌋, so a tie picks the larger n: `(2.5).toFixed(0)` is "3",
`(1.005).toFixed(2)` "1.00"). Number::toString with a radix other than 10 gives the fewest digits whose value rounds to the Number,
never an exponent (§6.1.6.1.20). `lib_math.ae` holds Math (§21.3) with ES2026's 37 functions, f16round and sumPrecise among them:
each clause's special values written out where Go's `math` differs (Number::exponentiate's table), the rest Go's; hypot, max and min
convert every argument first; sumPrecise sums exactly and rounds once over the iterator protocol; random is splitmix64 per agent (a
weak map, one seed, runs repeat). `lib_global.ae` holds isFinite, isNaN, parseFloat, parseInt (exact, rounded once; step 14's
permissions not taken), the four URI functions (Encode and Decode with UTF-8's rules) and Annex B's escape and unescape. Its
`InstallNumberMath(ag, realm)`, which NewRealm calls, puts `%isFinite%`, `%isNaN%`, `%parseFloat%`, `%parseInt%`, the four URI
functions, `%Number%` and `%Math%` in the realm's intrinsics and on its global object, with escape and unescape: the skeleton's 37
intrinsics. The check: `test/js/jsi/numbers.txt`, 714 cases, each EXPECTED written from ECMA-262 (exact decimal expansions worked
out by arithmetic, no engine), its ops in `go/arbace/jsi/selfchecknum.ae`; 1,676 cases passing in `test/js/check-selfcheck.edn`;
twelve more controls, all held (six cases judged against a wrong rule's value, failing; six `_check/` lines passing). Left to
JS4.5c's slice: test262's Number, Math and global-function directories on the machine, String, JSON and RegExp objects.
The seven keys unchanged.

**As built: JSON (JS4.5c), Boolean and Symbol (JS4.5a), ahead** (queue 663, 2026-12-10). `go/arbace/js/rt/lib_json.ae` holds JSON
(§25.5): `parse` by ECMA-404's grammar (JSON's white space alone; numbers through rt's StringToNumber; `"__proto__"` an own
property by CreateDataProperty; a duplicate key's last value at its first position), the reviver's InternalizeJSONProperty walk
(IsArray through a Proxy, undefined deletes, CreateDataProperty's result ignored) and json-parse-with-source (in scope at test262's
pin: the reviver's context object with `source` for a primitive still SameValue to the parsed one, `JSON.rawJSON`, `JSON.isRawJSON`,
a raw JSON object a frozen null-prototype object of the Go type `jsonRawObject`, its [[IsRawJSON]], printed as its text);
`stringify` with toJSON (on objects and BigInts), the replacer function and the deduplicated property list, `space`'s forms, boxed
primitives, QuoteJSONString's well-formed output (lone surrogates as lower-case `\u` escapes), the cycle's and BigInt's TypeErrors;
`@@toStringTag`. Parse and stringify recurse in Go with no nesting limit (a 20,000-deep array parses). `lib_boolean.ae`: the
constructor and %Boolean.prototype%'s `constructor`, `toString`, `valueOf`. `lib_symbol.ae`: the constructor (`new` a TypeError),
`Symbol.for` and `Symbol.keyFor` over rt's per-agent GlobalSymbolRegistry (shared by the agent's realms), the thirteen well-known
symbols, %Symbol.prototype%'s `description`, `toString`, `valueOf`, `@@toPrimitive`, `@@toStringTag`. `InstallJSON` and
`InstallBooleanSymbol`, which NewRealm calls: the skeleton's 40 intrinsics. The check: `test/js/jsi/json.txt` (549 cases) and
`symbols.txt` (290), each EXPECTED written from ECMA-262 and ECMA-404, no engine, their ops in `go/arbace/jsi/selfcheckjson.ae`;
2,515 cases passing in `test/js/check-selfcheck.edn`; eleven more controls, all held (nine cases judged against a wrong rule's
value, failing; two intrinsics claimed shared across realms, failing) and eleven `_check/` lines passing. Left: test262's JSON,
Boolean and Symbol directories on the machine; the cases of a String object's and `JSON`'s `toString` once
%Object.prototype.toString% and %String.prototype%'s methods exist. The seven keys unchanged.

**As built: JS4.5b's Array, ahead** (queue 663, 2026-12-10). `go/arbace/js/rt/lib_array.ae` holds Array (§23.1): the constructor's
three forms, `from` (the iterable and array-like paths, mapfn, the constructor `this`, IteratorClose on an abrupt step), `isArray`
(through a Proxy), `of`, `get [@@species]`; every method of %Array.prototype% (§23.1.3) in the clause's order, generic over
array-likes, with the spec's order of property accesses (observed through a Proxy's trap log), the 2^53 - 1 TypeErrors and 2^32 - 1
RangeErrors, ArraySpeciesCreate with its cross-realm rule, IsConcatSpreadable, FlattenIntoArray, SortIndexedProperties and
CompareArrayElements (a stable top-down merge sort that writes nothing until it finishes, so a comparator that throws leaves the
object unchanged), `@@iterator` (the `values` function) and `@@unscopables` (a null-prototype object of the 16 names); `toString`
falls back to its own ObjectToString (§20.1.3.6's steps) until JS4.5a's %Object.prototype.toString%; `toLocaleString` joins with
"," and no ECMA-402. `lib_array_iterator.ae` holds %ArrayIteratorPrototype% (§23.1.5: CreateArrayIterator, `next` over keys, values
and entries, a reentrant `next` a TypeError, `@@toStringTag`) and a minimal %Iterator.prototype% (its `@@iterator` alone; §27.1.2's
helpers are not this slice). `InstallArray`, which NewRealm calls, makes %Array% and fills the skeleton's %Array.prototype%: with
JSON's, Boolean's and Symbol's, the skeleton's 43 intrinsics. `Array.fromAsync` is left to JS5 (a promise), the iterator's
TypedArray branch to the slice that brings TypedArrays. The check: `test/js/jsi/arrays.txt`, 746 cases, each EXPECTED written from
ECMA-262 (no engine), its ops in `go/arbace/jsi/selfcheckarray.ae` (`ap`, `A`, `elems`, callback makers); 3,261 cases passing in
`test/js/check-selfcheck.edn` with JSON's, Boolean's and Symbol's; nine more controls, all held (sort's stability, species ignored,
the realm check skipped, pop's trap order, indexOf's holes, the comparator checked late, lastIndexOf's undefined, an exhausted
iterator resuming), each with a passing `_check/` line. Left: test262's `built-ins/Array` and `built-ins/ArrayIteratorPrototype` on
the machine. The seven keys unchanged.

**As built: JS4.5c's String and its Unicode data, ahead** (queue 663, 2026-12-11). `go/arbace/js/rt/lib_string.ae` holds String
(§22.1): the constructor, `fromCharCode`, `fromCodePoint`, `raw`, and every method of %String.prototype% (§22.1.3) but `match`,
`matchAll` and `search` (they call RegExpCreate: JS6's), with StringIndexOf, IsRegExp (its [[RegExpMatcher]] step false until RegExp
objects), GetSubstitution (its patterns `$$`, `$&`, ``$` ``, `$'`, `$n`, `$nn`, `$<`) and TrimString; `replace`, `replaceAll` and
`split` look up `@@replace` and `@@split` on an Object argument alone (ES2026's text). `lib_string_unicode.ae`: StringToCodePoints,
CodePointAt, UAX #15's four normalization forms (decomposition, canonical ordering, composition, Hangul by arithmetic) and the
Default Case Conversion with Final_Sigma, over tables parsed once at first use; `localeCompare` compares the NFC forms by code units
(no ECMA-402) and the locale case methods are the plain ones. `lib_string_annexb.ae`: Annex B.2.2's `substr`, CreateHTML's thirteen
methods, `trimLeft` and `trimRight` the very `trimStart` and `trimEnd`. `lib_string_iterator.ae`: %StringIteratorPrototype% by code
points over %Iterator.prototype% (made by Array's installer, reused). Strings are at most 2^30 code units (a RangeError beyond).
`InstallString`, which NewRealm calls after InstallArray: the skeleton's 45 intrinsics. String's Unicode data,
`go/arbace/js/rt/lib_unicode_data.ae` (287,142 bytes, generated), is made by `arbace.js.ucd` (`arbace/js/ucd.ae`; `bin/jsi ucd
gen|check`, `bin/lib/jsi/ucd.bash`) from the Unicode Character Database 17.0.0 as jdk26u carries it at the platform's pin, commit
`baf63fbe42b8758448fee570a9d9bb914272d259`, `src/java.base/share/data/unicodedata/`: `UnicodeData.txt` (its version ReadMe.txt's
"for Version 17.0.0", which the generator requires), `SpecialCasing.txt` (17.0.0) and `DerivedCoreProperties.txt` (17.0.0), each
named in the file's header with its SHA-256; jdk26u carries no `DerivedNormalizationProps.txt`, so Full_Composition_Exclusion is UCD
16.0.0's (`DerivedNormalizationProps.txt` by `test/scheme/ucd.edn`'s pin, the main checkout's `.tmp/scheme/ucd-16.0.0`,
`bin/repr-scheme ucd fetch`) with the singletons and non-starter decompositions derived again from 17.0.0's data, the generator
asserting that every exclusion 16.0.0's data derives is in 16.0.0's list and that 17.0.0 derives none new and adds no primary
composite (1,120 exclusions, none added); main's option (a), 2026-12-10. The tables: 2,081 canonical and 3,849 compatibility
decompositions, 961 primary composites, 55 combining-class lines, 1,580 and 1,488 full case mappings, the Cased, Case_Ignorable and
Zs ranges; CaseFolding.txt waits for JS6's `/iu`. `bin/jsi ucd check` regenerates the table and compares it byte for byte (its
negative control, UnicodeData's U+00C0 line changed, must change the output), then runs `jsi ucd-check`
(`go/arbace/jsi/ucdcheck.ae`) over jdk26u's `NormalizationTest-17.0.0.txt`: its 20,034 lines in the four forms against the header's
invariants, and every code point not in Part 1 normalizing to itself, 4,788,784 checks, none failing; again with U+00C0's table
entry changed, which must fail (12 failures, all on its line). LICENSE.md lists the generated file under the Unicode License V3's
sections for jdk26u's UCD and repr/scheme's UCD 16.0.0. The check: `test/js/jsi/strings.txt`, 717 cases written from ECMA-262 and
the UCD files (no engine), its ops in `go/arbace/jsi/selfcheckstring.ae` (`S`, `str`, `getEach`, `iterate`, `fnArgs`; `getEach` was
`elems` on its branch, renamed at the merge, where Array's `elems` of the same name overwrote it and 22 of Array's cases failed);
3,978 cases passing in `test/js/check-selfcheck.edn`; twelve more controls, all held (Final_Sigma, the normalization's exclusions,
ordering and Hangul, GetSubstitution, iteration by code units, a primitive's `@@replace`, U+180E as a space). Left: `match`,
`matchAll`, `search` and RegExp's symbol methods (JS6), ECMA-402, `bin/jsi ucd check` in a gate fragment (JS4.6, with jsi's steps).
The seven keys unchanged.

**As built: JS4.2b** (queue 663, 2026-12-11). The frame machine is rt's (`go/arbace/js/rt`): `machine.ae` (the compiler of a
`js.func` to closures over heap frames, compiled once a function and cached on the unit's code; the frame's registers, slots,
cells and record chain; `Ctl` (normal, break, continue, return, throw, tail call, a value region's result); the node builders, one
a case's arity and results; the step limit, 10,000,000 a run (loop back-edges and calls counted; 50,000,000 cost 18.7 s on a global
`var` loop) and the call depth, 4,000 (a RangeError "Maximum call stack size exceeded", catchable),
both implementation-defined, chosen here), `nodes.ae` (the node table: one line an op, all 111, `nodes[ir.C] =
BUILDER(make_static_NAME, op_NAME)`), the cases in `ops_bind`, `ops_scope`, `ops_prop`, `ops_oper`, `ops_control`, `ops_iter`,
`ops_func` and `ops_later` (one `op_NAME` an op, its statics `make_static_NAME`), `function.ae` (ECMAScript function objects:
OrdinaryFunctionCreate, MakeConstructor, MakeMethod, SetFunctionName, SetFunctionLength; [[Call]] as the trampoline of strict
tail calls; [[Construct]] with a derived constructor's return decided at its exit, §10.2.2 steps 10-12, so a `finally` may still
call `super()`), `env.ae` (the global environment, §9.1.1.4: the object record and the declarative one, GlobalDeclarationInstantiation),
`script.ae` (ScriptEvaluation, the unit cache by the source's SHA-256 with goal and strictness, `Protect`: an `*Abort` or any Go
panic recovered at the run's top as its outcome, `internal: ...` with the frames for a fault) and `missing.ae` (a standard
built-in not built yet, reached: a ReferenceError for a standard global's name, a Get that finds nothing where ECMA-262 defines the
property on an intrinsic of the prototype chain, OrdinaryToPrimitive passing over such a method, noted `SLICE: NAME` with the slice
that builds it, the run's first note kept; a property a fresh realm has is built, never noted, whatever a test deleted). What the
machine does not build aborts when reached, never when declared: `JS4.4: the mapped arguments object`, `JS4.4: direct eval`,
`JS4.4: the with statement`, `JS4.4: CreateDynamicFunction (the Function constructor)`,
`JS4.5c: RegExp objects` (a literal, until "As built: JS4.5c's RegExp without the matcher" below), and
JS5's generators, async, modules, `import()`, `import.meta` and private names (`ops_later`). `js.try` and `js.throw` are built
(JS4.3's runtime-negative judge and its directories stay JS4.3's). The built-ins the harness needs, the smallest set, each the
spec's algorithm: `lib_object.ae` (%Object%: the constructor, `defineProperty`, `getOwnPropertyDescriptor`,
`getOwnPropertyNames`, `getPrototypeOf`; %Object.prototype%'s `hasOwnProperty`, `propertyIsEnumerable`, `toString` (lib_array's
ObjectToString) and `valueOf`; `InstallCore`, which NewRealm calls after InstallNumberMath) and `lib_function.ae` (%Function.prototype%'s
`apply`, `bind`, `call` with bound function exotic objects, §10.4.1; AddRestrictedFunctionProperties' `caller` and `arguments`;
%Function%, whose call and construct abort as JS4.4's), `toString`, `valueOf` and %Function% installed only when no slice made them;
the skeleton's 47 intrinsics with the other slices'. The case-shape check `arbace.js.cases` (`arbace/js/cases.ae`, §11.6): rt's forms
read as data, every case held to the table (its parameters `*Agent`, `*Frame`, `*static_NAME` exactly when rt has its maker, a
`Value` an operand, `[]Value` when variadic, a `Region` a region or one `[]Region` when they repeat; its results by the op's results
and regions; one node an op naming its case and maker; no function literal, no `recover`, no package variable written or read but
the immutable sentinels; a case calling `ag.Throw` an op with `:throws`), joined to `jsi lower-check` with its controls
(`test/js/controls-cases.txt`: a parameter more, a result more, a node dropped, a package variable written, a closure; eight that
fail, one `_check/` that holds). The host and the check: `jsi run [--strict] [--module] FILE...` (`print`; the outcome line;
`missing SLICE: NAME` after it when a run reached one) and `jsi run-batch` (`go/arbace/jsi/run.ae`: a fresh agent and realm a run,
the test parsed first, then `assert.js`, `sta.js` and the includes, each lowered once a process and cached, the test's unit not
kept); `bin/jsi check` (`bin/lib/jsi/check.bash`, §11.7.3's record). Lower's fixes found by running: a compound assignment's base
checked by RequireObjectCoercible before ToPropertyKey (§13.15.2's order), a parenthesized optional chain's `this` kept as
a callee's, `var arguments` keeping the arguments object (§10.2.11), a derived constructor's `return` no tail position (its
value and the this binding are [[Construct]]'s after it; the depth is not observable). The `for-of` body (JS4.2a's decision,
§11.3.3) stays out of tail position: ECMA-262's HasCallInTailPosition names it one, but ForIn/OfBodyEvaluation closes the iterator
after the body's return completion (§14.7.5.7), which a call that has already dropped the caller's frame cannot do; no
tcoHelper test uses `for-of` (of the 34, 31 in JS4.2b's directories: 27 pass, 4 wait for JS4.4's eval, `with` and mapped
arguments; the other 3 are `statements/try`'s), and a `for-of` body's `return f()` closes the iterator (return() called once).
Measured on the record's run (arm64, two shards): 17,661 runs in 8.7 s of jsi's time summed, 0.49 ms a run on average
(median 0.35 ms, 99th percentile 2.0 ms, the slowest 115 ms: `tco-call-args.js`, 100,000 tail calls), against the design's bound
of 60 ms; 4.4 s of wall a shard, 65 MB peak RSS a shard; the whole check (plan, runs, own cases, controls, the judge on stage 0)
9 s of wall. The record: 42,153 rows, 15,550 pass, 2,122 fail and 24,481 skip, every one in a class (`:js4-later` 1,976: JS4.4
1,418, JS4.5a 405, JS4.5c 143, JS4.6 10; `:js5` 24,331; `:js6` 296); the 11 controls held. Left: the `:js4-later` rows to their
slices; QuickJS's three files (JS4.6's host).

**As built: JS4.5c's RegExp without the matcher** (queue 663, 2026-12-11). `go/arbace/js/rt/lib_regexp.ae` holds RegExp objects
(§22.2.3-§22.2.5): RegExpObject, an ordinary object with [[OriginalSource]], [[OriginalFlags]] and the parsed flags; RegExpAlloc
(`lastIndex` {writable: true, enumerable: false, configurable: false}); RegExpInitialize (a SyntaxError for a flag outside
"dgimsuvy", a repeated flag, or `u` with `v`; the pattern judged by `js.ValidatePattern`, its reason in the message; a lone
surrogate validated as U+FFFD, since the validator takes a Go string: observable only in a class range between literal lone
surrogates); RegExpCreate; RegExpCreateLiteral, a literal's evaluation (`op_regexp`'s), not validated again since the parser checked
the literal; the constructor (§22.2.4.1: IsRegExp, the pattern itself returned when called with a regexp whose `constructor` is the
active function, a RegExp's [[OriginalSource]], an IsRegExp object's `source` and `flags` by Get); `get RegExp[@@species]`;
`RegExp.escape` (§22.2.5.1, in scope: features.txt's standard section, 20 files of test262); EscapeRegExpPattern (`/` escaped
outside a class and left bare inside one, the line terminators as `\n`, `\r`, `\u2028` and `\u2029`, `(?:)` for the empty
pattern). `lib_regexp_proto.ae` holds %RegExp.prototype% (§22.2.6): the `flags` getter (the eight flags read by Get in the order
dgimsuvy), the flag getters (RegExpHasFlag, undefined for %RegExp.prototype% itself), `source`, the generic `toString`, `exec`,
`test`, and `@@match`, `@@matchAll`, `@@replace` (GetSubstitution and the functional replacer), `@@search` and `@@split`
(SpeciesConstructor, "y" added), each its generic algorithm in full over RegExpExec, so a user-defined `exec` drives it;
RegExpBuiltinExec up to the matcher (lastIndex's ToLength, the flags read after it, the reset of a regexp neither global nor sticky,
lastIndex past the end giving null and 0 for `g` and `y`), then its one call of the matcher, `regexpMatcherJS6`, which aborts as
`JS6: RegExp's matcher`; AdvanceStringIndex, SpeciesConstructor (§7.3.22, rt's first), %RegExpStringIteratorPrototype%'s `next`
(§22.2.9) and Annex B.2.4.1's `compile`. `lib_string_regexp.ae` holds `String.prototype.match`, `matchAll` and `search` (§22.1.3),
the symbol method taken from an Object argument only (ES2026's text), else the new regexp's. `lib_regexp_install.ae` holds
InstallRegExp, which NewRealm calls after InstallString: %RegExp%, %RegExp.prototype% (JS4.1's skeleton has no slot for it: read
from %RegExp%'s own `prototype`), %RegExpStringIteratorPrototype% (%Iterator.prototype% made only when absent) and the global
`RegExp`. IsRegExp's [[RegExpMatcher]] step (`lib_string.ae`) checks for a RegExpObject. The legacy statics (`RegExp.$1`,
`RegExp.input`, ...) are out of scope (`legacy-regexp`, stage 3). The check: `test/js/jsi/regexps.txt`, 690 own-verdict cases (the
symbol methods driven by a user-defined `exec`; the ops `rx*`) and 14 controls; one case, `builtin-exec-reaches-matcher`, reaches
the matcher and expects its abort. Selfcheck 4,668 cases, 128 controls held; the census 49 intrinsics. At the merge with JS4.2b, 143
rows of the eval record moved: 112 to pass, 30 to `:js6` (the matcher), 1 to JS4.4's mapped arguments object; the record 15,662 pass
of 42,153, `:js4-later` 1,834, `:js6` 326. Left: the matcher (JS6); Object.prototype.toString's "RegExp" builtinTag (JS4.5a's, which
makes %Object.prototype.toString% its own).

**As built: JS4.5a** (queue 663, 2026-12-11). JS4.5a completes Object, Function (but its constructor) and Error. %Object% gets
OrdinaryCreateFromConstructor for a NewTarget other than itself, and every static of §20.1.2: Object.groupBy (`array-grouping`) is
in the pin's standard features. %Object.prototype%'s methods are the realm's own, Object.prototype.toString the full §20.1.3.6 (the
"RegExp" tag for [[RegExpMatcher]]), with Annex B's __proto__ accessor and __define/lookup{G,S}etter__ (B.2.2); an object literal's
`__proto__: v` (B.3.1) was already lower's. Function.prototype.toString returns [[SourceText]]: a function's source range, a
method's MethodDefinition range (lower's fn.source: an object literal's method from its name, a class element's without `static`),
and a class's text kept on its constructor (Function.ClassSource, from the class op's "source"). A built-in returns the
NativeFunction form with its [[InitialName]] (Builtin.initialName, set by CreateBuiltinFunction), and any other callable returns it
without a name. Function.prototype[@@hasInstance] is OrdinaryHasInstance. AddRestrictedFunctionProperties uses the realm's one
%ThrowTypeError%, and no function gets an own "caller" or "arguments": the §17.1 extension is not made (test262's feature `caller`,
the class :caller-extension). %Error% and the six NativeErrors install message and then InstallErrorCause (`error-cause`).
Error.prototype.toString is §20.5.3.4, and Error.isError (`Error.isError`) tests [[ErrorData]]. AggregateError adds "errors" from
IteratorToList after the message and the cause. The eval level covers built-ins/Object, Function, Error, NativeErrors,
AggregateError, ThrowTypeError, Boolean, Symbol and Reflect and annexB's Object and Function beside test/language
(bin/lib/jsi/check.bash's jsi_check_builtins). jsi selfcheck's objects.txt holds the own verdicts that test262 reaches only through
$262 or not at all (two realms, NewTarget from another realm, the protocol's order logged through a forwarding Proxy, the tags,
[[SourceText]]). The pending class :super-base-late is the super reference's base read late by js.super-set, the machine's and
lower's to fix. Fixed on the way: GetPrototypeFromConstructor's crash on a revoked proxy (now its TypeError), and `super[k]`'s get
reading the base before ToPropertyKey (`ops_prop`); `check.bash` reads the includes of a test whose lines end in CR. The record
grows with the built-ins' directories: 50,843 rows, 22,788 pass, 3,448 fail and 24,607 skip, every one in a class (`:js4-later`
JS4.4 2,847 and JS4.6 94, JS4.5a and JS4.5c none; `:js5` 24,509; `:js6` 583; `:caller-extension` 16, by design; `:super-base-late`
6, pending), 13 eval controls held, among them propertyHelper's run without its include (`_control/without-property-helper`, the
strict run of `Object/keys/name.js`). The 11 directories pass 6,743 runs (3,588 before), Object 5,563 of them; annexB's two pass
none yet ($262, JS4.4). Selfcheck: 5,163 cases (objects.txt 495), 148 controls held. The other built-ins made ahead (Array, String,
JSON, Number, Math, the global functions, Proxy, RegExp) are not in the eval level's plan yet.

**As built: JS4.4** (queue 663, 2026-12-11). Sloppy mode's runtime and its strict counterparts; JS4.2b's JS4.4 aborts (the mapped
arguments object, direct eval, the with statement, CreateDynamicFunction) are gone. A function's [[Environment]] keeps the creating
frame's chain of records. with's object environment records (with @@unscopables) and a sloppy eval's declarative records are reached
from closures and global code: a name a dynamic scope may shadow is resolved by name through js.name-ref, js.ref-get and js.ref-set,
and an assignment target is resolved once, before the right-hand side. The global environment is an object record over the global
object beside a declarative record for its lexical declarations, with GlobalDeclarationInstantiation's checks. Direct and indirect
eval follow PerformEval (rt/eval.go): a direct eval takes its caller's this, new.target, super, home object and field context
(js.eval; :tail for a strict tail call when the callee is not %eval%), and EvalDeclarationInstantiation (js.eval-declare) carries
its conflict checks, B.3.2.3's function candidates and B.3.4's catch parameters. %eval% is the realm's intrinsic. Eval units are
cached by SHA-256, at most 1,024 (test262's eval texts are almost all distinct, so the cache bounds memory more than it saves time),
and a text with a template is never cached. CreateDynamicFunction fills the existing %Function% (rt/lib_function_ctor.go): the
assembled source text is parsed once and its shape checked at the inserted parentheses and braces, its prototype comes from
GetPrototypeFromConstructor, its [[SourceText]] is the assembled text, and the generator and async kinds are JS5's. The mapped
arguments object (§10.4.4, rt/arguments.go) ties indices to parameters through its [[ParameterMap]]. The unmapped one's callee is
%ThrowTypeError%, and both have @@iterator %Array.prototype.values%. OrdinaryCallBindThis coerces in the callee's realm. Annex B's
block functions are resolved again once declared. A super reference's base is read when the reference is made (js.super-base). A
derived constructor reads its this with the records its return saw. The eval level plans test/language's eval-code, function-code,
global-code, arguments-object, directive-prologue, identifier-resolution and statements/with, and test/annexB/language and
test/built-ins/eval. The record holds 53,294 rows and 27,516 passes; :js4-later fell from 2,847 JS4.4 rows to none, and its 187
remaining rows are JS4.6's $262. The selfcheck's sloppy.txt holds 334 own-verdict cases, with 11 negative controls.
The eval level's controls hold 15, among them with-run-strict: a noStrict file with `with` run strict must fail. The rows by class:
:js4-later 187, all JS4.6's $262; :js5 24,960; :js6 608 (typeof/native-call.js among them, which needs Date); :caller-extension 23,
no longer by design as JS4.5a recorded it but :proposed since ab138029f, its ruling the user's (n/a, by design, or the extension
built; queue 663's report, item 10). The selfcheck: 5,497 cases, 170 controls held.

**As built: JS4.3** (queue 663, 2026-12-11). `js.try`'s finally region starts from an undefined completion value when the try
statement keeps one (`:keep-completion`). So a finally that completes abruptly gives UpdateEmpty(F, undefined): what the finally
block gave before its break or continue (§14.15.3). A normal finally restores C's value. Every throw site makes its error through
`Agent.Throw` in the running realm: a built-in's, its [[Realm]] (§10.3.1); the machine's, the running function's; a class
constructor called as a function, its own realm (§10.2.1 step 2); a derived constructor's TypeError for a returned value neither an
object nor undefined, and its this binding's ReferenceError, the caller's realm, because the callee's context is removed first
(§10.2.2 steps 10-13). The call depth also counts a built-in's [[Call]] and [[Construct]] and each of a Proxy's internal methods
(rt/depth.go). A recursion through built-ins alone (an array that holds itself, joined) or through a proxy's target or handler then
ends in the RangeError, made in the caller's realm, not in Go's fatal stack overflow. The eval level takes in
test/language/statements/try and statements/throw (`jsi_check_excluded` is empty): 416 rows, 388 passing, 28 `:js5`. Every `cptn-*`
and `completion-values*` file passes or is a JS5 skip. The runtime-negative controls (`_control/positive-as-runtime-negative`,
`_control/runtime-negative-other-type`) are JS4.2b's and hold. jsi selfcheck's exceptions.txt holds 111 own-verdict cases:
completion values through scripts and eval, a finally overriding a return, break, continue or throw, nested finally, catch scopes,
thrown primitives, a catch parameter's destructuring that throws, the machine's and the built-ins' errors in a second realm by their
prototypes, `instanceof` and `Error.isError`, and the call depth. They use the ops `exDepth` and `exDepthNow` (selfcheckexc.ae) and
come with 6 negative controls. The record: 53,710 rows, 27,904 passing.

**As built: the ahead built-ins in the eval level** (queue 663, 2026-12-11). `jsi_check_builtins` takes in the directories of the
built-ins made ahead of their slices: built-ins/Array, ArrayIteratorPrototype, String, StringIteratorPrototype, JSON, Number, Math,
the global functions and values (parseInt, parseFloat, isNaN, isFinite, encodeURI, encodeURIComponent, decodeURI,
decodeURIComponent, global, Infinity, NaN, undefined), RegExp, RegExpStringIteratorPrototype and Proxy. built-ins/Iterator is not
taken in: its helpers are JS5's. They add 15,409 rows: 11,553 passing, `:js4-later` 131 (all JS4.6's `$262`), `:js5` 441, `:js6`
3,284 (RegExp's matcher and its features above all). Two fixes came from running them: %ArrayIteratorPrototype%.next follows
§23.1.5.2.1 as it stands at test262's pin, with [[IteratedArrayLike]], [[ArrayLikeNextIndex]] and [[ArrayLikeIterationKind]] and no
generator. The index is read before LengthOfArrayLike and set to index + 1 before the element's Get, so a next reached again from
the length's getter reads the same index. An abrupt step leaves the iterator as it is, and the re-entrancy TypeError is gone. And
Final_Sigma treats a character both cased and case-ignorable (U+0345) as case-ignorable on both sides of the sigma. The record:
69,119 rows, 39,457 passing, every other row in a class (`:js4-later` 318, all `$262`; `:js5` 25,429; `:js6` 3,892;
`:caller-extension` 23). jsi check spends 2.2 ms a run on average and about 47 s of wall. The four decodeURI and decodeURIComponent
A2.5_T1 runs (about 7 s each, about 260,000 iterations of global-variable-heavy code) are half of the new directories' time.
Selfcheck: 5,617 cases, 186 controls held.

**As built: JS4.6** (queue 663, 2026-12-11). **The host.** test262's host is `go/arbace/jsi/host.ae`. Every realm the host makes
(jsi run, run-batch) gets `print` and `$262` as {writable, configurable} data properties of its global. `$262` is an ordinary object
with: `createRealm()`: a new realm on the run's agent with its own host globals; returns the new realm's `$262`; `evalScript(src)`:
ToString, then ParseScript in the function's realm. A parse error is thrown as that realm's error of the parser's constructor. Then
ScriptEvaluation, with GlobalDeclarationInstantiation's errors; returns the completion value. An abort inside is the run's abort;
`global`; `gc()`: Go's `runtime.GC`; `IsHTMLDDA`: rt's `HTMLDDA` (`go/arbace/js/rt/htmldda.ae`, Annex B.3.6), an ordinary callable
non-constructor whose [[Call]] returns null. Typeof gives "undefined" (B.3.6.3), ToBoolean false (B.3.6.1), IsLooselyEqual equal to
undefined and null (B.3.6.2). `detachArrayBuffer` and `agent` (JS5's) and `AbstractModuleSource` are absent. The agent records every
realm it made (`Agent.realms`), so a run that reaches a standard global or intrinsic property absent from any realm is noted for its
slice. Of the 318 `$262` rows, 310 pass and 8 are JS5's or JS6's (another realm's SuppressedError, Date, RegExp's matcher, and
ArrayBuffer). By member, over those files: createRealm 114 files (226 rows, 220 pass), evalScript 31 (44, 44), IsHTMLDDA 23 (46,
46). None use `global`, `gc`, `detachArrayBuffer` or `agent`. **QuickJS.** The three tests are rows `quickjs:tests/FILE`, read in
place at the C crop's pin. jsi run-batch's mode `quickjs` runs them sloppy with no harness. The failing run's top-level call comes
from rt's `Outcome.At`, the offset of the script frame's last op, and arbace.js.check ends the reason with ", in NAME". Results:
`test_closure.js` and `test_loop.js` pass; `test_language.js` is `:js5`: "JS5: generator function objects (not built yet), in
test_destructuring". Its test_destructuring calls a generator (line 421). test_parse_semicolon's declarations need
%GeneratorFunction.prototype% and %AsyncFunction.prototype%, and test_parse_arrow_function evaluates async arrows. §11.7.2's "never
calls them" under-stated it. So JS4 exits with two of QuickJS's three; the third waits for JS5's generator and async function
objects. The control `_control/quickjs-assert-changed` is a copy of test_closure.js made in the work, whose first assert expects
`"changed:" +` its value. It fails, and `_check/quickjs-closure` holds. **The directories.** The plan adds Annex B's Array, String,
escape and unescape (the rest of §11.7.4's), and Annex B's RegExp beside built-ins/RegExp. It leaves out annexB/built-ins/Date
(JS6), TypedArrayConstructors (JS5) and built-ins/Iterator (JS5). The class `:js4-later` is removed, so a row naming a JS4 slice is
now unclassed and fails the check. **The record**: 69,488 rows, 40,085 passing; every other row is in `:js5` (25,442), `:js6`
(3,938) or `:caller-extension` (23). 17 controls are held, and the check takes about 50 s of wall. **The essential subset**
(`test/js/essential-eval.txt`, for JS12's gate fragment): 673 IDs. In each of the 330 directory families with a passing run, it
takes the first passing run of each kind that took at most 20 ms, plus every control's subject, jsi's own cases and QuickJS's two
passing tests. `bin/jsi check --essential` runs them with the controls (an ID the plan lacks fails the check) and holds each row to
`:pass` and to its row in the record, in about 8 s. **Selfcheck**: host.txt holds 106 cases written from ECMA-262 and
INTERPRETING.md (ops `hostDDA`, `hostRun`, `hostStrict`), with 5 controls; the total is 5,723 cases and 196 controls. **Makefile**:
jsi-build, jsi-run, jsi-selfcheck, jsi-check, jsi-check-essential, jsi-lower-check and jsi-ucd-check. **Re-estimate**: JS5 20-31
working days (the survey said 15-25), JS6 9-14 (the survey said 8-14).

**JS4, re-estimated**: 24-38 working days (estimates), against §15's 15-25: JSS29 (c)'s dialect, verifier, printer, inventory and
protocol (the survey's 6-11, most of them JS4's), Proxy and Reflect from JS5 (1-2), proper tail calls (under a day). What stays out,
recorded as `:skip` rows of JS5 and JS6 (§11.7.4): modules, async, generators' runs, private names, the JS5 built-ins, BigInt's
operations, RegExp's matcher, Date; not in JS4's record: the other built-ins' directories.

### 11.9 Layout and keys

| path | what | key |
|---|---|---|
| `go/arbace/js/ir.ae`, `go/arbace/js/ir/` | package `arbace/js/ir`: the dialect's structures, table, printer | crop path `go/arbace/js/*` |
| `go/arbace/js/lower.ae`, `go/arbace/js/lower/` | package `arbace/js/lower`: the IR compiler | `go/arbace/js/*` |
| `go/arbace/js/rt.ae`, `go/arbace/js/rt/` | package `arbace/js/rt`: values, the protocol, objects, the realm, the built-ins (`lib_*`), the machine, the cases (`ops_*`), the node table | `go/arbace/js/*` |
| `go/arbace/jsi/` | the driver's new verbs (`run`, `lower`, `dialect`, `selfcheck`, the test262 host and its batch) | `go/arbace/jsi/*` |
| `arbace/js/{check,dialect,cases}.ae` | `arbace.js.check`, `arbace.js.dialect`, `arbace.js.cases` | `arbace/js/*` |
| `bin/jsi`, `bin/lib/jsi/*.bash` | the command (`build`, `run`, `lower`, `lower-check`, `check`, `selfcheck`) and its libraries | `bin/jsi` outside every key's roots (as `bin/repr-js`, §20.8's state 2), `bin/lib/jsi/*` a crop path |
| `test/js/...`, `doc/js/...` | the records, the cases, this section, doc/js/JSI.md | outside every key's roots |
| `Makefile` | `jsi-*` targets (JS4.6) | outside every key's roots; `make check-makefile` checks them |

Three packages, not one: lower and the printer serve tools that run nothing (`jsi lower`), and the machine needs lower at run time
(`eval`), so `ir` ← `lower` ← `rt` is the acyclic order (`rt` imports both; `lower` imports the front end `arbace/js` and `ir`). The
machine and the built-ins share one package because ECMA-262's run-time algorithms call each other both ways (a built-in calls the
machine through [[Call]], the machine throws the realm's errors, `eval` lowers and runs) and Go forbids the import cycle; the protocol's
boundary inside it is kept by §11.5.2's rule. `bin/lib/repr-js/build.bash`'s `jsi_key` hashes `go/arbace/js` and `go/arbace/jsi`
whole, so the new packages are in jsi's build key with no edit. The other driver's verbs (`jsi dump`, `strip`, the TypeScript verbs)
stay as they are.

**The keys**: every new path is under `arbace_crop_paths`' JavaScript lines (`go/arbace/js.ae 'go/arbace/js/*' go/arbace/jsi.ae
'go/arbace/jsi/*' arbace/js.ae 'arbace/js/*' 'bin/lib/repr-js/*' 'bin/lib/jsi/*'`, JS0's) or outside every key's roots, so no key
moves (each slice's commit checks the seven keys equal to its base's). **Nothing needs adding** to `arbace_crop_paths` or to CLAUDE.md's
two lists that `test/docs/claude-md-test.bash` holds equal to it (the crops' Go forms `go/arbace/{...}` and script libraries
`bin/lib/{...}`, which name `js`, `jsi`, `repr-js` already), on one rule: JS4 adds no top-level `go/arbace/NAME.ae` package and no
`bin/lib/NAME/` library (the packages above are nested under `go/arbace/js/`, as `go/arbace/clib/`'s are). wai is not edited (§11.5.5).
CLAUDE.md's prose names jsi only through repr/js today; describing `bin/jsi` there is the main session's when JS4 lands.

### 11.10 Questions for the user

None. The design met these, and decided each (the place it is argued): the home of the section (§11, opening); wai's move at JS7
(§11.5.5); Proxy and Reflect into JS4 (§11.7.2), since §15's exit requires `test_loop`; proper tail calls in JS4 (§11.4.3, JSS7 (a)'s
scope); Annex B's `language/` and core built-ins in JS4's record (§11.7.4: sloppy mode's semantics have no other milestone); JS5's and
JS6's files as planned `:skip` rows rather than unrecorded (§11.7.3: "each case passes or is classed", and JS5 flips them in place);
the inventory in `test/js/` until CRS22 places inventories (§11.2.5); the dialect's spelling ahead of CR1 (§11.2.6, JSS29 (c)'s
mitigation, the user's ruling). The survey's §15 row for JS4 ("values (wai's moved)", 15-25 days) is read through §11.5.5 and §11.8.
