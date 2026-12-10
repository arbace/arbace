# JavaScript forms: the spec of repr/js (JS0)

Status: JS0, 2026-12-10, written ahead of JS1 and kept in step with it as built (JS1, queue 658) (doc/js/JS-SURVEY.md §4, §5; the user's rulings of
2026-12-10: JSS4 (a) the forms take ESTree's names, JSS5 (a) the parser lives in Go forms and serves read and run-time `eval`,
JSS7 (a) ES2026 plus what the 2027 draft has at stage 4 at test262's pin). TypeScript (JS2) is not in this text yet.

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
  takes a file with `import` or `export` as a module) must round trip, and one that reads in neither fails unless known. A file whose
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
