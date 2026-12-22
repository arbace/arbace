# repr/rust's native reader

Rust text read into Rust forms by Arbace code alone: no rustc runs at read time. The native reader
writes, for each Rust file, the dump the helper `tools/rsdump` writes ([SPEC.md](SPEC.md) §10:
the configuration, rustc's parsed tree as its Debug transcodes it, the facts `rsdump/mac-exprs`
and `rsdump/meta`, the lexer's `rsdump/comments` or, with `--full`, `rsdump/tokens`), so the
converter (`arbace.repr.rust.convert`) reads its dumps as it reads the helper's and gives the same
forms. The helper stays the oracle: `bin/repr-rust native-check` compares the two readers' dumps.
Built on 2026-11-04 (branch `rust-native`, from main at `46d04247`), against rustc 1.99.1 (the
pin `tools/rsdump/RUSTC_VERSION`, `58cf8f9c3`) and the sources of Alpine's `rust-src-1.99.1-r0`
(pinned by `tools/rsdump/apks.sha256`), read in place in `.tmp/repr-rust/apks/rust-src/`.

## Use

    bin/repr-rust dump --reader native [--full] [--expr] [-o DIR] [--edition E] FILE...
    bin/repr-rust read --reader native [--full] [--edition E] [-o DIR] ... FILE.rs...
    bin/repr-rust read --reader native [--full] --corpus [CORPUS]
    bin/repr-rust native-check [--full] [--edition E] [FILE...]     (make repr-rust-native-check)
    bin/repr-rust native-errors [--edition E] [--list FILE] [FILE...]   (make repr-rust-native-errors)

Since rust-90 (2026-11-07) the native reader is the default of `dump`, `read` and `roundtrip`
(`--reader helper` or `REPR_RUST_READER=helper`: the helper, the oracle); none of them needs rustc
then (a corpus's files come from `bin/repr-rust corpus fetch`), and the round trip's tree level
compares the native reader's trees: `arbace.repr.rust.native tree --pin PIN [--expr] -o DIR --edition
E FILE...` writes `rsdump tree`'s `.tree` and `.lines` (tools/rsdump's transcoder's `Mode::Tree` and
`Mode::Lines`: spans as `_`, identifiers without their syntax contexts, token spacing as `_`, one
compound a line indented by its depth; each span's start line with its node and field) from the
native tree, its spans marked while it is written (`*mark-spans*`) so that a byte string's vector of
integers is not taken for one. `bin/repr-rust native-check --trees` compares them with the helper's
byte for byte: 68 of 68 files equal (2026-11-07). A native dump's `:helper` is
`native:sha256:H`, H the digest of the reader's sources and the pin. `native-check` without files
runs `test/rust/native-check.txt`: the samples of `test/rust/sample/` at their editions (the
expression file of `include!` with `--expr`) and 60 files of core and std.

## Design

Three namespaces, evaluated from the checkout like the rest of repr/rust (not embedded, out of
`gate_key`):

- `arbace.repr.rust.lex` (`arbace/repr/rust/lex.ae`): `rustc_lexer` (the raw lexer, its character
  classes, shebang and frontmatter), `rustc_parse::lexer` (the cooking of raw tokens into
  `token::Token`s: keywords and raw identifiers by edition, literals and their checks, the
  reserved prefixes, guarded strings, doc comments, gluing) and `lexer/tokentrees.rs` (the token
  trees), ported function by function, with the escape checks of the crate
  `rustc-literal-escaper` 0.0.8 that rustc calls. Positions are code point indices into the text
  as rustc's source map holds it (a byte order mark removed, `\r\n` made `\n`): the dump's columns
  count characters, so code points give rustc's lines and columns, and the span (0, 0) is rustc's
  dummy span, written `nil`. The token trees are one flat array, the delimiters included, each
  token with its spacing, and the index of each delimiter's partner: a `TokenStream` is a range of
  it, so a macro call's or an attribute's tokens are never copied.
- `arbace.repr.rust.parse` (`parse.ae`, and `parse/expr.ae`, `parse/pat.ae`, `parse/item.ae`,
  which it loads): `rustc_parse::parser` ported rule for rule, function by function in rustc's
  order and with its names: `mod.rs` (the cursor, `check`/`eat`/`expect`, `break_and_eat`'s
  ungluing, delimited sequences, visibility, ABI, token trees), `attr.rs`, `path.rs` (turbofish,
  angle and parenthesized arguments, constraints), `generics.rs` (with `where` and contracts),
  `ty.rs`, `expr.rs` (precedence climbing over `AssocOp` with rustc's bounds, the restrictions,
  `can_begin_expr`, the dot and call chains with `break_up_float`, closures, `async`/`gen`/`try`
  blocks, `let` chains by edition, `match`, struct literals and their ambiguity checks, labels),
  `stmt.rs` (`let`-`else`, macro statements, trailing semicolons, `expr_requires_semi_to_be_stmt`),
  `pat.rs`, `item.rs` and `function.rs` (every item kind, `macro_rules!` and `macro` 2.0, the
  front matter of functions, `impl` and `trait` headers, `extern` blocks, delegation), with
  `rustc_ast`'s `token.rs` predicates and `util/{classify,parser}.rs`. The parser's state is two
  arrays (the token and the previous one; the cursor's index, restrictions, angle bracket counts,
  the edition), so rustc's snapshots are two array copies. Nodes are built directly in the dump's
  shapes (`(Expr :kind K :span S :attrs A)`, variants as symbols or lists, `None`/`(Some x)`,
  vectors); spans, identifiers, lifetimes and token streams are small values while parsing.
- `arbace.repr.rust.native` (`native.ae`): the dump. The tree written as the helper writes it
  (`Ident`'s Debug with rustc's raw guess, token streams as `TokenStream`/`Delimited` with their
  spacing, `Pu128` integers), the facts as `tools/rsdump`'s visitor computes them (each macro
  call's tokens parsed by a parser over their range as `expr (, expr)*` or `e; n`, each normal
  attribute's `Attribute::meta`, ported from `rustc_ast`'s `attr/mod.rs` and `util/literal.rs`,
  in `rustc_ast::visit`'s order), the lexer's tokens as the helper's `lex`; and the check, which
  compares two dumps as data (the configuration but the reader's name) and reports the first
  difference with the path of node names to it.

What rustc's parser does that reading does not need is not ported: `collect_tokens` (the
`tokens` fields, which the dump drops), `nonterminal.rs` (macro fragments: expansion's), the
`asm!`, `cfg_select!` and builtin-macro argument parsers (macro arguments stay token trees, as
in rustc's parsed tree).

## What is left out

- Macro expansion. `macro_rules!` definitions and invocations are read as rustc's parser reads
  them, token trees; expanding them is not reading (the helper's tree is before expansion too).
- Recovery past the first error. Where rustc's parser reports an error, even one it recovers
  from, the native reader rejects the file with rustc's first error (see "Errors" below); the
  helper rejects the same files, since it refuses a file on which rustc reported errors. rustc's
  suggestions, labels, notes, recovered trees and further errors are not ported.
- `include!` expression files (`--expr`) are read with nothing stripped, as rustc does; an empty
  span at the file's very start would be written as the dummy span (`nil`) where the helper,
  whose expression file follows an empty crate root in the source map, writes `[1 1 1 1]`.
- Unicode: `XID_Start`/`XID_Continue` come from the host's Unicode identifier tables (the Go
  runtime's: `Character/isUnicodeIdentifierStart`, `Part`, less the ignorables; ZWJ and ZWNJ
  continue), not from the tables rustc_lexer calls, those of the crate `unicode-ident` 1.0.22
  (`compiler/rustc_lexer/Cargo.toml`; rustc_lexer requires `unicode-properties`, its emoji
  tables, to be of the same Unicode version). The two may differ in Unicode version and in the
  derivation (unicode-ident's XID properties, NFKC-closed, against Java's
  identifier-start/part classes): files whose identifiers lie where they differ may disagree.
  Emoji (`is_emoji_char`, from `unicode-properties`) are approximated by the symbol category
  and the block U+1F000-1FAFF. An identifier with an emoji is accepted, as rustc's parser
  accepts it (rustc records it and reports "identifiers cannot contain emoji" after expansion,
  so `-Z parse-crate-root-only` and the helper accept the file).
- Speed: stage 0 evaluates the reader from the checkout: about 3,300 lines a second (core's
  and std's 60 files, 53,158 lines, in 16 s, one process, 0.55 GB at its peak); a corpus is read
  by `REPR_RUST_NATIVE_JOBS` processes (default 4).

## Unicode

The lexer's character classes are rustc 1.99.1's own: `rustc_lexer` calls `unicode_ident::is_xid_start`
and `is_xid_continue` (with `_` added to the start) and, for the recovery of identifiers with emoji,
`unicode_properties::UnicodeEmoji::is_emoji_char`. The crates and versions are those of rustc's
`Cargo.lock` (`unicode-ident` 1.0.24, `unicode-properties` 0.1.4, both Unicode 17.0.0; the manifest says
1.0.22, the lock decides), not the host's Unicode tables. `arbace/repr/rust/unicode.ae` is generated:

    bin/rust-unicode generate     arbace/repr/rust/unicode.ae from the crates' `src/tables.rs`
    bin/rust-unicode check        generated again into .tmp/ and compared
    bin/rust-unicode probe [all]  the probe below

`bin/rust-unicode` takes the two `.crate` files, pinned by SHA-256 in `tools/rsdump/unicode-crates.sha256`
(and compared with rustc's `Cargo.lock` when the rust-src apk is extracted), from `REPR_RUST_CRATES`, the
host's Cargo cache or static.crates.io into `.tmp/repr-rust/unicode/`; `test/rust/unicode_gen.ae` decodes
unicode-ident's trie as its `is_xid_start` reads it, and `EMOJI_STATUS` as `is_emoji_char` tests it, into
maximal ranges of the non-ASCII code points (about 700 for XID_Start, 800 for XID_Continue, 100 for
emoji). The ASCII classes stay in `lex.ae`. U+200C and U+200D are XID_Continue in Unicode 17; U+FEFF and
the other invisible characters are not identifiers.

What the classes change in a token or a tree, found by the probe:

- Identifier boundaries (where an identifier stops and an unknown character starts): the host's tables
  that the lexer used (Java's `isUnicodeIdentifierStart`/`Part` less the ignorables, which are ID_Start and
  ID_Continue, not the XID properties, which drop the characters whose NFKC form is no identifier) differed
  from unicode-ident's in 24 code points of XID_Start and 20 of XID_Continue (U+037A, U+0E33, U+0EB3,
  U+2E2F, U+309B, U+309C, the Arabic presentation forms from U+FC5E, ...).
- Emoji in identifiers. rustc's lexer recovers an identifier with emoji (`InvalidIdent`) as an `Ident`
  token (its symbol NFC-normalized) and reports "identifiers cannot contain emoji" only in
  `rustc_interface`'s passes after parsing, which reading never runs: the helper accepts `fn 😀() {}` and
  gives the identifier. The native lexer used to reject it; it now gives the `Ident`, except for a lone
  character that is a confusable of `rustc_parse/src/lexer/unicode_chars.rs`'s `UNICODE_ARRAY` and an
  emoji (U+2795, U+2796), which is an unknown start of token, an error.
- NFC: `nfc_normalize` (`unicode-normalization` 0.1.25, Unicode 17.0.0) changes only the symbol of an
  identifier or lifetime that is not NFC. The host's `java.text.Normalizer` (jdk26u, Unicode 17.0.0)
  agrees with it on the probe (NFD forms of every identifier character, Hangul jamo sequences, singletons
  such as U+212B, composition exclusions), so it stays. Confusables are lints (`uncommon_codepoints`),
  which reading does not run.

The probe (`bin/rust-unicode probe`, `test/rust/unicode_probe.ae`): for every boundary of the three
tables (the characters either side of each change of class, 3,774 of them) or, with `all`, every
non-ASCII code point of planes 0-3 and 14 and the edges of the others: `start.rs` has a line `c` each and `cont.rs` `ac`; the lines
`rustc -Z parse-crate-root-only` rejects as an unknown start of token (`RUSTC_BOOTSTRAP=1`, the pinned
rustc; its lexer runs before its parser, so every lexer error is listed) against the lines on which the
native lexer throws; and `ident.rs`, each identifier character bound by a `let` (its NFD form too), read by
both readers through `bin/repr-rust native-check` (modes `:lines` and `:full`).
## Errors

Built on 2026-11-04 (branch `rust-errors`, from `rust-native`). A rejected file's dump is
`(rsdump/error "error[CODE]: MESSAGE")` and `(rsdump/diagnostic {:message M :code C :span [l1
c1 l2 c2]})`: rustc 1.99.1's first error of the parse, its message, code and primary span (the
first primary span of `rustc --error-format=json`, lines from 1, columns characters from 1),
as `rustc -Z parse-crate-root-only` reports it. `arbace.repr.rust.native errors` prints a file's
first error as a line (FILE, ok|err, l1:c1-l2:c2, code, message) and compares the lines with
rustc's (`--ref`); `bin/repr-rust native-errors` makes rustc's lines
(`bin/lib/repr-rust/rustc-errors`, the host's rustc at the pin, `RUSTC_BOOTSTRAP=1` for `-Z`)
and compares. What decides the first error, ported from rustc_parse 1.99.1
(`compiler/rustc_parse/src/`: the diagnostics' messages are inline in this version,
`diagnostics.rs`'s `#[diag("...")]` structs, not `errors.rs` and `messages.ftl`):

- The expected token types (`parser/token_type.rs`): `check`, `eat`, `check_keyword`,
  `eat_keyword`, `check_ident`, `check_path`, `check_type`, `check_lifetime`, `check_const_arg`,
  `check_plus`, `break_and_eat` add the TokenType they looked for to a 128-bit set in the
  parser's state (two longs, so a snapshot keeps it), `bump` clears it; `check-ne`, `eat-ne`,
  `eat-kw-ne` and `is?` are rustc's `_noexpect` checks and `self.token == ...` comparisons, which
  add nothing. Each check of the port follows rustc's choice; the explicit inserts rustc makes
  (`TokenType::Operator` before the operators' loop, `Lt` and `OpenParen` in a type path's
  segment, `OpenBrace` after a closure's `async`, `Colon` after a shorthand field) are made too.
- `expected_one_of_not_found` (`parser/diagnostics.rs`): the set's strings sorted and deduplicated,
  "expected X, found Y", "expected one of X, Y, or Z, found W", "unexpected token: W"; the
  missing-`;` cases rustc recovers from (ExpectedSemi at the previous token's end or at a `,` or
  `:`), `==` for `=`, `async move` in 2015, too many `#` after a raw string; `unexpected_err`
  ("expected `X`, found Y" when nothing else was expected); `token_descr` and
  `pprust::token_to_string` (keyword, reserved keyword, reserved identifier, doc comment);
  `expected_ident_found` (with its recovered cases emitted).
- Returned and emitted errors. An error rustc returns (`Err(diag)`) is `fail`: thrown with the
  diagnostic in the parser's state, which a snapshot's restore cancels (`attempt`, rustc's
  `create_snapshot_for_diagnostic` then `cancel` and `restore_snapshot`); one rustc emits
  (`dcx().emit_err`, and an `Err` a caller emits) is `emit`: recorded at once in the parse's
  list, then thrown (this parser stops where rustc recovers). So an error emitted inside a
  speculative parse rustc then abandons still rejects the file, as in rustc (the
  over-acceptance the first version allowed). The first error is the first emitted; the
  top-level returned error comes after those emitted before it. Stashed errors keep rustc's
  order: an expression in a pattern (`StashKey::ExprInPat`, the expression parsed in its place
  as rustc's snapshot does) is emitted at the end of its statement, a missing type of a `const`
  or `static` (`ItemNoType`) and a lifetime starting with a digit (`LifetimeIsChar`) after every
  other error of the parse.
- Recovery before the first error, where it changes that error's message or span: the
  separator recovery of `parse_seq_to_before_tokens` (the element after a missing `,` parsed
  first, its own errors coming first), ternary operators, `:` for `;`, malformed loop labels,
  `match` arms (the missing comma, a body without braces, `=>` typos), struct expression and
  pattern fields, `..` in struct patterns, the generic arguments' unbraced const expressions
  (`recover_const_arg`), `<T>::` without angle brackets (with `to_ty`), path single and triple
  colons, `fn` parameters (the pattern route's expected set, `self` not first, anonymous
  parameters in 2015, patterns in bodiless methods), `fn`'s front matter, missing keywords before
  an item, trait bounds' modifiers, types (`+`, `?`, `typeof`, C-style pointers, `dyn mut`),
  `impl` headers, struct fields, item lists, `use` trees, `let` chains and forbidden `let`s at
  the `let`'s span.
- The lexer: each error of `lexer/mod.rs` with rustc's span and code (unterminated literals and
  comments, raw strings' starters, terminators and hashes, number literals, unknown prefixes,
  guarded strings in 2024, raw identifiers and lifetimes, doc comments' bare CR, unknown tokens
  with their repeats and the confusables of `unicode_chars.rs`), the escape errors of
  `rustc-literal-escaper` with `unescape_error_reporting.rs`'s messages and spans (the escaper's
  scan order: a `\u{...}`'s characters, digits and braces checked as it reads them); and the
  token trees' errors (`lexer/tokentrees.rs`, `lexer/diagnostics.rs`): on the first unmatched
  delimiter the file is lexed again with rustc's recovery (a mismatched closer closes the
  innermost open delimiter and is kept for an outer one it matches; `report_missing_open_delim`
  drops the mismatches at `)` and `]` an unexpected closer reports), a lexer error on the way
  first (rustc emits those as it lexes), then the mismatched closing delimiters, then the
  stream's error (an unexpected closer at the top, the file's end in an open delimiter).

- The second round (branch `rust-errors2`, 2026-11-04), the recoveries the first left out, each
  ported from `rustc_parse` 1.99.1 rule for rule:
  `parse_assoc_op_cast`'s snapshot (`x as usize < y`: "`<` is interpreted as a start of generic
  arguments for `usize`, not a comparison", `<<` likewise, the `'a: loop` typo, the postfix operators
  after a cast); `parse_generic_arg`'s `recover_unbraced_const_arg_that_can_begin_ty` and
  `recover_const_arg` (a type that fails to parse is tried as a const expression, whose own emitted
  errors, a label's for `S<'a, ...>`, come first); `parse_angle_args_with_leading_angle_bracket_recovery`
  ("unmatched angle bracket(s)", the state before the `<`s restored) and `check_trailing_angle_brackets`
  (its count and the struct fields' call); `parse_if_after_cond` and `parse_expr_else`
  (`recover_block_from_condition`, `error_on_extra_if`, `ExpectedElseBlock`), `error_block_no_opening_brace_msg`
  (rustc parses a statement from the token before it reports "expected `{`", and what that emits
  comes first), `maybe_recover_unexpected_block_label` (emitted), `recover_loop_else`, `parse_for_head`
  (`error_missing_in_for_loop`'s spans, `in in`, the parentheses of a head) and
  `LoopElseNotSupported`'s text; `parse_expr_labeled` whole (`recover_unclosed_char` with the lexer's
  stashed `LifetimeIsChar` error stolen, `UnexpectedTokenAfterLabel`, `RequireColonAfterLabeledExpression`
  at the expression's span) and the same for patterns and literals; the attribute policies of
  `parse_outer_attributes`/`error_on_forbidden_inner_attr` (after a doc comment, after an outer
  attribute, in a code block; the last attribute's span) and `E0753`; `parse_param_general` with
  `parameter_without_type` (a C-style `Type name`, a name or a type alone) and `parse_fn_params`
  emitting the parameter's error as rustc does; `parse_self_param`'s noexpect colon and
  `IncorrectTypeOnSelf`; `maybe_recover_bad_struct_literal_path` (a `{ a, b }` or `_ { a }` body parsed
  as the struct it is, the error at its span), `maybe_suggest_struct_literal` (a block of `field: value`,
  both parses run, rustc's four outcomes), `maybe_parse_struct_expr`'s span, `parse_expr_fn_call`
  with `maybe_recover_struct_lit_bad_delims` ("invalid `struct` delimiters or `fn` call arguments") and
  `recover_seq_parse_error` for the arguments and for tuples; `try_recover_let_missing_semi` and the
  `const` item's (`missing_semi_from_binop`), `attr_on_non_tail_expr` (an `ExpectedSemi`, not the feature
  gate's text), `check_mistyped_turbofish_with_multiple_type_params`, the `:` of a typed declaration
  followed by `.`, `recover_stmt_local_after_let` (the declaration parsed before the error) and
  `mut let`'s span; the ternary operator inside `expected_one_of_not_found` (a `?` before the missing
  `;`: rustc parses the two branches first and the first error may be theirs); the await recovery
  (`await?`, `await!(..)`, `await::x`), the closure-body recoveries (`recover_closure_body`'s two
  emitted cases and `recover_missing_braces_around_closure_body` through `current_closure`, a slot of the
  parser's state, cleared where rustc takes it), the fn-path bound (`F: fn() -> A`, `ExpectedFnPathFoundFnKeyword`),
  an `impl Trait` where a bound is (a wrong index let `B<e: impl I>` through unrejected), the
  visibility, `impl` and `mut` restrictions' `E0704` family, `expected_ident_found` for fields and
  variants, noexpect comparisons (`token == Bang`, `Eq`, `Colon` of fields and variants, a tuple field's
  default), `expect_lifetime` and `eat_label` emitting their keyword errors, and the front matter's
  errors of `validate_frontmatter` (opening whitespace, infostring, bare CR, unclosed, closing
  whitespace, length mismatch, characters after the close; `FrontmatterTooManyDashes` has no span and is
  not compared). `bin/repr-rust native-errors` and `arbace.repr.rust.native errors` now report a crash of
  the reader ("native reader failed") as an error line of its own: before, it printed as an acceptance and
  agreed with rustc on a file rustc accepts.

Not ported: suggestions, labels and notes (only the message, code and primary span are compared);
the recoveries after the first error; `recover_fn_ptr_with_generics`'s finer cases;
`check_no_chained_comparison`'s token-consuming branches and `attempt_chained_comparison_suggestion`'s probes
(the message is the same in every branch, they decide only whether the error is returned or emitted, which
matters inside a speculative parse); `recover_raw_ref_call_args`; the text-direction lints (warnings).

## What the dump costs (queue 861, after-tag 185, 2026-12-20)

Until 861 the dump verb needed about 10 KB of memory a token: stdarch's arm_shared/neon/generated.rs (557,487 tokens)
took 6.58 GB, and 36,000 small functions (648,001 tokens, 1.67 MB) ran out of memory under `ulimit -v` 8 GiB.

**Where it went.** The base's dump by stage, evaluated on stage 0 (arm64): the live heap each stage adds (after a
collection, everything before it still held) and the process's peak RSS in the stage. The namespaces themselves hold
about 455 MB. The files are the first items of neon/generated.rs, and the first of the small functions.

| file | tokens | tokens, live | tree, live | facts, live | `out`'s forms, live | text, live | peak in `out` | peak in the text |
|---|---|---|---|---|---|---|---|---|
| neon | 24,963 | 18 MB | 11 MB | 0 | 61 MB | 6 MB | 740 MB | 917 MB |
| neon | 49,923 | 43 MB | 49 MB | 0 | 141 MB | 11 MB | 929 MB | 1,347 MB |
| neon | 99,868 | 142 MB | 67 MB | 36 MB | 348 MB | 23 MB | 1,373 MB | 2,142 MB |
| neon | 199,888 | 184 MB | 221 MB | 53 MB | 720 MB | 46 MB | 2,155 MB | 3,233 MB |
| functions | 24,985 | 21 MB | 53 MB | 0 | 37 MB | 5 MB | 821 MB | 898 MB |
| functions | 49,987 | 49 MB | 147 MB | 0 | 133 MB | 9 MB | 1,142 MB | 1,344 MB |
| functions | 99,991 | 147 MB | 223 MB | 0 | 266 MB | 19 MB | 1,517 MB | 2,092 MB |
| functions | 199,999 | 179 MB | 491 MB | 0 | 650 MB | 38 MB | 2,470 MB | 3,327 MB |

At 200,000 tokens that is about 1 KB a token for the tokens, 1.2 to 2.6 KB for the parsed tree, and 3.4 to 3.8 KB for the
same tree as forms. Printing the forms and joining them allocates about 1.5 GB more at the peak, while all of that is held.

**Now** (`arbace.repr.rust.native/dump-file`) neither the forms nor the text is made, and the tree is never held whole:
- `write-out` writes a value of the parser as `pr-str` of `out`'s form would be, straight to the file.
- `parse-file` takes a sink, which gets the crate's attributes and then each top-level item as it is parsed. The verb
  walks the item for its facts, writes it and drops it. The Crate's `:items` are then `[]`.
- The facts (`rsdump/mac-exprs`, `rsdump/meta`) come after the tree in the dump, so they are written to two files beside
  it and appended at the end.
- The dump has its own name only when it is whole: it is written as `FILE.edn.PID-N.part` (the process, its count of such
  files), the facts as `.PID-N.mac-exprs` and `.PID-N.meta`, and renamed at its end. So jobs dumping one file at once do not
  meet, and a write that fails leaves the earlier dump as it was. A job deletes its own files, also when it fails. What a
  killed job left is deleted by the next one that writes into that directory: every such file whose process is no longer alive
  (`sweep!`). The round trip's own directories are made anew each run.
- The facts parse macro arguments as expressions, and most such errors mean only "not expressions". The walk now runs
  inside the file's parse, so it runs with the file's error lists unbound (`*errs*`, `*stash*`, `*late*`).
- The re-parse budget's sum runs across the items as before. A refusal met at an early item waits for the parse's end,
  since a parse error anywhere in the file comes first.
- `dump-forms` still gives the forms, for `native-check`, `native-errors` and the tests. Those still cost what the
  table says.

| file | before | now |
|---|---|---|
| neon/generated.rs, 557,487 tokens, a dump of 67 MB | 6.58 GB, 39 s | 1.56 GB, 26 s |
| 36,000 functions, 648,001 tokens, 65 MB | out of memory | 1.56 GB, 43 s |
| its first 11,111 functions, 199,999 tokens | 2.98 GB, 18 s | 1.08 GB, 15 s |

The dumps are the base's byte for byte where the base makes one: these, and by SHA-256 the essential round trip's 8
files and 200 drawn at random from rust-src and rustc's sources, also with `--full`. What is left is the tokens, about 1 KB each, held to
the end because the parser looks ahead in them, and the collector's headroom over what is live (`GOGC` 200). These are peak
RSS: under `ulimit -v`, which counts the address space stage 0 reserves, neon/generated.rs needs 3.5 GiB.

**Not bounded:** one top-level item is still held whole as a tree, so a file that is a single module gains only the
forms and the text: 199,999 tokens of functions inside one `mod a { }` take 2.12 GB.

**The trees verb** without `--depths` (`native-check --trees`) writes an indentation quadratic in the nesting. It made
that text in memory and ran out at 5.5 GB on `m!(` nested 9,990 deep. `write-file-trees` writes it as it is made: 1.35 GB
of text (1,350,334,401 bytes) at a peak of 1.03 GB RSS, in 3 s to a digest. Its hash is that of the `--depths` text (2 MB)
with each number replaced by as many blanks, and the trees of the same 208 files, in both formats, are the base's.

**A verb that dies** (861's review, F1). The trees verb opened `FILE.tree` and `FILE.lines` before it read, so one that ran
out of memory left both empty. The round trip ignores the verb's exit code (xargs gives 123 for a rejected file and for a
death alike), and its judge took two empty trees for equal. Both ends hold now:
- `trees-file` writes the two texts under other names, as the dump's, and renames them when both are whole, the tree last. A
  dead verb leaves no tree, which the judge reports as `:no-original` or `:not-printed`.
- `compare-file` refuses an empty tree, and empty or missing lines, on either side, the other's included, as
  `:original-empty` or `:printed-empty`. `compare-crate` (the interface level) refuses an empty JSON the same way.

**The checks** (test/rust/dump_memory_test.ae, run by bounds-test.bash):
- the verb's file is `dump-forms`' forms printed, on texts of every kind, with the tokens, as an expression file, rejected
  and deep, with macro arguments that are not expressions, and nothing else is left beside it;
- the budget's refusal runs across the items and gives way to a later parse error;
- the sink's items are not kept;
- the trees' texts are the expected ones, in both formats;
- under `ulimit -v` 3 GiB, the dump of 50,000 tokens of functions, the dump of one macro call of 150,000 tokens and the
  indented trees of `m!(` 3,000 deep are written. The controls, the same made whole as before 861, run out of memory;
- four jobs dump one file at once, and a dead process's files are removed where a living one's are kept;
- the judges refuse what a dead verb leaves;
- under a file-size limit the dump's file, one of its side files and the tree's text are each refused: the verb fails, the
  earlier output stays, nothing is left beside it.

## The nesting bound (queue 845, after-tag 72, 2026-12-20)

rustc's parser has no depth bound: it grows its stack (`ensure_sufficient_stack`). Before 845 the native reader had none either.
- `stk/ensure-sufficient-stack` (RUST-NOTES.md, RCD1) moves a deep recursion onto a new thread at each red zone, so nothing
  stopped a deep text.
- 20,000 nested parentheses read in 1.5 s. 1,000,000 ran out of memory: Go's "fatal error: out of memory", rc 2, after 26 s
  under 8 GiB.
- The tree texts were worse. 20,000 parentheses in rsdump's format (indentation quadratic in the depth) ran out of memory
  at a 2.4 GB string; 829's survey measured over 240 s.

**The bound is now explicit** (built as recommended, not ruled):
- **The parser** counts its levels in `P`'s field `lv`. Snapshots never restore it: `restore!` copies `n` and `o` only.
  - `deep` wraps every recursion of the parser. It adds a level (`nest!`), runs the body under
    `stk/ensure-sufficient-stack`, and gives the level back in a `finally`, however the body ends.
  - One past `arbace.repr.rust.stack/*max-nest*`, the parse is refused by name: `the parse nests beyond MAX-NEST (10000)`.
    The refusal is an ex-info with `:rust-nest` and the `:diag` the native reader reports (`rsdump/error`). It is not a
    parse error a snapshot could cancel: `attempt` and `on-err` catch only `perr`.
- **The lexer** refuses one open delimiter more than the bound, in `token-trees` and in `tree-error` (its error path,
  which lexes the file again and recurses on each open delimiter): `the delimiters nest beyond MAX-NEST (10000)`, a
  lexer's error with `:diag`. Because the whole file is lexed before the parse, a text that nests delimiters past the
  bound is refused before the parser runs.
- **`REPR_RUST_MAX_NEST`** names another bound. Its value must be decimal digits naming 1 to 2^63-1; any other value
  (`abc`, empty, `1e3`, `" 1000"`, 20 digits, 0, -5) is refused by name when `arbace.repr.rust.stack` loads:
  `repr/rust: REPR_RUST_MAX_NEST must be a positive integer (decimal digits, 1 to 2^63-1), not "abc"`. This is the form
  of repr/llvm's `REPR_LLVM_MAX_NEST` (queue 842).

**What is counted.** A call graph of the parser's top-level functions (parse.ae, parse/expr.ae, parse/pat.ae and
parse/item.ae as one namespace) was scanned for cycles. Every cycle passes one of these thirteen:
- **The seven rustc wraps** (where RCD1 put the red zone): `parse-expr-assoc-after-attrs`, `parse-expr-prefix`,
  `parse-expr-else`'s `if`, `parse-block-common`, `parse-pat-with-range-pat`, `parse-ty-common` and `parse-item-common`.
- **Six more**, so that no cycle avoids a count:
  - `parse-expr-res`: an attribute's value, `#[a = #[a = ...] 1] 1`, recurses through `parse-outer-attrs`, `parse-attr-args`
    and `parse-expr`;
  - `parse-stmt-without-recovery`: a const generic argument's block, `a::<{ a::<{ ... }> }>`, and `.match` arms;
  - `parse-angle-args`: generic arguments;
  - `parse-use-tree`: `use a::{a::{...}}`;
  - `parse-generic-params`: `for<...>` binders inside generic parameters;
  - `parse-trait-bound` (845's fix round), for uniformity: the call graph's cycle through `parse-remaining-bounds`
    (`dyn (A + dyn (A + ...))`) is reached by no text. From edition 2018 the first nested `dyn` stops the parse
    ("invalid `dyn` keyword"). In edition 2015 `dyn(...)` is a path's parenthesized arguments, counted in
    `parse-ty-common`: 12 deep is refused under a bound of 50 with this count or without it.
- **The self-references left are bounded otherwise:** `diag` (arities), `pat-range-end-start?` (two tokens of lookahead at
  most), `parse-item-kind` (one retry).
- **The walks over a parsed tree** run under `stk/ensure-sufficient-stack` now, their depth that of the tree, so within the
  bound: `could-be-never-pattern?`, `cond-check`, `make-all-value-bindings-mutable` and `maybe-recover-from-bad-qpath`'s
  `to-ty?`. Before 845, 9,990 nested `&` patterns overflowed the evaluator in `could-be-never-pattern?`'s walk, at the base
  too.
- **Two recursions outside the parser** run under it too (845's fix round): the lexer's error path (`tree-error`'s
  `open-delim` and `trees`, one level an open delimiter) and the native reader's meta-item parse (`meta-item-from-tokens`
  with `meta-list`, one level a nested list, `#[a(a(...))]`). Before, 5,000 unclosed `(` and a meta item 5,000 deep gave
  "native reader failed: java.lang.StackOverflowError" instead of rustc's error or a read, at the base too.
- **The levels at nesting n:** parentheses 3n + 6, unary operators n + 6, an else-if chain n + 8, blocks 4n - 2, closures
  3n + 6, an attribute's value n + 6, patterns n + 4, generic types 2n + 2, references, function pointer types and use trees
  n + 2, modules n + 1.

**The value, 10,000.** The deepest real inputs, measured with the parser's own count (`nest!` instrumented) over 5,903 files:
- rust-src's library/ (2,976 files, the round trip's rustc-1.99.1 corpus and the rest of library/), hashbrown 0.17.1 and libc
  0.2.189 of the crate set, test/rust/ (rust-front's programs and samples), and the K2 line's Rust printed by c2r
  (.tmp/r9, .tmp/core-kernel, .tmp/831b; 2,300 files). The deepest are 272 levels (c2r's p749.rs, p750.rs and p907.rs, 68
  delimiters) and 98 in library/ (vendor/wasip2's proxy.rs).
- rustc's UI suite (not on the host): its three deep files, fetched by hand from rust-lang/rust at commit 58cf8f9c3 for the
  count only, not from the pinned UI tarball. expr/if/expr-stack-overflow.rs nests 5,213 levels, associated-consts/issue-93775.rs 2,002, and
  parser/survive-peano-lesson-queue.rs 6,016 levels and 2,005 delimiters. All three round trip today (RCD1, 2026-11-22).
- **These floors are unverified** until they are measured from the pinned UI tarball. Taking them as they stand, the bound
  must be above 6,016. 10,000 (repr/scheme's bound, queue 829) is 1.66 times the peano file and 37 times
  anything outside that suite's three stack tests. The alternative, 100,000 (the Lisp readers'), would admit 20,000
  nested parentheses.

**`ensure-sufficient-stack` stays.** 10,000 levels are more evaluated calls than the evaluator's `MAX_DEPTH` (about
10,000) at any slope, so the red zone is still needed below the bound. Each counted site runs under it, the five new ones
included.

**The read path past the parser (queue 851).** Before 851 the converter (`arbace.repr.rust`'s read-dump) and the walks
after it overflowed the evaluator on trees the parser accepts, each reported as the file's error
(`java.lang.StackOverflowError`), the process alive: 3,330 parentheses (`print-expr` through `implicit-parens`, which prints
the file), 9,990 unary operators, method calls, index or try expressions and casts (`exterior-struct-lit?`,
`leading-labeled-loop?`), 9,990 use trees (`use-tree`), and 9,990 `&`, tuple and slice patterns, generic, reference, array,
tuple and function pointer types, and modules (`write-form`, the forms' text); a binary chain of 9,990 operands read in
205 s (quadratic: the chain's re-splice, the printer's leftmost-operand walks) and 9,990 function pointer types in 146 s
(`src-text` cut each span from the whole file's code points). Each recursion of the converter, the printer, the forms'
writer and reader check (`write-form`, `write-flat`, `form-text-flat`, `data-of`, `first-diff`) and the full layout's
`decorate` and walks now runs under the red zone; the printer's three predicates `shape` asks at every level
(`exterior-struct-lit?`, `trailing-brace?`, `leading-labeled-loop?`) are memoized per printer by identity; and every shape
above reads back equal, tree and text, within 32 s at its deepest under the bound. Attribute values remain: `#[a = #[a = 1]
1] 1` prints as `#[a = 1] 1` at any depth, a converter bug of its own (named, not fixed here; after-tag 184): the forms
already lack the inner attribute, `(let _ (:attr a = 1) 1)`, at the base too.
The mutants (851, its review and fix round; a red zone turned into `do`, the read path's cases run): of 851's 38, 16 are
caught, 13 by the stack (`print-expr`, `exterior-struct-lit?`, `trailing-brace?`, `leading-labeled-loop?`, `print-use-tree`,
`use-tree`, `write-form`, the writer's `first-diff` and the walk in `spanned-forms` by a shape's overflow; `data-of`,
`form-text-flat`, `decorate` and `close-last` by the 20,000-deep walks) and 3 by time (the memo off, the whole-chain splice
back, the old `cut`), and 22 survive: 20 red zones, `fx-n` (a speed change) and a `for-written?` rewrite since removed.
`print-meta`, `print-pat` and `print-path` are among the 20: their 128-180 s were the machine's load (about 19); unloaded,
with each removed, generic types 4,999 read in 4.7 s, patterns 9,990 in 2.8 s and meta lists 9,990 in 4.4 s. The review's
shapes now catch four of the 20 (`print-block`, `rewrite`, `ty-trailing-brace-mac?`, `write-flat`, each an overflow), and
the fix round's walk catches native `first-diff`'s, a new red zone. Of the other 16, `prec-of`, `shape` and
`leading-attrs` (through `:noparen`, once around a form), `print-ty` and `print-pat` (an arity dispatch), `print-path`,
`print-generic-param`, `print-variant` and `print-bounds` are equivalent at the bound; `print-generic-args`, `print-meta`,
`break-line` and the walk in `token-entries` are driven, but no shape tried overflows them; `token-list` (no caller) and
`leading-labeled?` (its own only caller) are dead code, their red zones kept. The last of the 16, the walk in
`full-entries`, and `meta-inner`, a red zone of the fix round's, are needed: the lexer bounds the delimiters apart from the
parser's levels, so the two nestings add up, and a meta list 9,990 deep on an expression under 3,000 unary operators reads
back equal in the full layout and overflows with either removed (the fix round's review; a case since).
A macro call's arguments are parsed again by `mac-args` with a parser of their own; past the
bound they are refused by name.

**Nested macro calls: a re-parse budget, not the bound (queue 850, after-tag 164).** Their total is bounded by the
re-parse budget, not by the bound. The dump's facts (`facts`, the helper's Facts visitor) parse every macro call's
arguments again with a parser of their own (`mac-args`, at level 0), a nested call's inside its caller's.
`rsdump/mac-exprs` then writes each call's arguments whole, nested calls' token streams included, as the helper does. So
the output grows with the square of the macro nesting, while the parse and the bound see one level a call: the re-parse
itself is linear (a call's parser takes each nested call's arguments as one token tree, and parses them again only at
that call), and the square is what `rsdump/mac-exprs` writes. Before 850, at b88f4294c, evaluated, with every form
printed:

| `m!(` nested | Time | Printed | Peak RSS | Result |
|---|---|---|---|---|
| 250 | 1.3 s | 8.4 M characters | 1.3 GB | read |
| 500 | 5.0 s | 34 M characters | 2.8 GB | read |
| 1,000 | 21 s | 137 M characters | 6.3 GB | read |
| 1,500 | | | | Go's fatal out of memory under 8 GiB, rc 2 |
| 2,000 (6 KB) | | | | Go's fatal out of memory under 8 GiB, rc 2 |

A level count carried into the re-parse would not have bounded it: 2,000 calls are a few thousand levels, within the
bound. Instead, the walk sums the tokens of every argument stream it parses again (a nested call's tokens counted at
each call that holds them), which are the tokens the dump writes: the budget bounds the output, not the parse. Past the
budget, before the next re-parse, the file is refused by name: `the macro calls' arguments are parsed again past the
budget (100000 tokens)` (`arbace.repr.rust.native/*mac-budget*`, data `:rust-mac-budget`). The sum is per file read,
across its items and inline modules; an out-of-line `mod x;` is a file of its own, read with a budget of its own. The
converter (`bin/repr-rust read`'s second half) reports it under a label of its own, `the native reader's re-parse
budget refused the file: error: ...`, not as the helper's failure, so the round trip never takes it for rustc's own
rejection (850's fix round).
- **The budget** is 100,000 tokens or four times the file's tokens, the larger.
- **The deepest real inputs** (the 5,172 files of the bound's scan still on disk: rust-src's library/, hashbrown, libc,
  test/rust/, the K2 line's c2r output) re-parse at most 29,437 tokens (stdarch's aarch64 neon/generated.rs) and at most
  1.12 times their own tokens (std/tests/seq-compare.rs). rustc's compiler sources (the corpus rustc-1.99.1-compiler,
  2,184 files under usr/src/rustc, scanned in 850's review and again in its fix round, the same) re-parse at most 3,700
  tokens (rustc_mir_build/src/thir/print.rs) and at most 0.96 times their own (rustc_feature/src/accepted.rs), 0 errors.
- **The 4× term's two edges** (850's review, M2; decision 80, the user, 2026-12-20: the budget stays at 4×, both edges
  documented):
  - a file mostly inside 5 or more nested paren or bracket macros is refused however shallow: a 268 KB data table,
    `vec![` nested 5 deep around 40,000 elements (80,030 tokens), is refused past its budget of 320,120 tokens, which
    the reader read in 15.2 s at 3.73 GB before it had the bound (history: no reader since 850 reads it); 4 levels read in
    9.1 s at 1.10 GB;
  - the budget scales with the file, so a large file admits about its own memory again in nesting: 8,800 small
    functions (about 150,000 tokens) read at 1.06 GB, a 540-deep `m!(` alone is refused under the floor, and the two
    together are admitted under 4× and read at 1.22 GB (peak RSS since 861; 3.03, 2.68 and 5.34 GB before it).
  - The alternatives decision 80 did not take: 8× (up to 8 levels spanning the file, more memory admitted), or an
    absolute cap, `min(max(100000, 4N), 1000000)` tokens (the admitted memory a few GB whatever the file's size; the
    real maximum, 29,437, far inside it).
- **The cost at the edge:** `m!(` nested 220 deep reads in 2.3 s and 0.81 GB peak RSS, everything printed. The 2,000-deep
  and 9,990-deep files are refused in about a second, stage 0's start included (the dump verb's whole process, wall
  time: `m!(` 2,000 deep 1.00 s at 0.78 GB peak RSS, and five functions each of `m!(` 200 deep 0.96 s at 0.80 GB, in
  850's fix-round review; 1.2 to 1.5 s at 0.76 to 0.81 GB for these, `vec![` 2,000 deep and `m!(` 9,990 deep in its
  small round), at about the peak RSS of any small file on stage 0, also under `ulimit -v 3 GiB`; stage 0 does not
  start under 2 GiB.
- The trees verb parses no macro arguments again. At 2,000 deep it reads in 1.5 s and 0.85 GB peak RSS; its text is
  quadratic in the depth, as for any nesting.

**The checks.** test/rust/bounds-test.bash (test/rust/bounds_test.ae) is run by rust-read-essential:
- the edges under a bound of 50: 50 open delimiters read and 51 are refused; an else-if chain 50 levels deep reads and
  51 is refused;
- every kind past the bound refused by name, by the parser or by the lexer;
- the balance: each counted function entered 200 times side by side reads under the bound of 50, and so do 200 `try`
  blocks, whose speculative parse fails three levels down (`deep`'s `finally`);
- at the default bound, 20,000 and 1,000,000 parentheses and 200,000 unary operators refused within 60 s (well under
  2 s here), and the two deepest real shapes read, as do 9,990 nested `&` patterns and `if` and `if let` conditions of
  20,000 `&&` operands (the walks);
- within the default bound, the recursions outside the counted ones (the fix round): `let mut` over 9,990 `&` patterns
  and 9,990 slice patterns before `::` give rustc's parse errors, 9,990 unclosed `(` and 9,990 `(` then `]` the lexer's,
  and a meta item 9,990 deep reads;
- `dyn (A + dyn (...))` in edition 2015, 49 deep under a bound of 50 and 9,900 deep at the default, refused by name
  (through `parse-ty-common`: removing `parse-trait-bound`'s count is an equivalent mutant);
- every parser refusal's level one past the bound (the bound checked before the descent);
- the trees verb names the parser's refusal as the dump verb does: `rsdump/error error: the parse nests beyond MAX-NEST
  (10000)`;
- the macro calls' re-parse budget: the dumps of `m!(` and `vec![` nested 2,000 deep and `m!(` 9,990 deep refused by
  name within 60 s; under a budget of 99, a call of 99 argument tokens reads and of 101 is refused, and under 98, the 99
  are refused; under 300, `m!(` nested 20 deep is refused (each call's arguments under 300, their sum past it), one
  item of `m!(` nested 12 deep (276 tokens) reads and two such items are refused, at the top level or each in a module
  of its own (the sum the file's, not an item's or a module's: 850's fix round and its small round), and the converter
  reports the refusal under its own label; a negative control with the budget lifted (a fourth, beside the bound's
  three named last);
- `REPR_RUST_MAX_NEST`'s values, and in the environment `abc`, `0` and `20`;
- the read path at the default bound (851): 3,330 parentheses, 4,999 generic types and 9,990 of each of sixteen other
  shapes dumped, converted, written, checked, printed and compared as the round trip compares, the trees equal within 120 s
  each; 9,990 unary operators, patterns and modules in the full layout (the text equal), and 9,990 unary operators and
  4,999 generic types in the pretty layout (the trees equal); the shapes that drive the red zones no case above reaches
  (851's review, each an overflow at the base and with that red zone alone removed): a let-else 3,330 deep
  (`print-block`), 9,990 `&` types and 9,990 `!` each beside one parenthesis (`rewrite`, which runs only when the
  parenthesis log is not empty), casts to 9,990 `&` and 9,990 `*const` types (`ty-trailing-brace-mac?`) and 9,990 calls
  of a call (`write-flat`); a meta list 9,990 deep on an item, and one on an expression under 3,000 unary operators in the
  full layout (`meta-inner`, the walk in `full-entries`); the walks over forms (the writer's `data-of` and
  `form-text-flat`, the full layout's `decorate`, the converter's `close-last`) on forms 20,000 deep, and the check verb's
  `first-diff` 5,000 deep; these in a process of their own (`rust.bounds-test read-path`), about 4 minutes. The author's
  run of them after the other cases in one process, at a load of about 19, took 5 to 30 times longer; the review's, at a
  load of 7 to 10, ran at the usual speed (casts 8.5 s, assignments 8.2 s, binary operators 26.1 s after 845's 61 cases),
  so no slowdown reproduces and the separate process is kept only as harmless;
- three negative controls (the bound lifted).

## Checks (2026-11-04)

- Unicode (`bin/rust-unicode probe`, `probe all`): boundaries, 3,774 characters: start 2,312 and continue
  1,589 lines rejected by rustc, the same lines by the native lexer; `all` (planes 0-3 and 14 and the
  edges, 264,073 characters, rustc about 10 minutes): 116,804 and 113,485, the same lines; the 3,351
  identifiers of the boundaries' `ident.rs` equal in both modes, and the 319,230 of `all` (every
  identifier character, its NFD form too) equal in mode `:lines` (17 minutes on a loaded host);
  `bin/rust-unicode check`: the generated file is what the pinned crates give, the pins those of rustc's
  `Cargo.lock`; native-check 68 of 68, and 68 of 68 with `--full`, after the change.

- `bin/repr-rust native-check`: 68 of 68 files equal (the 8 samples and the 60 library files),
  and 68 of 68 with `--full`; 45 s and 53 s.
- By hand, beyond the list (light runs, no corpus): 50 more files of alloc, core and std and 42
  of the compiler (`rustc_parse`, `rustc_ast`, `rustc_lexer`, `rustc_expand`, `rustc_hir_typeck`,
  `rustc_middle`, `rustc_resolve`, `rustc_codegen_ssa`, `rustc_errors`, `rustc_type_ir`): 92 of
  92 equal; 39 files of edge cases (raw strings and identifiers, C strings, frontmatter, let
  chains, guarded strings, edition keywords, attributes everywhere, `use` trees, `impl` and trait
  headers, const generics, closures with binders, never and guard patterns, `builtin #`, field
  defaults) at editions 2015, 2018, 2021 and 2024, and with `--full` at 2015 and 2024: each equal
  or rejected by both; 1,400 mutants of one token edit each (seeds 26-28, of the samples, the edge
  cases and library and compiler files, at 2015, 2021 and 2024): 254 equal, 1,146 rejected by
  both, none differing.
- The forms the converter makes of the native dumps are byte for byte those of the helper's
  (the samples in modes `:lines` and `:full`, the 60 library files).
- The first errors (branch `rust-errors`, light runs, no corpus; scratch in the worktree's
  `.tmp/re/`): the first agent's edge cases and mutants (39 files at 2015, 2018, 2021, 2024;
  1,100 mutants, 1,400 runs at their editions), 400 new mutants of 40 other core and std files at 2021
  (seed 77) and 300 held out of 40 more at 2024 (seed 1234, run once the work was done): of
  2,256 files, 571 accepted by both, none by one reader alone, and of the 1,685 rejected by
  both 1,650 first errors equal (message, code and primary span; 97.9 %), 1,432 of 1,464 on the
  sets worked on and 218 of 221 on the held-out set. The 35 left: rustc's
  `check_mistyped_turbofish_with_multiple_type_params` (6), the recoveries listed above as not
  ported, inner attributes after doc comments, block labels, a few expected sets. The
  accepted files' dumps are still the helper's: the 60 and 50 library files and the 42
  compiler files of the first checks (and the 60 with `--full`), the mutants' and edge cases'
  equal dumps.
- The first errors, second round (branch `rust-errors2`, 2026-11-04; same scratch layout, `.tmp/re/`):
  the same three sets (the edge cases and 1,100 mutants, the 400 new, the 300 held out of the first
  round) all equal now: of 2,256 files, 571 accepted by both and 1,685 rejected by both with 1,685 first
  errors equal (message, code and primary span), where the first round had 1,650 (35 left: 1,432 of 1,464
  on the sets worked on, 218 of 221 held out). Two development sets of 500 mutants each (seeds 4242 at
  2021 and 31337 at 2024, 50 files each of the library and the compiler not used before), used to find
  what the round had still missed (405 of 406 and 360 of 364 at their first runs), end at 406 of 406
  and 364 of 364; two held-out sets of 300 mutants of 40 other files each, generated for the checks and
  not worked on: seed 777001 at 2024 (run once before the last fixes: 223 of 226 rejected by both equal,
  and one file rustc rejects that the reader accepted, `B<e: impl I>`; 227 of 227 and none accepted
  afterwards) and seed 9100913 at 2021 (run once, after every fix: 224 of 224 rejected by both equal, 76 accepted by both, none by one
  reader alone). The accepted files still dump equal: `bin/repr-rust native-check` 68 of 68 (and 68 of
  68 with `--full`), and in every set above the files both readers accept, their dumps equal to the
  helper's (`bin/repr-rust native-check --edition E FILES` from the set's directory: 571 of 571 in the
  first three, 94 + 136 + 73 + 76 in the others, none differing).

