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
  takes a file with `import` or `export` as a module) must round trip, and one that reads in neither fails unless known; a test262
  fixture that reads in neither goal is not a read case (JSS40 (a), the user 2026-12-11: a fixture is input to its test, which eval
  judges, one meant not to parse or written in a stage-3 syntax its test needs): the check leaves it out and the record counts it
  under `:classed` "fixture", every fixture that reads recorded (30 at 71c65478f, the known divergences before). Arbace's own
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
`// @module:` and the rest) are a case's and a unit's data, kept beside the forms in the units listing (`test/js/`'s), not in them; a `.ts` unit is read at the
ones its parser's verdict depends on (JSS46 (a), §9.4): `Options.Target` and `Options.Strict`. A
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
read otherwise (the verdict judged, below; JS2's code and position are typescript-go's parser's at its first error). A text that parses is
then held to its comment pragmas as typescript-go's finishSourceFile processes them after the parse (processPragmasIntoFields): a
`/// <reference .../>` among the comments before the first token with no `path`, `types` or `lib` (and no `no-default-lib="true"`)
rejects it with 1084, a `types` reference whose `resolution-mode` is neither `require` nor `import` with 1453 (queue 662).

`test/js/ts-parser-codes.edn` is made from typescript-go's sources by `jsi ts-codes` (each code's message, kind `:parse` or not, and
its sites); a code of kind `:parse` in a baseline makes the unit's expectation a rejection. The read is judged by the verdict, accept or
reject (JSS41 (a), the user 2026-12-11): a unit the baseline rejects passes when JS2 rejects it, whatever its code. JS2 stops at its
first error where typescript-go recovers and goes on, so it may reject with another of typescript-go's codes than the baseline's, or at
another position (until JSS41 the classes reject-othercode, 105, and reject-es, 33, an ECMAScript check JS2 keeps, both passes since).
A unit accepted where the baseline's code is a recovery's or a grammar check typescript-go's parser makes outside its grammar, or rejected
where the baseline has none, is in `test/js/ts-known.edn`'s `:known` by `typescript:CASE|UNIT` with its reason (the case's own: its
baseline's first parse error and the typescript-go parser function that takes the construct), in the classes accept-grammar (the
baseline's code is the checker's, a grammar check made after typescript-go's parser has accepted the construct: n/a for a reader,
JSS41 (a)), accept-bug (accepted where typescript-go's parser reports the baseline's code: JS2's port is wrong, the parser function
named), accept-regex (only regular expressions' errors, which typescript-go's scanner checks against the target), reject-stricter
(rejected where the baseline has no parse error: JS2's grammar stricter than typescript-go's parser, the error the checker's) and manual
(a unit outside the program; an option's error). `bin/repr-js check typescript` holds every unit to its expectation or its known
entry, a known entry that passes or does not run reported, and the counts to `test/js/ts-results.edn`.
The baselines' errors are read in both formats, `NAME(L,C): error TSN: ...` and the `--pretty` one (`NAME:L:C - error TSN: ...` in ANSI
colours, 14 baselines). Queue 663 fixed 9 of reject-stricter's 12 (2 by those errors read) and one of accept-regex's 16 by porting typescript-go's parser where
JS2 was stricter (internal/parser/parser.go at the pin): parseArrayBindingElement and parseObjectBindingElement (a binding rest's
initializer and an object rest's property name, `...a: b`, the checker's TS1186 and TS2566), the object literal an object rest
assignment takes as its target (TS2501, TS2701 the checker's), isNextTokenOpenParenOrLessThanOrDot (`import<T>` an expression
statement), nextIsParenthesizedArrowFunctionExpression and parseArrowFunctionExpressionBody's allowReturnTypeInArrowFunction (`a ? (b)
=> (c): d => e`), `yield` as a binding name in a generator in strict code (the binder's TS1212, TS1213), and scanEscapeSequence's TS1538
(`\u{...}` in a pattern without the u or v flag); the two pretty baselines' units are rejections. The rest of reject-stricter, 3: two
JSDoc types (`foo<?>`, `function(new: T)`) the baselines' parser read and typescript-go's at the pin does not (n/a, JSS46 (a)), and
`function*f(yield)` in a file the baseline's tsc reads as strict (alwaysStrict by default), JS2 as sloppy until JSS46 (a). Their stripped
prints JavaScript rejects pass by four pairs of `test/js/ts-invalid-js.edn` (§9.6).

A `.ts` unit is read at its case's options (JSS46 (a), the user 2026-12-11), jsi's goal `ts,OPTION...` (`jsi dump --batch`, `strip
--batch`): `target=NAME`, the case's `@target` as typescript-go's `core.ScriptTarget`, against which the scanner checks a regular
expression's flags (TS1501: `d` ES2022, `s` ES2018, `v` ES2024, typescript-go's `regExpFlagToFirstAvailableLanguageVersion`, which has
no `u` or `y`) and named groups (TS1503, ES2018), its `checkRegularExpressionFlagAvailability` and `scanGroupName`'s check ported; and
`strict`, tsc's alwaysStrict (`@alwaysStrict`, else `@strict`, else true, the baselines' default), the unit read as strict code from
its start (`Options.Strict` with `TS`; a declaration file never). A case's option with variants (`@target: es5, es2015`) is read at
the variant with the most parse errors, as the expectation joins every variant's baseline: its lowest target, and sloppy when a
variant is. Each option-driven judgment has a control (`test/js/controls-read.txt`'s mode `options`): the unit read without the
option must disagree with its expectation.

### 9.5 Stripping

`arbace.repr.js.strip` (and its Go twin in `go/arbace/js`, `Strip`; `jsi strip FILE`, `bin/repr-js strip`) turns a TypeScript Program's
forms into JavaScript's, as Bun (esbuild) does (JSS6 (a)): types, type-only imports and exports, interfaces, type aliases, `declare`d
declarations, overloads, `abstract` members, index signatures, `this` parameters, non-null assertions, `as`, `satisfies`, instantiation
expressions and type assertions removed; enums (numeric with their reverse mapping, string, `const enum` as esbuild under
isolatedModules), namespaces with values, parameter properties and legacy decorators lowered; class fields with useDefineForClassFields'
define semantics. Every TypeScript field of a kept node goes (§9.2's keywords, `:asi`, `:optional` but optional chaining's). The two
strippers give equal forms on every TypeScript unit, and the stripped forms print as JavaScript JS1's reader reads back to the same
forms (in the goal `arbace.repr.js.strip/goal` gives, as tsc emits the unit, JSS45 (c): the Module goal when tsc takes the
unit for an external module, typescript-go's getExternalModuleIndicator: an import or export declaration, an export modifier, `export
=`, `import x = require(...)`, `import.meta`, or the case's module options forcing it, `@moduleDetection: force` or auto with a `.mts`
or `.cts` unit, or when the stripped forms hold an import or an export; else the Script goal; a unit tsc emits as CommonJS, AMD, UMD
or System runs in a function, strict, and the Module goal is the reader's goal closest to it; the control `goal-syntax` of
`test/js/controls-print.txt` reads one by the stripped forms' own import or export). A declaration file is not stripped. The shapes, those tsc emits for its ESNext target where it lowers:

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
  A destructuring export (`export var [a, b] = init`, `export const {a: x} = init`) is its pattern assigned, as tsc emits it at
  ES2015 and later: `[N.a, N.b] = init;`, `({a: N.x} = init);` (JSS42 (ii), queue 663; the check's control strips without it,
  test/js/controls-print.txt).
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
parameter properties with patterns, specifier exports and `export =` in a namespace, an enum member's computed name, a
`'use strict'` directive in a function whose parameters are not simple (ES2016's early error; tsc lowers the parameters), an import
call with other arguments than an ImportExpression holds, and an export of what cannot be exported.

### 9.6 The check

**Queue 871, ruled (the user, 2026-12-21, "accept with the additions"):** 871's decisions (a)-(f) stand, each with the
review's addition: (a) the known-row form `{:status S :reason R}`, plus an optional `:detail RE` that the result's detail must
match (F4, item 300); (b) a bare reason excuses nothing, Go's forms converted (f); (c) rule 1's exemptions (the source itself,
the sides of one process), plus a "no form" guard where the read always yields a wrapper form (Haskell, Rust, C++; Java since
item 324, doc/classes/PRINTER-NOTES.md); (d) each judge's plan as built, with the floor against an empty plan; (e) C's and
Python's class -> levels tables moved into the known files, each class's `:levels`; (f) Go's level -> status map, with reap's
reader, a reap self-test case and a check of the listed levels and statuses. F5, ruled "in each crop's fragment":
`test/judges/js.bash` runs as the gate step `js-rt-judges` (test/gate/crops/js.edn and test/gate/steps.edn), when the crop's
paths change. Here: (a) with `:detail` on `:strip-known` is built below.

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
satisfies it. The table's `:refused` lists the pairs seen on the units and not accepted, with the reason. A refusal both strippers
give is classed `invalid-ts` when tsc reports, on the unit, a code the table's `:strip` pairs with the refusal's message: the construct
the strip does not lower is one tsc rejects (JSS42, queue 663); the decorators' refusals stay `strip-error` (n/a, JSS42 (i)), and
`:strip-known` holds a refusal too (tsc's own emit invalid JavaScript, with the reason). Each `:strip-known` row names the status
it expects, `{:status "reread" :reason R}` or `{:status "strip-error" :reason R}`, and a unit listed there with the other status fails
as `known-changed` (queue 871, rule 3, after-tag 214: a known row names the status it expects; a bare reason names none). A row
may also name the strip's message, `:detail RE` (a string or a `#"..."` pattern, found by `re-find`): a unit listed with its status
but another message is `known-changed` too (871's round 3, F4, item 300); the `known` row prints the message, as before. *Ruled by the user
(2026-12-21, "accept with the additions"):* the read level's `:known` rows keep their form, held to the status they expect by the record's counts by corpus,
verdict and outcome (`fail/read`, `fail/rejected`; a known case that dies is `fail/fail` and the counts differ); what that leaves open
is two known rows exchanging their outcomes in one run, and the `roundtrip` verb over files, which has no record. A unit whose source uses the deferred-imports
proposal (`import defer`, `import.defer`; features.edn's import-defer, outside the pin) has its strip classed `import-defer`, not
recorded (§6's rule for an excluded feature). The negative controls are data (queue 663): `test/js/controls-read.txt` (the read level's: a mutated original, a
unit that reads presented as rejected, a fixture judged without JSS40's rule, a unit that passes by its rejection judged as if its
baselines had none) and `test/js/controls-print.txt` (the print level's: the strip against a perturbed mirror, against the mirror without
a transform, an `invalid-js` or `invalid-ts` unit judged without its pair's code, a stripped print read in the goal of its own import or export), `ID SUBJECT MODE [ARG]` a line, as the other crops';
the check runs or judges each line whose subject is one of its cases, a `_control/` line must be caught and a `_check/` line pass, and
a line whose subject is not a case of a planned corpus fails it. The counts, the strip's among them, are `test/js/ts-results.edn`'s;
`--record` also writes `test/js/ts-strip-errors.edn`, the units of `strip-error` and `invalid-ts` with their messages (the REAP
row's adapter classes each).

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
| functions | `js.func` (a definition, at the unit's top level, its body a region), `js.closure` (`:func`, `:captures`), `js.call` (`:spread`, `:tail`), `js.new`, `js.super-call`, `js.this`, `js.new-target`, `js.arguments` (`:mapped`), `js.rest` (`:from`), `js.eval` (a direct eval: `:strict` and the contexts §11.3.5 names), `js.class` (two results, the constructor and its prototype: `:func`, `:heritage`), `js.class-fields` (`:func`: the instance fields' initializer, ClassFieldDefinition records), `js.eval`'s `:privates` (the private names a direct eval's code may use, JS5.3), `js.import-call` and `js.import-meta` (JS5) |
| suspension | `js.generator-start` (a generator's or async function's entry: the object made, the first suspension), `js.yield` (`:delegate`: its operand out, its result the value sent in), `js.await` (its operand awaited, its result the value) |
| private names | `js.private-name` (`:description`: a new Private Name, each evaluation of a class body its own), `js.private-get`, `js.private-set` (PrivateGet, PrivateSet), `js.private-in` (`#x in o`), `js.private-field-add` (PrivateFieldAdd), `js.private-method-add`, `js.private-accessor-add` (PrivateMethodOrAccessorAdd: the brand; the absent half of an accessor undefined) (JS5.3) |
| later | `js.pending` (`:what`, `:milestone`: a construct whose ops come with a later milestone, private names at JS4 until JS5.3; it aborts the run when executed, never when lowered) |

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
static blocks as such functions called once. Private names (JS5's) lower to `js.pending` until JS5.3, which lowers them: a class
body's private names are bindings of a scope of their own inside the class's (its PrivateEnvironment, beside the heritage, which
sees only the outer names), each made by `js.private-name` when the body is evaluated; an instance private method or accessor is
kept in a slot the instance initializer reads and adds to `this` by `js.private-method-add` or `js.private-accessor-add` before the
fields (the brand, InitializeInstanceElements), a private field by `js.private-field-add` in its place among the fields, a static
one added to the constructor once the class binding is initialized and before the static fields and blocks; `o.#x` is
`js.private-get`, an assignment `js.private-set`, `#x in o` `js.private-in`, a direct eval's `js.eval` names the private names
around it (`:privates`).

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
- **jsi run's host** (the user's ruling of 2026-12-25; `go/arbace/jsi/webhost.ae`): every realm `bin/jsi run` makes has, beside
  test262's `print`, `$262` and `setTimeout`, `console`, `queueMicrotask`, `setInterval`, `clearInterval` and `clearTimeout`;
  test262's runs (`jsi run-batch`, the eval and AOT levels) never have them, so their global object is test262's host's alone
  and no verdict moves (measured: the 110 runs of the 66 files that name the four or enumerate the global object, `for-in` over `this`,
  `getOwnPropertyNames` of it and the like, the same verdicts before and after). Larger host things (URL, TextEncoder,
  structuredClone, ...) are `bin/jsi bun run`'s. Each global is writable, configurable and not enumerable, as the host's
  others (HTML's operations are enumerable).
  - `queueMicrotask(f)` queues a job on the agent's job queue, the promise jobs' own (rt's `HostEnqueueJob`), so microtasks and
    promise reactions run interleaved in the order queued, all before the next timer, as HTML's microtask queue and Bun's; a
    callback that is not callable is a TypeError; a throw from the callback is uncaught, the run's outcome, as Bun's process
    ends on it (HTML reports it and goes on).
  - `setInterval(f, ms, ...args)` and `setTimeout(f, ms, ...args)` are HTML's timer initialization steps: a handle a positive
    integer, each new one greater; ToNumber(ms), NaN and below 0 being 0, no clamp; the arguments passed to the callback; an
    interval armed again after its callback (so equal deadlines run in the order they were armed, setTimeout's order, rt's
    `AfterTimer`); `clearInterval(handle)` and `clearTimeout(handle)` do the same, as Bun's do (the user's
    word of 2026-12-25: `clearTimeout` as Bun does it): either clears an interval or a timeout (one map of active timers), from
    its own callback too, and ignores a missing handle or one that is no timer's; a cleared timer no longer keeps the run (rt's
    `HostTimer.Stop`). Bun's handles are Timeout objects, jsi's numbers (HTML's). `clearTimeout` came after the measurement
    above; like the others it is defined on `jsi run`'s realms alone, never on test262's runs.
  - A run whose interval is never cleared runs on, as in Bun: the first timer takes the cluster's wall limit away (rt's
    `Cluster.Unlimited`; test262's 30 s stays for every run of theirs), each timer's callback, with the jobs after it, has a
    step limit of its own, and standard output is written a line at a time. It ends when the process is stopped (a signal; Bun's
    ends the same way) or when a callback throws. A test stops its interval by clearing it (`test/js/jsi/run/host/intervals.js`).
  - `console.log`, `info` and `debug` write to standard output, `warn` and `error` to standard error (standard output flushed
    first, so the two read in order when they go to one file). The line is Bun's console's format (the Bun host's prelude,
    `go/arbace/js/bun`'s `inspect` and `formatArgs`), its plain cases written again in Go: the prelude is the Bun host's
    JavaScript with its natives, which jsi does not link. A string at the top level as it is, nested as JSON.stringify quotes
    it; numbers (`-0`), booleans, null, undefined, bigints (`1n`), symbols; arguments space-joined; with a string first and more
    arguments, `%s %d %i %f %j %o %O %c` and `%%` as Bun's; arrays on one line while short (Bun's layout: more than 10 items, an
    object first or past 80 columns breaks them; holes, `... N more items` past 100), objects a property a line, two levels deep
    (`[Object ...]`, `[Array ...]` below), Bun's property list (own properties, non-enumerable ones but `__proto__`, then a
    program's prototypes' members), `[Circular]`, functions and classes (`[Function: f]`, `[class A extends B]`), Map, Set,
    Date, RegExp, boxed primitives, a promise's state, typed arrays and ArrayBuffers, a proxy as its target. **Differences from
    Bun**: no colors; an Error prints as `NAME: MESSAGE` (`[NAME: MESSAGE]` inside a value), without Bun's source excerpt and
    stack; `nodejs.util.inspect.custom` is not called; the WHATWG classes print as plain objects; `console` has `log`, `info`,
    `debug`, `warn` and `error` alone (no `trace`, `dir`, `table`, `group`, `count`, `time` or `assert`).
  - The cases: `test/js/jsi/run/host/NAME.js` (`own:host/NAME`, with their `.out` written from HTML and Bun's prelude before
    any run; standard error read with standard output), run by `bin/jsi check` with jsi's own run cases and not by the AOT and
    page levels (jsi.wasm's page host has its own console and no microtasks or intervals); their controls in
    test/js/controls-eval.txt (`fault=microtask-as-timer`: jsi run's `--fault`, queueMicrotask's callback a timer of no delay,
    must fail; `fault=cleared-timer-holds` on `own:host/clear-timeout`: a cleared timer's handle leaves the map but the timer
    stays armed, holding the run with a function that runs nothing, must fail). Each own run is bounded at 10 s
    (`bin/lib/jsi/check.bash`'s `jsi_own_bound`, the run's own wall limit lifted by its first timer): a run that outlives it is
    ended and fails, its line naming the bound.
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
  each with its reason and where it was decided (an implementation-defined result, ECMA-262's clause named). `:caller-extension`
  is kind `:na` by the user's ruling (2026-12-11, queue 663's item 10): a sloppy function's own "caller" is the optional extension
  ECMA-262 §17.1 allows and Arbace does not provide, so its rows (23) leave the completeness denominator; test262's `features.txt`
  lists `caller` among its standard features nonetheless.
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

#### 11.7.7 Where jsi and V8 part, by the standard (js-java-words-1224)

The words of the language each run against the pinned Chromium 159 (main's run of `.tmp/for-main-ref/js/`, 2026-12-24): 16
of 19 programs gave V8's lines. Two of the other three differ where jsi follows ECMA-262 and test262 at the pin, so they stay:

- `get RegExp.prototype.flags` reads `unicodeSets` before `sticky` (steps 14 and 16, quoted in test262's
  `test/built-ins/RegExp/prototype/flags/this-val-regexp.js`, lines 20-22); V8 reads `sticky` first.
- A `with` statement's object environment asks `has` twice for a name it reads: HasBinding's step 2, then GetBindingValue's
  step 2, before the `get` (`test/language/statements/with/get-binding-value-idref-with-proxy-env.js`, lines 61-62); V8 asks
  once.

The third was jsi's: `import()` with an attribute key the host does not support rejected with a SyntaxError. It now rejects
with EvaluateImportCall's TypeError, as V8 does, before the host is asked (rt's `modAttrsSupported`; the message is jsi's own,
"Unsupported import attribute in import()", not V8's `Invalid attribute key "foo".`). The static form keeps
InnerModuleLoading's SyntaxError, as V8 does. An options bag's `assert` is not read (EvaluateImportCall reads only `with`), so
`import("./plain.js", {assert: {type: "json"}})` loads, as in Chromium 159 (main's run). The selfcheck's rows:
`test/js/jsi/modules.txt`'s `mod-dyn-with-unsupported-key*`, `mod-dyn-assert-not-read` and `mod-dyn-static-unsupported-key`.

What is left is a difference of hosts, not of the language: jsi's host (test262's) loads a module by its path and takes its type
from the attributes alone, so a JSON file imported without `type: "json"` is read as JavaScript and a JavaScript file imported
with it as JSON (a SyntaxError either way); a page's host types it by its MIME type first (HTML's fetch: a TypeError). So
`import("./data.json", {assert: {type: "json"}})`, whose `assert` is not read, is a SyntaxError in jsi and a TypeError in
Chromium: the MIME check, not the key. jsi's modules are files, not MIME types, and stay so.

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

## 12. JS5: the language (write-ahead)

**Write-ahead** (queue 663, 2026-12-11, before any of JS5's code): JS5's slices in the order of JS4.6's re-estimate (§11.8, "As
built: JS4.6"), each with what it adds, what it brings into the eval level's plan, its controls and its estimate. The design is
§11's: a generator's, async function's and async generator's body on a one-shot coroutine (§11.4.4), the job queue and the host's
hooks (§11.4.4, §11.5.4), the cases' shape (§11.6), the records and the classes (§11.7.3). Each slice lands as JS4's did
(§11.8's opening): its check green against its record, every row passing or in a class, its controls failing as they must, this
section brought in step with an "As built" paragraph, the seven keys unchanged. The order is JS4.6's: suspension first (async needs
the coroutine and Promise needs nothing else), then the language's last construct (private names), then the built-ins from the
smallest to the largest, BigInt before the buffers (BigInt64Array and Atomics on them need it), modules after them (a module's tests
use every other construct).

### 12.1 The slices

| slice | adds | brings into the eval plan | controls | estimate |
|---|---|---|---|---:|
| **JS5.1** generators | `js.generator-start` and `js.yield` on the coroutine (§11.4.4), GeneratorStart, GeneratorResume, GeneratorResumeAbrupt and GeneratorValidate (§27.5), `yield*` with IteratorClose, %GeneratorFunction%, %GeneratorFunction.prototype%, %GeneratorPrototype%, CreateDynamicFunction's generator kind, generator methods; a suspended coroutine released at a run's end and when its generator is collected | `built-ins/GeneratorFunction` 23, `built-ins/GeneratorPrototype` 61; the `:js5` "generators" rows (4,905) and "generator function objects" rows (188) run; QuickJS's `test_language` (its async parts JS5.2's) | own verdicts `test/js/jsi/generators.txt` (resumption order, each state's `return` and `throw`, `yield*` logged, `finally` on `return()`, re-entrancy, another realm's GeneratorFunction) with about 8 controls | 2-3 |
| **JS5.2** Promise and async | Promise (§27.2) with the job queue drained by the host (HostEnqueuePromiseJob, JSS12 (a)), `js.await` on the coroutine, async functions, async arrows and methods, async generators with their queue (§27.6), `for await`, %AsyncFromSyncIteratorPrototype%, %AsyncIteratorPrototype%, `Array.fromAsync`; test262's async harness (the `async` flag: `doneprintHandle.js`'s `$DONE` and its printed `Test262:AsyncTestComplete`, `asyncHelpers.js`) | `built-ins/{Promise 732, AsyncFunction 18, AsyncGeneratorFunction 23, AsyncGeneratorPrototype 48, AsyncIteratorPrototype 13, AsyncFromSyncIteratorPrototype 38}`: 872; the "async" rows (11,554) and "async function objects" (30) | a `$DONE`-less async run judged as passing (must fail); a job queue left undrained (must fail) | 4-6 |
| **JS5.3** private names and static blocks | `#x` fields, methods and accessors, static ones, `#x in o`, the brand checks, PrivateEnvironment records in lower and the machine (the `js.pending` of JS4 replaced by ops), static blocks' corners | the "private names" rows (5,741) | a private name read through another class's instance (must fail) | 2-3 |
| **JS5.4** collections and weak references | Map, Set (with `set-methods`), WeakMap, WeakSet, their iterators, `upsert`, WeakRef, FinalizationRegistry with its cleanup job, `symbols-as-weakmap-keys`, `$262.gc` live | `built-ins/{Map 204, MapIteratorPrototype 11, Set 383, SetIteratorPrototype 11, WeakMap 141, WeakSet 85, WeakRef 29, FinalizationRegistry 47}`: 911; the features' rows elsewhere | a WeakRef kept alive across `gc` (must fail) | 2-3 |
| **JS5.5** BigInt | BigInt's operations (§6.1.6.2, `math/big`), the constructor and prototype, BigInt literals' and mixed operators' TypeErrors, `asIntN`, `asUintN` | `built-ins/BigInt` 77; the "BigInt" rows (476); QuickJS's `test_bigint` | a mixed `1n + 1` judged as completing (must fail) | 1-2 |
| **JS5.6** buffers, typed arrays, Atomics | ArrayBuffer (resizable, `transfer`), SharedArrayBuffer, DataView, %TypedArray% and its eleven constructors with Float16Array, the integer-indexed exotic object, `uint8array-base64`, Atomics with agents (`$262.agent` on goroutines, one agent each, a SharedArrayBuffer's memory shared; `Atomics.wait` and `notify`), `$262.detachArrayBuffer` | `built-ins/{ArrayBuffer 221, SharedArrayBuffer 104, DataView 560, TypedArray 1,453, TypedArrayConstructors 744, Uint8Array 70, Atomics 389}`, `annexB/built-ins/TypedArrayConstructors` 1: 3,542; the "TypedArray" (136) and "resizable-arraybuffer" (168) rows; `CanBlockIsTrue` (jsi's main agent can block) | a detached buffer read as attached (must fail); an agent's report judged against another's | 5-7 |
| **JS5.7** modules | Module Records (§16.2: Source Text, Cyclic, the linking and evaluation with top-level await), `import()`, `import.meta`, JSON modules and import attributes, HostLoadImportedModule over the test's directory, the `module` flag's runs, `resolution` negatives | the "modules" rows (1,845: `language/{module-code, import, export}`, `dynamic-import`, `import.meta`, `top-level-await`); QuickJS's `test_cyclic_import` (JSS38) | a module run as a script (must fail); a `resolution` negative judged as `parse` | 2-4 |
| **JS5.8** iterator helpers and the rest | %Iterator% and its helpers (§27.1), `iterator-sequencing`, `joint-iteration`, explicit resource management (`using`, `await using`, DisposableStack, AsyncDisposableStack, SuppressedError), every other `:js5` row left; QuickJS's `test_builtin` (JSS37) | `built-ins/{Iterator 684, DisposableStack 93, AsyncDisposableStack 104, SuppressedError 22}`: 903; the "explicit-resource-management" rows (223) | a disposal order reversed (must fail) | 2-3 |
| **JS5.9** JS5's exit | the record over test262 whole in JS5's scope (§12.3), `test/harness` (117 files) among it; `:js5` removed from `test/js/divergences-eval.edn`; the essential subset again; JS6's re-estimate | every row passing or in a design class | all of the above held together | under 1 |

**JS5, estimated**: 20-31 working days (JS4.6's), the slices' sum; the directories not yet in the plan add about 6,400 files (the
built-ins' above: 84 + 872 + 911 + 77 + 3,542 + 903 = 6,389).

### 12.2 How `:js5` shrinks

The `:js5` rows by reason at JS4's exit, and the slice that turns each into runs:

| reason (the plan's or a run's) | rows | slice |
|---|---:|---|
| async (the flag, the features, the directories) | 11,554 | JS5.2 |
| private names | 5,741 | JS5.3 |
| generators (the feature, `generators/` and `yield/`) | 4,905 | JS5.1 |
| modules | 1,845 | JS5.7 |
| BigInt | 476 | JS5.5 |
| explicit-resource-management | 223 | JS5.8 |
| generator function objects (a run that made one) | 188 | JS5.1 |
| resizable-arraybuffer | 168 | JS5.6 |
| TypedArray | 136 | JS5.6 |
| async function objects | 30 | JS5.2 |
| Map, Set, the weak ones, Promise, the arrays (a few each) | about 170 | JS5.2, JS5.4, JS5.6 |

A slice removes its rule from `bin/lib/jsi/check.bash`'s plan (the rules run in order, modules, async, private names, generators,
the built-ins' features, so a file of two later features keeps the first rule's reason: an async generator stays JS5.2's after
JS5.1) and its `JS5` notes and aborts from rt (`ops_later`, `makeFunction`'s note, `missing`'s entries for its built-ins); its rows
then run, each passing, or failing with a reason a class holds (a design class with its decision, or `:js5`/`:js6` when the run
reaches a later slice's construct or built-in, which the reason names). JS5.9 removes `:js5` as JS4.6 removed `:js4-later`: a JS5
reason is then a row no class holds.

### 12.3 What the record covers

§11.7.4's directories, then each slice's: JS5.1 `built-ins/GeneratorFunction` and `built-ins/GeneratorPrototype`, and the generator
files of `language/` and of the built-ins' directories already planned (their `:skip` rows become runs in place); JS5.2-JS5.8 the
directories of §12.1's table; JS5.9 `test/harness`. **JS5's exit** (the survey's §15 row): test262 whole but `built-ins/RegExp`,
`built-ins/Date`, `intl402` and the parked features (`test/js/features.edn`'s `:out-of-scope`, and `:pending` Temporal, JS6T's):
each case passes or is classed; QuickJS's `test_builtin`, `test_bigint` and `test_cyclic_import` pass. "Whole" is read as
`test/language`, `test/built-ins`, `test/annexB` and `test/harness`; `test/staging` is out (JSS36 (a)). RegExp's and Date's own
rows stay `:js6`.

### 12.4 Decided here (design choices, each argued where it is built)

- A generator's whole body runs on its coroutine, its prologue (FunctionDeclarationInstantiation) included: `js.generator-start` is
  the first suspension and [[Call]] returns the object it makes, so lower and the dialect stay as JS4.2a made them (§11.2.3).
- A suspended coroutine whose generator is unreachable is stopped (its stack unwound without running a `finally`, as ECMA-262 never
  resumes it) at the agent's next safe point, and every one left is stopped when the run ends: no goroutine outlives its run.
- Agents (JS5.6) are goroutines over one shared memory, each with its own realm and register; jsi's main agent can block
  (`CanBlockIsTrue` runs; `CanBlockIsFalse` files are not recorded, the host's choice, §9.7's [[CanBlock]]: JSS39 (a), the user
  2026-12-11).
- `test/harness`'s 117 tests (the harness's own) join at JS5.9, as part of "test262 whole".

### 12.5 Questions for the user

- **JSS36 `test/staging`** (1,487 files: SpiderMonkey's `staging/sm` 1,406 with its own shell harness, the rest proposals' tests not
  yet reviewed into `test/`). (a) Out of JS5's record; revisited at JS6's exit; (b) in JS5's record, classed where its shell
  functions are missing; (c) `staging/sm` out, the other 81 in. *Recommended: (a)*: staging is test262's waiting room, its tests
  move into `test/` as they are reviewed, and `staging/sm` needs a SpiderMonkey shell's host.
- **JSS37 QuickJS's `test_builtin`** at JS5's exit: it calls `test_date` and `test_regexp` (Date and RegExp's matcher, JS6's),
  QuickJS's host globals (`qjs --std`) `std` (`std.gc`) and `os` (`os.setTimeout`, `os.platform`) and reads `e.stack` (no standard
  property). (a) Its row passes at JS6's exit, with a QuickJS host shim (`std.gc`, `os.setTimeout` on the job queue, `os.platform`)
  at JS5.8 and `stack` classed; until then `:js6`, its reason the function that reached Date; (b) judged a row per test function at
  JS5.8, every function but `test_date`, `test_regexp` and `test_line_column_numbers` passing at JS5's exit; (c) Date pulled into
  JS5. *Recommended: (b)*: it keeps the survey's exit measurable at JS5 and needs no JS6 work early.
- **JSS38 QuickJS's `test_cyclic_import`**: its front matter says `negative: phase: resolution, type: SyntaxError`, with a FIXME
  that the SyntaxError is QuickJS's bug (quickjs-ng issue 567); by ECMA-262 the cycle links and the module's assert passes. (a)
  Judged by ECMA-262: it passes when it completes, its front matter's negative recorded as QuickJS's divergence in a design class;
  (b) judged by its front matter (jsi would have to reproduce the bug); (c) left out of the exit. *Recommended: (a)*.

None of the three blocks JS5.1-JS5.6; each slice continues with what does not depend on them.

**Ruled** (the user, 2026-12-11): **JSS36 (a)**: `test/staging` stays out of JS5's record, revisited at JS6's exit. **JSS37 (b)**:
QuickJS's `test_builtin` is judged a row per test function from JS5.8, every function but `test_date`, `test_regexp` and
`test_line_column_numbers` passing at JS5's exit. **JSS38 (a)**: `test_cyclic_import` is judged by ECMA-262, passing when it
completes, its front matter's negative recorded as QuickJS's divergence in a design class. Ruled with them, queue 663's item 10:
`:caller-extension` is n/a (§11.7.3).

The read level's questions (queue 663's row, doc/js/ROW.md on its branch line), raised with the row and ruled the same day:

- **JSS39 `CanBlockIsFalse`** (test262's two files that need a main agent that cannot block). (a) Not recorded: jsi's main agent
  can block, a host's choice like any other host-choice file; (b) recorded, a host whose main agent cannot block added for them.
  *Recommended: (a)*.
- **JSS40 test262's fixtures** (the 30 `_FIXTURE.js` files of `test/js/read-known.edn` that read in neither goal: files meant not
  to parse, the inputs of stage-3 features' tests and of tests negative at resolution). (a) Not recorded as read cases: a fixture is
  input to its test, not a test, and its tests are judged at eval; `bin/repr-js check` leaves them out by a rule, every other fixture
  recorded; (b) kept as known divergences. *Recommended: (a)*.
- **JSS41 TypeScript's read verdict** (the classes of `test/js/ts-known.edn`). (a) Judged by the verdict, accept or reject, error
  codes only where typescript-go's parser itself reports them: accept-grammar's 49 n/a (the checker's grammar checks), reject-othercode's
  105 pass (rejected where the baseline rejects), the rest fixed or classed, the strip's invalid-js units verdict agreements; (b) judged
  by the code as before. *Recommended: (a)*.
- **JSS42 the strip's 176 strip-errors**. (i) The 127 decorator units (auto-accessors 48, decorators on a class expression 43, on an
  anonymous class 17, on a private member 15 and 3 naming one, on a static block 1): n/a, or a lowering of TC39's decorators.
  (ii) The other 49: built as a transform in jsi's strip and its mirror alike, or deferred. *Recommended: (i) n/a, (ii) built*.

**Ruled** (the user, 2026-12-11): **JSS39 (a)**: `CanBlockIsFalse` files are not recorded (jsi's main agent can block; §12.4's note
on agents). **JSS40 (a)**: a test262 fixture that reads in neither goal is not a read case: `bin/repr-js check` leaves it out and
counts it under the record's `:classed` "fixture" (§8), `test/js/read-known.edn` empty. **JSS41 (a)**: TypeScript's read is judged by
the verdict (§9.4): a unit the baseline rejects passes when JS2 rejects it, whatever its code; accept-grammar's 49 are n/a; the strip's
invalid-js units count as passes. **JSS42**: (i) the 127 decorator units are n/a (the legacy `__decorate` emit cannot express them,
and TC39's decorators are stage 3, outside the pin, JSS7 (a)); (ii) the 49 others are built (Bun's transpiler handles them and Bun's
apps are in scope), each with a repro case and a control, `'use strict'` over non-simple parameters and empty-body function
expressions classed first: where TypeScript itself reports the error, a verdict agreement, not a transform (§9.5, §9.6). Two classes
no ruling names follow the existing rules (main, 2026-12-11): reject-stricter's 12 are JS2's to fix (accept what typescript-go's
parser accepts), and of the strip's 12 known units the 5 in `import defer` (stage 3) are not recorded (§6's rule for an excluded feature) and the other 7
fixed (the strip chooses script or module as tsc does).

**As built: the read level's rulings** (queue 663, 2026-12-11). JSS40 (a): the 30 fixtures classed "fixture" by the judge's rule, every
other fixture recorded. JSS41 (a): the verdict rule (§9.4), and JS2's 9 stricter rejections fixed by ports of typescript-go's parser
(§9.4); 3 left classed with their reasons (two JSDoc types typescript-go at the pin does not read, one strict-mode difference). JSS42:
the 127 decorator refusals stay `strip-error`, n/a in the REAP row; of the 49 others, classed first as the ruling asks, 39 are
constructs tsc itself rejects (parameter properties with patterns, `export import`, `export export =`, `export =` and export specifiers
in a namespace, an enum member's numeric or private name, `import(...spread)`, an accessor without a body, `'use strict'` over
non-simple parameters at ES2016): verdict agreements, `invalid-ts` (§9.6), as the ruling's two named classes are; 6 (destructuring
exports in a namespace) are the transform of §9.5, tsc accepting them; 4 are `:strip-known`, tsc reporting nothing and emitting them
unchanged, its own output invalid JavaScript (`'use strict'` over non-simple parameters at its target ES2015, two units; `import()`
and three arguments, which tsc reports only as a message, TS1450, two units). The 5 `import defer` units are classed `import-defer`.
The strip's other 7 known units are not fixed: their goal is not the strip's choice alone (a `catch` pattern redeclared by `var`, a
name declared twice, `with (1) return;`, `export * from` a name inside a namespace, and three where tsc's module format (CommonJS) or
module detection makes the file sloppy or a module where the strip's import-or-export rule does not), so they stay `:strip-known` with
their reasons. The negative controls are `test/js/controls-read.txt` and `controls-print.txt` (§9.6).

The read level's last classes (queue 663's row, doc/js/ROW.md on its branch line), raised after JSS39-JSS42 were built and ruled the
same day:

- **JSS43 the strip's `invalid-ts`** (39 refusals of both strippers where tsc itself reports the construct, §9.6). (a) Verdict
  agreements, as `invalid-js`'s are: the unit passes; (b) failures until the strip lowers them. *Recommended: (a)*.
- **JSS44 the 4 refusals in `:strip-known` whose tsc emit is invalid JavaScript** (`'use strict'` over non-simple parameters at tsc's
  target ES2015, two units; `import()` and `import('0', {}, {})`, which tsc reports only as a message, TS1450, two units). (a) n/a:
  tsc accepts them and emits them unchanged, invalid JavaScript, so there is no lowering to copy; (b) refusals kept as failures.
  *Recommended: (a)*.
- **JSS45 the strip's 7 other `:strip-known` units** (its stripped print JavaScript rejects where tsc reports nothing). (a) Built:
  the strip chooses script or module as tsc does; (b) n/a, early errors tsc does not report; (c) split: the 3 that depend on the
  module options (`@module`, module detection: `topLevelVarHoistingCommonJS.ts`, `usingDeclarationsTopLevelOfModule.2.ts`,
  `usingDeclarations.14.ts`) built, the strip reading the case's module options and emitting a script or a module as tsc does; the 4
  early errors tsc does not report (a `catch` pattern redeclared by `var`, a name declared twice, `with (1) return;`, `export * from`
  a namespace's name) n/a. *Recommended: (c)*.
- **JSS46 TypeScript's cases at their options** (`test/js/ts-known.edn`'s accept-regex, 15: TS1501 and TS1503, a regular expression's
  flag or construct not available at the case's `@target`; manual, 6: a unit outside the program, `ignoreDeprecations`; and
  reject-stricter's `function*f(yield)`, read as sloppy where the baseline's tsc reads the file as strict; reject-stricter's 2 JSDoc
  types, `foo<?>` and `function(new: T)`, which typescript-go's parser at the pin rejects too). (a) Built: the judge reads each
  case's `@target` (and the other options TS1501 and TS1503 depend on) and `@strict`, the reader runs at them, and every
  option-driven judgment has a control (the same case judged at ESNext, or without `@strict`, must disagree where tsc's option
  diagnostic applies); the 2 JSDoc types n/a (the port follows typescript-go); (b) all n/a as option errors. *Recommended: (a)*.
- **JSS47 the 14 `unicodeExtendedEscapes` units** (accept-regex: their only expected error is TS1501 on the `u` flag at the case's
  `@target` es5, which JSS46 (a)'s options do not reach: typescript-go's flag table has no `u` entry, and it has no ES5 target,
  TS5108). (a) n/a: the port follows typescript-go, as JSS46 (a) ruled for the JSDoc types; (b) TypeScript 5's ES5 table ported
  beside typescript-go's. *Recommended: (a)*.
- **JSS48 the 6 manual units**: 4 expect TS2880 silenced by `ignoreDeprecations`, which typescript-go's parser raises whatever that
  option says; 2 `duplicatePackage` units are outside the program by module resolution. (a) n/a: the first 4 as JSS47 (a), the 2
  because module resolution is outside a reader's scope; (b) built. *Recommended: (a)*.
- **JSS49 `:strip-module-emit`'s 2 units** (JSS45 (c)'s module options built; read in tsc's goal they are still rejected, tsc's own
  emit invalid JavaScript: a `with` statement in what tsc emits as strict CommonJS, a top-level `using` in a script). (a) n/a, as
  JSS44 (a); (b) lowered anyway. *Recommended: (a)*.
- **JSS50 QuickJS's `test_json`** (`:quickjs-error-stack`, 1 row): its `check_error_pos` reads a thrown SyntaxError's `stack` for
  `:line:col`. ECMA-262 defines no `stack`, and `error-stack-accessor` is stage 3, out of scope by `test/js/features.edn` (JSS7
  (a)). (a) n/a: a QuickJS host property outside the scope; (b) built: a `stack` in QuickJS's format by the host shim. *Recommended:
  (a)*.
- **JSS51 QuickJS's `test_weak_ref`** (`:quickjs-refcount`, 1 row): right after `o = null`, with no collection between, it asserts
  that `deref()` returns undefined. ECMA-262's WeakRef.prototype.deref adds the target to the kept objects until the job ends
  (AddToKeptObjects, ClearKeptObjects), so a conforming engine must still return the object: the assert holds only under QuickJS's
  reference counting. (a) n/a, a test of QuickJS's collector, not of the language; (b) `:design`, kept in the denominator.
  *Recommended: (a)*.
- **JSS52 the `using` test upstream left without its extension**
  (`language/statements/using/initializer-disposed-at-end-of-each-iteration-of-forofstatementjs`, at test262's pin): a real test
  whose name ends in `js` without the dot, so test262's runners, which take `*.js` files (its INTERPRETING.md), never run it;
  JS5.9's census leaves it out as not a test. (a) out, as test262's own runners leave it: the census's rule stands; (b) planned by
  hand as a test under its upstream name. *Recommended: (a)*.
- **JSS53 QuickJS's `test_line_column_numbers`** (1 row, `:js6` by JSS37 (b)): it asserts its errors' `lineNumber` and
  `columnNumber` and reads `stack` for `:line:col` (`check_error_pos`), QuickJS's own properties, none of ECMA-262's: the same
  ground as JSS50 (a)'s `test_json`. (a) n/a, as JSS50 (a); (b) stays `:js6`, built at JS6 as a host extension in QuickJS's format
  (the three properties on every error, positions from the parser). *Recommended: (a)*: JS6 then needs no ruling before it starts.

**Ruled** (the user, 2026-12-11): **JSS43 (a)**: the strip's `invalid-ts` units are verdict agreements, as `invalid-js`'s are (so
built since JSS42). **JSS44 (a)**: the 4 refusals whose tsc emit is invalid JavaScript are n/a (`:strip-tsc-emit`). **JSS45 (c)**:
the 3 module-option units built, the 4 early errors tsc does not report n/a. **JSS46 (a)**: TypeScript's cases judged and read at
their options, `@target` and `@strict`, each option-driven judgment with a control; the 2 JSDoc types n/a. Then, on the questions
those left (the user, 2026-12-11, through main): **JSS47 (a)**: the 14 `unicodeExtendedEscapes` units n/a, the port following
typescript-go (no `u` entry, no ES5 target). **JSS48 (a)**: the 4 TS2880 units n/a (typescript-go raises it whatever
`ignoreDeprecations` says), the 2 `duplicatePackage` units n/a (module resolution is outside a reader's scope). **JSS49 (a)**:
`:strip-module-emit`'s 2 units n/a, as JSS44 (a). Each reason in `test/js/ts-known.edn` cites its ruling. Then on JS5.8's two (the
user, 2026-12-11, through main): **JSS50 (a)**: QuickJS's `test_json` row n/a (`stack` is outside ECMA-262, `error-stack-accessor`
stage 3 as the decorators). **JSS51 (a)**: QuickJS's `test_weak_ref` row n/a (it asserts what KeepDuringJob forbids; it holds only
under QuickJS's reference counting). Both classes, `:quickjs-error-stack` and `:quickjs-refcount`, are `:na`, citing the ruling.
Then on JS5.9's two (the user, 2026-12-11, through main): **JSS52 (a)**: the `using` test without its `.js` extension stays out, as
test262's own runners leave it; `test/js/census.bash` names the ruling. **JSS53 (a)**: QuickJS's `test_line_column_numbers` row n/a,
as JSS50 (a) (`lineNumber`, `columnNumber` and `stack` are outside ECMA-262), not built at JS6: its class `:quickjs-line-column`,
`:na`, cites the ruling, and `:js6` no longer holds it.

**As built: JSS43-JSS46** (queue 663, 2026-12-11). JSS43 (a) needed nothing: the strip's 39 `invalid-ts` refusals were verdict
agreements since JSS42. JSS44 (a): the 4 refusals whose tsc emit is invalid JavaScript stay `:strip-known`, their reasons citing the
ruling (the row's `:strip-tsc-emit`, n/a). JSS46 (a): a `.ts` unit is read at its case's `@target` and strictness (§9.4): typescript-go's
`checkRegularExpressionFlagAvailability` and the named group's target check ported into the pattern's validator (go/arbace/js's
`regexp.go`, `Options.Target`), `Options.Strict` now honoured with `TS` (alwaysStrict), jsi's batch goals `ts,strict,target=NAME`
(`goalOpts`), the plan's options from the case's settings (`arbace.repr.js.check`'s `ts-read-options`). Of the 22 units the ruling
names, 2 pass: `doYouNeedToChangeYourTargetLibraryES2016Plus.ts` (TS1503, named groups at es2015, rejected now as its baseline is) and
`FunctionDeclaration5_es6.ts` (`function*foo(yield)` read as strict, accepted as tsc's parser accepts it; its stripped print is
`invalid-js` with TS1212); no other unit's verdict changed (pass/read 13,660 to 13,661, pass/rejected 748 to 749, known 73 to 71). The
2 JSDoc types are n/a (their reasons begin `n/a (JSS46 (a)`). The other 20 are not reached by the options as typescript-go's parser
takes them, which the port follows: the 14 `unicodeExtendedEscapesInRegularExpressions` units' only error is TS1501 on the `u` flag at
es5, which the baselines' tsc checks and typescript-go's scanner at the pin does not (its table holds `d`, `s` and `v`; typescript-go
has no ES5 target, TS5108); the 4 TS2880 units (`ignoreDeprecations: 6.0`): typescript-go's parser raises TS2880 on `assert` whatever
the options; the 2 `duplicatePackage` units are outside the program by module resolution, no option of the reader's. Their reasons
say so and end "needs a ruling". The controls: `_control/ts-at-esnext` (doYouNeed... read with no options, accepted) and
`_control/ts-sloppy` (FunctionDeclaration5_es6 read without `strict`, TS1359), each held, with their `_check/` lines. JSS45 (c): the 4
early errors are n/a (their reasons begin `n/a (JSS45 (c)`); the strip's goal is `strip/goal` (§9.5: tsc's external-module indicator
and the module options' force, `ts-module-force?`), and of the 3 units `usingDeclarationsTopLevelOfModule.2.ts` passes (`export =`
makes it an external module, read in the module goal; control `_control/goal-syntax`, held). The other 2 are tsc's own emit invalid
JavaScript under their module options, as JSS44 (a)'s 4: `topLevelVarHoistingCommonJS.ts` is an external module tsc emits as
strict CommonJS (its transform's `"use strict"`, outside the pinned trees) holding `with`; `usingDeclarations.14.ts` is a script for
typescript-go's module detection (`@module: esnext`, auto, a `.ts` unit) and tsc emits its top-level `using` unchanged. Their reasons
begin "module options built (JSS45 (c)), tsc's own emit invalid JavaScript" and end "needs a ruling". The record: strip known 11 to
10, invalid-js 455 to 456; test262's read record unchanged; jsi's selfcheck, eval record and lower-check held.

**As built: JS5.1** (queue 663, 2026-12-11). Generators run on a one-shot coroutine (rt's `coro.ae` over Go's `iter.Pull`): [[Call]]
of a generator function starts its whole body on it, FunctionDeclarationInstantiation included, and `js.generator-start` makes the
generator object (OrdinaryCreateFromConstructor with %GeneratorPrototype%), hands it out and suspends in suspended-start; `js.yield`
hands out its iterator result, made in the generator's realm, and suspends with the heap frame left as it is; `next`, `throw` and
`return` resume it with a completion (GeneratorResume, GeneratorResumeAbrupt, `generator.ae`), GeneratorValidate's TypeError on a
non-generator or on re-entrancy, a completed body's result made in the resumer's realm. `yield*` is §15.5.5's loop over the inner
iterator's `next`, `throw` and `return`, IteratorClose then a TypeError when `throw` is missing. %GeneratorFunction%,
%GeneratorFunction.prototype% (a new enumeration name) and %GeneratorPrototype% are `lib_generator.ae`'s, with
CreateDynamicFunction's generator kind; generator functions and methods have %GeneratorFunction.prototype% as [[Prototype]] and a
"prototype" from %GeneratorPrototype%, made after the name for a computed one. Lower and the dialect are unchanged:
`op_generator_start` has the shape `(Agent, Frame) Ctl` and `op_yield` returns `(Value, Ctl)`, built by `c0n` and `vc1`. A suspended
coroutine is stopped without running `finally` (its yield returns false and a recovered panic, `coroKilled`, unwinds it; only the
driver's `Protect` recovers otherwise, never between a body and its yield): when its generator is collected (`runtime.AddCleanup`
queues it, the agent stops it at its next safe point, a generator's start or `CoroutinesLive`), and every one left at the run's end
(`ReleaseCoroutines` in `jsi run`, `run-batch` and the selfcheck), so no goroutine outlives its run and Go's exit never waits for
one; a suspended generator costs about 6 KiB; one its own frame reaches lives until it completes or the run ends.
`bin/lib/jsi/check.bash`'s generators rules are gone and `built-ins/GeneratorFunction` and `built-ins/GeneratorPrototype` are
planned. The record: 69,656 rows, 45,270 pass (40,085 at JS4.6), every other row classed (`:js5` 20,417, `:js6` 3,946,
`:caller-extension` 23), 17 controls held; of the 4,905 "generators" rows 4,895 pass, 8 reach RegExp's matcher and 2 skip for
explicit resource management; of the 188 "generator function objects" rows 124 pass and 64 make an async function or async generator
(JS5.2's); the new directories' 168 runs: 166 pass, 2 reach ArrayBuffer. QuickJS's `test_language.js` completes its generators; its
row stays `:js5` for "JS5: async function objects" (`test_parse_semicolon`'s `async function g`, `test_parse_arrow_function`'s async
arrows), JS5.2's. `test/js/jsi/generators.txt` holds 239 own-verdict cases, among them the coroutines counted, collected and
released (`selfcheckgen.ae`'s `genLive`, `genCollect`, `genRelease`, `genGoroutines`), with 9 controls: 5,962 cases pass and 214
controls hold. The essential subset adds 18 runs by JS4.6's rule (691 IDs); realm.txt's census counts 54 intrinsics.

**As built: JS5.2a** (queue 663, 2026-12-11). Promise is ECMA-262 §27.2 whole: rt's `promise.ae` (the Promise object with its
state, result and reaction lists, capabilities, the resolving functions, PerformPromiseThen, PromiseResolve, the two job kinds) and
`lib_promise.ae` (%Promise% with all, allSettled, any, race, reject, resolve, try, withResolvers and @@species, %Promise.prototype%
with then, catch, finally and @@toStringTag; `Promise.try` returns a callback's result that is a promise of C as it is, the draft
test262 tests at its pin). The agent's job queue is `jobs.ae`'s: HostEnqueuePromiseJob appends, and the host drains it after each
script's evaluation (`jsi run`'s files, `run-batch`'s harness files, prior file and test, the selfcheck's slRun and hostRun; never
inside `$262.evalScript`, whose caller's script is still on the stack, §9.5), each job in its realm (the handler's or `then`'s
function realm, the await's realm for await's reactions; a null realm runs in the current one), each a step; a job's throw or abort
ends the drain as the run's outcome, and HostPromiseRejectionTracker is a hook jsi leaves unset. Async functions, arrows and methods
run on JS5.1's coroutine (`async.ae`; `coro.ae` gains the field `async`): [[Call]] makes the promise of the function's realm, runs
the whole body (instantiation included; `js.generator-start` is nothing in an async body) to its first await, and the body's
completion settles the promise; `js.await` resolves its operand by %Promise%, gives the promise two reactions that resume the
coroutine (the value, or the reason thrown) and suspends. A suspended body is held by the awaited promise's reactions alone (a
waiter object; js.await's node clears its operand's register): when they are collected unsettled the coroutine is stopped as a
collected generator's is, no `finally` run, the promise left pending. %AsyncFunction% and %AsyncFunction.prototype% are
`lib_async.ae`'s, with CreateDynamicFunction's async kind; async functions have %AsyncFunction.prototype% as [[Prototype]] and no
"prototype". Lower and the dialect are unchanged. test262's async harness: an async file's runs have mode `BASE,async`,
doneprintHandle.js is evaluated after sta.js, and the run passes only when it completed (the script and the drained queue, nothing
uncaught) and the last line `print` wrote that begins with `Test262:AsyncTest` is `Test262:AsyncTestComplete` (`arbace.js.check`'s
`judge-async`), with controls for a `$DONE` that prints nothing (`nodone`) and an undrained queue (`nodrain`).
`bin/lib/jsi/check.bash` plans `built-ins/Promise` and `built-ins/AsyncFunction`, and its async rules keep only async iteration,
JS5.2b's ("JS5: async iteration (JS5.2b: ...)": the feature async-iteration or Array.fromAsync, the directories async-generator,
for-await-of and AsyncGenerator*). The record: 70,972 rows, 47,694 pass (45,270 at JS5.1), every other row classed (`:js5` 19,305,
`:js6` 3,950, `:caller-extension` 23), 22 controls held; built-ins/Promise's 1,280 runs all pass, built-ins/AsyncFunction 34 of 36
(2 make an async generator); QuickJS's `test_language.js` passes. `test/js/jsi/promise.txt` (207) and `async.txt` (140) hold
own-verdict cases (the jobs' order and realms logged by `selfcheckasync.ae`'s `asyncJobs`, the coroutines of suspended bodies
collected, kept and released), with 9 controls: 6,309 cases pass and 232 controls hold. The essential subset adds 35 IDs by JS4.6's
rule (726 IDs); realm.txt's census counts 58 intrinsics.

**As built: JS5.2b** (queue 663, 2026-12-11). Async iteration is ECMA-262 §27.1.3-§27.1.6, §27.4, §27.6, §14.7.5 (for await)
and §15.5.5 (yield and yield* in async generators) whole, with Array.fromAsync (§23.1.2.2). An async generator's body runs on
JS5.1's coroutine with JS5.2a's async state (`asyncgen.ae`; `async.ae`'s state gains the generator): js.generator-start makes the
object from the function's "prototype" (fallback %AsyncGeneratorPrototype% of its realm) and suspends; next, return and throw
enqueue a request with a capability and resume the body only when it is suspended at its start or a yield; a yield awaits its
operand, completes the first request with a result of the generator's realm, and suspends only when the queue is empty (else it
continues with the next request's completion, a return's value awaited and its rejection thrown at the yield); the body's end
settles the first request in the resumer's realm and drains the queue, each return awaited. yield* drives GetIterator(async) with
each inner result awaited and its value yielded unawaited; for await awaits each next result and closes the iterator by
AsyncIteratorClose (return() awaited, its rejection or non-object result an error unless the body's own throw is pending); a sync
iterable is wrapped by CreateAsyncFromSyncIterator, whose continuation closes the sync iterator on a value's rejection when not
done. Lower awaits `return expr;` in an async generator (js.await before js.return), never `return;`. %AsyncIteratorPrototype%,
%AsyncFromSyncIteratorPrototype%, %AsyncGeneratorFunction% (CreateDynamicFunction's async-generator kind), its prototype and
%AsyncGeneratorPrototype% are `lib_async.ae`'s `InstallAsyncGenerator`; Array.fromAsync (`lib_array_from_async.ae`) runs its async
closure as continuations over promise reactions. A suspended async generator lives until it completes or the run ends; one awaiting
a promise collected unsettled is stopped as an async function is. `bin/lib/jsi/check.bash` plans the four directories and no async
rule remains. The record: 71,216 rows, 55,562 pass (47,694 at JS5.2a), every other row classed (`:js5` 11,665, `:js6` 3,966,
`:caller-extension` 23; Array.fromAsync's thisarg-primitive-sloppy.js `:js5` by its own match, BigInt's valueOf through a wrapper),
27 controls held; every async iteration file naming no other later feature passes. `test/js/jsi/asyncgen.txt` (173) holds
own-verdict cases (the queue under concurrent next, return and throw, the realms of the results, yield*'s forwarding, for await over
sync iterables, rejections during AsyncIteratorClose, Array.fromAsync), with 9 controls: 6,482 cases pass and 250 controls hold. The
essential subset adds 30 IDs by JS4.6's rule (756 IDs); realm.txt's census counts 63 intrinsics.

**As built: JS5.3** (queue 663, 2026-12-11). Private names are ECMA-262's Private Names, PrivateEnvironment Records,
PrivateElementFind, PrivateFieldAdd, PrivateMethodOrAccessorAdd, PrivateGet, PrivateSet, `#x in o` and the classes' private elements
whole, through seven new ops (`js.private-name`, `-get`, `-set`, `-in`, `-field-add`, `-method-add`, `-accessor-add`;
`test/js/dialect.edn` 122 ops) and `js.eval`'s new `:privates`. Every object holds its [[PrivateElements]] itself (`rt/private.ae`):
a pointer field of Ordinary, nil until the first element, so every exotic object that embeds it has one, and a Proxy's own (never
its target's; no trap runs); not a side table, which would keep objects alive. A frozen or non-extensible object still takes
elements (nonextensible-applies-to-private stays out of scope). Lower resolves `#x` statically: a class body that declares private
names gets a scope of its own inside the class's (the heritage outside it), each name a binding "#x" stored by the usual rules
(slot, cell, record), made by `js.private-name` each time the body is evaluated, so two evaluations' names differ and an inner
class's shadows an outer one. Instance private methods and accessors are made once a class evaluation, kept in the body's scope and
added to `this` by the existing instance initializer (`js.class-fields`) before the fields (`js.private-method-add`,
`js.private-accessor-add`: the brand), a private field by `js.private-field-add` in its place; static ones are added to the
constructor once the class binding is initialized, before the static fields and blocks. `o.#x` is `js.private-get` (a primitive
base: ToObject's TypeError or the absent element's), every assignment form (plain, compound, logical, update, destructuring, for-in
and for-of heads) `js.private-set` through a reference, `#x in o` `js.private-in`; the functions are named "#m", "get #x", "set #x".
A direct eval's `js.eval` carries `:privates`, the names of the class bodies around it: the parser's root private scope makes an
undeclared one the eval's SyntaxError, and the eval unit reads them by name through the caller's records. Static blocks: `arguments`
inside an arrow in a block is now the early error ContainsArguments makes it, and a block's function has its (unmapped, empty)
arguments object, which only a direct eval sees. The eval level: 71,216 rows, 64,049 pass (+8,487: the 8,491 private-name rows, of
which 4 are now BigInt's), :js5 3,178, :js6 3,966, :caller-extension 23; no row regressed; 31 controls held. The selfcheck:
`test/js/jsi/private.txt` (311 cases), 6,793 cases, 274 controls held. No family gained its first passing run, so the essential
subset adds only the two new controls' subjects.

**As built: JS5.4** (queue 663, 2026-12-11). Keyed collections and managed memory are ECMA-262's Map, Set, WeakMap, WeakSet, WeakRef
and FinalizationRegistry with %MapIteratorPrototype%, %SetIteratorPrototype%, `Map.groupBy`, the set methods (GetSetRecord; `union`,
`intersection`, `difference`, `symmetricDifference`, `isSubsetOf`, `isSupersetOf`, `isDisjointFrom`) and upsert (`getOrInsert`,
`getOrInsertComputed` on Map and WeakMap), in rt's `coll.ae`, `lib_map.ae`, `lib_set.ae`, `weak.ae` and `lib_weak.ae`. Map and Set
are one type, `Collection`: [[MapData]] and [[SetData]] are the List in insertion order (a deleted entry's key empty) with a hash
index by SameValueZero's classes (NaN one key, +0 and -0 one key, Strings by their code units, BigInts by value, the rest by
identity; CanonicalizeKeyedCollectionKey stores -0 as +0). Every walk (the iterators, `forEach`, the set methods' walks of the
receiver) goes by index and rereads the List's length, so an entry added during it is visited and one deleted before it is reached
is not; the List is compacted once its empty entries are more than 16 and more than the live ones, each live walk's cursor (held
weakly by its collection) moved back by the empty entries before it, and `clear` resets the cursors, observably ECMA-262's clear. Go
has weak pointers but no ephemerons, so a weak collection's entries live on their keys: every object (a field of Ordinary and of
Proxy) and every symbol CanBeHeldWeakly accepts has slots, nil until first held, each entry a weak pointer to its collection and the
value; the key reaches the value and the collection reaches nothing, so a dead key frees its values (those that reach it too), and a
dead collection's entries are dropped at the key's next lookup or by the agent's collection. The well-known symbols' slots are the
agent's own. The one leak kept: a value that reaches its own WeakMap keeps that map alive while the value's key lives. A WeakRef's
target and a registry cell's target and unregister token are weak pointers to the target's slots; AddToKeptObjects is called by the
WeakRef constructor and WeakRefDeref, ClearKeptObjects at the start of the host's drain (RunJobs) and after each job. `$262.gc` is
the agent's collection (`Agent.Collect`): Go's full collection, then the suspended coroutines whose generator or awaited waiter was
collected stopped at once and dead collections' entries dropped, repeated while a cycle releases something (at most 8 cycles), then
HostEnqueueFinalizationRegistryCleanupJob for each live registry with an empty target: a job of the agent's queue, in the registry's
realm, running CleanupFinalizationRegistry, the callback's throw the drain's outcome. Cleanup is queued only there, so no outcome
depends on when Go collects by itself; `cleanupSome`, not ECMA-262's, is not built. A stopped coroutine now drops its pull
functions, which held the body's closure (before, a value held only by a dead generator's frame survived `$262.gc` in 8 of 20 runs).
The plan runs built-ins/{Map, MapIteratorPrototype, Set, SetIteratorPrototype, WeakMap, WeakSet, WeakRef, FinalizationRegistry} (911
files) and no longer skips the features Map, Set, WeakMap, WeakSet, WeakRef, FinalizationRegistry, set-methods, upsert and
symbols-as-weakmap-keys. The eval level: 73,032 rows (+1,816), 65,931 pass (+1,882: 1,808 of the new rows and 74 elsewhere), :js5
3,112 (8 new rows with BigInt keys among them), :js6 3,966, :caller-extension 23; no row regressed; the eval level ran six times
(four by the agent, two at review), each the record row for row; 31 controls held. The selfcheck: `test/js/jsi/collections.txt` (213
cases) and `weak.txt` (124), 7,130 cases, 294 controls held (10 new). The essential subset adds 38 IDs by JS4.6's rule (796 IDs).

**As built: JS5.5** (queue 663, 2026-12-11). BigInt is ECMA-262's BigInt type whole but what needs the buffers (JS5.6's): rt's
`bigint.ae` holds BigInt::unaryMinus, bitwiseNOT, exponentiate, multiply, divide, remainder, add, subtract, leftShift,
signedRightShift, unsignedRightShift, lessThan, equal, bitwiseAND, bitwiseXOR, bitwiseOR and toString over `math/big` (a `*BigInt`
immutable, each operation a new `big.Int`; division and remainder `Quo` and `Rem`, truncating toward zero; the shifts and bitwise
operators `big.Int`'s two's complement ones; a negative exponent's and a zero divisor's RangeErrors, `>>>`'s TypeError), with
ToBigInt, NumberToBigInt (a non-integral Number's RangeError), ToBigInt64 and ToBigUint64 (ready for JS5.6); `lib_bigint.ae` the
BigInt constructor (a call only: [[Construct]] exists and throws a TypeError before any coercion), `asIntN` and `asUintN` (ToIndex,
then ToBigInt), %BigInt.prototype%'s `toString` (radix 2 to 36), `toLocaleString` (the decimal form, no ECMA-402), `valueOf`
(ThisBigIntValue on a BigInt or a [[BigIntData]] wrapper) and @@toStringTag. ECMA-262 bounds no BigInt; jsi bounds a result's
magnitude at 2^30 bits (`BigIntMaxBits`, 128 MiB a value): a left shift, a product or `asUintN` of a negative value past it, or a
power whose least possible length passes it, is a RangeError raised from the operands' lengths before anything is allocated (a power
can so reach about twice the bound, `3n ** 2n ** 30n` about 1.6 times), and a right shift past a value's length is 0n or -1n at
once. `js.binary`'s case calls the BigInt operation where it aborted: ApplyStringOrNumericBinaryOperator's ToNumeric of both
operands, then the mixed-type TypeError, was already in place, as were unary `-` and `~`, `js.inc` and `js.dec` (so `++`, `--` and
the compound assignments), IsLessThan, IsLooselyEqual, SameValue, ToString, ToPropertyKey and ToNumber's TypeError; checked against
ECMA-262 and test262, none of that ahead-of-slice code was wrong. Lower and the dialect are unchanged (lower folds no numeric
operator). `missing.ae` no longer names BigInt or %BigInt.prototype%; `later.js` and async's abort case abort on RegExp's matcher
instead. The plan runs `built-ins/BigInt` (77 files) and QuickJS's `test_bigint.js` (completed: every one of its asserts agrees with
ECMA-262) and no longer skips BigInt (a file that also names a JS5.6 feature is skipped by that feature). The eval level: 73,187
rows (+155), 66,565 pass (+634: 468 of the 474 "JS5: BigInt" skips, 13 runs that reached BigInt, 152 of the new directory's 154 runs
and test_bigint), :js5 2,623 (-489), :js6 3,976 (+10: 6 reach RegExp's matcher, 4 Date), :caller-extension 23; Map's and Set's
valid-keys files now skip for TypedArray, and only "JS5: BigInt64Array (not built yet)" (2) names BigInt among the reasons; no row
regressed; the eval level ran four times (two by the agent, two at review), each the record row for row; 31 controls held. The
selfcheck: `test/js/jsi/bigint.txt` (481 cases; `selfcheckbig.ae`'s bigToBigInt, bigToBigInt64, bigToBigUint64, bigNumberToBigInt
and bigMaxBits), 7,611 cases, 308 controls held (7 new: a mixed `1n + 1` judged as completing, a rounding division, a modulo
remainder, a `>>>` that completes, -0n distinct from 0n, `new BigInt(1)` that does not throw, `asUintN` leaving a negative value).
The essential subset adds 13 IDs by JS4.6's rule (809 IDs); realm.txt's census counts 78 intrinsics.

**As built: JS5.6a** (queue 663, 2026-12-11). JS5.6 split in two: JS5.6a the buffers without shared memory, JS5.6b
SharedArrayBuffer, Atomics and `$262.agent`. rt's `buffer.ae` holds the ArrayBuffer object ([[ArrayBufferData]] a Go byte slice
whose length is the byte length; a detached buffer a flag with a nil slice; DetachArrayBuffer with its key), AllocateArrayBuffer,
CreateByteDataBlock, ArrayBufferCopyAndDetach, the element types' table and the conversions RawBytesToNumeric, NumericToRawBytes,
GetValueFromBuffer and SetValueInBuffer (ToInt8 to ToBigUint64 over the modular value, ToUint8Clamp rounding half to even, Float16
through f16round's roundTiesToEven); `typedarray.ae` the TypedArray exotic object ([[GetOwnProperty]], [[HasProperty]],
[[DefineOwnProperty]], [[Get]], [[Set]] with its receiver rule, [[Delete]], [[OwnPropertyKeys]], [[PreventExtensions]] over
CanonicalNumericIndexString, IsValidIntegerIndex, TypedArrayGetElement and TypedArraySetElement), the TypedArray With Buffer
Witness Records with IsTypedArrayOutOfBounds, TypedArrayLength and TypedArrayByteLength, AllocateTypedArray, ValidateTypedArray,
TypedArraySpeciesCreate, TypedArrayCreateFromConstructor and TypedArrayCreateSameType; `lib_arraybuffer.ae` the ArrayBuffer
constructor (the options' maxByteLength), isView, @@species, the getters byteLength, maxByteLength, resizable and detached, slice
(SpeciesConstructor's checks), resize, transfer and transferToFixedLength; `lib_dataview.ae` DataView (its getters +0 when the view
is out of bounds, as test262's pin has it, GetViewValue and SetViewValue for the eleven element types in both byte orders);
`lib_typedarray.ae` %TypedArray% (from, of, @@species), %TypedArray.prototype% whole (toString Array.prototype's, @@iterator
values, toReversed, toSorted and with among the rest) and the twelve constructors (InitializeTypedArrayFromTypedArray,
FromArrayBuffer, FromList, FromArrayLike); `lib_base64.ae` Uint8Array's fromBase64, fromHex, setFromBase64, setFromHex, toBase64
and toHex (FromBase64 and FromHex as ECMA-262 writes them, RFC 4648's alphabets). Typed array accesses use the agent's byte order,
little-endian (both hosts'); a NaN stored is the canonical quiet NaN of its format (0x7E00, 0x7FC00000, 0x7FF8000000000000).
ECMA-262 bounds no buffer; jsi bounds a data block and a maxByteLength at 2^28 bytes (`BufferMaxByteLength`, 256 MiB), a larger
request a RangeError before anything is allocated; a resizable buffer's maxByteLength reserves nothing (its slice grows by append
within the maximum, a shrink keeps the capacity, regrown bytes zeroed). Witness records are made where ECMA-262 makes them; with no
shared buffer they read the current length. The array iterator follows a typed array through its record (a TypeError once out of
bounds), and `$262` gains `detachArrayBuffer`. No edit to ordinary.ae, object.ae, exotic.ae, machine.ae, conv.ae or lib_array.ae,
nor to lex, parser, scope or fn: lower-check is unchanged. `missing.ae` names SharedArrayBuffer and Atomics still; the run case
`missing.js` reaches SharedArrayBuffer. The plan runs built-ins/ArrayBuffer, DataView, TypedArray, TypedArrayConstructors,
Uint8Array and Annex B's TypedArrayConstructors (2,991 files recorded, 5,936 rows; the 58 immutable-arraybuffer files are out of
scope) and no longer skips the buffer features, SharedArrayBuffer and Atomics kept. The eval level: 79,123 rows (+5,936), 72,649
pass (+6,084: the new directories' 5,718 of 5,936 rows, their other 218 skipped for SharedArrayBuffer, and 366 rows elsewhere that
waited on the buffers), fail 1,611 (-44), :js5 2,475 (-148), :js6 3,976, :caller-extension 23; every "JS5: TypedArray",
"resizable-arraybuffer", "Float16Array", "Int32Array" and "NAME (not built yet)" row of a buffer passes but 16 that now reach
Atomics or AsyncDisposableStack; no row regressed; 31 controls held. The selfcheck: `test/js/jsi/buffers.txt` (247 cases),
`typedarrays.txt` (240) and `base64.txt` (96; `selfcheckbuf.ae`'s bufCapacity and bufMaxByteLength), 8,194 cases, 328 controls held
(10 new controls with their 10 checks: a detached buffer read as attached, its byteLength and an element, a length-tracking view
that does not follow, Uint8Clamped truncating, "-0" an ordinary key, a DataView read in the wrong order, `set` within one buffer
copying forward, Float16 truncating, maxByteLength allocated, a short base64 padding accepted). The essential subset adds 66 IDs by
JS4.6's rule (875 IDs), Math/f16round among its 33 families; realm.txt's census counts 108 intrinsics.

**As built: JS5.6b** (queue 663, 2026-12-11). Shared memory, whole. A SharedArrayBuffer is an ArrayBuffer object over a Shared Data
Block (rt's `shared.ae`): one 8-byte-aligned allocation that never moves, a growable buffer's maxByteLength reserved up front within
jsi's 2^28-byte bound and its byte length an atomic that grow advances by compare-and-exchange; each agent's object reads it as
ArrayBufferByteLength (the witness records, DataView's and the typed arrays' getters, IsTypedArrayFixedLength for a growable
buffer's views), and ArrayBuffer.prototype's methods and DetachArrayBuffer throw IsSharedArrayBuffer's TypeErrors. `lib_atomics.ae`
the Atomics object over ValidateIntegerTypedArray, ValidateAtomicAccess and RevalidateAtomicAccess: on a shared block sequentially
consistent and never torn (sync/atomic on the element's aligned word, an 8- or 16-bit element by compare-and-swap on its 32-bit
word), plain on an ArrayBuffer; plain accesses may tear, Go's memory safety kept (only bytes race). `waiter.ae` DoWait and
Atomics.notify: one critical section a block, the waiter lists by byte index in FIFO order; a blocking waiter parks on a channel, a
timer and the cluster's stop; an async waiter holds its agent's event loop, resolved by its own agent at once and by another through
an event posted to it, its timeout an event too. jsi's `agents.ae` test262's `$262.agent` (start, broadcast, receiveBroadcast,
report, getReport, sleep, leaving, monotonicNow): each agent a goroutine of the run's cluster with its own Agent, realm, `$262` and
unit cache, a broadcast's block given to each agent as a new SharedArrayBuffer object, reports and sources crossing as Go strings;
the host's setTimeout and event loop. [[CanBlock]] is true; the two `CanBlockIsFalse` files are not recorded (JSS39 (a), the user
2026-12-11). Before any agent ran, the package-level state of rt, ir and jsi was audited (Go's race detector needs cgo, which no
build here uses): rt's `built()` table is now made once under a lock and ir's Lookup table by `init`; the rest is immutable after
init, per agent (a well-known symbol's weak slots are its agent's) or synchronized already. A run's end stops the cluster (a
waiting, sleeping or running agent aborts at its next wait, sleep or 1,024th step: machine.ae's one edit), takes the main agent's
waiters and timers away and joins the agents within 10 s; a run blocked past the cluster's wall limit (30 s) is an abort; `jsi
run-batch --goroutines` counts 1 goroutine before and after the 964 new runs. Two limits: `print` in a started agent is discarded,
and a started agent's uncaught throw ends it without a report. The plan runs built-ins/SharedArrayBuffer (104 files, 208 rows, every
one passing) and built-ins/Atomics (378 of 389 files: 9 immutable-arraybuffer out of scope, the 2 above not recorded; 756 rows, 736
passing, the other 20 its `non-views.js` files, whose helper makes a Date: `:js6`), the agents' runs in shards of their own
(`JSI_CHECK_AGENT_SHARDS`, default 4), so the level's wall at `--jobs 4` stays 58-60 s (93 s at the default 2 jobs, 85 s before);
the new directories' 964 runs were identical six times, once beside a whole eval run on the other cores. The eval level: 80,087 rows
(+964), 73,817 pass (+1,168: the new 944 and 224 rows elsewhere that SharedArrayBuffer had skipped), fail 1,631 (+20), :js5 2,237
(-238), :js6 4,010 (+34, the non-views files and 14 rows that reached Atomics and now reach Date), :caller-extension 23; no row
regressed. The selfcheck: `test/js/jsi/shared.txt` (148 cases) and `atomics.txt` (175; `selfcheckatm.ae`'s atmEvents and
atmCannotBlock), 8,517 cases, 354 controls held (13 new controls with their 13 checks). The essential subset adds 34 IDs of 17
families by JS4.6's rule (909 IDs), no run with an agent, a sleep or a timer among them. At review, on all eight cores: the
selfcheck (8,517 cases, 354 controls held), the eval level twice (each the record row for row), the essential subset (909) and
lower-check passed.

**As built: JS5.7** (queue 663, 2026-12-11). ECMAScript modules, whole. rt's Module Records (`module.ae`): Source Text, Cyclic and
synthetic ones (a JSON module, CreateDefaultExportSyntheticModule over the realm's JSON.parse); LoadRequestedModules with
InnerModuleLoading and ContinueModuleLoading (an unsupported attribute key a SyntaxError before the host is asked), Link with
InnerModuleLinking and InitializeEnvironment, Evaluate with InnerModuleEvaluation, ExecuteModule and top-level await's
ExecuteAsyncModule (the body on a coroutine as AsyncBlockStart runs one), GatherAvailableAncestors and AsyncModuleExecutionFulfilled
and Rejected; GetExportedNames and ResolveExport (cycles, ambiguity, indirect entries, `export * as ns`, a re-exported namespace
import an indirect entry of import name all); GetModuleNamespace and the module namespace exotic object (`namespace.ae`: every
internal method, a null [[Prototype]], never extensible, @@toStringTag "Module", the exports sorted by code units, [[Get]] of a
binding in its TDZ a ReferenceError). Lower reads ParseModule's entries into js.module-body's attributes (`lower/module.ae`) and
keeps every binding of the module scope in a cell that rt makes, in its TDZ, with the record, so that an importer linked first in a
cycle binds to it: InitializeEnvironment gives each import slot its exporter's own cell (live, immutable, its TDZ the exporter's),
runs the vars' and the functions' instantiation and stops at js.module-body, whose region ExecuteModule runs; a module a direct eval
may reach runs both halves in a js.scope-record whose bindings are those cells (`:cell-slots`, PerformEval's module Environment
Record). import() is EvaluateImportCall with its options' `with` read in order and ContinueDynamicImport, every phase's error a
rejection; import.meta one object a module with a null prototype (HostGetImportMetaProperties: none). jsi's host (`modhost.ae`):
HostLoadImportedModule resolves a relative specifier against its referrer's file within the test's directory, one record a file and
type a realm, `type: "json"` the one type, a missing file, another type or a bare specifier a TypeError; test262's module files run
in the module goal (their harness as scripts first), a resolution negative judged as a load or link error (`unresolved TYPE`),
QuickJS's test_cyclic_import.js judged by ECMA-262 (it completes) and its front matter's negative a design class (JSS38 (a)). The
eval level: 1,845 module rows run, 1,831 pass, two wait for Date, 12 are explicit resource management's; pass 73,817 to 75,649. The
selfcheck: `test/js/jsi/modules.txt` (309 cases, ops modSrc, modRun, modLoad, modLink, modEval, modState); 10 selfcheck and 13 eval
controls; the essential subset 909 to 927 IDs. The eval level's wall at `--jobs 6` went from 51 s to 52-53 s. At review: the
selfcheck (8,826 cases, 364 controls held), the eval level (the record row for row, 44 controls held), the essential subset (927)
and lower-check passed on all eight cores.

**As built: JS5.8** (queue 663). %Iterator% and its helpers (rt/lib_iterator, rt/iterhelper: Iterator Helper objects over the
generator states, map, filter, take, drop, flatMap, chunks, windows, includes, Iterator.from, concat, zip and zipKeyed) and explicit
resource management: Symbol.dispose and Symbol.asyncDispose, %SuppressedError%, DisposableStack, AsyncDisposableStack,
%Iterator.prototype%'s @@dispose and %AsyncIteratorPrototype%'s @@asyncDispose (rt/dispose, rt/lib_disposablestack), and two ops:
js.dispose-scope (a DisposeCapability in a frame slot, its region, then DisposeResources with the region's completion, a break's
target and a return's value kept as js.try's finally keeps them) and js.using (AddDisposableResource, :async for await using). Lower
runs each statement list that declares a using (blocks, function and static block bodies, modules) in a dispose scope, a for
statement's around the whole loop, a for-of's inside each iteration before the iterator's close, no tail call inside one; an await
using makes a module [[HasTLA]]. DisposeResources is written once as continuations over its awaits: a frame's coroutine suspends
(asyncAwait), disposeAsync uses a promise's reactions. The plan opens built-ins/Iterator, SuppressedError, DisposableStack and
AsyncDisposableStack and keeps no JS5 rule; QuickJS's test_builtin.js is a row per test function (JSS37 (b)) run from a copy in the
work with Arbace's host shim. The eval level: 81,879 rows, 77,817 pass, :js5 empty, :js6 4,037 (test_line_column_numbers among
them), two design classes proposed, awaiting the user's rulings (JSS50: test_json's e.stack; JSS51: test_weak_ref's refcounting); 52
controls, dispose-forward among them (a reverse-order test run with DisposeResources in insertion order fails). The selfcheck:
iterhelpers.txt and erm.txt, 395 cases, 10 controls; lower-check holds with 125 ops.

**As built: JS5.9** (queue 663, 2026-12-11). JS5's exit. The plan runs test262's test/harness (117 files, 234 rows: 216 pass, 18
:js6, 16 of them reaching Date or RegExp's matcher and testIntl-getLocaleBaseName.js's 2, whose harness file testIntl.js aborts on
the matcher, a reason :js6 now matches). test/js/census.bash proves the record's coverage from the corpus, not from the plan: every
file of test/language, test/built-ins, test/annexB and test/harness at the pin (54,307 with intl402's and staging's, which are out
whole) is a row of the record, two when it runs in both modes, or is out by a named rule, the first that applies: not a .js file
(20, one of them a using test upstream left without its extension, which test262's runners never run: JSS52), a _FIXTURE.js (286),
an out-of-scope feature (849), Temporal pending (4,625), the Date directories (626), CanBlockIsFalse (2); it found test/harness's
117 files missing and nothing else, and holds now: 42,983 files, 82,076 rows, none missing, none stray (a copy of the record with
two rows dropped and one renamed fails it). :js5 is removed from test/js/divergences-eval.edn as JS4.6 removed :js4-later, and JS5's
last notes and aborts leave rt (missing.ae's JS5 globals, CreateDynamicFunction's note for an unknown kind, ScriptEvaluation's "JS5:
modules"; lower and the dialect unchanged): no reason begins "JS5: ". bin/jsi check's --work is made absolute. The eval level:
82,113 rows, 78,033 pass (77,817 at JS5.8), :js6 4,055 (RegExp's features skipped 2,406, its matcher reached 1,253, Date 395,
test_line_column_numbers 1), :caller-extension 23, the two QuickJS rows n/a by JSS50 (a) and JSS51 (a), 52 controls held; the record
from a passing --record run, a plain run row for row. The essential subset made again by JS4.6's rule over the whole record,
test/harness's among it: 983 IDs (981). The selfcheck (9,221 cases, 384 controls) and lower-check held. JS6 re-estimated at 7-11
working days and JS6T at 12-18.

## 13. JS6: RegExp, Unicode, Date, numbers (write-ahead)

**Write-ahead** (queue 663, 2026-12-11, before any of JS6's code): JS6's slices, each with what it adds, what it brings into the
eval level's plan, its controls and its estimate, then how `:js6` shrinks, what the record covers at JS6's exit, the design
decisions and the questions. The design around them is §11's (the values, the protocol, the register, the cases' shape, the
records and classes) and §12's slices' (the coroutine, the job queue). Each slice lands as JS4's and JS5's did (§11.8's opening,
§12's): its check green against its record, every row passing or in a class, its controls failing as they must, this section
brought in step with an "As built" paragraph, the seven keys unchanged. The order: the matcher first (1,253 rows wait on it and
every RegExp feature runs on it), then the RegExp features the plan skips today (the matcher already parses and runs them; only
the plan's rules and the corners they meet are left), then the Unicode property escapes (their tables), then Date (independent of
the rest), then the exit. JS6.1 needs no ruling, nor JS6.3a (the six UCD 17.0.0 files jdk26u carries); JS6.3b needed
four files jdk26u lacks, fetched by pin on the user's OK of 2026-12-11 (JSS24's UCD part; §13.4), and JS6.4 JSS54 and JSS55,
ruled 2026-12-11 (§13.5).

### 13.1 The slices

| slice | adds | brings into the eval plan | controls | estimate |
|---|---|---|---|---:|
| **JS6.1** the matcher | ECMA-262's pattern semantics (§22.2.2) for every flag (`d`, `g`, `i`, `m`, `s`, `u`, `v`, `y`) and every construct the validator accepts: rt's own pattern parser (the front end's validator judges first, §13.4), the compiler to a node graph, the backtracking matcher with its bounds; Canonicalize with and without `u`/`v` (CaseFolding.txt's simple and common foldings from jdk26u's UCD 17.0.0, generated into `lib_unicode_data.ae` by `bin/jsi ucd gen`); RegExpBuiltinExec from step 13 on (the match's array, `groups`, `indices` for `d`), so `exec`, `test`, the symbol methods and String's `match`, `matchAll`, `replace`, `replaceAll`, `search` and `split` run; `\p{...}` and `\P{...}` reached abort as JS6.3's | the 1,253 rows that reach the matcher (built-ins/RegExp 882, String 234, annexB 52, language 34, Function 24, Array 10, RegExpStringIteratorPrototype 6, Iterator 4, harness 4, Object 2), QuickJS's `test_regexp` as far as its `\p` | own verdicts `test/js/jsi/regexp.txt` (at least 300: each assertion and quantifier, the empty check, backreferences forward and named, lookarounds with captures, `/i` with and without `u`, `/m`, `/s`, `/y`, `/g` with empty matches under `u`, `d`, `split`, `$<name>`, the bound) with about 6 controls | 3-4 |
| **JS6.2** RegExp's features | the plan's RegExp feature rules retired but `regexp-unicode-property-escapes`: `regexp-modifiers`, `regexp-named-groups`, `regexp-v-flag` (its property escapes JS6.3's), `RegExp.escape` (built at JS4.5c), `regexp-lookbehind`, `regexp-dotall`, `regexp-match-indices`, `regexp-duplicate-named-groups`, `String.prototype.matchAll`; the corners their runs meet | 1,048 `:skip` rows run (1,044 ran as built: the other 4, `match-indices` rows, stay skipped by Date's rule; modifiers 460, named groups 200, v-flag 184, RegExp.escape 40, lookbehind 34, dotAll 34, match indices 32, duplicate named groups 32, matchAll 32) | a modifier's flag applied outside its group (must fail); a duplicate name's `groups` from the unmatched alternative (must fail) | 1-2 |
| **JS6.3a** Unicode property escapes from the UCD at hand | `\p{...}`, `\P{...}`: General_Category (its 30 values and 8 groups), Script (176 values, Hrkt and Zzzz computed) and the binary properties of ECMA-262's table 68 but Changes_When_NFKC_Casefolded (52), with `/i`'s MaybeSimpleCaseFolding and `v`'s set operations; the tables generated by `bin/jsi ucd gen` into `lib_unicode_props.ae` from the six UCD 17.0.0 files jdk26u carries (UnicodeData, PropList, DerivedCoreProperties, Scripts, PropertyValueAliases, emoji-data), checked by `bin/jsi ucd check` with a control | the 1,362 `regexp-unicode-property-escapes` `:skip` rows run (as built: 918 pass, 444 abort at a JS6.3b property); the 17 rows that aborted at `\p` (16 pass); QuickJS's `test_regexp` to its last assert (JSS57) | a property's table one range short (must fail); `\P` judged as `\p` (must fail); six more, test/js/controls-selfcheck.txt's `up-` lines | 1-2 |
| **JS6.3b** the four files' properties | Script_Extensions (`scx=`; UAX #24: a code point ScriptExtensions.txt does not list has its Script value alone), Changes_When_NFKC_Casefolded and `v`'s seven properties of strings (Basic_Emoji, Emoji_Keycap_Sequence, RGI_Emoji_Modifier_Sequence, RGI_Emoji_Flag_Sequence, RGI_Emoji_Tag_Sequence, RGI_Emoji_ZWJ_Sequence, RGI_Emoji, the union of the six by UTS #51's ED-27) from ScriptExtensions.txt, DerivedNormalizationProps.txt, emoji-sequences.txt and emoji-zwj-sequences.txt, fetched by pin on the user's OK of 2026-12-11 (JSS24's UCD part; `test/js/ucd.edn`, §13.4), generated by `bin/jsi ucd gen` into `lib_unicode_props.ae` (`scx` and `bin` ranges lines, a property of strings' single code points as `str` ranges and its sequences in `ucdPropertyStrings`), each file checked against its pin first (`bin/jsi ucd fetch` fetches them, `pins` checks them); a class's strings matched as one node, a trie walked to every string's end and the successor tried from the longest end (`rt/rxstrings.ae`), `/i` over them as over characters; normalize's Full_Composition_Exclusion from the 17.0.0 DerivedNormalizationProps.txt (the table unchanged), so `bin/jsi ucd` needs no UCD 16.0.0 | the 444 rows that aborted there (Script_Extensions 350, Emoji_Keycap_Sequence 68, RGI_Emoji 14, the six others 2 each): all pass as built | `scx` judged as `sc` (must fail); three more, test/js/controls-selfcheck.txt's `up-strings-*` and `up-string-*` lines (strings shortest first, a prefix of a sequence taken, `/i` over strings unfolded); `bin/jsi ucd check`'s ScriptExtensions.txt control | under 1 |
| **JS6.4** Date | the Date object (§21.4): time values and the day arithmetic (MakeTime, MakeDay, MakeDate, TimeClip, the year from a time value), LocalTZA and the DST offset behind rt's `dtZone` (JSS54 (b): the host's zone for `jsi run`, UTC set by jsi itself for every check, two zones of jsi's own for the selfcheck's local cases), the constructor's forms, `Date.UTC`, `Date.now`, `Date.parse` (the Date Time String Format, `toUTCString`'s form and JSS55 (b)'s month-name form, §13.4), every method of %Date.prototype% (the getters, the setters' order of conversions, `toString`'s, `toUTCString`'s and `toISOString`'s forms, `toJSON`, `@@toPrimitive`), Annex B's `getYear`, `setYear`, `toGMTString`; the census's Date rule retired | `built-ins/Date` 610 files and `annexB/built-ins/Date` 24 but Temporal's 8 (626 files, 1,252 rows); the 395 rows that reach Date (`typeof Date` among them); QuickJS's `test_date` | a run in a zone with an offset judged against the UTC record (must fail; as built a local getter's outcome as a +01:00 zone gives it); a setter that converts its arguments out of order (must fail); eleven more, test/js/controls-selfcheck.txt's `dt-` lines (the gap's and the overlap's later offset, a fraction rounded among them) | 2-3 |
| **JS6.5** JS6's exit | `:js6` removed from `test/js/divergences-eval.edn` (as JS5.9 removed `:js5`): no reason begins "JS6: "; Intl (ECMA-402's, §12.3) absent as any unresolved name, no longer noted (`missing.ae`), so its 22 rows pass; QuickJS's `test_regexp` n/a by JSS57 (a), `:quickjs-lastindex-trail`, as JSS51 (a)'s `test_weak_ref`; the plan's last skip rule (Intl's features) and `own:later` retired; `dtoa`'s and `normalize`'s corners (none left today: §13.2); `test/staging` out by JSS56 (a), revisited at JS6T's exit; the essential subset again by JS4.6's rule; JS6T's and JS7's re-estimate | every row passing or in a design or n/a class | all of the above held together; Intl judged present (must fail) | under 1 |

**JS6, estimated**: 7-11 working days (JS5.9's re-estimate), the slices' sum. The directories not yet in the plan add 626 files
(Date's); the rest of JS6's rows are planned already, as `:skip` rows or runs that abort.

### 13.2 How `:js6` shrinks

The `:js6` rows at JS5's exit (4,054; JS5.9 counted 4,055 before JSS53 (a) made `test_line_column_numbers` n/a), checked
against `test/js/check-eval.edn`, by reason, and the slice that turns each into runs:

| reason (the plan's or a run's) | rows | slice |
|---|---:|---|
| RegExp's matcher (a run's abort, `JS6: RegExp's matcher (aborted)`) | 1,250 | JS6.1 |
| a harness file that reaches the matcher (`testIntl.js`, test/harness's `testIntl-getLocaleBaseName.js`) | 2 | JS6.1 |
| QuickJS's `test_regexp` (`JS6: RegExp's matcher (aborted), in test_regexp`) | 1 | JS6.1, then JS6.3 (its `\p`) |
| `regexp-unicode-property-escapes` (the plan's) | 1,358 | JS6.3 |
| `regexp-modifiers` | 460 | JS6.2 |
| `regexp-named-groups` | 200 | JS6.2 |
| `regexp-v-flag` | 184 | JS6.2 (its property escapes JS6.3) |
| `RegExp.escape` | 40 | JS6.2 |
| `regexp-lookbehind`, `regexp-dotall` | 34 each | JS6.2 |
| `regexp-match-indices`, `regexp-duplicate-named-groups`, `String.prototype.matchAll` | 32 each | JS6.2 |
| Date (`JS6: Date (not built yet)`, a run's note) | 392 | JS6.4 |
| `typeof Date === "function"` (typeof/native-call.js, both modes) | 2 | JS6.4 |
| QuickJS's `test_date` | 1 | JS6.4 |

The plan's skip reasons are its first JS6 feature in a file's `features:` list (`bin/lib/jsi/check.bash`'s `js6` rule), so a file of
two features is counted once, under the first. A slice removes its rules from the plan (JS6.2 narrows `js6` to
`regexp-unicode-property-escapes`, `Date.*` and `Intl.*`; JS6.3 to `Date.*` and `Intl.*`; JS6.4 retires it and the census's Date
rule) and its aborts from rt (`regexpMatcherJS6`'s abort at JS6.1, the `\p` abort at JS6.3, `missing.go`'s `Date` at JS6.4); its
rows then run, each passing or failing with a reason a class holds: `:js6` while a later slice's construct is reached (the reason
`JS6: WHAT (JS6.N)`, named by the abort), or a design class with its decision. `dtoa` and `normalize`: no row is left to them at
JS5's exit (Number's, `parseFloat`'s, JSON's and String's directories hold no failing row; `bin/jsi ucd check` holds
NormalizationTest.txt's every line), so JS6 adds no slice for them; one found by Date's or RegExp's runs is fixed in that slice.

### 13.3 What the record covers

§12.3's directories, then JS6.4's `built-ins/Date` and `annexB/built-ins/Date` (the census's rule "Date" retired; Temporal's 8 files
in them stay out as pending, JSS35 (b)). **JS6's exit** (the survey's §15 row): test262 whole (`test/language`, `test/built-ins`,
`test/annexB`, `test/harness`) but `intl402` (ECMA-402, out of JSS7 (a)'s scope), `test/staging` (JSS36 (a), JSS56 (a)) and
the features `test/js/features.edn` leaves out or holds pending (Temporal, JS6T's): each case passes or is in a design or n/a class,
none `:js6`; `test/js/census.bash` holds every file of the four a row or out by a named rule; QuickJS's `test_builtin` functions all
pass or are classed (`test_regexp`, `test_date`; `test_line_column_numbers` n/a by JSS53 (a)).
Measured at the pin: the 4,054 `:js6` rows become runs and 1,252 Date rows join them, about 83,365 rows.

### 13.4 Decided here (design choices, each argued)

- **The matcher's form: a node graph, run by recursive backtracking with an undo discipline** (`rt/rxparse.ae`, `rxcompile.ae`,
  `rxmatch.ae`). The pattern is parsed by rt's own parser into a tree (the front end's validator, `js.ValidatePattern`, judges
  first and alone decides the early errors, so the parser assumes a valid pattern and mirrors the validator's grammar choices:
  the group count for `\N`, `\k` only with a group name or `u`, Annex B's forms without `u`); the tree is compiled once per RegExp
  object's [[OriginalSource]] and [[OriginalFlags]] into a graph of nodes, each holding its static successor; a match walks it.
  ECMA-262's Matchers take a MatcherContinuation: here the continuation is the node's successor, fixed at compile time, and the
  only run-time choice, MatchTwoAlternatives' and RepeatMatcher's, is a recursive call that returns false to backtrack. The
  MatchState is one mutable array of captures plus each loop's count and iteration start, and every change to it is undone by
  the frame that made it when its continuation fails, so a failed branch leaves the state as it found it (the spec's states are
  immutable copies; the undo gives the same results without a copy a step). A lookaround runs its body to an accept node, keeps
  its captures (positive) or restores them (negative) and is never re-entered (§22.2.2.4's atomicity); a lookbehind's body is
  compiled backward (characters read before the position, a sequence in reverse, a group's end set before its start: §22.2.2's
  direction). RepeatMatcher is one node a quantifier: each iteration clears the captures inside it and records where it began,
  and an iteration entered with no minimum left fails when it matched empty (the empty check, step 2.b's). A quantified atom of
  one character set with no group (`.*`, `\d+`, `[^x]*?`) loops without recursing: it counts its matches, then tries the
  successor from the longest (greedy) or the shortest (lazy). Rejected: closures made at run time as the spec's continuations
  (one allocation a step and one Go frame a character matched), a backtracking bytecode with its own stack (irregexp's and
  QuickJS's form: faster, but an encoder and a second representation, and RepeatMatcher's empty check and capture resets are
  where such engines have departed from ECMA-262), and automata (no backreferences, no lookarounds).
- **Its bounds**: a match counts its steps (each node entered) and its depth (the recursion's nesting, one a pending choice): past
  10,000,000 steps, or past 100,000 pending choices, the match stops and the call throws a RangeError, "regular expression too
  complex", implementation-defined as the call depth's RangeError (§11.4.2) and BigInt's and the buffers' bounds (JS5.5, JS5.6a).
  test262's hardest patterns end within them; a pattern that backtracks exponentially (`/(a*)*b/` on 30 `a`s) ends in under a tenth
  of a second (0.09 s as built) with the RangeError, which the selfcheck holds. The step count is per match attempt from one
  position, so `exec`'s advance over a long string is linear in its attempts.
- **Strings and positions**: the matcher reads the String's code units in place; under `u` or `v` a character is a code point (a
  surrogate pair read as one, forward or backward), a lone surrogate itself. Positions are code-unit indices throughout, so
  GetStringIndex is the identity, and a lastIndex on a pair's trail starts the match at the pair (RegExpBuiltinExec's step 13.b);
  the match's index is lastIndex (step 22).
- **`/i`**: Canonicalize (§22.2.2.7.3). Without `u` or `v`: toUppercase of the code unit (the full mappings rt already has,
  `ucdUppercase`), kept when it is not one code unit or would map a non-ASCII unit into ASCII. With `u` or `v`: simple case
  folding, CaseFolding.txt's C and S lines, generated from jdk26u's UCD 17.0.0 (`ucdCaseFolding`) as JS4.5c's tables are. A
  character set matches under `/i` when some member canonicalizes as the input does: each set is tested through the input's
  equivalence class under Canonicalize (the members that fold together, made once from the tables), never by expanding the set.
  `\w`, `\W` and `\b` with `u` and `i` take WordCharacters' extra members (U+017F and U+212A).
- **`v`**: ClassSetExpression's union, intersection (`&&`) and difference (`--`) over sets of code points and strings, `\q{...}`,
  MaybeSimpleCaseFolding under `/i`, and a class with strings matched as its strings longest first, then its single characters,
  then the empty string (CompileAtom's order); the properties of strings are JS6.3's tables.
- **Named groups**: `groups` a null-prototype object, its keys in the order of the names' first groups; a duplicate name (in
  different alternatives) takes the value of the group that matched, a backreference `\k<name>` the one that participated.
- **Modifiers** (`(?ims-ims:...)`): compiled into the nodes, each node with the flags in force at its place (the RegExp Record's
  IgnoreCase, Multiline and DotAll as UpdateModifiers gives them).
- **`d`**: the `indices` array (MakeMatchIndicesIndexPairArray) with its own `groups`, made only with `d`.
- **The Unicode property tables** (JS6.3): from UCD 17.0.0, test262's own version at its pin (the generated tests' headers: "Unicode
  v17.0.0"). jdk26u carries UnicodeData, PropList, DerivedCoreProperties, Scripts, PropertyValueAliases and emoji-data; it lacks
  ScriptExtensions.txt, DerivedNormalizationProps.txt (Changes_When_NFKC_Casefolded), emoji-sequences.txt and
  emoji-zwj-sequences.txt (the properties of strings). Before JS6.3a this section called their fetch decided by JSS24 (a), but
  JSS24 was open. The user allowed exactly this fetch on 2026-12-11 (JSS24's UCD part): the four files from
  https://www.unicode.org/Public/17.0.0/ (`ucd/ScriptExtensions.txt`, `ucd/DerivedNormalizationProps.txt`,
  `emoji/emoji-sequences.txt`, `emoji/emoji-zwj-sequences.txt`), each pinned by SHA-256 in `test/js/ucd.edn` (test/scheme/ucd.edn's
  format, with each file's header lines and date, and the allowance in its header comment), kept in the main checkout's
  `.tmp/jsi/ucd-17.0.0` (fetched that day, 18:09 UTC; a worktree's `bin/jsi ucd` finds them there, `ARBACE_JS_UCD` another
  directory); data only: read by `bin/jsi ucd gen|check` alone, each checked against its pin and size first (a missing or changed
  one an error that names `bin/jsi ucd fetch`, which fetches them from the pins' URLs and keeps only what matches; `bin/jsi ucd
  pins` checks them without the network), the tables generated from them committed, so no run needs them. JS6.3a built what the
  six files give (until JS6.3b a property of the four aborted "JS6: NAME (JS6.3b, the UCD 17.0.0 fetch)"); JS6.3b the four's:
  ScriptExtensions.txt's lines as each script's `scx` ranges (a listed code point under each script of its line, any other
  under its Script value, UAX #24), DerivedNormalizationProps.txt's Changes_When_NFKC_Casefolded as a `bin` line, and the two
  emoji files' sequences, a property of strings' single code points as its `str` ranges and its longer sequences in
  `ucdPropertyStrings` (RGI_Emoji named as the union of the six, UTS #51's ED-27); the generator checks the files' properties
  are table 69's and no sequence repeats. Since JS6.3b normalize's Full_Composition_Exclusion is the 17.0.0
  DerivedNormalizationProps.txt's (checked to hold 17.0.0's singletons and non-starter decompositions), not UCD 16.0.0's with
  17.0.0's derived exclusions: the generated table is the same byte for byte but its header, NormalizationTest.txt 17.0.0 holds
  every line, and `bin/jsi ucd` needs neither UCD 16.0.0 nor test/scheme/ucd.edn.
- **Date's arithmetic** is ECMA-262's in float64 throughout (MakeTime's and MakeDay's order of operations, test262's
  `fp-evaluation-order` tests); the year of a time value by arithmetic over days, never Go's `time` (whose range is narrower than
  ±8.64e15 ms and whose calendar is not proleptic past its limits); each × and + rounded by itself (an explicit float64
  conversion: Go may fuse a multiply and an add, which ECMA-262's IEEE 754 operations do not).
- **Date's local time zone** (JSS54 (b)): LocalTZA(t, true) is the agent's `dtZone`'s offset at t, LocalTZA(t, false) the offset o
  with LocalTZA(t - o, true) = o, the one before the transition at a skipped local time (a gap) and at a repeated one (an overlap),
  as §21.4.1.25's note asks. An agent takes the process's default zone: UTC, unless `jsi run` makes it the host's (Go's
  `time.Local`, from `TZ` and the system's zoneinfo; `--zone utc` not); `run-batch` and the selfcheck set UTC themselves, so
  the eval level, the essential subset and the selfcheck record the same on every host, whatever `TZ` says. The selfcheck's op
  `dtZone` puts a case's agent in one of jsi's two zones of its own, `fixed` (+05:30, "Arbace Fixed Time") and `rule` (+01:00,
  "Arbace Standard Time", with +02:00, "Arbace Summer Time", from the last Sunday of March to the last Sunday of October at 01:00
  UTC, every year of the proleptic calendar), whose cases judge LocalTime, UTC(t), the gap, the overlap, the getters, the setters
  in local time, `toString`'s offset and name and Date.parse's local forms. `Date.now` and `new Date()` read the host's clock; no
  record holds their value.
- **Date.parse** (JSS55 (b)) accepts the Date Time String Format (§21.4.1.32: the expanded years, `-000000` rejected, date-only
  forms UTC and date-time forms local; a fraction of seconds of one digit or more, truncated to milliseconds), the form
  `toUTCString` produces (`Www, DD Mmm YYYY HH:mm:ss GMT`), and Arbace's month-name form, which holds the one `toString` produces
  (so `Date.parse(x.toString())` round trips, as §21.4.3.2 requires):

      [Www SP] Mmm SP D[D] SP YYYY [SP HH:mm[:ss]] [SP GMT (+|-) hhmm [SP ( NAME )]]

  Www and Mmm are English's three-letter names with their case (the weekday read, not checked against the date), D one or two
  digits, YYYY an optional `-` and four to nine digits, HH 00-24 (24 only at 24:00[:00]), mm and ss 00-59, hhmm the offset's
  four digits (mm at most 59), NAME any text to the final `)`, SP one space; without the offset the time is local in the agent's
  zone. Anything else is NaN: no other heuristics.

### 13.5 Questions for the user

- **JSS54 Date's local time zone** (LocalTZA, §21.4.1.25: implementation-defined; a record must not depend on the host's zone). (a)
  UTC always: LocalTZA is 0, `toString` names "Coordinated Universal Time"; (b) the host's zone (Go's `time.Local`: `TZ` and the
  system's zoneinfo) for `jsi run`, and every check (the eval level, the selfcheck, the essential subset) run with its zone set to
  UTC by jsi itself, not by the environment, so the records are the same on every host; the selfcheck adds cases in two zones jsi
  defines in Go, one fixed offset and one with a DST rule, so the local-time paths (LocalTime, UTC, the DST gap and overlap) are
  judged too; (c) as (b) with the eval level run a second time in the DST zone, a second record. *Recommended: (b)*: the
  engine behaves as an engine does on its host, the records stay host-free, and the local paths have own verdicts. Blocks JS6.4's
  local-time half; its UTC half can start.
- **JSS55 Date.parse's forms beyond ECMA-262's** (§21.4.3.2: "implementation-specific heuristics"). (a) None: the Date Time String
  Format and `toString`'s and `toUTCString`'s forms, NaN else; QuickJS's `test_date` then fails on `new Date('Jan 1 2000')`, a
  design class; (b) also the forms written in this section at JS6.4 as a grammar of Arbace's own: a month name with an optional
  weekday (`[Www] Mmm DD YYYY [HH:mm[:ss]] [GMT±hhmm]`) and fractional seconds of any number of digits (truncated to
  milliseconds), which `test_date` asserts; (c) the forms browsers accept (RFC 2822's, `YYYY/MM/DD`, ...), a larger grammar.
  *Recommended: (b)*: the forms test262 and QuickJS's tests use, nothing more.
- **JSS56 `test/staging` at JS6's exit** (JSS36 (a)'s revisit; 1,487 files, `staging/sm` 1,406 of them). (a) Out still, its revisit
  at JS6T's exit; (b) the 81 outside `staging/sm` recorded at JS6.5, classed where they need a proposal; (c) all of it, with a host
  shim for SpiderMonkey's shell functions. *Recommended: (a)*: staging is test262's waiting room, and `staging/sm` needs another
  engine's shell. Blocks nothing before JS6.5.

**Ruled** (the user, 2026-12-11): **JSS54 (b)**: the host's zone for `jsi run`, every check in UTC set by jsi itself, the
selfcheck's cases in two zones jsi defines (§13.4, "Date's local time zone"). **JSS55 (b)**: Date.parse's month-name form and its
fractions of any length, written in §13.4 ("Date.parse"); QuickJS's `test_date` passes. **JSS56 (a)**: `test/staging` stays out,
revisited at JS6T's exit. **JSS24's UCD part**: the four UCD 17.0.0 files jdk26u lacks fetched by pin (§13.4, `test/js/ucd.edn`).
**JSS57 (a)** (below): ECMA-262's text where it decides, the matcher's start where it cannot; jsi's behaviour and regexp.txt's
`u-lastindex-on-trail` cases stay as they are, and QuickJS's `test_regexp` row is n/a, out of the completeness denominator, as
JSS51 (a)'s `test_weak_ref` (`:quickjs-lastindex-trail`, at JS6.5): its last assert holds the engines' reading against the text.

- **JSS57 A match's index when lastIndex names a pair's trail** (`u` or `v`; §22.2.7.2, RegExpBuiltinExec). The matcher starts at
  the character element lastIndex belongs to, the pair's lead, but the Match Record's [[StartIndex]] is lastIndex itself: `/./gu`
  from lastIndex 1 on "\uD83D\uDE00" matches "\uDE00" at index 1 (test/js/jsi/regexp.txt's `u-lastindex-on-trail`), and QuickJS's
  `test_regexp` asserts 0 for `/\u{10000}/vgd`'s indices[0][0] from lastIndex 1, as engines give; an empty match there would make
  StartIndex greater than EndIndex, which the record forbids (jsi took the matcher's start for it at JS6.3a, where `Substring(1, 0)`
  had aborted). (a) ECMA-262's text where it decides, the matcher's start where it cannot: `test_regexp` stays `:js6` and becomes a
  design class at JS6.5; (b) the pair's lead as the match's index whenever the matcher started there, as the engines do:
  `test_regexp` passes, the `u-lastindex-on-trail` cases change. *Recommended: (a)*: the record follows the text, and the class
  names the engines' reading. Blocks only `test_regexp`'s row at JS6.5.

None of the four blocks JS6.1-JS6.3a.

**As built: JS6.1 and JS6.2** (queue 663, 2026-12-11; b61cecd92, 520bc37b1). RegExp's matcher is rt's own: the front end's validator
judges a pattern, rt's parser (rxparse.ae) mirrors its grammar into a tree, rxcompile.ae compiles it once per [[OriginalSource]] and
[[OriginalFlags]] (kept in RegExpObject.prog) into nodes with static successors and the flags in force at each (modifiers),
lookbehind bodies backward, a v class with strings as its strings longest first, then its characters, then the empty string.
rxmatch.ae walks the graph, recursing only at a choice; one register array (captures, group entries, each loop's count and start)
with an undo trail restores the state a failed branch changed. RepeatMatcher is init, test, iteration (inner captures cleared, start
recorded) and back (the empty check); a quantified one-character atom without groups loops without recursing. Bounds: 10,000,000
steps an attempt and 100,000 nested choices, past either a RangeError "regular expression too complex" (/(a*)*b/ on 30 a's: 0.09 s).
Canonicalize: toUppercase without u/v (kept only as one unit, never non-ASCII into ASCII), CaseFolding.txt's C and S with u/v
(ucdCaseFolding, 1,512 lines from jdk26u's UCD 17.0.0, bin/jsi ucd gen); /i tests a set through the input's equivalence class; v's
operations with MaybeSimpleCaseFolding. Positions are code-unit indices; a backreference under u compares characters and never
splits a pair. A \p or \P reached aborts "JS6: Unicode property escapes (JS6.3)". RegExpBuiltinExec runs it from step 13; String's
match, matchAll, replace, replaceAll, search and split and RegExp's symbol methods run over it. The record: 1,250 rows newly pass
(built-ins/RegExp 880, String 234, Annex B 52, ...), :js6 4,054 -> 2,804, none regressed; the eval level's wall 52 s before, 53-54 s
after. test/js/jsi/regexp.txt: 517 own-verdict cases (520 with JS6.2's), ECMA-262's values, with 7 controls (no empty check,
captures not reset, folding without u, lookbehind forward, longest alternative, strings shortest first, no bound), each with its
check; essential-eval.txt +6 IDs. JS6.2 then retired the plan's RegExp skips but the property escapes: 1,024 more rows pass, :js6
1,780 (1,362 property-escape skips, 399 Date, 17 \p aborts, 2 typeof Date), with SPEC §13's two controls and 12 IDs.

**As built: JS6.3a** (queue 663, 2026-12-11; 4926d6378). `\p{...}` and `\P{...}` resolve in rt's compiler (rxprops.ae's upProperty:
`gc=`/`General_Category=`, `sc=`/`Script=`, else a General_Category value, a binary property or a property of strings, by the names
the front end's validator holds, go/arbace/js/unicodeprops.ae) to code point ranges from lib_unicode_props.ae, which
`bin/jsi ucd gen` writes from the six UCD 17.0.0 files jdk26u carries: PropertyValueAliases' gc and sc values (30 and 176; the 8 gc
groups as their members' union; Cn the complement of UnicodeData's assigned code points, First/Last pairs as ranges; Zzzz
Scripts.txt's complement; Hrkt empty), the 52 binary properties of ECMA-262's table 68 from PropList, DerivedCoreProperties,
emoji-data and UnicodeData (Any, ASCII, Assigned, Bidi_Mirrored computed). The generator checks its names against the validator's
maps and throws on a difference; `bin/jsi ucd check` compares both generated files byte for byte, and its props control (PropList's
ASCII_Hex_Digit one range short) must differ. `\P` is CharacterComplement(AllCharacters, MaybeSimpleCaseFolding(A)), `/i` folds by
rxScfRanges, `v`'s set operations take the ranges as any class. A name of the four files jdk26u lacks (Script_Extensions,
Changes_When_NFKC_Casefolded, the seven properties of strings) has no ranges line and aborts "JS6: NAME (JS6.3b, the UCD 17.0.0
fetch)": `:js6`, run, not skipped. The plan's `regexp-unicode-property-escapes` rule retired: 1,362 rows run, 918 pass, 444 abort at
JS6.3b's names; 16 of the 17 rows that aborted at `\p` pass; `:js6` 1,780 -> 846. Reaching test_regexp's last asserts found a JS6.1
bug: an empty match at a pair's lead from lastIndex on its trail sliced Substring(1, 0) and aborted; rt takes the matcher's start
there (JSS57). Cases test/js/jsi/uprops.txt (405, EXPECTED from the UCD files by awk) and regexp.txt's 4 more; 8 controls.

**As built: JS6.4** (queue 663, 2026-12-11; f0f2cf1c3; JSS54 (b), JSS55 (b) and JSS56 (a) as ruled that day). Date is rt's date.ae
(the time values and the string forms), datezone.ae (the local time zone) and lib_date.ae (the constructor and %Date.prototype%): a
Date object is a DateObject, an Ordinary with [[DateValue]] tv. ECMA-262's day arithmetic in float64 as written (Day, TimeWithinDay,
DayFromYear, YearFromTime by an estimate corrected both ways, MonthFromTime and DateFromTime over the month starts, MakeTime,
MakeDay, MakeDate, MakeFullYear, TimeClip); each product rounded by itself through an explicit float64 conversion, since Go may fuse
a multiply and an add (test262's fp-evaluation-order found it: 34448384 for 34447360 on arm64). LocalTZA sits behind dtZone
(offsetOfUTC, name); LocalTZA(t, false) is the offset o with offsetOfUTC(t - o) = o, taken from the offsets two days either side,
the earlier at a gap and at an overlap (§21.4.1.25's note). The zone is the agent's (Agent.zone, set from the process's default
when the agent is made): UTC, unless `jsi run` makes it the host's (dtHostZone over Go's time.Local, TZ and zoneinfo; `--zone utc`
keeps UTC); run-batch and the selfcheck set UTC in jsi itself, and the check's own run cases pass `--zone utc`, so every record is
the same on every host whatever TZ says. Two zones of jsi's own, `fixed` (+05:30) and `rule` (+01:00, summer +02:00 from the last
Sunday of March to the last Sunday of October at 01:00 UTC, every proleptic year), are reached only by the selfcheck's op dtZone;
date.txt's 57 zone cases judge LocalTime, UTC(t), the gap, the overlap, the getters and setters in local time, toString's offset and
name and Date.parse's local forms. Date.now and new Date() read time.Now's milliseconds and nothing else of the host's clock: no
record holds that value (date.txt asserts its type, integrality and order; test262 compares it only with itself). Date.parse reads
the Date Time String Format (expanded years, -000000 rejected, T24:00 only at its day's end, date-only forms UTC, date-time forms
without an offset local, a fraction of any number of digits truncated to ms), toUTCString's form, and Arbace's month-name form
`[Www ]Mmm D[D] YYYY[ HH:mm[:ss]][ GMT±hhmm[ (NAME)]]`, which holds toString's (SPEC §13.4); anything else NaN. QuickJS's
test_date passes. The setters read [[DateValue]] first, then convert only the arguments present, in order. Every method of §21.4.4,
@@toPrimitive, Annex B's getYear, setYear and toGMTString (toUTCString's function object); toLocale*String give toString's forms (no
ECMA-402). Object.prototype.toString tags a DateObject "Date"; missing.ae's JS6 globals keep Intl alone. The plan takes
built-ins/Date and annexB/built-ins/Date and leaves :pending features out as the census does (Temporal's 8 files there); js6 keeps
Intl.*; the census's Date rule retired.

**As built: JS6.3b** (queue 663, 2026-12-11; ab0a44ac8). The four UCD 17.0.0 files test/js/ucd.edn pins are read by `bin/jsi ucd
gen|check` from the main checkout's `.tmp/jsi/ucd-17.0.0` (ARBACE_JS_UCD another), each checked against its pin and size first;
`bin/jsi ucd fetch` fetches them from the pins' URLs keeping only what matches, `pins` checks them without the network.
arbace.js.ucd generates Script_Extensions as each script's `scx` ranges (a listed code point under each script of its line, any
other under its Script value, UAX #24), Changes_When_NFKC_Casefolded as a `bin` line (10,583 code points), and the seven
properties of strings: their single code points as `str` ranges, their sequences in `ucdPropertyStrings` (Basic_Emoji 1,193 and
207, Emoji_Keycap_Sequence 12, the flags 259, the modifiers 665, the tags 3, the ZWJ sequences 1,614; RGI_Emoji the union of the
six, UTS #51's ED-27); `ucd check` adds a ScriptExtensions.txt control. rt/rxstrings.ae makes a property of strings a `v`
operand and a class's strings one node: a trie walked to every string's end, the successor tried from the longest end, so the
longest first holds with shared prefixes, backward in lookbehind and under `/i` (each string canonicalized as characters).
rxStrKey kept lone surrogates apart (they had become U+FFFD). normalize's Full_Composition_Exclusion is the 17.0.0
DerivedNormalizationProps.txt's: the table the same byte for byte, NormalizationTest.txt 17.0.0 held; UCD 16.0.0 and
test/scheme/ucd.edn no longer needed. The 444 rows that aborted pass (Script_Extensions 350, CWKCF 2, strings 14, unicodeSets 78):
83,316 of 83,365, `:js6` 467 -> 23. Cases: uprops.txt 269 more (674), op upSeqHas; 4 controls (scx judged as sc, strings
shortest first, a prefix taken, /i over strings unfolded); 10,988 cases, 450 controls. The eval level's wall 186 s -> about
250 s (the Script_Extensions rows at 0.88 s each, as Script's). No family gained its first passing run.

**As built: JS6.5** (queue 663, 2026-12-11; 54f9df1ca). JS6's exit. missing.ae no longer names Intl, ECMA-402's (§12.3, JSS8
(a)): an unresolved name as any other, never noted, so its 22 rows pass (wellKnownIntrinsicObjects.js and the tests that include
it); the property tables' impossible lookups abort "internal: ...". `:js6` is removed from test/js/divergences-eval.edn and the
plan's last skip rule (Intl's features, which no file of the four directories names) retired; own:later retired, own:missing
checks Intl's absence. QuickJS's test_regexp is n/a by JSS57 (a), `:quickjs-lastindex-trail`, as JSS51 (a)'s test_weak_ref: its
last assert expects index 0, the pair's lead, where RegExpBuiltinExec's [[StartIndex]] is lastIndex, 1; jsi and
u-lastindex-on-trail unchanged. The eval level: 83,364 rows, 83,337 pass, 27 in n/a classes (caller-extension 23, QuickJS's
four), no reason "JS6: ", 52 controls held; dtoa's and normalize's corners: none left. The essential subset by JS4.6's rule:
1,014 IDs (no new family; own:later out). Selfcheck 10,995 cases (7 of Intl's absence), 452 controls (Intl judged present). JS6T
re-estimated at 10-16 working days, JS7 at 6-10.

## 14. JS9: AOT (write-ahead)

**Write-ahead** (queue 663, 2026-12-11, before any of JS9's code; the order of JS6T and JS9 is JSS58's, §14.6): JS9's slices, each
with what it adds, what it brings into the AOT record, its controls and its estimate, then the build cost measured on a sample
(§14.2), the design decisions (§14.3), the cell and the independence fact (§14.4), the check's wall (§14.5) and the questions
(§14.6). The design around them is §11's: the dialect (§11.2), the machine's nodes over heap frames (§11.4), the cases and their
shape (§11.6), the records and the judge (§11.7). Each slice lands as JS4's, JS5's and JS6's did: its check green against its
record, every row passing or in a class, its controls failing as they must, this section brought in step with an "As built"
paragraph, the seven keys unchanged (every new path under `arbace_crop_paths`' JavaScript lines, §11.9). The order: the staged
definitions first (the emitter reads what they generate, and the eval record must not move), then js2g, then the runner and judge
on shards of runs, then the unit of build the cost asks for (shapes), then the single executable, then the exit.

### 14.1 The slices

| slice | adds | brings into the AOT record | controls | estimate |
|---|---|---|---|---:|
| **JS9.1** the staged definitions generated | `arbace.js.cases gen` (JSS30 (c)): from the table (`go/arbace/js/ir`'s, `test/js/dialect.edn`) and the 125 cases' Go forms (`go/arbace/js/rt/ops_*.ae`, 76 `make_static_*`), the interpreter's half, `rt/nodes.ae` (its 125 lines, generated equal to today's hand-written file, so the machine and the eval record do not move), and the emitter's half, `rt/aot_cases.ae`: an exported entry a case (`AOTCase_binary`, its statics' maker `AOTStatic_binary`, its signature's kind: arity, results, regions, `:throws`), which js2g calls from another package; `check` makes both again and compares them as data with the committed files | none (the eval record unchanged: `bin/jsi check`'s rows equal before and after, its wall within 5%) | a node line dropped from the committed table; a case's parameters reordered; an entry for a case that does not exist; a static maker missing (each must fail `check`) | 1-2 |
| **JS9.2** js2g | `go/arbace/js/aot` (package `aot`, Go forms beside `lower`, JSS31 (a)'s place): a unit's dialect to Go text, a Go function a `js.func` (registers Go locals; a function of more than 500 ops cut into Go functions of 500 with its registers in the frame's array, §14.2), each op its case called through its entry with its statics made once when the unit is attached, a region a Go function literal the case calls (one discipline, §11.6: `js.if`, `js.loop`, `js.try` are cases), steps counted where the machine counts them (back-edges and calls) so the step limit and the call depth abort as at eval; a registry keyed by the unit's key (`MakeUnitKey`: its text, goal and strictness) with the unit's shape (functions, ops, regions); `rt.NewUnitCode` attaches a registered unit's functions after checking the shape, else the unit runs on the machine; `jsi js2g LIST OUT` | jsi's own run cases (`own:`) and QuickJS's four at AOT | a unit attached to a changed text (the shape check refuses it); a case's entry swapped for another's (the own cases fail) | 3-5 |
| **JS9.3** the runner and the judge | `bin/jsi check --aot` (`bin/lib/jsi/aot.bash`): the eval level's plan (§11.7.4) unchanged, each run's units lowered, js2g'd and built into programs of shards of runs (K = 100, two builds at once, `-p 2`; the harness's files compiled once into a package of their own a file, cached by key), each shard's program run as `run-batch` runs (a fresh agent and realm a run), its outcome line with one more field: the functions entered on the machine whose unit was known at build (`interp-static`); `arbace.js.check aot`: the eval verdict, case for case, and the AOT rule (a run with `interp-static` above 0 is no pass); `test/js/check-aot.edn`, `test/js/divergences-aot.edn`, `test/js/controls-aot.txt`; the programs removed after their runs, their Go cache a directory of its own, removed at the end | every row of the eval record: 74,844 runs built and run; the 8,484 parse negatives judged by the front end's rejection (js2g refuses them: no program, §14.3); the 36 others (QuickJS's, `own:`) | eval's controls run by the AOT programs; `as-interpreted` (a run's program with its functions not attached: passes on the machine, must be refused by the AOT rule); `stale-shape` (a program attached to a unit lowered differently: refused, run on the machine, must be refused); `_check/` lines (the same runs attached) | 2-3 |
| **JS9.4** the unit of build by shape | WAS50 (a)'s way: a function's Go is a function of its shape alone (its ops, operands, results, regions and the attributes that choose a case's path: `:op`, `:kind`, `:tdz`, `:strict`, `:mapped`, `:tail`), every other attribute read from the unit's statics at attach; `ShapeKey` (the first 16 bytes of a SHA-256 with a shape version); slices of runs (about 5,000) each one program holding the shapes its runs need, a shape written once a slice; a unit whose shapes the program lacks runs on the machine and fails the AOT rule | the same record, built by shape (the record must not change: the rows equal byte for byte) | the shape control (two functions of one key with different case-path attributes must not share a key); `as-interpreted` by shape | 2-3 |
| **JS9.5** the single executable | JSS21 (a), as JSS61 rules (§14.6): a JavaScript or TypeScript program (`js/`, TypeScript stripped by jsi's strip) built by js2g into one static executable with rt and the linked machine (`eval`, `Function`), its entry a module or a script; samples `test/js/programs/` (a script, a module graph, a generator and an async function, a TypeScript file), each run judged by its stated output; a program that does not parse must not build | none (a sample is not test262; the samples' runs are recorded beside, `test/js/programs-results.edn`) | a sample run against another's output (must fail); `bad-js` built (must fail) | 1-2 |
| **JS9.6** JS9's exit | the record whole: every row the eval verdict and no `interp-static`, or in a class of `divergences-aot.edn`; the essential subset `test/js/essential-aot.txt` (JS4.6's rule over the AOT record); on the row branch the cell's `:until "JS9"` removed and independence's AOT stage 1 (§14.4); JS6T's re-estimate with its AOT verdicts (JSS58) | every row passing or in a design or n/a class | all of the above held together | under 1 |

**JS9, estimated**: 10-16 working days, the slices' sum (the survey's 10-18 at §15, JSS30 (c)'s 2-4 for the definitions' discipline
inside it: §11.6 built the cases to the shape from JS4 on, so JS9.1 generates what exists).

### 14.2 The build cost, measured (2026-12-11, 21:14-21:27 UTC)

On the Mac VM (aarch64), 4 CPUs (0-3), `GOMAXPROCS=4`, TamaGo's go1.27.1 with rt, js and lower in its build cache, jsi's forms at
b440065c4; every time from busybox's `/usr/bin/time -v` or `date +%s%N`. A throwaway prototype (not committed): jsi's printed module
(`bin/jsi build`'s) with its host and `run-batch`'s body as a library, and two kinds of program. **I**, the compiled interpreter at
first (the survey's §7): the runs' sources as Go strings, run by the machine linked in. **E**, the emitter's proxy: I, plus each
run's dialect (`jsi lower`) emitted as Go, a Go function a `js.func`, an op a call of a stand-in case of its arity and an abrupt
test, registers Go locals, statics package values, regions flattened (about 4.6 lines an op); the harness's 43 files in both modes
emitted once into a package of their own (214,316 lines: 6.5 s wall, 19.2 s of CPU, 2.42 GB peak). The sample: every 817th run of
the eval plan's test262 runs under `test/language` and `test/built-ins` (100 runs: 54 and 46; sloppy 43, strict 43, async 13,
module 1; 7 parse negatives), and every 81st for the shards of 200 and 1,000. Each build `go build -p 4 -buildvcs=false -trimpath`,
one after another, or four at once with `-p 1`. Every program's 100 verdicts equal `jsi run-batch`'s on the same runs.

| build | wall | CPU | peak RSS | binary | Go cache |
|---|---:|---:|---:|---:|---:|
| I, a program a run (link only) | 0.110 s (0.052 s a program four at once) | 0.155 s | 120 MB | 8.3 MB | +39 KB |
| E, a program a run (73 ops, 336 lines on average) | 0.217 s (0.094 s a program four at once) | 0.308 s | 205 MB | 23.9 MB | +110 KB |
| E, a shard of 10 / 50 / 100 runs | 0.27 / 0.49 / 0.79 s | 0.39 / 0.90 / 1.60 s | 203-284 MB | 24-26 MB | +63-66 KB a run |
| E, a shard of 200 (12,000-13,300 ops, no large function) | 1.10-1.26 s | 2.25-2.81 s | 310-451 MB | 27.9 MB | |
| E, a shard of 200 holding one function of 7,597 ops | 31.8 s | 50.4 s | 4.88 GB | 35.8 MB | |
| E, a shard of 200 or 1,000 holding one function of 24,988 ops | out of memory at 8 GiB (gc's register allocation) | | | | |
| E cut every 500 ops, registers in the frame's array: a shard of 200 | 1.41-1.58 s (6.78 s with the 24,988) | 3.5-4.1 s | 0.5-0.65 GB (1.83 GB) | 27.7 MB | |
| the same, the 24,988-op file alone | 10.5 s | 35 s | 2.70 GB | 35.2 MB | |

About 0.19 ms of CPU an op with registers as locals, 0.29 ms in the frame's array, 0.85 ms an op of a function over 500 ops cut
into pieces (gc's SSA is superlinear in a function's values). A run costs the same however it is built: a shard of 100 runs in
one process in 1.61 s (16 ms a run, 68 MB), one process a run 1.70 s, `jsi run-batch` 1.61 s; the eval check: 12.6 ms of jsi a run,
500 s of wall for 83,355 runs.

**The corpus**, lowered whole (`jsi lower --batch` over the eval plan's 83,328 test262 runs, four processes, 8 s): 74,844 units
(8,484 parse negatives have none; 39,053 files have a run that is not one), 235,963 functions, 7,227,250 ops. Ops a unit: median
50, 99th percentile 419, 99.9th 7,615, the largest 49,970; the largest function a unit: median 34, 99th percentile 341, the largest
24,988. 361 units hold a function over 500 ops, and 2,052,405 ops (28%): `language/identifiers`' start- and part-unicode files,
RegExp's generated property escapes, the shift operators' tables. **By shape** (a function's ops, operands, results and regions,
its attributes and locations left out): 24,097 shapes of 235,963 functions (10%), 1,844,624 ops (26%); over 500 ops, 178 shapes
(668,711 ops) of 421 functions.

**Projected** for the whole record (74,844 runs built and run) on this host:

| unit of build | build on 4 cores | runs | 4 cores | 8 cores | Go cache |
|---|---|---:|---:|---:|---:|
| a program a file (39,053) | 39,053 x 0.094 s = 61 min, the 361 large units about 10 min more | 5.3 min | 75-80 min | about 40 min | about 4.3 GB |
| shards of 100-200 runs, the large units in shards of their own, cut | 74,483 units x 16 ms = 1,190 s of CPU, 5-6 min; the large 1,740 s of CPU, 8-10 min | 5.3 min | 20-25 min | 12-14 min | about 4.9 GB |
| by shape, slices of runs | 1.18 M ops x 0.19 ms + 0.67 M x 0.85 ms = about 800 s of CPU, 4-5 min | 5.3 min | 10-12 min | 6-7 min | about 1.3 GB |

The projections take the proxy's volume (about 4.6 lines an op); js2g's code, with its regions as function literals and its
statics, may be two to three times larger, which scales the shard and shape rows and leaves the program row (link-bound) about as
it is. A program a file is ruled out by its link alone: 39,053 links of a 24 MB executable. The shapes save three quarters of the
compile and most of the cache.

### 14.3 Decided here (design choices, each argued)

- **The staged definitions are the cases that exist** (JSS30 (c)). Every op of the table (125) has its case in rt's `ops_*.ae` (125
  `op_NAME`, 76 `make_static_NAME`: the other 49 have no statics), held to §11.6's shape by `arbace.js.cases` since JS4.2b: its
  parameters the agent, the frame, its statics, its operands and its regions, nothing else reached: F1 (a)'s `defnode` written
  as a Go function: one text the two halves read. JS9.1 makes both halves generated from it, in the way of F7.3's
  `CompilerNodes.ae` (`test/c2j/gen_nodes.ae`, `bin/generated-check`): `arbace.js.cases gen` writes `rt/nodes.ae` (the interpreter's
  half: a builder a signature, `nodes[ir.Binary] = v2(make_static_binary, op_binary)`) and `rt/aot_cases.ae` (the emitter's half: an
  exported entry a case and a static maker, with its signature's kind as data js2g reads); `check` makes them again and compares.
  The first generated `nodes.ae` must equal the hand-written one as forms, so the machine is unchanged and the eval record cannot
  move: no case's text is touched. Rejected: definitions in Arbace (`defnode` forms from which the Go is printed: the cases are
  already Go forms, checked, and a second text would be a second semantics); a hand-written emitter's table (what F7 removed).
- **What js2g emits a function**: `func F_KEY_SYM(ag *rt.Agent, f *rt.Frame) rt.Ctl`, the machine's frame unchanged (slots, cells,
  captures, `this`, the arguments, the records: the frame is the dialect's state, and a compiled function and the machine must call
  each other); the registers Go locals, an op the call of its case's entry with its operands, its statics (`*static_NAME`, made once
  at attach from the op's attributes, an array indexed by the op's number) and its regions; a region a Go function literal of the
  machine's `Region` type, so the case runs it as the machine's node does; the throw test after every `:throws` op (`if
  ag.Abrupt() { return rt.CtlThrow }`); `Ctl` returned as the machine's node returns it (break, continue, return, tail call,
  throw). A function of more than 500 ops is cut into Go functions of at most 500, its registers in the frame's array: measured,
  one Go function of 7,597 values takes 31.8 s and 4.9 GB, one of 24,988 exhausts 8 GiB, cut they take 10.5 s and 2.7 GB (§14.2).
  The cases are called, not inlined (JSS60): the emitter's gain at JS9 is the dispatch and the register traffic the machine's
  closures pay, not a second copy of each case's body.
- **Where js2g lives**: Go forms in jsi (`go/arbace/js/aot`), run by `jsi js2g`, writing Go source that TamaGo's go builds, as lower
  is (JSS31 (a)) and as wai's w2g and mliri's m2g are: no stage-0 process meets 7.2 million ops, and the Go is the build's
  intermediate, never committed. Rejected: js2g in Arbace writing Go forms printed by repr/go (Clojure's c2j route): the forms of
  every test's Go through repr/go's printer would cost more than the build.
- **`eval` and `new Function` in an AOT program**: the machine is linked in (the survey's §7): a unit made at run time (an eval's
  code, a `Function` body, `$262.evalScript`, a realm's scripts) is lowered and run by the machine, as at eval; its functions are
  counted apart (`interp-dynamic`) and allowed. A unit whose text was known at build (the test, its harness files, its module
  graph's files and fixtures) must run attached: its functions entered on the machine are `interp-static`, which the AOT rule
  refuses. The registry is keyed by the unit's key (the text's digest, the goal, the strictness), so an eval's code never matches
  a static unit (its goal is eval's).
- **Generators and async functions at AOT**: the same coroutine (§11.4.4). `js.generator-start`'s case starts the body on
  `iter.Pull`'s coroutine whether the body is the machine's nodes or a compiled Go function: the body is a `Region` either way,
  `js.yield` and `js.await` switch with the frame left on the heap, and nothing is split into a state machine (§11.4.4's rejected
  regenerator's way). The suspended coroutines are released at a run's end as at eval.
- **The unit of build**: shards of runs first (JS9.3: K = 100-200, two builds at once; 20-25 minutes for the record on 4 cores),
  then shapes (JS9.4: 10-12 minutes, a quarter of the compile and of the cache), if JSS59 rules (a). A program a file is ruled out
  by its links (75-80 minutes). A both-mode file's two runs are two units (their dialects differ) in one shard.
- **The record and its judge**: `test/js/check-aot.edn`, one row a run with the eval record's IDs (§11.7.3's format, the reader
  `:asm-rows`), RESULT and REASON as at eval; `arbace.js.check aot` judges each outcome by the run's own metadata exactly as `eval`
  does (one judge, the same code), then the AOT rule: `interp-static` above 0 is a failure, REASON `interpreted: N functions of
  UNIT`. A parse negative has no program: js2g's front end is the eval level's, it rejects the text, and the row is judged by that
  rejection, as at eval (8,484 rows; the AOT pipeline's first stage is the reading). Classes `test/js/divergences-aot.edn`
  (goi's format): eval's `:na` classes carried over by their IDs (`:caller-extension`, QuickJS's four), any AOT-only class with its
  decision. The record must equal the eval record's verdicts case for case: `bin/jsi check --aot` lists every ID whose AOT result
  differs from `check-eval.edn`'s (none at the exit).
- **The controls** (`test/js/controls-aot.txt`, wai's format): every eval control run by the AOT programs (the judge is shared,
  so each must fail as at eval); `as-interpreted` (WAS's: a run's program with `rt.AOTDisable` set, so it passes on the machine,
  must be refused); `stale-shape` (a registry entry for a unit whose text differs by one character: refused at attach, run on the
  machine, must be refused); `wrong-case` (a program whose `js.binary` entry is `js.set`'s: its run must fail its own verdict);
  and `_check/` lines (the same subjects attached, which must pass).
- **The caches**: the programs are removed after their runs (24-50 MB each); the Go cache of the build is a directory of its own
  (`.tmp/jsi/aot/gocache`, rt, js and lower kept, the shards' packages trimmed after the run: 4.9 GB by shards, 1.3 GB by shape),
  so the AOT check never grows the gate's Go cache.

### 14.4 The cell and the independence fact

On the row branch (doc/js/ROW.md §1; main's at JS12), `[:js :aot]` keeps the source JS9 leaves it, with `:until "JS9"` removed at
JS9.6: `bin/jsi check --aot` (test262 at AOT, js2g's Go built by TamaGo's go, the same verdicts as eval case for case, a run that
entered a function of a unit known at build on the machine no pass), unit "runs", reader `:asm-rows :class-of :reason`, file
`test/js/check-aot.edn`, classes `test/js/divergences-aot.edn` with `:kind-map {:pending :deferred}` as eval's; a second source
`:role :beside`, the single executable's samples (`test/js/programs-results.edn`, unit "programs") when JS9.5 lands. The cell's
completeness is the eval cell's (the same rows, the same n/a classes) when every row agrees; it moves the row's completeness from
75.0 to 100 and maturity's "four cells recorded" from 75 to 100. `test/crops/independence.edn`'s `:aot` becomes:

    {:score 1 :tool "js2g (go/arbace/js/aot, run by jsi js2g) and TamaGo's go; bin/jsi check --aot" :host []
     :why "Arbace's own compiler from the js dialect to Go, its cases rt's own (the staged definitions, JSS30 (c)), built by the
           seed's toolchain alone; the runs judged by test262's own metadata and asserts, as at eval; no engine, no tool"
     :evidence ["bin/lib/jsi/aot.bash: jsi js2g, then TamaGo's go build of the shard's program"
                "bin/lib/jsi/aot.bash: arbace_tool -m arbace.js.check aot"]
     :steps []}

Its `:steps` (and the other four stages') name JS12's steps (§14.7), until when crops-score prints them UNVERIFIED as today.

### 14.5 The check's wall and its essential subset

From §14.2 on this host: the whole record by shards about 20-25 minutes on 4 cores and 12-14 on 8; by shape about 10-12 and 6-7;
the peak a build of a shard of 200 (0.3-0.65 GB) or of a large unit cut (2.7 GB), two at once at most. MEASURED at JS9.3 (the
review's whole run, 2026-12-12, 4 cores; "As built: JS9.3"): by shards 50 minutes (3,005 s), the builds most of it, and a build's
peak 5.55 GiB (a 50,000-op unit cut into methods), two at once: so the step declares 12.5 GiB (`:mem-gib`: the two builds' 11.1
GiB with 10% above it), and is not heavy by the gate's rule (its largest process under 8 GiB); by shape (JS9.4) to be measured
again. The eval check beside it: 500 s on 4 cores. The **essential subset** (`test/js/essential-aot.txt`,
JS4.6's rule over the AOT record: about 1,014 IDs, the eval subset's): its units in about six shards of 200 (about 1.2 s each),
the harness's packages from the cache (built once: 6.5 s and 2.42 GB as one package, so JS9.3 builds one package a harness file,
each a fraction of that), its runs about 17 s of CPU: about one minute cold and under 3 GiB, the crops tier's bound (JS12).

### 14.6 Questions for the user

- **JSS58 The order of JS6T and JS9** (JSS35 (b) placed JS6T between JS6 and JS9). (a) Keep that order: JS6T, then JS9; (b) JS9
  first, then JS6T with its AOT verdicts, both before the milestone's tag; (c) JS9 first, the tag with Temporal's files still
  `:pending` (stated in the tag's record), JS6T after the tag. *Recommended: (b)* if the tag can wait for both, else (c).
  What bears on it, measured and estimated here: JS9 is 10-16 working days (§14.1) and JS6T 10-16 (JS6.5's re-estimate, §13);
  JS9's work is independent of Temporal's (the AOT check runs whatever the plan holds), so under (b) Temporal's rows enter the AOT
  record with no slice of their own when JS6T lands: its 4,627 files are about 12% of the 39,053 files built, about 1-3 more
  minutes of the AOT check (§14.2's rates), and JS6T's exit asks its rows to agree at both levels. Under (a) the AOT cell, 25 of
  the row's completeness, waits for JS6T; under (c) the tag's completeness is the same as (b)'s on the recorded rows, with
  Temporal's 4,627 files neither recorded nor classed.
- **JSS59 The unit of an AOT build** (§14.2, §14.3). (a) Shards of runs at JS9.3, then shapes at JS9.4 (WAS50 (a)'s way): the
  record in about 10-12 minutes on 4 cores, 1.3 GB of Go cache; (b) shards of runs only: 20-25 minutes, 4.9 GB, JS9.4 dropped (2-3
  days less); (c) a program a file, the survey's §7 as first written: 75-80 minutes, 39,053 links. *Recommended: (a)*: the whole
  record fits a night's crop share without a rotation, and the cache stays small. Blocks JS9.4.
- **JSS60 Inlining the cases** (§11.6's full emitter: a case's Go forms inlined at each op, its statics as constants, its regions
  as the region's code). (a) Call the cases at JS9 (§14.3), inlining a later speed slice measured against the called form; (b)
  inline at JS9, the emitted code compiled inside rt (m2g's way: rt is rebuilt with each program's file, measured at 1.17 s of
  wall and 2.93 s of CPU a build), the cases' Go forms read as data by `arbace.js.cases`; (c) never. *Recommended: (a)*: the
  called form already removes the machine's dispatch, keeps one copy of every case, and builds 2-3 times less Go; (b) is the
  route to speed once a measure asks for it. Blocks nothing.
- **JSS61 The single executable** (JSS21 (a); JS9.5). REAP7's `bin/arbace-go --build-program` with a `js/` directory changes
  `bin/arbace-go` and `bin/lib/program.bash`, which `gate_key` hashes: a key window (two Go-hosted builds, about 3-4 hours), which
  §11.9 rules out for the crop's line. (a) At the next key window: `--build-program` with `js/` and mixed programs (an Arbace
  namespace calling a JS module); (b) now on the crop's side, `bin/jsi program DIR` (a JavaScript or TypeScript program built by
  js2g into one static executable with rt alone, no Arbace runtime, no key), REAP7's `js/` at a key window later; (c) out of JS9,
  at JS11 with the Bun layer. *Recommended: (b)*: the AOT pipeline's user-facing end without a key move; the mixed programs wait
  for a window as every runtime change does. Blocks JS9.5.
- **JSS62 The AOT check in the gate** (JS12's fragment, §14.7). (a) The whole record nightly in the crop's chain (10-12 minutes by
  shape on 4 cores, estimated; by shards 50, measured at JS9.3; 12.5 GiB, §14.5), the essential subset in the crops tier; (b)
  GT8.4's rotation, a seventh a night (2-4 minutes), the
  whole weekly; (c) weekly only. *Recommended: (a)* if JSS59 (a), else (b): a JavaScript crop share (JSS25 (a), about 35 minutes
  nightly) holds eval's 8-9 minutes and AOT's 10-12 whole. Blocks nothing before JS12.

JSS58 blocks the order of JS9 and JS6T, not JS9.1-JS9.3, which neither order changes; JSS59 blocks JS9.4, JSS61 JS9.5.

**Ruled** (the user, 2026-12-12, about 06:40 UTC, through main): **JSS58**: settled by events: JS6T.1-JS6T.4 landed before JS9
(main's order of 12-11's night), and Temporal's 9,250 rows passed at AOT from JS9.3 with no slice of their own. **JSS59 (a)**:
shards of runs at JS9.3, as built, then shapes at JS9.4. **JSS60 (a)**: the cases called at JS9, as built; inlining is a later
speed slice measured against the called form. **JSS61 (b)**: `bin/jsi program DIR` now on the crop's side (JS9.5); REAP7's
`--build-program` with `js/` and mixed programs at a key window. **JSS62 (a)**, with §14.5's measured figures: the whole AOT
record nightly in the crop's chain and its essential subset in the crops tier (JS12's fragment).

### 14.7 JS12's fragment as JS9 leaves it

A plan, no file: `test/gate/crops/js.edn` is JS12's (GT9's form, as `mlir.edn` and `wasm.edn`), spliced by `gate.crops splice`.
Every step on `[:stage0 :go]` (jsi and the programs built by TamaGo's go, the judges on stage 0; no engine), `:never-loads
[arbace.j2g]`, the pins `test/js/corpora.edn` (and `test/js/ucd.edn` for the UCD step), its inputs the groups `:js` (bin/repr-js,
bin/lib/repr-js/, arbace/repr/js*, test/js/) and `:jsi` (bin/jsi, bin/lib/jsi/, arbace/js/, go/arbace/js*, go/arbace/jsi*).
`gate.crops check` requires of a new crop's step a `:mem-gib` (GTS216), an essential check at most 3 GiB, not heavy and with
`:essential-when-changed :js` (the crops tier), and a negative control file among its inputs, or `{:waived "WHY"}`, per check
(GTS218). MEASURED on the Mac VM (aarch64), 4 CPUs, 2026-12-11, 21:30-21:49 UTC, at this commit's parent's code (b440065c4),
each command alone under busybox's `time -v` (wall, peak RSS of the largest process), jsi already built; `:mem-gib` the peak
rounded up to the next half GiB with at least 10% above it:

| step | phase | command | wall | peak | `:mem-gib` | controls |
|---|---|---|---:|---:|---:|---|
| `js-essential` | essential, crops tier | `bin/jsi check --essential` (1,004 runs), and from JS9 `bin/jsi check --aot --essential` | 10.2 s (the AOT part about 1 min, §14.5) | 0.60 GB (the AOT part under 3 GiB) | 1 (3 with the AOT part, until measured) | `test/js/controls-eval.txt`, `controls-aot.txt` |
| `jsi-selfcheck` | full (nightly), chain `js-full` | `bin/jsi selfcheck` (10,995 cases, 452 controls) | 263 s | 0.97 GB | 1.5 | `test/js/controls-selfcheck.txt` |
| `jsi-lower` | full | `bin/jsi lower-check` | 115 s | 1.61 GB | 2 | `test/js/controls-lower.txt`, `controls-cases.txt` |
| `jsi-check` | full | `bin/jsi check` (83,364 rows) | 468 s | 2.95 GB | 3.5 | `test/js/controls-eval.txt` |
| `jsi-aot` | full | `bin/jsi check --aot` (JS9) | 50 min by shards (3,005 s, measured at JS9.3); by shape 10-12 estimated (§14.2) | 5.55 GiB a build (a large unit cut), two at once | 12.5 (two builds at once, 11.1 GiB, with 10% above; §14.5) | `test/js/controls-aot.txt` |
| `js-read` | full | `bin/repr-js check` (99,056 cases) | 195 s | 1.38 GB | 1.5 | `test/js/controls-read.txt`, `controls-print.txt` |
| `js-ts` | full | `bin/repr-js check typescript` (14,503 units) | 71 s | 1.19 GB | 1.5 | the same two files (its controls held: 12) |
| `jsi-ucd` | weekly | `bin/jsi ucd check` | 4.3 s | 0.93 GB | 1 | `{:waived "its control is built in: the tables with U+00C0's decomposition changed must fail NormalizationTest"}`, or the control made a file at JS12 |
| `js-page` | full | `bin/repr-js check page` | not measured here | | | the page's digests (`expected.sha256`) |
| `jsi-page` | full (nightly), chain `js-full` | `bin/jsi page --check` (5 rows, 18 controls), `bin/jsi page --samples` (27 rows: 22 `:recorded`, 5 classed; 6 controls), `bin/jsi wasm --check` (112 rows with `engine/scene`; 8 and 4 controls): JS7.8, MEASURED as below | 3.7 + 44.0 + 149.1 = 196.8 s | 1.21 GB (the samples' check) | 1.5 | `test/js/controls-page.txt`, `controls-samples.txt`, `controls-wasm.txt`, `controls-engine.txt` |
| `jsi-shim` | full (nightly), chain `js-full` | `bin/jsi shim --check` (49 rows, 111 controls since js-shim-cure-1222; 45 and 12 when measured): JS7.8 | 11.7 s | 0.42 GB | 0.5 | `test/js/controls-shim.txt`, `test/wasm/controls-js.txt` |
| `jsi-page-essential` | essential, crops tier | `bin/jsi page --check --essential` (`test/js/essential-page.txt`: page/scene with its 9 controls, js/hello with its 3): JS7.8 | 6.1 s | 1.87 GB | 2 | `test/js/controls-page.txt`, `controls-shim.txt`, `test/wasm/controls-js.txt` (the lines whose subject is listed) |
| `js-reap-rows` | essential beside `reap` | `bin/repr-js reap-rows --check` (the row branch's: not on this branch, exit 2 here) | | | | `test/js/controls-reap-rows.edn` (the row branch's) |

The three `jsi-*` page rows: MEASURED on the Mac VM (aarch64; 8 CPUs, `GOMAXPROCS=4`, beside three other agents' work, so upper
bounds), 2026-12-12, 11:51-11:55 UTC, at JS7.8's code (cc69adf2c), each command alone under busybox's `time -v` (wall, peak RSS of
the largest process), jsi, jsi.wasm, the shim's driver and its Go programs already built (the runs' builds cached by key); `:mem-gib`
the peak rounded up to the next half GiB with at least 10% above it. The essential step fits the crops tier (under 3 GiB, about a
minute); the nightly chain `js-full` gains about 3.5 minutes, the wasm check most of it (jsi.wasm's page of 111 runs on wai, 2 min).

The nightly chain `js-full`, one after another: about 19 minutes today on 4 cores (263 + 115 + 468 + 195 + 71 s), with `jsi-aot`
about 29-31 minutes by shape (JSS62 (a)), within the crop share JSS25 (a) gives (about 35 minutes nightly); on 8 cores about
half. By shards (JS9.3, measured) `jsi-aot` alone is 50 minutes: the chain about 69, past the share, so a whole nightly AOT
record waits for the build by shape (JSS59 (a)), else GT8.4's rotation (JSS62 (b)). The records are host-free already (IDs and
outcomes, no path: `check-eval.edn`'s rows, `check-lower.edn`'s census); the
AOT record keeps them so (the programs' paths never enter a row). The four facts crops-score calls "unverified" (read, eval,
print, judge) become verified when their stages' `:steps` name `js-essential`, `js-read`, `jsi-check` and `jsi-selfcheck`, and
the AOT stage's `jsi-aot`.

**As built: JS9.1** (queue 663, 2026-12-12; 1e006be50). rt's staged definitions generated (JSS30 (c)): `arbace.js.cases gen`
(`bin/jsi cases gen|check`, `make jsi-cases-gen`) writes, from the table and the 125 cases, `rt/nodes.ae`, the interpreter's half
(each case wrapped by the builder its signature names: the families v, w, e, c, r, vr, vt and vc, and `n` without statics;
`js.await` and `js.private-accessor-add` overridden as data), and `rt/aot_cases.ae`, the emitter's (`AOTCase_KEY` with the case's
own parameters, `AOTStatic_KEY` its statics' maker, `AOTStaticT_KEY` their type, and `AOTCases`, each case's kind as data:
operands, variadic, results, control, regions, repeat, test, clear). The generated `nodes.ae` replaced the hand-written table and
equals it as forms (its printed Go equal to the old but the section comments, which the generator does not write); `gen-check`
compares both files with the committed ones as data (forms and every `:tag` and `:alias` in order), and `lower-check` runs it with
`test/js/controls-gen.txt`'s 8 lines (a node dropped, a case's parameters reordered, an entry for no case, a maker missing: each
must fail it; a `_check/` line). No case body changed; the eval record's rows equal before and after.

**As built: JS9.2** (2026-12-12; 7196ae9b8). js2g (`go/arbace/js/aot`, `jsi js2g`): a unit's js.funcs become methods of the unit's
struct of rt's own `Region` type, not §14.3's `func F_KEY_SYM(ag, f) Ctl`: the attach sets `FuncCode.body` and nothing else, so
calls, generators' coroutines and frames stay the machine's. Each op is its `AOTCase_` call with its operands, its statics (a
slice a case in the unit's struct, made at attach from the live unit's ops in `rt.AOTWalk`'s order) and its regions (function
literals), the throw test and the control as the builders make them; the registers are Go locals, or past 500 ops the frame's
`f.Regs`, each region a method and a block cut into methods of at most 500 ops. Units register at init by `rt.AOTUnitKey` with
their shape (`AOTWalk`'s hash of every function's register count and every op's code, results, operands, regions and blocks'
arguments; attributes are read at attach, never compiled in); `rt.NewUnitCode` attaches a registered unit whose shape matches,
else the machine runs it, counted: interp-static for a file's unit (a unit the host made from a file and js2g did not register
counts too, so a key computed differently fails), interp-dynamic for eval's and Function's. machine.ae's four edits are inert when
no unit is registered, as in jsi itself: `Machine.aot`, `UnitCode.aotInfo`, NewUnitCode's attach as its last step (before any
closure of the unit's functions exists), `Body()` counting the machine's entries; run.ae's outcome line has the AOT fields only in
an AOT program (`--aot-disable` runs one as interpreted). `bin/jsi aot-own` (`make jsi-aot-own`): jsi's 10 own run cases and
QuickJS's four at AOT, none on the machine, with its controls: as-interpreted; wrong-case (`js.binary` calling `js.delete`'s case,
the one of js.binary's signature: js.set's does not compile in its place); stale-shape (`0;` appended, registered under the
original's key: a text one `;` longer lowers to the same shape, and such a unit is rightly attached).

**As built: JS9.3** (2026-12-12; d53ec9c35). `bin/jsi check --aot` (`bin/lib/jsi/aot.bash`, `make jsi-check-aot`) runs the eval
level's plan in 680 shards of at most 150 runs and 30,000 ops (`jsi js2g --count`; by count alone go ran out of 8 GiB on RegExp's
generated property-escape files and the identifiers' start-unicode files), two built at a time and removed after their runs, the
harness files compiled once into packages of their own, Go's cache `.tmp/jsi/aot/gocache` warmed once and swept of the shards'
packages every eighth shard (unswept it grew 25 MB a shard, about 16 GB a check); `arbace.js.check aot` judges each run as eval
does, then the AOT rule ("interpreted: N functions of UNIT"). `test/js/check-aot.edn`: 92,614 rows (92,604 runs: 84,120 with
units, 8,484 parse negatives judged by the front end's rejection; the 10 own cases), 92,587 pass, the 27 others in eval's classes,
which `test/js/divergences-aot.edn` carries by ID (all seven, `:js6t` and `:quickjs-front-matter` too, since the AOT record holds
their rows); no row differs from `check-eval.edn`'s; interp-static 0 in every run; interp-dynamic 1,055,375 functions in 2,528
runs (eval's code, Function's bodies, `$262.evalScript`'s); `test/js/controls-aot.txt`'s 58 controls held (eval's 52,
as-interpreted on two test262 runs, aot-own's four). A shard of parse negatives alone registers no unit, so its outcome lines lack
the AOT fields, which the judge reads as 0 (no function runs). A QuickJS unit's name is its absolute path, so a QuickJS row
failing the AOT rule would put a host path in its reason (none does; JS9.4 names units from their corpus' root). MEASURED on the
Mac VM (aarch64), 4 CPUs, under busybox's `time -v`, the review's `--record` run at d53ec9c35 (05:41 UTC; the record rewritten
unchanged): 3,005 s wall (357% CPU), the programs' runs 1,185 s summed (12.8 ms a run), a build's peak 5.55 GiB (a 50,000-op unit
cut into methods), a run's 0.27 GB, 566 MiB of disk beside the start, Go's cache 217 MiB after. So §14.2's and §14.5's 20-25
minutes by shards are 50, the builds most of it, and §14.7's `jsi-aot` row is 50 minutes and two builds of up to 5.55 GiB at
once: building by shape (JS9.4, JSS59 (a)) is the remedy the numbers point at, and JSS62's costs are to be measured again after
it. The review's rerun at d53ec9c35 on 4 cores (04:34-05:41 UTC): `bin/jsi cases check` (8 controls held), `aot-own` (14 rows, 4
controls), the selfcheck (11,628 cases, 491 controls; 325 s), the eval check (the record unchanged; 553 s), essential (11 s),
lower-check (unchanged; 121 s), then `check --aot --record`, every step leaving the tree clean. Left of JS9: JS9.4 (JSS59), JS9.5
(JSS61), JS9.6.

**As built: JS9.4** (2026-12-12; 7c08a77df). A function's Go is its shape's (JSS59 (a)): `rt.AOTFuncShape` keys its ops, operands,
results and regions with every `:bool` and `:keyword` attribute of the op table and js.binary's and js.unary's `:op` (SHA-256's
first 16 bytes, `AOTShapeVersion` 1); js.func's own attributes are out (no case reads them; the machine's FuncCode reads them from
the op). §14.3 asked for each attribute argued; the key takes them all instead, the safe superset (an attribute that may choose a
path is in the key), and the census over the whole plan (84,324 units, 261,789 functions, 8.29 M ops) prices it: 42,271 distinct
shapes (2.95 M ops), 55,144 with js.func's attributes, 26,241 with no attribute. The next lever on the build's cost is a later key
version without the attributes no case's Go branches on (measured per case from aot_cases.ae; `strict` alone is about 14,000
shapes). js2g writes a program's units' table (key, the unit's name relative to its corpus' root, so no QuickJS row's reason can
hold a host path, and its shapes' keys) and each shape once, in packages of at most 12,000 emitted ops; a frame-mode block's runs
of repeated ops (a constant stride of registers and statics) are one loop (the heaviest slice's build 1,171 s of CPU before, 307
after), and a register a chunk alone uses is that chunk's local. Attach finds the unit, then each function's shape; any miss
leaves the unit on the machine. `bin/jsi check --aot` runs 19 slices of 5,000 runs, one build at a time beside the runs (60,046
shapes written: a slice writes its own): MEASURED on the Mac VM beside other agents' checks (upper bounds), 1,380 s on 8 cores
(JS9.3: 3,005 on 4), 1,442 s pinned to 4; a build's peak 2.2 GiB (JS9.3's shards 5.55, 6.75 at JS7.3), the whole check's process
tree 5.58 GiB (summed RSS sampled every 2 s: one build beside one slice's runs), 1.1 GiB of disk beside the start on 8 cores, 493
MiB on 4. So §14.7's `jsi-aot` row is 23 minutes on 8 cores and `:mem-gib 6.2` (1.1 x 5.58), not 12.5, and not heavy (no process
near 8 GiB), which answers JS7.3's correction. `test/js/check-aot.edn` held byte for byte in each of three whole runs (92,604
runs, interp-static 0, interp-dynamic 2,528 runs); no `--record`. Controls: two missing-shape lines (a unit built without shapes
must fail the AOT rule) and the shape pairs of `test/js/aot/shape/` (op and tail distinct only with the attributes, data equal); a
strict pair could not be built (`"use strict"` changes the ops themselves), so the strict pair became the tail pair.

**As built: JS9.5** (2026-12-12; 46090a5da). `bin/jsi program DIR [--out FILE]` (`bin/lib/jsi/program.bash`,
`make jsi-program DIR=...`): `DIR/program.edn`'s entry (`:entry "FILE"`, `:goal :script|:module`) and `DIR/js/`'s files,
TypeScript stripped by `bin/repr-js strip`, the units the entry reaches (its imports too) compiled by js2g and built with rt, the
machine and jsi's command into one static executable (about 9 MB), the sources embedded by go:embed and read by modHost through
`jsiReadFile` (the file on disk when nothing is embedded: jsi's other runs unchanged); `ProgramMain` runs the entry on test262's
host with `console.log`. A program whose entry does not parse does not build. `--check` (`make jsi-programs-check`):
`test/js/programs/`'s four samples (a script, a four-module graph, a generator with async functions and a timer, TypeScript), each
judged by its want.out, its status and no function of a known unit interpreted, against `test/js/programs-results.edn` (4 of 4,
`--record` once, then held), with `test/js/controls-programs.txt`'s 8 lines held (three samples against another's output, bad-js
not built, modules built, script and modules built without shapes failed by the AOT rule); about 5 s warm, a build 9 s cold. The
modHost change was checked by an AOT `--only` run over 1,791 module rows, all the record's.

**As built: JS9.6** (2026-12-12; 4587a2bab, 0f5d3b291). `test/js/essential-aot.txt`: JS4.6's rule over the AOT record and JS9.4's
run times, 1,037 IDs; JS6T.5 remade `essential-eval.txt` beside it by the same rule over eval's times, 1,037 IDs too, and the two
lists share 1,015 (each level's list made from its own times, as §14.5 has it). `bin/jsi check --aot --essential`
(`make jsi-check-aot-essential`): one slice, every control of `test/js/controls-aot.txt` (65 held), each row :pass and equal to
the record's: 72 s on 8 cores warm, 55 s on 4; at `go build -p 4` a cold run's process tree reached 3.2-3.7 GiB, over the crops
tier's 3 GiB, so 0f5d3b291 builds two packages at once: 40 s cold, 2.51 GiB, and `js-essential`'s AOT part is `:mem-gib 2.8`
(§14.7's "3 with the AOT part, until measured").

**As built: JS12's fragment, written** (queue 663, 2026-12-12; js12f-1212 at 1fe4d19f5, merged 965035271; not spliced).
`test/gate/crops/js.edn` is §14.7's plan with what landed after it: JS7.8's three page steps, JS9's whole AOT record nightly,
JS9.5's programs with JS11.3's guestbook and JS10's Bun steps; 15 steps, every one on `[:stage0 :go]` (jsi-ucd also `:jdk26u`),
`:never-loads [arbace.j2g]`, the pin `test/js/corpora.edn`, the inputs four groups (`:js`; `:jsi`; `:jsi-shim`, with wai's Go
forms, wasm/web, wasm/demo and test/wasm's JS files; `:jsi-bun`, with ci, crt and clib for bun:sqlite). The crops tier's chain
`js-essential`: `js-essential` (`bin/jsi check --essential`, then `bin/jsi check --aot --essential` under `GOMEMLIMIT=2GiB`,
main's ruling: three runs, 62.5, 53.5 and 33.7 s, two of them with Go's cache cold, the largest process a slice's build at most
1.33 GiB, `:mem-gib 1.5`), `jsi-page-essential` (2) and `jsi-bun-essential` (0.5); the nightly `js-full`: jsi-selfcheck,
jsi-lower, jsi-check, jsi-aot (6.5, the process tree's 5.58 GiB; not heavy), js-read, js-ts, js-page (measured here: 24.9 s, 0.77
GiB, `:mem-gib 1`), jsi-page, jsi-shim (in wai-js's place, main's ruling), jsi-programs (16.6 s, 0.78 GiB, 1) and jsi-bun; the
weekly jsi-ucd. Every check's controls file is among its inputs but js-page's and jsi-ucd's, built in and waived. `gate.crops
check` holds on a scratch splice with `:js` a new crop (a full share, `:crops` 13.5), and fails a copy with js-essential at 3.5
GiB or a missing controls file; the scratch plans put the three essential steps in the crops tier and wai-js in no plan. The
nightly chain is about 30 minutes on 4 cores, serial (jsi-aot's 6.5 GiB is over `:night-concurrent`'s 4 a step). JS12's splice
commit applies the two patches kept with the hand-back (wai-js out of `wasm.edn` and `steps.edn`; `:new-crops`, `:shares`,
`:crop-paths` and `:crop-pins` gain `:js`) and adds JS11.1's step, `bin/jsi bun check`, commented in the fragment until measured;
`bin/repr-js check wgsl` (JS7.6) and `bin/jsi idl check` (JS7.5) wait for a measured run, and `:subsumes` (the nightly steps
covering the essential ones) is JS12's choice. No key moved.

## 15. JS6T: Temporal (write-ahead)

**Write-ahead** (queue 663, 2026-12-11, before any of JS6T's code; its place before or after JS9 is JSS58's, §14.6): Temporal as
ECMA-262 has it at test262's pin (stage 4; `test/built-ins/Temporal`, `:pending` in `test/js/features.edn` by JSS35 (b)), without
ECMA-402 (JSS8 (a)): the ISO 8601 calendar alone, no locale, `toLocaleString` the `toString` forms as Date's are (§13's "As built:
JS6.4"). Its slices, each with what it adds, what it brings into the eval plan, its controls and its estimate; the census of what
the files need; the design decisions and the questions. The design around them is §11's (the values, the protocol, the cases'
shape, the records) and JS5.5's BigInt (`math/big`). Each slice lands as JS6's did, the seven keys unchanged.

### 15.1 What the files need (measured at the pin, 2026-12-11)

`test/built-ins/Temporal` holds 4,627 files, every one run in both modes (no flag): 10 also name `Intl.Era-monthcode` (stage 3,
out of scope: not recorded), so **4,617 files, 9,234 rows**; with `built-ins/Date/prototype/toTemporalInstant`'s 8 files (16
rows, held out of JS6.4's record as pending) **9,250 rows**. intl402's 2,066 Temporal files stay out with ECMA-402 (JSS8 (a)),
`staging/Temporal`'s 2 with staging (JSS56 (a)). By the counts of `grep` over the 4,627 files:

| need | files | what it takes |
|---|---:|---|
| the ISO 8601 calendar | all; `iso8601` named in 503; no other calendar's id in any file | ISO date arithmetic in the proleptic Gregorian calendar (the ISO date records, balancing, days from the epoch, week and day-of-year numbers), CalendarResolveFields with no era |
| a time zone: UTC | 694 (`"UTC"`) | GetNamedTimeZoneOffsetNanoseconds for UTC alone: 0 |
| a time zone: an offset | 214 (`"+01:00"`, `"-08"` ...) | offset time zones: parsed, normalized, a fixed offset |
| a named IANA zone | 2, both `America/Nonexistent` beside `Mars/Olympus_Mons` in `timezone-string-unknown.js` (a RangeError expected) | none: an unknown name is a RangeError; no zone data |
| BigInt nanoseconds | 1,218 use a BigInt literal or `BigInt` (all 934 of Instant and ZonedDateTime with a literal) | epoch nanoseconds as BigInt values at the API, JS5.5's `*BigInt` |
| ISO strings parsed | about 1,470 with a date, time or duration string (ZonedDateTime 333, PlainDate 232, PlainDateTime 214, Instant 186, PlainYearMonth 166, PlainTime 155, Duration 120, PlainMonthDay 48, Now 17) | Temporal's ISO 8601 and RFC 9557 grammar: dates with expanded years, times, offsets, the bracketed time zone and annotations (`[u-ca=iso8601]`, `[!...]`), durations |
| property bags | 993 name a field (`year:`, `monthCode:`, `hours:`, `days:` ...) | PrepareCalendarFields, ToTemporalTimeRecord, ToTemporalDurationRecord with their orders of reads |
| test262's helper | 1,494 include `temporalHelpers.js` (1,292 lines) | the harness file run as any other |
| the host's clock and zone | 67 name `Temporal.Now`: `Now`'s 66 and `PlainDateTime/prototype/with/calendar-temporal-object-throws.js` (three of `Now`'s values among its arguments) | the clock Date reads; the system time zone UTC in every check (JSS54 (b)) |

By directory (rows): ZonedDateTime 1,806, PlainDateTime 1,552, PlainDate 1,304, PlainYearMonth 1,022, PlainTime 986, Instant 934,
Duration 1,090, PlainMonthDay 398, Now 132, the namespace's own 10; Date's `toTemporalInstant` 16.

**Time zones**: the files need UTC and offset zones only; JS6.4's zone code (dtZone, its two own zones) is Date's LocalTZA, not
Temporal's, and serves only Now's identifier in `jsi run` (JSS63). No tzdata pin is needed for test262's built-ins; named zones
are intl402's (its Temporal files name them) and need IANA's tzdata, a fetch the user's word would allow (JSS63 (c)).

### 15.2 The slices

| slice | adds | brings into the eval plan | controls | estimate |
|---|---|---|---|---:|
| **JS6T.1** the foundations | the `Temporal` namespace and its `@@toStringTag`; the ISO date and time records and their arithmetic (ISODateToEpochDays, BalanceISODate, AddISODate, CompareISODate, the week and day-of-year numbers, DifferenceISODate), epoch nanoseconds (§15.4), the time records' rounding (RoundNumberToIncrement and the seven rounding modes), the options' getters (`overflow`, `disambiguation`, `offset`, `roundingMode`, `roundingIncrement`, `smallestUnit`, `largestUnit`, `fractionalSecondDigits`, `calendarName`, `timeZoneName`, `offset`) in their orders of reads; the ISO strings' parser (§15.4); the calendar `iso8601` (CalendarResolveFields, CalendarDateFromFields, the month codes); offset time zones and UTC; the plan's Temporal rows as `:skip` with the reason `JS6T: Temporal.TYPE` (the class `:js6t`, `:pending`), so the record holds all 9,250 from the first slice | the namespace's 10 rows; `temporalHelpers.js` evaluated as a harness file (test/harness holds no test of it at the pin) | own verdicts `test/js/jsi/temporal.txt` (the parser's accepted and rejected strings, the ISO arithmetic at the range's ends, each rounding mode at a tie, the options' read order) with about 6 controls | 3-4 |
| **JS6T.2** the plain types | Temporal.PlainDate, PlainTime, PlainDateTime, PlainYearMonth, PlainMonthDay: constructors, `from` (a string, a property bag, another Temporal object), `compare`, `with`, `add`, `subtract`, `until`, `since`, `round`, `equals`, `toString` (with its options), `toJSON`, `toLocaleString`, `valueOf`'s TypeError, the conversions among them | 5,262 rows (PlainDate 1,304, PlainDateTime 1,552, PlainTime 986, PlainYearMonth 1,022, PlainMonthDay 398) | a date's overflow `constrain` judged as `reject` (must fail); a property bag read in another order (must fail) | 3-4 |
| **JS6T.3** Duration | Temporal.Duration: the record's validity, balancing, `add`, `subtract`, `round` and `total` with `relativeTo` (a PlainDate or a ZonedDateTime: JS6T.4's for the latter, its rows aborting `JS6T: ZonedDateTime (JS6T.4)` until then), `toString`'s fractional seconds, `compare` | 1,090 rows | a duration balanced across days without `relativeTo` (must fail); a rounding increment's tie the other way (must fail) | 2-3 |
| **JS6T.4** Instant, ZonedDateTime, Now | Temporal.Instant (epoch nanoseconds, its BigInt API, rounding, `toString` with a time zone), Temporal.ZonedDateTime over UTC and offset zones (GetPossibleEpochNanoseconds, the disambiguation and offset options, `startOfDay`, `withTimeZone`, `getTimeZoneTransition`: none for a fixed offset), Temporal.Now (the host's clock, the agent's zone), Date.prototype.toTemporalInstant | 2,888 rows (ZonedDateTime 1,806, Instant 934, Now 132, Date's 16) | an offset zone's offset applied with its sign reversed (must fail); `epochNanoseconds` rounded to milliseconds (must fail) | 2-4 |
| **JS6T.5** JS6T's exit | `Temporal` removed from `test/js/features.edn`'s `:pending` and the census's `pending-Temporal` rule; `:js6t` removed from `divergences-eval.edn`; the essential subset again by JS4.6's rule; `test/staging` revisited (JSS56 (a)); with JSS58 (b) the 9,250 rows at AOT too (§15.5); JS7's re-estimate | every row passing or in a design or n/a class | all of the above held together | under 1 |

**JS6T, estimated**: 10-16 working days (JS6.5's re-estimate), the slices' sum: the census confirms its scope (no calendar but
ISO's, no zone data, BigInt already built), and its size is the spec's: Temporal's abstract operations are about as many as
Date's, RegExp's and the typed arrays' together.

### 15.3 How the 4,627 files become rows

The census (`test/js/census.bash`) holds today every file of `built-ins/Temporal` out by its rule `pending-Temporal` (and the 8 of
`built-ins/Date`). JS6T.1 adds `built-ins/Temporal` to the plan's directories (`bin/lib/jsi/check.bash`'s list) and replaces the
plan's pending rule for Temporal with a skip rule by directory, `JS6T: Temporal.TYPE (JS6T.N)`, as JS6's `js6` rule was (§13.2):
the record holds the 9,250 rows from that slice on, each `:skip` in the class `:js6t` (`:pending`, matching `^JS6T: `) until its
slice turns it into a run; a run that reaches a later slice's type aborts with that slice's reason (`JS6T: ZonedDateTime
(JS6T.4)`). The 10 `Intl.Era-monthcode` files stay out by `:out-of-scope` (not recorded). At JS6T.5 the pending entry leaves
`features.edn` and the census's rule goes; the read and print levels already read and print all 4,627 (JS1).

### 15.4 Decided here (design choices, each argued)

- **Epoch nanoseconds**: a fixed 128-bit integer of rt's own (two words, `hi int64` and `lo uint64`, with add, subtract, multiply
  by a small integer, divide with Temporal's floor and rounding), since every value is within ±8.64 × 10^21 ns (73 bits); a
  `*BigInt` only at the API (`epochNanoseconds`, `fromEpochNanoseconds`). Rejected: `*big.Int` throughout (an allocation an
  operation in the arithmetic every type shares), float64 (53 bits: wrong past ±104 days in nanoseconds).
- **The ISO strings**: one parser of rt's own for Temporal's grammar (the date, time, offset, time zone and annotation
  productions of Temporal at the pin; RFC 9557's critical flag; expanded years; `-000000` rejected),
  separate from Date.parse's (§13.4), whose forms are not Temporal's; the parse returns a record ParseTemporal*String's callers
  pick from, as the spec's ParseISODateTime does.
- **The calendar**: `iso8601` alone, its operations direct functions (the pin has no Temporal.Calendar: custom calendars are gone);
  any other identifier a RangeError, as ECMA-262 without ECMA-402 requires (CanonicalizeCalendar over AvailableCalendars, which is
  `iso8601` alone).
- **Time zones**: AvailableNamedTimeZoneIdentifiers (implementation-defined) is `UTC` alone, offset zones by their
  identifiers; SystemTimeZoneIdentifier is UTC in every check (JSS54 (b)'s agent zone), and in `jsi run` as JSS63 rules.
- **`toLocaleString`**: the `toString` forms, as Date's toLocale*String at JS6.4 (no ECMA-402).

### 15.5 Its AOT verdicts (if JSS58 (b))

With JS9 first, JS6T's rows enter the AOT record as they enter the eval record: the AOT check runs the plan, so each slice's
runs are built and judged at AOT with no slice of their own, and JS6T.5's exit requires its rows to agree at both levels (the AOT
check's list of IDs whose result differs from eval's empty). Cost (§14.2): about 12% more files to build, 1-3 more minutes of the
AOT check by shape. Under JSS58 (a) JS9's exit covers them; under (c) they wait for JS6T after the tag.

### 15.6 Questions for the user

- **JSS63 Temporal's time zones** (§15.1). (a) UTC and offset zones only, no zone data: test262's built-ins need nothing more,
  and `jsi run`'s Temporal.Now.timeZoneId() is the host zone's current offset as an offset identifier (`+01:00`) unless it is
  UTC; (b) as (a), with `jsi run` reading the host's named zone through Go's `time` and the system's zoneinfo (not a pin: only
  `jsi run`, never a check); (c) every IANA zone from tzdata pinned by SHA-256 (a fetch, the user's word; intl402's Temporal files
  would need it, which JSS8 (a) leaves out). *Recommended: (b)*: JSS54 (b)'s rule carried over to Temporal. Date already takes
  the host's named zone in `jsi run` through Go's `time.Local` (rt's `dtHostZone`), so under (a) `new Date()` and `Temporal.Now`
  would name different zones in one run and disagree after the next transition. (b) costs named-zone offsets and disambiguation
  over Go's zone in JS6T.4, which no test262 file checks; there is no fetch, and every record stays host-free as under (a).
  Blocks only JS6T.4's Now in `jsi run`.
- **JSS64 test/staging at JS6T's exit** (JSS56 (a) put its revisit there). (a) Still out, revisited at JS12 with the row; (b)
  the 86 files outside `staging/sm` (by `find` at the pin, `staging/Temporal`'s 2 among them) recorded, classed where they
  need a proposal; (c) all 1,487 with a shim for SpiderMonkey's shell functions. *Recommended:
  (a)*: staging is test262's waiting room, nothing in it is ECMA-262's yet. Blocks only JS6T.5.

**Ruled** (the user, 2026-12-12, about 06:40 UTC, through main): **JSS63 (b)**: `jsi run`'s Temporal.Now takes the host's named
zone through Go's `time` and the system's zoneinfo, as Date does (JSS54 (b)'s rule), never in a check, whose zone stays UTC; no
fetch. **JSS64 (a)**: `test/staging` stays out, revisited at JS12 with the row.

**As built: JS6T.1** (queue 663, 2026-12-11; 20baebf2e). Temporal's namespace (rt/temporal.ae, its @@toStringTag; NewRealm calls
its installer `InstallTemporal`, realm.ae's one new line) and its foundations: the ISO date and time records' arithmetic
(`tpiso`), epoch nanoseconds as rt's own 128-bit integer `tpI128` (`tpnanos`; `*big.Int` only at the API and in a nudge's or
total's exact fraction, `big.Rat` for total's one rounding to a Number), the options' getters in their orders of reads with the
rounding modes (`tpoptions`), the ISO strings' parser (`tpparse`). The plan (`bin/lib/jsi/check.bash`) holds all 9,250 rows from
this slice: each type a later slice runs `:skip` with the reason `JS6T: Temporal.TYPE (JS6T.N)`, in the class `:js6t` (`:pending`,
`^JS6T: ` and a harness abort carrying it); arbace.js.check's milestones take `JS6T.N: `; the census's `pending-Temporal` rule
keeps out only what the plan does not hold, none. 83,347 pass (the namespace's 10 new), 9,240 skip, the 27 n/a. temporal.txt 320
cases; 9 controls and 4 checks (controls-selfcheck.txt's `tp-` lines); 11,314 cases, 465 controls.

**As built: JS6T.2** (2026-12-11; 0024dc3cb). PlainDate, PlainDateTime, PlainTime, PlainYearMonth and PlainMonthDay
(`lib_temporal_date`, `lib_temporal_time`; intrinsics.ae's enum gains each constructor and prototype), the calendar iso8601's
field resolution (`tpfields`), Duration's objects (`tpdur`: construction, fields, with, negated, abs, toString, toJSON), which
§15.2 put in JS6T.3 but the plain types' until and since return, and their differences rounded by RoundRelativeDuration without a
zone (`tpround`). 4,982 rows pass (PlainDate 1,174, PlainDateTime 1,448, PlainMonthDay 392, PlainTime 962, PlainYearMonth 1,006);
280 abort with a later slice's reason (`:js6t`: the conversions to ZonedDateTime, Duration's total). JS6T.1's parser read `"0230"`
as an ambiguous month-day: there is no February 30, so it is a time (temporal.txt's case replaced by two). temporal-plain.txt 171
cases; 6 controls, 4 checks; realm.txt's census 134 intrinsics; 11,486 cases, 475 controls.

**As built: JS6T.3** (2026-12-11; 104adf101). Duration's arithmetic (`tpdurarith`): add, subtract, round, total and compare,
relative to nothing, a PlainDate or a PlainDateTime, each nudge's progress an exact fraction and total's only rounding the one to
a Number; the time zone identifiers' parser (`tpzone`: UTC and offsets). 982 rows pass (Duration 958, the plain types' 24); 388
abort `:js6t`, 2,888 skip. temporal-duration.txt 43 cases; 4 controls, 3 checks; 11,529 cases, 482 controls.

**As built: JS6T.4** (2026-12-12; 0132c2437). Instant and ZonedDateTime over UTC and offset zones (`lib_temporal_zoned`):
InterpretISODateTimeOffset, GetEpochNanosecondsFor with CheckISODaysRange on the wall clock balanced by the offset (at the range's
ends offset `use` and `ignore` accept what `prefer` and `reject` refuse), AddZonedDateTime, and the zoned differences with
rounding and totals by NudgeToZonedTime (the time rounded within its day, a RangeError past the instants' range);
getTimeZoneTransition checks its direction and returns null (a fixed offset has no transition); a ZonedDateTime's calendar is
iso8601. Temporal.Now's SystemTimeZoneIdentifier is UTC in every check; in `jsi run` UTC and jsi's fixed zone give their
identifiers and a named host zone aborts `JS6T: Temporal.Now's host zone in jsi run (JSS63)` until JSS63 is ruled.
Date.prototype.toTemporalInstant is installed by Temporal's installer, no Date file changed (date.txt's method count 47 -> 48;
realm.txt 138 intrinsics). 3,276 rows pass (ZonedDateTime 1,806, Instant 934, Now 132, Duration's zoned relativeTo 132, the plain
types' 256 that take or make a ZonedDateTime, Date's 16): the eval level 92,614 rows, 92,587 pass, the 27 n/a of JS6.5
(caller-extension 23, QuickJS's four), no `:js6t` row, none of JS6.5's rows changed. temporal-zoned.txt 99 cases; 5 controls, 4
checks. JS6T's own verdicts: 633 cases worked from Temporal's text, 24 controls and 15 checks; 11,628 cases, 491 controls. The
essential subset by JS4.6's rule 1,036 IDs (22 new). The review's rerun on 4 cores held it all: the selfcheck under UTC and under
TZ=Asia/Kolkata, 326 and 325 s (278 s at JS6.5); the eval level under UTC and under TZ=America/Los_Angeles, the record unchanged,
543 and 546 s (473 s at JS6.5); essential 11 s; lower-check 116 s, unchanged; the census 92,578 rows, 0 stray, 0 missing. A plain
`jsi run` on a host whose zone is UTC stops at Now's zone too (its host zone is Go's `time.Local`, whatever its name);
`jsi run --zone utc` gives `UTC`. By the clock JS6T.1-JS6T.4 took from 21:53 on 12-11 (the branch's checkout) to 00:20 on 12-12
(its last commit), against §15.2's 10-15 days; JS6T.5 stays under 1. Left: JS6T.5 (with JSS64) and Now's named host zone in
`jsi run` (JSS63: (b) a named-zone kind over Go's `time.Local` behind `tpZoneOffset` and `tpEpochFor`, its offsets, its 0, 1 or 2
candidates at a transition, the disambiguation and the transitions' search, about 300-400 lines and 30 cases on a fixed zone; (a)
about 10 lines, the host zone's current offset as an offset identifier).

**As built: Temporal.Now's named host zone** (2026-12-12; cd612d066; JSS63 (b)). A named-zone kind behind GetOffsetNanosecondsFor
(rt/tpnowzone.ae; `tpZoneOffset` now takes the instant): its offset at an instant and its next and previous transitions, over Go's
time.Location for the host's zone (time.Local, the zone Date's dtHostZone reads) and over Date's rule zone's own arithmetic for
the selfcheck's Arbace/Rule. SystemTimeZoneIdentifier is the agent's zone: UTC in every check, `+05:30` for jsi's fixed zone,
Arbace/Rule, and in `jsi run` the host's IANA name (TZ, or /etc/localtime's link target after "zoneinfo/"; UTC for UTC's names; a
host zone with no such name falls back to its current offset as an offset zone). A named zone is available
(GetAvailableNamedTimeZoneIdentifier) only to the agent whose zone it is, in any ASCII case, beside UTC; every other name keeps
its RangeError, so a check (UTC) sees what JS6T.4 built and no record moved. Over it, as Temporal's text has them:
GetPossibleEpochNanoseconds' 0, 1 or 2 candidates (the offsets a day either side; CheckISODaysRange on the wall clock),
DisambiguatePossibleEpochNanoseconds (the gap moved by its length, back for earlier, forward for compatible and later; reject's
RangeError), InterpretISODateTimeOffset matching a candidate, the disambiguation option now read through from, with and
PlainDateTime.prototype.toZonedDateTime, GetStartOfDay in a gap (the next transition), getTimeZoneTransition by the zone's
transitions (Go's ZoneBounds, a bound that changes no offset passed over; none outside the instants), DifferenceZonedDateTime's
day correction, the offsets at their instants in toString (rounded to minutes), offset, offsetNanoseconds, with and round. Go's
time computes the years before 1970 a day late past a location's last transition (tzset on a negative second), so Arbace/Rule
keeps Date's arithmetic, and the TZif zone jsi makes for the selfcheck, Arbace/Tzif (op tpnowZone: LMT +00:12:34 until 1900, then
+01:00 and from 2000 +02:00 in summer, transitions to 2030, the footer's rule after), holds the host's path to post-1970 rules and
explicit transitions. temporal-now.txt 62 cases (the gap, the overlap, each disambiguation, both directions, the sub-minute LMT
offset, Date's agreement); 6 controls, 6 checks; 11,690 cases, 503 controls. `jsi run` under TZ=America/Los_Angeles and
TZ=Asia/Kolkata gives the named zone, Date and Temporal.Now agreeing on the offset. Departures from §15's plan, for the user's
eye (report 663): a named zone is available per agent, not per implementation; Arbace/Rule and Arbace/Tzif are jsi's own names,
not IANA's; every other named zone keeps its RangeError, as Temporal allows an implementation without zone data (its one demand on
the host's identifier: Now.timeZoneId returns an available one), since any other name needs the system's zoneinfo, which no check
could hold. Go's slip before 1970 (a TZif footer's rule applied a day late, a modulo on a negative second: a 1969-03-30 transition
came out at 1969-03-31 01:00; years up to 0 wrong too) touches Date's and Temporal's host zone alike past its last explicit
transition; overlay/go left as it is. Left: on the page world Temporal.Now's instant should read the page's clock (pageClock), as
Date's has since JS7.1.

**As built: JS6T.5, Temporal's exit** (2026-12-12; 0fc2f2e9f). Temporal left test/js/features.edn's :pending, now empty (JSS35
(b)'s deferral done: every file of built-ins/Temporal in scope and Date's toTemporalInstant files run since JS6T.4); census.bash's
exception for it went (a :pending feature would be pending-NAME again; the census holds: 92,578 rows, none missing or stray), and
check.bash's plan its Temporal machinery (jsi_check_temporal_run, the type of a file, the :skip reasons "JS6T: Temporal.TYPE
(JS6T.N)"), the plan byte for byte the one before. :js6t left both divergences files, empty since JS6T.4, so the AOT classes are
eval's by ID (6 each) and test/js/check-aot.edn equals check-eval.edn row for row (92,616; Temporal's 9,251 among them): the level
run whole once after the last rt change: 92,604 runs, 3,782 s, none differing. The essential subset made again by JS4.6's rule
over the whole record, a run's time the lesser of two whole eval runs: 1,037 IDs (test_builtin.js:test_date added; six picks moved
to an earlier or faster file in annexB/built-ins/RegExp, built-ins/RegExp/dotall, decodeURI and decodeURIComponent); test/staging
stays outside (JSS64 (a)); essential-aot.txt is JS9.6's. No record of eval, selfcheck or the census moved.

## 16. JS7 and JS8: the page world and jsi in the page (write-ahead)

**Write-ahead** (queue 663, 2026-12-12, before any of JS7's or JS8's code): the survey's JS7 (the page world: §9.2-§9.5, §9.7)
and JS8 (jsi in the page: §9.6, §11's second pitch) as slices, each with what it adds, what it brings into a record, its controls,
its estimate and what it waits for; the facts they rest on, measured on this host (§16.1); what the records cover (§16.3); the
design decisions (§16.4); the cells (§16.5); the re-estimate (§16.6); the questions, JSS66-JSS70 (§16.7), which restate JSS16,
JSS17, JSS18 and JSS24's fetches with today's facts. The design around them is §10's (the page build), §11's (rt, the protocol,
the host, the records and the judge) and wai's headless world (doc/wasm/WAI.md §10, doc/wasm/WEB.md). Each slice lands as JS4's to
JS9's did: its check green against its record, every row passing or in a class, its controls failing as they must, this section
brought in step with an "As built" paragraph, the seven keys unchanged (every new path under `arbace_crop_paths`' JavaScript lines
or outside every key's roots, §11.9). The order: the page world on jsi first (it needs no ruling and is what every later slice
stands on), then its breadth, then the shim on jsi (WAS17 (b), the survey's JS7 exit), then the one model (JSS66), then what waits
for a fetch (the IDL, WGSL, the samples); JS8 after the page world, its in-page check on wai's headless world before the browser's.

### 16.1 The facts, measured (2026-12-12, 05:56-06:03 UTC)

On the Mac VM (aarch64), 4 CPUs (0-3), `GOMAXPROCS=4`, at 9a3bcdb86, jsi built at its key (`bin/jsi build`, key `d26bb36e6d39`),
TamaGo's go1.27.1, times from busybox's `time` (wall, user CPU, peak RSS); every probe in a scratch directory under the worktree's
`.tmp`, nothing committed: a throwaway host (88 lines of JavaScript: recording fakes behind `Proxy`, every member read, set or
called counted) and a driver (17 lines: frame k's `requestAnimationFrame` callbacks called with k × 1000/60), run as `jsi run
--module host.js FRAMES.js app/main.js driver.js` under `ulimit -v 4194304`.

**1. The scene on jsi today.** `bin/js page test/js/web/scene OUT` (1.35 s, 0.79 GB) wrote the page equal to its record (the 34
lines of `expected.sha256`, `sha256sum -c`); its printed `app/main.js`, `log.js` and `math.js` (jsi's strip, held equal to the
mirror's by `bin/repr-js check page`) ran on jsi with `location.search` `?replay=wa12` (WA12's replay: 800 × 600, frame k at k ×
1000/60 ms, ArrowRight before frame 31). **jsi lacks nothing of the language**: the run completes, its console's `scene:` lines
equal `test/wasm/js/scene/want.out`, and its `frames:` lines state the eight writes `test/wasm/js/scene/expected/frames.edn` states
(frames 0, 1, 15, 30, 31, 45, 60, 90) digit for digit. What the page world must provide, every member the scene touches in replay
(by the host's counts): `location.search`; `URLSearchParams` (`new`, `get`); `URL` (`new` with `import.meta.url` as the base: jsi's
host gives `import.meta` no property, rt's `op_import_meta` "HostGetImportMetaProperties: none", so the page world needs that host
hook); `fetch` and its `Response` (`ok`, `text`; `status`, `statusText` on the error path; `then` read once, the promise's thenable
test); `document.getElementById` (`screen`, `console`); the canvas (`width`, `height` set and read, `getContext("webgpu")`;
`clientWidth`, `clientHeight` and `devicePixelRatio` outside replay); the console's `<pre>` (`textContent` read and set, `scrollTop`
set, `scrollHeight`); `console.log`; `requestAnimationFrame`; `navigator.gpu`; the WebGPU objects, 32 members of 11 interfaces: GPU
(`requestAdapter`, `getPreferredCanvasFormat`), GPUAdapter (`requestDevice`), GPUDevice (`lost`, `addEventListener`, `queue`,
`createShaderModule`, `createBuffer`, `createTexture`, `createRenderPipeline`, `createComputePipeline`, `createBindGroup`,
`createCommandEncoder`), GPUQueue (`writeBuffer`, `submit`), GPUCanvasContext (`configure`, `getCurrentTexture`), GPUTexture
(`createView`), GPURenderPipeline and GPUComputePipeline (`getBindGroupLayout`), GPUCommandEncoder (`beginComputePass`,
`beginRenderPass`, `finish`), GPUComputePassEncoder (`setPipeline`, `setBindGroup`, `dispatchWorkgroups`, `end`),
GPURenderPassEncoder (`setPipeline`, `setBindGroup`, `setVertexBuffer`, `draw`, `end`); and the namespaces `GPUBufferUsage`
(`VERTEX`, `UNIFORM`, `STORAGE`, `COPY_DST`) and `GPUTextureUsage` (`RENDER_ATTACHMENT`). Outside replay also the global
`addEventListener("keydown")` and a KeyboardEvent's `repeat` and `code`. `gojspage`'s table has every one but GPUDevice's `lost` and
`addEventListener` and the two namespaces. **The stream**: 25 lines for the setup (with the two fetches and `getContext`) and 18
calls a frame, 1,645 lines for 90 frames, the same in two runs (`cmp`). **The cost**: 0.04 s wall for the setup and 90 frames,
0.01-0.02 s for the setup alone, 0.31 s for 900 frames (three runs each, within 0.01 s); so **about 0.33 ms of wall a frame** (0.57
ms of CPU), the JavaScript fakes' recording included, 16-35 MB. The apps `heads` and `tiny` ran too (a `document` with one `<pre>`,
`console.log`): 7 and 2 console lines, as their sources say.

**The Go scene's stream beside it.** wai's light driver built into the scratch (`bin/build-go --print-only` and `go build` of
`waidriver`, the build 3.0 s), `wasm/demo`'s scene for js/wasm (1.5 s, 2.6 MB), run as `bin/lib/wai/js-run.bash`'s `jsrun_scene`
runs it (`waidriver gojs --frames 90 --input input.txt --record`): 0.07 s, `want.out` equal. Its 90 frames make the same calls in
the same order, 18 a frame, but for five differences, so **the TypeScript scene's digests cannot be the Go scene's**
(`digests.edn`): the TypeScript scene listens for `uncapturederror` on the device (the Go scene does not); its WGSL texts are the
`.wgsl` files (580 and 333 bytes), the Go scene's raw strings begin with a line end (581 and 334); its `clearValue` is Numbers
(0.05), the bridge's are float32s read back (0.05000000074505806); its `depthStencilAttachment` lists `depthLoadOp`, `depthStoreOp`,
`depthClearValue`, the bridge's decoder `depthClearValue` first; its `setVertexBuffer` has two arguments, the bridge's three (offset
0). The recorders' line formats differ too (the throwaway's, not `gojspage`'s `summary`), which one recorder removes; the five
differences are the scenes'.

**2. The shim on jsi.** `wasm/web/arbace.js` (526 lines) uses from its host: `document.getElementById` (`console`, `line`, `screen`)
with `textContent`, `scrollTop`, `scrollHeight`, `addEventListener` (the line's and the canvas's keys, pointer and wheel events),
`getBoundingClientRect`; `TextEncoder`, `TextDecoder`; `ResizeObserver` (`observe`); `requestAnimationFrame`; `devicePixelRatio`;
`performance.now`; `crypto.getRandomValues`; `setTimeout`, `clearTimeout`; `location.search`, `URLSearchParams` (`get`, `getAll`);
`fetch`; `navigator.gpu`; `console`; and `WebAssembly.instantiateStreaming`, whose instance's exports and `mem.buffer` its part 1
reads through `DataView` and `Reflect`. TamaGo's `lib/wasm/wasm_exec.js` (575 lines) needs `fs`, `process`, `path`, `crypto`,
`performance`, `TextEncoder`, `TextDecoder` from its host (Node's, by `wasm_exec_node.js`, 40 lines: `require`, `process.argv`,
`process.on("exit")`, `WebAssembly.instantiate`) and holds `_gotest`, which the shim does not. **The shim's top level runs on jsi**
(a catch-all `Proxy` host, measured): parts 2 to 5 evaluate, and its start fails, caught and written to `console.error`, at
`ReferenceError: WebAssembly is not defined`. **The shim's own JavaScript answers all of `gojs`'s imports**: its part 1 is
wasm_exec.js's 24 imports and `debug` (`bin/wai js`'s `js/shim/imports` row holds the names equal to Go's directives, to
wasm_exec.js's and to wai's world's), so on the shim route wai's Go copy of them (`gojs.ae`'s imports and reference table, of its
911 lines) and its subset evaluator are not used; wai provides the module's run and nothing of JavaScript. **What running wai's js
corpus (47 rows) with the shim on jsi takes**: a `WebAssembly` JS API on jsi over wai (`instantiate`, `instantiateStreaming`,
`Module`, `Instance`, `Memory` with a `buffer` over wai's linear memory, the same object until a grow detaches it, exported
functions called with Numbers, imports called by wai with the stack pointer; re-entry, an import calling `resume`, as WA11's
`HostCall` already nests); an rt `ArrayBuffer` over a Go slice it does not own (rt's blocks are its own today); Node's part for the
44 Node-mode rows (the 37 syscall/js tests, their binary's row, and `hello`, `timers`, `promise`, `files`, `callback`, `deadlock`:
`wasm_exec_node.js` and wasm_exec.js, `require("fs")` over the driver's mounts as `gojsnode.ae` does, `process.on("exit")` for the
deadlock's resume); the page's part for `scene` (arbace.js: its memory file system, the bridge, the ring); the two `js/shim/*` rows
are static and unchanged. Neither glue is edited.

**3. `gojspage`'s surface.** `go/arbace/wai/gojspage.ae`: 434 lines; `fakeSpec`, 14 kinds (12 WebGPU kinds with 42 named methods,
two recording any method: the 2D context and `HTMLElement`), `fakeProps` (the device's `queue`); `fake`, `fakeCall` and `summary`
(the recording's line: a fake as `Kind#N`, a string over 60 bytes or with a line end by its length and the first 4 bytes of its
SHA-256, bytes by length, digest and their first 16 float32s); `initPage` (window, document, the canvas, navigator,
`requestAnimationFrame`, `cancelAnimationFrame`, the listeners, the bridge `globalThis.arbace`); `deliver` (an input event into the
ring and the listeners); `gpuBridge` and `GPUOps` (the command buffer's 13 operations, decoded as arbace.js decodes them). Its
callers: `gojs.ae` (the world's fields `Rec`, `listen`, `fakeN`, `raf`, `gpu`; `initPage` in the page mode; `deliver` in the frame
loop), `test/wasm/wai-driver`'s `gpu-ops` (`GPUOps`), and through them `bin/lib/wai/js-run.bash`'s scene and shim rows. Its
recording is judged by `test/wasm/frames.ae` (55 lines): the stated writes within 1e-5, each frame's digest against
`expected/digests.edn`. **What moving it touches** (JSS16 (a) as §11.5.5 reads it: wai importing `arbace/js/page` and rt):
`gojspage.ae` deleted, `gojs.ae` and `gojsnode.ae` over rt's values, `js.ae`, `jsrt.ae` and `jseval.ae` (2,765 lines) deleted;
`bin/wai`'s `srcs_key` and `light` (the printed roots gain `go/arbace/js.ae` and `go/arbace/js`), and with them the key of every
cached AOT program of `bin/lib/wai/aot.bash` (`srcs_key` is in it); `test/gate/crops/wasm.edn`'s groups `:wai`, `:wai-go`, `:wai-js`
and `:crop-paths :wasm` (the audit would find `go/arbace/js` read), so every JavaScript commit would rerun the wasm crop's essential
subset in the crops tier and rebuild wai's AOT programs. No key of the seven moves (both are crop paths; `bin/wai`, `test/gate/`
outside every key's roots). wai's records: none changes if the recording's text stays `summary`'s byte for byte
(`test/wasm/js-results.edn`'s 47 rows, `test/wasm/js/scene/expected/digests.edn`); a changed line format changes `digests.edn`'s 91
digests, which `bin/wai js --record` would rewrite.

**4. `webgpu.idl`.** None on this host, nor an equivalent: `find /` for `*webgpu*`, `*.idl`, `*.webidl`, `lib.dom*.d.ts`,
`lib.webworker*.d.ts` and `*.wgsl` found the scene's two shaders (and copies of them in page builds) and three MLIR files about
SPIR-V; `grep` for `GPUDevice`, `navigator.gpu` and `requestAdapter` found nothing in the pinned test262, TypeScript and
typescript-go trees, nor `webgpu`/`wgsl` in TamaGo's tree. TypeScript's `src/lib/dom.generated.d.ts` and `webworker.generated.d.ts`
(at 4d4f005c) and typescript-go's `internal/bundled/libs/lib.dom.d.ts` and `lib.webworker.d.ts` (at 2bd066d8) are named by the
partial clones' trees but their blobs are not on the host (`git --no-lazy-fetch cat-file -e`: absent; no fetch made): whether they
declare WebGPU's interfaces cannot be read here. Their licence as the trees state it: Apache-2.0 (TypeScript's `LICENSE.txt`,
typescript-go's `LICENSE`). Candidates, each a fetch (JSS68): gpuweb's specification sources (the WebGPU and WGSL specifications,
the IDL extracted from the first; their licence to verify at the fetch), `@webgpu/types` (TypeScript declarations of WebGPU; BSD-3
to verify), webref's or WPT's curated `webgpu.idl` (licence to verify), the CTS (gpuweb/cts, BSD-3 to verify). Chromium is not on
the host either; its pinned apks are JSS34 (a)'s, fetched when the oracle tier first needs it.

**5. WGSL.** The scene's shaders are two `.wgsl` files (`cube.wgsl` 12 lines, 580 bytes; `particles.wgsl` 9 lines, 333 bytes),
copied by the page build byte for byte (§10.1) and fetched at run time (`fetch(new URL(path, import.meta.url))`): the forms hold
only their paths, the manifest their digests, the page check's second control their first digit; WA12's Go scene holds the same two
programs as Go raw strings. They use about 30 of WGSL's productions (counted by hand): struct declarations with member attributes
(`@builtin`, `@location`); module-scope `var` with an address space and access mode (`var<uniform>`, `var<storage, read_write>`) and
`@group`/`@binding`; entry points (`@vertex`, `@fragment`, `@compute @workgroup_size(64)`) with parameter and return attributes;
`var` and `let` declarations; assignments to members and elements; `if` and `return`; templated types and value constructors
(`mat4x4<f32>`, `vec4<f32>(p, 1.0)`, a runtime-sized `array<P>`); member access and a swizzle (`w.xyz`); indexing; unary `&` and
`-`; binary `*`, `+`, `>=`; calls of built-ins (`max`, `dot`, `normalize`, `fract`, `arrayLength`); float and integer literals. The
full grammar's size ("about 200 productions", §9.7 of the survey) cannot be counted without the WGSL specification, which is not on
the host: still **to verify**, at JSS68's fetch. No other WGSL is on the host: the corpus is these four texts until a fetch.

**6. JS8's build.** **jsi builds for `GOOS=js GOARCH=wasm` today, unchanged**: its printed module (`bin/jsi build`'s) and `go build
-p 2 -trimpath ./jsi/` with TamaGo's go: 3.78 s wall and 10.0 s of CPU from an empty Go cache (0.34 GB), 13,629,618 bytes of Wasm
(13,413,627 with `-ldflags=-s -w`; gzip -9 3.39 MB, xz -9 2.26 MB). The same file built again with a warm cache, byte for byte
(`cmp`). **It runs**: on wai's headless world in Node's mode (`waidriver gojs --dir /w=SCRATCH:ro --cwd /w jsi.wasm run --module
...`) it runs the scene with the throwaway host: its 1,645 recorded lines and its console equal native jsi's line for line (the only
differing line the driver's own timing, Date's clock being the world's virtual one). On wai's interpreter: 1.97 s for the setup (the
Wasm module's start most of it), 9.81 s for 90 frames, 79.09 s for 900 (0.46-0.69 GB): about 85.5 ms a frame, about 260 times native
jsi's 0.33 ms (wai interprets the Wasm: a browser compiles it). **What `syscall/js` proxying needs** (not built): a protocol object
of rt over a `js.Value` (its [[Get]], [[Set]], [[HasProperty]], [[Delete]], [[OwnPropertyKeys]], [[Call]] and [[Construct]]
forwarded, the results converted: undefined, null, booleans, Numbers and strings by value, objects and functions as proxies kept by
identity in a table, a `js.Value`'s `Equal`); jsi's functions passed out as `js.FuncOf` wrappers (released when the page drops them:
`requestAnimationFrame`'s callbacks, a promise's reactions), each call into jsi followed by its job queue drained; the browser's
promises read by jsi's `await` through their `then`, a foreign function; typed arrays and ArrayBuffers copied across by
`js.CopyBytesToJS` and `CopyBytesToGo` (a `writeBuffer`'s 64 bytes a frame); a frame's 18 calls and their descriptors (about 50
`js.Value` operations, an estimate from the stream's calls) direct at first, the command buffer only if a measure on the Mac asks
for it (§9.6).

### 16.2 The slices

| slice | adds | brings into a record | controls | estimate | waits for |
|---|---|---|---|---:|---|
| **JS7.1** the page world on jsi | `go/arbace/js/page` (package `page`): jsi's host for a page as rt protocol objects (JSS32 (a)): `window` (the global), a tiny `document` (one canvas `screen`, one `<pre>` `console`, `getElementById`, `createElement`, `textContent`, `style`, `classList`, listeners: §9.2's list, nothing of layout), the canvas, `navigator.gpu` and every WebGPU kind as a recording fake made from a table (data: `gojspage`'s `fakeSpec` with the scene's four more members, §16.1), the recording in `gojspage`'s line format (`summary`'s), `console`, `location`, `URL` and `URLSearchParams` (WHATWG's, what the pages use), `import.meta.url` (a host hook in rt's `op_import_meta`, none on test262's host), `devicePixelRatio`, `performance.now`, `requestAnimationFrame` and `setTimeout` on the virtual clock (wai's §10.6: frame k at k × 1000/60 ms, the input script's events before the frame's callbacks), `fetch` and `Response` over the app's files; `jsi page APP --frames N --input FILE --record FILE` (`bin/jsi page`, `bin/lib/jsi/page.bash`) running a page build's `app/` | `test/js/page-results.edn` (rows `page/scene`, `page/heads`, `page/tiny`); `test/js/web/scene/expected/frames.edn` (the statements: WA12's eight writes and `want.out`, the same arithmetic), `digests.edn` (the run's 91 frame digests), `heads` and `tiny`'s `want.out` | the scene one frame off; the scene without its key press (`input-none.txt`); a fake's method dropped from the table (the scene's call records `UNKNOWN`: must fail); a stated write's last digit changed; `heads` judged by `tiny`'s `want.out`; `_check/` lines | 2-3 | **nothing** |
| **JS7.2** the page world's breadth | `fetch` over the driver's mounts (`--dir`), `Response`'s `arrayBuffer`, `json`, `blob`; `createImageBitmap` from PNG and JPEG (Go's `image/png`, `image/jpeg`); `ResizeObserver` and `devicePixelRatio` fixed by the run; `localStorage` in memory; input events (keys, pointer, wheel) to the listeners from the script; one more demo of Arbace's own that uses them (a textured quad from a PNG, its statements written from its arithmetic) | the demo's row and records | a missing file fetched as found (must fail); an image's channels swapped (its stated bytes fail); `localStorage` kept from another run (must fail) | 1-2 | **nothing** |
| **JS7.3** the shim on jsi (WAS17 (b)) | a `WebAssembly` JS API over wai (`go/arbace/js/page/wasm`, importing `arbace/wai`: `instantiate`, `instantiateStreaming`, `Module`, `Instance`, `Memory`, its `buffer` an rt `ArrayBuffer` over wai's linear memory, detached at a grow), Node's part as protocol objects (`fs`, `process`, `path` over the mounts: `gojsnode.ae`'s behaviour), `TextEncoder`, `TextDecoder`, `crypto.getRandomValues` (seeded); a driver of its own (`go/arbace/jsi/shim`, `bin/jsi shim`: jsi's own key keeps out wai's sources); wai's js corpus run through the browser's glue: `arbace.js` for `scene`, `wasm_exec_node.js` and `wasm_exec.js` for the 44 Node-mode rows, neither edited | `test/js/shim-results.edn`: the 45 run rows of `test/wasm/js-results.edn` by the same statements, the same IDs (`js/...`), wai's own records untouched | `test/wasm/controls-js.txt`'s program lines run through the shim (each must fail as on wai's world); `arbace.js` without `valueCall` (the run fails); a control build whose `buffer` is not renewed at a grow (a run that grows its memory must fail; which runs do, measured at the slice) | 3-4 | **nothing** (its rows are the JavaScript crop's until JSS66) |
| **JS7.4** one model (JSS66) | (a) wai's `gojs.ae` and `gojsnode.ae` over rt, `gojspage.ae`, `js.ae`, `jsrt.ae`, `jseval.ae` deleted, wai importing `arbace/js/page`; or (c) wai's JavaScript world retired: its js corpus's rows the JavaScript crop's (JS7.3's route, `bin/jsi shim`), `gojs.ae`'s imports, `gojsnode.ae`, `gojspage.ae`, `js.ae`, `jsrt.ae`, `jseval.ae` (4,585 lines) deleted, `bin/wai js` and its step's js part with them; (b) nothing | (a) `test/wasm/js-results.edn`'s 47 rows and `digests.edn` unchanged (one recorder, `summary`'s format); (c) its 45 run rows in `test/js/shim-results.edn`, its two static rows checked against Go's side alone | `test/wasm/controls-js.txt` whole (7 controls, 2 checks), as today | 2-4 ((a) 3-4, (c) 2-3, (b) 0) | JSS66 |
| **JS7.5** the WebGPU IDL as the fakes' table | `webgpu.idl` read as data (WebIDL's grammar: interfaces, dictionaries, enums, typedefs, mixins, partials) into the table, replacing the hand-written one; each call checked by WebIDL's conversions (argument count, dictionary members known, required members present, enum values) | the rows unchanged; a census of the IDL's members the pages reach | a call with an unknown dictionary member, an enum value misspelt, a required argument missing: each must fail | 2-3 | JSS68 (`webgpu.idl`) |
| **JS7.6** WGSL read and print (JSS67 (a)) | WGSL's lexer and parser in Go forms (`go/arbace/js/wgsl`, `jsi dump --wgsl`), its forms and printer in repr/js (`arbace/repr/js/wgsl.ae`), modes `:lines` and `:full` (byte for byte); the page build reads its `.wgsl` files (a rejected one stops it) | `test/js/wgsl-results.edn`: the scene's two files, WA12's two, the fetched corpus's, each read, printed and read again | one token changed (the round trip's record fails); a file the grammar rejects, read (must fail) | 3-5 | JSS67, JSS68 (the WGSL specification, a corpus) |
| **JS7.7** the samples' streams | the fetched samples (webgpu-samples' subset) built by `bin/js page` and run on the page world, their streams recorded (no statement: the oracle tier's Chromium judges them at JS8.4) | their rows `:recorded` | a sample judged by another's digests (must fail) | 1-2 | JSS68 (the samples) |
| **JS7.8** JS7's exit | every row passing or classed; the essential subset (`test/js/essential-page.txt`: the scene and one shim row); JS12's fragment's `jsi-page` and `jsi-shim` steps measured | | all of the above held together | under 1 | the above |
| **JS8.1** jsi for js/wasm | `go/arbace/jsi/web` (package main for `GOOS=js`): the app's modules given by the page's loader (fetched by the page's own script from the manifest, then evaluated by jsi as modules, `import.meta.url` their URLs), `print` and `console` to the page's console; `bin/jsi build --wasm` (`.tmp/repr-js/jsi/jsi.wasm`, kept by jsi's key) | `test/js/page-results.edn`'s `wasm/` rows: jsi.wasm on wai's headless world (Node's mode) running jsi's 10 own run cases and a sample of the essential subset, their outcome lines equal to native jsi's | one run's output judged by another's; a jsi.wasm of another key (refused) | 1-2 | JSS69 |
| **JS8.2** the page's objects through `syscall/js` | rt's foreign objects over `js.Value` (§16.1's sixth fact), callbacks by `js.FuncOf`, the job queue drained after each, the frame loop the browser's; the headless judge: jsi.wasm on wai's page world (`waidriver gojs --frames 90`), the scene's calls reaching `gojspage`'s fakes through `syscall/js`, its recording equal to JS7.1's line for line once one recorder writes both (JS7.4; before, through its statements) | `page-results.edn`'s `wasm/scene` row; its digests the same `digests.edn` | the proxied stream judged one frame off; a proxy that drops a typed array's bytes (its stated write fails) | 2-4 | JSS69; JS7.1 |
| **JS8.3** the engine switch | `bin/js page`'s `:engine true`: the page holds `engine/jsi.wasm` and its loader; the panel's "engine: browser \| Arbace" (`?engine=arbace`); the Mac's checklist (Chrome, Safari on Metal), by hand, its result a recorded file | the page's record without the Wasm's bytes (§16.4), `engine.edn` naming jsi's key | the page check's controls (§10.5) with the engine on | 1-2 | JSS69, JSS70 |
| **JS8.4** the oracle tier's stream | `test/js/web/record.js` (the recording wrapper, §9.4) in Chromium headless with WebGPU on SwiftShader: the scene's stream on V8 and on jsi in Wasm, equal frame for frame; then JS7.7's samples on V8 against the page world's | `test/js/records/` (a pack, JSS34's form) | V8's stream judged one frame off | 2-3 | JSS34 (a)'s pinned fetch (decided; WebGPU on SwiftShader in Alpine's Chromium on aarch64 to verify at the fetch) |
| **JS8.5** JS8's exit | the second pitch shown: the page's two engines on the Mac; the oracle tier's equality recorded | | all of the above held together | under 1 | the above |

**JS7, estimated**: 14-23 working days (the slices' sum), of which JS7.1-JS7.3, which wait for nothing, 6-9. **JS8**: 6-11, all
after JSS69. §16.6 sets them against §15's 6-10 and 4-8 and the clock.

### 16.3 What the records cover

- `test/js/page-results.edn` (new): one row a page run, `[page/APP RESULT REASON]` and from JS8 `[wasm/...]`, wai's js rows' form,
  read by `arbace.js.check`'s reader as `test/wasm/js-results.edn` is by wai's judge; classes `test/js/divergences-page.edn`,
  controls `test/js/controls-page.txt` (wai's format). A row passes by its app's statements: the stated writes within 1e-5, the
  stated console lines byte for byte, then each frame's digest against the app's `digests.edn`.
- `test/js/web/APP/expected/`: `frames.edn` (the authors' statements, as `test/wasm/js/scene/expected/frames.edn`: for the scene
  WA12's eight writes, written from the same arithmetic, cited, not copied as a run), `digests.edn` (a run's, `--record`),
  `want.out`.
- `test/js/shim-results.edn` (JS7.3; since js-shim-cure-1222 four rows more, §16.2's last note): the 45 run rows of wai's js corpus through the browser's glue on jsi, judged by wai's
  statements (`test/wasm/js/NAME/want.*`, syscall/js's `--- PASS` lines, the scene's frames); the two static `js/shim/*` rows stay
  wai's.
- `test/js/wgsl-results.edn` (JS7.6), `test/js/records/` (JS8.4's pack): as their slices say.
- Nothing of JS7 or JS8 enters `check-eval.edn` or `check-aot.edn`: a page run is not test262's.

### 16.4 Decided here (design choices, each argued)

- **The layout** (JSS22's spellings, §11.9's rule): `go/arbace/js/page` (the page world), `go/arbace/js/page/wasm` (the WebAssembly
  JS API over wai: apart, so that only the shim's driver links wai), `go/arbace/js/wgsl` (WGSL's front end), `go/arbace/jsi/shim`
  and `go/arbace/jsi/web` (two more drivers, package main each: jsi's own build key, `jsi_key`, already hashes `go/arbace/js` and
  `go/arbace/jsi` whole, so the shim's driver needs a key of its own with wai's sources, `bin/lib/jsi/page.bash`'s, and jsi's own
  build `./jsi/` never compiles wai or `syscall/js`), `arbace/repr/js/wgsl.ae`, `bin/lib/jsi/page.bash`, records under `test/js/`;
  every path under `arbace_crop_paths`' JavaScript lines, none a top-level `go/arbace/NAME.ae` or a `bin/lib/NAME/`, so
  `arbace_crop_paths`, CLAUDE.md's lists and the seven keys stay as they are. `bin/jsi` and `bin/js` outside every key's roots.
- **The page world is rt's protocol objects** (JSS32 (a)), not a second value model: the fakes are objects of rt with host methods,
  the recording a Go slice of lines; its table is data (today `gojspage`'s, from JS7.5 the IDL's).
- **The recording keeps `gojspage`'s line format** (`summary`'s: `Kind#N`, strings, bytes with their first 16 float32s), so that one
  recorder can serve both worlds (JS7.4) and wai's `digests.edn` need not move.
- **How a stream is judged**: by the app's statements first (stated writes, console), then by its own run's digests a frame; never
  by another program's digests: the Go scene and the TypeScript scene differ in five places by design (§16.1), so the TypeScript
  scene has a `digests.edn` of its own and the Go scene keeps wai's. The statements are shared: one arithmetic.
- **The clock** is wai's (§10.6 of doc/wasm/WAI.md): frames at k × 1000/60 ms, the monotonic clock 1 µs a reading, the wall clock
  from 2026-01-01T00:00:00Z, the input script a line `FRAME TYPE [CODE [X Y]]`: a run is a function of the app and its inputs.
- **`import.meta`**: rt gains HostGetImportMetaProperties as a host hook (the page world sets `url`); test262's host sets none, so
  the eval and AOT records cannot move (the slice's eval and AOT runs show it).
- **The shim's rows are the JavaScript crop's** until JSS66 rules: wai's files and records are not edited before then.
- **jsi in the page: direct calls first**: every call through `syscall/js`; the command buffer (WA12's) only when the Mac's measure
  asks (§9.6). The engine's Wasm is not in the page's `expected.sha256`: the page names it by jsi's key (`engine.edn`), else the
  page's record would move with every jsi commit.
- **What stays out**: layout and CSS, a DOM tree beyond §9.2's list, workers, WebGL, Canvas 2D drawing (recorded, not drawn),
  audio; WebGPU's validation (JS-V) and WGSL's execution (JS-W), both optional; Bun (JS10).

### 16.5 The cells

JS7 and JS8 move **none of the row's cells, nor its maturity or its independence**: the four cells are test262's, QuickJS's,
TypeScript's and jsi's own cases at read, eval, AOT and print, and no page run enters them (§16.3); completeness stays 100,
independence stays as it is (the page world's judge is the apps' own statements, no engine; Chromium is the oracle tier's, outside
independence, JSS34), and maturity stays 80.6 (its missing items are the gate steps, JS12's; JS7.8 measured `jsi-page` and
`jsi-shim` for JS12's fragment, which lands with the row). The survey's §13.3 lists "the demos' frames" among eval's sources: as a
`:beside` source on the row branch at JS12, if the row wants them; nothing here depends on it.

### 16.6 Re-estimated

§15 gave JS7 6-10 working days and JS8 4-8. By the slices: **JS7 14-23** and **JS8 6-11**. JS7 is larger for three reasons the
survey did not count: wai's move onto rt (§11.5.5 moved it from JS4 to JS7: 2-4), the WebAssembly JS API the shim needs on jsi
(§16.1: about 2 of JS7.3's 3-4), and the page world's own judge and records (a scene and two apps, 2-3). JS8 is larger by its
headless check on wai (§16.1 showed it possible: jsi.wasm runs the scene on wai's world today). By the clock: JS4 to JS9.3
(estimated 54-90 working days: JS4 15-25, JS5 15-25, JS6 8-14, JS6T 10-16, JS9.1-JS9.3 6-10) took 30.2 hours from the JS4
write-ahead's commit (40cecb73e, 22:21 on 12-10) to JS9.3's (d53ec9c35, 04:31 on 12-12), about 20-34 minutes of wall a working day.
At that rate JS7.1-JS7.3 (6-9) are about 2-5 hours; the rest of JS7 and all of JS8 wait for the user (JSS66, JSS67, JSS69, JSS70)
and for fetches (JSS68, JSS34's), and JS8's exit for the Mac by hand, which no rate measures.

### 16.7 Questions for the user

- **JSS66 Target 1's world (JSS16, restated).** Facts (§16.1, 3): `gojspage` is 434 lines (14 kinds, 42 named methods, the bridge's
  13 operations), wai's JavaScript world 4,585 lines; the shim answers all 24 imports in its own JavaScript; the scene needs four
  members the table lacks. (a) One model, wai importing `arbace/js/page` and rt (§11.5.5's reading): wai's 2,765 lines of values,
  realm and subset evaluator deleted, its imports over rt; every JavaScript commit then reruns the wasm crop's essential subset and
  rebuilds wai's AOT programs (its `srcs_key` and gate inputs gain `go/arbace/js`). (b) Two models: wai unchanged; the page world
  copies `gojspage`'s table and line format; JS7.3 still proves the shim (its rows the JavaScript crop's). (c) One model the other
  way: the page world on jsi imports wai (JS7.3's route), and once the 45 run rows pass there, they become the JavaScript crop's
  (`bin/jsi shim`; not a REAP cell of either row, WAS17 (a)), and wai's JavaScript world (4,585 lines) is deleted with `bin/wai js`;
  wai's sources then key only the shim's driver and its step, wai's keys and steps never jsi's. *Recommended: (c)*: one model, the
  browser's own glue judged (WAS17 (b)), the coupling from the crop that changes often (JavaScript) to the one that rarely does
  (wai, at 100), and the larger deletion. It amends §11.5.5's route (wai over rt), which assumed (a). Blocks JS7.4 only.
- **JSS67 WGSL (JSS17, restated).** Facts (§16.1, 5): two files, 21 lines, about 30 productions; no other WGSL and no grammar on
  the host. (a) Read and printed, not executed (JS7.6), judged by round trip and the specification's grammar; (b) a WGSL interpreter
  now (JS-W); (c) opaque strings, as today (digests in the page's record, the page check's control). *Recommended: (a)*, with
  JSS68's specification and a corpus; without them (c) stays, and JS7's exit is met without WGSL. Blocks JS7.6.
- **JSS68 JS7's fetches (JSS24, restated).** Facts (§16.1, 4): none on the host. (a) Each by pin when its slice starts, the licence
  read before a file enters (LICENSE.md then): gpuweb's specification sources at one commit (WebGPU's IDL and WGSL's grammar;
  licence to verify), webgpu-samples' subset (BSD-3 to verify); `@webgpu/types` only if JS-T's checker wants it; (b) all now; (c)
  none: JS7 on Arbace's own demos, the table hand-written (`gojspage`'s), WGSL as text. *Recommended: (a)*, each pinned by SHA-256
  (git's tree ids, as test262's). Blocks JS7.5-JS7.7. (Chromium's apks are JSS34 (a)'s, already ruled.)
- **JSS69 The pitch path (JSS18, restated).** Facts (§16.1, 6): jsi builds for js/wasm unchanged (13.6 MB, 3.39 MB gzipped, 3.8 s
  from cold), runs the scene on wai's world equal to native, 0.33 ms a frame natively. (a) JS8 as planned: jsi alone in the page, no
  key window; (b) wait for WA9 (Arbace's whole js build, the REPL in the page: a key window). *Recommended: (a)*. Blocks JS8.
- **JSS70 JS8's exit by hand.** The second pitch's proof is a person on the Mac: the page's two engines in Chrome and Safari on
  Metal, by a checklist (as the box's Mac bundle has). (a) The user runs it at JS8.3 and its result is recorded (a file of the
  checklist's answers, dated); (b) the oracle tier's Chromium stream (JS8.4) alone, the Mac left to the pitch itself; (c) both,
  JS8.5 waiting for the checklist. *Recommended: (c)*: the oracle tier proves the stream, only the Mac shows a real GPU. Blocks
  JS8.3 and JS8.5.

JSS66 blocks JS7.4; JSS67 and JSS68 block JS7.5-JS7.7; JSS69 blocks JS8; JSS70 JS8's exit. JS7.1-JS7.3 wait for none of them.

**Ruled** (the user, 2026-12-12, about 06:40 UTC, through main): **JSS66 (c)**: one model the other way: jsi's page world imports
wai (JS7.3's route), and wai's JavaScript world is deleted once its 45 run rows pass on jsi (JS7.4). **JSS67 (a)**: WGSL read and
printed, not executed (JS7.6). **JSS68 (a)**: each fetch by pin when its slice starts, its licence read before any file of it
enters, and reported to main before anything fetched is committed (`webgpu.idl`'s W3C licence the one to verify). **JSS69 (a)**:
jsi alone in the page (JS8). **JSS70 (c)**: JS8's exit by the user's Mac checklist and by the oracle tier's stream, both. And
**JSS65 (a)** (the row's sources, put to the user with JSS58): every source of the row before the milestone's tag: test262,
QuickJS's tests and TypeScript's cases as today, the demos' page runs (JS7) and Bun's tests (JS10, JS11); the tag waits for JS11.
So §16.5 holds until JS7.8, where the page rows enter the row as a source (their cell and its form decided at that slice), and
Bun's at JS11.

**As built: JS7.1** (queue 663, 2026-12-12; 6565441d1). The page world on jsi, `go/arbace/js/page` (world, dom, fake, table,
fetch, url, summary): window, document, the canvas, location, URL, URLSearchParams, fetch over the page's files, console, timers
and requestAnimationFrame as rt's protocol objects. The clock is wai's virtual clock: frame k runs at k*1000/60 ms, the input
script's events come before the frame's callbacks, and Date starts at 2026-01-01. The WebGPU objects are recording fakes made from
a table: gojspage's fakeSpec as data, plus GPUDevice's lost and addEventListener and the flag namespaces. The recording is in
gojspage's line format. rt gains three things, and test262's host sets none of them, so the eval and AOT records do not move:
the import.meta host hook (pagehost.go, `ImportMetaHost`, HostGetImportMetaProperties, called by op_import_meta); the host clock
that Date.now reads (`SetHostClock`, lib_date's dtNow); and `Ordinary.InitPart` for the fakes. `jsi page APP|PAGE` takes
--frames, --input, --record, --search, --entry and --drop; `bin/jsi page --check [--record]` is in `bin/lib/jsi/page.bash`, and
`arbace.js.page` judges each app by its own statements in `expected/`: status 0, an empty stderr, the console equal to want.out,
frames.edn's writes within 1e-5, no UNKNOWN line, and the digests. The scene's frames.edn states WA12's eight writes from the
demo's arithmetic, cited in its header; its 91 digests come from `--record`. `test/js/page-results.edn` holds 3 rows (scene,
heads, tiny), 3 pass; `test/js/divergences-page.edn` is empty; `test/js/controls-page.txt` holds 5 controls (shift, input,
drop, digit, vs) and 2 checks, all held. Walls on 4 cores: page --check 2 s, selfcheck 332 s, eval check 546 s.

**As built: JS7.2** (2026-12-12; 4009fe1cc). The rest of the page world (page/media, page/fetch):
- fetch over mounts (`--dir GUEST=HOST`), with Response's headers.get, text, arrayBuffer, json and blob;
- Blob;
- createImageBitmap by Go's image/png and image/jpeg (NRGBA, not premultiplied), a bitmap recorded as its size, its digest and
  its first 16 bytes; GPUQueue.copyExternalImageToTexture, added to the table;
- ResizeObserver: its observations come after a frame's callbacks, first after observe() and then after each resize event, with
  devicePixelContentBoxSize from `--dpr`;
- localStorage in memory, with `--storage FILE` (KEY TAB VALUE lines) read at the start and written back at the end;
- wheel events' deltaX and deltaY.

One more demo of Arbace's own, `test/js/web/quad`: a texture-mapped quad. Its settings are fetched from a mount, it loads a PNG
and a JPEG that `textures/gen.go` makes byte for byte, and it takes pointer, wheel, key and resize input and keeps a run count
in localStorage. Its statements come from its arithmetic: the texels copied, within a tolerance (`:images`), and the uniform's
writes at frames 1 to 60. An app's `expected/args` holds more of jsi page's options. The control modes gain `args` (with
--found-missing and --swap-channels, flags kept for the controls) and `storage FILE`. The records: 4 rows, 4 pass; 9 controls
and 3 checks, all held. Walls on 8 cores: selfcheck 339 s, eval check 774 s (beside other work).

**As built: JS7.3** (2026-12-12; ca9be0f4f). The shim on jsi (WAS17 (b)).
- `go/arbace/js/page/wasm` is the WebAssembly JS API over wai, and the only importer of `arbace/wai`. It provides validate,
  compile, instantiate, the two Streaming forms, Module (exports, imports), Instance, Memory (buffer, grow), and CompileError,
  LinkError and RuntimeError.
  - The host imports are wai Funcs that call the JS function. A JS exception or abort crosses wasm frames as a `*wai.Trap` keyed
    into a map, and is rethrown at the export's caller.
  - A Memory's buffer is `rt.NewArrayBufferOver` (rt/pagebuffer), an ArrayBuffer over wai's linear memory with a detach key.
    It is detached and made again when the memory's base or length changes.
- The page world gains Node's part as protocol objects (page/node): require, process, fs and path over mounts. It has
  gojsnode's behaviour, with callbacks called synchronously, and translates fs.open's flags from Node's Linux values to the
  host's (O_DIRECTORY differs on arm64). It also gains TextEncoder, TextDecoder and crypto.getRandomValues, seeded (page/text),
  and an exit that prints nothing.
- The driver `go/arbace/jsi/shim` (`bin/jsi shim node|page`, `bin/lib/jsi/shim.bash`) is built apart, keyed by its forms, js's,
  wai's and Go's VERSION. jsi's own key and print leave out the shim's four paths, and `go list -deps ./jsi` names no
  `arbace/wai` and no `syscall/js`.
- `bin/jsi shim --check` runs wai's js corpus through the browser's own glue, none of it edited: Go's wasm_exec_node.js and
  wasm_exec.js for syscall/js's tests and Go's own programs, and wasm/web/arbace.js for the scene. The programs are built by
  TamaGo's go and cached by hash.
  - Each run is judged by wai's own statements: want.out, want.status, want.err, the tests' `---` lines, and the scene's
    frames.edn and digests.edn through `test/wasm/frames.ae`.
  - The lines that arbace.js's module records while it evaluates (its listeners) are left out, so the scene's 91 digests equal
    wai's.
- `test/js/shim-results.edn` holds the 45 run rows of `test/wasm/js-results.edn`, the same IDs and lines, 45 pass;
  `test/js/divergences-shim.edn` holds wai's skip class.
- The controls are `test/wasm/controls-js.txt`'s 7 program lines, all held as on wai's world, and the 5 lines of
  `test/js/controls-shim.txt`, all held:
  - arbace.js with valueCall renamed (LinkError);
  - `--stale-buffer` on the scene, hello and syscall_js. Every Go program grows its memory at start, so every run fails:
    "RangeError: the length is past the ArrayBuffer's end";
  - the glue's lines kept (frame 0's digest differs).

  Wall: 25 s warm. The AOT check after it: 92,614 rows, 92,587 pass, 58 controls held, `check-aot.edn` unchanged, 3,785 s on 8
  cores beside two other agents; a build's peak 6.75 GiB (5.55 at JS9.3), so two at once reach 13.5 GiB, over §14.7's 12.5
  (`:mem-gib` about 15 by 1.1 x the peak): JS9.6's measure by shape sets the declaration again.

**As built: JS7.4** (2026-12-12; 96f3cc78e, 26a7ff8c1). One model, route (c) (JSS66 (c)): wai's JavaScript world retired. Deleted:
go/arbace/wai's gojs.ae, gojsnode.ae, gojspage.ae, js.ae, jsrt.ae and jseval.ae (4,585 lines), the driver's gojs.ae (219) with its
gojs, gojs-imports and gpu-ops verbs, `bin/wai js` with bin/lib/wai/js-run.bash (222) and test/wasm/essential-js.txt; wai keeps
its runtime, Funcs, Trap and Machine.HostCall, which the shim's WebAssembly API nests through. The 45 run rows are the JavaScript
crop's: `bin/jsi shim --check`, test/js/shim-results.edn, 45 of 45, judged by wai's statements in test/wasm/ (js-run.txt, js/NAME,
frames.ae); its `--record` now also rewrites the scene's digests.edn through frames.ae, as `bin/wai js --record` did (the same 91
digests, byte for byte). The two static rows stay wai's, checked against Go's side alone by `bin/wai shim-check`
(bin/lib/wai/web.bash; `bin/wasm check`, `make wasm-shim-check`): arbace.js's gojs import names against Go's //go:wasmimport gojs
directives and wasm_exec.js's, and its nargs against wasm/demo/webgpu's operations, each counted from the arguments its
`c.op(...)` call writes, so a broken Go side fails it; test/wasm/js-results.edn holds those two rows, divergences-js.edn is empty
(its skip class in test/js/divergences-shim.edn), and test/wasm/controls-js.txt is whole: its seven program lines held by
`bin/jsi shim --check`, its two static lines by `bin/wai shim-check`. `bin/wai scene-build` stays (`bin/wasm build` uses it). The
gate: wasm-essential runs `bin/wai shim-check` for `bin/wai js --essential`, the group :wai-js is :wasm-web with no wai sources
(`gate.crops check` 0 problems, crops-test passes); the --full step wai-js runs `bin/wai shim-check` and is kept until main rules
on it: deleting it moves wasm's maturity item "gate steps" from "1 essential, 7 full" to "1 essential, 6 full" (its score, 100,
counts the phases, not the steps). The Makefile's wai-js, wai-js-essential and wai-js-record went with `bin/wai js`;
wasm-shim-check's line says what it checks now. No key moved, jsi_key unchanged by it, no REAP cell moved: `bin/reap` (64 of 64
cells, 0 problems) and `bin/crops-score --judge --strict` (16 crops, wasm at 100/100/100) print what they printed before. Not run
on the Mac VM: `bin/wai essential`, `aot-essential` and `bin/repr-wasm ops check` (the wasm corpora are not here) and 38 of
`bin/wai go --essential`'s programs (their gc references are amd64 executables); none reads what changed. Left: arbace.js's two
comments that name the deleted world (lines 5 and 466; the file is pinned by sha256 as a JavaScript corpus, so they change with
that pin); LICENSE.md's credit of wasm_exec_node.js in arbace.js's derivation, to be checked; the comments of
go/arbace/js/page/*.ae, js/rt/numconv.ae and jsi/page.ae that cite the deleted files as the origin of what they port stay
(history, and jsi_key).

**As built: JS7.5** (2026-12-12; ce30f657c, 0bf403db6, d8352dc9c; merged e6db2ec55). The WebGPU IDL as the fakes' table.
gpuweb/gpuweb is pinned as a source (test/js/corpora.edn's `:gpuweb`, e868a14c, tree 8758266b; `bin/repr-js corpus check|fetch
gpuweb`), its IDL the `<script type=idl>` blocks of spec/index.bs with its `<pre class=include>` files read in place (130 blocks,
1,235 lines, held by its sha256: the brief's 125 missed copies.bs's five). go/arbace/js/page/idl is a Web IDL reader of Arbace's
own (the lexer, the LL(1) grammar, partials, mixins, includes, typedefs); go/arbace/js/page/idl/webgpu.ae holds the IDL's text
unchanged as a Go constant, generated by `bin/jsi idl gen`, its origin and the W3C notice in its header (LICENSE.md, the user's
clearance of JSS68 (a)); `bin/jsi idl check` requires it equal to the pin's byte for byte, each source read, printed and read
again to the same tokens and every name defined, its two controls (no includes, a keyword misspelt) failing. The page world builds
its table from it and a world IDL of its own (table.ae: EventTarget, Event, AbortSignal, the canvas and image interfaces) at its
start; the hand-written table is gone. Each call passes Web IDL's conversions (conv.ae: overloads by count, optional and variadic
arguments, dictionaries with inherited and required members, enums, [EnforceRange] integers, sequences, records, unions,
interface types), a failed one the TypeError Web IDL names; a result follows the return type. A dictionary key the IDL does not
define is ignored, as Web IDL says, and recorded in the stream as `UNKNOWN Kind#N.method: D has no member "k"`, so the page check
and its control catch a misspelt member (decided: the user, 2026-12-12: kept, no TypeError). `jsi page --census` and
`--bad-call`; `bin/jsi page --check` holds the census to test/js/page-idl-census.edn (32 operations, 2 attributes, 53 dictionary
members and 12 enum values reached of 102, 102, 195 and 281) and three new controls (an unknown member, an enum misspelt, a
required argument missing). On the merged line, beside the page clock's app: page rows 5 of 5, 17 controls held; the census
re-recorded at the merge for the clock app's reach alone (the same 99 members, their counts; page-results.edn and the digests
byte for byte unchanged); shim rows 45 of 45 unchanged; no key moves.

**As built: JS7.6** (2026-12-12; 54c523842, 621b7f7bd, de3470fb1, 89b698a62, 1e4385ed4; merged 166741b6d). WGSL read and printed
(JSS67 (a)): go/arbace/js/wgsl, jsi's WGSL front end in Go forms written from the specification at gpuweb e868a14c, its word
lists taken as data (lexer with nested comments, Pattern_White_Space blankspace, XID identifiers on Go's Unicode 17 tables, the
reserved words; template list discovery as specified; a recursive descent over every rule, with the expression grammar's
restrictions and the longest valid lookahead's `--` and `&&` splits), `jsi dump --wgsl` and the batch's goal wgsl;
arbace.repr.js.wgsl, the forms (wgsl/Kind ..., :pos and the token layer in :full) and their printer, :full byte for byte, :lines
read back to the same forms, `bin/repr-js read|print --wgsl`; `bin/repr-js check wgsl`, test/js/wgsl-results.edn: the crop's
own 4, WA12's 2 and webgpu-samples' 70 at e040ec1a read in place, 75 pass by their own round trip, 1 known
(cornell/tonemapper.wgsl, a TypeScript template, test/js/wgsl-known.edn); 16 of 16 controls (test/js/controls-wgsl.txt: 2
changed tokens, 14 texts the grammar rejects). The page build reads its .wgsl files: one the grammar rejects stops it with the
parser's message (check page's control wgsl-reject, held for scene and quad, n/a for clock, heads and tiny; check page 5 apps,
pass). Pins gpuweb (:source) and webgpu-samples (:corpus) in test/js/corpora.edn; nothing fetched committed; the keyword and
reserved-word lists in go/arbace/js/wgsl/lex.ae are in LICENSE.md's W3C section (the user's ruling, 2026-12-12; e76b0d9df). At the
merge: one `:gpuweb` entry serves both slices (JS7.5's spec/index.bs, its sections and the IDL's digest; JS7.6's wgsl/index.bs
and wgsl/syntax.bnf), `bin/repr-js corpus list|check|fetch` one implementation (gpuweb's check JS7.5's, the IDL extracted and
held to its digest before the tree is stamped), taking several IDs; jsi/main.ae rebuilt from 8d0cdef3b's printed in the full
layout with both slices' hunks, read back by `bin/repr-go read --full` (JS7.6's read-back had lost `0o644`, the batch summary's
`"\t...\n"` strings, a floating comment, a one-line literal and the wrapped `scriptTargets`). No REAP cell moves (§16.5: page
rows at JS7.8).

**As built: Temporal.Now on the page clock** (queue 663, 2026-12-12; b1b4472be). Temporal.Now reads the page world's clock,
as Date has since JS7.1: SystemUTCEpochNanoseconds (`lib_temporal_zoned`'s tpNowNs) reads the host clock pagehost.go's
SetHostClock sets, else Go's time.Now as before (test262's host and `jsi run` set none: no record moves). The clock's
float64 milliseconds become epoch nanoseconds as far as they go (tpPageNs: the whole milliseconds by floor, Date's, and the
fraction's nanoseconds truncated, so floor(ns / 10^6) is Date.now of the same reading; clamped to the instants' range), so
Instant, ZonedDateTime and the Plain* of Now all stand on the page's frame time. The page check's fifth app,
`test/js/web/clock`, reads Temporal.Now.instant(), zonedDateTimeISO("UTC"), plainDateTimeISO() and Date.now() at frame 0
and each of 30 animation frames and writes them; its frames.edn states each from the clock's arithmetic (frame k at k *
1000/60 ms: floor of it four times, and the instant's tenths of a millisecond 0, 6, 3 by k modulo 3, below Date's
resolution), and its console the app's own count, 31 of 31 frames agreeing. Its control `clock-shift` judges each frame's
statement against the next frame's recording (must fail, held); before the change the row fails (Temporal's time was the
host's). The records: page 5 rows, 5 pass; 14 controls held. Built from Go read back from `bin/repr-go print`'s full
layout (the build's print drops floating comments). test262's 134 rows that call Temporal.Now equal their records at eval
and at AOT; selfcheck 11,690 cases, 503 controls; both essential checks 1,037. §15's "Left" (Now on pageClock) done.

**As built: JS7.7** (queue 663, 2026-12-12; js77-1212 at 3d12f1fc6, merged 68ea0e31c). The samples' streams. The npm packages
webgpu-samples imports are pins (test/js/corpora.edn's `:npm-dat.gui` 0.7.9, `:npm-wgpu-matrix` 3.4.0, `:npm-teapot` 1.0.0, by the
package-lock's sha512 integrity, every unpacked member checked, teapot's image never read; `:npm-stats.js` by git commit and
tree), read in place from the store and never committed (`bin/repr-js corpus check npm-NAME`, nine negative controls in
`corpus test`). `bin/js page` resolves page.edn's `:npm` bare specifiers to the packages' entry modules (package.json's `module`,
else `main`), wraps a CommonJS entry (teapot.js) as the samples' commonjs plugin does (`const exports = {};` ...
`export default exports;`), and makes a `.wgsl` a default import names a module whose default export is its text (the wgslPlugin's
rule); a `.wgsl` WGSL's grammar rejects still stops the build. test/js/web/samples.edn lists the pinned tree's 52 directories of
sample/ (not 53): 27 in, 14 out by a third-party asset, 11 external, held to the tree by arbace.js.samples (its control: cubemap
flipped in is refused). `bin/jsi page --samples` stages each sample in, builds it, runs it on the page world for its `:frames`
(30; 0 for blending and packedIntegerDotProduct, which draw once) with its index.html's body (`jsi page --body`), and records the
rows `[sample/NAME RESULT REASON]` in test/js/page-results.edn: 22 `:recorded`, their streams (the console's and each frame's
SHA-256) in test/js/web/samples/NAME/digests.edn, and 5 `:fail` with their first missing piece (generateMipmap,
resizeObserverHDDPI and stencilMask need the 2D context to draw or measure text: `:page-2d-draws-nothing`; worker needs Worker:
`:page-worker`; cornell's tonemapper.wgsl is a text template, so its build stops: `:page-wgsl-template`), with five negative
controls (test/js/controls-samples.txt) and the samples' IDL census (test/js/page-idl-census-samples.edn). For them the page world
grew a document tree (elements made by createElement, the tree's members, attributes, querySelector by tag, id, class and
descendants, getComputedStyle as the page set it, OffscreenCanvas; dat.gui's DOM recorded, not rendered) and the device's state
the IDL declares (features as Sets, limits at the specification's defaults and the device's requiredLimits, WGSL's language
extensions, buffer mapping with unmap recording the mapped bytes, the textures' and query sets' attributes); a dictionary key the
IDL does not define stays an UNKNOWN line of the stream (the user's ruling of 2026-12-12). Each verb of arbace.js.page keeps and
compares only its own rows (page/, wasm/, sample/).

**As built: JS7.8** (queue 663, 2026-12-12; js78-1212 at 9f7e7b408: cc69adf2c, 9f7e7b408; merged a15283238). JS7's exit. Every
page row passes or is classed. The samples' five non-runs stay `:fail` with their classes, which now name their rows by `:ids` in
goi's format (`:match` kept): `:page-2d-draws-nothing` for generateMipmap (`measureText`), resizeObserverHDDPI and stencilMask
(`getImageData`), since the 2D context records and does not draw; `:page-worker` for worker; `:page-wgsl-template` for cornell,
whose tonemapper.wgsl is a text template that JS7.6's WGSL check rejects. None was a small fix inside the page world. A fake
ImageData or TextMetrics would make a stream that the oracle tier would contradict.

Nothing passing is classed: arbace.js.page's check, samples, wasm and engine verbs, and arbace.js.shim, fail a check in which a
class's `:ids` names a row that passes or is `:recorded`. The negative controls use the mode `classed` (the subject's row judged
with a class naming it added, which must fail): controls-page.txt's scene-classed and controls-samples.txt's
helloTriangle-classed.

The essential subset is test/js/essential-page.txt: page/scene and js/hello, the cheapest shim row that instantiates a Go js/wasm
module through WebAssembly's JS API over wai. `bin/jsi page --check --essential` runs the scene with its 9 controls, then
`bin/jsi shim --check --essential LIST` runs hello with its 3. Each row is held to its record's row; it records nothing and judges
no census.

The records hold: page 5 of 5 with 18 controls; samples 22 `:recorded` and 5 classed with 6 controls; wasm 112 with 8 controls and
engine 1 with 4; shim 45 of 45 with 12 controls; the censuses as recorded. No record moved and no key moved.

§14.7's `jsi-page`, `jsi-shim` and `jsi-page-essential` rows were measured on the Mac VM with `GOMAXPROCS=4`, at 11:51-11:55 UTC:
196.8 s at 1.21 GB (`:mem-gib` 1.5), 11.7 s at 0.42 GB (0.5), and 6.1 s at 1.87 GB (2, within the crops tier's 3 GiB).
test/gate/crops/js.edn stays JS12's.

**The shim's members judged** (js-shim-cure-1222, 2026-12-22). Eight mutants of the shim (chmod doing nothing, `rmdir`'s error
dropped, `pwrite` one byte off, `mtimeMs` in seconds, O_EXCL dropped, `chdir` doing nothing, `Memory.grow` answering the new size,
`validate` always true) had passed all 45 rows. Four rows more, `test/wasm/js-run.txt`'s last:
- `js/fs`: `test/wasm/js/fs/main.go`, fs and process as a Go program observes them. Its judge is the same source built for
  linux/amd64 by the pinned Go (`bin/jsi shim --record-fs` writes `want.out`; the control `_check/fs-host` builds and runs it at
  every check). It is run as root, by its chown lines; ownership is not established for another user.
- `js/node-api`: `test/wasm/js/node-api/main.js`, the forms Go's glue never uses, stated by hand from Node's documentation. No Node
  has run it; its calls are awaited, so that its lines before `== Arbace's own` are the ones a Node must print too.
- `js/node-rejection`: `test/wasm/js/node-rejection/main.js`, a rejection nobody handles: status 1 (it was 0, and silent).
- `js/wasm-api`: `test/js/web/wasm-api`, WebAssembly's JavaScript API, TextDecoder, crypto and performance. `want.out` is the pinned
  Chromium's run (`bin/jsi shim --record-api`, the oracle tier; `tools/js/serve.go` serves the page).
- 98 controls `wrong {JAVASCRIPT}` in `test/js/controls-shim.txt`: JavaScript run before the row that makes one member answer wrongly,
  the eight among them; each must fail its row. Each member's state: doc/wasm/WAI.md §10.4.

**As built: JS8.1** (queue 663, 2026-12-12; bd74b1436; merged 6ebc9c09b). jsi in the page: `go/arbace/jsi/web` (package main),
built for js/wasm from jsi's print by `bin/jsi build --wasm` (.tmp/repr-js/jsi/jsi.wasm, 13.2 MB, gzip 3.3 MB; kept by jsi's key,
which covers it, the key linked in as main.key: a page naming another key is refused). It holds no syscall/js: repr/go has no
js/wasm configuration (its reader and helper refuse GOARCH=wasm), so its forms are read at linux/amd64 and its only door to the
page is the loader's file system. The loader `js/web/loader.js` (beside Go's wasm_exec.js, unedited) fetches `engine.json`'s files
and serves them as a read-only fs (wasm_exec.js's calls), with a page file of the runs as jsi.wasm's argument; standard output is
appended to the `<pre id="console">`. Its host is the page's (host.go, after jsi's test262 host): print and console to the
console, $262 without agents, setTimeout on the page's clock, modules by URL among the loader's files, import.meta.url their URL,
the call depth 2,000 (the page's Wasm stack: on wai's 20,000 frames 2,500 sloppy calls exhaust it). Two run kinds, `run` (as
`jsi run --zone utc`) and `test262` (as run-batch's). The judge is JS7.4's world: `bin/jsi wasm --check` (`bin/lib/jsi/wasm.bash`)
runs one page on jsi's page world through the shim (`shim page --entry loader.js`), jsi's 10 own run cases and
`test/js/essential-wasm.txt`'s 101 test262 runs (every tenth of the 1,005 essential runs a page can run), each equal to native
jsi's run of the same files (the own cases' lines; run-batch's outcome and missing): `test/js/page-results.edn`'s wasm/ rows, 111
of 111 (arbace.js.page wasm; each verb keeps the other's rows), `test/js/controls-wasm.txt`'s 4 lines held (an own case and a
test262 run judged by another's native run, a jsi.wasm linked at another key). 140 s, the page 2 min 9 s at 0.58 GB; all 1,015 in
one page, measured once, 12 min 51 s, 1.14 GB, all equal. `bin/jsi wasm run [--strict|--module] FILE...` runs files so.

**As built: JS8.2** (queue 663, 2026-12-12; js82-1212 at 562dea060, merged 6404d8139). jsi.wasm reaches the page world's objects
through a JS-value bridge of jsi's own, not syscall/js (decided 2026-12-12, confirmed by the user the same day).
go/arbace/jsi/web's bridge (`bridge.ae`) declares `//go:wasmimport jsi` functions (get, set, call, new, object, bytes, read,
elements, release, result) with plain i32/i64/f64 arguments over a handle table that the loader keeps (js/web/loader.js's import
module "jsi", handle 1 the page's globalThis), and the export `//go:wasmexport jsi_callback`. A page value crosses as a 24-byte
record (kind, two words, a float): strings as UTF-16, buffers and typed arrays by copy into a buffer of the same kind, and page
objects as rt foreign objects over their handles (Get and Set direct, the other internal methods through the page's Reflect). A
jsi function crosses as a callback id that the loader wraps. The page calls it back through jsi_callback, and jsi drains its job
queue once the call depth returns to 0. The frame loop is the page's own requestAnimationFrame, and jsi.wasm stays paused between
callbacks. When a page names no runs, its entry is the app: its module is evaluated with the page's global properties that jsi's
global lacks forwarded (document, navigator.gpu, requestAnimationFrame, fetch, location). Three probes settled the design first:
an export runs, re-enters and returns while Go is paused; the shim's WebAssembly API links a second import module; and repr/go
reads body-less wasmimport functions at linux/amd64, keeping the directives as metadata. The record is page-results.edn's
wasm/scene row, pass: the scene run by jsi.wasm on the shim (`--console-out`, 90 frames, the input of expected/) and judged by
arbace.js.page's judge as page/scene is. Its recording is byte-identical to native jsi page's, so its digests are page/scene's.
Its controls are scene-shift (the proxied stream judged one frame off) and scene-drop-bytes (a loader whose bridge zero-fills a
buffer's bytes, so the stated writes fail); both fail as they must. A deep recursion no longer ends jsi.wasm silently. The shim
reports a pending entry's later rejection, and page/wasm's rethrow makes a trap or the WebAssembly stack's exhaustion the page's
uncaught error, with wasm_exec.js unedited. The control deep-recursion-loud runs own:call-depth with jsi's call depth raised to
4000 for that run alone (a run's "depth") and is held only on a nonzero status with a message ("Uncaught RangeError: Maximum call
stack size exceeded (the WebAssembly stack)"). Memory: over 100 and 400 runs, jsi.wasm's linear memory grows about 52 KB a run
(native profile: realm built-ins and lowered code rising in steps, plus rt's process-wide atom table) and the shim process about
570 KB a run (wai's linear-memory copies and GOGC headroom). No fix was made in this slice. `bin/jsi wasm --check`: 112 rows pass,
8 controls held. `bin/jsi wasm page APP|PAGE` runs a page build's app by hand.

**As built: JS8.3** (queue 663, 2026-12-12; js83-1212 at 8896c2886, merged 23619618d). A page whose page.edn says `:engine true`
(test/js/web/scene) runs on either of two engines. `bin/js page` writes `engine/` beside the app: the switch (js/web/boot.js),
jsi's loader, Go's wasm_exec.js, and engine.json (the app's printed modules, its entry, the browser's script, and `keyFile`).
index.html shows a static nav at the top left, "engine: browser | Arbace", and loads `engine/boot.js` as its one script
(arbace.repr.js.page's `build-engine`, after `build`). page.bash then copies jsi.wasm in and writes `engine/engine.edn` (jsi's
key, the bytes, the SHA-256). The loader reads the key from it through `keyFile`. These two files are in neither the manifest nor
expected.sha256, so the page's record does not move with jsi's key. With no parameter, boot.js imports the build's own script (the
page as before, byte for byte). With `?engine=arbace` it imports the loader, and jsi.wasm evaluates the app through the bridge.
The check (`bin/jsi wasm --check`, rows `engine/APP` in test/js/page-results.edn) opens the page build as the browser does on the
shim (`--entry engine/boot.js --search ?engine=arbace --wasm-log`). arbace.js.page's `engine` verb judges it: jsi.wasm's bytes and
SHA-256 must be in the shim's compile log, then the app's own statements are judged as page/scene's. The controls are
test/js/controls-engine.txt's: switch-ignored (a page whose switch runs the browser's engine; its statements pass, but jsi.wasm
never compiled), shift 1, drop-bytes, and a self check. The page check's host grep leaves jsi.wasm out (Go's runtime strings; its
build information's vcs.time). The Mac's half is test/js/mac/engine-checklist.md, recorded in test/js/mac/engine-results.edn by
hand. Since d5e407c1e jsi and jsi.wasm are built without Go's VCS stamping (`-buildvcs=false`): one key, one jsi.wasm.

**As built: the browser's pin, for JS8.4** (queue 663, 2026-12-12; JSS34 (a), the user's ruling of 2026-12-10: each JS oracle
fetched by its pin when first needed, run only under `bin/gate --oracle`). The main host has no Chromium, installed or pinned, so
the pin was made on the Mac VM: `tools/js/chromium-apks.sha256`, `bin/lib/crops/apk-pin.bash`'s format, both architectures' lines.
Alpine edge's `chromium-headless-shell` 159.0.8154.58-r0 depends on `chromium-swiftshader`
(`usr/lib/chromium/libvk_swiftshader.so` with its ICD file: SwiftShader's Vulkan, Dawn's adapter for WebGPU without a GPU),
`chromium-angle` and `chromium-common`, and the closure is what `apk add --simulate` adds for it beyond doc/ALPINE.md's world
line, into an empty root: 116 packages, the same names and versions for x86_64 and aarch64 (70 from main, 46 from community; about
246 MB a machine; `vulkan-loader` is the world's; mesa's lavapipe, `mesa-vulkan-swrast`, is not needed). Every apk was fetched
from dl-cdn's edge, its signature checked by `apk verify`, and kept in the main checkout's `.tmp/pinned-apks`. `bin/jsi chromium
fetch|take|which` (`bin/lib/jsi/chromium-pin.bash`): the tree in the main checkout's `.tmp/chromium-159.0.8154.58/root` (605 MB on
aarch64) with the wrapper `bin/chromium-headless-shell` (the tree's libraries by `LD_LIBRARY_PATH`), `ARBACE_CHROMIUM` naming it
(else `chromium-not-at-the-pin`: the host `:browser` absent) and `:browser`'s identity (the pin's lines and the shell's bytes);
x86_64's apks taken under `ARBACE_APK_ARCH=x86_64` (extracted and hashed, no run). The shell was not run: whether WebGPU on
SwiftShader runs headless is JS8.4's first step, on the oracle tier. The tree is a row of `test/gate/caches.edn`. Nothing of
Chromium is vendored (an oracle host, as gcc is): no LICENSE.md entry.

## 17. JS10 and JS11: the Bun layer and Bun's tests (write-ahead)

**Write-ahead** (queue 663, 2026-12-12, before any of JS10's or JS11's code): the survey's JS10 (the Bun layer: §10.1-§10.5) and
JS11 (Bun's tests at eval and AOT, and one Bun app as one static executable: §11's third pitch) as slices, each with what it
adds, what it brings into a record, its controls, its estimate and what it waits for; the facts they rest on, measured on this
host at the pinned tag (§17.1); what the records cover (§17.3); the design decisions (§17.4); the cells (§17.5); the
re-estimate (§17.6); the questions, JSS71-JSS79 (§17.7), which restate JSS19, JSS20, JSS21 (a)'s app and JSS27 with today's
facts. The design around them is §11's (rt, the protocol, the host, the records and the judge), §14's single executable (JS9.5,
`bin/jsi program`) and §16's page world (JS7.1-JS7.4: its URL, fetch, Response, Blob, timers and clock are what the Bun layer
starts from, and the guestbook serves JS3's page). Each slice lands as JS4's to JS9's did: its check green against its record,
every row passing or in a class, its controls failing as they must, this section brought in step with an "As built" paragraph, the
seven keys unchanged (every new path under `arbace_crop_paths`' JavaScript lines or outside every key's roots, §11.9). The order:
the layer's host and resolution first (every Bun file needs them before its first line runs: §17.1, 8), then `bun:test` and the
harness (the judge), then the pieces by how many of the selection's files reach them (Node's modules, the WHATWG classes, the
files), then the three that need a ruling (the HTTP server, SQLite, the child `bun`), then JS11: the selection whole at eval, at
AOT, and the guestbook.

### 17.1 The facts, measured (2026-12-12, 09:58-10:08 UTC)

On this host (aarch64, 8 CPUs), at 8d0cdef3b, jsi built at its key (`bin/jsi build`, key `f1b09bda1325`), TamaGo's go1.27.1; every
probe in a scratch directory under the worktree's `.tmp`, nothing committed; Bun's tree read in place from the crop's corpora
store (`.tmp/js-corpora/bun/COMMIT`), never written. The counts are `find`, `grep`, `awk` and `wc` over the tree; the commands are
given with each fact.

**1. The tree.** oven-sh/bun at the tag `bun-v1.4.5`: commit a7733435cf40429e3b35c36072769df2052b80f1, tree
07b8065b8d89d64ac30b2bb326b3a18b43450efc, 2026-11-19T07:40:45Z (`git log -1 --format='%H %T %cI'`); 439 MB, `test/` 178 MB and
16,895 files (`du -sh`, `find test -type f | wc -l`). **Bun is Rust now, not Zig**: `src/` holds 3,238 `.rs` files and no `.zig`
(`find src -name '*.rs' | wc -l`, likewise `*.zig`), a Cargo workspace (`Cargo.toml`), beside JavaScriptCore's bindings
(`src/jsc/bindings`); the survey (§2.5, §10.4: "Zig and C++") is out of date on this, which changes nothing here (no line of
Bun's engine side is read). Its node and bun modules are TypeScript, `src/js/` (197 files, 103,149 lines), written against
JavaScriptCore's intrinsics: 150 distinct `$name(` calls (`grep -roh '\$[a-zA-Z]\+(' --include=*.ts src/js | sort -u | wc -l`),
the most frequent `$call` (493), `$debug` (168), `$bindgen` (153), `$apply` (108), and native bindings `$newRustFunction` (85),
`$newCppFunction` (70), `$cpp` (`node:path` is `$cpp("Path.cpp", "createNodePathBinding")` and its methods bound). So JSS19 (c)'s
"Bun's own TypeScript builtins vendored where they sit on few internals" holds for almost none: `node:path` is C++, `node:events`
calls 55 intrinsics.

**2. `test/` by directory** (`find D -type f`; tests: `*.test.*`; lines: the test files' lines, `wc -l`):

| directory | files | `*.test.*` | test lines |
|---|---:|---:|---:|
| `js/` | 8,432 | 1,354 | 661,660 |
| `cli/` | 2,956 | 259 | 374,012 |
| `bundler/` | 3,791 | 108 | 105,533 |
| `regression/` | 516 | 433 | 36,814 |
| `internal/` | 71 | 67 | 11,084 |
| `packages/` | 56 | 15 | 11,402 |
| `bake/` | 45 | 26 | 10,276 |
| `napi/` | 408 | 60 | 4,585 |
| `integration/` | 293 | 23 | 4,306 |
| `v8/`, `config/`, `snippets/` | 126 | 4 | 1,751 |
| the rest (`snapshots/`, `fixtures/`, `docker/`, `scripts/`, `exports/`, `runners/`, `_util/` and the files at the top) | 201 | 0 | 0 |
| **`test/`** | **16,895** | **2,350** | **1,221,471** |

Of the 2,350 test files 2,152 are `.test.ts`, 185 `.test.js`, 6 `.mjs`, 3 `.cjs`, 2 `.tsx`, 2 `.mts` (by suffix); `*.test.*` also
matches 51 `.ts.snap`, 4 `.js.snap` and four other files, left out of every count above that says "test files". Under `js/`:
`bun/` 1,177 files (580 tests), `node/` 6,381 (339; of its files 5,614 are `node/test/`, Node's own test scripts, none named
`*.test.*`), `web/` 298 (190), `third_party/` 367 (121), `sql/` 125 (90), `first_party/` 26 (24), `deno/` 23 (16), `valkey/` 30
(15), `workerd/` 3 (3). The largest test directories under `js/bun/`: `http/` 74 tests (45,571 lines), `test/` 88 (26,794:
`bun:test`'s own), `util/` 64, `spawn/` 47, `shell/` 44, `resolve/` 41, `sqlite/` 3 (7,145: `sqlite.test.js` alone is 6,799 lines
and 222 tests); under `js/web/`: `fetch/` 75 (39,025), `websocket/` 33, `workers/` 15, `streams/` 11, `timers/` 10, `encoding/` 8.
**Bun's runner's own set** (its rule, `scripts/runner.node.ts`'s `isTest`: a JavaScript file named `*.test*`/`*spec.*`, or any
JavaScript file under `js/node/test/{parallel,sequential}/` or `js/bun/test/parallel/`, or a `js/node/cluster/test-*.ts`, none
under `node_modules`): **6,188 files**, 2,356 test files, 3,830 Node-style scripts (3,662 in `js/node/test/parallel`, 85 in
`sequential`, 83 in `js/bun/test/parallel`) and 2 cluster tests.

**3. What the tests import** (each test file's `from "X"`, `import "X"`, `import("X")`, `require("X")`, the files counted once a
specifier; a specifier inside a fixture string counts too, so these are upper bounds):

| specifier | test files |
|---|---:|
| `bun:test` | 2,107 of 2,350 (243 import none: the bundler's and cli's generated or fixture-run files) |
| `harness` (`test/harness.ts`, 2,632 lines, by `test/tsconfig.json`'s `paths`) | 1,519 |
| a relative file (fixtures beside the test) | 748 |
| `node:*` or a bare Node builtin | 1,519 (the most: `node:path` 585, `node:fs` 371, `node:net` 244, `node:events` 155, `node:tls` 109, `node:assert` 98, `node:http` 92, `node:crypto` 91) |
| `bun` | 493 |
| `bun:internal-for-testing` | 141 |
| `bun:jsc` | 113 |
| `bun:ffi` | 46 |
| `bun:sqlite` | 23 |
| an npm package of `test/package.json`'s 105 dependencies | 217 (103 in `js/third_party`, 20 in `js/bun`, 13 in `js/first_party`; `@grpc/grpc-js`, `react`, `jsonwebtoken`, `socket.io`, `express`...) |

The npm packages are **not in the tree**: `test/package.json` names 105 (`bun install` fetches them into `test/node_modules`,
absent); the only `node_modules` directories committed are 38 fixtures' (315 files), 34 of them under `js/node/test/fixtures`
(Node's resolution tests) and 2 under `cli/install`. `harness.ts` itself imports `bun` (`spawnSync`, `which`, `gc`), `bun:jsc`
(`heapStats`), `bun:test`, `child_process`, `fs`, `os` and `path`, and at its top level reads `process.platform`, `process.env`,
`process.report.getReport()` (musl or glibc), `Bun.version`, `require("bun:internal-for-testing")` (in a `try`) and calls
`failTestsOnBlockingWriteCall()`. The helpers the tests take from it (`import { ... } from "harness"`, files): `bunExe` 1,168,
`bunEnv` 1,138, `tempDir` 761, `isWindows` 375, `isASAN` 178, `isLinux` 131, `isDebug` 126, `tls` 122, `normalizeBunSnapshot` 96,
`tmpdirSync` 59, `describeWithContainer` 56, `isMacOS` 54, `tempDirWithFiles` 50, `bunRun` 45. `test/tsconfig.json` maps
`harness`, `deno:harness`, `node-harness`, `mkfifo`, `registry`, `s3-server`, `bun:internal-for-testing` (Bun's
`src/js/internal-for-testing.ts`) and a few test-only aliases by `paths`, and sets `experimentalDecorators` and
`emitDecoratorMetadata`; `test/bunfig.toml` preloads `preload.ts` (17 lines: `process.env` reset to `harness.bunEnv`).

**4. Bun's own judge.** `scripts/runner.node.ts` (3,508 lines) runs each file of §2's set by `bun test FILE` (a Node-style script
by `bun FILE`), its verdict the exit status, a failing file retried (`--retries`); there is no per-test expectation file.
`test/expectations.txt` holds **4 entries** (`grep -v '^#' | grep -v '^$'`): `[ WINDOWS ]` `bundler/native-plugin.test.ts` and
`js/node/test/parallel/test-net-pingpong.js`, `[ LINUX ]` `js/node/test/sequential/test-net-listen-shared-ports.js`, `[ STABLE ]`
`cli/lint/`; its header says an entry removes the whole file from the run (the runner parses FAIL, SKIP, CRASH, FLAKY, LEAK and
TIMEOUT but never reads them) and that a broken case is to be skipped in its file instead (`test.skip`, `test.skipIf(isASAN)`,
`test.todo`). So **Bun's verdicts are in the files**: each test passes by its `expect` calls, or is skipped or `todo` by its own
condition. `test/flaky-tests.txt`: 104 paths (`js/bun` 30, `js/node` 19, `cli/install` 15, `js/web` 11, `js/third_party` 8), each
a file that failed and then passed on a retry in 80 CI builds; it changes only how a retry's pass is reported.
`no-validate-exceptions.txt` (50 lines) and `no-validate-leaksan.txt` (404) are the ASAN lane's; `parallel-allowlist.json` (635
lines) and `parallel-denylist.txt` (236) say which files share a process in a batch; `expected-durations.json` (41,347 lines) the
lanes' times. None of them is a verdict.

**5. What the tests need** (over the 2,350 test files, `xargs grep -lE PATTERN`):

| need | files | pattern |
|---|---:|---|
| a child `bun` (the binary itself) | 1,235 | `bunExe()` |
| `Bun.spawn`/`spawnSync` | 1,125 | `Bun\.spawn(Sync)?\(` |
| a child process of any kind | 1,314 | `bunExe()`, `Bun.spawn`, `child_process`, `` $` `` |
| a temporary directory | 831 | `tempDir(WithFiles)?\(` |
| a server or a listening socket (loopback) | 536 (`Bun.serve` 333) | `Bun.serve(`, `.listen(`, `Bun.listen(`, `createServer(` |
| `fetch(` | 436 | |
| a host outside the machine | 11 | `fetch(` of an `http(s)://` host on `.com`, `.org`, ... on the same line |
| a container (Docker: postgres, mysql, valkey, ...) | 88 | `describeWithContainer`, `isDockerEnabled`, `docker` |
| `Bun.SQL`, postgres, mysql | 125 | |
| valkey or redis | 37 | |
| napi or `process.dlopen` | 38 | |
| `bun:ffi` | 53 | |
| `bun:sqlite` | 28 (18 of them also spawn `bunExe()`) | |
| `bun install` or npm | 225 | |

So half of the test files start Bun itself (its CLI, `bun -e`, `bun test` on a fixture, `bun build`), and half of `bun:test`'s own
tests too (39 of `js/bun/test`'s 80 `.test.*` files). In the HTTP directories (`js/bun/http`, `js/web/fetch`: 147 test files) 96
use `Bun.serve`, **55 speak raw sockets** (`Bun.connect`, `net.connect`, `createConnection`, `Bun.listen`, `net.createServer`: the
wire's bytes are judged), 56 use `ReadableStream`, 13 WebSocket, 78 TLS or an `https://` URL. A test file is not all of one kind:
`sqlite.test.js` (222 tests) spawns `bunExe()` once, uses `Bun.SQL` once, a `Worker` once, `bun:jsc` and
`bun:internal-for-testing` at its top; **a whole-file filter is too coarse**, a per-test one is what the selection needs (§17.4).

**6. The licences a selection would take** (`find test -iname 'LICENSE*'`, the files' own headers): Bun's tests MIT (LICENSE.md);
inside `test/`: `js/node/test/` Node's own tests (MIT, "Copyright Joyent, Inc. and other Node contributors" in 593 of
`parallel/`'s files), `js/node/test/fixtures/wpt/` (BSD-3, web-platform-tests contributors), `js/node/test/fixtures/test426/`
(Ecma International's BSD licence), `js/deno/` (16 tests "GENERATED - DO NOT EDIT", "Copyright 2018+ the Deno authors. All rights
reserved. MIT license.", from denoland/deno at a68eb3fc, `resources.json`), `js/bun/jsc-stress/` (BSD-2, **derived from WebKit's
JSTests**, `stress/` and `wasm/stress/`), `cli/format/*/` (prettier, oxfmt, sort-imports, tailwind: MIT each),
`cli/check/typescript-go/` (Apache-2.0), `cli/install/migration/contoso-test/`; single test files with a header of their own:
`js/bun/test/spyMatchers.test.ts` (Meta's MIT, from Jest), `js/bun/glob/{match,scan}.test.ts` and
`js/bun/util/wrapAnsi.npm.test.ts` (MIT), `js/node/util/*` and `js/node/crypto/crypto-rsa.test.js` (Joyent's MIT). Bun links
JavaScriptCore and WebCore (LGPL-2) and its own `src/jsc/bindings/sqlite/sqlite3.c` (SQLite 3.54.1, public domain:
`#define SQLITE_VERSION "3.54.1"`); none of that is read by a selection of tests.

**7. Read: jsi's front end over Bun's test files.** `jsi parse --batch` over the 2,154 `.ts`/`.mts` test files (goal `ts`) and the
194 `.js`/`.mjs`/`.cjs` (goal `module`): **2,347 of 2,348 parse**, in 5.4 s and 0.30 s (139 MB and 71 MB peak); the one that does
not is `js/bun/util/inspect.test.js` (JSX in a `.js` file, Bun's transpiler accepting it: "Unexpected token" at 8970); the two
`.tsx` files hold JSX (`regression/issue/14515.test.tsx`: `bin/repr-js strip` refuses it, "Identifier expected"). JSX is parked
(survey §10.2); the three are its class.

**8. Run: a sample on jsi today.** A throwaway shim of `bun:test` (84 lines of JavaScript under the worktree's `.tmp`: `describe`,
`test`/`it` with `skip`, `todo`, `only`, `if`, `skipIf`, `failing`, `each`, the four hooks, `expect` with 24 matchers, `not`,
`resolves`, `rejects`, `jest.fn`; a `print` line a test) and a driver module
(`import "./t.js"; import { run } from "./buntest.js"; await run();`), each test file stripped by `bin/repr-js strip` when
TypeScript, its `"bun:test"` pointed at the shim, run by `jsi run --module` under `ulimit -v 4194304`. **(a) Every 40th test
file** (59 files; 21 s): 55 stop at their first import, which jsi's module host refuses (only relative paths inside the run's
directory, §11.7.1): `harness` 29, `bun` 10, `fs` 4, `node:path` 3, `bun:sqlite` 2, `bun:internal-for-testing` 2, and `path`,
`node:url`, `node:net`, `crypto`, `bun:jsc` once each; one at a missing relative fixture (`expect.test.js`'s `./test-interop.js`,
made by the test's own build step), one at `require` (CommonJS, `express/app.router.test.ts`); two run (3 tests pass; 3 fail on
the shim's missing `expect.any`, 1 on an async function under `toThrow`, which the shim does not await). **(b) The 40 smallest
files that import `bun:test` alone and name neither `Bun.`, `process.`, `require(` nor `bunExe`** (13 s): 9 run with every test
passing (16 tests pass, 3 skipped); of the other 31, 12 stop at a global the Bun layer provides (`Response` 4, `Request` 2,
`Buffer` 2, `URL`, `crypto`, `__dirname`, `HTMLRewriter` once each), 15 at the throwaway shim's gaps (an async function under
`toThrow`, `expect.any`, `expect.extend`, `expectTypeOf`, `spyOn`, `toHaveBeenCalledTimes`, `toIncludeRepeated`,
`test.concurrent`, `jest.mock`, `each`'s `%f` names, Jest's array equality ignoring an exec result's `index`), one at JSX (the
strip), and three at the engine or its host: `ShadowRealm` (stage 3, outside test262's record, JSS7 (a)),
`Error.prepareStackTrace` (V8's stack API, which JavaScriptCore and so Bun implement) and `import.meta.path` (Bun's own
`import.meta` property, the host hook JS7.1 added: `07263.test.ts` imports itself by it). **jsi lacks nothing of the language the
sample reaches but those two extensions**: what fails first is resolution, then the layer's globals, then `bun:test`'s breadth.

**9. What backs each piece, on this host.** TamaGo's go1.27.1 tree (the crop's `GOROOT`) holds `net/http` (81 files, 18,605 lines
outside its tests), `net`, `crypto/tls`, `crypto/*` (aes, ecdsa, ed25519, hmac, pbkdf2, rsa, sha*, mlkem...), `compress/*`,
`database/sql` (the driver interface only, no engine), `encoding/*`, `time` with tzdata; no bcrypt and no argon2
(`Bun.password`'s, in `golang.org/x/crypto`, not in std nor in the module cache). SQLite 3.50.4 is in the tree as ci's node
program, `go/arbace/clib/sqlite/nodes.ae` (8.3 MB of forms, pyi's `_sqlite3` engine since queue 215: committed as forms,
PYTHON-SURVEY's DECISION 1 (a)), run through `arbace/clib` (ci's interpreter, linked) or compiled by cf2g into
`arbace/clib/sqlite/aot` (`bin/pyi-clib aot-forms sqlite`; not committed: only `ctypestest`'s `aot` is); pyi's glue over it is
`go/arbace/pysqlite3` (about 4,800 lines of Go forms, CPython's `Modules/_sqlite` ported: the model for `bun:sqlite`'s glue, whose
callbacks the same `ci.Natives` mechanism would carry). Bun's own SQLite is 3.54.1 (§6), four minors later; the tests compare
`sqlite_version()` only with `expect.any(String)` (`sqlite.test.js` line 3213). The page world (`go/arbace/js/page`, JS7.1-JS7.3)
already has `URL`, `URLSearchParams`, `fetch` over mounts with `Response` (`ok`, `status`, `headers.get`, `text`, `arrayBuffer`,
`json`, `blob`), `Blob`, `TextEncoder`, `TextDecoder`, `crypto.getRandomValues`, timers on a virtual clock, and Node's `require`,
`process`, `fs`, `path` over mounts as gojsnode had them (synchronous callbacks): a start, not Bun's surface.

### 17.2 The slices

| slice | adds | brings into a record | controls | estimate | waits for |
|---|---|---|---|---:|---|
| **JS10.1** the Bun host and resolution | `go/arbace/js/bun` (package `bun`): jsi's host for a Bun process as rt protocol objects (JSS32 (a)), beside the page world; its driver `go/arbace/jsi/bun` (package main, `bin/jsi bun run FILE`, `bin/lib/jsi/bun.bash`), built apart with a key of its own as the shim's is (§17.4); Bun's resolution (its docs': relative and absolute paths, the extension order `.tsx .jsx .ts .mjs .js .cjs .json`, `index` files, `package.json`'s `exports`, `imports`, `main` and `module` with Bun's conditions, `node_modules` upward, `tsconfig.json`'s `paths` and `baseUrl`, the builtins `bun`, `bun:*`, `node:*` and Node's bare names); TypeScript stripped in process by jsi's strip as the file loads (no stage 0), `tsconfig`'s `experimentalDecorators`; CommonJS (`require`, `module`, `exports`, `__dirname`, `__filename`, `require.resolve`, ESM and CJS interop both ways, `import` of a CJS module's `default`); `import.meta`'s `dir`, `dirname`, `file`, `filename`, `path`, `url`, `main`, `require`, `resolve` (JS7.1's hook); JSON, TOML and text imports; the file system only through mounts (§17.4's sandbox) | `test/js/bun-apps/` begun: Arbace's own samples (a module graph over `node_modules` and `exports`, a CJS and ESM mix, a TypeScript app with `paths`), `test/js/bun-results.edn`'s `app/` rows; jsi's own run cases for resolution (`test/js/own/bun-*`) | a sample whose `exports` condition is swapped (the wrong file loads: its output fails); a specifier outside the mounts (must be refused) | 3-4 | **nothing** |
| **JS10.2** `bun:test` | `js/bun/test.ts` (Arbace's own TypeScript, §17.4): `describe`/`test`/`it` with `.skip`, `.only`, `.todo`, `.if`, `.skipIf`, `.todoIf`, `.failing`, `.each` (Jest's `%s %d %i %f %j %o %p %#` names), `.concurrent` and `.serial` (run in order: one agent), the four hooks and Bun's `aroundEach`; `expect` with the matchers among the 110 distinct `.toX(` names the selection calls (`toBe` 11,123 calls, `toEqual` 4,262, `toThrow` 1,818, `toBeTrue` 896, `toContain` 794...; `toString` is among the 110), Bun's `deepEquals` for `toEqual`/`toStrictEqual`, the asymmetric matchers (`expect.any`, `anything`, `objectContaining`, `arrayContaining`, `stringContaining`, `stringMatching`, `not.*`), `expect.extend`, `assertions`, `unreachable`, `resolves`/`rejects`, `mock`/`jest.fn`/`spyOn`/`jest.mock`, `expectTypeOf` (a no-op at run time, as Bun's), `toMatchSnapshot` and `toMatchInlineSnapshot` against the committed snapshots, never written (`--ci`'s rule: a missing snapshot fails); the timeout (5,000 ms) on the layer's clock; the report, one line a test `PATH > describe > name<TAB>pass|fail|skip|todo<TAB>REASON` | `bin/jsi bun test FILE`; `test/js/bun-apps/tests/`'s own suite (each matcher's pass and its failure message as Bun's docs give it); from JSS71, `js/bun/test`'s in-process files (bun:test judged by its own tests, survey §10.4) | a sample test with one `expect` inverted (must fail); a snapshot changed by one byte (must fail); a `.failing` test that passes (must fail); a test judged by another's report (must fail) | 3-5 | **nothing** (Bun's rows: JSS71) |
| **JS10.3** the process, `Bun` and the harness | `process` (`argv`, `env` as declared, `exit`, `exitCode`, `on("exit")`, `platform` linux, `arch`, `versions`, `execPath`, `cwd`, `hrtime`, `memoryUsage`, `report.getReport()`'s header, `nextTick`), `Bun.version` "1.4.5", `revision`, `env`, `main`, `argv`, `sleep`, `sleepSync`, `nanoseconds`, `deepEquals`, `inspect` and `console`'s formatting as Bun prints it (the snapshots and `normalizeBunSnapshot` read it), `gc`, `which` (the mounts' `PATH` only), `bun:jsc`'s `heapStats`, `gc`, `fullGC` (Go's numbers, plausibly shaped), `structuredClone`, `queueMicrotask`; Bun's `harness.ts` and `preload.ts` run unchanged (§17.4), their top level answered (linux, musl, a release build, not CI, not ASAN) | `bun-results.edn`'s rows for the harness's own module loading (`harness` imported by a sample) | a harness whose `isLinux` is false (the selection's Linux-only tests must then skip: the record changes, must fail) | 2-3 | **nothing** |
| **JS10.4** Node's modules the selection reaches | `node:path`, `url`, `querystring`, `util` (`inspect`, `format`, `promisify`, `types`, `isDeepStrictEqual`, `TextEncoder`), `events` (`EventEmitter`, `once`, `on`), `assert` (and `strict`), `buffer` (`Buffer` whole: encodings, `alloc`, `from`, `concat`, reads and writes, `toString`), `string_decoder`, `timers` and `timers/promises`, `os` (fixed answers), `fs` and `fs/promises` (sync, callback and promise forms over the mounts), `stream` (Readable, Writable, Duplex, Transform, `pipeline`, `finished`), `zlib` (Go's `compress/flate`, `gzip`, `zlib`; brotli and zstd later), `crypto` (hashes, HMAC, `randomBytes`, `randomUUID`, `createCipheriv` for AES, `subtle` in part): Go forms where the work is Go's, TypeScript where Node's semantics are JavaScript's (§17.4) | the rows of JSS71's `js/node/{path,url,util,events,assert,fs,string_decoder,timers,stream,os,zlib,crypto}` (126 files, about 1,830 `test(`/`it(` calls) as they come | a `Buffer` encoding swapped (`latin1` for `utf8`: the encoding tests fail); `path.join` without normalization (fails) | 5-8 | **nothing** (its rows: JSS71) |
| **JS10.5** files and the console streams | `Bun.file` (`text`, `json`, `bytes`, `arrayBuffer`, `stream`, `exists`, `size`, `type`, `slice`, `writer`, `delete`), `Bun.write` (strings, buffers, Blobs, Responses, another `BunFile`), `Bun.stdin`, `stdout`, `stderr`, `Bun.Glob` (`match`, `scan` over the mounts), `Bun.hash`, `CryptoHasher`, `sha`, `randomUUIDv7`, `gzipSync`, `deflateSync`, `semver`, `TOML.parse`, `escapeHTML`, `stringWidth` | the rows of `js/bun/{io,glob,cookie,toml,util}` that run in process | a write to a read-only mount (must fail EROFS, not succeed) | 1-2 | **nothing** |
| **JS10.6** the WHATWG classes | `Headers`, `Request`, `Response` (the page world's grown to the Fetch standard: bodies once, `clone`, `redirect`, `json`, `formData`), `FormData`, `URLPattern`, `AbortController`/`AbortSignal` (`timeout`, `any`), `EventTarget`, `Event`, `CustomEvent`, `DOMException`, the Streams standard (`ReadableStream` with byte streams and BYOB readers, `WritableStream`, `TransformStream`, the queuing strategies, `pipeTo`/`pipeThrough`, async iteration), `TextEncoderStream`, `TextDecoderStream`, `CompressionStream`, `atob`/`btoa`, `crypto.subtle` (digest, HMAC, AES-GCM, ECDSA, Ed25519, RSA over Go's `crypto`), `BroadcastChannel` in one process; written from the WHATWG and W3C standards, not from any engine's code | the rows of `js/web/{fetch,url,encoding,timers,streams,request,abort,crypto,console,util}` that need no server | a stream whose `pull` is called before `start` resolves (the streams tests fail); a `Response` body readable twice (fails) | 4-6 | **nothing** (its rows: JSS71) |
| **JS10.7** `Bun.serve` and `fetch` | the event loop with real I/O (§17.4: Go goroutines post completions into the agent's job queue); an HTTP/1.1 server and client in Go forms over Go's `net` (JSS74 (a)): `Bun.serve` (`fetch` handler, `routes` with parameters and static `Response`s, `port: 0`, `hostname`, `stop`, `reload`, `upgrade` with `websocket` handlers, `requestIP`, `timeout`, TLS by `crypto/tls`), the server's bytes as Bun writes them (header names as given, `Date`, `Content-Length` or chunked, keep-alive), `fetch` over the same client (redirects, `signal`, streaming bodies both ways, `keepalive`, `decompress`), `Bun.listen`/`connect` and `node:net`'s sockets on loopback, `WebSocket` client and server; `node:http`'s server and client as a later part over the same engine | the rows of `js/bun/http` and `js/web/fetch` that need a server (96 use `Bun.serve`, 55 raw sockets) on loopback | a server that canonicalizes header names (the raw-socket tests fail); a `fetch` that drops a chunk boundary (fails) | 4-6 | JSS74, JSS75 |
| **JS10.8** `bun:sqlite` | `go/arbace/js/bun/sqlite` (apart: only the Bun driver links ci and `arbace/clib`): `Database` (`:memory:`, files on a mount, `readonly`, `create`, `strict`, `safeIntegers`), `query`/`prepare` with their cache, `Statement`'s `run`, `all`, `get`, `values`, `iterate`, `columnNames`, `paramsCount`, `as(Class)`, named and positional bindings, `transaction` (`deferred`, `immediate`, `exclusive`, nested savepoints), `serialize`/`deserialize`, `loadExtension` refused, `fileControl`, the errors with `code` and `errno`, `using`/`Symbol.dispose`; over clib's SQLite (JSS73 (a)) as pysqlite3 is, its callbacks by `ci.Natives` | the in-process tests of `js/bun/sqlite` (`sqlite.test.js` 222 tests, `column-types.test.js`, `sql-timezone.test.js`) | a `get` that returns the last row (fails); `safeIntegers` ignored (the BigInt tests fail) | 2-3 | JSS73 |
| **JS10.9** the sandbox and the child `bun` | JSS75's limits as `bin/jsi bun`'s defaults (mounts, loopback only, declared environment, no child but Arbace's own executable, a CPU and wall cap); `Bun.spawn`/`spawnSync` and `node:child_process` for the one executable JSS76 allows: `bunExe()` names Arbace's Bun driver, whose command line answers `bun FILE`, `bun -e CODE`, `bun run FILE`, `bun test FILE` (the reporter's lines as Bun prints them, for the tests that read them); everything else refused with ENOENT | the selection's tests that spawn `bunExe()` for `-e`, `run` or a fixture (JSS76 (c)) | a spawn of `/bin/sh` (refused: must fail); a `bun test` child whose summary line is changed (the reporter's tests fail) | 2-4 | JSS75, JSS76 |
| **JS10.10** JS10's exit | the survey's JS10 exit: Arbace's Bun samples pass by their tests (`test/js/bun-apps/`: a server, a SQLite app, a CLI, a test suite), `js/bun/test`'s selected files pass or are classed; the essential subset (`test/js/essential-bun.txt`) | | all of the above held together | under 1 | the above |
| **JS11.1** Bun's selection at eval | the corpus `:bun` in `test/js/corpora.edn` (§17.3, the pin above), `bin/jsi bun check` (`bin/lib/jsi/bun.bash`): JSS71's files each run in a fresh process of the Bun driver in its sandbox, their tests judged by their own `expect` calls through `bun:test`'s report (`arbace.js.check bun`), `expectations.txt`'s Linux lines honoured, `flaky-tests.txt` read as Bun's own; the read and print levels over every test file of the tree (§17.1, 7: 2,347 of 2,348 parse) as a corpus part of `bin/repr-js check` | `test/js/check-bun.edn` (a row a test), `divergences-bun.edn`, `controls-bun.txt`; `read-results.edn`'s and the round trip's Bun part | every family's control of §17.3 | 3-5 | JSS71, JSS72, JSS77, JSS78, JSS79 |
| **JS11.2** Bun's selection at AOT | the selection's units (the tests, `harness.ts`, the layer's TypeScript, the fixtures they import) built by js2g into programs by shape (JS9.4's), each file's run as at eval, the AOT rule (no unit known at build entered on the machine) | `test/js/check-bun-aot.edn` (the eval record's verdicts case for case), `divergences-bun-aot.edn` | eval's controls run by the AOT programs; `as-interpreted` over a Bun file (must be refused) | 2-3 | JS11.1 |
| **JS11.3** the guestbook | `test/js/bun-apps/guestbook/` (JSS21 (a)'s app): a `Bun.serve` + `bun:sqlite` app in TypeScript that serves JS3's page build (`bin/js page test/js/web/scene`'s files, byte for byte their `expected.sha256`) and a guestbook (`GET /api/entries`, `POST /api/entries`, a SQLite file on a mount) the page's panel shows; built by `bin/jsi program --bun` (JS9.5's with the Bun layer and clib's SQLite linked) into one static executable; its check starts it in the sandbox on a loopback port, fetches the page's files and compares their digests, posts and reads entries, stops it and starts it again on the same database | `test/js/programs-results.edn`'s `guestbook` row; the Mac's checklist line (the page and the guestbook in Safari and Chrome, by hand, JSS70's file) | the page's files served with one byte changed (must fail); the database not kept across the restart (must fail); the executable started with `--allow-net` off and an external fetch in the app (must be refused) | 2-3 | JS10.7, JS10.8, JS9.5 |
| **JS11.4** JS11's exit | every row passing or classed at eval and AOT; the essential subsets (`essential-bun.txt` over both records); JS12's fragment's `jsi-bun` and `jsi-bun-aot` steps measured; the third pitch shown | | all of the above held together | under 1 | the above |

**JS10, estimated**: 27-42 working days (the slices' sum, the exit as 1), of which JS10.1-JS10.6, which wait for no ruling, 18-28.
**JS11**: 8-12, after JSS71 and JSS72. §17.6 sets them against the survey's 15-25 and 6-12 and the clock.

### 17.3 What the records cover

- `test/js/corpora.edn` gains `:bun` at JS11.1 (JS10.2 if its rows come first): `:repo "https://github.com/oven-sh/bun.git"`,
  `:tag "bun-v1.4.5"`, `:commit "a7733435cf40429e3b35c36072769df2052b80f1"`, `:tree "07b8065b8d89d64ac30b2bb326b3a18b43450efc"`,
  `:commit-date "2026-11-19T07:40:45Z"`, `:fetch` shallow (as fetched), `:select` JSS71's directories'
  `**/*.test.{ts,js,mjs,cjs,mts}` with their fixtures, `harness.ts`, `preload.ts`, `tsconfig.json`, `bunfig.toml`,
  `expectations.txt`, `flaky-tests.txt` and `src/js/internal-for-testing.ts` (a source the tsconfig maps, read only if JSS71 keeps
  its tests), `:count` measured at the pin, `:license` each subtree's (§17.1, 6), `:levels [:read :print :eval :aot]`,
  `:until "JS11"`; read in place from the store, never committed (JSS68 (a)'s rule, as test262 is).
- `test/js/check-bun.edn` (eval) and `check-bun-aot.edn` (AOT): one row a test, `[ID RESULT REASON]` in §11.7.3's form, the ID
  the file's path under `test/` and the test's `describe` path and name (`js/bun/sqlite/sqlite.test.js > Statement > get`), a
  repeated name numbered in its file's order (`#2`); RESULT `pass`, `fail`, `skip` (the file's own condition), `todo`; plus one row
  a file for its load (`FILE > (load)`: a file that does not load fails every test in it, and its reason is the load's). Bun's
  verdict is the test's `expect` calls; a `skip` or `todo` is the file's own and counts as Bun's (recorded, not a failure, outside
  the denominator as n/a, Bun's own ruling); `expectations.txt`'s `[ LINUX ]` and unconditioned lines take the file out by Bun's
  own rule (its rows `skip`, REASON the line); a file of `flaky-tests.txt` is judged as any other, and `:bun-flaky` takes by name
  a row of such a file that really varies here (JSS98 (a)).
- `test/js/divergences-bun.edn` (goi's format): `:parked` by API (`bun:ffi`, napi, `Bun.build`, `$`, `Worker`, `HTMLRewriter`,
  `bun:internal-for-testing`, JSX... by survey §10.2 and JSS19's rulings: n/a), `:spawns` (a child other than JSS76 allows),
  `:network` (a host outside the machine, JSS75), `:container` (Docker), `:npm` (JSS77), `:bun-flaky`, `:engine-extension`
  (`Error.prepareStackTrace`, `ShadowRealm`: what Bun's engine adds beyond test262's record), each with its decision; `:pending`
  for the layer's gaps while JS10 runs, empty at JS11.4.
- `test/js/controls-bun.txt` (wai's format): a test file run with one `expect` inverted (must fail); a file's report judged by
  another file's (must fail); a snapshot one byte off (must fail); a `skipIf` condition forced the other way (the rows change:
  must fail); `expectations.txt` ignored (its Linux file runs: must fail as Bun says it does); `_check/` lines (the same subjects
  unchanged pass).
- `test/js/bun-apps/` (Arbace's own: the samples of JS10.10, the guestbook) with `want.out` each and their rows in
  `test/js/bun-results.edn` (`app/NAME`) and `programs-results.edn` (the guestbook's executable).
- The read and print levels: Bun's test files beside test262's and TypeScript's in `read-results.edn` and the round trip's record,
  judged as TypeScript's are (§9.6: read, printed `:full` byte for byte, read again equal), JSX's three files classed with JSX.
- Nothing of JS10 or JS11 enters `check-eval.edn` or `check-aot.edn`: a Bun test is not test262's.

### 17.4 Decided here (design choices, each argued)

- **The layout** (JSS22's spellings, §11.9's rule): `go/arbace/js/bun` (the layer), `go/arbace/js/bun/sqlite` (`bun:sqlite`'s
  glue, apart so that only the Bun driver links ci and `arbace/clib`), `go/arbace/jsi/bun` (the driver, package main; jsi's own
  build `./jsi/` never compiles `arbace/clib`, `arbace/ci` or `net`'s server: `jsi_key` already hashes `go/arbace/js` and
  `go/arbace/jsi` whole, so the Bun driver's key, `bin/lib/jsi/bun.bash`'s, adds ci's, clib's and Go's `VERSION`, as the shim's
  adds wai's, and jsi's own key and print leave the driver's paths out), `js/bun/` (the layer's TypeScript: `bun:test`, the Node
  modules written in TypeScript; outside every key's roots, `bin/lib/version.bash`'s line 91, embedded into the driver by go:embed
  at its build and hashed by its key), `test/js/bun-apps/`, records under `test/js/`. Every path under `arbace_crop_paths`'
  JavaScript lines or outside every key's roots: `arbace_crop_paths`, CLAUDE.md's lists and the seven keys stay as they are.
  `arbace/js/` keeps `.ae` alone (CLAUDE.md: `arbace/` holds only `.ae` files), so the survey's `arbace/js/bun/*.ts` becomes
  `js/bun/*.ts`.
- **The layer is rt's protocol objects** (JSS32 (a)), as the page world is, and shares its classes: `URL`, `URLSearchParams`,
  `Blob`, `Response`, `TextEncoder`, `TextDecoder` move from `go/arbace/js/page` into a package both import (`go/arbace/js/web`,
  the WHATWG part), the page world's records unchanged (`bin/jsi page --check`, `shim --check` equal byte for byte at the move).
- **Go forms or TypeScript, by where the work is**: I/O, crypto, compression, encodings, `Buffer`'s bytes, the HTTP engine,
  SQLite's glue and the streams' queues in Go forms (speed, and Go's libraries do the work); the pieces whose semantics are
  JavaScript's own (`bun:test`, `EventEmitter`, `assert`, `util.inspect`'s walk, `stream`'s Node classes over the Go queues) in
  TypeScript in `js/bun/`, run by jsi and compiled by js2g at AOT like any unit. Rejected: Bun's own `src/js` vendored per module
  (JSS19 (c)): its modules call 150 JavaScriptCore intrinsics and C++ and Rust bindings (§17.1, 1), so a port would be a rewrite
  against a second engine's internals; Node's `lib/` is not on the host (a fetch, and its own `internalBinding` layer).
- **`bun:test` in TypeScript** (survey §10.4): its semantics are JavaScript's (equality, matchers, messages), it runs on jsi and
  is compiled at AOT, and Bun's own `js/bun/test` files judge it. Its report is the judge's input and holds no engine's verdict: a
  test passes when its body and hooks complete without an `expect` failing and its `expect.assertions` count holds.
- **The harness is Bun's, run as it is**: `harness.ts` (2,632 lines) and `preload.ts` loaded from the tree through
  `tsconfig.json`'s `paths`, their top level answered by the layer (§17.1, 3); a helper that needs a parked API fails only the
  tests that call it (`describeWithContainer` skips as Bun's does without Docker: `isDockerEnabled()` false). Rejected: the
  survey's §10.5 fallback, a thin replacement for the helpers the selection uses: 121 exports, and their semantics are what the
  tests assume.
- **Per test, not per file**: the selection is by directory and file (JSS71), the verdict by test (§17.3), and a test that
  reaches a parked API is classed by its reason (the call's error names it: `ENOENT` for a refused spawn, `ReferenceError` for a
  parked global), so that `sqlite.test.js`'s 222 tests are not lost to its one `Worker`. A file whose top level reaches a parked
  API (`bun:internal-for-testing` imported at the top) fails at load and is classed whole.
- **The event loop and the clock**: one agent a process, as jsi's; Go goroutines do the I/O (accept, read, write, the database's
  work when it is long) and post their completions into the agent's job queue, so JavaScript runs on one thread as Bun's does. The
  clock is real for I/O and virtual for timers when nothing is pending: with no socket, child or file operation outstanding the
  loop advances the clock to the next timer at once (a `setTimeout(f, 5000)` costs no wall time), with one outstanding it waits in
  real time. Date.now and performance.now read the same clock, the virtual milliseconds, which a read advances by the real time spent since the clock was last read or moved
  (never going back; a timer set after a read is due that much later), so that a busy wait on either ends (JS11.4: `while (Date.now() - start < 30) {}`). A run without I/O is then a function of its inputs, as the page world's (§16.4), and the tests' timeouts (5,000 ms)
  are not shortened where they wait on a socket. Rejected: the page world's virtual clock alone (a server's reply never arrives in
  virtual time), real time alone (the timer tests would take their written seconds: `js/web/timers`).
- **node:zlib's brotli and zstd are the libraries** (JS11.4 round 2): google/brotli 1.1.0 and facebook/zstd 1.5.7, the C built by ci's
  builder into node programs and run through arbace/clib by the glue `go/arbace/js/bun/ccomp` (natives `arbace:native/ccomp`, registered by
  `bun.RegisterNative`: Bun's NativeBrotli.rs and NativeZstd.rs contexts, a state, its parameters, one step of work over the caller's
  windows), interpreted: their bytes and errors are the libraries', as Bun's. Zstd's program is pyi's (`go/arbace/clib/zstd`); brotli's is
  `bin/lib/jsi/ccomp.bash build brotli` (the node program's constant initializers made data, 140 MB of stores to 8 MB), its package in the
  crop's own paths (`go/arbace/js/bun/brotli`, out of every key; nothing new under `go/arbace/clib/`, goi's table unchanged). The cost is
  interpretation: zstd level 19 of 1 MB of random bytes takes 22 s and brotli quality 11 of 2 MB 14 s (about 70 times the native), so the
  zlib tests that spawn such jobs by the dozen (reset-race, workers with a dictionary) are over their budget; compiled C (`compiled=1`, an aot
  package in goi's table) would move gate_key and is not done.
- **The sandbox is the default** (JSS27 (a), JSS75): checks always run sandboxed; a person running an app opens what it needs by
  flags (`--mount`, `--allow-net`, `--allow-env`, `--allow-run`), as Deno's do. It costs little because every host object is
  Arbace's.
- **A child's signals are Bun's child's** (JS10.9, 2026-12-19): Bun's spawn resets every signal to SIG_DFL in the child before
  its exec (oven-sh/bun at bun-v1.4.5, `src/jsc/bindings/bun-spawn.cpp`, lines 312-321, 476 and 478), so an ignore the parent
  inherited never reaches a child. The child here is the driver, a Go program, and Go keeps an inherited SIG_IGN for SIGHUP and
  SIGINT while os/exec cannot reset one; under the gate, whose steps run as background jobs (SIGINT and SIGQUIT ignored, SIGHUP
  too under nohup), `spawn/caps`' children survived `killSignal: "SIGINT"` and `"SIGHUP"` (GG5's fourth clean run). So a driver
  started as a child (`JSI_BUN_DEPTH` > 0) first sets every signal it finds ignored to SIG_DFL by a raw rt_sigaction
  (`ResetChildSignals`, `go/arbace/js/bun/spawn.ae`; the top-level driver keeps its ignores, as Bun does). `bin/jsi bun --check`
  starts every case with SIGHUP and SIGINT ignored (`bin/lib/jsi/bun.bash`'s `bun_sig_ignored`), the gate's dispositions by hand
  too, so `spawn/caps` proves the reset in every run; `_control/spawn-child-signals-kept` (the driver's `--fault
  child-signals-kept`, passed to the child, skips the reset) must fail.
- **What stays out** (survey §10.2, unchanged): `Bun.build`, `$`, `bun:ffi`, Node-API, `Bun.Transpiler` beyond the stripper,
  `HTMLRewriter`, `Bun.WebView`, `Bun.SQL`, `Bun.redis`, S3, `Worker` and `worker_threads`, `bun install`, JSX, `bun:jsc` beyond
  its stubs, `Bun.plugin`, `Bun.password` (no bcrypt or argon2 in Go's std: a later slice with a port, or `golang.org/x/crypto` by
  pin), HTTP/2 and HTTP/3, `node:http2`, `node:cluster`, `node:inspector`, `node:vm` (a realm per context is possible later: rt
  has realms).

### 17.5 The cells

JS10 and JS11 move **none of the row's cells before JS12**, nor its maturity or independence: the row is on the branch line (JSS2
(a)) and enters `cells.edn` at JS12. By JSS65 (a) (the user, 2026-12-12: every source of the row before the milestone's tag, Bun's
tests among them; the tag waits for JS11), at JS12 the row's cells take Bun's records as sources beside test262's: `[:js :eval]`
`test/js/check-bun.edn` (unit "tests", reader `:asm-rows :class-of :reason`, classes `divergences-bun.edn` with eval's
`:kind-map`), `[:js :aot]` `check-bun-aot.edn`, `[:js :read]` and `[:js :print]` the Bun part of the read and round-trip records.
Completeness counts Bun's tests with their classes: the parked APIs (`:parked`), the containers, the npm packages and Bun's flaky
files n/a by the rulings that make them so (JSS71, JSS77, JSS19 (a)); the rest must pass. Independence
stays 1 at eval and AOT under JSS72 (a) (the judge is the tests' own `expect` calls through Arbace's `bun:test`, no engine); a
recorded run of `bun` (JSS72 (b)) would make those cases' judge an oracle's, 0.5 by CROPS-SCORE's mixed rule. Maturity gains
`controls-bun.txt` and the steps `jsi-bun` (the essential subset, in the crops tier) and `jsi-bun-full` (the selection at eval and
AOT, nightly) in JS12's fragment.

### 17.6 Re-estimated

The survey gave JS10 15-25 working days and JS11 6-12 (21-37 together). By the slices: **JS10 27-42** and **JS11 8-12** (35-54).
JS10 is larger for four reasons the survey did not count: the child `bun` (half of the test files start Bun's own executable,
§17.1, 5: JS10.9's 2-4, a command line and a reporter to answer); the wire (55 of the HTTP directories' 147 files read the
server's bytes, so the server is Arbace's own HTTP/1.1, not Go's `net/http`: about 2 of JS10.7's 4-6); Node's modules (1,519 test
files import one: JS10.4's 5-8, of which `Buffer`, `fs` and `stream` most); and the per-test judge with Bun's harness running
unchanged (JS10.3). JS11 is as the survey had it: the AOT pipeline exists (JS9), and the single executable too (JS9.5). By the
clock (§16.6's rate: 20-34 minutes of wall a working day on JS4 to JS9.3), 35-54 days are about 12-31 hours; JS10.1-JS10.6 (18-28
days) wait for no ruling, about 6-16 hours; JS10.7-JS10.9 and JS11 wait for the user (JSS71-JSS79), and the third pitch's Mac
checklist for the user's hands.

### 17.7 Questions for the user

- **JSS71 The selection's scope (JSS20, restated).** Facts (§17.1, 2, 5): 2,350 test files, 1,235 of which start `bun` itself and
  1,314 a child of some kind, 88 a container, 217 an npm package; the in-process directories hold 537 test files and about 9,800
  `test(`/`it(` calls (`js/bun/{test,sqlite,io,glob,cookie,http,util,toml,resolve}` 276 files, about 5,710 calls;
  `js/web/{fetch,url,encoding,timers,streams,request,abort,crypto,console,util}` 119, about 2,050;
  `js/node/{path,url,util,events,assert,fs,string_decoder,timers,stream,os,zlib,crypto}` 126, about 1,830; `js/deno/` 16, about
  240), 254 of whose files spawn `bunExe()` somewhere. (a) Those 537 files, judged per test, the tests that reach a parked API
  classed; (b) the survey's narrower list (`js/bun/{http,sqlite,io,test,util}`, `js/web/{fetch,url,encoding,timers}`: 316 files);
  (c) every test file (2,350) with the classes doing the work. *Recommended: (a)*, (b)'s directories first as JS10's slices reach
  them; (c) would record about 1,800 files whose tests are mostly the CLI's, the bundler's and the installer's, all parked. Blocks
  JS11.1 and the Bun rows of JS10.2-JS10.8.
- **JSS72 The judge.** Facts (§17.1, 4): Bun's runner has no per-test expectations; `expectations.txt` holds 4 lines,
  `flaky-tests.txt` 104 files; each test's verdict is its `expect` calls, its skips its own conditions. (a) The tests' own
  verdicts through Arbace's `bun:test` at check time, Bun's skip conditions and `expectations.txt` honoured, `flaky-tests.txt` a
  class; (b) a recorded run of `bun` 1.4.5 (its musl release binary by pin, JSS34 (a)'s way: the oracle tier's host `:bun`, a pack
  `js-bun-runs`) as the reference, each test judged against Bun's own outcome on Linux; (c) (a) at check time and (b) at the
  oracle tier, a test where the two disagree examined (Bun failing its own test on Linux becomes a class, not a jsi failure).
  *Recommended: (c)*, with (a) alone until the fetch: independence 1 at check time, and the record answers what no file says
  (which tests Bun itself fails on aarch64 musl). The fetch needs the user's word (JSS24). Blocks JS11.1's judge.
- **JSS73 The SQLite engine.** Facts (§17.1, 9): clib's SQLite 3.50.4 is committed as ci's node program and serves pyi's
  `_sqlite3` (interpreted through ci, or compiled by cf2g); Bun ships 3.54.1 in its tree (public domain); no test compares the
  version. (a) clib's 3.50.4 with `bun:sqlite`'s glue over it as pysqlite3 is (one SQLite for the two crops); (b) a second node
  program built by `bin/pyi-clib` from Bun's own 3.54.1 amalgamation at the pin (8.3 MB more of forms, about 8 minutes and 8 GB to
  build, measured for 3.50.4); (c) an SQLite of Arbace's own in Go forms. *Recommended: (a)*, (b) only if a test's behaviour
  differs by the version (then a class first, and the re-pin of both crops a decision of its own); (c) is months. Blocks JS10.8.
- **JSS74 The HTTP engine.** Facts (§17.1, 5): 147 test files in `js/bun/http` and `js/web/fetch`, 96 with `Bun.serve`, 55
  speaking raw sockets; Go's `net/http` canonicalizes header names on the wire, writes its own defaults (`Date`, `Content-Type`
  sniffing, `100 Continue`) and reads requests through its own limits. (a) Arbace's own HTTP/1.1 server and client in Go forms
  over Go's `net`, `bufio` and `crypto/tls`, written from RFC 9110 and 9112 to Bun's observable behaviour (header names kept as
  given), WebSocket from RFC 6455; (b) Go's `net/http` server and client, the raw-socket tests classed; (c) `net/http`'s client
  for `fetch` and (a)'s server. *Recommended: (a)*: the wire's bytes are what the raw-socket tests judge, and an own engine is
  about 3,000 lines of Go forms (an estimate from `net/http`'s server and transport cores) against classing a third of the HTTP
  files. Blocks JS10.7.
- **JSS75 The sandbox's limits (JSS27, restated).** Facts (§17.1, 5): 536 test files listen on or connect to loopback, 11 fetch a
  host outside the machine, 831 make temporary directories. (a) Checks always sandboxed: the test's directory and its fixtures
  read-only, one temporary mount read-write a file (`tempDir` under it), loopback only, the environment `bunEnv`'s, no child but
  JSS76's, a CPU-time and wall cap a file (as `bin/lib/limit.bash`'s); a person opens what an app needs by flags; (b) the network
  open for the 11 files at the oracle tier only; (c) Bun's behaviour (everything open). *Recommended: (a)* with (b): the 11 files
  `:network` at check time. Blocks JS10.7 and JS10.9.
- **JSS76 The child `bun`.** Facts (§17.1, 5): `bunExe()` is in 1,235 test files, 254 of the 537 of JSS71 (a), 39 of `bun:test`'s
  own 80; Bun's harness returns `process.execPath`. (a) `bunExe()` names Arbace's Bun driver, whose command line answers
  `bun FILE`, `bun -e`, `bun run` and `bun test` (its reporter's text as Bun prints it); (b) refused: every spawning test classed
  `:spawns`; (c) (a) for `bun FILE`, `-e` and `run`, `bun test` only for the reporter's tests JSS71 selects, the CLI's other verbs
  (`build`, `install`, `x`, `pm`, `lint`...) refused. *Recommended: (c)*: the children are Arbace's own executable (the survey's
  "`Bun.spawn` only for Arbace's own executables at first"), and the reporter's text is what `bun:test`'s own tests judge. Blocks
  JS10.9.
- **JSS77 The npm packages.** Facts (§17.1, 3): `test/package.json`'s 105 dependencies are not in the tree; 217 test files import
  one (103 in `js/third_party`); `test/bun.lock` pins them by integrity hash. (a) Out: those files classed `:npm`, no fetch; (b) a
  pinned subset fetched from the lock (each tarball by its integrity hash, licences read before) when a slice wants it; (c) all
  fetched now. *Recommended: (a)* for JS10 and JS11, (b) later if a pitch wants an app on a popular package. The 38 `node_modules`
  fixtures committed in Bun's tree are read in place under (a). Blocks nothing of JS10; JS11.1's classes.
- **JSS78 The subtrees the selection may read.** Facts (§17.1, 6): Bun's tests MIT; inside `test/` Node's tests (MIT), Deno's
  (MIT), Jest's `spyMatchers` (MIT), wpt's fixtures (BSD-3), test426 (Ecma's BSD), typescript-go's (Apache-2.0), the formatters'
  (MIT), and `js/bun/jsc-stress` (BSD-2, derived from WebKit's JSTests). (a) Every subtree whose licence is MIT, BSD or
  Apache-2.0, read in place and never committed, the corpus entry's `:license` naming each, but `js/bun/jsc-stress` (WebKit's: the
  survey's §2.5 reads "never WebKit's"); (b) Bun's own MIT tests only (`js/deno`, `js/node/test`, the Joyent-headed files and
  wpt's fixtures out); (c) all, `jsc-stress` too. *Recommended: (a)*: nothing is distributed (JSS68 (a)'s rule), the licences are
  permissive, and `jsc-stress` is an engine's stress set, not a Bun API's. Blocks JS11.1's `:select`.
- **JSS79 Node's own test scripts.** Facts (§17.1, 2, 4): 3,830 Node-style scripts (`js/node/test/{parallel,sequential}`,
  `js/bun/test/parallel`), each judged by its exit status (Node's `common` module's `mustCall` counters and `assert`), 3,662 of
  them Node's own `parallel/` tests (MIT). (a) Out of JS11; a later slice (after JS10.4's modules) as a corpus of its own judged
  by exit status, the Node API's breadth measured there; (b) in JS11.1. *Recommended: (a)*: most need `child_process`, `net`,
  `http`, `worker_threads` or `cluster`, and their judge (status 0) is coarser than `bun:test`'s. Blocks nothing.

JSS71 and JSS72 block JS11.1 and the Bun rows of JS10.2-JS10.8; JSS73 blocks JS10.8, JSS74 JS10.7, JSS75 JS10.7 and JS10.9, JSS76
JS10.9; JSS77-JSS79 settle JS11.1's classes and `:select`. JS10.1-JS10.6 wait for none of them (they record Arbace's own samples
first). The guestbook (JS11.3) is JSS21 (a)'s app as the survey's §11 named it, "a guestbook or a scoreboard": the guestbook is
planned here (one table, two routes, the page's panel shows it), the scoreboard its variant if the user prefers it.

**Ruled** (the user, 2026-12-12, about 11:00 UTC, through main), all as recommended: **JSS71 (a)**: the 537 in-process test files,
judged per test, the tests that reach a parked API classed; (b)'s directories first. **JSS72 (c)**: at check time the tests' own
verdicts through Arbace's `bun:test` (Bun's skip conditions and `expectations.txt` honoured, `flaky-tests.txt` a class); at the
oracle tier a recorded run of `bun` 1.4.5: the user gives the word to fetch Bun 1.4.5's musl release binary by pin, JSS34 (a)'s
way (the host `:bun`, the pack `js-bun-runs`, never installed and never in the essential gate), its licence (MIT, and what the
binary links) reported to main before the pack's records are committed (JSS68's rule). **JSS73 (a)**: clib's SQLite 3.50.4, shared
with pyi; a behaviour that differs by the version is a class first, and a re-pin is a decision of its own. **JSS74 (a)**: Arbace's
own HTTP/1.1 server and client in Go forms, from RFC 9110 and 9112 (WebSocket from RFC 6455), header names kept as given. **JSS75
(a) with (b)**: checks always sandboxed; the 11 files that reach a host outside the machine classed `:network` at check time and
open only at the oracle tier. **JSS76 (c)**: `bunExe()` names Arbace's Bun driver for `bun FILE`, `bun -e` and `bun run`,
`bun test` only for the reporter's tests JSS71 selects, every other verb refused. **JSS77 (a)**: the files that import an npm
package out, classed `:npm`, nothing fetched; the 38 `node_modules` fixtures of Bun's tree read in place. **JSS78 (a)**: every
MIT, BSD or Apache-2.0 subtree read in place, each named in the corpus entry's `:license`; `js/bun/jsc-stress` left out. **JSS79
(a)**: Node's own test scripts out of JS11, a later corpus of their own judged by exit status. The guestbook stays JS11.3's app
(the scoreboard not asked for). And JS8.2's bridge (§16, the user the same day): kept as decided, jsi's own `//go:wasmimport jsi`
functions over a handle table and `//go:wasmexport` callbacks, no `syscall/js`, `gate_key` unmoved; if the callbacks cannot work,
the slice stops and reports.

**As built: JS10.1** (queue 663, 2026-12-12; js101-1212 at 130e6df04, merged d895a826e).

The host and the driver:
- `go/arbace/js/bun` (package `bun`) is jsi's host for a Bun process as rt protocol objects, beside the page world. It
  provides:
  - the module host and the import.meta host;
  - console;
  - timers on a virtual clock with an event loop;
  - the mounts.
- Its driver `go/arbace/jsi/bun` (`bin/jsi bun run [--mount GUEST=HOST[:ro]]... [--cwd GUEST] [--conditions NAME]... FILE`,
  `bin/lib/jsi/bun.bash`) is built apart under its own key (its forms, js's less `page/wasm`, Go's VERSION) into
  `.tmp/jsi/bun`. jsi's key and print leave `js/bun` and `jsi/bun` out, and so does the shim's: jsi's key is unchanged.
- Without `--mount`, FILE's directory is `/app`, read-only.
- Nothing outside the mounts is read (JSS75 (a)). A path that leaves them is refused with `ERR_ACCESS_DENIED`, however it is
  spelled, and so is a symlink whose target leaves its mount.
- `run` is one verb of the driver's command line, so `bun FILE` and `-e` (JSS76 (c)) are one case more each.

Resolution follows Bun's documented algorithm, with the data the docs leave open taken from Bun's
`src/bundler/options.rs` for target bun:
- the conditions `import`/`require`, `bun`, `node`, `node-addons`, `--conditions`, `default`;
- four extension orders: import, require, and import and require inside `node_modules`.

It covers:
- relative and absolute paths and `file:` URLs;
- a `.js` specifier naming a `.ts` file;
- directories through `main`, index files and `module`;
- `exports` and `imports` by Node's algorithm (condition objects in file order, arrays, null targets, patterns by the
  longest prefix) and self-reference;
- `node_modules` upward;
- `tsconfig.json`/`jsconfig.json` read as JSONC with a relative `extends`, for `paths` and `baseUrl` (not inside
  `node_modules`);
- the builtins: Node's names bare and `node:`, the `node:`-only names, `bun`, `bun:*` and Bun's replaced packages. They go to
  a registry of host modules in which JS10.1 provides `node:module` (`createRequire`, `isBuiltin`, `builtinModules`). Every
  other builtin is refused naming it (`ERR_BUILTIN_NOT_PROVIDED`); an unknown `node:`/`bun:` name gives
  `ERR_UNKNOWN_BUILTIN_MODULE`.

Loading:
- TypeScript is stripped as it loads by jsi's strip, with no stage 0. Legacy decorators are accepted only with tsconfig's
  `experimentalDecorators`, and Arbace's own `__decorate`/`__param` are appended. A `.cts`'s `export =` is turned into
  `module.exports`.
- JSX is refused (JSS1).
- CommonJS runs in Bun's wrapper and is evaluated at load. It has `module` (id, filename, paths, loaded), `require.resolve`
  with `paths`, `require.cache` (a deletion evaluates again), `require.main`, and the free `__dirname`/`__filename`.
- Interop goes both ways. An import of CommonJS gives `module.exports` as default and its keys as named exports. Bun's
  `__esModule` rule applies, from `test/js/bun/resolve/esModule-annotation.test.js`'s fixtures: outside `"type": "module"`,
  default is `exports.default` and `__esModule` is not exported. `require` of an ES module returns its namespace (top-level
  await refused).
- `import.meta` has `dir`, `dirname`, `file`, `filename`, `path`, `url`, `main`, `require` and `resolve`.
- JSON, JSONC, TOML and text imports are chosen by extension or by the `type` attribute. TOML is Arbace's own reader of TOML
  1.0.0, with date-times as `Temporal`'s and integers beyond ±(2^53-1) refused.
- rt has no hook. The host's modules (CommonJS views, data files, builtins, the scope of an ES module's free `require`) are
  module texts it writes, reading `import.meta.values`.

Records:
- Arbace's own samples `test/js/bun-apps/{modgraph,cjs-esm,ts-paths}` (rows `app/`) and jsi's own Bun cases
  `test/js/own/bun-*` (8, rows `own/`; directories, so the `arbace-own` read corpus is unchanged). Each is judged by its
  statement in `test/js/bun-results.edn`, 11 of 11 pass, by `arbace.js.bun`; classes `test/js/divergences-bun.edn`, none.
- `test/js/controls-bun.txt`: 5 lines, held. They cover the exports conditions swapped in a copy (twice), the sandbox sample
  with its directory mounted at `/`, and two `_check` lines.
- None of Bun's tests is recorded (JS11.1).

**As built: JS10.2** (queue 663, 2026-12-12; js102-1212 at 3434ef1db, merged 7aa8d69ee). bun:test is Arbace's own TypeScript,
js/bun/test.ts, embedded into the Bun driver as `lib/test.ts` (its digest in go/arbace/js/bun.ae's `:embed-files`) and served by
the host's registry as the builtin `bun:test`. Its host object (go/arbace/js/bun/runner.ae) gives it the report, the snapshot
files' text, mock.module's overrides (honoured by import and require), a promise's state and setSystemTime on the layer's clock.

`bin/jsi bun test [--report FILE] [--timeout MS] FILE...` runs each file as Bun's runner does: the file is loaded and its tests
collected, then they run in order on one agent (concurrent included), with the event loop driven on the virtual clock and a 5,000
ms default timeout. An uncaught error or unhandled rejection fails the running test. The report has one line per test, `PATH >
describe > name<TAB>pass|fail|skip|todo<TAB>REASON`, plus a `(load)` line per file.

It covers:
- describe/test/it and their modifiers;
- the four hooks and onTestFinished;
- expect, with every matcher bun-types lists, deepEquals for toEqual and toStrictEqual, the asymmetric matchers, extend,
  assertions and unreachable;
- mocks, spyOn and mock.module;
- expectTypeOf as a no-op;
- snapshots checked against the committed `__snapshots__` files and never written.

It refuses by name the fake timers and requireActual. aroundEach, which §17.2's row names, does not exist in Bun 1.4.5 (its docs,
tests and bun-types' test.d.ts at the pin have none), so it is not provided.

Arbace's own suite is test/js/bun-apps/tests. Each test's verdict is a `test/...` row of test/js/bun-results.edn, judged against
`want.report`. Four controls must each fail: an inverted expect, a snapshot changed by one byte, a `.failing` test that passes,
and a test judged by another's statement.

Bun's js/bun/test files read in place, measured and not recorded: 18 of 80 load, and their tests pass 91 of 94. The rest wait for
the builtin `bun`, `process` and harness (JS10.3), Node's modules (JS10.4), WHATWG (JS10.6) and bunExe (JS10.9).


**As built: JS10.8** (queue 663, 2026-12-12; js108-1212 at c43d3002b, merged onto JS10.2 by jsm108-1212 07fe7908e with 0467d01ff's
fixes, merged 6638822e1). `bun:sqlite` is `go/arbace/js/bun/sqlite` (`codes`, `sqlite`, `wrapper`), registered beside the Bun host
by `bun.RegisterBuiltin`. That is the host's one seam for builtins of their own (`js/bun/ext.go`: `builtinFor` and `builtinValue`
fall back to the registry, after the host's own `bun:test`, JS10.2). Only the Bun driver imports it, so only the driver links ci,
crt, `arbace/clib` and SQLite 3.50.4's node program `arbace/clib/sqlite`, which is shared with pyi and unchanged (JSS73 (a)).
`bin/lib/jsi/bun.bash`'s `bun_sqlite_links` puts them in the driver's key and print; jsi's and the shim's keys are unmoved. The
driver is 18.3 MB, against 9.2 MB before; built from forms with its rows, it takes 12 s on a warm Go cache.

The Go half holds the handles, steps statements, binds and reads values through clib's calls, with doubles through pysqlite3's
glue helpers (`ci.Natives` for `strerror`). The JavaScript half, a script evaluated in the realm over the native object, holds the
classes. This follows Bun's documented API:
- `Database` (`:memory:`, files, `readonly`, `create`, `strict`, `safeIntegers`, `open`, `deserialize`), with `query`'s LRU cache
  of 20, `prepare`, `run`/`exec`, `serialize`, `fileControl`, `close(false|true)`, `transaction` with
  `deferred`/`immediate`/`exclusive` and nested savepoints, and `using`;
- `Statement`'s `run`, `all`, `get`, `values`, `iterate`, `as(Class)`, `safeIntegers`, `columnNames`, `columnTypes` (an Error on a
  statement that writes), `declaredTypes`, `paramsCount`, `native` (Bun's native object's view: `columns`, `columnsCount`, ...),
  `toString` and `finalize`;
- named and positional bindings;
- `SQLiteError` with the extended code's name as `code`, its number as `errno`, and `byteOffset`.

Refused: `loadExtension` (`ERR_NOT_SUPPORTED`, because SQLite omits loadable extensions), `function` and `aggregate`.
`setCustomSQLite` returns false.

Files go only through the mounts. A guest path maps to its host file, and outside the mounts the open is `SQLITE_CANTOPEN`. On a
read-only mount a database opens read-only: writes fail `SQLITE_READONLY` as on Bun's read-only file, and a missing file is
`SQLITE_CANTOPEN`. Temp storage is in memory, so nothing is written outside the mounts.

Records: Arbace's own samples `test/js/bun-sqlite/{basics,bigint,errors,files,native,transactions}`, rows `sqlite/NAME` in
`test/js/bun-results.edn` (6 of 6 pass), run in a scratch writable mount. Controls (`JSI_BUN_SQLITE_FAULT`): a `get` returning the
last row, and `safeIntegers` ignored; both fail as they must.

Bun's own `test/js/bun/sqlite`, read in place with `bun test` (JS10.2), measured and not recorded:
- `column-types.test.js` passes 10 of 10 and `sql-timezone.test.js` 3 of 3;
- `sqlite.test.js` fails at load: its first missing piece is the builtin `bun` (JS10.3), and it also needs fs, os, path, vm,
  worker_threads, bun:jsc and the harness.

A probe past its load, with its imports stubbed (not a record), ran 645 tests: 217 pass. The rest wait for:
- the harness (142), `bunExe` (23), Buffer (19) and Bun's API (14): JS10.3, JS10.4 and JS10.9;
- user functions and aggregates (126) and update hooks (24), which are refused or not provided;
- about 35 differences of the glue's own. These are: binding a non-plain object alone; `changes` of a multi-statement run and of
  FTS5's savepoints; null bytes in names; strict mode's prefixed parameter names; a deferred foreign key failing at the commit of
  `RETURNING`; and the async transaction.

**As built: JS10.3** (queue 663, 2026-12-12; js103-1212 at dddc97f81: 0644f0058, dddc97f81; merged onto the Bun line by
jsm107-1212 8c5396e6e, merged 7e8a1d35c). The process and `Bun` on jsi's Bun host. A prelude (`go/arbace/js/bun/prelude`, Arbace's
own JavaScript written from Bun's and Node's documentation and the HTML standard) runs once as the host installs. It runs over
natives only the host has (`process`): the streams, the virtual and real clocks, the next-tick queue, the exit, objects' internal
slots, and Go's memory numbers.

From it come:
- The global `process`, also `node:process`. Its `argv` is `[execPath, main, ...ARGs]` with `execPath` `/arbace/bin/bun`. Its
  `env` holds only the driver's `--env` entries and is `Bun.env`. `platform` is linux (the driver's `--platform` for a control).
  `arch` follows Go's GOARCH. `versions` is Bun 1.4.5's: Node 26.3.0, modules 147. `report.getReport()` has no
  `glibcVersionRuntime`: musl. It also has `hrtime`, `memoryUsage` and `nextTick`, whose queue runs before the promise jobs.
- The exit:
  - `exit` runs the 'exit' listeners once and unwinds the JavaScript (an abort the host ignores).
  - `exitCode` is the status of a process that ends by itself.
  - An exit listener's `exitCode` is the final status.
  - `beforeExit` fires when the loop empties by itself.
  - `uncaughtException` takes a task's, a job's or a timer's exception.
- `structuredClone`, `queueMicrotask`, and `console` with Bun's formatting: objects multi-line; arrays inline up to 10 primitives,
  else packed lines; `[Object ...]` past depth 2; `[Circular]`; `[Getter/Setter]`; class instances with their methods; Map, Set
  and typed arrays sized; boxed values; and the format specifiers.

`Bun` and the module `bun` come from one registry (`bunobject`). Each member's file adds its own in an `init` (`addBunMember`), a
provided member replacing a pending one of its name. Members made only as the host installs enter through `setBunMember`, or as a
script's on the global `Bun`; an earlier `Bun`'s members are adopted. The module `bun` is made when first imported and exports
every own enumerable member `Bun` then holds.
- Provided: `version`, `revision`, `env`, `main`, `argv`, `sleep`, `sleepSync` (on the virtual clock), `nanoseconds`, `deepEquals`
  (loose and strict, `skipProto`), `inspect` (with `.custom`), `gc`, `which` (the mounts only), `unsafe`.
- Pending, refusing when called with their slice: `file` and `write` (JS10.5); `serve`, `listen` and `connect` (JS10.7, whose glue
  sets them at install since the merge); `spawn` and `spawnSync` (JS10.9).

Builtins (`pending`), with `registerBuiltin` the registry's hook for builtin modules:
- `bun:jsc`'s `heapStats`, `gc` and `fullGC` with Go's numbers;
- `bun:internal-for-testing`'s `isASANEnabled` and `crash_handler.getFeatureData` (false: a release build, not ASAN);
- `node:child_process`, `node:net` and `bun:ffi`, and `bun:jsc`'s other exports, importable with exports that refuse when called
  (ERR_BUILTIN_NOT_PROVIDED, naming the export and the slice).

Records:
- `test/js/bun-proc`'s eight samples, rows `proc/NAME`.
- `proc/harness-load` reads Bun's `test/harness.ts` and `test/preload.ts` unchanged in place, with Bun's tree mounted read-only at
  `/bun`. Classed `:pending` on its own branch, it passes since the merge with JS10.2's `bun:test` and JS10.4's `node:fs`,
  `node:fs/promises`, `node:os`, `path` and `Buffer`: its top level gives linux, musl, not CI, not ASAN, not canary, not debug.
- Controls: `_control/harness-not-linux` (`--platform darwin`) and `_control/exit-code-ignored` (the `exitCode` assignment
  deleted) must fail, and do.

Approximations recorded:
- The array line-packing width is 120 columns, from `console-log.expected.txt`'s lines.
- An Error prints as `Name: message`, without Bun's code frame and stack.
- Iterators print without their contents.
- A fulfilled Promise prints Node's way.
- `ArrayBuffer(n) [ bytes ]`.
- `heapStats().objectTypeCounts` is empty.
- `process.pid`/`ppid` are the driver's.
- `console.table` prints as `log`.
- `hrtime` and `nanoseconds` are the virtual clock plus real time.

**As built: JS10.4** (queue 663, 2026-12-12; js104-1212 at 59239c92a: 831e6d1a0, 59239c92a; merged by jsm107-1212 d94ee1392,
merged 7e8a1d35c). Node's modules are builtins of the Bun host's registry: node:path
(posix, win32), util (types, sys), events, buffer, assert (strict), fs (promises), string_decoder, querystring, url,
timers (promises), os, stream (promises), zlib and crypto, by their bare and node: names, imported and required alike.
Their JavaScript semantics are the Node layer, TypeScript under js/bun (node/NAME.ts is node:NAME; internal/ its helpers;
outside every key), written from Node's documentation; the host loads a layer module stripped and compiled as an ES module
named node:NAME, require taking its default as module.exports. The byte work is the host's natives (go/arbace/js/bun's
node*.ae), which only the layer reaches (arbace:native/NAME, arbace:layer/PATH, honoured from layer modules alone): the
encodings (WHATWG UTF-8 decoding, lenient base64), the file system through the mounts (a write only in a read-write
mount, EROFS in a read-only one before anything is touched, a path outside the mounts EACCES; Node's error messages,
errno, code, syscall, path, dest; descriptors of the host's own table), Go's compress/flate, gzip and zlib (inflatable
by any inflater, not zlib's bytes), Go's crypto (the SHA-1/2/3 families, MD5, SHAKE, HMAC, PBKDF2, HKDF, AES in ECB, CBC,
CTR, CFB, OFB and GCM, streaming). The driver embeds js/bun as the package arbace/js/bunts that bin/lib/jsi/bun.bash makes
after the print (go:embed, not forms), js/bun in bun_key; --mount GUEST=:tmp mounts a fresh read-write directory,
--layer DIR reads the layer from the host (the controls' mutants). node:os answers fixed values (linux x64, localhost,
/home/bun, 4 CPUs, 8 GiB); process.nextTick is a microtask until JS10.3; crypto.subtle and webcrypto (JS10.6), the
asymmetric keys, scrypt, brotli, zstd and fs.watch are refused by name. Records: test/js/bun-node/NAME, rows node/NAME
(14, all pass) in test/js/bun-results.edn; controls: utf8 read as latin1 in the layer, path.join unnormalized, the
read-only mount made read-write (the EROFS write then succeeds), each failing as it must. Bun's test/js/node directories,
measured on a local merge with JS10.2 (not recorded): 81 of 126 files stop at loading, 55 of them at the module bun
(JS10.3); of the tests that load, path 46/48, assert 395/481, crypto 87/133.

**As built: JS10.7** (queue 663, 2026-12-12; js107-1212 at e6bcaf8a2: 8c584a340, e6bcaf8a2; merged by jsm107-1212 c059771f5,
merged 7e8a1d35c). The HTTP/1.1 engine is Arbace's own, in Go forms at `go/arbace/js/bun/http`, written from RFC 9112, 9110 and
6455 over Go's `net` (JSS74 (a)). It provides:
- the request and response heads and bodies (Content-Length, chunked with trailers, close-delimited) and their errors (400, 413,
  431, 505);
- keep-alive and 100-continue;
- the response head in Bun's order: set-cookie first, the common names in a canonical spelling of Arbace's own table, the others
  as given, Date, then Content-Length or chunked;
- a client that dials only the loopback (gzip and deflate);
- WebSocket's handshake and framing.

Its Go tests run with `bin/jsi bun --go-test`.

The Bun host's `net.go` binds the engine to the loop. Goroutines post completions to the host's queue. `step` runs a completion
first, moves the virtual clock to the next timer when no I/O holds a ref, and otherwise waits in real time (§17.4).

`serve.go` holds the glue as embedded JS:
- `Bun.serve`: routes with params, static Responses, reload, stop, upgrade with the websocket handlers and pub/sub, requestIP,
  timeout;
- `fetch`: redirects, signal, streaming both ways, keepalive, decompress;
- `Bun.listen`/`connect` on loopback, the `WebSocket` client, and the builtin `bun`.

Because JS10.6's and JS10.3's classes were absent on the base, the glue carries a seam of its own (Request, Response, Headers, the
streams, URL, AbortController, TextEncoder/Decoder, EventTarget), installed only when absent, and the smallest `Bun` object, made
only when `Bun` is absent: since the merge the glue sets its four names on JS10.3's `Bun` (the module `bun` is JS10.3's), and
JS10.6's classes take over at their merge.

The following are refused:
- every non-loopback address (`ERR_ACCESS_DENIED`, JSS75);
- TLS, `https:`, `wss:` and unix sockets;
- `node:http` and `node:net`, still by name.

The samples `test/js/bun-serve/` are rows `serve/NAME` (6, pass). The controls `fault canonicalize-headers` (the raw-socket sample
fails) and `fault drop-chunk-boundary` (the fetch sample fails) are held. Bun's `js/bun/http` and `js/web/fetch`, measured after
the merge (below), not recorded. TLS was not reached.

**The Bun line merged** (queue 663, 2026-12-12; jsm107-1212 at d94ee1392: JS10.7 c059771f5, JS10.3 8c5396e6e, JS10.4 d94ee1392,
each merged three-way at the Go level, the merged Go converted back and printed again byte for byte; merged 7e8a1d35c). One
`Host`, whose `Install` is console, timers, process, Node's globals, net, serve. Builtins resolve as `bun:test`, then the Node
layer (JS10.3's where both give a name: `node:process`, `node:child_process`, `node:net`), then `node:module`, then JS10.3's
registry with the module `bun` and the hosts' builtins (`bun:sqlite`, JS10.8). `bun:test`'s settling steps JS10.7's loop: real
I/O while a ref is held, the virtual clock otherwise; `Run` ends through `beforeExit` and `finish`. JS10.4's `nextTick` is
`process.nextTick`, and `node:os`'s `arch` and `platform` are `process`'s. `bin/jsi bun --check`: 151 rows pass, 27 controls held;
`bin/jsi bun --go-test` passes; jsi's key unmoved. Bun's directories measured on loopback at d94ee1392 (120 s and 4 GiB a file,
not recorded): files, loaded, tests pass/fail/skip:

| directory | files | loaded | pass / fail / skip |
|---|---:|---:|---|
| `test/js/node/path` | 19 | 19 | 108 / 17 / 4 |
| `test/js/node/url` | 18 | 16 | 36 / 34 / 7 |
| `test/js/node/util` | 19 | 10 | 82 / 63 / 2 |
| `test/js/node/events` | 1 | 1 | 64 / 27 / 0 |
| `test/js/node/assert` | 3 | 3 | 389 / 85 / 0 |
| `test/js/node/fs` | 26 | 18 | 65 / 169 / 43 |
| `test/js/node/timers`, `os`, `stream` | 5 | 4 | 25 / 116 / 0 |
| `test/js/node/zlib` | 9 | 8 | 2 / 72 / 0 |
| `test/js/node/crypto` | 22 | 15 | 100 / 154 / 7 |
| `test/js/bun/http` | 74 | 47 | 145 / 757 / 25 |
| `test/js/web/fetch` | 73 | 43 | 420 / 1,598 / 10 |

Bun's harness loads (`proc/harness-load` passes). `sqlite.test.js` and `node/string_decoder` stop at `node:vm`. The first missing
pieces by files stopped at load: `node:http` 18, `node:tls` 16, `bun:internal-for-testing`'s exports 11, `node:vm` 6, `Blob` 5
(JS10.6's), `node:test` 4, `node:http2` 4, `util.parseArgs` 3, `node:async_hooks` 2, `node:quic` 2. Left for later: the three
ways the layer's sources are embedded (JS10.2's `:embed-files`, JS10.4's generated `bunts`, JS10.7's glue as a Go string)
made one.

**As built: JS10.6** (queue 663, 2026-12-12; js106-1212 at 50dad2360, merged onto JS10.2, JS10.8, JS10.7, JS10.3 and JS10.4 by
jsm107-1212 at 4b1483bb8, merged f382d8f07).

JS10.6's WHATWG and W3C classes are one package, `go/arbace/js/whatwg`, shared by the hosts that install it.

- **Sources.** TypeScript written from the standards: DOM, Streams, Encoding, Compression, File API, URL, URL Pattern, Fetch,
  XHR's FormData, HTML's base64 and BroadcastChannel, and Web Cryptography Level 2 with the secure curves. The files are
  `NN-name.ts` beside the package's forms, embedded with go:embed and pinned by sha256 in the forms' `:embed-files`.
- **How they run.** As one strict function over a Go natives object (Go's crypto, compress and randomness). `Install` returns the
  exports.
- **The Bun host** installs them in `Host.Install`, after its console and timers and before process, Node's globals, net and
  serve, so no module code runs first. The installed set is `Host.Web`. JS10.7's glue therefore finds the realm's classes, and its
  seam classes step aside.
- **Options.Bun** (the Bun host's) gives Bun's documented spellings where Bun leaves the standards:
  - a string body's implied type is `text/plain;charset=utf-8`;
  - Response.json's is `application/json;charset=utf-8`;
  - Response.redirect keeps a URL that does not parse as absolute as given in Location, with no base URL
    (docs/runtime/http/server.mdx); a code point above U+00FF is a TypeError.
  - The page world and other hosts keep the standard's spellings.
- **One fault mode.** The driver's `--fault NAME` fills `Host.Faults`, which both whatwg's controls and the HTTP engine's (net.go)
  read.
- **fetch.** The glue keeps the realm's fetch and delegates `data:` and `blob:` to it. It takes the network itself, refusing a
  host beyond the loopback with one TypeError that names the network (code ERR_ACCESS_DENIED).
- **The `$fetch` seam.** The glue reads JS10.6's objects through it:
  - `request` and `responseParts` give the header list as stored and a byte body's bytes;
  - `headerList` gives a Headers' list;
  - `response` builds a Response with its URL list.
  - So Bun.serve writes header names as given and in order, with a known Content-Length, and fetch's Responses have their `url`
    and `redirected`.
- **WebSocket.** The client's `on*` attributes are accessors that wire one listener on the realm's EventTarget.
- **Node's modules.** node:crypto's `subtle` and `webcrypto` are `Host.Web`'s `$subtle` and `crypto`, the same objects as the
  globals (the native module `arbace:native/web`). node:buffer's `atob` and `btoa`, node:util's `TextEncoder`/`TextDecoder`,
  node:url's `URL` and node:buffer's `Blob`/`File` are the globals.
- **Keys.** jsi's and the shim's builds leave the package out, so their keys are unchanged.
- **The page world** keeps its own URL, Blob, Response, TextEncoder and TextDecoder. Moving it is one `whatwg.Install` with `Skip`
  and `Seeded`, a change that moves jsi's key.
- **Records.** Arbace's own samples are 17 `web/` rows of `test/js/bun-results.edn` (168 rows in all), with two negative controls
  on `--fault` (29 controls in all): a stream's pull called before start settles, and a body readable twice.
- **Bun's directories, measured at the merge and not recorded:**
  - `test/js/web/{fetch,url,encoding,timers,streams,request,abort,crypto,console,util}`: 119 files, 82 load, 1,028 tests pass;
  - `test/js/bun/http`: 74 files, 48 load, 144 tests pass.
  - The first missing pieces are `Bun.SHA1`, `Bun.spawn`, TLS, node:net's server, `Bun.file` and node:http/tls.


**As built: JS11.3** (queue 663, 2026-12-12; js113-1212 at 7e9db45f9, merged 38a724575). The guestbook is
`test/js/bun-apps/guestbook/`, Arbace's own TypeScript written from Bun's documented `Bun.serve`, routing and `bun:sqlite`:
- `GET` and `POST /api/entries` over one table in a SQLite file on a writable mount (`/data`);
- JS3's page build served from `/app/public` through `node:fs`;
- `public/guestbook.html` as the page's panel: the scene's page has none that shows entries, so the guestbook's own page frames
  the page build, unchanged, beside its list and form, and `test/js/web/scene` is untouched.

`bin/jsi program --bun DIR` (`bin/lib/jsi/program-bun.bash`) is JS9.5's build on the Bun host:
- the app's TypeScript is stripped into `.js` names (siblings imported as `./NAME.js`, which Bun resolves to the `.ts` in source),
  so that the Bun host lowers the very texts js2g compiled and every unit attaches;
- the units are linked over the Bun driver's print: the Bun host, the Node layer and `bun:sqlite` with clib's SQLite 3.50.4, as
  the driver links them;
- the page build's recorded files (digests checked) and `public/` are embedded under `/app`, written into a fresh directory at
  start and mounted read-only;
- `--mount` and `--env` are taken as the driver takes them, and the network is the loopback alone.

The executable is 23.8 MB, static. Its build takes 4.5 s on a warm Go cache; the build without `--bun` is unchanged.

Records:
- `test/js/programs-results.edn`'s row `guestbook`: two starts on one database. In each, `check/client.ts`, run on the Bun driver,
  compares the page's 38 digests with `expected.sha256` and posts and reads entries; the app's fetch beyond the loopback is
  refused `ERR_ACCESS_DENIED`; after the restart the entries are kept. Each start must hold interp-static 0. The result is 5 of 5,
  with 12 controls held.
- The four controls, which fail as they must: a page byte changed, a fresh database at the restart, the external fetch judged as
  if the network were open, and the build without shapes.
- The app run from its sources on the Bun driver is `test/js/bun-results.edn`'s `app/guestbook` (169 rows, 29 controls).
- The Mac's checklist: `test/js/mac/engine-checklist.md`'s guestbook section.


**As built: JS10.9** (queue 663, 2026-12-12; js109-1212 at de1be5c50, on js5-1211 at b94646627; merged 8f2a84db4 with JS11.3's
guestbook). The sandbox's defaults (JSS75 (a) with (b)) are the Bun driver's own:
- mounts only, loopback only, a declared environment;
- no child but the driver itself;
- caps: `--cpu S` (RLIMIT_CPU, default 300 s, status 152 at the cap) and `--wall S` (default 600 s, status 124) for the process,
  and `--child-cpu`/`--child-wall` (default 120 s each) for each child. A cap says so on standard error.

`Bun.spawn` and `Bun.spawnSync` (`go/arbace/js/bun/spawn.go`) and `node:child_process` (`js/bun/node/child_process.ts`, over them)
start only the executable JSS76 (c) allows: `bunExe()` (`process.execPath`, `/arbace/bin/bun`) or `bun`. Every other executable is
refused as a missing one is (ENOENT).
- A child is the driver again, started as `bun cli [OPTION...] -- ARG...`. It runs in the parent's sandbox: its directory mounts,
  the working directory given, its environment as given, the parent's platform, layer and faults, and its own caps. Its OS
  environment carries nothing of the host's but Go's limits.
- Its command line answers `bun FILE`, `bun -e CODE`, `bun run FILE` and `bun test FILE...`. `bun test` prints the reporter's
  lines as Bun's default reporter does (the version line on stdout; on stderr the file, a line a test, a failure's error, and the
  summary with its expect() calls). Every other verb and flag is refused with status 1.
- Pipes are read by goroutines that post into the loop (§17.4). A running child holds a ref, and its exit is posted after its
  output has been read to the end.
- `Bun.stdin` and `process.stdin` read a child's input whole.
- **Approximations:** no elapsed times on the reporter's lines (the clock is virtual); a failure printed as `error: REASON`
  without Bun's code frame; the repetition of skips and failures after 20 passes not printed; IPC, terminals, descriptors and
  shells not provided; `fork` refused.

The samples `test/js/bun-spawn/NAME` (rows `spawn/NAME`: eval, run-file, test-child, child-process, refusals, caps) all pass, and
the controls are held:
- `spawn-sh-allowed`, the new mode `statement` (the refusals judged by a statement where `/bin/sh` ran);
- `spawn-test-summary-changed`, the fault `reporter-summary` passed to the child.

`bin/jsi bun --check`: 174 rows pass; 33 controls held. Bun's spawning test files measured: 552 files that spawn the child (JSS76
(c)), 367 load, 1,419 tests pass (not recorded); the first missing pieces are the bundler, `Bun.file` and `Bun.write`, the direct
ReadableStream, `Bun.Terminal`, node:net's server, the harness's `tempDir` as a path, `Bun.CryptoHasher`, node:tls and node:http.


**As built: JS10.5** (queue 663, 2026-12-12; js105-1212 at 0d32593de, on js5-1211 at c5857f31d; merged 9d7bff26f).

Bun's files, standard streams, Glob, hashers and utilities are layer modules, js/bun/bun/{io,hash,glob,util}.ts
(`arbace:layer/bun/NAME`), over two natives:
- `arbace:native/bunhash` (bunhash.go): the hashes from their published definitions:
  - wyhash (final version), rapidhash;
  - CityHash v1.1 (CityHash64WithSeed for a seed);
  - XXH32, XXH64, XXH3-64;
  - MurmurHash2, MurmurHash64A, MurmurHash3_x86_32;
  - MD4 (RFC 1320), RIPEMD-160, BLAKE2b and BLAKE2s (RFC 7693);
  - Go's crypto for the SHA families and MD5, through node:crypto's table;
- `arbace:native/bunio` (bunio.go): writes to descriptors 1 and 2, and TOML through JS10.1's reader.

Each member enters Bun by JS10.3's `addBunMember` as a getter that loads its module once and then stays a data property:
- file, write, stdout, stderr;
- hash, CryptoHasher, MD4 ... SHA512_256, sha;
- Glob;
- randomUUIDv7, gzipSync, gunzipSync, deflateSync, inflateSync, semver, TOML, escapeHTML, stringWidth.

A provided member replaces the pending `file` and `write`. Bun.stdin stays JS10.9's: Bun.file(0)'s reads delegate to it.

A BunFile is JS10.6's Blob, through a seam `$blob` of 05-blob.ts that defines a Blob's record. Its `bytes` is a getter, so the
file is read when its bytes are asked for. Its file system is node:fs's over the mounts (JS10.4: EROFS and EACCES as there).

Bun.Glob compiles a pattern to a Thompson automaton over code points and runs it as a set of states, with a `!(...)` matched by
its own automaton once per entry. Matching is therefore polynomial on Bun's adversarial patterns. scan walks only while the
automaton is alive.

Bun.hash converts seeds as Bun does: a number or BigInt, wrapped or saturated to 64 bits, and truncated to 32 bits for the 32-bit
algorithms and XXH3. adler32 and cityHash32 take no seed. Bun's src/runtime/api/HashObject.rs and src/hash/ were read to settle
this, and no code was copied.

Rows io/{hash,file,streams,glob,utils}; controls io-file-erofs-write-succeeds and io-hash-seed-truncated. The record is 180 rows
and 37 controls.

Measured, nothing recorded:
- web/fetch: 44 loaded, 789/9999/12 (the merge had 695/10042);
- bun/http: 48 loaded, 225/594/27 (the merge had 144/793);
- bun/glob: 480/40 (match.test.ts runs in about 290 s, past the 120 s cap);
- no test now stops at Bun.SHA1.hash or Bun.file.

Left out:
- bun:internal-for-testing's xxHash3ForTesting (pending.go is shared);
- update(str, "hex")'s low-byte rule (node:buffer's);
- about 22 of Glob's edge cases: empty segments under `*/`, `**` inside a group with a slash, `**(a)`.


**As built: JS10.10** (queue 663, 2026-12-12; js1010-1212 at c4664d762, merged 9713e3814). JS10's exit. Arbace's Bun samples pass
by their statements, beside the earlier `cjs-esm`, `modgraph`, `ts-paths`, bun:test's own suite `tests` and the guestbook. The
three new ones are Arbace's own TypeScript, written from Bun's documented API:
- `test/js/bun-apps/server`, a notes service: `Bun.serve`'s routes (static, per method, parameters, the fetch fallback, the error
  handler), a ReadableStream body streamed chunked, a WebSocket echo, the server's fetch of itself over the loopback, and stop.
- `test/js/bun-apps/ledger`, a double-entry ledger on `bun:sqlite` in a file on a writable mount: migrations counted by
  `user_version`, transfers in transactions and a batch in savepoints, `as(Class)`, `iterate`, `values`, `safeIntegers`,
  SQLiteError's codes, then the file reopened and opened read-only. The guestbook is a server with one table; the ledger is the
  SQLite app.
- `test/js/bun-apps/cli`, `fsum`, a manifest tool: argv, `Bun.Glob`, `Bun.file`/`Bun.write` over the mounts, `CryptoHasher`,
  `Bun.hash`, `Bun.stdin`, statuses 0, 1 and 2, ENOENT and EROFS named, each command a child bun through `Bun.spawn`.

The rows are `app/{server,ledger,cli}`. `test/js/bun-results.edn` holds 183 rows, all passing. No host change was needed. As JS7.8
does for the page rows, nothing passing is classed: arbace.js.bun fails a check in which a class's `:ids` names a row that passes,
and the control mode `classed` (a subject's row with a class naming it added) must fail. `test/js/controls-bun.txt` holds 45
lines, all held:
- the server's chunk boundary dropped;
- the ledger's `get` returning the last row;
- fsum's read-only mount made writable;
- `server-classed` and `proc-exit-classed`;
- the new samples' `_check` lines.

The essential subset is `test/js/essential-bun.txt`, one row per family (app/server, proc/exit, node/buffer, serve/wire,
web/streams, spawn/refusals, io/file, sqlite/basics) and `test/*`, bun:test's suite. `bin/jsi bun --check --essential` runs them
with the controls whose subject the list names, each row held to its record's row: 114 rows, 22 controls. It records nothing.
Measured for JS12's `jsi-bun` and `jsi-bun-full` with `GOMAXPROCS=4` (13:36-13:39 UTC, the host shared): the whole check takes
32-56 s wall at 47 s CPU and 0.42 GB peak; the essential subset 4.3-4.4 s at 7 s CPU and 0.42 GB (`:mem-gib` 0.5 each, within the
crops tier's 3 GiB). `js/bun/test`'s selected files are JS11.1's record (its "As built"). No key moved.


**As built: JS11.1** (queue 663, 2026-12-12; js111-1212 at 9a0904b9d, with JS10.5 merged at 0f4350490; merged cc3e3216e).
`test/js/corpora.edn`'s `:bun` holds Bun's tree at bun-v1.4.5 (a7733435, tree 07b8065b; `bin/repr-js corpus list|check|fetch
bun`): 537 eval files (JSS71) and 2,347 read files (every `*.test.*` under `test/` but jsc-stress's). `bin/jsi bun check`
(`bin/lib/jsi/bun-check.bash`; `make jsi-bun-corpus-check`) runs each file as `bun test` in a fresh Bun driver process, its tree
read-only at `/bun`, 4 at a time, 120 s and 4 GiB each, `GOMAXPROCS=1`, with `expectations.txt`'s lines for a Linux release build
honoured as `scripts/runner.node.ts` reads them (none touches the selection). `arbace.js.check bun` (`arbace/js/buncheck.ae`)
gives a row to each test, judged by its own expect calls through Arbace's bun:test, and a `(load)` row to each file; a failing
file of `flaky-tests.txt` is `:bun-flaky` (until JSS98 (a): by name alone since), a missing package of `test/package.json` `:npm`, skip and todo `:bun-own`, every other
non-pass in a class of `divergences-bun.edn` (`:scope :check-bun`, which the samples' judge leaves out); a check holds each row to
its result and class, its reason reported, not held; `--record` writes from a whole run alone, `--only LIST` holds the files run,
`--judge` judges the last run again. Whole runs take 630 to 740 s wall (about 2,800 s of files) and peak at 2.97 GiB in one file.
The record, taken after JS10.5: 18,683 rows (4,132 pass, 13,944 fail, 152 skip, 455 todo), 381 of 537 files loading;
`:pending-js10.10` holds 13,373 rows, the layer's gaps (§17.3: empty at JS11.4), two thirds of them in one file,
`js/web/fetch/body-stream.test.ts` (4,203 stop at TLS in `Bun.serve`, 4,680 at one status or count); the rest by area `bun/toml`
705, `bun/http` 575, `bun/util` 524, `node/zlib` 424 (brotli), `web/encoding` 355, `node/crypto` 173, and the loads that need
`node:http`, `node:tls`, `node:net`'s server, `node:vm`, `node:test` or Bun's exports (`concatArrayBuffers`, `$`,
`ArrayBufferSink`); two `:unstable` timing tests held to their presence alone. The five families of §17.3 are ten `corpus-*`
controls in `controls-bun.txt`, all held. The read and print levels add `bun` to `bin/repr-js check`'s default corpora: 2,344
files read, printed `:full` and read again, the `.ts` strip 2,150 passing and 1 known (`headers.test.ts`' redeclared import, n/a),
the 3 JSX files classed out; a run of some corpora is held to their counts alone. JS10.10's samples' judge and JS11.1's keep
apart: the samples' classed-passing rule sees no `:check-bun` class.

**As built: JS10.12** (queue 663, 2026-12-12; js1012-1212 at 0a0ec4b4c, merged d6747aedd). Bun's utilities, each entering `bun` by
the registry as a lazy getter (`go/arbace/js/bun/bunutil.ae`, as bunio's do): `TOML.parse` and `TOML.stringify`
(`js/bun/bun/toml.ts`, Arbace's own TOML 1.0 reader and writer from the specification, Bun's "TOML Parse error" messages, integers
within ±(2^53−1), date-times as Temporal values, a depth cap as a RangeError); `Bun.Cookie` and `Bun.CookieMap`
(`bun/cookie.ts`: parse, serialize, the validation messages, iterators that follow deletions, `delete` adding Secure for `__Host-`
and `__Secure-` names); the sinks and stream readers `concatArrayBuffers`, `ArrayBufferSink`,
`readableStreamTo{Array,Bytes,ArrayBuffer,Text,JSON,Blob,FormData}` (`bun/sink.ts`); `peek` and `peek.status`, `pathToFileURL`,
`fileURLToPath`, `stripANSI` (`bun/misc.ts`); node:util's `parseArgs` (`internal/parse_args.ts`, from Node's documentation).
`Bun.$` exists as Bun's does and its configuration calls (`env`, `cwd`, `nothrow`, `throws`) return it, since Bun's
`test/preload.ts` calls `$.env` at load; running a command refuses, parked by §17.3 (the survey's §10.2), its rows `:parked` (23
at the scoped runs). TextDecoder, in JS10.6's files at the cause: WebIDL's dictionary conversion of its options (a primitive
refused with ERR_INVALID_ARG_TYPE in Node's words, before the label's lookup and the stream's state; TextDecoderStream's
constructor too), labels stripped of ASCII whitespace only, and the fatal errors of UTF-8 and UTF-16 carrying
ERR_ENCODING_INVALID_ENCODED_DATA. The own case `own/bun-utils`, with two layer controls (`utils-toml-dotted-message`,
`utils-cookie-samesite-strict`) and its `_check/utils-self`; `proc/bun-object`'s and `proc/harness-answers`' statements name
`Bun.$` a function, as Bun's. Against `check-bun.edn` (scoped runs, not recorded): about 1,000 rows fail→pass (TOML's suite 699,
the cookie files about 200, `util/cookie.test.js` 91) and about 390 new passing rows in files that now load (`parse-args.test.mjs`
109, `streams.test.js` 101, `resolve.test.ts` 46); none unclassed, the corpus controls held. `fetch-file-upload.test.ts` now runs
its 1,000-fetch loop and sits near the wall cap (about 115 s of 120 at GOMAXPROCS=1): its load row held at the second scoped run.
Pending, by missing piece: `Bun.sliceAnsi` (216 rows) and `Bun.wrapAnsi` (24; the SGR and OSC 8 state machine with grapheme
widths); zstd (Go's standard library has no encoder); `Bun.serve`'s `req.cookies` and `headers.getAll`, and fetch's ENOENT for a
missing `Bun.file` body before the sandbox's refusal (998 rows of `fetch-file-upload`; the serve glue); the legacy encodings'
index tables (text-decoder-wpt's 217 rows); the TOML import loader's depth cap (JS10.1's reader); the resolver's and driver's own
gaps (import defer, custom conditions, the yaml and xml loaders). `bin/jsi bun --check`: 184 rows, 48 controls; `--essential` 114,
22.

**As built: JS11.2** (queue 663, 2026-12-12; js112-1212 at 47999cf0b, merged 3709e9f17 with JS10.12). Bun's selection at AOT,
`bin/jsi bun check --aot` (bin/lib/jsi/bun-aot.bash, `arbace.js.buncheck-aot`).

The Bun host records the units it compiles from what is known at build: read-only directory mounts (the test file, harness.ts and
the fixtures it loads), the layer's TypeScript, bun:test, the prelude, the glue and the WHATWG classes. Synthetic modules,
writable mounts and `[eval]` are made at run time. In an AOT program the host marks the recorded units known, so a function of
theirs entered on the machine counts as interp-static.

A trace (an eval run of the plan and its controls, cached by key) gives each unit's exact text. The driver's `bun js2g` lowers
each text as the host does and writes it with js2g's package writer (JS9.4). The programs are the Bun driver itself, its main a
library, with a slice's units: 696 units, 1.10M ops, 32 of them shared by more than 8 files, 3 slices of at most 400k ops and the
controls' slice. A file's children run as the same program.

Each file is run as at eval and judged by its own expect calls. Then the AOT rule applies: a file that entered a function known at
build on the machine passes nothing. Then each row is compared with eval's record, case for case.

The record test/js/check-bun-aot.edn, from the whole run at 3a3a38873:
- 18,458 rows (3,558 tests pass, 13,756 fail, 152 skip, 455 todo; 381 of 537 files load);
- 18,456 rows with eval's verdict;
- 2 :aot-timing rows (eval's TimeoutError, passing at AOT);
- 225 of eval's rows :aot-capped, in two files the 120 s wall cap stopped at AOT, held to their presence;
- 0 files interpreted; 8,415 functions made at run time (the host's synthetic modules) over 1,262 processes;
- 11 of 11 controls held, eval's ten corpus-* lines run by the controls' program and as-interpreted refused (151 functions on the
  machine).

The whole run took 31m18s on 4 jobs: trace 755 s (skipped when cached), builds 294 s, runs 797 s. CPU was 5,596 s; the largest
process was 2.94 GB, a file's run, as at eval.

The essential subset test/js/essential-bun-aot.txt (9 files with the controls' subjects) took 54 s and peaked at 1.62 GB, within
the crops tier's 3 GiB.

An AOT program starts 18-36 ms after the eval driver. Most of that is the eager attach of every function of each loaded unit
(shape hashes, statics), paid again by each child; about 8 ms is the 107-116 MB binary. Lazy attach in rt would remove it and is
left undone (jsi's key).

**As built: JS10.11** (queue 663, 2026-12-12; js1011-1212 at 21838b8e9, merged 3794a07f4 with JS10.12 and JS11.2). TLS and the
fetch body streams. `body-stream.test.ts`' 4,680 "Expected: 200 | Received: 500" rows had one cause in three parts, the server's
fetch handler throwing: no global `navigator`, no direct `ReadableStream` (`type: "direct"`, Bun's docs/runtime/streams.mdx) and
no Bun spelling of `new Request({url, ...})`; then its "streaming back" tests failed their SHA-1, because a handler echoing the
request's headers gives a streamed body a Content-Length the HTTP/1.1 engine wrote chunked: the engine (`http/server.go`) now
writes such a body as it comes. The direct stream is the WHATWG layer's and the Bun host's alone (`03-streams.ts`: read through a
reader, pull is a demand signal; a destination taking the whole body is handed it whole; `08-fetch.ts`: `Request({url})`, the
seam's `direct`). The host's globals `navigator` (`navigator.go`: `userAgent` "Bun/1.4.5", `platform`, `hardwareConcurrency` 4,
getter-only; `Navigator` not a global) and `performance` (`perf.go`: `now()` on the virtual clock plus the real time since it last
moved, monotonic; `timeOrigin`; User Timing's marks, measures and entries). TLS is Go's crypto/tls (`tls.go`): `Bun.serve`'s `tls`
(`key`, `cert`, `ca`, a passphrase for a legacy encrypted PEM key, an array chosen by `serverName` through SNI, `requestCert`,
`minVersion`, `maxVersion`; strings, buffers, `Bun.file`'s Blobs or arrays; `server.url` and the requests' URLs `https:`), and
fetch over `https:` on the loopback (the sandbox refuses any other host first; `tls`'s `ca`, `rejectUnauthorized`, `serverName`,
`key`, `cert`, `ALPNProtocols`, the versions; `NODE_TLS_REJECT_UNAUTHORIZED=0`; the client verifies the peer against the option's
`ca` alone, no system store, the sandbox reading nothing outside its mounts; failures named as OpenSSL's results are,
DEPTH_ZERO_SELF_SIGNED_CERT "self signed certificate", CERT_HAS_EXPIRED, ERR_TLS_CERT_ALTNAME_INVALID and the rest; the keep-alive
pool keyed by the configuration, so a connection made with verification off is never reused by a fetch that verifies). `node:tls`
is a builtin with `rootCertificates` (Mozilla's roots as Go's x509roots bundle carries them, 120 PEM texts, frozen; the driver
links `x509roots/`'s bundle, `bun_tls_links`) and the defaults; its sockets, servers and contexts refuse until `node:net`
(JS10.13). bun:test's `toThrow` and `toThrowError` wait for a function's pending promise, as Bun's expect does, the judgment made
when it settles (without it, `bun-server.test.ts`' handshake test left a fetch pending that failed the next test). HTTP/3 and QUIC
stay out (§17.4, the survey's §10.2) and are refused, never served over TCP in their place: `Bun.serve`'s `http3` a TypeError,
fetch's `protocol: "http3"` ERR_UNSUPPORTED_PROTOCOL (Go's standard library has crypto/tls's QUIC hooks but no QUIC transport,
loss recovery, HTTP/3 framing or QPACK). Own cases `serve/tls`, `serve/body` and `node/tls`, with the controls `tls-wrong-ca`,
`body-direct-write-dropped` and `node-tls-roots-newline`; `serve/sandbox`'s `https:` line is the sandbox's refusal of a host off
the loopback. Against `check-bun.edn` (scoped runs, not recorded): `body-stream.test.ts` 4,884 of 5,111 rows pass (every http/1.1
row; the record 101 of 9,087), `body.test.ts` 408 → 458, `fetch-args.test.ts` 13 → 32, `performance.test.js` 8 of 8,
`fetch-tls-abortsignal-timeout.test.ts` 7 of 7; `bun-serve-ssl`, `fetch.tls`, `fetch-connection-header`, `fetch-keepalive`,
`fetch-session`, `x509` and the five `proxy-stress-*` files now load. Pending: `node:tls`'s sockets, servers and contexts and
`node:https` (with `node:net` and `node:http`), `X509Certificate`, `Bun.FetchSession`, `wss:` in the WebSocket client.

**As built: JS10.13** (queue 663, 2026-12-12; js1013-1212 at 0deb8e784, merged 2cc88a5e4 with JS10.11, JS10.12 and JS11.2). Node's
modules beyond JS10.4 on the Bun host, each Arbace's own from Node's documentation and the RFCs. `node:net` (`js/bun/node/net.ts`
over the natives `nodenet`, `go/arbace/js/bun/node_net.ae`): `isIP` and its kin, `SocketAddress`, `BlockList`; `Socket` (connect,
`allowHalfOpen` and half-close, pause and resume, timeouts, `setNoDelay`, `setKeepAlive`, `ref`, `unref`) and `Server` (the
`listen` forms with dual-stack `"::"`, `close`, `address`, `asyncDispose`), `createServer`, `createConnection`, `connect`, on the
loopback alone (a connection elsewhere errs with ERR_ACCESS_DENIED). `node:http` over `node:net` (`js/bun/node/http.ts`): the
server (keep-alive answered in order, Content-Length and chunked bodies, 100-continue, upgrade and CONNECT, `clientError`'s 400
and 431), `IncomingMessage`, `ServerResponse` with Node's implicit framing and its Date, Connection and Keep-Alive headers,
`ClientRequest`, `request`, `get`, `Agent` and `globalAgent`, `METHODS`, `STATUS_CODES`, the header validators. `node:vm` with
each context a realm of its own (`node_vm.ae`: `Script`, `createContext`, `isContext`, the `runIn*` forms, `compileFunction`).
`node:test` over bun:test (subtests by `t.test`, done callbacks). `node:async_hooks`' `AsyncLocalStorage`, carried through timers,
immediates, microtasks, `nextTick` and then-callbacks but not across `await` (the engine has no host hook for promise jobs; the
module's header says so). `node:stream/consumers`. `node:worker_threads` as the main thread, `Worker` parked (survey §10.2);
`node:http2`'s constants, its functions parked (§17.4). zlib's brotli and zstd functions, classes and constants writing RFC
7932's uncompressed meta-blocks and RFC 8878's raw blocks, a compressed meta-block or block refused by name (not the reference
encoders' bytes; real brotli needs RFC 7932's dictionary). node:crypto's digest names as Bun takes them (`shake128` and
`shake256`, `rmd160`, `ripemd160`, `blake2b512`, `blake2s256`, `md5-sha1`, the `RSA-` forms of SHA-1 and SHA-2; the forms Bun
refuses refused). `fs.glob`, `fs.globSync` and `fs.promises.glob` over `Bun.Glob`'s matcher (`exclude` as a function or patterns,
pruning; `withFileTypes`); a String object taken as a path by node:fs and node:path. Node's `global`. fetch's idle pooled
connections are watched (`net.go`'s pool): a peer that closes one, or sends bytes no request asked for, takes it out of the pool
(the cause of the `await using server` hangs); and `mock.module` with a layer module importing another no longer overflows
(`runner.go`). Samples `node/net`, `node/vm`, `node/async-hooks`, `node/http` and bun:test's `nodetest.test.ts`, nine controls;
statements of earlier samples that said `node:net`, `node:test` or `node:http` refuse now say what they do. Against
`check-bun.edn` (one scoped run over the 138 files the slice reaches, not recorded): 1,065 rows gained, none lost
(`sqlite.test.js` 357, `node-crypto.test.js` 169, `string-decoder.test.js` 87, `request-smuggling.test.ts` 70). Pending:
node:crypto's asymmetric keys (`KeyObject`, `generateKeyPair`, sign and verify, DH and ECDH: a port over Go's crypto/rsa, ecdsa,
ed25519 and x509), `pbkdf2.test.ts` (the 4 GiB cap at load), `zlib.test.js` past its `deflateBound` test (the wall cap), Bun's
`deepStrictEqual` comparing constructors where the layer compares prototypes, and the sandbox's answers for long paths and
symlinks.

**As built: JS10.15** (queue 663, 2026-12-12; js1015-1212 at 35d602c0a, merged 05779bfe0). `node:tls` rides `node:net`
(`js/bun/node/tls.ts` over the natives `arbace:native/nodetls`, `go/arbace/js/bun/node_tls.ae`, Go's crypto/tls). A `TLSSocket` is
a node:net socket whose connection is a `tls.Conn`: over its own TCP connection, over an accepted one, or over a pipe the layer
feeds from any Duplex given as `socket`; the handshake runs on its own goroutine and posts one event (authorized, the
verification's code and message, ALPN, protocol, cipher, servername, the peer's chain). The client verifies the chain natively and
the name in JS (`checkServerIdentity`, Node's documented algorithm after RFC 6125; a name outside LDH matched on its UTS #46 ASCII
form, one holding a URL delimiter matching nothing); the server picks its context per SNI on the loop (`SNICallback`, `addContext`
with wildcards, `setSecureContext`, `requestCert`, `handshakeTimeout`). `createSecureContext`, `getCiphers`, `getCACertificates`,
`rootCertificates`, the defaults and constants; `renegotiate`, `exportKeyingMaterial` and `createSecurePair` refused. node:net
exposes its internals to node:tls by a registered symbol, half-closes a TLS connection's writer and passes TCP options to the
connection beneath. `node:https` (`js/bun/node/https.ts`) is node:http's `ClientRequest` and serving over node:tls (`Agent` with
`https:` and port 443, `globalAgent`, `request`, `get`, `createServer`). node:crypto's `X509Certificate`
(`js/bun/internal/x509.ts` over `arbace:native/x509`, `node_x509.ae`, Go's crypto/x509): every getter, the `check*` methods,
`verify`, `toLegacyObject`, `publicKey`; a certificate whose key Go cannot decode is read with a stand-in and its `publicKey`
throws ERR_OSSL_X509_PUBLIC_KEY_DECODE_ERROR. fetch's `tls.checkServerIdentity` runs on the loop once the chain verifies, before
the request is written (a falsy value approves; an object or a thrown value is the rejection; a truthy primitive or a Promise
ERR_INVALID_RETURN_VALUE; ignored with `rejectUnauthorized: false`). The serve glue: `req.cookies` a lazy `CookieMap` whose
changes go back as Set-Cookie lines, `Headers.prototype.getAll("set-cookie")`, routes matched with doubled slashes, and fetch with
a missing `Bun.file` body rejecting with ENOENT before it connects; a `CookieMap` keeps a name a Cookie header repeats (Bun's
"handles duplicate cookie names"; `own/bun-utils`' statement moved with it). Samples `node/tls` (rewritten: server and client, TLS
over a socket, `checkServerIdentity`, `https.get`, `X509Certificate`) and `serve/glue`, with the controls
`node-tls-client-trusts-nothing` and `glue-cookie-kept`. Against `check-bun.edn` (one scoped run over 36 files, not recorded): 928
rows gained, none lost (the five `proxy-stress-*` files 25 → 359 passes, `fetch.tls.test.ts` 9 → 42, `x509.test.ts` 1 → 33,
the cookie files about 200). Pending: fetch's `proxy` option (proxies and CONNECT tunnels: most of `proxy-stress-*`' rest),
`Bun.connect`, `Bun.listen` and `upgradeTLS` with `tls`, `Bun.serve`'s per-name TLS, `Bun.FetchSession`, session resumption,
`wss:`, and `fetch.test.ts`' 2 MB `crypto.getRandomValues` (the WHATWG layer's 65,536-byte quota).

**As built: JS10.14** (queue 663, 2026-12-12; js1014-1212 at d56a8f895, which carries js5-1211 at 965c7ccb8 by its own merge
c33366264; merged 9702fc73d with JS10.15 and window3). Bun's runtime leftovers. `Bun.sliceAnsi` and `Bun.wrapAnsi` are one ECMA-48
recognizer (`js/bun/bun/ansi.ts`, registered by `go/arbace/js/bun/bunansi.ae`: CSI, OSC with OSC 8 links, DCS, nF and C1) over UAX
#29 clusters and their widths, with a style model of SGR that closes and reopens the styles at a cut or a newline;
`Bun.stringWidth` and `Bun.stripANSI` run on it. Node's `Timeout` and `Immediate` handles run over the host's virtual clock
(`go/arbace/js/bun/timers.ae`: `ref`, `unref`, `hasRef`, `refresh`, `close`, `_destroyed`, `_idleStart`, `Symbol.toPrimitive` and
`Symbol.dispose`; the clears take a handle, a number or the id's decimal string), each handle's state its object's data and only
the live timers indexed (a map of every handle kept them for ever: `async-iterator-stream.test.ts`, one `setImmediate` a chunk,
reached 2.9 GB); an unreferenced timer keeps the loop alive only while I/O does, and node:net's socket timeouts are unreferenced,
as in Node. `performance` stays JS10.11's `perf.go` and `global` JS10.13's; bun:test's fake timers (`jest` and `vi`:
`useFakeTimers({now})`, `advanceTimersByTime`, `advanceTimersToNextTimer`, `runAllTimers`, `runOnlyPendingTimers`,
`getTimerCount`, `clearAllTimers`, `isFakeTimers`, `useRealTimers`) run a clock of the test's own that `Date`, `process.hrtime`
and `performance.now` follow. `node:buffer`'s `resolveObjectURL` reads a record the host keeps beside the WHATWG blob store
(`bunurl.ae`); `node:path` takes Bun's spellings, and String objects through one conversion that runs `Symbol.toPrimitive` once,
in reading order (`pstr`, which replaces JS10.13's per-function wrapper); node:os's priorities and `tmpdir`, an async
`events.once` with `kFirstEventParam`, `CryptoHasher`'s `"buffer"` encoding and the SHA-512/224 and SHA-512/256 aliases; the
corpus runs mount a scratch `/home/bun` (`bin/lib/jsi/bun-check.bash`). The own case `bun-runtime-leftovers`, with the controls
`leftovers-ellipsis-ignored` and `leftovers-basename-whole-suffix` and its `self` check. Against `check-bun.edn` (scoped runs, not
recorded): about 374 rows gained over its base, none lost; on the merged state 5,670 rows gained over 357 files, none lost. Two
files reach the wall cap since JS10.13 and JS10.11, not by this merge: `async-iterator-stream.test.ts`, whose "closed with
return()" tests hang since `net.connect` exists (10 rows), and `serve-pending-promise-abort-leak.test.ts`, where fetch's direct
stream lets three tests run on to their 5 s timeouts (2 rows). Out of scope: `os.loadavg` runs `uptime` and `glob/path-length`
runs bash (JSS76), `fake-timers.test.ts` needs vitest and `glob/scan.test.ts` fast-glob (JSS77 (a)), the timers' `jscDescribe` and
`estimateShallowMemoryUsageOf` are bun:jsc's (§17.3, parked). Open: jsi's TypeScript `export function` gives a `toString` that
starts at `export` (`go/arbace/js/ts.ae`, `tsDeclaration` passes the statement's start to `tsDeclarationWorker`; an `.mjs` is
right).

**As built: JS10.16** (queue 663, 2026-12-12; js1016-1212 at b69bed7ea, from cf1f70fa2; merged d4a299f26 after JS10.14, window3,
the JS12 splice and the row). The streams of the Bun layer. The WHATWG layer's `CompressionStream` and `DecompressionStream`
(`go/arbace/js/whatwg/04-encoding.ts`) take Bun's `"brotli"` and `"zstd"` in their uncompressed forms: the encoders write RFC
7932's uncompressed meta-blocks and RFC 8878's raw blocks at the flush, the decoders stream (rolled back to the last whole unit)
and refuse a compressed meta-block or block by name with `ERR_METHOD_NOT_IMPLEMENTED`; their errors are TypeErrors with
node:zlib's codes and the original error as `cause`. The second argument is validated as a queuing strategy plus Bun's level per
format (gzip, deflate and deflate-raw 0-9, brotli 0-11, zstd 1-22), the level reaching Go's compress/flate, zlib and gzip through
`zNew` (`go/arbace/js/whatwg/natives.ae`'s `newZStream` and `zLevel`, printed in the full layout, edited and read back by
`bin/repr-go read --full`); the output comes in steps of at most the high water mark or the chunk's size, each step after the
first waiting on the readable (whose high water mark is 1), a chunk over 128 KiB coded after two of the host's immediates, and
gzip's reader takes concatenated members as one stream (`Multistream(true)`), junk after them an error. On the Bun host alone
(`03-streams.ts`, `08-fetch.ts`): a body takes Bun's chunks (strings and any buffer source) and `text()` follows Bun's rule (the
byte runs through one UTF-8 decoder, each string chunk less one leading U+FEFF; `js/bun/bun/sink.ts`'s `readableStreamToText`
too); `ReadableStream.prototype` has `text`, `json`, `bytes`, `arrayBuffer` and `blob`, `readMany` on its default reader and
`util.inspect.custom` (with `WritableStream`); the direct stream gives its reader the writes of one tick as one chunk, has
`error()` and its source's `close()` hook, and a cancel drops its pending writes; an async iterable's body is bytes;
`FormData.from` and `toJSON`; `HTMLRewriter` refused as parked (survey §10.2). The seams `$readableStreamState` and
`$readableStreamWatch` let node:stream's `isReadable`, `isErrored`, `isDisturbed` and `finished()` see WHATWG streams
(`js/bun/node/stream.ts`). The own case `own/bun-streams` holds it, with the faults `compress-whole` and `direct-per-write` and a
layer-replace control (`test/js/controls-bun.txt`). Over the area's 15 files (`bin/jsi bun check --only`, against the record) the
passes went from 64 to 217, none lost: `streams.test.js` 0/1 to 79/106 (its load had failed), `compression.test.ts` 12/69 to
53/74, `web-stream-state.test.ts` 1/47 to 28/47 (7 HTMLRewriter rows parked by the refusal's own text), `custom-inspect.test.js`
23/46 to 26/46. Left pending for JS11.4: real brotli and zstd compression (no encoder in Go's std: a port; about 12 rows),
Bun.serve's native response sink fed by a CompressionStream (`pause` on the native socket; about 8), the direct stream's
backpressure contract (write promises, `flush(true)`, desiredSize, the 64 KiB buffer; about 11), `Response.textStream`,
`Bun.generateHeapSnapshot`, a `Request` from one object, tee() 50,000 deep and the native consumers' timeouts, the 2^31 limits
(their children need near 2 GiB, beyond the run's cap), the GC and leak probes, the other web-stream classes' inspect output (a
util.inspect slice) and node:stream's Uint8Array handling. The samples' `spawn/caps` failed once under load (a child's 3 s wall
cap) and passed on the next three runs: a timing flake, not the slice's.

**Ruled** (the user, 2026-12-12 evening, through main): **JSS80 (a)**: Bun's `test.failing` tests whose body passes on Arbace are
n/a, each listed by row in a class of their own (`test/js/divergences-bun.edn`'s `:failing-passes`, 33 rows at the record of
2026-12-12: 32 of `js/node/assert/deep-equal.test.ts`, 1 of `js/bun/resolve/require.test.ts`): the mark records a bug in Bun, not
the specification. The class's `:programs` restrict its `:match`, the mark's own text, to the listed rows, so that a listed row
failing for another reason stays pending (`arbace.js.buncheck`'s `class-of` takes `:programs` as `bin/reap`'s classify does); the
samples keep the negative control, `modifiers.test.ts > failing that fails passes` (a throwing body passes) and
`_control/test-failing-that-passes` (a passing body must not count as a pass). **JSS81 (a)**: §17.4's extras parked for the tag,
revisited after the milestone: HTTP/2, HTTP/3 and QUIC, `node:http2`, `node:cluster`, `node:inspector`, `node:vm`, `Bun.password`
and `worker_threads`, added to the survey's §10.2. Only a row whose sole reason is one of them is n/a (`:parked`'s matches:
HTTP/3's refusal at the reason's start or a child server that refused it, a builtin module of theirs the registry refuses, the
module `bun` without `password`): 4,233 rows at eval, 4,203 of `body-stream.test.ts`'s HTTP/3 variants; `bun-serve-args.test.ts`'s
argument check, which Bun makes before any refusal, stays pending, and so do the rows of HTTP/2's files that time out rather than
meet a refusal (`serve-http2-protocol.test.ts`'s 201, `fetch-http2-client.test.ts`'s 41): JS11.4 makes the layer refuse HTTP/2 by
name first.

**Ruled** (the user, 2026-12-12 evening, through main): **JSS82 (a)**: the sandbox outside its mounts is absent: ENOENT for a path
outside every mount, as a container's view has it; `/` a virtual directory listing the mount points; a symbolic link with an
absolute target allowed when it resolves inside a mount; nothing of the host leaks. It replaces EACCES outside the mounts,
`process.chdir`'s included (the host's path mapping, `go/arbace/js/bun/fs.ae`'s `hostPath` and `node_fs.ae`'s `readPath`). **JSS83
(a)**: rows that need what the sandbox lacks by design are n/a in a sandbox-by-design class, each row listed with its reason:
`/proc`, spawning `/bin/sh` or another host program, a writable `/bun/test`, `os.userInfo`'s USER and SHELL. **JSS84 (a)**: rows
whose expectation is Bun's own bug or JavaScriptCore's internal representation are n/a, each listed with its evidence (Node's or
the specification's behaviour), as JSS80's are: util-inspect's "no assertion failures 2" (a Float32Array's zeros as `0n`),
text-encoder's two string-width rows (`isStringOneByteRepresentation` after `.replace`), setInterval.test.js's fixture named in
another case than the file at the pin when expectations.txt does not take it out. **JSS85 (a)**: rows that allocate 2 GiB or more,
beyond the sandbox's 4 GiB cap and jsi's 2^28-byte ArrayBuffer bound, are in a budget class outside the denominator, each row
listed: string-decoder's 2, streams-string-limit's 9 and those the re-record finds. The classes are added at the re-record
(`test/js/divergences-bun.edn`).

**Ruled** (the user, 2026-12-12 night, through main): **JSS86 (a)**: rows that construct objects by the million and check that the
process's resident memory stays bounded, which an interpreter cannot finish within the cap, are in a budget class outside the
denominator, each row listed with its iteration count and the measured time an iteration, revisited once Arbace's own native back
end exists: request-clone-leak.test.ts's (about 9 million Request constructions at 69 µs each) is the type case; rows that read
JavaScriptCore's heap API (heapStats().objectTypeCounts, estimateShallowMemoryUsageOf, jscDescribe) are JSS84's
(request-method-getter.test.ts's); zlib's leak.test.ts and node:fs's and AbortSignal's leak rows fall under the one or the other,
by whether they read the resident memory or JavaScriptCore's heap. The class is added at the re-record.

**Ruled** (the user, 2026-12-13 morning, through main), each as recommended: **JSS8 (a)**: ECMA-402 (Intl) is parked for the Bun
layer as for test262; its rows are n/a (`:intl402`, 101 rows at the re-record of 2026-12-13, fuzzy-wuzzy.test.ts's load among
them), and sweep-U's en-US Intl (f06e302f7) stays unmerged. **JSS87 (a)**: Unix-domain sockets are allowed inside read-write
mounts, as files are (JSS82 (a)'s model), and absent elsewhere (ENOENT); `:unix-socket`'s 39 rows are work (main's slice U).
**JSS88 (a)**: rows correct but slower under the interpreter (about 7 to 8 times native) than Bun's 5 s test timeout or the file's
cap are a budget class outside the denominator, `:speed`, each row listed with its measured seconds, revisited with Arbace's own
native back end. **JSS89 (a)**: rows whose result depends on the host's load are a budget class, each listed with its measured
time and cap: eval's `:unstable`, and AOT's `:aot-capped`, `:aot-timing`, `:aot-load`, `:aot-clock` and `:aot-flaky-http2`.
**JSS91 (a)**: `:bun-flaky`'s rows stay n/a: Bun's test/flaky-tests.txt is honoured as its expectations.txt is (JSS72 (c)), each
row listed.

**Ruled** (the user, 2026-12-13): **JSS90 (a)** (asked in the VM's session): Bun.gc(true), a full collection, gives the freed heap
back to the OS after it, as JavaScriptCore's full collection does: the Bun driver's gc native calls runtime/debug's FreeOSMemory
after the agent's Collect (bun:jsc's fullGC likewise), since Go keeps its heap's high-water mark otherwise
(timer-gc-roots.test.ts's resident memory). **JSS92 (a)** (through main): Linux's abstract-namespace unix sockets live in a
namespace private to the sandboxed run, invisible to the host and to other runs (main's slice U, for fetch.unix.test.ts's abstract
row); a path-named socket is JSS87 (a)'s, inside a read-write mount. **JSS93 (a)** (through main): Go's TLS client cannot restrict
the signature algorithms it offers; a one-file patch of the standard library's crypto/tls exposes them, applied to the JavaScript
and Bun driver's own build alone (go build's -overlay, under the crop's keyless paths), never in overlay/go, so the gate's key
does not change.

**Ruled** (the user, 2026-12-13, through main): **JSS94 (a)**: the sandbox emulates owner mode bits: every file in the mounts
appears owned by the guest (uid and gid 1000), and the sandbox applies the owner's bits itself on open, access, readdir,
traversal, create, unlink, rename and exec, whatever the host's uid; EROFS still wins in a read-only mount. Verdicts no longer
depend on whether the host runs as root (main's host does, the VM's does not: fetch.test.ts's "bad permissions throws" rows failed
there and passed here). It amends JSS83 (a): a row n/a only because mode bits refuse is work (main's slice P), and its :sandbox
entry is removed once it passes.
**JSS95 (a)** (the user, 2026-12-13, through main): inspect-error.test.js's "the error a second load of a module that failed to
build rejects with" is n/a under JSS84 (a), Bun's transpiler's internals: Bun's parser recovers past an error
(src/js_parser/lexer.rs's expect and unexpected log and go on), so `const v = {b: {},),r,};` logs two or more errors, which
VirtualMachine.rs's process_fetch_log makes an AggregateError, and the second load re-throws through JavaScriptCore's
JSModuleLoader::duplicateError; Arbace's parser stops at its first error (read for its behaviour alone, nothing ported; a
recovering parser after the tag).
**JSS96 (a)** (the user, 2026-12-13, through main): a row whose test leaves `expect(asyncFn).toThrow()` (or `.not.toThrow()`)
unawaited and then stops its server is n/a under JSS84 (a), Bun's runtime's internals: Bun's matcher runs the event loop until the
function's promise settles (src/runtime/test_runner/expect.rs, `vm.wait_for_promise`), so the fetch ends before the server stops;
Arbace's judges the promise after the test's body. Each row listed with its evidence (a nested loop in the matcher after the tag).
**JSS97 (a)** (the user, 2026-12-13, through main): a row that bounds the resident memory, passes at eval and exceeds its bound at
AOT by Go's heap goal alone is a budget class of the AOT level, listed with its measured memory: fetch.test.ts's "bounds memory
when the upload target is slower than the download source" (66.3 and 68.7 MB at AOT against 64, under 64 at eval; the bytes in
flight bounded), revisited with Arbace's own native back end.
**JSS98 (a)** (the user, 2026-12-13, through main), narrowing JSS91 (a): `:bun-flaky` takes only a row that varies here, listed by
its id with a passing and a failing run measured; a row of a file Bun's test/flaky-tests.txt lists that fails every time is fixed,
or classed with its evidence under the other rulings, before the tag. Measured at 3f065f6b8, the 15 listed files with failing rows
(HTTP/2's and HTTP/3's left out) run twice at eval: 421 rows fail in both runs, one in one alone (fetch-gzip.test.ts's streaming
zstd with NO_LIBDEFLATE). The class is narrowed when the slices that sort the 421 are merged (QA, QC, QD on main's host, QB here).
**JSS99 (a)** (the user, 2026-12-13, through main), amending JSS83 (a) for these two alone: the sandbox gains two parts of the
guest's own. `/proc/self/fd` lists the guest's virtual descriptors (node_fs's table), its readlink giving the guest's path;
nothing of the host is shown and no other `/proc` exists. `/dev/full` stands beside `/dev/null`, a write to it failing with
ENOSPC. Main's slice QA builds them, with controls in both directions (filesink's descriptor-leak rows, bun-write's ENOSPC rows).
**JSS100 (a)** (the user, 2026-12-13, through main): the certificates BoringSSL loads and Go's crypto/x509 refuses, with an
IPv4-mapped IPv6 or a 5-byte iPAddress subject alternative name (48 rows of fetch.tls.wildcard.test.ts), load in the Bun
driver: a patch of crypto/x509, and what crypto/tls needs of it, through JSS93 (a)'s `go build -overlay`, for the Bun driver's
build alone (no other build and no gate key moves). Main's slice QC round 2 builds it; what a name matches stays
serverIdentity's.
**JSS101 (a)** (the user, 2026-12-14, through main), extending JSS99 (a) to these descriptors and nothing else: the guest's
`/proc/self/fd` lists too the files bun:sqlite holds open, by guest path alone ("As built: a database's descriptors").
**JSS102 (a)** (the user, 2026-12-14, through main): fetch-gzip.test.ts's row of a gzip response past 1 GiB is a budget class, at
jsi's 2^28-byte ArrayBuffer bound: measured, it rejects in 15.05 s; alone under 12 GiB its peak is 1.77 GB and the gunzip 8.6 s.
Raising the bound comes after the tag.
**JSS103 (a)** (the user, 2026-12-14, through main): zstd.test.ts's "asks CPUID once, not for each context" reads `/proc/cpuinfo`
and is `:sandbox` under JSS83 (a); the sandbox gets no synthetic file.
**JSS104 (a)** (the user, 2026-12-14, through main), amending JSS83 (a) for this one alone, as JSS99 (a) did: the sandbox gains a
simulated `/dev/zero` beside `/dev/full`: its zeros are made by Arbace's own code, the host's device is never opened, and no other
device is added. fs-oom.test.ts's rows that read it are run, not classed.
**JSS105 (a)** (the user, 2026-12-14, through main): seven pieces that follow Bun's own code stay, as code from Bun under its MIT
license, named in each file's header and in LICENSE.md: errprint.ae, bun.ae's githubAnnotation, load.ae's resolveMsg, node.ae's
layerESM, sqlite/wrapper.ae's Database, tls.ts's sniName and host name guard, ccomp.ae's nextIsFrame. It covers these seven only: any
further port of Bun's code is the user's to allow first. Printing React elements in Bun.inspect waits until after the tag (the same
day).

**As built: JS11.4a** (queue 663, 2026-12-12; js114a-1212 at 68222b18f, merged with JS11.4e 785d46fa4). node:crypto's keys and
signatures (`js/bun/node/crypto.ts`). KeyObject's constructor takes only the layer's token. A secret KeyObject (createSecretKey,
generateKey(Sync) for hmac and aes) keeps its bytes in a WeakMap, so every key argument accepts it; it exports to a buffer or to
JWK. The asymmetric keys (rsa, ec on P-256, P-384 and P-521, ed25519, x25519) are handles of the WHATWG layer's Web Crypto
natives, reached through the seam `$cryptoKeys` that `10-crypto.ts` exports (`web.get`), not a global; Go's crypto/rsa, ecdsa,
ed25519, ecdh and x509 do the work. createPublicKey and createPrivateKey take PEM, DER and JWK; pkcs1 and sec1 are read by
wrapping them as spki or pkcs8 in DER, and pkcs1 is written by unwrapping; a certificate gives its public key through
X509Certificate; a key's kind is found by trying each kind in turn. generateKeyPair(Sync) applies its encodings through export.
Sign, Verify, sign and verify cover RSASSA-PKCS1-v1_5, RSA-PSS (Node's salt-length constants), ECDSA in DER (converted from r||s)
or ieee-p1363, and Ed25519. publicEncrypt and privateDecrypt are OAEP with oaepHash and oaepLabel. MD4 is RFC 1320's, in
TypeScript; hkdf's zero length fails the derivation as Node's does. Own case `own/bun-crypto-keys` (RFC 8032's Ed25519 test 1, RFC
1320's MD4, RFC 5869's HKDF test 1, SHA-512/256), controls `crypto-keys-ecdsa-raw` and `crypto-keys-md4-as-md5` (each must fail)
and `crypto-keys-self`. Over node:crypto's and Web Crypto's 27 files, 812 passing rows of the record became 941, none lost.

**As built: JS11.4e** (queue 663, 2026-12-12; js114e-1212 at 56835fa93 on JS11.4a, merged 785d46fa4). node:crypto's leftovers over
the WHATWG layer's natives and Go's std alone, each algorithm written from its specification and checked against its vectors:
`go/arbace/js/whatwg/kdf.ae` holds BLAKE2b (RFC 7693), Argon2d, Argon2i and Argon2id v0x13 with H' (RFC 9106), scrypt (RFC 7914)
over std's PBKDF2, ECDH's key pairs, secrets and SEC 1 point forms, a modular exponentiation and ML-KEM (FIPS 203, crypto/mlkem),
exposed through `$cryptoKeys`; `natives.ae`'s digests gain SHA-224, MD5 and SHA3-256/384/512, and Web Crypto SHA3-256/384/512 as
the Modern Algorithms draft names them. node:crypto gains scrypt(Sync), argon2(Sync), ECDH and createECDH, finite-field
Diffie-Hellman with RFC 2409's and 3526's MODP groups computed from their formula, generatePrime and checkPrime by Miller-Rabin,
PKCS#1 v1.5 and raw RSA (privateEncrypt, publicDecrypt, the paddings of publicEncrypt and privateDecrypt), encrypted private keys
(PBES2 PKCS#8 by RFC 8018 and RFC 1421's Proc-Type PEM; ERR_MISSING_PASSPHRASE), sec1 export, HMAC by RFC 2104 over the digests
std lacks (ripemd160, BLAKE2, MD4), blake2b256, Cipheriv and Decipheriv as Transforms and Sign and Verify as Writables, and
ML-KEM-768 and -1024 keys in SPKI, seed PKCS#8 and AKP JWK with encapsulate and decapsulate. The Bun driver's main package carries
`//go:debug rsa1024min=0` (`go/arbace/jsi/bun/godebug.ae`), so Go's crypto/rsa accepts the 512-bit keys Node generates and uses.
Own case `own/bun-crypto-kdf` (RFC 7914's and RFC 9106's vectors, SHA-3, ECDH and DH agreements, the MODP tails, primes, encrypted
keys, ML-KEM round trips), controls `crypto-kdf-argon2-swapped` and `crypto-kdf-modp-k` (each must fail) and `crypto-kdf-self`.
The 27 files: 941 passing rows became 1,074, none lost. Left: ML-DSA (FIPS 204, not in Go's std) and crypto-extra-memory's 8 rows
(the collector's external-memory accounting), for a ruling; the raw key formats, Certificate, CryptoHasher's SHAKE aliases and
smaller validation rows pending.

**As built: JS11.4d** (queue 663, 2026-12-12; js114d-1212 at 687bd267c, from c0955e21a, merged 964495a28). The web streams'
leftovers. The Bun host's direct stream (`03-streams.ts`'s `setUpDirectStream`) keeps Bun's backpressure contract with a reader:
written bytes are held until a read takes them, up to the strategy's high water mark in bytes (64 KiB by default); at that mark
`write()` returns one parked promise, shared by every later write and by `flush(true)`, resolved with the bytes written since it
armed when a read drains them, or `false` on cancel. A read takes everything held as one chunk, and the end queues what is held.
The source's pull runs at the read, and again only once it has settled and a delivery has answered its read; its methods are read
once, at construction, and a cancel after `end()` does not reach the source's cancel. `write()` refuses null
(ERR_STREAM_NULL_VALUES) and anything neither a string nor a buffer source (ERR_INVALID_ARG_TYPE); destinations that take the
whole body never park (fault `direct-no-park`). A tee's reads, close steps and source cancels past a depth of 128 links run a
microtask later (`teeStep`, fault `tee-recursive`), so a chain 50,000 deep no longer overflows the stack; on this engine it still
takes about 9 s against the tests' 5 s. Response and Request have Bun's `textStream()` (`08-fetch.ts`'s `bodyTextStream`): UTF-8
with the BOM dropped and split sequences joined, the body used and its stream locked at once and released at the end, a non-buffer
chunk erroring it and cancelling the source. A Request built from one object takes its body whatever the method. `Bun.write` takes
a ReadableStream, whose error becomes the write's. A compression flush parked on backpressure wakes when its readable goes away.
An object-mode write given no encoding passes `undefined` (`js/bun/node/stream.ts`). bun:test kills the `Bun.spawn` children of a
test that times out, Bun's documented zombie process killer (`js/bun/test.ts`). Own case `own/bun-streams-direct`, controls
`streams-direct-no-park`, `streams-tee-recursive` (faults), `streams-object-mode-encoding` (layer-replace) and
`streams-direct-self`. Over its 18 files: body.test.ts 596 to 689, textstream-wpt 5 to 15, compression 53 to 56 (run alone),
pipeTo-shutdown-gc 1 to 2, web-stream-state 28 to 29, node-stream-uint8array 4 to 5; streams.test.js 80 to 88 with six rows the
record passes cut by the sandbox's 120 s wall cap, which the deep textStream tests' 5 s timeouts now reach (the file never
finishes inside the cap, at the record's base either; bun:test's `test.concurrent` run concurrently, as Bun does, is main's
buntest slice). Still pending: Bun.serve's native response sink (`pause`, a sink fed by a CompressionStream), real brotli and
zstd, the deep chains' speed, web-stream-state's native consumers, and the 2^31 limits (children near 2 GiB, beyond the 4 GiB
cap).

**As built: JS11.4b** (queue 663, 2026-12-12; js114b-1212 at c2e87e4a1). bun:sqlite's user-defined functions:
`Database.prototype.function(name, [options], fn)` and `aggregate(name, {start, step, inverse, result, ...})`, with the options
`varargs`, `deterministic`, `directOnly` and `safeIntegers` (the function's overriding the database's) and Bun's argument errors.
An aggregate with `inverse` is a window function: `result` is called for each row through xValue, and its xFinal then calls
nothing. Without rows an aggregate gives its start value; a step returning `undefined` keeps the accumulator. Arguments are what a
column of the same value reads, and results are stored as the same value is when bound. A result SQLite cannot hold is a TypeError
"User-defined function NAME() returned an invalid value". What a callback throws comes out of the call unchanged: it is kept,
SQLite gets `sqlite3_result_error`, `dbError` throws it in place of SQLite's error, and no callback runs after it. While a
function runs, every native call on its connection throws TypeError "This database connection is busy executing a query". SQLite's
own refusals are `SQLiteError`s (SQLITE_MISUSE for a name over 255 bytes or too many arguments, SQLITE_BUSY for replacing a
function under a running statement). No C changed: the glue registers clib's node program's
`pysqlite_func/step/final/value/inverse/destroy` as its own `ci.Natives` before the library opens, and calls
`pysqlite_create_function` and `pysqlite_create_window_function`. Own case `test/js/own/bun-sqlite-functions`; control
`sqlite-udf-throw-lost` (the glue's fault: the thrown value lost, SQLite's error in its place) must fail. The update hooks need an
update-hook helper in the C glue (`pysqlite.c`) and are left to the C crop. The "Refused: ... `function` and `aggregate`" sentence
of As built: JS10.8 no longer holds.

**As built: JS11.4g** (queue 663, 2026-12-12; js114g-1212 at 1f944dbdf, from JS11.4b's c2e87e4a1). bun:sqlite's update hooks and
the file's time. `Database`'s `onInsert`, `onUpdate` and `onDelete` (`go/arbace/js/bun/sqlite`) are accessors on the prototype. A
value that is not callable gives "Expected a function or null"; null and undefined remove a hook. On a closed Database the hooks
read null and setting one throws "Database has closed". The hooks are SQLite's `sqlite3_update_hook`, whose C callback is a
function of the library's program made by the glue through ci's API (`Prog.Fn` with a native body, its `Addr()` the pointer), so
neither pysqlite.c nor the node program changes. A hook is called with the Database as `this` and as the first argument, then the
table, the rowid (a BigInt in safeIntegers mode) and the schema, and the connection is busy meanwhile. What it throws goes at once
to `process`'s "uncaughtException" listeners and the statement goes on; with none, it is rethrown from a microtask and the process
ends with status 1. The busy rule now reaches `Statement.as()`, `safeIntegers()` and `Database.loadExtension()`, which also
refuses null bytes in its arguments with ERR_INVALID_ARG_VALUE. aggregate() reads its options once, in Bun's order. A database
file whose directory does not exist is refused with SQLite's own SQLITE_CANTOPEN before a connection is made: interpreted, such an
open was a connection's setup and teardown, and sqlite.test.js's 40,000 failed opens burned their child's CPU cap. Records:
own/bun-sqlite-hooks (row `own/bun-sqlite-hooks`), with the controls `_control/sqlite-hook-update-as-insert` (the glue's fault
`hook-update-as-insert`) and `_check/sqlite-hooks-self`. sqlite.test.js passes 555 of 674 uncapped (499 at JS11.4b). It takes
126-136 s alone on a loaded host and still meets the check's 120 s cap. About 70 s of its process's CPU is SQLite interpreted by
ci (`sqlite3_step` 47 s, `sqlite3_prepare_v2` 12 s), and ci's loaded program makes each forced GC four times dearer. The remedy is
SQLite compiled by cf2g (`clib.RegisterCompiled`, `bin/pyi-clib aot-forms sqlite`, linked by the driver through
`bun_sqlite_links`), not built here.

**As built: JS11.4i** (queue 663, 2026-12-12; js114i-1212 at f6584aa61 on 964495a28). WebAssembly on the Bun host, over the page
world's API and wai, as one implementation. `go/arbace/js/page/wasm` takes its world as a `Host` interface (the page world's
fifteen methods; `*page.World` satisfies it) and `Options`, whose zero value is the page world's behaviour (`Install` is
`InstallWith(w, Options{})`). `Source` reads the Streaming entries' source. `Catchable` throws a machine's trap to the export's
caller as a RuntimeError, not the page's uncaught error, and refuses a missing import object in Bun's words. `GCObjects` exports a
struct or array reference as an exported GC object (the JS API's internal methods: null prototype, not extensible, no properties),
which goes back to Wasm as that reference. `Globals` defines `WebAssembly.Global` (i32, i64, f32, f64; `value`, `valueOf`),
exports globals as Global objects and links a Global object of the same type and mutability as an import. The Bun host
(`go/arbace/js/bun/wasm.ae`, `Host.Install`'s `installWasm`) installs it through a `wasmHost` whose classes define no global of
their own, with every option set. compileStreaming's and instantiateStreaming's source is read by the layer's
`js/bun/internal/wasm.ts` over the WHATWG Response, as the Web API's "compile a potential WebAssembly response" reads it: a
Response or a promise of one, the Content-Type trimmed and byte-case-insensitively `application/wasm` with no parameters, an ok
status, an unused body, read chunk by chunk (each an ArrayBuffer or a view, neither detached nor out of bounds). The Bun driver's
key and print take `go/arbace/wai` (`bin/lib/jsi/bun.bash`), and its AOT programs link it with the print; jsi's own build still
never compiles wai or the Bun host. Rows: wasm-streaming 8 → 34, all its rows passing, its seven unhandled-error rows gone;
test-timers 7 → 8; jest-extended's toBeEven and toBeOdd held with WebAssembly defined; eval and AOT verdicts equal, no row
regressed. Own case `own/bun-wasm` with the control `wasm-status-unchecked` and `_check/wasm-self`; samples 205 rows, 85 controls
held. The page world unchanged: shim 45 rows and 12 controls, page 5 and 18, wasm 112 and 8. Out of the slice: crypto-random's
grown-memory randomFill (node:crypto), fuzzy-wuzzy's `node:tty`, fs-stats' `Stats.prototype` accessors, zlib's resizable-buffer
messages, `.wasm` module loading.
(Since js-shim-cure-1222 `GCObjects` and `Globals` are gone from the options: both worlds have them always, doc/wasm/WAI.md §10.4.)

**As built: JS11.4c** (queue 663, 2026-12-12; js114c-1212 at 8cbb8434a, merged with JS11.4f). HTTP/2 refused by name (the user
parked HTTP/2, HTTP/3 and QUIC, JSS81 (a)). The serve glue's `parkedError` refuses as node:http2 does: an Error with code
ERR_BUILTIN_NOT_PROVIDED whose message reads "Arbace's Bun layer does not provide X (parked: §17.4, HTTP/2)". Bun.serve's `http2:
true` throws at once, before the listener, and fetch's `protocol: "http2"` or `"h2"` rejects at once. With
BUN_FEATURE_FLAG_EXPERIMENTAL_HTTP2_CLIENT set to 1 or true, fetch over https offers h2 beside http/1.1 by ALPN, unless `protocol`
pins HTTP/1.1. A server that takes h2 meets the refusal in net.go's tlsDial; one that takes http/1.1 or no protocol is spoken to
over HTTP/1.1, as Bun falls back, and plain http: is unaffected. The driver takes bun's `--no-warnings`, and process.emitWarning
is silent under NODE_NO_WARNINGS=1. The own case own/bun-http2-parked holds this, with the negative control h2-never-offered (the
host's fault fetch-h2-never-offered) and its `_check` self. Still pending: fetch's proxy; serve-http2-protocol's fixture, which
meets the refusal only after bun:test's 5 s hook timeout; and the HTTP/3 refusal's wording, which still reads "out of reach".

**As built: JS11.4f** (queue 663, 2026-12-12; js114f-1212 at 17f0aaf8a, on JS11.4c's 8cbb8434a). fetch's `proxy` (Bun's fetch.mdx,
"Proxying requests"; RFC 9110 §9.3.6, RFC 9112 §3.2.2-3.2.3) lives in the serve glue (`go/arbace/js/bun/serve.ae`) over the
fetch natives (`net.ae`). The option is read once per fetch (`proxySpec`): `false` none; `undefined`, `null` or `""` the
environment's; a URL string or a URL; or `{url, headers, respectNoProxy}`. `true` throws, and another value is ignored. A URL that
does not parse rejects with "fetch() proxy URL is invalid", a scheme other than http: and https: with code
`UnsupportedProxyProtocol`, and a proxy beside `unix` with "fetch() cannot use a proxy with a unix socket". Each hop judges its
own proxy (`proxyFor`). The environment's comes per scheme (`http_proxy`/`HTTP_PROXY`, `https_proxy`/`HTTPS_PROXY`, then
`all_proxy`/`ALL_PROXY`; a quoted empty value is empty). `no_proxy` (`NO_PROXY` when unset or empty) matches `*`, names and their
subdomains, addresses and `[::1]`, IPv4 blocks and `host:port`; an explicit proxy honours it unless `respectNoProxy: false`.
Proxy-Authorization comes from the URL's userinfo (percent-decoded, Basic) unless the headers give one, then the headers follow.
An http origin's request goes to the proxy in absolute form with the proxy's fields and `Proxy-Connection: Keep-Alive`. An https
origin's goes through a CONNECT tunnel (`fetchProxy.connect`: authority form, `Host`, the proxy's fields). Its reply is read in
whatever pieces it comes, its Content-Length and Transfer-Encoding are ignored on a 2xx, and the bytes past its head are the
tunnel's first; then TLS to the origin offers http/1.1 alone. An https proxy is spoken to over TLS first (`fetchProxy.dial`) with
the fetch's `tls` less `checkServerIdentity` and `serverName`, which are the origin's. A status that is not 2xx rejects with Bun's
`ERR_PROXY_TUNNEL` ("Proxy refused to open a tunnel: STATUS REASON", with `status`, `statusText` and `headers`) and is never
followed. Pooled connections are keyed by the proxy (its URL and fields) beside the origin, so a redirect to another https origin
opens a new CONNECT. A fetch aborted before its goroutine dials makes no connection, and a connection made after the abort is
closed at once. The WebSocket client takes Bun's options object (`protocols`, `headers`, `proxy`, `tls`) and reaches a ws: origin
through the proxy by a CONNECT tunnel; wss: is still not provided. fetch's arguments (fetch-args.test.ts): the input is converted
once (a throwing `toString` rejects, and it is called once); an object with a `url` is the request's init, the second argument's
members over it; `host:port/path` without a scheme is http; `timeout`, `verbose` and `unix` are read up front (a throwing getter
rejects); and GET and HEAD (and TRACE) with a non-empty body are rejected ("fetch() request with GET/HEAD method cannot have
body.", ERR_INVALID_ARG_VALUE) unless the request upgrades. On the Bun host the WHATWG Request constructor takes a body on GET and
HEAD (Bun's rule; `08-fetch.ts`, which test/js/whatwg/request states), and Blob has Bun's `json()` and `formData()`. Own case
`own/bun-fetch-proxy`; its control is `_control/proxy-bypassed` (the fault `fetch-proxy-bypassed`). Still out: brotli and zstd
content codings (`http.Decode` leaves them), wss: with or without a proxy, an async generator function as a body, and `--smol` and
an unhandled early rejection's report in the driver.

**As built: JS11.4h** (queue 663, 2026-12-12; js114h-1212 at dd3bb2236, on 785d46fa4). The Bun child's start, and fetch's and
Bun.serve's odds and ends. serve-http2-protocol's 198 "beforeAll hook timed out" rows came from two faults, not from the start's
time: the child driver flushed its 64 KiB buffered standard output only at exit, so a fixture's port line never reached its
parent, and `process.stdin`'s listeners read all of standard input on the loop, so a server waiting for its input's end served
nothing. `go/arbace/jsi/bun/cli.ae`'s `soonFlushed` now flushes 5 ms after a write as well as at exit (the same bytes in the same
order), and `go/arbace/js/bun/spawn.ae`'s `readStdinAsync` reads standard input in a goroutine, posting a data event a read and an
end event, the loop kept alive meanwhile (`process.stdin`'s flowing mode, with a streaming decoder when an encoding is set, and
its async iterator; `Bun.stdin`'s whole reads unchanged). The fixture is up in 0.08 s, and the rows now stop at the parked
`node:http2` client (`:parked`). `Buffer.prototype.fill` writes its pattern once and then copies the filled part after itself,
doubling: a per-byte loop took 5-6 s for the fixture's 5 MiB `Buffer.alloc` and about 4 s for the harness's 3 MiB tempDir, now
0.4-0.6 s. Bun.serve gains Bun's argument errors (the port's ERR_OUT_OF_RANGE at the constructor and at reload, every option
checked before any is taken, so a reload that throws leaves the server unchanged; websocket's idleTimeout and perMessageDeflate;
unix with a hostname or without http1, in Bun's words before the sandbox's refusal); the hostname reported as given ("0.0.0.0",
"[::1]" unbracketed, null the default; the url stays localhost); `server.fetch(input, init)` with its url; a socket's data as a
Buffer; and directory routes `{ dir }` at "/x/*", served by BunFile hooks (`js/bun/bun/io.ts`'s `dirCheck` and `dirServe`) as RFC
9110 has them: GET and HEAD only (else 405 with Allow), the index, a 301 to the slash form with the query kept, 404 for dot
segments, empty segments and encoded separators raw or decoded, the realpath held to the root, Last-Modified and a weak ETag,
If-None-Match then If-Modified-Since giving 304, a single Range (206 or 416) and If-Range by exact date. The WHATWG layer gains
Bun's spellings under `host.bun` (`08-fetch.ts`): ERR_BODY_ALREADY_USED, "Body is disturbed or locked" for a used or locked body's
`clone()`, `Response.redirect`'s ResponseInit (302 for any other argument), the keepalive stream-body message. Rows:
serve-directory-routes 1 → 30, bun-serve-args 41 → 64, body-clone 60 → 74, response 13 → 22, body-mixin-errors 11 → 19,
bun-server 50 → 55, fetch-keepalive 34 → 37, client-fetch 23 → 24; no regression against the record. Own case
`own/bun-fetch-misc` (with a child that prints and then reads its standard input), controls `fill-doubling-shifted` and
`dir-ims-inverted`, `_check/fetch-misc-self`; test/js/bun-serve/sandbox states Bun's "0.0.0.0 served as 0.0.0.0". Still out: the
`node:http2` client (parked), FetchSession, fetch.tls and connection reuse, HTML imports for .html routes, a request aborted on
the client's disconnect, streaming 413 and the direct stream's `pull()`, the router's "/x/*" matching "/x" (401 where Bun gives
301).

**As built: JS11.4l** (queue 663, 2026-12-12; js114l-1212 at 8f018fd47, from js5-1211's 05cd8acde). bun:sqlite's rows, bindings
and counts. bun:internal-for-testing's `setSQLiteColumnNameTransform(statement, fn)` reaches the glue through a registry of
package bun, `bun.RegisterNative` (pending.ae), which adds a native module ("arbace:native/sqlite") from a package that imports
bun; the Statement's id comes from a function the JavaScript half hands over in a static block, so user code holds no way in. The
transform turns each column name into the key of the rows of get(), all() and iterate() (values(), raw() and columnNames keep
SQLite's names). It is called with the name alone, once a name until the names change, its result converted by ToString (a Symbol
a TypeError); what it or the conversion throws ends the run and leaves no keys kept; the connection is busy meanwhile; null and
undefined remove it, another value is "Expected a function or null". The column names are read after the first step, so a
statement kept across a schema change (by this connection or another process) has the new names. Binding: an ordinary object, an
arguments object or a Proxy binds by name from its own properties (the second spelling read only when the first is absent) and
what follows it is ignored; another object (a Date, a Map, a RegExp, an Error, a boxed string, ...) is a value, a TypeError; an
empty array clears the bindings; `db.prepare(sql, value)` binds a single value only for a statement of one parameter, in the
Database's mode; strict mode names a missing parameter bare, or as written when the statement has a numbered one (?N, or $N, :N,
@N with N an array index); a detached view is a zero-length blob; a getter that finalizes the statement or closes the Database
ends the bind with "Statement has finalized" or "Database has closed" (before, ci's SQLite crashed on the freed statement).
Changes are the statement's own, 0 for one sqlite3_stmt_readonly calls read-only (FTS5's writes at a COMMIT, SAVEPOINT or
RELEASE); Database#run and #exec add up their statements' and skip the blanks before each, a vertical tab among them. The reset
that ends a get() or an iterator left early throws its error (a deferred foreign key's at the commit). A transaction whose
callback returns a promise already rejected rolls back. serialize() gives a Buffer, "Can't do this on a closed database" when the
name's toString closed it; serialize, fileControl and setCustomSQLite refuse null bytes (ERR_INVALID_ARG_VALUE); fileControl's
other values are "Expected result to be a number, null or a TypedArray"; raw() gives an INTEGER's and a REAL's 8 bytes,
little-endian. Records: own/bun-sqlite-rows, with the controls `_control/sqlite-transform-uncached` (the glue's fault
`transform-uncached`) and `_check/sqlite-rows-self` (its row to be recorded by the next whole passing `bin/jsi bun --check
--record`). sqlite.test.js passes 630 of 674 uncapped (555 at JS11.4g), in about 138 s alone; column-types.test.js and
sql-timezone.test.js pass whole. Still failing, none of them the glue's alone: the process's exit closing its databases (the WAL
checkpoint of three tests and an iterated INSERT's commit; the host has no exit hook), collection releasing connections and
statements (seven: FinalizationRegistry and Bun.gc), Worker (six), node:vm's timeout inside a step (ten), heapStats, RSS and
interpreter speed (four), Bun.SQL's SQLite adapter, Bun.ModuleGraph (two), node:sqlite, Bun's internal SQL helpers, a Statement
over Bun's own native object, /proc/self/fd and a database file in Bun's read-only tree (two), and the sandbox's message for a
path outside the mounts.

**As built: JS11.4k** (queue 663, 2026-12-12; js114k-1212 at a9462451f on 05cd8acde). The WHATWG layer's and the console's
leftovers. The prelude's console lays out arrays by Bun's estimated line: a comma past 80 breaks it, a string element counts its
characters without quotes, "... N more items" takes a line of its own, and a multi-line item keeps lines of its own. `console.dir`
takes a BigInt depth as the number. A group indents an inspected value's every line, but not a string's own breaks; `formatArgs`
takes the group's indentation, so `util.format` is unaffected. `timeLog` and `timeEnd` write to standard error, `[Nms]` alone for
the empty label, `timeLog`'s values each as `console.log` prints one. `%d` and `%i` of a number from 1e21 or below 1e-6 give one
digit: the number divided or multiplied by 10 until it has one, floored, as Bun's `src/jsc/ConsoleObject.rs` (5e-7 gives 5, 5e-324
4). Request (`08-fetch.ts`): a present `signal: null` detaches from the input's signal (the standard's step
27). On the Bun host `new Request(request)` copies the input's body, the input left readable and a used one still refused, and a
subclass's request is read through its own `url`, `method` and `headers`, the headers checked as a Headers' are. The parked: the
Bun host's global `Worker` (`99-install.ts`) and `Bun.build` (the prelude's `parkedFunc`) throw ERR_BUILTIN_NOT_PROVIDED naming
survey §10.2, so their rows fall under `:parked`. SHA-3 in crypto.subtle was JS11.4e's. Own case `own/bun-console-request`,
controls `consolereq-signal-null`, `consolereq-dir-depth` and `consolereq-self`. Rows: request 15 to 20 of 20, web-crypto-sha3 7
to 18 of 18, console-timeLog 1 to 4 of 4, console-log 1 to 5 of 7. Still pending: fetch's use of a subclass instance as is
(serve.ae's `fetch_`), the Map and Set iterators' previews (an engine accessor), console.group's error excerpts with JSC's carets,
request-method-getter's JSC heap census, request-clone-leak's millions of constructions within the 120 s wall cap, and Bun's `},
{` layout after an object in an array, which awaits a ruling on the sample proc/inspect.

**As built: JS11.4j** (queue 663, 2026-12-12; js114j-1212 at fd312db46, from js5-1211's 05cd8acde). The Bun driver's command line
and reporter as Bun prints them (`go/arbace/jsi/bun/cli.ae`), and `bun test`'s options in bun:test (`js/bun/test.ts`, which reads
them as JSON from the driver). The command line. Bun's runtime flags are taken before the verb or the entry, and after `run`
before its file. They are kept as `process.execArgv` as typed. `--bun` (`-b`), `--smol`, `--silent` and `--install=MODE` (`-i`)
change nothing in the sandbox. `--no-warnings` is JS11.4c's. `--env-file FILE` adds the file's variables that the environment does
not set. A flag after the file is the program's. `-p`, `--print`, `-pe` and `--print=` print the code's value as console.log
prints it (a direct eval in the CommonJS module's scope). `--eval=` is `-e`. An unhandled rejection of a run is handed to
`process`'s "unhandledRejection" listeners when the run ends. One that no listener takes is reported as an uncaught error is, with
status 1. `bun test`'s options: `--bail[=N]`. `--todo`: a todo test with a body runs; its failure is shown as the todo's, and its
pass is a failure. `--only`: `.only` across every file. `--preload FILE` (`-r`, `--require`, `--import`): the file's beforeAll
runs before the first test file and its afterAll after the last; its beforeEach and afterEach run around every test, outermost.
Test and describe are refused there in Bun's words, as they are outside `bun test`. `--isolate`: accepted; every file already has
the run's one realm. `--concurrent`, `--max-concurrency N` (0 is none), `--rerun-each N`, `--retry N`. `-t`: a test it does not
match is neither run nor counted. `-u`, `--dots`, `--only-failures`, `--timeout`. bunfig.toml's `[test]` gives `onlyFailures`,
`todo`, `only`, `bail`, `root` and `preload`. CI is read once, as the run begins; Bun's repository preload, `test/preload.ts`,
sets it. Test files. A path starting with `./` or `/`, or one that names a file, runs as it is. Any other argument filters the
test files found under the working directory, or under bunfig's `root` (docs/test/discovery.mdx). The reporter. Files are printed
relative to the working directory when under it. A file that does not load counts as a failed test and an error, and an error
between tests as an error alone; each gets its block. A syntax error gets its source lines, a caret and its position, in Bun's
words for the end of the file. A describe whose callback threw becomes an error between tests, and its tests are not run. A
failure that is no error (a `.failing` test that passed, a timeout, a todo that passes) is printed under its line after "^". A
pass after retries shows its attempt. Under `--dots`, passes, skips and todos are dots, and a file's path is printed only before a
line. `--bail` prints its line. The summary gives the errors, "snapshots: +N added, N updated" and "N snapshots, N expect()
calls", and counts the files that ran. With FORCE_COLOR and no NO_COLOR, the error line is bold, the expected values green, the
received values red, and the verdicts coloured. Snapshots. `-u` replaces a snapshot that differs, and writes a new one in CI too.
It writes the file again from the snapshots the run checked, and keeps the old file when `--bail` stopped the run. A snapshot
file's path over PATH_MAX fails its test. A snapshot matcher of an expect() made in another test is refused.
`toMatchInlineSnapshot(a, b)` is (properties, snapshot). On a `bun test` command line, an inline snapshot that is missing, or that
differs under `-u`, is written into the test file with Bun's literal: one line in backquotes, else lines indented two more than
the call's line, or as the template it replaces. Bun's refusals hold: no call site in the test file, a computed or escaped name, a
spread, more than two arguments, a snapshot that is not a string literal, two values for one site, a call inside another's. In the
check's own run (Bun's tree, read-only), a missing inline snapshot fails as before. **Approximations:** The engine gives a call no
source position. The kth inline snapshot call that runs is taken for the kth call site in the file's text (a site run more than
once: the last site for the calls past it). An unhandled rejection is reported when the run ends, not after the microtasks of the
task that rejected it. Only syntax errors get a source frame: a thrown error has no stack. The diff is not coloured. Records:
own/bun-cli (row `own/bun-cli`, to be recorded once `own/bun-nodefs` passes again), with the control `_control/cli-load-uncounted`
(the reporter's fault `reporter-load-uncounted`). Over the brief's 42 files, 69 rows go from fail to pass and none from pass to
fail. The whole check: 24,753 rows, 16,747 pass.

**As built: JS11.4m** (queue 663, 2026-12-12; js114m-1212 at a5f166d3a, from b13097464). fetch's and Bun.serve's leftovers.
`Bun.FetchSession` (Bun's fetch.mdx, "Fetch sessions"; bun.d.ts's FetchSessionInit) lives in the serve glue
(`go/arbace/js/bun/serve.ae`) over a pool of its own in net.go's connPool: a session's keys carry the prefix `session|ID|`, so
another session and plain fetch never take its connections; `keepAlive: false` closes each connection after its response unless
the request says `keepalive: true`; `keepAlive.idleTimeout` (seconds, default 300, at most 14,280) closes a connection idle that
long, and `maxIdleSockets` closes the longest-idle one of a key past the cap; `close()` (and `[Symbol.dispose]`) closes the idle
connections and the session stays usable; a collected session (a FinalizationRegistry) has its idle connections closed and those
in flight closed as they come back. The session's tls configuration is made once, so its `checkServerIdentity` runs once per
connection; a request's own `tls` replaces it as a whole, and a request's own `checkServerIdentity` gets a connection of its own,
closed afterwards. A request's proxy or unix replaces the session's (undefined, null, "" and a value that names no proxy keep it).
The constructor refuses as Bun does (fetch-session.test.ts's messages; a `proxy` that names no proxy is ERR_INVALID_ARG_TYPE with
Node's "Received"); Bun.FetchSession is not enumerable on Bun. `session.fetch` is bound (it holds the session), `fetch(url, {
session })` does the same, and a `session` that is not a FetchSession rejects. fetch's `length` is 1; `fetch()` without arguments
rejects with Bun's message; `fetch.preconnect` refuses a URL without a host or with port 0, and dials (and shakes hands) ahead,
parking the connection in plain fetch's pool, unless the environment's proxy takes the origin. A refused connection is
ECONNREFUSED ("ECONNREFUSED: Unable to connect. Is the computer able to access the url?"), its `path` without the URL's userinfo;
a host beyond the loopback reached through a proxy on the loopback is the proxy's to reach; an object without a `url` as a
request's proxy is ignored. TLS (fetch.tls.test.ts; `tls.ae`): the verification's results in OpenSSL's order, the validity periods
last, so an expired certificate's CERT_HAS_EXPIRED wins over its trust's failure; a self-issued leaf whose key usage lacks
keyCertSign is not self-signed (UNABLE_TO_VERIFY_LEAF_SIGNATURE); NODE_EXTRA_CA_CERTS is read once (its path against the working
directory) and its certificates are the trust anchors of a configuration without `ca`, or, when one does not parse, none and
Node's warning ("Warning: Ignoring extra certs from ..."); a peer that does not speak TLS is EPROTO; BUN_CONFIG_HTTP_IDLE_TIMEOUT
bounds a handshake on a silent peer (ETIMEDOUT); a cross-origin redirect drops the caller's Host; a response the server sent
before it reset the upload is read. Redirects are followed on the head unless the 3xx body is empty (whose connection goes back to
the pool first); a Location with a raw control byte is Malformed_HTTP_Response and one with another scheme
UnsupportedRedirectProtocol; `keepalive: false` sends no Connection field. Bun.serve sees its client hang up (`http/server.go`:
the connection watched while a handler works or a body streams; a close, a reset or a half-close, as uWS keeps no half-closed
connection; a forced stop too): the request's signal (it follows a controller of the server's) aborts, the request is no longer
pending, a streamed body's reader is cancelled, a response that comes late has its body's stream cancelled at once, and an
upgraded request is no longer pending though its handler's promise is. A route "/x/*" takes "/x/" and below, never "/x"; a
directory route takes its bare prefix too and answers it with its 301 (Bun routes "/static/admin" past "/static/admin/*" to the
directory route). An async generator function is the body of the iterable it makes, and an async-iterable body's `next` is read
once as the body is made and again for each chunk (`08-fetch.ts`'s extractBody, bunIterable: a getter that throws fails that
chunk, where a cached `next` streamed forever). The WebSocket client speaks wss: (Bun's `tls` option, inside a proxy's CONNECT
tunnel too). A Request subclass given to fetch is read again by the constructor. Bun.listen's listener has `getsockname(out)`
(family, address and port by Reflect.set; a non-object refused). Own case `own/bun-fetch-session`; its control is
`_control/fetch-session-shared` (the fault `fetch-session-shared`: every session's connections in plain fetch's pool). Still out:
unix sockets (the sandbox), Brotli and zstd content codings (the zlib bucket's), TLS session resumption, `tls.ciphers` (node:tls's
server ignores its own), an async `checkServerIdentity` and the SNI callback (node_tls's), the request body as a stream in
Bun.serve (a body is read whole before the handler: maxRequestBodySize on a streamed body, a direct stream's pull() on the
request, a streaming 413), a 204 or 304 Response with a stream body (the WHATWG constructor refuses it), Bun's return() after an
async-iterable body's last chunk and on a refused chunk (03-streams.ts), and a WebAssembly GC object's refusal in getsockname (the
engine's).

**As built: JS11.4n** (queue 663, 2026-12-12; js114n-1212 at 5f87cac6c, from js5-1211's 1eca4f588). Bun's own tests run with Bun's
repository preload, as Bun's runner runs them. The driver's `test` verb, the check's (`bunc_one` runs each file from the tree's
root, `--cwd /bun`), reads the working directory's bunfig.toml's `[test]` table as `bun cli`'s `bun test` does (JS11.4j's
`bunfigTest`). Bun's runner (`scripts/runner.node.ts`) runs `bun test test/PATH` from the repository's root, and Bun reads the
working directory's bunfig.toml alone. That file has `root = "test"` and `preload = "./test/preload.ts"`, so each file of the
check now runs after `test/preload.ts`: the harness's `expect.extend` matchers (`toThrowWithCode`, `toBeBinaryType`, ...) and
`process.env` as the harness's `bunEnv` (CI=1, NO_COLOR=1, TZ=Etc/UTC, ...). The options reach bun:test as JSON, as on the command
line, without `files`: the test verb is no `bun test` command line. CI is read when a test asks, after the preload set it, as the
runner's GITHUB_ACTIONS=true makes it at Bun's start. Both paths share `runTests` (`cli.ae`): the preloads run first, as files of
their own whose hooks are the run's. While they run, the main module is the test file the run loads first (`bun.TestOptions.Main`;
runner.ae's `loadTestFile`), as Bun sets main before it loads the preloads (`reload_entry_point_for_test_runner`). So `Bun.main`
in a preload, and the module `bun` the harness imports there, hold the test file's path. A preload that throws loads no test file,
as in Bun's test command, which loads the preloads again before each file and fails the file's load with a rejected preload's.
Each file's `(load)` fails with the preload's error (bun:test's `preloadFailedFile`), the status 1, and `bun test` prints each as
a file that did not load. Before, the error was one error between tests and the files ran. `process.binding("uv")`: the host's
errno table (`node_fs.ae`'s `errnos`, through the native `uvErrors`) as `UV_<NAME>`, Linux's errnos negated, and `errname(code)`
("Unknown system error N" else); any other name throws "No such module: NAME". `process.getBuiltinModule(id)`: the builtin `id`
names, as `node:module`'s `isBuiltin` takes it, as require gives it (the native `builtin`), else undefined; a non-string id throws
ERR_INVALID_ARG_TYPE. **Approximations:** a missing preload fails the files as a throwing one does (Bun ends the run with "preload
not found"). Every preload runs even after one threw (Bun stops at the first). The uv binding holds the errno table's 17 codes.
Records: own/bun-preload (a bunfig preload's matcher and environment, Bun's repository's layout, a throwing preload, the uv
binding and getBuiltinModule), with the control `_control/preload-failure-ignored` (the driver's fault `preload-failure-ignored`:
the test files loaded after the preload threw) and `_check/preload-self`. Over 98 files of every directory of the selection,
against the same head without the change: 8 rows go from fail to pass (fs.test.ts's 3 `UV_ENOENT` rows,
url-fileurltopathbuffer.test.ts's 5 harness-matcher rows) and none from pass to fail but node-timers.test.ts's two "has reasonable
performance when nested" rows, which fail as often without the change (a stack overflow in the nested-setImmediate child).
Pending: `Listener.getsockname`, whose listener is made in serve.ae's JS (the address it needs is the third value `N.listen`
returns already); builtin-esm-lazy-exports.test.ts's getBuiltinModule row, which fails earlier on bun:jsc's `describe`.

**As built: JS11.4o** (queue 663, 2026-12-12; js114o-1212 at aacd86f6b, from js5-1211's 4fbfb7642). node:crypto's, Blob's and the
web streams' remaining rows. ML-DSA (FIPS 204) is Go 1.27.1's crypto/mldsa (`kdf.go`'s mldsaKeys, mldsaSign, mldsaVerify, natives
through `$cryptoKeys`): ml-dsa-44, -65 and -87 join ML-KEM as one family of AKP keys in `js/bun/node/crypto.ts` (a key its seed,
32 bytes for ML-DSA and 64 for ML-KEM, and its public key; SPKI and seed PKCS#8 under RFC 9881's OIDs 2.16.840.1.101.3.4.3.17-.19,
encrypted PKCS#8 too, JWK kty AKP), signed and verified with no digest (a digest named is BoringSSL's COMMAND_NOT_SUPPORTED, as
Bun's) and with sign's and verify's `context` (FIPS 204's ctx; for any other key "Context parameter is unsupported"); ML-KEM-512,
which BoringSSL lacks, is ERR_OSSL_EVP_UNSUPPORTED_ALGORITHM. The raw key formats: raw-public (ed25519's and x25519's 32 bytes, an
EC point uncompressed or compressed, the AKP public key), raw-private (ed25519's seed, x25519's scalar, EC's d) and raw-seed (the
AKP seed), each refused where Node refuses it. Node's argument checks: pbkdf2's in Node's order before the callback (keylen 0 a
failed derivation, String objects taken before any buffer), padding and saltLength 32-bit integers, verify's signature a view,
oaepHash and oaepLabel typed, ECB's undefined IV, an odd-length hex string, scrypt's options read once; PKCS#1 v1.5 decryption
refused (Node's CVE-2023-46809 change, Bun's too); a PKCS#1 key private or public by its DER. randomFill counts the view's
elements and fills when its callback runs, an error for a view resized below its offset or detached. A Hash whose stream end took
the digest is not finalized (digest() gives it once more, a non-empty update fails), SHAKE's outputLength 0 an empty digest, a
detached view empty input. getCipherInfo (OpenSSL's NIDs), Certificate (SPKAC), crypto.Hash, crypto.Hmac and ecdh.setPublicKey
deprecated (DEP0179, DEP0181, DEP0031), Hmac's kHandle and Diffie-Hellman's own verifyError checking their receiver
(ERR_INVALID_THIS), CryptoHasher's shake-128 and shake-256. Bun's Blob (`05-blob.ts`, the Bun host's alone): a lone buffer source
its one part, an undefined part skipped, slice's string argument the type and any non-number no bound, `name` taking strings, a
Blob of bytes refusing write, unlink, delete and writer (stat undefined), a file-backed Blob cloned as its bytes; a Blob's stream
not yet read taken whole at once by Bun.readableStreamTo* (the seam `$blobStreamBytes`, Bun's ByteBlobLoader); detached chunks no
bytes in readAllBytes, the readableStreamTo* and node:stream/consumers. A Bun body's async iterator is closed by return() with no
argument, and the Bun host's tee shares chunk objects (`03-streams.ts`). Readable.fromWeb. Bun.write writes bytes at hand at once
and refuses a Blob of bytes as its destination first; BunFile.write's options.type and slice's type are lowercased (`io.ts`). Own
case `own/bun-mldsa-blob` (ML-DSA-44's public key from the zero seed against draft-ietf-cose-dilithium's example), controls
`mldsa-context-dropped`, `blob-stream-not-whole` and `mldsa-blob-self`. Over its 18 files: node-crypto 189 to 218 of 218,
crypto-pqc 6 to 17, pbkdf2 16 to 54 of 54, crypto-rsa 20 to 23 of 23, crypto-invalid-this 1 to 4 of 4, blob-write 6 to 16 of 16,
stream-fast-path 56 to 76 of 76, body-async-iterator 28 to 49, blob 124 to 129, body-clone 75 to 79, none lost. Left: Node's
upstream PQC scripts (`--no-addons`, node:cluster), fetch's streaming uploads and aborts (web-stream-state, body-clone), Bun's
MIME table, the deep chains' speed, and the 2^31 rows.

**As built: JS11.4p** (queue 663, 2026-12-13; js114p-1212 at dadb48eb7, from js5-1211's fa5a18f2c). Headers as Bun has them, a few
Bun.serve and fetch rows, and small leftovers. Headers (`08-fetch.ts`). Names and values are checked a code unit at a time, never
by a RegExp (Deno's headerInitWithPrototypePollution). On the Bun host, a name or a value may be any string, and a code unit above
255 is refused in Bun's words. A bad name gets "Invalid header name: 'N'". A bad value gets "Header 'Name' has invalid value",
which never quotes the value. A name Bun knows (WebCore's header names as Bun's headers.test.ts lists them, and Set-Cookie) is
spelled as Bun spells it; any other is named as given. get, has and delete without an argument throw WebIDL's TypeError. forEach
reads the list again after a change, as WebIDL's does. On the Bun host, forEach refuses what it cannot call with
ERR_INVALID_ARG_TYPE in Node's words. Set-Cookie entries come after every other name, one entry per value. An iterator walks the
current sorted list by index, and once done it stays done. When the host removes a name (`headersDropNative`, the seam's
`dropHeader`), an iterator with no change by script since its last step goes on from the first name after the one it stood on.
Bun's server removes a Response's Content-Length when it knows the body's length, as it writes the response and as a static route
takes it. toJSON and Bun.inspect list the names Bun knows first, then the others, each in the order first given. The sorted list
is built in one pass and rebuilt only after a change. formData's parse errors carry ERR_FORMDATA_PARSE_ERROR. On the Bun host a
Response takes a body with a null body status (204, 205, 304), which its server never writes. A Bun.file body is marked as a
file's. Limits and hooks. The synthetic allocation limit (`05-blob.ts`, Bun host only) is set by bun:internal-for-testing's
setSyntheticAllocationLimitForTesting through the seam `$syntheticAllocationLimit`, or else by
BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT; by default there is none. Past it, text() fails with ERR_STRING_TOO_LONG, json() with
JSON's wording of it, and bytes() with RangeError "Out of memory". This holds for Blobs, Request and Response bodies, and Bun.file
(`io.ts`); arrayBuffer() has no limit. A header value joined past the limit fails with "Out of memory", as does a Set-Cookie list
of more than a limit's worth of 8-byte entries. decodeURIComponentSIMD decodes as Bun does. It takes a string's UTF-8 bytes or a
view's bytes. A "%" not followed by two hex digits is one U+FFFD that takes three units. The result is decoded as UTF-8 with
replacement. lowercaseHeaderNameSIMD lowercases ASCII A-Z only. process.constrainedMemory() follows Node's documentation: the
memory the system limits the process to, here RLIMIT_AS (the sandbox's ulimit -v), else 0. Bun.file(path).json() of an empty file,
or of a BOM alone, rejects with "Unexpected end of JSON input". Bun.sleep past 2^31 - 1 ms never resolves and keeps the loop alive
(native `forever`); under the virtual clock it had resolved at once. The wire. Header names and values are isomorphic-encoded
(net.go's `isoStr`): a code unit below 256 is one byte, so U+00E9 goes out as 0xE9 however the string is held. Read fields are
isomorphic-decoded (`flat`), and a redirect's Location bytes are read as UTF-8. A chunked body's framing is held to RFC 9112
§7.1, as llhttp holds it. The chunk size is 1*HEXDIG, followed by the line's end or by ";". Every line, trailers included, ends
with CRLF. A bare LF is refused, and a CR followed by anything but LF is refused as soon as that byte arrives. Such errors are
`http.ChunkError`, which fetch reports as InvalidHTTPResponse; a malformed head is Malformed_HTTP_Response. A response's
Connection: close ends its connection (RFC 9112 §9.6), whether its body is whole or streamed. server.upgrade answers a
Sec-WebSocket-Version other than 13 with 426 and "Sec-WebSocket-Version: 13" (RFC 6455 §4.4). The request then counts as
answered, and what its handler throws next is dropped. Static routes (serve glue; RFC 9110 §8.8.3 and §13.2.2). A Response route
of status 200 whose body is known, and not a file's, carries an ETag: its own, or else 64 bits of FNV-1a of its bytes. A GET or a
HEAD is answered after its preconditions. If-Match (strong comparison), or else If-Unmodified-Since against Last-Modified, fails
with 412. Then If-None-Match (weak comparison; a comma inside a quoted tag belongs to the tag), or else If-Modified-Since, gives
304. Handler errors. An error from a handler that no response answers is reported as Bun reports it (native `handlerError`). It is
printed as an uncaught error is (under bun test, against the running test), and the run ends with status 1. No "uncaughtException"
listener sees it, and the server keeps serving. An error after the client hung up is dropped. Records. Own case
`own/bun-headers-serve`, with controls `decode-cursor-by-one` and `empty-json-parsed` and `_check/headers-serve-self`.
test/js/whatwg/headers and response, which are Bun-host samples, now state Bun's behaviour. Rows over the slice's 15 files at
fa5a18f2c: headers 114 → 142 of 144, fetch_headers 5 → 11 of 11, deno headers 23 → 27 of 28, decodeURIComponentSIMD 219 →
230 of 230, blob-oom 0 → 17 of 24, bun-serve-static 31 → 45 of 48, serve-if-none-match 14 → 29 of 29,
bun-serve-propagate-errors 7 → 17 of 17, bun-serve-headers 3 → 10 of 10, fetch-chunked-size 11 → 20 of 20, sleep 2 → 3 of
3, bun-file 5 → 6 of 12; 376 rows from fail to pass. No regression over 164 files of js/bun/http, js/web/fetch, js/deno/fetch,
js/web/request and js/bun/io. Still out: the direct stream's controller and its socket lifecycle (`03-streams.ts`); Bun's MIME
table for a Blob's served type; Bun.S3Client; the codes error-code-mirror wants beyond formData's; heapStats' string counts; and
headers totalling 4 GiB.

**As built: JS11.4q** (queue 663, 2026-12-13; js114-fetcha-1212 at af09059e2, main's slice A, from js5-1211's a183a46a9). fetch's
client in the Bun layer: over fetch-args, client-fetch, fetch-redirect and fetch-keepalive, 63 rows failed at the head and 14 fail
now. Errors by name: `http.ReadResponse` returns `*http.ResponseError{Code, Err}`, Malformed_HTTP_Response for a status line or a
field line that is not one and InvalidContentLength for a bad or conflicting Content-Length, which the fetch maps to its
rejection's code; a TLS record error in the middle of an exchange is EPROTO; a name with a label over 63 bytes gets getaddrinfo's
ENOTFOUND; redirect "error" rejects with UnexpectedRedirect on any 3xx. Refusals before a request, in the serve glue's fetchWith,
before the Request is built: a blank or invalid URL, a scheme other than http, https, data or blob, blob: behind another scheme,
the redirect values, header names, tls options for an http: URL, a body on GET or HEAD, a proxy beside unix, a Bun.file() body
that is a directory (EISDIR); 08-fetch.ts gives Bun's messages for data: and blob: and for formData's missing final boundary, and
resolves a blob: string before any Request is built. The wire: response field values are read as bytes; the upload runs on its own
goroutine while the response is read, and an upload still going after a 20 ms grace closes its connection, which is never pooled;
a stream body under the caller's Content-Length goes out unframed; a stale connection's retry is made only for a request with no
stream or body that is not POST or PATCH. The pool: at most 64 idle connections, the one idle longest closed with a FIN; at
checkout a MSG_PEEK drops a connection that holds unread bytes or an end. Own case own/bun-fetch-client, with the faults
fetch-codes-lost, fetch-pool-unbounded, fetch-pending-ignored, fetch-early-pooled and fetch-stream-framed.

**As built: JS11.4r** (queue 663, 2026-12-13; js114-serveb-1212 at 2506ca2e7, main's slice B, from js5-1211's a183a46a9). The
request body as it arrives: Bun.serve hands the handler a request as soon as its head arrives, its body a stream fed while the
client sends it. http/server.go reads a body before the handler only when it is already all in the reader's buffer (a
Content-Length body, or a chunked body whose whole framing is buffered or fails there); such a body that fails is answered 400, or
413 past the limit, without calling the handler, and a chunk size past the limit streams instead, so that the handler's read
fails. Any other body streams: an Exchange pump reads it off the connection at most one chunk (64 KiB) ahead of the program, the
rest waiting in the connection (backpressure), and the serve glue makes the request's body a ReadableStream (highWaterMark 0)
whose pull() makes one native read. maxRequestBodySize is the server's limit (SetBodyLimit): a Content-Length past it is answered
413 before the handler; a chunked body that outgrows it fails the reader with Bun's "Request body exceeded maxRequestBodySize" and
is answered 413 with Connection: close when the response has not started. When a body ends badly: a late malformed chunk is
answered 400; a client gone mid-body, or a response that ends ahead of the body, fails the reader with an AbortError ("The
connection was closed."), and a disconnect also aborts req.signal; after the response, an unread rest is read and dropped within
the idle time, else the connection is closed. Stopping: a connection whose next request has begun to arrive counts as busy for a
graceful stop; stop(true) after stop(false) escalates; server.port reads 0 once the stop has completed. Upgrades: upgrade()
refuses a request another server received, and answers the client's first subprotocol when the handler names none. The request's
URL reads its Host bytes as UTF-8, else the server's own host. TLS: each tls entry is its own crypto/tls configuration, chosen by
SNI (GetConfigForClient), names folded in A-Z alone and without a trailing dot, "*.x" one label down, the last entry for a name
winning; every entry after the first that has a key or a cert needs a serverName; key and cert arrays as OpenSSL takes them. The
serve glue also gives Bun.connect's Socket [Symbol.dispose] and registers the natives bodyStreams, bodyRead and bodyLimit. Own
case own/bun-serve-upload, with the controls upload-read-whole and upload-no-limit.

**As built: JS11.4s** (queue 663, 2026-12-13; js114s-1213 at 2c1614bab, from js5-1211's 20e48b93c). Bun's Blob and web streams
leftovers. In `05-blob.ts`, a Blob's parts are put on their list by definition, not by assignment, so an indexed accessor on
Array.prototype is read for a hole (the iterator's Get) but never called for the list itself (blob-array-fast-path.test.ts). On
the Bun host, Blob.text() follows Bun's Blob.toString: when the bytes begin with a UTF-16LE byte order mark (FF FE), the rest is
read as UTF-16LE code units, a trailing odd byte dropped and lone surrogates kept; otherwise the text is UTF-8 with its mark
dropped, decoded by the host's Encoding-standard decoder (encoding.go's), not the script decoder. structuredClone, which is the
prelude's (JS10.3), clones a Blob, a File or a Bun.file through the Blob seam's new `clone`: the prelude reaches the WHATWG
exports by the new native `N.web(NAME)` (process.go). A Bun.file's record carries its path as `bunName`, so its clone keeps the
path as its name, and a slice clones as the bytes of the slice. A blob: URL that URL.createObjectURL registered is a URL module,
as a data: URL is (resolve.go's target, load.go's blobModule): its Blob's bytes are the source, compiled as TypeScript when the
Blob's type names TypeScript, and the stack excerpts read the module's text. Once revoked, the URL resolves as any other specifier
and fails. In `03-streams.ts`, a direct stream's source and its pull, cancel and close are held by the stream's record alone and
dropped once the stream is terminal (canceled or ended), so a canceled direct stream that stays reachable lets its source be
collected (readable-stream-terminal-barrier-release.test.ts). On the Bun host, close() and enqueue() on a default controller that
can do neither throw Bun's ERR_INVALID_STATE TypeError, "Invalid state: Controller is already closed"
(serve-async-stream-client-abort.test.ts's render_missing row). The host's revokeObjectURL and resolveObjectURL (bunurl.go) check
"blob:" on the first five code units before converting the string, so 16M-unit strings cost O(k) (url.test.ts's object URL row).
The Go changes (bunurl, load, prelude, process, resolve) were edited as Go text and read back; every other file of the package is
byte for byte. Own case `own/bun-blob-js114s`, with the controls `blob-parts-set`, `blob-text-utf8-only`, `blob-clone-plain`,
`blob-import-as-js`, `direct-keeps-source`, `controller-closed-standard` and `blob-url-scan` (deliberate faults of the layer and
the host, and a replace), and the check `blob-js114s-self`. Rows: blob 129 to 134 of 148, blob-array-fast-path 11 to 12 of 12,
blob-file-name-ownership 1 to 2 of 2, readable-stream-terminal-barrier-release 2 to 3 of 3, url 27 to 28 of 28,
serve-async-stream-client-abort 2 to 3 of 5; streams 104, compression 31 and streams-leak 2 unchanged; none lost. Still open:
Blob.json() of a UTF-16LE mark, which goes through 08-fetch.ts's Response; Bun's interned MIME list (slice() keeping a registered
type, 2,300 names); Bun.connect's socket pause()/resume() (compression's stalled client); the 50,000-deep chains (about 10 s and
1.8 to 2.8 GB each, alone); and the fd row, which reads /proc/self/fd. At the merge (bf5911de6) the leftovers were classed: the fd
row :sandbox (JSS83 (a): no /proc), the four slice().type rows :bun-bug (JSS84 (a): the File API gives the empty type when
contentType is omitted, as Node does), the ten deep chains :speed (pending the ruling on speed).

**As built: JS11.4 BLOB** (2026-12-13, main's slice BLOB, js114-blob-1213 from js5-1211's d7eddbe74). Bun's blob.test.ts had
stalled at its "consuming a slice's stream after the Blobs were collected" rows since slice K (4847ba8ac), its 120 s cap reached at
42 of its 148 rows. Those rows wait, through Bun.gc and Bun.sleep(0), for a FinalizationRegistry to see every Blob they made
collected while a stream made from them is still unread. K's `streamSources` (05-blob.ts: what a body over a Blob's stream keeps of
the Blob, its type for blob() and a server's Content-Type) mapped the stream to the Blob itself, so the stream, held by the test,
kept its Blobs: their cells never died, no cleanup was queued, and the loop waited for ever. Neither the engine nor the Bun host's
FinalizationRegistryStrong was at fault (the registry is a live local; the agent's Collect queued nothing because nothing died).
A stream now keeps what a body needs: a host's file-backed Blob itself (its file is the store, and fetch's bodyPathFile sends a
file's unread stream as the file), else a record of the type alone, so the stream holds the bytes and not the Blob, as Bun's
stream holds the Blob's store; bodyPathFile asks isBlob first. blob.test.ts runs whole again: 148 rows, the record's every pass
passing and six of its failures passing too (135 pass, 2 skip, 11 fail: HTMLRewriter's seven parked rows and the four
slice().type rows, :bun-bug). Own case `own/bun-blob-collected` (each source's Blobs collected, the stream still yielding the
slice, a body over a collected typed Blob's stream keeping its type), with the controls `blob-stream-keeps-blob` (the layer's
deliberate fault: the stream keeps its Blob) and `blob-collected-kept` (the sample keeps the Blobs it tracks), and the check
`blob-collected-self`.

**As built: JS11.4t** (queue 663, 2026-12-13; js114t-1213 at 12e4b28f6 (dd378a408 and its record), the VM's slice, from main's
slice C1's aaa0e675c). The pending rows of crypto.test.ts, crypto.key-objects.test.ts and web-crypto.test.ts. The console
(prelude.ae's arrayLayout): an array's closing "]" goes on a line of its own only when the array broke (a comma past 80, a
multi-line item, more than ten items or an object first), not when its last item alone runs past 80; Bun's crypto.test.ts states
`[ 1, "<128 hex digits>" ]` on one line, and no Bun test states the other layout. node:crypto's EC keys on P-224 (secp224r1):
generateKeyPair(Sync) makes them (the natives' generate takes P-224 for ECDSA; Web Crypto's generateKey still asks only P-256,
P-384 and P-521), asymmetricKeyDetails names secp224r1, spki and pkcs8 export and read back (importAny tries P-224 last), ECDSA
signs in DER and ieee-p1363 (28-byte halves), and a JWK export is refused as Node refuses it, ERR_CRYPTO_JWK_UNSUPPORTED_CURVE
"Unsupported JWK EC curve: secp224r1." (RFC 7518 names no such curve), the error passed to generateKeyPair's callback. Web Crypto
(`10-crypto.ts`, `natives.ae`'s aesOp): ChaCha20-Poly1305 as the Modern Algorithms draft has it (a 256-bit key imported or
exported as raw-secret or jwk, alg C20P, never raw; generateKey; a 12-byte iv, additionalData, tagLength 128 alone, a wrong tag an
OperationError), written from RFC 8439 §2.3-§2.8 (the ChaCha20 block and Poly1305 over math/big; Go's std has no exported
ChaCha20-Poly1305); AES-CFB-8, the Bun host's alone as Bun's Web Crypto has it (a 16-byte iv, JWK alg A<bits>CFB8), SP 800-38A
§6.3 with s = 8 over crypto/aes; the format raw-secret for every secret key (raw kept beside it but for ChaCha20-Poly1305;
deriveKey imports its bits as raw-secret); and the synthetic allocation limit (05-blob.ts's, set by bun:internal-for-testing): a
ciphertext or plaintext, a wrapped key's bytes, a JWK's k past it fail with OperationError, as Bun's output buffer limit does. A
JWK's base64url is the engine's Uint8Array.prototype.toBase64 (a byte at a time in script took 7 s for the test's 768 KiB keys and
timed it out). Own case `own/bun-crypto-t` (RFC 8439 §2.8.2's AEAD vector, tag 1ae10b594f09e26a7e902ecbd0600691; SP 800-38A
F.3.7's CFB8-AES128; P-224's SPKI header; the limit at 4 KiB), controls `cryptot-p224-jwk-exported`, `cryptot-limit-unset`,
`cryptot-chacha-other-nonce`, `cryptot-cfb8-other-key` and `cryptot-array-broken` (each must fail) and `cryptot-self`. Rows at
aaa0e675c → now: crypto.test.ts, crypto.key-objects.test.ts and web-crypto.test.ts 499 → 502 passing of 540, the 41 files of
node/web/deno crypto, the console and util.inspect 1,359 → 1,362, none lost. Left: key-objects' worker.terminate() row (a
Worker, parked) and crypto.test.ts's shake128 2^31 row (Bun.spawn's ipc, parked).

**As built: JS11.4 QB1** (queue 663, 2026-12-13; js114-flakyqb1-1213 at 804baa761, the VM's slice, from js5-1211's 85b0eeab7).
Bun.serve's files, routes object and responses without content. The serve glue takes two parts of its own files, spliced in at a
marker line (`serveSource`): serve_file.ae and serve_route.ae. A Bun.file as a route (itself, as a Response's body or as its
unread stream) is opened for each request through a hook on the BunFile (io.ts, `arbace.bunfile.serve`): Last-Modified is the
file's time unless the route names one; a GET or a HEAD of a 200 is held to RFC 9110 §13.2.2's preconditions in their order
(If-Match strongly, else If-Unmodified-Since, then If-None-Match weakly, else If-Modified-Since, dates to the second in any of
§5.6.7's three forms), then to a single byte range (§14) with If-Range, answered 206 or 416, several ranges or a malformed one
passed over; a file that is not there leaves the request to the next route or the fetch handler. A handler's Bun.file answers a
Range likewise but has no Last-Modified, a slice is a 206 with its own Content-Range when the handler gave no header, and a file
that cannot be read goes to the error handler. Files past 1 MiB are written a chunk at a time as the connection drains, and
closed when the client goes. The routes object is checked as Bun checks it, with its messages (values, paths, parameter names, a
Response of status 0), before a reload takes anything; `false` hands a path to the fetch handler, a method that a narrower route
lacks goes to the next one that fits, GET answers HEAD, and a reload naming no routes object keeps the function routes alone. A
routed request's clone has its params copied and a CookieMap of its own. The statuses 101, 103, 204, 205 and 304 send their head
alone, a stream body cancelled: no framing field but a 205's Content-Length: 0 and a 304's decimal Content-Length as the program
gave it; elsewhere the body's own framing replaces the handler's Content-Length and Transfer-Encoding, except on a HEAD's
response without a body. Bun's Response alone takes status 101 (`bunSpelling`; the web shim refuses it as Fetch does), and a
fetched Response's headers are the program's to change. Own cases bun-serve-files and bun-serve-routes, each status followed by
another request on its connection; 13 controls. bun-serve-file.test.ts, stopped at its 120 s cap with 60 rows before, runs its
181 in 39 s: 168 pass, the 9 that fail need bun:ffi's dlopen (parked).

**As built: JS11.4, concurrent decoding** (queue 663, 2026-12-13; js114-brlock-1213 at 19f2886eb, the VM's, merged at
c71dcd8e6). Brotli and zstd run on the translated C libraries, whose allocator and globals are one thread's; several response
bodies decoded at once crashed the driver or cut a body short without an error (one row of the proxy files failed only under
load). ccomp.ae holds one lock a library over each step (init, a parameter, the work, the close), never while JavaScript runs.
The text of a body in several chunks is decoded by the host's UTF-8 decoder (`Utf8State` in 00-base.ts, on every host) in place
of a loop in script: 64 responses of 64 KiB read at once by text() took 6.5 s, now 0.21 s. Own cases bun-decode-concurrent
(fails on the driver before in every run at GOMAXPROCS 8 and 2) and bun-text-pieces (malformed and split sequences, the same
text as before), with their controls.

**As built: JS11.4 QB2** (queue 663, 2026-12-13; js114-flakyqb2-1213 at 85ca04c25, the VM's slice, from js5-1211's 85b0eeab7,
merged at c9597bd62). Bun.serve's error paths. A streamed response's head waits for the body's first bytes or the loop's next
turn, so a body that fails at once has put nothing on the wire. `error()` receives what a handler threw, a status no status line
carries (`Response.error()`'s 0), a locked or used body and a proxied body that failed before it was read. A value that is no
Response is said on standard error and answered 204 in production, else with a page that says so. Development mode, the default
unless `development: false` or `NODE_ENV=production`, answers an unhandled error with Arbace's own page (serve_page.ae), all it
embeds escaped, and `/bun:info` with the server's account, for a loopback client and a local Host alone. The idle timeout holds
for a request in flight (http/idle.ae): a handler that hangs, a client that reads nothing and a TLS client that never speaks are
closed, a stream that sends is not. A stream's framing is the server's (`unframed`, QB1's): a body of bytes' stream is sent as
its bytes, a proxied body is chunked unless a short one came whole, a HEAD's stream is cancelled. A client's hang-up in its own
upload is no error of the program's. An HTML import is taken as an object that names its file; as a route it is refused
(parked). node:http's server has `reload()`, `Readable.toWeb` fails where its Readable does, `end()` on a reset connection is no
error, and ports under 1024 are EACCES. The loop's own posts never wait for room in its queue, a socket reads at most four
pieces ahead of the program, and rounds of immediates give the sockets a moment (64 rounds after an event, then once every 4 ms of
the program's; half a millisecond since 2026-12-14: 20 µs could be over on one processor before Go's poller had run, and a byte then
waited hundreds of turns; own case bun-immediates-net, 400 round trips beside a loop of immediates, none over 30 turns, its control the
fault immediates-without-io). `JSON.parse` states its first-value faults in JavaScriptCore's words (jsonerr.ae). Own case bun-serve-qb2,
with 13 faults and its changed-sample and statement controls.

**As built: JS11.4 QE** (queue 663, 2026-12-13; js114-flakyqe-1213 at 02384b8b5, the VM's slice, from js5-1211's 95d4a5696,
merged at c786472a3). A child's standard streams may be open files. Bun.spawn's and spawnSync's `stdin`, `stdout` and `stderr`
take a number, looked up in the guest's own descriptor table alone (spawn_fd.ae): the child gets that open file, with the access
it was opened with and its position, shared from then on, and nothing else. A number the table does not hold is EBADF, never the
host's descriptor of that number. `"inherit"` gives the child the stream itself where it is an open file, so an unref'd child's
output outlives its parent; `bun test --dots` still relays it. A FileSink over a socket answers `flush()` and `end()` with
promises while the socket is full, and `Bun.file(fd)` reads a socket to its end. A child's exit is told once its pipes have
ended, or, when a grandchild holds one, once no read has come for 100 ms; what comes later is still delivered.
`import("bun:main")` is a wrapper module that imports the entry, not the entry's own namespace; `--preload`, `-r`, `--require`
and `--import` load modules before the entry (preload.ae), each awaited, for `bun run`, `-e`, a file and `bun test`, and one not
found ends the run with status 1. Own cases bun-spawn-fd and bun-main-preload, nine controls. Not provided: a child's `stdout:
Bun.file(path)`, bunfig.toml's top-level `preload` for `bun run`, `injectStdioReadError`.

**As built: JS11.4, the integration's own** (queue 663, 2026-12-13, on js5-1211). bun:test queues its describe callbacks and
runs them one at a time after the file's load, an async one awaited, so a test made after an await belongs to its group
(asyncdescribe.test.ts; 32b28a493). A test file's run has GOMEMLIMIT 2560 MiB under its 4 GiB address space: fs.test.ts's 1,200
recursive listings ended it at 452 of its 637 rows with the collector still waiting. `bunc_early` names each file whose run
ended at its cap or in a crash, with the rows it reached (WORK/early.tsv): the rows past that point are in no row, only fewer;
bun-caps.tsv holds the long files' caps, two to three times what each takes alone. The URL parser takes what a state only
appends in runs, percent-encoding passes over what its set does not hold, percent-decoding and forgiving-base64 go to the
engine's own decoders: a `data:` URL of 240 KB is fetched in 60 ms, not 7 s, with the same results on 13,000 seeded cases
(own/bun-url-runs). An RSA-PSS salt past what the key holds is an OperationError, not a crash (aaff81507). A node:net connection
both ends have finished no longer keeps the program running when nobody read it (own/bun-net-unread).

**As built: JS11.4 QC** (queue 663, 2026-12-13; js114-flakyqc-1213 at 9e5cae4fe, main's slice, merged at abbcc5b59). A server's
name as Bun matches it, for fetch, Bun.connect, WebSocket and node:tls (`serverIdentity`, tls.ae): Node's rule on each dNSName,
the subject's common names only when there is none, an address against the iPAddress entries alone, octet for octet; a host with
a byte outside letters, digits, "-", "_" and "." matches no name, a non-ASCII one is matched on its ASCII form. JSS100 (a)'s
overlay over TamaGo's Go (bin/lib/jsi/go-overlay, the Bun driver's build alone, each file applied only over the GOROOT file its
`.base.sha256` names): crypto/x509's parser.go loads an iPAddress as BoringSSL does, an IPv4-mapped one and one of another
length too, and crypto/tls's handshake_client.go sends as the server name a host whose zone id is none as Node reads it. What
the overlay lets in, Go's constraint check misreads (net.IPNet shortens a mapped address), so a CA that excludes every address
could have issued ::ffff:1.2.3.4 (found at the merge of round 2): `oddIPConstraints` holds each such entry against every CA
above it, over the chains Go's Verify built and for a server's client certificates too: excluded when either reading of a mapped
address is, permitted by an IPv6 range alone, a malformed entry refused under any address constraint. It refuses one leaf
BoringSSL accepts, a mapped address under a CA that excludes IPv4 ranges alone, on purpose: a socket reads that address as the
IPv4 one the CA may not name. fetch.tls.wildcard.test.ts passes whole (235 rows). Own case bun-tls-names, its control tls-nc-off
among them.

**As built: JS11.4, bun --hot** (queue 663, 2026-12-13, 23539176a). No ruling parks it, and two rows need it. `bun --hot FILE`
(before or after `run`; `--no-clear-screen` taken, no screen cleared; `--watch` and `bun --hot test` refused by name) runs the
program again in its process when a source file it imported changes, node_modules' left out (hot.ae): the ES module registry and
require.cache emptied, the builtins kept, the entry run from its changed text; globalThis, the timers and the connections stay.
A Bun.serve at the id of a server a run before left listening (`options.id`, else its address; `id: null` never) reloads that
one; a node:http or node:https server that listens where one did takes its listener over, the connections it holds too. A change
waits for the entry's top-level await; the files are looked at each 10 ms, and a change is taken once two looks in a row find
the same. The program does not end when its loop empties, nor by an error: an error stops its run's timers, and the next run
starts without them. Bun makes two servers of one run at one id one server; here they are two. Own case bun-hot, its control
hot-keeps-modules.

**As built: JS11.4, Bun's flaky list** (JSS98 (a), 2026-12-13). The judge no longer marks a failure by its file: a row of a file
test/flaky-tests.txt names has its own reason and that reason's class, and `:bun-flaky` takes rows by name alone, each with a
passing and a failing run measured, held to their presence.

**As built: JS11.4 STR** (queue 663, 2026-12-14, on js5-1211). Bun's web streams, from the rows of its streams.test.js, whose
behaviour was read from Bun's sources and written anew. A *direct* stream (`type: "direct"`) has one controller for three kinds of
reader. A plain reader calls pull() for each read, unless a promise it returned is still pending: the read then waits, and pull()
runs again once that promise resolves if a read still waits. One of Bun's own consumers (`Bun.readableStreamTo*`, a body's
methods, `Bun.write`, a child's stdin) calls pull() once and the stream ends with its promise; it is closed and unlocked at
end(), though pull() goes on. close() and end() called in pull()'s synchronous part take effect when it returns: what is called
after them finds the controller closed, and a throw wins. The source's close(reason) hook runs once, with the error after the
stream has failed, or with nothing before it closes. A child's stdin read a direct stream through a plain reader before, so that
an async pull() that never closed was called for ever, all in microtasks, and no timer fired again: the file's hang. It now waits
for the pipe, and cancels the stream when the child is gone; the stream stays locked, and a TransformStream's controller behind it
has a null desiredSize. Bun's consumers take a queue at once (`$streamTo`), so a body at hand is settled, or its fault thrown, at
the call; `readMany()` gives the queue synchronously. An unusable stream is refused in Bun's words ("Invalid state: ..."). Under
the allocation limit that Bun's tests set, the queues, the waiting reads and a text's pieces refuse to grow where Bun's lists do.
A Blob's stream comes in Bun's pieces (16 KiB, then a buffer from 256 KiB to 2 MiB). `getReader()` on a `Bun.file`'s stream throws
the open's error. An error that a native callback made has no frame of its own and takes those of the async functions that await
the iterator or the pipe. A constructor called with a `new.target` whose prototype is no object falls back to its class's. node:stream
has `Writable.fromWeb`, `Writable.toWeb`, `Duplex.fromWeb` and `Duplex.toWeb`. `fetch` refuses a response whose Transfer-Encoding
names a coding Bun does not know, or any after `chunked` (`UnsupportedTransferEncoding`). streams.test.js, which had hung, runs its
730 tests in half a minute: 708 pass; of the 22 others ten chains of 50,000 streams are correct in 6 to 10 s each (`:speed`),
and the rest need bun:ffi, node:vm's timeout, JavaScriptCore's heap counts or /proc/self/mem. Own case bun-streams-str, with a
fault for each rule. Found beside it, by fetch.stream.test.ts and serve-pending-promise-abort-leak.test.ts under load: a request's
idle time is read on a clock of its server's that counts one stall of the program's loop for 4 s at most (`loopClock`, http/idle.ae:
a turn asked each 100 ms, and at once after a late one), since a stream behind a held loop was cut at 10 s; a compressed response
is whole only at its framing's end, not at its decoder's; node:net calls back every write that a destroyed connection had not
taken, before `close`; a fetched Response of no stated length is printed with the bytes that came so far; the development error
page's renderer is a module of its own between the page's first two lines and the call (serve.test.ts). Own cases
bun-serve-busy-loop and bun-net-write-cb.

**As built: a stall counts as one sweep** (JS11.4, 2026-12-14). Bun looks at its sockets' timeouts once in 4 s of the world's time,
between two turns of its loop (usockets' sweep), so a stall of any length costs a connection one look. Until that day `loopClock` left
out every turn of over 100 ms whole: beside tests that computed more than 2 s in short turns, serve.test.ts's "should allow use of custom
timeout" got the body that its idleTimeout of 8 s has to cut before a sleep of 10 s ends. Now a stall counts for its length, up to
those 4 s. Nothing is closed while JavaScript runs: the server asks the loop for a turn first, and for one more when that came late,
so that a piece whose timer fell due in the stall still goes out. The idle time itself stays exact, where Bun's is a multiple of its
sweep. Own case bun-serve-busy-loop, its controls the faults idle-counts-stalls (a stall counts whole) and idle-leaves-stalls (the rule
before).

**As built: a connection that waits for a request** (queue 677, 2026-12-17). The same rule holds before a request: a connection that
waits for its first request, or its next, is not closed while JavaScript runs. At its idle time the server asks the loop for its turns
(one, and one more when that came late), then a byte that comes within 100 ms (`turnBytes`) begins the request and the head has the
idle time again; a TLS connection's first wait is for its ClientHello in the socket, not taken, as a deadline that falls in Go's
handshake ends it for good (http/idle.ae's `waitRequest`, `wait`, `socketByte`). Until then the wait closed at the world's idle time:
serve.test.ts's two TLS rows of `idleTimeout: 1`, their clients in the program and the loop held by the tests beside them (their
secureConnect heard after 1.1 to 1.6 s under load), were closed before their requests came, so no handler ran, no abort came and each
timed out at 15 s (7 of 32 whole-file runs at a load of 14 to 17); a client whose handshake the stall held back failed instead
(ECONNRESET, 1 of 32). The http package's tests TestIdleWaitStall and TestIdleWaitHandshakeStall, each with its fault leg
(`IdleWaitAtOnce`, the wait as before). Own case bun-serve-idle-wait (677-D3 (a)): requests written after a timer's and a handler's
stalls of 2 s, twice the idle time, are served; its control the driver's fault idle-wait-at-once (the wait as before).

**As built, pending the user's ruling: a due timer is not held by the sockets** (queue 677, 2026-12-17). The loop took a posted
completion first whenever one was queued, and looked at its timers only when none was: completions that come as fast as the loop takes
them held every timer and immediate for as long as they came (64 node:net connections echoing a byte: a timeout of 200 ms fired after
13.8 s, the loop taking 8,000 completions a second meanwhile). Node's and Bun's loops run their due timers once a turn. Now a timer due
for 100 ms (`timerLate`, net.ae) runs before the next completion; of a timer just due and a completion, the completion still goes first.
It was serve.test.ts's "should allow use of custom timeout": its stream's "Hello," is flushed by an immediate (the writes of one tick go
out together), which the uploads of the tests beside it held for 2 to 3 s, so its idle time of 8 s, counted from that late write,
outlasted the stream's own sleep of 10 s, counted from the enqueue. Own case bun-loop-late-timer (677-D3 (a)), judged by order: 16
reads queued in a stall of 400 ms run after a timer of 1 ms; its control the driver's fault timers-behind-io (every queued completion
first, as before).

**As built: the errors of a file that does not load** (JS11.4, 2026-12-14; build-error.test.ts). A file that imports by a statement,
exports nothing, awaits nothing at its top level and uses the free name `module` or `exports` is CommonJS to Bun's parser whatever its
extension, and an import statement cannot stand there. It ran as a module until then ("module is not defined"); now import() and
require() of it fail with the BuildMessage "Cannot use import statement with CommonJS-only features" at the import's specifier, its notes
`Try require("./dep.js") instead` and which name was used. The names are asked of the lowered unit, so a name the file declares, a
property or a string does not count, and TypeScript's imports of types alone are gone before. (Bun's two other reasons, a top-level
`return` and `with`, are syntax errors of the module here.) An identifier whose escape gives a character that cannot stand there is named
whole: `Invalid identifier: "0foo"`. Names declared twice are all reported, as Bun's parser goes on after one: an AggregateError
"N errors building "PATH"" of their BuildMessages, 256 at most; one alone is thrown as itself, and so is the first when the text has
another error too. The parser's own parse is unchanged: the loader asks for the list by a second one (`Options.Redeclared`), only after
such a failure. An AggregateError's messages are printed with a blank line between. Own case bun-build-errors, its controls the faults
mixed-module-runs and redeclared-first-only.

**As built: require.main === module in an ES module** (JS11.4, 2026-12-14). Bun's parser makes the comparison (`==`, `===`, `!=`, `!==`,
either side first) import.meta.main or its negation, and the call `module.require(x)` `require(x)`; `module` is then not used there, and a
file that imports beside it stays a module (it failed with "module is not defined" until then). `mainIdioms` (load.go) does both on the
tree before it is lowered, for import.meta.main and import.meta.require, where both names are the module's own: the program lowered as it
is written says which uses no scope declares. The host's load and the AOT level's `AOTLower` both call it, so a unit has one key and one
shape at both levels. A CommonJS file keeps the comparison: it has both values. Own cases bun-require-main (its control the fault
require-main-kept) and bun-require-main-cjs: the two programs of Bun's run-importmetamain.ts first.

**As built: nested children** (JS11.4, 2026-12-14). Each child of Bun.spawn is the driver again, with CPU and wall caps of its own;
the tree had none. test/js/bun-spawn/refusals, which tried `bun --hot main.ts` on itself as a refused command, started itself
without end once `--hot` was provided: over 600 processes and 59 GiB in two minutes. A driver now knows its depth
(`JSI_BUN_DEPTH`, the driver's own environment, never the guest's), and past eight a spawn fails with EAGAIN, as where no process
can be made. Bun's tests go three deep. Breadth is not bounded. Own case bun-spawn-depth, its fault `spawn-depth-unbounded`.

**As built: a database's descriptors** (JS11.4, 2026-12-14; its own commit, kept by JSS101 (a)). JSS99 (a) gives the guest's
`/proc/self/fd` as node_fs's descriptor table. SQLite opens its files itself, so the table does not hold them, and sqlite.test.js's
"db.prepare() whose binding throws leaves no statement that keeps the file open after close()" read 0 where it must read 1. The view
now lists too the databases the program opened through bun:sqlite, and their `-wal`, `-shm` and `-journal`, while the process holds
them: each a link to the guest's path, numbered in order from 65,536. No other file of the process is listed, and neither its
path nor its number on the host. Own case bun-sqlite-fds, its fault `own-fds-hidden`.

**As built: SQLite's files** (JS11.4, 2026-12-14). The glue gave SQLite the host's path of the file a Database opens; the files SQL
names went to the host as they were written. `ATTACH 'x.db'` and `VACUUM INTO 'x.db'` opened and made files in the driver's own
working directory, an absolute path any file of the host, and `PRAGMA database_list` told the host's paths: a way out of the
sandbox, found by the `attached.db` that sqlite.test.js left in the checkout. SQLite now sees the guest's paths alone.
go/arbace/js/bun/sqlite/vfs.ae replaces the calls of its unix VFS that take a path (open, access, stat, lstat, readlink, unlink,
mkdir, rmdir, getcwd) through `sqlite3_vfs.xSetSystemCall`, SQLite's own seam: each path goes through the mounts (HostFile, the
owner's bits), outside them ENOENT, in a read-only one EROFS, journals, WAL and shared memory included. The C program and its
runtime (arbace/clib, crt) are as they were. A thousand commits take as long as before. Own case bun-sqlite-paths.

**As built: a FileHandle nobody closed** (JS11.4, 2026-12-14). A FileHandle of node:fs/promises collected without close() has its
descriptor closed, and the program is told by an uncaught `ERR_INVALID_STATE` naming the descriptor and the path, as Node's (its
DEP0137) and Bun's: a FinalizationRegistry in js/bun/node/fs.ts, close() taking the handle out of it. A handle the program dropped
but that a stream, a writer, pull's iterable or a writeFile under way still uses stays open. The row of fs.test.ts that checks it
stood in the class `:sandbox` for its use of /proc/self/fd; since JSS99 (a) gave that view, the class hid a gap of the layer. The
class's other rows that only listed /proc/self/fd pass and are out of it. Own case bun-filehandle-dropped.

**As built: a timer's this** (JS11.4, 2026-12-14). setTimeout's, setInterval's and setImmediate's callback is called on its handle,
the Timeout or Immediate, as Node's and Bun's are; it was called with this undefined. setInterval-leak-fixture.js sets a member of
this in its callback: it threw on every tick, the loop went on as Bun's does, and its parent, setInterval.test.js, gathered the
errors until it ran out of memory (status 2, its last four rows never run). The host picks the next timer by one pass over the live
ones, where it sorted them at every step. The file ends in 26 s, its leak row passing. Own case bun-timer-this.

**As built: a refused request's answer** (JS11.4, 2026-12-14). The server that refuses a request while its client still sends it (413
past maxRequestBodySize, 400 for a malformed head or chunk) ends its own side of the connection first, reads and drops what still
comes until the client closes, at most 2 s, then closes (RFC 9112 §9.6; go/arbace/js/bun/http's linger). It closed at once, so the
connection was reset and the client could lose the answer: serve-pending-promise-abort-leak.test.ts's 413 was lost in one run of
five. The server lets go of the connection first, so stop() does not wait for it. Own case bun-serve-refused-linger, where every
answer was lost before; its control, the fault serve-refused-at-once.

**As built: the environment's proxy** (JS11.4, 2026-12-14). proxy.test.ts imports npm's axios, so it does not load (`:npm`), and its one
row hid what fetch read otherwise than Bun in http_proxy, https_proxy, all_proxy and NO_PROXY. A copy without its npm and internal
imports passes 85 of its tests before and 93 after; the 10 left need axios, https-proxy-agent, S3, a Worker or
bun:internal-for-testing, whose tables of NO_PROXY's grammar and of the variable chosen the glue's functions pass too. A variable is
read as it is written, not as the URL standard reads a URL: the login ends at the last @, a `\` in it is its own (CORP\ann), one
with no user is sent. A scheme's own variable that names a proxy of another kind fails the fetch (UnsupportedProxyProtocol);
all_proxy's is left alone. NO_PROXY matches addresses as addresses (IPv6 and mapped ones, blocks of both families), never by a
name's end. An https proxy whose host is an address written otherwise (0x7f.1) is a name to TLS. A certificate, key or CA of fetch's
tls that does not parse gives Bun's FailedToOpenSocket, the parser's error its cause, and nothing over http:. Own case
bun-fetch-proxy-rules. Bun.serve refuses `http1: false` with neither http2 nor http3 in its place (own/bun-http2-parked).

**As built: the loop's clock, a test's clock, a run's end** (JS11.4, 2026-12-14). The loop read the real clock only when it waited, so a
program that loops on setImmediate until a timer fires never ended, and a test file with such a loop ran to its cap, its later tests
unseen: each round of immediates reads it now (own case bun-loop-clock, its fault immediates-still-clock). bun:test's fake timers
are a clock in the host (go/arbace/js/bun/fake.go) that only the test moves: setTimeout and setInterval under any name a program kept
them by, Bun.sleep, AbortSignal.timeout, Date, performance.now and process.hrtime are on it, immediates and what the runtime times for
itself are not (bun-fake-clock). An error nothing handles ends the run with status 1 once the immediates are over, without its other
timers and its server, as Bun's loop does; a server's handler's error is not one (bun-error-ends, run-after-error). The mocks and
matchers of bun:test are written anew after Bun's and Jest's documentation and what Bun's tests state (bun-jest-mock, bun-jest-expect):
expect.test.js, expect-label.test.ts and fake-timers' sinonjs.test.ts pass whole. process.emitWarning gives its listeners an Error, on a
later tick, and the print on standard error is a listener of "warning" itself, as Node documents it. Bun.cron parses the five fields
and runs a job in the process, in UTC alone: another zone is refused by name (the zones are ECMA-402's, parked), as are the jobs of the
system's scheduler, which the sandbox has not (bun-cron, with Bun.randomUUIDv5). rt holds a host's weak reference (WeakRefTo) for
AbortSignal.timeout, whose signal nobody keeps is not kept by its timer. `--layer DIR` takes bun:test's module from DIR too, so a
control can change a matcher.

**As built: one clock** (JS11.4, 2026-12-14). While a server or another resource held the loop, the loop added to the program's clock
the time it waited and dropped what the program had computed since the clock was last read, so Date.now() and performance.now() fell
behind the real time, by 0.6 s in a second of work; Bun.nanoseconds and process.hrtime counted each wait twice. The loop reads the clock
before and after it waits now, as does a child run to its end (spawnSync), and the clock starts with the process. With nothing held the
clock still moves to the next timer at once (§17.4). bun-serve-date.test.ts's row, whose Date header came out later than Date.now(),
failed 7 runs of 32 before and none of 48 after. The Date of a response is made at most once a second, as Bun's servers have it, so the
answers of one burst share it over a second's turn. Own case bun-clocks; its controls, the faults clock-waits-only and date-each-answer.

**As built: the tests a run does not show** (JS11.4, 2026-12-14). A file that does not load is one failing row however many tests it
holds. `bin/jsi bun check` counts now the files that do not load, were stopped before their end or had an error outside a test, and the
test and it calls they write that no row tells of (a least number: an each or a loop makes more), in its last line, in WORK/hidden.tsv
and in the record's header.

**As built: a refusal is no pass** (JS11.4, 2026-12-14). The layer refuses an API it does not provide by name, with an Error of the code
ERR_BUILTIN_NOT_PROVIDED. A bare `toThrow()`, a `toThrow(Error)` and a `test.failing` took that refusal for the error they wait for, so
six rows of password.test.ts passed without Bun.password being there. They fail with the refusal now, and are judged by its class; a test
that asks for the refusal by its text or code passes as before. What a program catches itself, or reads as a child's status, is not
covered. Own case bun-refusal-no-pass, its control _control/refusal-passes. Such a row's reason begins "a refusal, not the error waited
for: ", and both judges print how many there are and how many of them passed in the record before (the eval record's header too).

**As built: an expect() and its file** (JS11.4, 2026-12-14). An `expect()` kept from a test file that has ended refuses the snapshot
matchers ("Snapshot matchers cannot be used outside of a test", bun_test.test.ts's "cross-file safety"), its other matchers work, and
another test of the same file may take its snapshot. Own case bun-kept-expect, its control _control/kept-expect-any-file.

**As built: a test's limit among others** (JS11.4, 2026-12-14; the form agreed with main). Since the loop reads the real clock ("the
loop's clock" above), what a program computes counts toward a test's time limit; until then only waits did, also in the eval record
of 2026-12-13. Of tests that run at once (test.concurrent, 20 at a time) Bun charges each the whole of what they all compute, and so
does `bun test` here (own case bun-limit-group). Bun's compiled code makes little of it; under the interpreter at one processor most
tests of fetch.stream.test.ts and bun-write.test.js, trivial ones too, pass their 5 s so, and which ones is the machine's load's.
The corpus check therefore runs the driver with `--limits shared`: the tests that run at once share what they compute, each is charged the
time the loop waited and an equal part, so that every test shows its own verdict. A test that passes only thanks to that is not
counted as a pass: it is reported failing, "past Bun's limit: this test passed in X ms of its L ms, Y ms its own share of what the
tests beside it computed too" (X what Bun's accounting gives it), and is in the budget class `:speed-group` (JSS88 (a)) in the
files it lists alone (those two, and later that day fetch-backpressure.test.ts, zstd.test.ts and serve-protocols.test.ts); in any other
file it is an unfinished row. The comparison with the record takes a pass and this verdict of such a row as the same; the record's header
lists the rows with both times. Its suite case is bun-apps/tests/limitshare.test.ts (a test that waits too long stays a timeout), its
control the same group under a limit nobody passes. A test that runs alone and takes about as long as its limit ends on either side of it
from run to run: the six such rows are in the budget class `:speed-edge`, where the comparison takes a pass and the end by the limit
as the same, at both levels (`either?`, arbace/js/buncheck.ae), and nothing else, so that a leak such a test finds is still a failure.
Two classes do the same for a time the test itself measures, each for its own words alone: `:speed-start` (setImmediate.test.js's child,
500 ms to start and exit) and `:speed-handshakes` (fetch-tls-abortsignal-timeout.test.ts's timeout(0) and timeout(1), 50 ms beside six
TLS handshakes). A real defect would fail there with the same words, so own cases hold what these tests are about: bun-immediates-net ends
on an immediate, and bun-tls-timeout hears both aborts under a wide limit.

**As built: a timer starts when it is set** (JS11.4, 2026-12-14). A timer's due time was counted from the loop's last look at the clock,
so what the program had computed since was taken from its delay: a fetch's limit of 150 ms set after 600 ms of loading was over at
once (fetch.test.ts's "should allow to follow redirect if connection is closed…"). Setting a timer reads the clock now. Own case
bun-loop-clock, its control the fault timer-stale-start.

**As built: an assertion another test awaits** (JS11.4, 2026-12-14). An assertion on a promise that its test does not await is judged
before the test ends; of tests that run at once it was laid to the one started last, which then waited for an assertion of another test's
(serve.test.ts's "#20283": done after 30 ms, held 8 s by the idle timeout's test beside it). A test among others leaves out an assertion
that someone awaits. Suite case bun-apps/tests/pendingasserts.test.ts, its control test-pending-assert-own-limit.

**As built: a dropped module is collected** (JS11.4, 2026-12-14). A compiled unit holds its module's record (rt's `UnitCode.mod`, which
ModuleOf reads). Until then a table of the agent went from the unit to the record and was never cleared, so every module that a program
dropped with `delete require.cache[...]` stayed for the life of the process with its functions, its import.meta and its URL: 512 KB a
load in a copy of import-meta.test.js's leak fixture that names its long URL by a query instead of Bun.plugin (parked). 200 loads grew the
resident set by 103 MiB where the test allows 40; now by 3. Own case bun-module-dropped, its control the fault dropped-module-kept.

**As built: a static route's ETag** (JS11.4, 2026-12-14) is computed in Go: in JavaScript the hash of an 8 MiB body took longer than its
test's limit (serve.test.ts's "static route (tryEnd tail)").

**As built: a fetched body's pause and what holds it** (JS11.4 CHUNKS, 2026-12-14). The stream of a fetched body counts what it holds in
bytes: with 256 KiB waiting the connection is read no further (N.fetchPause) until a read finds the stream empty, so a body nobody
reads stops at that mark and at what the sockets between hold, and one under it is taken whole, its connection used again. A socket's
reader is one read of at most 64 KiB ahead of the loop (readAhead), so that a pause comes in time when the program is busy. A Response
collected with part of its body undelivered closes its connection, never pooled, also when every byte has come. The fetch's signal is held by the
body's stream (bodySignals), and only weakly by the transfer: a listener of the signal does not keep the Response alive, an abort
still errors a body not yet read, and at the transfer's end the stream lets the signal go. What a live zstd body has flushed comes
whole, without waiting for a further packet. Own case bun-fetch-backpressure, its controls the faults fetch-unpaused,
fetch-abandoned-kept and fetch-signal-held and the statement chunks-zstd-held.

**As built: lengths and chunks read strictly** (JS11.4 CHUNKS, 2026-12-14). A Content-Length is 1 to 18 ASCII digits and nothing else: no
sign, hex, blank inside, separator or list; several fields must be the same bytes. Any other value is refused and never read as some
number: Bun.serve and node:http's server answer 400 and close, so that the bytes after the request are nobody's (no smuggled
request), and fetch and node:http's client fail. The greatest length is 2^59-1 in http/reqframe.ae (servers and fetch), in node:http
the greatest integer a number holds exactly; one past maxRequestBodySize is answered 413. A chunk's size has at most 14 hex digits after
its leading zeros in Bun.serve, with no blank after it. A chunk's extensions are dropped and held to 16 KiB a chunk, else 413 and the
connection closed, whatever the body's own limit; node:http also holds the trailer section to maxHeaderSize (431). Own cases
bun-serve-lengths and bun-serve-chunk-ext, their controls `_control/chunks-length-*` and `_control/chunks-ext-*`.

**As built: partial writes, and fs promises' turn** (JS11.4 CHUNKS, 2026-12-14). A plain socket of Bun.listen or Bun.connect buffers
nothing, as Bun's: write() takes what the connection takes now and returns that count, and the drain handler is called when there is room again;
end(data) sends the last bytes whole, and a TLS socket's write is whole. bun:internal-for-testing's setSocketOptions sets the kernel's
send or receive buffer of the guest's own connections alone. A function of node:fs/promises (readFile and writeFile among them) settles
at a later turn of the loop, its failures too, as Bun settles it from its thread pool: settled at once, a loop awaiting one after another
starved the timers and the sockets. A due timer may so run between two of them. Own cases bun-socket-drain and
bun-fetch-backpressure, their controls chunks-drain-blocks and chunks-fs-same-turn.

**As built: integer keys and remainders** (JS11.4, 2026-12-14). A property key from an integer Number within the array indices is made
without a string (ToPropertyKey), and `%` of two exact integers, the first above zero, is an integer's remainder: a loop that fills 64 Mi
elements went from 50 s to 26 s at one processor (bun-write.test.js's file alone, measured on this host). Both give what the general path
gives.

**As built: a collection shared** (JS11.4, 2026-12-14). `Bun.gc()` asks for a collection that is done once for all who ask in the same
turn of the loop, and before the program can see whether it was done: at a WeakRef's deref, at a figure of the memory (process.memoryUsage,
bun:jsc's heapStats), before the loop runs a timer set after the first call, waits or ends, and after 100 ms of other events. So
`Bun.gc(true); await Bun.sleep(0)` sees its collection, and twenty tests that force one each in a turn pay for one
(fetch.stream.test.ts: 57 collections for 719 calls). A call of bun:sqlite is such a look when a collected object
could show in it: a statement in the middle of its rows, an open transaction, or deserialized images of more than 4 MiB together.
bun:jsc's gc and fullGC collect at the call. A full collection gives the freed heap back to the system, a second collection in Go,
only when more than 4 MiB of it waits. Own case bun-gc-shared, its controls the faults gc-each-call and gc-unseen.
