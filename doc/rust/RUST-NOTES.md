# repr/rust: notes as built

The build of repr/rust's milestones ([SPEC.md](SPEC.md) §12.1), what each part does and where it
departs from or adds to the spec, with the reasons. RR1 was built on 2026-10-17 (branch
`repr-rust-rr1`, from main at `80530da7`), on the host's rustc 1.99.1 (Alpine's `rust-1.99.1-r0`,
`rustc 1.99.1 (58cf8f9c3 2026-10-13)`, `librustc_driver-61690d3e4c729118.so`), `rustc-dev-1.99.1-r0`
and `rust-src-1.99.1-r0` fetched as apks, and stage 0 of that commit; RR2 on the same day (branch
`repr-rust-rr2`, from main at `10c7b293`), on the same rustc, its `rustdoc` and the host's
sysroot; RR3 on 2026-10-18 (branch `repr-rust-rr3`, from main at `80294e9a`), on the same rustc
and the stage 0 of that commit; RR4 on 2026-10-18 (branch `repr-rust-rr4`, from main at
`96d7bafe`), on the same rustc, the host's `cargo` and the stage 0 of that commit; RR5 on
2026-10-18 (branch `repr-rust-rr5`, from main at `f6ca94b2`), on the same rustc and `cargo`,
`rustc-1.99.1-src.tar.xz` and the stage 0 of that commit; RR6 on 2026-10-19 (branch
`repr-rust-rr6`, from main at `a1a50c4c`), on the same rustc, `rustc-dev`, `rust-src` and tarball,
the host's `objcopy` (binutils) and the stage 0 of that commit.

## Decided (2026-10-17, the user): RR-P1-RR-P3

RR-P1-RR-P3 as recommended: RR-P1 plain comments in mode `:lines` at RR3, from the helper's lexer;
RR-P2 the `:lines` metadata keys and defaults as built adopted into SPEC §9.1 proper; RR-P3 SPEC
§7.1 amended: named format arguments stay forms when the printed tokens match.

## RR1: the helper, the converter, the lines printer, the tree level

### What was built

| part | file | what |
|---|---|---|
| helper | `tools/rsdump/rsdump.rs`, `tools/rsdump/RUSTC_VERSION`, `tools/rsdump/apks.sha256` | rustc's parsed tree as Clojure-reader forms (`dump`), with §10.3's facts; the tree level's normal form and lines (`tree`, `lines`); SPEC §10 |
| shared rules | `arbace/repr/rust/syntax.ae` | the name rule (§3.2), paths as symbols (§3.3), literals and their canonical spellings (§3.6, S10), rustc's token gluing (`Token::glue`) for the token checks |
| converter | `arbace/repr/rust/convert.ae` | a dump and the Rust file to Rust forms, mode `:lines` |
| writer | `arbace/repr/rust/write.ae` | Rust forms as `.ae` text at the Rust lines, read back and compared |
| printer | `arbace/repr/rust/print.ae` | Rust forms to Rust, mode `:lines`' layout (§9.4, 1); the paren rules (§5.2) the converter applies too |
| command | `arbace/repr/rust.ae`, `bin/repr-rust`, `bin/lib/repr-rust/test` | `helper`, `corpus fetch\|list`, `dump`, `read`, `print`, `roundtrip`, `test` (§11.6) |
| corpus | `test/rust/corpus-rustc-1.99.1.edn` (made by `test/rust/corpus_make.ae`) | std's five crates: their directories, edition, type, roots, `#[path]` and `include!` files, and their 1,074 files (§11.4) |
| known differences | `test/rust/roundtrip-rustc-1.99.1-known.edn` | none (`{}`) |
| cases | `test/rust/sample/constructs.rs` | constructs std uses rarely or not at all, round-tripped by `bin/repr-rust test` |

repr/rust is not one of the tools the executable embeds: `arbace/j2g/embed.ae` excludes
`arbace/repr/rust.ae` and `arbace/repr/rust/`, as it excludes repr/haskell, and `bin/repr-rust`
runs its namespaces evaluated from the checkout (`bin/lib/tools.bash`'s `arbace_tool`).

### Results

`bin/repr-rust roundtrip` (also `make repr-rust-roundtrip`) over the corpus of RS14 (std's five
crates in `rust-src-1.99.1-r0`, SHA-256 `0849c88c...6cfb`):

| crate | files | equal at the tree level (trees and lines) |
|---|---|---|
| `core` | 288 | 288 |
| `alloc` | 93 | 93 |
| `std` | 646 | 646 |
| `proc_macro` | 17 | 17 |
| `test` | 30 | 30 |
| total | 1,074 | 1,074 |

All 1,074 convert (92,154 top-level forms, 390,471 lines of forms, 15 MB), read back as written,
print, parse with rustc without errors, and give rustc's tree of the original under N1-N4 and the
start lines of every one of its spans: 1,660,638 spans compared. No known differences. On this
host (64 cores, 32 jobs), about 45 s: the dumps 3 s, the conversion 20 s, the printing 5 s, the
trees of both sides 7 s, the rest the tools' start. `bin/repr-rust roundtrip && bin/repr-rust test`,
the step `repr-rust` of `bin/gate --full`, took 48 s on the gate's stage 0 (54 s on main's).

What the forms hold (counted over the corpus's forms): 6,626 macro calls with their arguments as
forms and 1,316 as `(:tt ...)` (rustc's parser did not take their tokens as `expr (, expr)*`, they
are brace-delimited, or, for 24, the printer's tokens or their lines are not the call's: closing
delimiters and `=>` on lines of their own inside the arguments, a trailing comma); 19,695
attributes with meta forms and 129 with `(:tt ...)`; 7,028 `(:lit ...)` literals; 544 explicit
`(:paren ...)`, every other `Paren` node implicit, and no `(:noparen ...)`; 936 item macro calls
(`rs/macro-call`), 1,126 turbofish forms, 235 qualified paths, 2 global paths. The line metadata:
7,355 `^{:line N}`, 1,928 `:rs/breaks`, 1,218 `:rs/brace`, 830 `:rs/close`, 522 `:rs/paren`.

`bin/repr-rust test` checks the spec's own cases: the reader's 291 samples of Appendix A (E1) read
as recorded; the worked example `test/rust/sample/shapes.rs` converts to exactly the forms the spec
wrote by hand in `shapes.ae` (as data, each top-level form at the same line; `rs/file` and its
`:config` compared on the keys the spec writes), and its printed file parses to the same tree and
lines (508 spans); `test/rust/sample/constructs.rs` (a shebang, unions, trait aliases, C
variadics, labeled blocks, let-else, try blocks, closures with return types, literals of every
kind, attributes on expressions, slice and box patterns) round-trips likewise (800 spans).

### The helper (SPEC §10)

- Built by `bin/repr-rust helper` (and by every verb that needs it, so that a fresh checkout's
  `bin/repr-rust roundtrip` sets up `.tmp/repr-rust/` itself): the apks of
  `tools/rsdump/apks.sha256` fetched once into `.tmp/repr-rust/apks/` (taken from
  `REPR_RUST_APKS`, a local cache directory, when it holds them with the pinned hashes; else `apk
  fetch NAME`, by name, since apk cannot select `NAME=VERSION` alone: the repositories' build must
  be the pinned one, else the script refuses; nothing installed), checked by their SHA-256 and
  each extracted into its own directory (checked 2026-10-17 in a fresh worktree with an empty
  `.tmp/`: fetched in 8 s, the round trip and the test passed); a sysroot of links (the host's
  `/usr/lib/rustlib/x86_64-alpine-linux-musl/lib/*`, then `rustc-dev`'s 252 `.rmeta`/`.rlib` files
  and its `librustc_driver-61690d3e4c729118.so`, byte-identical to the host's) in
  `.tmp/repr-rust/sysroot/`; then `RUSTC_BOOTSTRAP=1 rustc --edition 2024 -O --sysroot ...
  tools/rsdump/rsdump.rs` (about 10 s, 458 KB, linked dynamically to the host's
  `librustc_driver`). Rebuilt when its source, `RUSTC_VERSION`, `apks.sha256` or `rustc --version`
  change (`.tmp/repr-rust/key`). `bin/repr-rust` refuses a host rustc whose version and commit are
  not the pin's, or without the pinned driver library.
- Since RIND11 (a) (2026-11-18; "The pinned rustc" below) the rustc is the pinned tree's, not the
  host's apk: `bin/lib/repr-rust/rustc-pin.bash` puts `.tmp/rust-1.99.1/root/usr/bin` first on PATH,
  the sysroot is that tree's, rustc-dev's absolute link to `/usr/lib/librustc_driver-*.so` points
  into it, and the helper carries an rpath to the tree's `usr/lib`.
- `RUSTC_VERSION` pins `version 1.99.1`, `commit 58cf8f9c3`, `driver 61690d3e4c729118`; the helper
  compiles it in (`include_str!`) and refuses to run on another rustc: the version and commit from
  `rustc_interface::util::rustc_version_str()`, the driver's hash from the name of the
  `librustc_driver-*.so` the process mapped (`/proc/self/maps`). The converter refuses a dump whose
  `:rustc` is not the pin's.
- Verbs: `dump -o DIR --edition E [--helper-hash H] FILE...` (DIR/FILE.edn each), `tree -o DIR
  --edition E FILE...` (DIR/FILE.tree and DIR/FILE.lines, from one parse), `lines --edition E FILE`
  (standard output). Several files per process (one `run_compiler` each; `bin/repr-rust` gives 8
  at a time to 32 parallel runs): the whole corpus dumps in 3 s.
- A dump: `(rsdump/config {...})` (`:rustc`, `:rustc-commit`, `:rustc-driver`, `:edition`, `:file`
  as rustc was given it, `:abs`, its absolute path for the converter's source reads, `:sha256` of
  the file, computed by the helper itself (rustc ships no crate it may use), `:helper`), the tree,
  then the facts: `(rsdump/mac-exprs [[OPEN :exprs [Expr...]] [OPEN :repeat [e n]]...])`, each macro
  call (in the tree, in an attribute's `= expr`, and, recursively, in the expressions parsed from
  another call's tokens) whose `()` or `[]` tokens rustc's parser takes as `expr (, expr)*` (or
  `e; n` in brackets), with a silent diagnostic context, keyed by the span of the call's open
  delimiter; no entry for a trailing comma, a recovered error, or an empty stream (the converter
  writes `(m!)` and `(m! [])` itself); and `(rsdump/meta [[SPAN MetaItem]...])`, each attribute's
  `Attribute::meta`, keyed by its span. A file the parser rejects or reports errors for is
  `(rsdump/error "...")`, exit status 1. The call's tokens for §7.1's check are those of the tree.
- The transcoder (the survey's, extended): node ids (every `NodeId(..)` value and the fields named
  `id`) and the collected streams (`tokens: Some(LazyAttrTokenStream(..))`, `None`) are dropped;
  `r#` begins a raw identifier only before an identifier character (S25: `r#0` is the identifier
  `r` in context 0); a character `'c'` is told from a lifetime `'a#0` by the quote after its first
  character; `ImplPolarity` prints as `"positive"`/`"negative"` (rustc's own `Debug`, without its
  span).
- `tree`: the same text with every span written `_`, the token spacings (`Joint`, `Alone`,
  `JointHidden`, `DelimSpacing {..}`) `_` and identifiers' syntax contexts dropped (N1-N4), one
  compound per line, so that a `diff` shows the first difference in context. `lines`: one line per
  span, in the tree's order, `LINE Node.field` (`- Node.field` for a dummy span), compared
  position by position: every span of the tree, the spans of the tokens inside token streams
  included (1.66 million over the corpus).

### The converter and the writer (SPEC §2-§9)

As the spec says, with these choices where it leaves one, recorded as built:

- **Lines.** Every form that stands for a node with a span carries the line its span starts on;
  the writer puts each form on its line, so the reader's `:line` of every list is its node's. For
  the spans of tokens the forms have no element for, the converter computes where the printer
  would put the token: on the line of the latest span that starts before it in the file (the
  printer reproduces every span's start and adds no line of its own); when that is not the
  token's line, the form that implies the token gets the line:
  - `:rs/brace`: the `{` of a block body (functions, loops, `if` and `else`, closures with a block
    body, `let`-`else`'s `else`); the `{` of a `match`, an impl's, a trait's or an enum's body has
    no span;
  - `:rs/close`: a closing delimiter followed by an empty span on its line: the `)` of a
    function's parameters before the empty span of a missing return type (`FnRetTy::Default`), and
    the last delimiter before the empty span of a missing `where` clause: `>` of a generic name's
    parameters or of a type's arguments, `)` of parameters, of a tuple struct's fields, of a tuple
    type or of a function pointer's parameters, `]` of a slice type; also a macro call's or an
    attribute's closing delimiter (§7.1, §9.1);
  - `:rs/paren`: the `(` of implicit parentheses that begins a line.
  - Heads: a list's head stands where Rust writes the token it stands for, after the first
    operand. A binary operator's head gets its line (`^{:line N}`, always written) unless it is
    the printer's default, its right operand's line when that begins a later line, else the
    current one: rustfmt's chains `a\n + b\n + c` need no metadata and stay flat, `(+ a b c)`; a
    chain is flattened only when its inner operators need none. Any other head that stands for a
    span (a method's name `.m`, `=` and the compound assignments, `:index`'s `[`, `:has`'s `:`, a
    range pattern's operator) gets its line when it is not the current one (RSS9 (a)).
  - The writer writes a head that is a list (a turbofish method `(:turbofish .collect T)`) on the
    current line with every line inside it as metadata, since Rust prints it after elements the
    forms write after it.
  - `:rs/open` is not needed by the corpus and not written.
- **Implicit parentheses** (§5.2, S12): the converter writes every `Paren` node as `(:paren e)`,
  prints the file once with the printer's paren decisions logged (`print.ae`'s `implicit-parens`:
  for each position, whether rust-lisp's rules, `FixupContext` and `classify`, would add
  parentheses), and rewrites: a `(:paren e)` the printer would add is left implicit (`e`, with
  `:rs/paren` when its `(` begins a line), a form it would parenthesize that has none in the
  source would be `(:noparen e)` (none in the corpus). Converter and printer agree by
  construction: the same code decides both. A function item's return type allows a bound list
  without parentheses (`-> impl A + B`); rust-lisp's return-type rule stays for function
  pointers, closures and parenthesized arguments.
- **Macro calls** (§7.1, S16): the arguments are forms when the helper parsed them and the
  printer's tokens for the call, glued as rustc's lexer glues them (`Token::glue`: the printer's
  `>` `>` against the source's `>>`), are the call's, each at its line but the closing delimiter's
  (`:rs/close`); a nested call kept as `(:tt ...)` matches the source's group by its text. A single
  vector argument means brackets, a single `(:repeat e n)` in it `[e; n]`. Named format arguments
  `name = value` parse as assignments and print back as the same tokens, so they stay forms
  (§7.1's "therefore" lists them among the `:tt` cases: RR-P3). Brace-delimited calls are always
  `(:tt "{...}")`: no `(:braces ...)` argument is written. Empty calls are `(m!)`, `(m! [])`.
- **Attributes** (§8.1): the meta forms are built from the attribute's tokens (rust-lisp's
  `meta_inner`: a literal, a path, `(= path lit)`, `(path meta...)`) and kept when the printer's
  tokens are the attribute's, as for macro calls; the helper's `rsdump/meta` is dumped as §10.3
  says, for consumers, and not needed by the converter.
- **Item forms**: a tuple struct's `where` clause follows its fields, Rust's order (`(struct (P
  T) [T] (where ...))`); an item macro call at top level is `(rs/macro-call m! ...)`, in a
  module's, impl's or trait's body `(m! ...)`, its `;` the printer's for `()` and `[]`.
- **Fields**: a tuple index on a non-path base is the integer, `(. (.get c) 0)`.
- **Files outside a corpus** (`bin/repr-rust read FILE.edn`): the crate `main` (or `--crate`), the
  namespace `rs.main.` and the file's path (or `--ns-root NS` and the path, as the test's
  `rs.sample.shapes`); in a corpus, `rs.CRATE.` and the path in the crate's directory (§2.1, RSS5),
  and a namespace two files map to is an error of both (none). `:kind` is `:root` for `src/lib.rs`
  and `src/lib.miri.rs` (miri's alternative root), `:path`, `:include` from the corpus file,
  omitted for modules. `:shebang` and `:frontmatter` are read from the file (S31).
- **Plain comments** are not written in mode `:lines` (§9.3 has them as `;` comments where the
  layout allows): the forms text has the blank lines where they stood. They come with the lexer's
  comments (RR3; RR-P1).
- **Placement of lists without a span of their own** (a brace group of fields, `(:braces ...)`):
  the writer writes them where the text is, and their first element gets its line, `(rs/pub struct
  (Tally 'a) ^{:rs/breaks [[4 17]]} (:braces\n    ^{:line 16} pub :counts ...`; the spec's
  hand-written `shapes.ae` begins the group on line 16. As data the two are the same, and the test
  compares data and the top-level forms' lines.
- The converter reads every forms file it writes back with Arbace's reader and compares it with
  the forms in memory (principle 3); integer classes too (a code point is a long).

### The printer (SPEC §9.4)

The layout of mode `:lines`: each token at its form's or metadata's line when that is later than
the current one, else on the current line, separated by single spaces where rustfmt puts them
(none after `(`, `[`, prefix operators, `.`, `::`, `#`, `!` of a macro; none before `)`, `]`, `,`,
`;`, `?`, `:`); indentation by nesting, four spaces; a `}` on the current line (it has no span: a
`}` moved to a line of its own could push a later `} else {` past its line). Blank lines stand
where the source had them or its comments. A line doc comment ends its line.

### Checks and how to reproduce

```sh
bin/repr-rust corpus fetch           # the apks (once, checked by their SHA-256), extracted
bin/repr-rust roundtrip              # dump, convert, print, the trees and lines of both sides
bin/repr-rust test                   # the reader's samples, the worked example, constructs.rs
bin/repr-rust read --corpus          # the forms only: .tmp/repr-rust/forms/rustc-1.99.1/rs/...
```

The round trip fails on a file that differs and that the known differences do not list, and on a
listed one that no longer differs; its report is `.tmp/repr-rust/cand/rustc-1.99.1.report.edn`,
the conversion's `.tmp/repr-rust/forms/rustc-1.99.1.report.edn`, with its counts in the log
(`warning :macro-args-as-forms` ...). The trees of the files found equal are removed after the
comparison; the dumps (146 MB) stay until the next run. `REPR_RUST_DEBUG=1` makes the converter
print each macro call whose arguments parsed but did not print back.

### Choices for the user (RR-P1-RR-P3; decided as recommended, below)

- **RR-P1 Plain comments in mode `:lines`** (§9.3). (a) With RR3: the helper's `rustc_lexer` tokens
  and comments, which `:full` needs anyway, give the converter the comments' positions, and the
  writer puts them as `;` comments at their lines; (b) now, a comment scanner in the converter
  over the Rust file (strings, raw strings and nested block comments to skip). *Recommended: (a)*;
  built: no comments in RR1's forms.
- **RR-P2 Mode `:lines`' metadata into the spec.** (a) Adopt the keys and defaults as built
  (above, "Lines") into §9.1 proper: `:rs/brace`, `:rs/close` on the delimiters before a missing
  return type's or `where` clause's empty span, `:rs/paren`, `:rs/breaks`, a binary operator's
  default line (its right operand's), heads' lines, the flat writing of list heads; (b) keep §9.1's
  text and these notes apart. *Recommended: (a)*, as HR3 did for Haskell forms.
- **RR-P3 Named format arguments.** (a) §7.1 amended: arguments are forms whenever the printer's
  tokens are the call's, `name = value` included (an assignment expression, the same tokens); (b)
  the spec's text: `name = value` makes the call `(:tt ...)`. *Recommended: (a)*, as built.

## RR2: the interface level

### What was built

| part | file | what |
|---|---|---|
| comparison | `arbace/repr/rust.ae` (`compare-iface`, `strip-spans`, `strip-debug-spans`) | rustdoc's JSON of the originals against the printed files', spans removed (SPEC §11.3) |
| command | `bin/repr-rust` (`roundtrip --iface`: `iface_plan`, `rustdoc_json`, `iface_level`), `make repr-rust-iface` | the interface level after the tree level |
| corpus | `test/rust/corpus-rustc-1.99.1.edn` (each crate's `:iface`; `test/rust/corpus_make.ae` writes it) | how each crate is documented |
| known differences | `test/rust/roundtrip-rustc-1.99.1-iface-known.edn` | none (`{}`), keyed by crate |
| cases | `bin/lib/repr-rust/test` case 5, `test/rust/sample/attrs.rs` | the normalization on two small crates, and a changed doc comment found |

### Results

`bin/repr-rust roundtrip --iface` (also `make repr-rust-iface`), after the tree level's 1,074 of
1,074:

| crate | items | span fields removed | spans in attributes' texts removed | JSON without spans | equal |
|---|---|---|---|---|---|
| `core` | 61,777 | 61,777 | 48,857 | 58.9 MB | yes |
| `alloc` | 5,119 | 5,119 | 682 | 4.9 MB | yes |
| `std` | 10,934 | 10,934 | 1,216 | 10.2 MB | yes |
| `proc_macro` | 691 | 691 | 1 | 0.6 MB | yes |
| `test` | 850 | 850 | 1 | 0.6 MB | yes |
| total | 79,371 | 79,371 | 50,757 | 75.1 MB | 5 of 5 |

No known differences. On this host (64 cores) the ten rustdoc runs (five crates, two sides, all at
once; `core` the longest, about 20 s) take about 25 s, the comparison about 20 s (the tools' start
and 150 MB of JSON read twice); `bin/repr-rust roundtrip --iface` about 80 s in all, `bin/repr-rust
test` 10 s. The JSON of the files found equal is removed after the comparison (the scratch keeps
the mirror of links and the reports, 4.5 MB).

### How each crate is documented (SPEC §11.3)

From `rust-src`'s `library/` directory (the originals) or its mirror (the printed side), with the
paths relative to it as rustc is given them:

```sh
RUSTC_BOOTSTRAP=1 [STD_ENV_ARCH=x86_64] rustdoc --edition 2024 --crate-name C --crate-type lib \
  -Zforce-unstable-if-unmarked -Zunstable-options --output-format json -o OUT \
  --extern D=$(rustc --print sysroot)/lib/rustlib/x86_64-alpine-linux-musl/lib/libD-HASH.rmeta... \
  --cfg ... C/src/lib.rs
```

- **Dependencies**: the direct dependencies of the crate's `Cargo.toml` for this target, each the
  host sysroot's `.rmeta` (exactly one per name, else the run fails): rustdoc does not find them
  alone (only `std` and `core` are in the extern prelude, and the library's crates use `alloc`,
  `cfg_if`, `hashbrown`... by name), and the sysroot's `.rlib`s are metadata stubs (rustdoc
  refuses them: "only metadata stub found for `rlib` dependency"). `core` takes none, `alloc`
  `core` and `compiler_builtins`, `std` 13, `proc_macro` `std`, `core` and
  `rustc_literal_escaper`, `test` `getopts`, `std`, `core` and `libc`. The sysroot is the build of
  the very sources of `rust-src` (the same apk version), so the documented crate and its
  dependencies agree.
- **Flags**: `-Zforce-unstable-if-unmarked`, as rust's bootstrap builds and documents the library:
  without it, std is rejected for calling `libc`'s `const fn`s in constants ("`libc::CMSG_SPACE`
  is not yet stable as a const fn"). The `--cfg`s: std's `backtrace_in_libstd` (its `build.rs`
  sets it on every target), `feature="backtrace"` and `feature="panic-unwind"` (bootstrap's std
  features); proc_macro's `feature="rustc-dep-of-std"` (its default). `test`'s `build.rs` sets
  `enable_unstable_features` only when `rustc -vV` says nightly or dev: not for 1.99.1. std's
  `build.rs` also sets `STD_ENV_ARCH` (`env!` in std), here `x86_64`. All in the corpus file's
  `:iface`, written by `test/rust/corpus_make.ae` from a table that cites these sources.
- **The printed side**: `cp -rs` mirrors `library/` as symbolic links into
  `.tmp/repr-rust/iface/CORPUS/src/`, and each corpus file becomes a link to its printed file in
  `.tmp/repr-rust/cand/CORPUS/` (RR1's printing; a file that did not print has no link, so its
  crate fails to document instead of passing on the original). rustc resolves `#[path]`,
  `include!` and `include_str!` against the path it was given, not the link's target, so the
  files outside the corpus (`stdarch`'s `core_arch`, `portable-simd`, `backtrace`, the Markdown
  of `#![doc = include_str!(..)]`) are the originals', as in rustc's own build.
- The JSON is deterministic: two runs over the same sources gave byte-identical files for all five
  crates (measured before the build), so a difference after normalization is the sources'.

### The normalization (SPEC §11.3, RR-P4)

`strip-spans` removes, as text (the JSON is one line per crate, 69 MB for `core`), every member
`"span":null` or `"span":{"filename":"..","begin":[l,c],"end":[l,c]}` that is a key (after `{` or
`,`; inside a JSON string the quotes would be escaped) with the comma after it. The first run with
only that gave `alloc`, `proc_macro` and `test` equal and `core` and `std` different, each at an
attribute's text: rustdoc writes the attributes it has no structure for as `{"other":"#[attr =
CfgTrace([Not(All([NameValue { name: \"doc\", value: None, span: core/src/os/mod.rs:18:5: 18:8
(#0) }, ...` (rustc's `Debug` of the parsed `#[cfg]` predicates, kept on every item that a `cfg`
leaves), whose columns move when the printer lays the file out again (here `18:5` against
`18:1`). `strip-debug-spans` writes each such `PATH:L:C: L:C (#N)` as `_` (50,757 over the
corpus); with it all five crates are equal. Nothing else needed normalizing:

- **Ids**: the JSON's ids are assigned in the order rustdoc meets the items; the printed files
  give the same items in the same order, so the same ids (an id normalization would be needed only
  for a printer that reorders items, which the tree level already forbids).
- `external_crates` names the sysroot's `.rmeta` files by absolute path, the same on both sides;
  `target`, `format_version` (61) and `crate_version` (none) likewise.

The comparison is of the normalized texts; on a difference the report names the crate, the
position and the item (`{"id":N` before it) with its text on both sides. `bin/repr-rust test`'s
case 5 documents the worked example (a binary, 66 items) and `test/rust/sample/attrs.rs` (cfg'd
items indented by two spaces, so the printed file's columns differ: 7 spans in attributes' texts)
and their printed files, equal; and a copy of `shapes.rs` with one doc comment changed, found
different (item 6).

### Checks and how to reproduce

```sh
bin/repr-rust roundtrip --iface      # the tree level, then rustdoc's JSON of both sides compared
bin/repr-rust test                   # case 5: the interface level's normalization and its check
```

The report is `.tmp/repr-rust/iface/rustc-1.99.1.report.edn`; rustdoc's logs are
`.tmp/repr-rust/iface/rustc-1.99.1/{orig,cand}/C/C.log`, its JSON stays there for a crate that
differs. `bin/repr-rust roundtrip --iface && bin/repr-rust test`, the step `repr-rust` of `bin/gate
--full`, took 151 s on the gate's stage 0 with the host busy with other builds (the rustdoc runs
39 s), about 90 s on a quieter host.

### Choices for the user (RR-P4, RR-P5; open, built as recommended)

- **RR-P4 The spans in attributes' texts** (SPEC §11.3). (a) Amend §11.3: the normalization
  removes every `span` member and every span rustc's `Debug` writes in the attributes' texts
  (`PATH:L:C: L:C (#N)` as `_`), as built; (b) keep their start lines (`PATH:L` only), a stronger
  check in mode `:lines`, which keeps lines, but one the `span` members do not get (their lines
  are removed too) and that mode `:full` makes moot; (c) drop the `"other"` attributes altogether,
  which loses the `cfg`s they record. *Recommended: (a)*, the spec's own rule ("every span
  removed") applied to the spans rustdoc prints as text.
- **RR-P5 Private items** (SPEC §11.1). (a) The public items only, rustdoc's default and §11.1's
  "the public items"; (b) also `--document-private-items`, which covers the private modules
  (std's `sys`, most of `core`'s internals): measured equal for all five crates too (104,991
  items, 53,176 spans in attributes' texts removed; its ten runs took 18 s on their own).
  *Recommended: (a)*: the tree level already compares every item of every file, and the
  interface level checks what other crates see; (b) is a flag away if wanted.

## Decided (2026-10-18, the user): RR-P4, RR-P5

As built: spans written inside attribute texts blanked by the interface level's normalization
(RR-P4, SPEC §11.3 amended); public items only (RR-P5).

## RR3: mode `:full`, the text level

SPEC §9.2 (mode `:full`), §9.3 (comments), §9.4 (3, the full layout) and §11.1 (the text level)
define it; SPEC §12.6 records what the build changes in the spec.

### What was built

| part | file | what |
|---|---|---|
| helper | `tools/rsdump/rsdump.rs` | `dump --full`: `(rsdump/tokens [[KIND L C L2 C2]...])`, `rustc_lexer`'s tokens and comments of the file but white space; every dump: `(rsdump/comments [[L C L2 C2]...])`, the plain comments |
| converter | `arbace/repr/rust/full.ae`; `convert.ae`'s `*full*`, `*texts*`, `line-comments` | mode `:full`'s forms: mode `:lines`' forms with every form's span and the positions of the printer's tokens paired with the source's; the plain comments of mode `:lines` |
| writer | `arbace/repr/rust/write.ae` (`with-comments`) | the plain comments as `;` comments at their lines (RR-P1) |
| printer | `arbace/repr/rust/print.ae` (`print-pieces`, `print-full`) | the full layout: the printer's tokens at the forms' positions |
| command | `bin/repr-rust roundtrip --text`, `--text-only`, `dump --full`, `read --full`, `print --layout full`; `arbace.repr.rust compare-text`; `make repr-rust-text` | the text level, then the tree level of the printed files |
| known differences | `test/rust/roundtrip-rustc-1.99.1-text-known.edn` | none (`{}`) |
| cases | `bin/lib/repr-rust/test` case 6, `test/rust/sample/space.rs` (`-text` in `.gitattributes`) | the samples byte for byte, a byte order mark and CRLF, a name changed in the forms, `;` comments in mode `:lines` |
| gate | `bin/gate --full`'s `repr-rust` step: `roundtrip --iface --text && test` | |

### The helper

`rustc_lexer::tokenize` (with `FrontmatterAllowed::Yes`, after `strip_shebang`) over the file's
text as rustc's source map holds it (a UTF-8 byte order mark removed, `\r\n` made `\n`), white
space left out, each token `[KIND L C L2 C2]` with rustc's columns (characters from 1, the end
exclusive): `:c` a plain comment (line or block), `:doc` a doc comment, `:id` an identifier
(raw or not), `:lt` a lifetime, `:lit` a literal, `:p` one punctuation character (the lexer does
not glue: `::` is two), `:shebang`, `:fm` a front matter, `:x` anything else. Positions rather
than SPEC §10.3's byte ranges: the converter works on the text's characters. Without `--full`
the dump carries the plain comments alone, `[L C L2 C2]` each (the full dumps are 181 MB, the
others 146 MB).

### The converter (SPEC §9.2 as built)

A dump of `dump --full` is converted as in mode `:lines` with `*full*` bound: `at` puts on each
list, vector and symbol it gives a line the node's span too. Then (`arbace.repr.rust.full`):

1. The printer prints the forms with its tokens collected (`print-pieces`: the texts it emits, the
   same code as mode `:lines`' layout), and they are paired in order with the file's text
   (`align`): each printed token is the text at the next lexer token's start (a printed token may
   cover several of the lexer's, `::`, `..=`, a `(:tt ...)` text, or part of one, `x.0.1`'s `0`
   in the lexer's float `0.1`); plain comments before it are recorded. Where it is not, the
   alternatives are weighed by how many printed tokens then match in a row (up to 4): the
   source's punctuation before it (1 to 3 tokens, no delimiter) recorded as `:rs/punct`, or a
   printed punctuation token (no delimiter) the source lacks recorded as `:rs/drop`; else the
   source's tokens without their white space (`> >` for a printed `>>`), or one identifier,
   lifetime or literal spelled otherwise, as `:rs/text`; else the file fails to convert, with the
   position, the token and the printed tokens before it (as Haskell forms' HR11). The first corpus
   run failed 3 files, where a `}` was taken for skipped punctuation: delimiters are never
   skipped or dropped since.
2. The positions are given to the forms by span (`distribute`: the innermost span that holds the
   position, by a sweep over the spans sorted by start, the longer first, and the positions):
   `:rs/pos {:span :toks}`, `:rs/text`, `:rs/punct`, `:rs/drop` on the owner, the spans of every
   other spanned form as `:rs/pos {:span}`; positions no span holds go to `rs/file`'s metadata
   (none in std).
3. On `rs/file`: `:positions :full`, `:rs/comments [[l1 c1 l2 c2 "text"]...]` (the plain comments
   outside the text forms hold), `:rs/space [[l c "ws"]...]` (a gap between two tokens, or before
   the first, that is not `\n*` then spaces), `:rs/tail` (the text after the last token when it
   is not one newline), `:rs/crlf`, `:rs/bom`.

The forms of mode `:lines` are unchanged as data and lines (all 1,074 files compared with RR1's,
read back; the printed files byte-identical to RR1's), with the plain comments now in their text;
the forms of mode `:full` are, as data, mode `:lines`' but for `rs/file`.

### The printer's full layout (SPEC §9.4, 3)

`print-full`: the printer's tokens (`print-pieces` of the read forms), the positions of every
form's `:toks` and `:rs/drop` sorted (a dropped token before a token at its position), each
`:toks` position taking the next printed token (its `:rs/text` in its place), each `:rs/drop` one
written nowhere, the punctuation and the comments added at their positions; between two written
texts the recorded white space, else the gap rule; then `:rs/tail` (else a newline), `\r\n` for
`:rs/crlf`, the mark for `:rs/bom`. A count of positions other than the printer's tokens, or a
token before the end of the one before it, is an error. The printer resolves nothing: case 6 of
`bin/repr-rust test` prints the worked example's forms with `largest` renamed `highest` and gets
the original with the name changed.

### Results

`bin/repr-rust roundtrip --text` (also `make repr-rust-text`, `--text-only` for the level alone)
over RR1's corpus:

| crate | files | byte-identical | trees and lines of the printed files equal |
|---|---|---|---|
| `core` | 288 | 288 | 288 |
| `alloc` | 93 | 93 | 93 |
| `std` | 646 | 646 | 646 |
| `proc_macro` | 17 | 17 | 17 |
| `test` | 30 | 30 | 30 |
| total | 1,074 | 1,074 (14,276,761 bytes) | 1,074 (1,660,638 spans) |

No known differences. What the forms hold for it: 1,651,504 token positions, 20,248 plain comments
(of the lexer's 22,182; the other 1,934 are inside `(:tt ...)` texts), 3,495 punctuation tokens
(all commas: trailing commas the printer does not print), 975 dropped tokens (the commas the
printer prints after a block-bodied arm and a last field where the source has none), no spelling
(std writes no raw identifier that is no keyword, nor `> >`), no white space other than the gap
rule's (std has no tab, no trailing blank outside comments and literals, no CR, no byte order
mark) and no tail (every file ends in one newline). The forms of mode `:full` are 59 MB (mode
`:lines`' 16 MB): 3.8 times. `test/rust/sample/space.rs` adds what the corpus lacks: tabs,
trailing blanks, a form feed, raw identifiers, an identifier not in NFC (spellings), a leading
`|`, trailing commas, nested and non-BMP comments, no final newline; the test also prints a copy
with a byte order mark and CRLF line ends.

Mode `:lines` writes 20,390 lines of `;` comments over the corpus. Times on this host (64 cores,
shared with other builds): the text level about 55 s (the dumps 2 s, the conversion 28 s, the
printing 7 s, the trees of the printed files 7 s, the rest the tools' start); the gate's step
(`roundtrip --iface --text && test`) 145 s (RR2's about 90-150 s), `bin/repr-rust test` 24 s.

### Checks and how to reproduce

```sh
bin/repr-rust roundtrip --text-only   # dump --full, read --full, print --layout full, cmp, trees
bin/repr-rust roundtrip --iface --text   # the gate's: all three levels
bin/repr-rust test                    # case 6: mode :full's cases
bin/repr-rust read --full --corpus    # the forms only: .tmp/repr-rust/forms/rustc-1.99.1-full/
```

Reports: `.tmp/repr-rust/cand/rustc-1.99.1-full.text.edn` (the text level) and `.report.edn`
(the tree level of the printed files), the conversion's `.tmp/repr-rust/forms/rustc-1.99.1-full.report.edn`
with its counts in the log (`warning :full-tokens` ...).

### Choices for the user (RR-P6-RR-P8; open, built as recommended)

- **RR-P6 Mode `:full`'s positions.** (a) As built, Haskell forms' HR9/HR10: the lexer's tokens
  paired in order with the printer's, `:rs/pos {:span :toks}` unnamed on the innermost spanned
  form, `:rs/text`, `:rs/punct`, `:rs/drop`, the white space by the gap rule; (b) SPEC §9.2's
  named keys (`:fn`, `:comma`, `:lbrace`...) per node, `:rs/apos`, `:rs/paren`, a table per node
  kept with the rustc version (S22). *Recommended: (a)*: every token by construction, no table to
  keep, one mechanism for literals, keywords and parentheses; (b) names what (a) pairs by order.
- **RR-P7 Commas the printer decides otherwise.** (a) As built: the printer keeps mode `:lines`'
  commas, and the source's differences are data, `:rs/punct` (3,495 trailing commas) and
  `:rs/drop` (975 printed commas the source lacks); (b) commas always data in mode `:full` (as
  Haskell forms' punctuation), the printer printing none in the full layout: 1.6% more data, and
  a form edited by hand then has no commas. *Recommended: (a).*
- **RR-P8 The text of `;` comments in mode `:lines`.** (a) As built, Go forms': a line comment's
  text after its `//` (`// x` is `; x`), a block comment's lines trimmed after a space; (b) the
  Rust text verbatim (`; // x`), unambiguous about the comment's kind. *Recommended: (a)*, as
  repr/go.

## Decided (2026-10-18, the user): RR-P6-RR-P8

RR-P6-RR-P8 as built.

## RR4: the rest of `library/`, the compiler, a pinned crate set; the pretty layout

SPEC §11.4 (the corpus), §12.1 (RR4), §12.2 (editions) and §9.4 (2, the pretty layout) define it;
SPEC §12.7 records what the build changes in the spec. Built on 2026-10-18 (branch
`repr-rust-rr4`, from main at `96d7bafe`), on the same rustc, `rustc-dev` and `rust-src` as
RR1-RR3, the host's `cargo` 1.99.1 (the crate set's interface level) and the stage 0 of that
commit.

### What was built

| part | file | what |
|---|---|---|
| corpora | `test/rust/corpus-rustc-1.99.1-library.edn`, `corpus-rustc-1.99.1-compiler.edn`, `corpus-crates-2026-10-18.edn` (made by `test/rust/corpus_make.ae library`, `compiler`, `crates`) | the rest of `library/` (74 crates, 1,902 files), the compiler (82 crates, 2,167 files), the crate set (402 crates, 8,254 files); each crate's edition, roots, `#[path]`, `include!` and text files, namespace root, interface configuration |
| pins | `test/rust/crates-2026-10-18.sha256`, `test/rust/crates-2026-10-18.lock` | the crate set's 402 `.crate` files; the interface level's Cargo workspace locked (459 packages, their checksums) |
| helper | `tools/rsdump/rsdump.rs` | macro arguments whose parse leaves a delayed bug or raises a fatal error: none |
| converter | `arbace/repr/rust/convert.ae`, `full.ae`, `syntax.ae` | namespaces, raw lifetimes, special struct heads, seven line cases, the lexer's floats in the macro check, a dropped comma before skipped punctuation in mode `:full` |
| printer | `arbace/repr/rust/print.ae` (`print-pretty`, `break-lines`, `brk!`) | the pretty layout; an arm whose body is an `if`; a `const` parameter's default `false` |
| command | `bin/repr-rust` (`--pretty`, `--pretty-only`, several corpora and `all`, `crates_fetch`, `crates_docs`, `edition_plan`, `prune_dumps`), `arbace.repr.rust` (`print --layout pretty`, `compare --trees-only`), `make repr-rust-pretty`, `make repr-rust-all` | |
| known differences | `test/rust/roundtrip-crates-2026-10-18-known.edn` (and `-pretty-`, `-text-`, `-iface-known.edn`); none for the library and the compiler | one file the parser rejects alone; `nom`'s interface (attribute spacing) |
| cases | `bin/lib/repr-rust/test` cases 7 and 8, `test/rust/sample/edition2015.rs` | edition 2015, the pretty layout |
| gate | `bin/gate --full`'s `repr-rust` step: `roundtrip --iface --text --pretty ${REPR_RUST_CORPORA:-} && test` | |

### Results

`bin/repr-rust roundtrip --iface --text --pretty all` (also `make repr-rust-all`), every level
over the four corpora, in one run of 52 minutes on this host (64 cores, shared with other builds):

| corpus | files | tree level (trees and lines) | pretty layout (trees) | text level (byte for byte) | interface level (crates) |
|---|---|---|---|---|---|
| std's five crates (RR1-RR3) | 1,074 | 1,074 (1,660,638 spans) | 1,074 | 1,074 (14.3 MB) | 5 of 5 (79,371 items) |
| the rest of `library/` | 1,902 | 1,902 (6,448,553) | 1,902 | 1,902 (41.0 MB) | 46 of 46 (142,204 items) |
| the compiler | 2,167 | 2,167 (4,013,953) | 2,167 | 2,167 (33.9 MB) | 66 of 66 (129,433 items) |
| the crate set | 8,254 | 8,253 (17,320,391) | 8,253 | 8,253 (117.9 MB) | 394 of 395 (286,161 items) |
| total | 13,397 | 13,396 | 13,396 | 13,396 | 511 of 512 |

Two known differences, each with its cause in its known file: `erased-serde`'s
`src/features_check/error.rs`, a module whose text is one string literal, which rustc's parser
rejects alone (rust-lisp D20; at the tree, pretty and text levels), and `nom`'s interface (token
spacing, N3: rustdoc writes the attribute `#[allow(deprecated,missing_docs)]`, which the derived
impls copy, with its tokens' spacing; mode `:lines` prints its own). The mode `:full` printed
files' trees and lines are equal too (13,396). The crates no level documents are listed with the
reason in the corpus files: of the library's 74 crates 46 have a library rustdoc documents against
the sysroot, of the compiler's 82 66 against rustc-dev, of the crate set's 402 395 through Cargo.

Times by corpus (seconds; dumps, conversion, printing, rustc's trees): the library's tree level
12, 113, 15, 38, its text level's conversion 278 (stdarch's generated files); the compiler's 3, 30,
7, 6 and 78; the crate set's 88, 122, 26, 182 and 309, its interface level's `cargo doc` and
rustdoc runs 74 (the dependencies built once into `.tmp/repr-rust/cargo/target`, kept for the next run). The helper
runs once per edition over all its files (`edition_plan`), not once per crate. The dumps are
removed after their conversion but the failing files' (`prune_dumps`: the crate set's are 1.5 GB,
1.9 GB with `--full`). Std's levels alone, the gate's step: about 3 minutes (RR3's 145 s and the
pretty layout's half minute).

`bin/repr-rust test` adds case 7 (edition 2015's sample, trees and lines, and mode `:full` byte for
byte; edition 2018 rejects it) and case 8 (the five samples' forms in the pretty layout: their
trees).

The forms of the new corpora (mode `:lines`): 105,591 and 105,232 attributes with meta forms in
the library and the crate set, 38,664 and 83,072 macro calls with their arguments as forms,
6,668 and 78,447 as `(:tt ...)`.

### The corpora

- **The rest of `library/`** (`rustc-1.99.1-library`): `rust-src`'s `usr/src/rust/library/` but the
  first corpus's 1,074 files: every Cargo package (a `Cargo.toml` with a `[package]`) a crate,
  `stdarch`'s, `portable-simd`'s, `compiler-builtins`'s, `vendor/`'s 30 crates, `backtrace`,
  `alloctests` and `coretests`, std's tests and benches...; `rtstartup`'s two files, in no package
  (rust's bootstrap compiles them with rustc itself), a crate of library/'s edition 2024. Editions
  2015 (3 crates), 2018 (7), 2021 (19), 2024 (the rest).
- **The compiler** (`rustc-1.99.1-compiler`): every package of `usr/src/rustc/compiler`, paths
  relative to `usr/src/rustc` as rust's build gives them; `usr/src/rustc/library/proc_macro`
  (`rustc_proc_macro`'s `[lib] path`) is the first corpus's `proc_macro` (identical) and left out.
  The codegen backends' build systems are packages of their own, both named `y`.
- **The crate set** (`crates-2026-10-18`): the host's Cargo cache served the survey's E9 (518
  crates); the corpus pins the newest version of each name, 402 crates (E9's other 116 are older
  versions of the same crates: one namespace per crate, §2.1), 31 of edition 2015, 102 of 2018,
  164 of 2021, 105 of 2024. `test/rust/crates-2026-10-18.sha256` holds each `.crate`'s SHA-256,
  all 402 checked equal to crates.io's index checksums (the cache's index); `bin/repr-rust corpus
  fetch crates-2026-10-18` copies them from `REPR_RUST_CRATES`, else the host's Cargo cache, else
  crates.io, checks them and extracts each into `.tmp/repr-rust/crates/src/NAME-VERSION/`
  (checked in this worktree: 15 s, 53 MB of `.crate` files, 260 MB extracted). Nothing of the
  cache's state is read after that.
- `test/rust/corpus_make.ae` makes all four (`std`, `library`, `compiler`, `crates`; `std`'s output
  is RR1's corpus file byte for byte): a minimal reader of Cargo manifests (sections, keys, strings,
  inline tables, arrays over several lines, `edition.workspace`), the target's `cfg(...)` for
  target-specific dependencies (x86_64-alpine-linux-musl), each crate's roots (`src/lib.rs`,
  `src/main.rs`, `src/bin/`, `build.rs`, `tests/`, `benches/`, `examples/`, every target's `path`),
  `#[path]`, `include!` and text files (`include_str!`/`include_bytes!` of a `.rs` by the
  library's own files, its tests left out), `:ns-crate` for a package nested in another's
  directory, and each crate's `:iface` or the reason it has none (`;; not documented: ...`).

### Namespaces (SPEC §2.1; RR-P9)

The rule as written mapped 11 pairs of files to one namespace over the new corpora (none in std):
`stdarch`'s `core_arch` and `portable-simd`'s `core_simd` have a `src/mod.rs` (the module `core`
includes by `#[path]`) beside their `src/lib.rs`; `object`'s `build.rs` and `src/build/mod.rs` (in
`vendor/` and in the crate set); `pulldown-cmark` and `minifier` have `src/lib.rs` and
`src/main.rs`; `gix-credentials` has `src/program/main.rs` beside `src/program/mod.rs`; the two
codegen backends' build systems are both crates `y`. As built: `lib` and `main` are dropped only as
`src/`'s own files, a final `mod` only below `src/`; `src/main.rs` keeps `main` when the package has
a `src/lib.rs`; `build.rs` is `build_script_build`; a package nested in another package's directory
has its namespaces under the enclosing crate's (`rs.rustc_codegen_cranelift.y.prepare`). Std's
namespaces are unchanged (checked: no std file is affected).

### What the new corpora needed

- **The helper**: `vendor/memchr`'s `x86_64/memchr.rs` crashed it (a delayed bug left in the
  silent context of a macro call's argument parse panics when the context drops), and
  `serde_derive`'s `de.rs` and `de/struct_.rs` (a fatal error raised by such a parse): both now
  leave the call without parsed arguments, `(:tt ...)`.
- **Editions 2015-2021**: nothing in the forms; a struct literal named `gen` or `async` (names
  before 2024 and 2018) is `((:path gen) (:braces ...))`, as a call is; a raw lifetime `'r#mod`
  (`yoke-derive`'s example) is `(:lifetime "r#mod")`: rustc's `Lifetime` keeps the name without
  its rawness, and a name rustc reserves in the file's edition can be written only raw
  (`Ident::is_reserved_lifetime`). `test/rust/sample/edition2015.rs` (anonymous parameters, bare
  trait objects, `dyn`, `async`, `await`, `try`, `gen` as names, `...` ranges, 2015 paths), which
  edition 2018 rejects, round-trips in both modes (`bin/repr-rust test` case 7).
- **Lines** (mode `:lines`, all first found at RR4): a closure's `|` and a parenthesized
  argument list's `)` before the empty span of a missing return type (`:rs/close`), an empty
  module's `}` (`:rs/close` on `(:braces)`: its inner span begins there), a file of no item
  (`linux-raw-sys`'s 38 generated files of one comment: `:rs/close` on `rs/file`, the line of its
  end), a `const` item's missing `where` (its empty span follows the type, so the type carries the
  mark), a lifetime ending a bound list before such a span (its own line), `.await` (the head's
  line, its `.` with it), a parameter with attributes (its pattern at its own span, not the
  parameter's, which begins at the attributes), QSelf's trait path (its `path_span`), an implicit
  parenthesis whose `(` is on an earlier line than its expression (the line kept, and a binary
  operator before it stands there).
- **Macro arguments**: `syn`'s tests and `zerovec` write `x.0 .0` in macro arguments; the forms
  print `x.0.0`, which rustc's lexer makes `x . 0.0`: the check now merges an integer, `.` and an
  integer printed together into the lexer's float, so such calls are `(:tt ...)`.
- **The printer**: an arm whose body is an `if` (`'"' => if let ... {}`, `shlex`) was printed as a
  guard (a guard is always followed by the body or `:_`); a `const` parameter's default `false`
  was dropped (`object`); `-9223372036854775808` (`stdarch`'s tests) overflowed the negation, and
  its form is now the long it reads back as.
- **Mode `:full`**: two compiler files close a block arm with no comma before a next arm with a
  leading `|`: the aligner now weighs a printed comma dropped together with source punctuation
  skipped.

### The pretty layout (SPEC §9.4, 2; RR-P11)

`print-pretty` strips every form's metadata, then prints with `*pretty*` bound: `brk!` begins a
line before every item, statement, arm, field, variant, attribute and `where` predicate (indented
one level) and before a `}` that closes any of them; the rest is mode `:lines`' printer with no
lines. `break-lines` then breaks every line over 100 columns but those a token of several lines
touches (a `(:tt ...)` text, a block doc comment): its first delimited group (`(` `[` `{`, matched
on the line, or open to its end) that reaches past column 100, else its widest, is broken
consistently, the open delimiter ending the line, each element (split at the group's commas) on a
line of its own one level deeper, the close delimiter beginning the next line, each new line
broken again. Comments are not printed (forms without positions have none but doc comments, which
are attributes). It is no copy of rustc's `pp.rs`: §9.4 names `-Zunpretty=normal` as its model;
the judge is the tree level (`roundtrip --pretty`: the forms of mode `:lines`, positions stripped,
printed into `.tmp/repr-rust/cand/CORPUS-pretty/`, rustc's trees compared without the lines).

### The interface level of the new corpora (SPEC §11.3; RR-P12)

- **Library**: `core` and `std` documented again exactly as RR2 does, but in this corpus's mirror,
  where the files `#[path]` reaches outside them are printed: `stdarch`'s `core_arch` (core's
  `arch`), `portable-simd`'s `core_simd` (core's `simd`) and `std_float`, `backtrace` (std's
  `backtrace_rs`); then every other library crate against the host's sysroot: its dependencies but
  the optional ones (a renamed one, `core = rustc-std-workspace-core`, by its file), no features.
  Not documented (in the corpus file): crates with no library, proc macros (their dependencies
  are host builds the sysroot lacks), crates with a dependency the sysroot lacks (rand_core,
  wit-bindgen, ...), `windows-sys` (a `compile_error!` placeholder).
- **Compiler**: each crate against `rustc-dev`'s builds of its dependencies, the build of these
  very sources (`:libdir "rustc-dev"`: each extern by its file, `-L dependency=` rustc-dev's
  directory for the rest; of two builds of one crate, `rustc_hash`, `object`, `libloading`,
  `twox_hash`, the one the crate's own metadata names first), its default features (`nightly`),
  `-Zforce-unstable-if-unmarked`, and the environment rust's build sets (`CFG_RELEASE`,
  `CFG_VERSION`, ... from `rustc -vV`; macros of other crates expand them in every crate). rustdoc's
  JSON of a compiler crate takes about a second. Not documented: the crates rustc-dev lacks
  (`rustc_main`, `rustc_driver`'s own, the codegen backends, `rustc_public`, `rustc_windows_rc`, the
  build systems), the proc macros (`proc-macro2`, `quote`, `syn` are host builds rustc-dev
  lacks), `rustc_driver_impl` (needs `rustc_public`), `rustc_expand` (rustdoc's synthesis of
  auto-trait impls overflows, E0275).
- **Crate set**: rustdoc needs each crate's dependencies built, which only Cargo resolves.
  `crates_docs` writes a workspace (`.tmp/repr-rust/cargo/ws`): one package depending on each
  documented crate `=VERSION`, without default features (with them, offline resolution needs
  crates the cache lacks), `gix-hash` with `sha1` and `http` with `std` (which build with none);
  its `Cargo.lock` is `test/rust/crates-2026-10-18.lock` (made once from the host cache's index,
  459 packages with their checksums); the registry replaced by a directory source of the lock's
  `.crate` files (the corpus's extractions as links, the others fetched like the corpus's and
  checked by the lock's SHA-256; a `.cargo-checksum.json` each), so no index and none of the host's
  Cargo state. `cargo doc --no-deps` runs rustdoc through a wrapper (`RUSTDOC`), which runs each
  corpus crate's command twice more, its paths in the directory source made the corpus's
  extraction and the mirror (flags, features, build-script cfgs, `OUT_DIR`, dependencies' metadata:
  cargo's). A library's text files (examples its docs `include_str!`: `clap`, `winnow`,
  `annotate-snippets`, `wit-bindgen`) stay the originals in the mirror, as RR2's Markdown. Not
  documented: the two yanked crates (Cargo resolves no `=VERSION` of `chacha20` 0.10.1 and
  `libssh2-sys` 0.3.2), `openssl-sys` (its build script needs an OpenSSL installation) and the
  four that depend on it.

### Choices for the user (RR-P9-RR-P12; open, built as recommended)

- **RR-P9 Namespaces of the new corpora** (SPEC §2.1). (a) As built: `lib`/`main` dropped only as
  `src/`'s roots, `mod` only below them, `src/main.rs` beside a library keeps `main`, `build.rs` is
  `build_script_build`, a nested package under its enclosing crate; (b) a clash resolved by the
  corpus file naming one of the two files' namespace; (c) the crate set's older versions kept, the
  crate's version in its namespace (`rs.syn_2.`). *Recommended: (a)*: unconditional rules, std
  unchanged, 11 clashes gone.
- **RR-P10 The gate** (`bin/gate --full`'s `repr-rust`). (a) As built: std's five crates at every
  level (`--iface --text --pretty`, about 3 minutes), RR4's corpora opt-in, `REPR_RUST_CORPORA=all`
  (about 40 minutes more), and `make repr-rust-all`, at a milestone or after a change to
  repr/rust; (b) all four corpora always; (c) the new corpora at the tree level only (about 12
  minutes). *Recommended: (a).*
- **RR-P11 The pretty layout** (SPEC §9.4, 2). (a) As built: rustc's printer's line structure
  (one item, statement, arm, field per line), lines broken at 100 columns by consistent breaking
  of a delimited group, judged at the tree level; (b) a port of `rustc_ast_pretty`'s `pp.rs`
  (Oppen's algorithm with its boxes), judged against `-Zunpretty=normal` byte for byte.
  *Recommended: (a)* until a consumer needs rustc's exact text: (b) is a larger printer to keep in
  step with rustc.
- **RR-P12 The crate set's interface configuration** (SPEC §11.3). (a) As built: each crate without
  its default features, through Cargo with a pinned lock and a directory source; (b) default
  features, which needs crates the host cache lacks (fetched from crates.io, then pinned in the
  lock): more of each crate documented. *Recommended: (a)* for a corpus reproducible from the
  pinned files alone; (b) when more coverage is wanted.

## Decided (2026-10-18, the user): RR-P9-RR-P12

RR-P9-RR-P12 as built.

## RR5: the behaviour level; rustc's UI suite

SPEC §11.1 (5, the behaviour level), §11.4 (the corpus) and §12.2 ("Later (RR5): what the UI suite
adds") define it; SPEC §12.8 records what the build changes in the spec. Built on 2026-10-18
(branch `repr-rust-rr5`, from main at `f6ca94b2`), on the same rustc, `rustc-dev` and `rust-src`
as RR1-RR4, the host's `cargo` 1.99.1 (`-Zbuild-std`) and `cc` (the programs' linker), rustc's
source tarball and the stage 0 of that commit.

### What was built

| part | file | what |
|---|---|---|
| corpus | `test/rust/corpus-rustc-1.99.1-ui.edn` (made by `bin/repr-rust corpus make-ui`: `test/rust/corpus_make.ae ui-editions`, the helper's dumps, `ui`) | `tests/ui` of `rustc-1.99.1-src.tar.xz` (SHA-256 `6451598a99e77f07571960f6b21d577399d3a30f33e80cbd2e3a4aae6535d265`, rust-lang's own `.sha256`): 19,942 files at the syntax levels, one crate per edition; `:rejected` (1,162 files rustc's parser rejects alone), `:clash` (4); `:programs`, 3,718 run-pass programs (each revision of a test) with their directives; the 574 revisions left out, by reason, in its header |
| command | `bin/repr-rust` (`tarball_fetch`, `corpus make-ui`, `--run`, `--run-only`, `--std`, `run_level`, `mirror`, `native_helpers`, `build_std`, `std_level`), `bin/lib/repr-rust/run-program` (one program: build, run, compare), `arbace.repr.rust` (`run-plan`, `compare-run`), `make repr-rust-behaviour`, `make repr-rust-all` | |
| converter | `arbace/repr/rust/convert.ae`, `full.ae` | what the UI suite adds (below) |
| printer | `arbace/repr/rust/print.ae` | attributes at fixed places (`attrs-moved`, `leading-attrs`), the rest below |
| helper | `tools/rsdump/rsdump.rs` | a guarded string's prefix before edition 2024 (`#"`: `#`, then lexed again, as rustc's lexer does) |
| known differences | `test/rust/roundtrip-rustc-1.99.1-ui-known.edn` (and `-pretty-`, `-text-`), `-ui-run-lines-known.edn`, `-ui-run-pretty-known.edn` | three files nested deeper than the host evaluates; programs that compare their own columns, lines, token spacing or text |
| cases | `bin/lib/repr-rust/test` case 9, `test/rust/sample/behaviour.rs` | the behaviour level on the sample |

### Results

`bin/repr-rust roundtrip --iface --text --pretty --run --std all` (also `make repr-rust-all`), every
level over the five corpora, then the behaviour level and std built from its printed files: in
two runs on this host (64 cores, shared), 21 and 33 minutes (the first lost the crate set and the
UI suite to a stage 0 rebuilt under it, run again).

| corpus | files | tree level (trees and lines) | pretty layout (trees) | text level (byte for byte) | interface level (crates) |
|---|---|---|---|---|---|
| std's five crates, the rest of `library/`, the compiler, the crate set (RR1-RR4) | 13,397 | 13,396 | 13,396 | 13,396 | 511 of 512 |
| rustc's UI suite (`tests/ui`) | 19,942 | 19,939 (2,438,508 spans) | 19,939 | 19,939 (14.9 MB) | none (no library) |

RR1-RR4's numbers are RR4's, span for span and byte for byte. The behaviour level (3,718
programs; a program not judged when its baseline does not build or times out):

| printed side | the same | of them, once the locations are normalized | nondeterministic | differ (all known) | not judged |
|---|---|---|---|---|---|
| mode `:lines` | 3,685 | 10 (columns) | 27 | 5 | 1 |
| mode `:full` | 3,690 | 0 | 27 | 0 | 1 |
| the pretty layout | 3,666 | 274 (lines and columns) | 26 | 25 | 1 |
| std built from its printed files (mode `:lines`), against std built from the originals | 3,683 | 8 (columns) | 25 | 0 | 10 |

The UI suite's levels take: the tree level 70 s (dumps 11, conversion 33, printing 8, rustc's
trees 18), the pretty layout 25 s, the text level 95 s (its conversion 53), the behaviour level
of the three layouts 127 s, std's two builds 48 s each and the programs against them 67 s (and
the tree levels of std's five crates and the rest of `library/`, about 3 minutes, which `--std`
needs printed). The one program no side judges is `process/nofile-limit.rs` (its static link,
`-Ctarget-feature=+crt-static -Crelocation-model=static`, which the host's linker refuses); std's nine more are built with `-C panic=abort`. The scratch's peak: about
8 GB (`.tmp/repr-rust`; the UI suite's dumps 0.2 GB, its mirrors 35,479 links each, a program's
build removed after its run).

`bin/repr-rust test` adds case 9 (`test/rust/sample/behaviour.rs`: its round trip, mode `:full`
byte for byte, then `run-program` on the original and its printed file: the same once its panic's
column is normalized, and not the same raw).

### The corpus (SPEC §11.4)

`tests/ui` holds 21,108 `.rs` files; the corpus is every one the helper dumps without error with
its edition (compiletest's `//@ edition:` for all revisions, the first of a range `2015..2021`,
else its first revision's, else 2015, compiletest's default): 1,162 are left out as `:rejected`
(they test parse errors) and 4 as `:clash` (`trivial-casts.rs` and `trivial_casts.rs`, two
`stability-cfg2` auxiliaries: one namespace each pair). Each file is a crate root of its own,
`:name ui` and `:dir "tests/ui"` (one crate per edition), its namespace `rs.ui.` and its path
(`crate-of` finds a file's crate by its `:files` first: the editions' crates share a directory).
The tarball is fetched from `static.rust-lang.org` (or `REPR_RUST_SRC`) into
`.tmp/repr-rust/src/`, checked by the SHA-256 the corpus file pins, and its `tests/ui` and
`tests/auxiliary` (compiletest's C helper) extracted (14 s, 67 MB).

The programs (`:programs`): each revision of a test outside `auxiliary/` and outside
compiletest's ignored directories (`compiletest-ignore-dir`: a test's modules) whose mode is
`run-pass`, `run-fail` or `run-crash`, with its edition, compile flags (`--cfg REV` first, `-` made
`_`), run flags, `exec-env` and `rustc-env`. Left out, by the directives (574 revisions): an
auxiliary crate (`aux-build`, `aux-crate`, `aux-bin`, `proc-macro`: 411), another target
(`only-*`, 62; `ignore-*` naming the host, 4), what the host lacks (`needs-sanitizer-*` and the
like, 45), `ignore-test` (10), compile flags no single build gives (`--extern`, `-l`, `-Zsanitizer`,
`-Clink-arg`: 6), incremental and compiletest's own tests, channels (`only-nightly`).

### How a program is run (`bin/lib/repr-rust/run-program`)

Each side builds the program from its source root under the same relative path (`file!()` and
the paths panics print are the same): `RUSTC_BOOTSTRAP=1 rustc --edition E FILE -A unused -A
internal_features -Cdebuginfo=0 --remap-path-prefix ROOT=/src -L native=...` and the program's
flags (compiletest's lint flags; the UI suite's programs use unstable features, which
compiletest's stage compiler allows: the confinement of `RUSTC_BOOTSTRAP` of SPEC §10.4 extended
to these builds, RR-P16); compiletest's `rust_test_helpers.c` is built by `cc` into
`librust_test_helpers.a` once. The executables run as `./t` in one directory (argv[0], the current
directory and the executable's path the same), with an environment of `PATH`, `HOME` and the
program's `exec-env`, stdin empty, at most 60 s; a `--test` harness with `--test-threads=1`.
Compared: stdout, stderr, the exit status, after the normalizations compiletest makes too (the
thread ids panics print, `thread 'main' (1234)`, as `($TID)`; a harness's `finished in 0.01s`).
When they differ, the baseline runs twice more: if its runs differ among themselves, or the side's
second run is the baseline's, the program is nondeterministic (counted, not judged); a program
whose baseline does not build or times out is not judged either.

Mode :lines keeps a file's lines, not its columns, and the pretty layout neither: a side of mode
`:lines` whose outputs differ is compared again with the column of every source location in them
(`FILE.rs:L:C`, as panics print them) written `_`, the pretty layout's with the line and column
(`same-cols`, `same-pos`, counted apart: RR-P13). Mode `:full`'s printed files are the originals
byte for byte, so its behaviour is the original's by construction; it is run all the same.

The printed side is a mirror of the source tree (`.tmp/repr-rust/run/CORPUS/LAYOUT/`, 35,479
links), every corpus file a link to its printed file, so a test's out-of-line modules are printed
too, and the files it `include!`s or reads are the originals.

### std built from its printed files (`--std`)

rust-lisp's `std-from-lisp.sh` method: `rust-src`'s `library/` mirrored as links
(`.tmp/repr-rust/std/library`), std built by Cargo from a scratch crate
(`__CARGO_TESTS_ONLY_SRC_ROOT`, `-Zbuild-std=std,panic_unwind,panic_abort,proc_macro,test`,
`--release`, `-Cembed-bitcode=yes` for the programs built with `-C lto`, offline: the library's
vendored crates through a source replacement, their `.cargo-checksum.json` without file sums on
both sides) into a sysroot (`.tmp/repr-rust/std/orig`: the built crates, the host sysroot's other
files linked), then every file of std's five crates and of the rest of `library/` (2,976 files,
the vendored crates' too: none left original) made a link to its printed file of mode `:lines` and
std built again in the same directory (`.tmp/repr-rust/std/printed`: the paths std's panics
print are the same). The UI suite's programs are built from their originals against each sysroot
and compared as above. Not judged: 9 programs built with `-C panic=abort` (Cargo's build of
`panic_abort` keeps the unwind strategy, which rust's own build changes) and the tests that are
modules.

### What the UI suite needed (SPEC §12.2, "Later (RR5)")

The forms needed nothing new for delegation, contracts, unsafe binders, guard patterns or `&pin`
(the syntax RR1-RR4 already wrote: delegation as `(:rust ...)`, SPEC §4.10). What failed at
first (150 of the 19,942 files at the tree level, then 14 more at the text level) and how:

- **Attributes in fixed places** (SPEC §8.2): an attribute before a call's callee, an index, a
  field, a cast or a binary operator's first operand (`#[a] x * 2`), a paren's content
  (`(#[a] || x)()`), a guard, a constant's or static's value, an array type's length, a variant's
  discriminant was dropped by the converter (forms built with `list`, not `lst`, which splices
  attributes) or not printed. The converter splices them now, and the printer prints an attribute
  form before the element after it wherever an operator's elements stand at fixed places
  (`attrs-moved`), skips them in its shape questions (`strip-attrs`), and prints the attributes of
  a statement's leftmost operand before the statement's line, which rustc's statement span begins
  after (`leading-attrs`).
- **Paths**: generic arguments on a pattern's non-final segment need `::` (`Enum::<N>::Foo`, and
  after a qualified self type); the `<` and `>` of generic arguments on later lines than the path
  (`:rs/open`, `:rs/close` on the application); the `>` of a qualified path (`:rs/close`); `::` of
  a global path in a use group; a macro path with generic arguments (`foo::<T>!()`, which rustc
  parses to reject later: `(:turbofish foo! T)`).
- **Lines**: an item's name on a later line than its keyword (the generics' span); a module of
  inner attributes and no item (its `}` at the `inject_use_span`); the `{` of `gen`, `async`,
  `try`, `unsafe` and labeled blocks on a later line (`:rs/brace`); an empty span at the file's
  first byte, rustc's dummy span (N1: the comparison takes `-` for any line).
- **Items and names**: `reuse impl Trait for T { ... }` (the parser's impl of one glob delegation
  at the impl's span) as `(:rust ...)`; a type the parser's recovery made (`impl Trait for .. {}`)
  likewise; `extern crate r#trait as t` (the tree holds the crate's name without its rawness);
  `const async: u32` and `static async: u32` in edition 2015 (constants named `async`, not
  closures); a struct literal named `union` (`((:path union) (:braces))`, as `gen`); a pattern
  named `await` in `for await in` (edition 2015); `async use { }` (no `use` item); `static ||`
  closures (their movability was read from a symbol, not a list); `fn(self)`, `fn(mut self)` in a
  function pointer type; attributes on a binder's parameters (`for<#[cfg(a)] 'a>`); `.. ..`, two
  range tokens the printer glued into `....`.
- **Text level**: `for<>`, an empty binder, which no tree holds (the span's text); `|x: _|`, an
  inferred type written out (its span after the pattern's); a front matter after blank lines or
  with an infostring with hyphens, an indented `---` inside it; files mixing `\r\n` and `\n` line
  ends (`:rs/crlf` the lines that end in `\r\n`); a bare `\r` in a plain comment, written `\r` in
  mode `:lines`' `;` comment; a guarded string prefix before edition 2024 (the helper).
- **Namespaces** (SPEC §2.1): a path segment's characters a name cannot hold made `_` (
  `impl[t]-foreign[local]-for-t.rs`, 32 files; RR-P17).

### Known differences

At the syntax levels three files, each nested deeper than the converter, evaluated by the tools'
host, can recurse (10,000 nested evaluated calls, Compiler's `MAX_DEPTH`: Go's stack overflow is
fatal): `associated-consts/issue-93775.rs` (964 nested generic applications),
`expr/if/expr-stack-overflow.rs` (5,204 `else if`s), `parser/survive-peano-lesson-queue.rs`
(8 MB of extracted code). At the behaviour level, mode `:lines` (5): the columns
`Location::caller()` gives, compared by `call-chain.rs` (two revisions); `stringify!`'s output,
which shows the tokens' spacing (N3), compared by `stringify.rs` and
`syntax-extension-source-utils.rs`; `lexer-crlf-line-endings-string-literal-doc-comment.rs`, which
reads its own text for its `\r\n` line ends. The pretty layout (25): those and the programs that
compare the lines `Location::caller()`, `line!()` and backtraces give, and two that print their
panics' positions without a file name (`-Zlocation-detail=line,column`). Mode `:full` and std
built from its printed files: none.

### Choices for the user (RR-P13-RR-P17; open, built as recommended)

- **RR-P13 The behaviour level's normalizations.** (a) As built: compiletest's (thread ids, a
  harness's time), and the columns (mode `:lines`), the lines and columns (the pretty layout) of
  the source locations in the outputs, applied only when the raw outputs differ and counted apart;
  (b) none but compiletest's: every program whose panics print a location different in the
  layout a known difference (about 10 for `:lines`, 275 for the pretty layout); (c) the behaviour
  level of mode `:full` only. *Recommended: (a).*
- **RR-P14 The gate** (`bin/gate --full`'s `repr-rust`). (a) As built: unchanged by default (std's
  five crates, about 3 minutes); `REPR_RUST_CORPORA=all` adds the UI suite's syntax levels with
  RR4's corpora, and `REPR_RUST_CORPORA='all --run --std'` the behaviour level, as `make
  repr-rust-all`; (b) the behaviour level always (the UI suite's syntax levels and both runs, about
  15 minutes more than std alone). *Recommended: (a)*, the behaviour level at a milestone or after a change to the
  printer.
- **RR-P15 The UI corpus** (SPEC §11.4). (a) As built: every file of `tests/ui` the parser takes
  at the syntax levels, the run-pass programs without auxiliary crates at the behaviour level;
  (b) the programs with auxiliary crates too (411 revisions), their crates built first from their
  originals and printed files (compiletest's `aux-build` rules: crate types, `no-prefer-dynamic`);
  (c) only the run-pass programs at every level. *Recommended: (a)* now, (b) when the behaviour
  level grows (RR6).
- **RR-P16 `RUSTC_BOOTSTRAP=1` for the programs' builds** (SPEC §10.4). (a) As built: the UI
  suite's programs and the std builds with it, as compiletest builds them with its stage
  compiler; (b) only the programs that use no unstable feature (stable rustc), fewer of them.
  *Recommended: (a).*
- **RR-P17 Namespaces of paths with other characters** (SPEC §2.1). (a) As built: every
  character a name cannot hold made `_` (as `.` and `-` were), a clash left out of the corpus
  (`:clash`); (b) the characters escaped (`munge`'s spelling). *Recommended: (a).*

## Decided (2026-10-19, the user): RR-P13-RR-P17

RR-P13-RR-P17 as built.

## RR6: the lowered and code levels; `include!`'s expression files

SPEC §11.1 (3, the lowered level; 4, the code level), §2.5 and RSS6 (the expression files) define
it; SPEC §12.9 records what the build changes in the spec. Built on 2026-10-19 (branch
`repr-rust-rr6`, from main at `a1a50c4c`), on the same rustc, `rustc-dev`, `rust-src` and
`rustc-1.99.1-src.tar.xz` as RR1-RR5, the host's `objcopy` and the stage 0 of that commit (the
worktree's own).

### What was built

| part | file | what |
|---|---|---|
| helper | `tools/rsdump/rsdump.rs` | `rsdump rustc [--hir FILE] [--mir FILE] -- ARGS...`: rustc as a driver (`rustc_driver::run_compiler`), after analysis the crate's HIR and MIR written, then its code generated as ARGS say; `--expr` for `dump`, `tree`, `lines`: the file parsed as one expression |
| command | `bin/repr-rust` (`--code`, `--code-only`, `code_plan`, `code_level`; `edition_plan`'s `E+expr` lines, `run_helper --expr`; `corpus make-ui`'s expression files), `bin/lib/repr-rust/code-unit` (one unit: build, compare), `arbace.repr.rust` (`compare-code`), `make repr-rust-code`, `make repr-rust-all` | |
| converter, printer | `arbace/repr/rust/convert.ae`, `print.ae` | `(rs/file ... :kind :include-expr)` and `(rs/expr e)`; a negation and its literal on two lines stay `(- lit)` |
| corpora | `test/rust/corpus_make.ae` (`ui-expr-candidates`, `ui ROOT DUMPS EXPRS`, the crates' `include-expr-pat`), `corpus-rustc-1.99.1-ui.edn`, `corpus-crates-2026-10-18.edn` | `:include-expr-files`: the UI suite's 6, the crate set's 1; RR1-RR4's library and compiler corpus files made again byte for byte |
| known differences | `test/rust/roundtrip-rustc-1.99.1-ui-code-lines-known.edn`, `-ui-code-pretty-known.edn`, `-compiler-code-pretty-known.edn` | 5, 70 and 42 units, each level with its cause |
| cases | `bin/lib/repr-rust/test` case 10, `test/rust/sample/lowered.rs`, `lowered_table.rs` | |

### Results

`bin/repr-rust roundtrip --text --pretty --code` over std's five crates, the rest of `library/`,
the compiler and the UI suite (the crate set has no unit: below); each unit built from the
originals and from the printed files of the three layouts. A unit is a crate of the corpus with an
interface configuration (`:iface`: its root, edition, `--cfg` flags, environment and externs, an
rlib) or a program of the UI suite (`:programs`, as the behaviour level builds it, one object).

| corpus | units | judged | layout | HIR the same | MIR the same | objects the same (of them: but the bitcode; once the locations' lines are left out) | known |
|---|---|---|---|---|---|---|---|
| std's five crates | 5 | 5 | `:lines`, pretty | 5 | 5 | 5 (2; 0) | 0 |
| | | | `:full` | 5 | 5 | 5 (0; 0) | 0 |
| the rest of `library/` | 46 | 46 | `:lines`, pretty | 46 | 46 | 46 (2; 0) | 0 |
| | | | `:full` | 46 | 46 | 46 | 0 |
| the compiler | 66 | 65 | `:lines` | 65 | 65 | 65 (19; 0) | 0 |
| | | | `:full` | 65 | 65 | 65 | 0 |
| | | | pretty | 23 | 23 | 23 (1; 0) | 42 (32 differ, 10 do not build) |
| the UI suite's programs | 3,718 | 3,715 | `:lines` | 3,711 | 3,710 | 3,711 (0; 14) | 5 |
| | | | `:full` | 3,715 | 3,715 | 3,715 | 0 |
| | | | pretty | 3,657 | 3,645 | 3,654 | 70 |

Not judged: `rustc_codegen_llvm` (its build needs the native `llvm-wrapper` library, which
rust's bootstrap builds with LLVM's headers), and three programs (`simd/shuffle.rs` both
revisions, `simd/intrinsic/inlining-issue67557-ice.rs`) whose MIR, written for every body,
fails rustc's MIR validation (`-Zunpretty=mir` fails the same way; they build without it). The
times on this host (64 cores, shared with another agent's work): std's five crates 140 s (core
and std the longest, about 25 s per build, four builds each), the rest of `library/` 144 s, the
compiler 374 s (eight crates at a time), the UI suite's programs 100 s; with the syntax levels
the corpora need printed first. The gate's step is unchanged (RR-P21). The syntax levels over
RR1-RR5's corpora are unchanged: std's 1,074 files, the rest of `library/` (1,902) and the
compiler (2,167) equal at the tree, pretty and text levels and std's interface level; the UI suite
19,945 of 19,948 (the six expression files added, all equal, the three known as before), and its
behaviour level as RR5's (one program, `threads-sendsync/yield.rs`, differed once in mode
`:lines` while two runs shared the host and was the same in three runs alone: its threads'
interleaving); the crate set below.

### How a unit is built and compared (`bin/lib/repr-rust/code-unit`)

Each side is built by the helper from its source root under the same relative path, with
`RUSTC_BOOTSTRAP=1`, `-Cdebuginfo=0`, the root remapped to `/src`, the unit's arguments, and
`--emit=link` (a library's rlib) or `--emit=obj` (a program's object). The printed side is a
mirror of the source tree, every corpus file but the text files a link to its printed file, as the
behaviour level's (`.tmp/repr-rust/code/CORPUS/LAYOUT/`). Three judges:

- **HIR** (the lowered level): `rustc_hir_pretty::print_crate`, which `-Zunpretty=hir` calls, given
  no source text: `-Zunpretty=hir` interleaves the root file's comments by their positions, and
  mode `:lines` prints no plain comment (core's HIR differs only there: RR-P18). The text compared
  after the positions rustc writes in it (`#[attr = CfgTrace([... span: FILE:L:C: L:C (#0)])]`,
  the RR2 kind) are normalized as the layout keeps them: mode `:full` none; mode `:lines` each
  kept to its start line (`FILE:L:_: _:_`: the lines where spans end are not kept, a coroutine's
  closing brace in core); the pretty layout to its file.
- **MIR** (the code level): `write_mir_pretty`'s text, which `-Zunpretty=mir` writes, normalized
  as the HIR (closures and impls are named by their positions, `{closure@FILE:L:C: L:C}`,
  `<impl at FILE:L:C: L:C>`). Written by the helper's copy of `write_mir_pretty` for two reasons:
  1.99.1's asks `optimized_mir` of core's `#[rustc_comptime]` functions (`intrinsics::needs_drop`),
  which panics, so the helper takes their `mir_for_ctfe`; and the paths are printed in full, not
  trimmed as rustc's own callbacks do, which rustc's check refuses when no diagnostic follows
  (`proc_macro`, `test`).
- **Objects** (the code level): every member of the rlib (its objects, `lib.rmeta-link`) or the
  object, byte for byte; the metadata (`lib.rmeta`, which holds every span and each file's hash)
  only in mode `:full`. The code of mode `:lines` is built with `-Zlocation-detail=file,line` on
  both sides (`Location` constants without their columns), the pretty layout's with
  `-Zlocation-detail=file`. Two differences that are positions are set aside, counted apart
  (RR-P20): an object that differs only in the LLVM bitcode an rlib embeds (`.llvmbc`, compared
  again with `objcopy -R .llvmbc`), where inline assembly's `!srcloc` holds its span's byte
  positions in the session's source map (std and test; `std_detect` and the library corpus's
  `std`; 19 crates of the compiler: of std's LLVM IR one line differs, an `asm!`'s `!srcloc`); and in mode `:lines` objects
  that differ and are the same once both sides are built again with `-Zlocation-detail=file`: a
  location at a block's closing brace (the debug assertions' pointer checks of boxes freed at the
  end of a scope), whose line mode `:lines` does not keep (the printer puts a `}` on its last
  token's line), 14 programs.

The HIR and MIR are written in `after_analysis`, and code generation goes on in the same run: one
build per side and location detail (the baseline twice when the pretty layout is judged, mode
`:lines`' objects a third time when they differ). rustc is deterministic here: the same sources
built twice give the same bytes, the metadata included (mode `:full`'s rlibs are the originals'
byte for byte).

### The known differences

All are positions that reach values, or text the layout respells:

- mode `:lines` (5 programs of the UI suite): `stringify!` (`stringify.rs`,
  `syntax-extension-source-utils.rs`) and `assert!`'s message (`half-open-range-pats-semantics.rs`)
  show the tokens' spacing (N3); `lexer-crlf-line-endings-string-literal-doc-comment.rs` reads its
  own text; `nested_uneval_unification-2.rs`'s MIR prints an unevaluated constant by its source
  snippet (`{{ N }}`, printed `{ { N } }`). The first four are the behaviour level's known
  differences too.
- the pretty layout (70 programs, 42 crates of the compiler): the test harness's descriptors
  (each `#[test]`'s `start_line`, `start_col`: 38 programs), `line!()` and `column!()` values (15),
  `dbg!`'s `[file:line:col]` (4), unevaluated constants' snippets (9, the printer's line breaks
  inside them), the four of mode `:lines`; in the compiler, `tracing`'s events, which record their
  `line!()` and `file:line` (32 crates), and `rustc_macros`' `derive(Diagnostic)`, which reads
  the columns of a message's string literal over lines and refuses the pretty layout's
  indentation (10 crates do not build).

### The crate set

The crate set's crates are built by Cargo (their build scripts, features and dependencies: RR4's
interface level runs Cargo's rustdoc commands through a wrapper); `code_plan` builds a corpus's
units from its `:iface` roots and externs, so the crate set has none (RR-P21). Its syntax levels
with the expression file (`askama`'s `benches/strings.inc`), in this build: 8,255 files, 8,254
equal at the tree, pretty and text levels (the one known since RR4), 394 of 395 crates at the
interface level (`nom`, known), 26 minutes with std's five crates' levels on the shared host.

### The expression files of `include!` (SPEC RSS6)

`include!` in an expression's place (`ExpandInclude::make_expr`, also a statement's place) parses
the file with `StripTokens::Nothing` and `parse_expr`, and lints a file not ended by the
expression. The helper's `--expr` gives rustc an empty crate root (`Config::input` an empty
string), then parses the file so with the session's parser and dumps the `Expr`; its lexer's
tokens (`--full`) keep a `#!` line and `---` fences as tokens. The converter writes `(rs/file
... :kind :include-expr)`, no `:shebang` or `:frontmatter`, and `(rs/expr e)`; the printer prints
the expression at the form's line. Which files are expression files is the corpus's
(`:include-expr-files`, in `:files`): for the UI suite, the files the helper rejects as items, or
not `.rs`, that an `include!` call of the suite names (its literal, over lines too, or its file
name on the call's line: `include!(concat!(..))`) and the helper parses as one expression, with
the edition of the first test that names it: `frontmatter/auxiliary/expr.rs` (`---\n-\n---\n1`,
seven negations), `macros/auxiliary/macro-comma-support.rs`, `macro-include-items-expr.rs`,
`include-single-expr-helper-1.rs`, `parser/issues/auxiliary/issue-21146-inc.rs` and
`macros/syntax-extension-source-utils-files/includeme.fragment` (1,157 files rejected, 1,162
before); for the crate sets, an `include!("...")` after `=`, `(` or `,`, the named file in the
package (`askama`'s `benches/strings.inc`). `expr.rs` needed one converter change: a negation
whose literal is on a later line is no negative literal (`(- 1)` with the literal's line).

### Checks and how to reproduce

`bin/repr-rust roundtrip --text --pretty --code [CORPUS... | all]` (`--code-only` with the
printed files already there; `make repr-rust-code` for std's five crates), `bin/repr-rust test`
(case 10), `bin/repr-rust corpus make-ui` (the UI corpus with its expression files, byte for byte
as committed). The scratch's peak: about 8.5 GB (`.tmp/repr-rust`; the UI suite's dumps and
mirrors, the crate set's extraction; a unit's builds removed after their comparison).

### Choices for the user (RR-P18-RR-P22; open, built as recommended)

- **RR-P18 The lowered level's text.** (a) As built: the helper's HIR, `rustc_hir_pretty`'s text
  without the root file's comments, in the run that builds the code; (b) rustc's `-Zunpretty=hir`
  as it is, a separate run per crate and side, its comments removed by a normalization (they are
  interleaved by position, trailing ones inside lines); (c) `-Zunpretty=hir-tree` (HIR's `Debug`,
  every span in it, normalized). *Recommended: (a)*: rustc's own printer, no text normalization
  but positions, one build for three judges.
- **RR-P19 The MIR.** (a) As built: `write_mir_pretty`'s text by the helper (a comptime
  function's body from `mir_for_ctfe`, paths in full); (b) `-Zdump-mir=PreCodegen`, one file per
  function as codegen asks them (no ICE on the three programs; positions in comments, many files);
  (c) objects only. *Recommended: (a)*, the three programs not judged.
- **RR-P20 Objects and positions.** (a) As built: every member but the metadata byte for byte,
  `-Zlocation-detail` as the layout keeps positions, the bitcode's `!srcloc` and mode `:lines`'
  closing braces set aside only when they alone differ, counted apart; (b) both counted as known
  differences, unit by unit (21 crates, 14 programs); (c) mode `:lines` extended to keep a block's
  closing brace's line (`:rs/close` on a body whose `}` stands on a later line than its last
  token: most blocks), its objects then equal at `file,line`. *Recommended: (a)*: (c) changes
  SPEC §9.1's forms for most blocks of every file, for a check the rebuild makes.
- **RR-P21 The corpora and the gate.** (a) As built: `--code` opt-in, over the library corpora's
  crates with an interface configuration and the UI suite's programs; `REPR_RUST_CORPORA='all
  --code'` (about 13 minutes more), `make repr-rust-code` (std's five, about 2.5 minutes); the
  crate set not built; (b) the crate set too, through a `RUSTC_WRAPPER` as its interface level's
  rustdoc wrapper (Cargo builds every crate and its dependencies, the wrapper builds each corpus
  crate again on both sides); (c) std's five crates' code levels in the gate's default step
  (about 2.5 minutes more). *Recommended: (a)*, (b) when a consumer of the crate set's code needs
  it.
- **RR-P22 The expression files.** (a) As built: found by `corpus_make` (the UI suite's rejected
  or non-`.rs` files an `include!` names and the helper parses as an expression; the crate set's
  `include!` after `=`, `(`, `,`), non-`.rs` files included, `(rs/expr e)`; (b) `.rs` files only;
  (c) found by expansion (the helper records the files `include!` loads in an expression's place,
  which needs each crate expanded). *Recommended: (a).*

## RCD1: the deep files, rustc's ensure_sufficient_stack (2026-11-17, round 52)

The read and print cells' one deferred class, `:converter-depth` (3 files of the UI suite: `associated-consts/issue-93775.rs`,
964 nested generic applications; `expr/if/expr-stack-overflow.rs`, 5,204 `else if`s; `parser/survive-peano-lesson-queue.rs`, 8 MB),
had moved: with the native reader the round trip's default (rust-90), the first stop was the native parser, not the converter
(a synthetic file of 964 nested `S<...>`: "native reader failed: java.lang.StackOverflowError"). The evaluator stops at about
10,000 nested evaluated calls a thread (Compiler's `Evaluator/MAX_DEPTH`, J2G-SPEC §10.5); rustc survives these files by
`ensure_sufficient_stack` (rustc_data_structures' stack.rs over stacker's `maybe_grow`), a fresh stack segment when less than a
red zone is left.

### What was built

- `arbace.repr.rust.stack` (`arbace/repr/rust/stack.ae`, Arbace's own): `ensure-sufficient-stack`, a macro that reads the
  thread's evaluated depth (`(.-depth (Compiler$Evaluator/state))`, one field) and, past `red-zone` (7,000), runs its body on a
  new thread (depth 0, a goroutine stack of its own), the caller's bindings conveyed (`bound-fn*`), its value returned or its
  throwable thrown again (the same object: the parser's `identical? perr` holds). Nothing sets a dynamic var inside the
  wrapped bodies, and the parser's state `P` is a mutable object handed across the join.
- Wrapped, at the recursions' hubs: the parser's `parse-ty-common`, `parse-expr-assoc-after-attrs`, `parse-expr-prefix`,
  `parse-block-common`, `parse-pat-with-range-pat`, `parse-item-common` and `parse-expr-else`'s `if` (where rustc itself wraps);
  the native dump's `out`, `tree-at` and `facts`; the tree texts' compounds; the converter's `collect-starts`, `tt-form`,
  `ty-form`, `pat-form`, `expr-form`, `item-forms`, `stmts-forms`, `generic-args`; the printer's `print-expr-raw*`,
  `print-pat-raw`, `print-ty-raw`, `print-item`, `internalize`, `strip-positions`.
- The round trip's tree texts with `--depths` (`arbace.repr.rust.native tree --depths`, `bin/repr-rust`'s `run_trees` for the
  native reader): each line's indentation written as its depth in decimal, the same text (N spaces as the number N; a line's
  content opens a compound, never a digit). rsdump tree's indentation is quadratic in the nesting: 56 MB of text for 964
  nested types, about 1 GB for 5,204 `else if`s (a 2 GB process, stopped); with depths 0.2 MB and 3 MB. `native-check --trees`
  (the native texts against the helper's, byte for byte) keeps rsdump's format.

### Checks (light, one file a process)

Synthetic files of each shape (`.tmp/deep/` in the worktree), read natively, printed in mode `:lines` and the pretty layout,
the trees and lines of the original and the printed files compared (`--depths`): 964 nested `S<...>` (and the issue's shape:
`type Nested = S<S<...Z>>` 1,000 deep with `Nested::NUM`), 5,204 `else if`s, 3,000 nested parentheses and unary minuses,
3,000 nested blocks, 3,000 nested tuple patterns, 3,000 nested token-tree brackets in a macro call, 800 nested modules,
5,000 `+` terms: every one equal (trees, lines; the pretty layout's trees); the 964 and the 5,204 also in mode `:full`, printed
back byte for byte. Each process 0.8-1.3 GB. std's `core/src/{option,hint,cell}.rs` and `alloc/src/rc.rs` round trip
(`--text --pretty`) equal, the edit controls 7 of 7 failing their judges as they must.

Not run here: the three files themselves (the UI tarball is not on the host). The known files keep them until the day's run
confirms (DECISION RCD1 below); `parser/survive-peano-lesson-queue.rs`'s shape is unknown here (its depth decides how many
threads stand at once).

### Decided (taken overnight, round 52)

- **RCD1 The deep files.** (a) **As built: rustc's own remedy, the stack grown by a thread at the recursions' hubs, the round
  trip's tree texts with depths**; (b) the evaluator's `MAX_DEPTH` raised (the runtime's key, every build, and Go's 1 GB stack
  the limit still); (c) repr/rust embedded and compiled (out of the crops' paths, every key). *Recommended: (a)*, light and
  local to the crop. The known files keep the three entries until `bin/repr-rust roundtrip --text --pretty --only-list LIST
  rustc-1.99.1-ui` reports them FIXED; then each FIXED entry is removed from the tree, text and pretty known files.

## The files rustc rejects; the deep files confirmed (2026-11-22, branch `misc-tails-1122`)

The read and print cells' last four non-passes (each cell 1 by design, 3 deferred):

- **`:converter-depth` (3, deferred): confirmed fixed.** RCD1 (a)'s `ensure-sufficient-stack` had been checked on synthetic files of
  each shape only (the UI tarball was not on the host). With the tarball fetched by its pin, `bin/repr-rust roundtrip --text --only`
  on `associated-consts/issue-93775.rs`, `expr/if/expr-stack-overflow.rs` and `parser/survive-peano-lesson-queue.rs` (8 MB) with the
  UI corpus's control pair: the tree level, the text level (byte for byte, 8,122,992 bytes for the peano file) and mode `:full`'s
  trees all FIXED, then `--pretty-only` 5 of 5 equal; each process under 8 GB of address space. The entries left the tree, text and
  pretty known files.
- **`:parser-rejects` (1, by design): passes by its own verdict.** erased-serde 0.4.10's `src/features_check/error.rs` is one string
  literal that `features_check/mod.rs` declares as a module when the feature alloc is not chosen, so that the crate's build fails with
  rustc's message. rustc 1.99.1's parser (the helper, `bin/repr-rust dump --reader helper`) rejects it: `expected item, found
  "..."` at 1:1-1:82; the native reader rejects it with the same message and span (its dump's `rsdump/error` and `rsdump/diagnostic`).
  Such files are listed with rustc's recorded diagnostic in `test/rust/roundtrip-rejects.edn`; `arbace.repr.rust`'s `compare` and
  `compare-text` (`--rejects`, given by `bin/repr-rust` at every level) pass a listed file when the reader's rejection (the forms
  report's error and, new, its `:diagnostic`, carried from the converter's ex-data) and at the tree levels the original's tree text
  are that rejection, and fail it otherwise; each such pass is judged again against the entry with its message changed, which must
  fail (`control rejects/FILE fails as it must`). Under `REPR_RUST_READER=helper` the helper's dump says only "rustc's parser failed",
  so the file is judged `:rejection-differs` there (the helper is the oracle's reader, not the round trip's default).
- Beside: `--pretty --only` printed nothing (the print's `--only` matched forms files by the corpus's file names): `pretty_level` now
  selects the forms report's `:out` of each named file. The UI corpus's negative control named two files of the corpus's `:rejected`
  (never in a run, so always left): now `parser/as-precedence.rs` against `parser/associated-path-shl.rs`, which fails as it must.

## The pinned rustc (RIND11 (a), 2026-11-18, round 54; branch `n-rind11`)

Alpine's apk moved the host to rustc 1.100.0 on 2026-11-15, but `tools/rsdump/RUSTC_VERSION` pins 1.99.1, so `bin/gate --pins`,
the helper-based tools and the oracle tier's five `:rustc` steps failed (doc/rust/FRONTEND-SURVEY.md, "The host's rustc 1.100.0").
The user chose RIND11 (a): the pinned toolchain held outside apk.

- **The apks**, pinned by SHA-256 in `tools/rsdump/rustc-apks.sha256` (the format of `apks.sha256`): `rust-1.99.1-r0` (rustc,
  rustdoc, the std libraries, `librustc_driver-61690d3e4c729118.so`), `cargo-1.99.1-r0`, and the LLVM it was built with:
  `rustc -vV` of the tree says `LLVM version: 23.1.3`, so `llvm23-libs-23.1.3-r0` (`libLLVM.so.23.1`) and `scudo-malloc-23.1.3-r0`
  (`libscudo.so`, which rustc and cargo link). rustc-dev and rust-src stay in `apks.sha256`; the fetched ones matched its pins.
  Each signed by Alpine's key (`apk verify`, no install). dl-cdn's edge has dropped them; the lagging official mirrors keep them
  (`http://mirror.mobinhost.com/alpine/edge/main/x86_64`: rust, rustc-dev, rust-src; `https://mirror.latigo.net/alpine/edge/main/x86_64`,
  which keeps old files: cargo, llvm23-libs, scudo-malloc, and rust again with the same digest).
- **The tree**: the four apks extracted into one root, the main checkout's `.tmp/rust-1.99.1/root` (shared by the worktrees;
  `ARBACE_RUSTC_HOME` names another, `ARBACE_RUSTC_APKS` another apks directory). rustc, rustdoc and cargo find
  `librustc_driver`, `libLLVM.so.23.1` and `libscudo.so` through their own `RUNPATH` (`$ORIGIN/../lib`; musl's loader searches
  the needing chain's paths), so no `LD_LIBRARY_PATH` and the host's LLVM 23.1.5 tools are untouched. The rest is the host's
  (musl, libstdc++, libgcc, zlib, zstd, libffi, libxml2, liblzma, curl, OpenSSL, sqlite, libssh2; gcc as the linker).
- **The mechanism**, `bin/lib/repr-rust/rustc-pin.bash` (a crop library: in no key): `rustc_pin_path` puts the tree's `usr/bin`
  first on PATH when its rustc is at the pin, and exports `ARBACE_RUSTC`: that rustc, else the PATH's when it is at the pin, else
  `rustc-not-at-the-pin`, a name no command has. Sourced by `bin/repr-rust`, `bin/rust-front`, `bin/rust-unicode`, `bin/rsi`,
  `bin/llvmi` and `bin/gate`; the `:rustc` recipe of `test/gate/steps.edn`'s `:host-ids` names `${ARBACE_RUSTC:-...}`, so a rustc
  of another version is the host absent (no key, no run, no failure). `bin/repr-rust rustc fetch` (the main checkout only: from
  `ARBACE_RUSTC_MIRRORS`, Alpine's mirrors, each file by its digest, never another version), `take` (checked and extracted,
  `root.extracted` the pin file's digest), `which`. `bin/repr-rust pins check` checks the four apks and the tree's marker too, and
  says "absent" in place of failing when no rustc is at the pin. The rustc-dev and rust-src apks are taken from the pinned
  directory when `.tmp/repr-rust/apks` lacks them (no `apk fetch`, which would give 1.100's).
- **Checks** (2026-11-18): `bin/repr-rust pins check` held (408 pinned files, the UI tarball not fetched) and absent with
  `ARBACE_RUSTC_HOME` elsewhere (exit 0); `bin/repr-rust helper` built against the pinned rustc-dev (18 s, 0.7 GB; `RUNPATH` the
  tree's `usr/lib`, the driver and libLLVM 23.1.3 from it); `bin/repr-rust test --samples` passed (1 min 14 s, 0.6 GB); `bin/gate
  --pins`: rust's pin held (the haskell and oracle-packs pins fail as before, unrelated).

## C3 on the main host: no mono fact from the record for the six (2026-11-30, branch `rust-host-1129`)

The Mac's coordinator offered the host part 1 of queue 600's answer (2026-11-29 20:10 UTC): C3 of 542/558, no mono fact from the
record, measured by rsi-build's batch.log. Base `mac/600-rust-l2-whole-closure` f74bd303c, worktree `.tmp/worktrees/rust-host-1129`.

**Where C3 stood.** The task's list (core's macro-made atomic and accumulate methods, locs, hashbrown's identity before round 2,
RFP48/RFP49's rest, try_process's bounds, opaque returns) is 542's of 2026-11-23: 558 (462 -> 9) and 565 (9 -> 0, the Mac's rsi20)
made them native. The host's last measure (rust-l1-1124, 2026-11-24; `test/rust/eval-inputs-linux-amd64.edn`) had C3 own on five,
vectors taking 16 facts from the record: 8 callees and 8 fn-symbols, all `core::core_simd::swizzle::{impl#1}::resize::<N>` (for
`Mask<i8, 16>` and `Mask<i32, 4>`, called by `Mask::to_bitmask`, core_simd/masks.rs:314), "attributes are not in core's sources
(a macro-made item)".

**Cause.** `Mask::resize` is hand-written (core_simd/swizzle.rs:642), not macro-made. mono's `ext-attrs` finds an impl's method in
the sources by its index among the file's impls when the impl's header names (`src-header-names`: each path's last segment, so
`Mask<T, N>` gives Mask, T, N) equal the interface's (`si-header-names`); the latter counted a type parameter `(param I "T")` but
not a const parameter `(cparam I "N")` (#{"Mask" "T"}), so no impl with a const parameter in its header ever fit, and its method
fell to RF13's once-named fallback, which fails for a name two impls of the file share (Simd's and Mask's `resize`). The Mac's
rsi20 had 0 because its core-attrs cache (`*macro-attrs*`) happened to hold the path.

**Fix** (5c3269c07, mono.ae `si-header-names`): a const parameter's name counts as a type parameter's. Over std-iface-native's
1,515 methods of `core`/`alloc`/`std` impls with a const parameter in their header, ext-attrs knows 228 before and 396 after; the
168 that changed were all unknown before (no known answer moved; the most in core_simd's swizzle, masks and cmp, core::array, slice
iterators). 1,119 stay unknown (macro-made impls and the like); none is called by the six.

**Measure** (rsi-build at this head, `RF_FACT_TRACE=1 RF_NATIVE_IFACE=1 RF_NATIVE_NAMES=np5 RF_EXTRA_IFACE=core whole pass:core
native-iface:hashbrown:libc:unwind RF_DROP_GLUE=1 RF11_BATCH=1 rsi-build --native-core`, under the big lock; vectors 41 min, the
five 68 min, peak 3.6 GB): `fact-refused` lines **16 -> 0** (vectors 0, intrinsics 0, panics 0, std 0, threads 0, unwind 0); every
`build-run: NAME: facts native` count full (vectors callees 1611/1611, fn-symbols 902/902; std callees 1975/1975, layouts
4691/4691, locs 2002/2002; threads callees 1451/1451, layouts 6189/6189); 6 of 6 own in front.tsv, 0 stub calls. The case-inputs
writer's C3 rule (`arbace.rust.check`: own when every `a/b` of the why is full) gives C3 own on all six.

Inputs, made at this head on the host: the 542 caches (queue assets `542-c6-caches.tar.xz`, `542-rust-inputs.tar.xz`, paths
rewritten) for core's whole pass, alloc's and std's passes, std's deps and np5's names; `std-iface-native` assembled from them
(core 27,199 equal / 164 differ / 135 missing, rust-l1's figures; alloc and std all equal); the exports re-made: `core-export --rsi`
(511 bodies, 16 min), `--rsi-outside` with 565's regex (404, 39 min), `lib-export --rsi std` (64), the two CTFE keys (2); core-attrs
rebuilt by rsi-build (its key holds mono.ae).

**The six run** (the C1-C7 table's cases): std's IR at the pin from the queue asset `542-std-sgn-ir.tar.xz` (all 120 units equal
to test/rust/runtime/ir.sha256; the main checkout's `.tmp/rsi/std` holds the pre-re-pin 110), `bin/rsi runtime-ci` (104 units
lowered, 0 refused; 65 min at 4 jobs), then `RSI_FRONT_DIR=<the build's six> bin/rsi check --record --front own --corpus samples`
under the big lock (14 min): **6 of 6 pass**, the std-vs-panics control differs; test/rust/check-linux-amd64.edn unchanged. The
case inputs (test/rust/eval-inputs-linux-amd64.edn, rewritten by the run): C3 own on all six (vectors' row was "the record
rust-front-rsi's facts where mono's are refused (callees 1592/1600, fn-symbols 884/892)"); C1, C4, C5, C7 own as before; C2 still
the pack's (133 to 1,940 of std's instances' bodies rustc's) and C6 std's IR, so 0 of 6 cases own in all seven and Rust's
independence stays 80. `bin/crops-score --judge --strict` 0 problems, `bin/records-check` 9 pairs 0 problems. The AOT inputs
(test/rust/aot-inputs-linux-amd64.edn) were not re-recorded (`check --aot --record` not run: targeted runs only); its vectors row
still names the 16.

What is left of C3: nothing for the six. Beyond them, 1,119 methods of const-parameter impls still have no attributes from the
sources (macro-made impls); a case that calls one would refuse its facts again.

## H1: the host's synthetic own runs (2026-12-02, branch `rust-host-1202`)

Queue 600's part H1 (the Mac's coordinator, 2026-12-02 07:15 UTC): synthetic drops.rs, generics.rs and rc-refcell.rs exited 101
when built own (the host's regression run at bf9a76302, 63 of 67). Base `600-rust-l2-whole-closure` 258e082be, worktree
`.tmp/worktrees/rust-600r-1201`; scratch, scripts and logs in its `.tmp/h1/`.

**Bisecting by unit.** `.tmp/h1/splice.py OURS.ll RUSTC.ll NAMES OUT.ll` puts rustc's definitions of the named functions (from
the synthetic pack's x.ll) into our codegen unit, with the constants, declarations and types they need (rustc's private globals
renamed), and `probe.sh` runs the result through `bin/rsi check --front own` (RSI_FRONT_DIR, one program); `bisect.sh` probes K
chunks in parallel, each with every differing function rustc's but the chunk's (`llcmp.py` lists the functions whose normalized
bodies differ). A full splice passes and the pristine x.ll passes, so the harness judges as the check does.

**generics.rs** (the 600r head's IR, `.tmp/rust-front/rsi-600r-synthetic`): 414 functions differ; two rounds of 8 probes (about 6
minutes each) leave `<[String]>::last`: its `if let [.., last] = self` is `&(*_1)[-1 of 1]` (ConstantIndex from the end), which
our codegen wrote `getelementptr String, ptr %self, i64 -1` (the array layout's count, 0, minus 1) where rustc writes `len - 1`,
so `peek()` read the String before the buffer (`Some("` then `end byte index 0 is out of bounds for string of length
175921860444163`). Already fixed on the line by 600c's 644783cb0 (codegen.ae: an SSA fat pointer's length for a constant index
from the end; merged at slice 16, not in the 600r branch that ran it). At 258e082be generics.rs passes own, with or without the
glue below. No commit.

**drops.rs and rc-refcell.rs**: the 600r analysis's "cause 2". `bin/rsi check --front own` builds by rsi-build's defaults, where
RF_DROP_GLUE was unset and every drop of the program's own and the native library bodies was a plain branch: a `RefMut` never
released, `RefCell already borrowed` (drops.rs:34, rc-refcell.rs:18), status 101. With RF_DROP_GLUE=1 both pass (the rsi check's
own build, and the record's configuration: RF_NATIVE_IFACE, RF_NATIVE_NAMES, RF_EXTRA_IFACE, `--native-core`, all four pass).
The reason it was off, unwind.rs's native-std run faulting at its second catch_unwind, was drop_glue::<dyn Any + Send> calling
itself, fixed by rust-c6-1120's virtual drop. **Fix** (bd47a6265, build_run.ae): `drop-glue-on?`, the glue by default,
RF_DROP_GLUE=0 off; pack-compare's `*drop-glue-at-run?*` follows it. The 600r note that the default alone "turns std.rs's wrong
output into two undefined functions" holds for the IR: under the helper's interface std.rs's `drop_glue::<SplitWhitespace>`
stays undecided (a `<IsWhitespace as Pattern>::Searcher` projection; RF_EXTRA_IFACE alone does not decide it, RF_NATIVE_IFACE
does), rsi's lowering refuses the unknown global, and the check takes the pack's IR for std.rs, which passes.

**errors.rs** passes own at 258e082be (600r's 2891c5fea, merged): status 0, rustc's 738 bytes, with and without the glue.

**essential-known.txt** (ebf2fc423): `bin/rust-front essential` failed at the base on two summary lines alone, the passes 600c's
6bf21c7c6 added (RemoveUninitDrops and SimplifyCfg-remove-false-edges run only for a body marked :uninit-drops, none of the
essential programs': 0 of 0); the same with RF_DROP_GLUE=0. Re-recorded with `--record`.

**Measure** (bd47a6265, `bin/rsi check --front own`, rsi-build's defaults, no RSI_FRONT_DIR; run as five checks at once, samples
and the synthetic corpus in four `--only` parts of 17, 17, 17 and 16, RSI_JOBS=2, about 34 minutes, peak 6.4 GB a check):

| | pass | own (front.tsv) | was (11-30, bf9a76302) |
|---|---|---|---|
| synthetic | **67 of 67** | 66 (panic-assert-eq.rs: assert_failed::<i64, i64> not collected, as at 11-30 and with RF_DROP_GLUE=0) | 63 of 67 pass, 66 own |
| samples | **6 of 6** | 4 (std.rs: the SplitWhitespace glue above; threads.rs: a thread-local static without its symbol, as at 11-30 and with RF_DROP_GLUE=0) | 4 of 6 pass, 5 own |

The four controls differ (std-vs-panics, synthetic-ints, -panic, -status). `bin/rust-front essential` passes (after ebf2fc423),
`bin/rust-front core-essential` passes. Not run: the record (`--record`), the AOT level, the UI programs, the gate.

Left: std.rs own under the plain configuration needs `needs_drop` of SplitWhitespace decided under the helper's interface (or the
native interface by default); threads.rs's thread-local static symbol and panic-assert-eq.rs's uncollected `assert_failed` are
older and untouched.

## H2: the host's own-build gaps (2026-12-02, branch `rust-host-1202b`)

Queue 600's part H2 (the Mac's coordinator, after H1): three cases that `bin/rsi check --front own` builds from the pack under
rsi-build's defaults (the helper's std-iface.edn, no `--native-core`, the glue on since H1's bd47a6265). Base H1's 1068c4e20;
worktree `.tmp/worktrees/rust-600r-1201`, scratch and logs in its `.tmp/h2/` (`rb.sh` one rsi-build, `probe.sh`/`probe-sym.ae` a
mono question inside one program's build-program, `m.sh` the measure).

**panic-assert-eq.rs** ("a local instance not collected", `assert_failed::<i32, i32>`). `core::panicking::assert_failed` is
`#[inline(never)]`, so rustc takes std's instance even without share-generics (Instance::upstream_monomorphization; std's IR
defines `_RINvNtCsl10jNU3mE6R_4core9panicking13assert_failedllECsddYV2PBJW9h_3std`, the record's callee). Mono named it the
program's instance and nothing collected it: the program's build bound no `*upstream-defs*` (lib-unit alone did, 600e), and
upstream-symbol tried only core and alloc with the program's crate identity left in `*local*`. Fix: 6fec04fd1 (mono.ae: for a
program, every crate of `*crates*`, each written as its own unit writes it, the lowest StableCrateId among the exporters, as
upstream_monomorphizations_provider; lib-unit's path unchanged) and 0599ddd17 (build_run.ae binds `RF_UPSTREAM_DEFS`; rsi-build
makes it from the std IR the program links, RSI_STD_DIR's or the pinned build's, every define outside internal and private
linkage, as LIB_UNIT_UPSTREAM_DEFS; `none`: off). The unit declares std's symbol and passes the check.

**std.rs** (`drop_glue::<SplitWhitespace>`, an unknown global at rsi's lowering). `RF_DROP_GLUE_TRACE=1` named the assumption:
`<MultiCharEqPattern<IsWhitespace> as Pattern>::Searcher` (CharPredicateSearcher's field) did not normalize, so needs_drop took
it as needing drop. The helper's interface has IsWhitespace's Fn impls and Pattern's blanket impl but not core's crate-private
`MultiCharEq` trait, its impls or `MultiCharEqSearcher`; the native interface (`std-iface-native.edn`) has them. Next came
`drop_glue::<hash_map::Iter<u32, u32>>` (hashbrown's `map::Iter` unknown), which std/deps' hashbrown pass gives.

**threads.rs** (codegen: "a thread-local static without its symbol"). The tlsref without a symbol is in std's body
`{impl#0}::with::CONTEXT::{constant#0}::{closure#0}` (mpmc's Context::with). Its DefId path is right, but v0 of `{impl#0}` needs
the inherent impl's self type, and the helper's interface has no `impl Context` (v0: "the type [:err]"). With the native
interface's impl, std-static-symbol gives rustc's `_RNvNCNKNvNvMNtNtNtCsddYV2PBJW9h_3std4sync4mpmc7contextNtBa_7Context4with7CONTEXT0023___RUST_STD_INTERNAL_VAL`
(checked against the samples pack's x.ll).

Both have one cause: with-extra-iface already merged RF_EXTRA_IFACE's facts where the interface has none, but native-run called
it only with native bodies (RF_CORE_NATIVE). That is why H1's RF_EXTRA_IFACE alone decided nothing. **Fix** c2bf65693 (build_run.ae
and bin/rust-front): native-run merges them whenever RF_EXTRA_IFACE names files. rsi-build's default RF_EXTRA_IFACE, when unset
and RF_NATIVE_IFACE is not 1, is `$work/std-iface-native.edn` when present, with std/deps' hashbrown, libc and unwind passes (as
lib-unit's and the 11-29 record's), and inputs.tsv's C4 words say so (still not own). Considered: RF_NATIVE_IFACE=1 by default, a
wider switch (the crates' identities and names too) than the missing facts; core-whole-iface.edn alone, which has MultiCharEq but
not std's private impls. In a checkout without std-iface-native.edn nothing changes.

**Not fixed: threads.rs is still the pack's.** It now gets through codegen and the lowering (tlsrefs 4/4, layouts 6,174 of 6,174),
and stops at three of its own bodies (main, `main::{closure#0}::{closure#0}`, `main::{closure#11}`). Each takes the record's body
because a promoted `&LOCAL` / `&NOISY` (thread_local!'s `const LOCAL: LocalKey<..>`, `(unevaluated "6" [] nil)`) is not evaluated.
Beside it, both thread-locals' initializers are refused (tls-inits 0/2: CTFE's call of `LazyStorage::<..>::new`, which needs
an exported body, none under the plain configuration). These are the program's constants' CTFE, not the static's symbol, so I
stopped at the diagnosis (`RF_PROMOTED_TRACE=1`, `.tmp/h2/rb-thr3/threads/build-run.log`).

**Measure** (c2bf65693, `bin/rsi check --front own`, rsi-build's defaults, no RSI_FRONT_DIR, no --record; five checks at once as
H1's: samples, and synthetic in H1's four `--only` parts; RSI_JOBS=2, 28 to 38 minutes, peak 6.4 GB a check):

| | pass | own (front.tsv) | H1 (bd47a6265) |
|---|---|---|---|
| synthetic | **67 of 67** | **67** | 67 of 67, own 66 (panic-assert-eq.rs) |
| samples | **6 of 6** | **5** (threads.rs above) | 6 of 6, own 4 (std.rs, threads.rs) |

The four controls differ (std-vs-panics in samples, synthetic-ints, -panic and -status each in one part).
`bin/rust-front essential` passes (its summary equals essential-known.txt, 3 min 41 s, 2.1 GB) and `bin/rust-front
core-essential` passes (566 equal, 1 equal-alloc-ids, its known summary, 4 min 50 s, 2.5 GB).
Not run: the record, the AOT level, the UI programs, the gate, the record's configuration (600r-1).

## H3: the UI suite's run-pass programs, own (2026-12-02, branch `rust-host-1202c`)

Queue 600's part H3 (the Mac's coordinator, after H2): `bin/rsi check --front own` over the UI suite's run-pass programs
(RR5's corpus), no `--record`, the failures by class. Base da3d73f32 (H2's 3828c05a4 merged with slice 21's 04aa75d83);
worktree `.tmp/worktrees/rust-600r-1201`, scripts, lists and logs in its `.tmp/h3/` (`rb.sh` one rsi-build part, `c.sh` one
check part, `front-base.tsv`, `front-probe.tsv`, `joined.tsv` each program's IR source and result).

**What the corpus is here.** The UI corpus's IR pin, `test/rust/ir/ui.sha256`, holds the every-40th sample of `bin/rsi list
--set all` (93 programs, made by `bin/rsi ir-pack --corpus ui --sample 40`): 87 run-pass, 3 run-fail, 3 run-crash. The whole
corpus's 3,432 run-pass programs have no IR pack, no recorded run in ref-rustc-1.99.1.edn (345 UI programs) and no front
record, so H3 is the pinned sample's 87 run-pass programs; 76 of them have no compile flags (rsi's front kind takes none).

**What the run needed first** (none of it on the host before; nothing committed):
- the UI sources (`bin/repr-rust corpus fetch rustc-1.99.1-ui`, 28 s);
- the UI pack, made again by `bin/rsi ir-pack --corpus ui --sample 40` (RSI_STD_DIR the main checkout's std build, 22 s):
  92 of 93 programs byte for byte the pin; `issue-64655-extern-rust-must-allow-unwind.rs#thin0`'s x.ll differs (a `-C lto=thin`
  revision with compile flags, so never own); the pin was left rewritten in the worktree during the run and restored after;
- the front records of the 76 (`bin/rust-front records make rsi` with `RF_RSI_UI=h3`, the plan file
  `.tmp/rust-front/records/rsi-plan.uih3.tsv` written by hand with the 76 lines, since `RF_RSI_UI=N` samples `--set run`, not
  the pin's `--set all`; `LIBRARY_PATH` naming the check's `librust_test_helpers.a`, without which the helper's link of
  `abi-sysv64-arg-passing.rs` fails; the store `ARBACE_ORACLE_PACKS=.tmp/h3/oracle-packs` with the main store's other packs
  linked in; 5 min): 149 members, the 73 old ones byte for byte the committed manifest's, pin and manifest restored after;
- `bin/rsi check --front own` builds only the samples and the synthetic corpus own (`ui`: "from the packs"), but its `ir1`
  reads `WORK/front/ui/front.tsv` when present: each check part got `front/ui` linked to the merged rsi-build output.

**Two blockers at the base, in shared front-end files (stopped at the diagnosis):**
1. `arbace/rust/front/mono.ae` `program-facts` slurps `build/*root-file*`, the program's path relative to the checkout
   (`tests/ui/...rs`), not resolved through `RF_SRC_ROOT` as build_check.ae's `source-file` is: every UI program fails
   "the pipeline failed (java.io.FileNotFoundException: tests/ui/layout/aggregate-lang/struct-align.rs)". Measured around it by a
   link `tests` -> the UI sources at the worktree's root during the run (removed after).
2. `mono.ae`'s `local-crate` names the crate by the record's name, which for a UI program is `ui-tests%ui%...` (rfr_name): the
   program's symbols carry `ui_tests%ui%layout%aggregate_lang%struct_align` where rustc's crate is `struct_align`, and rsi's
   lowering refuses them ("unknown global _RINv...lang_start...46ui_tests%ui%layout%aggregate_lang%struct_align"). At the base,
   with the link: **0 of 76 own**; 64 refused at the lowering by this, 7 by codegen, 5 failed in the pipeline (one of them
   a race of mine on `.tmp/rust-front/records/front`, which every rsi-build rebuilds: parallel parts must start apart).

**The probe**: `local-crate` taking the stem after the last `%` for a `ui-` name (`.tmp/h3/probe-crate-name.diff`, one line, not
committed, reverted after), rsi-build again over the 76, then the check with its codegen units.

| | programs | own | pass | fail |
|---|---:|---:|---:|---:|
| run-pass, no flags | 76 | **52** | 65 (52 own, 13 pack) | 11 (all pack) |
| run-pass, compile flags (pack by plan) | 11 | 0 | 7 | 4 |
| **total** | **87** | **52** | **72** | **15** |

Every own program passes. The 24 of the 76 not own (rsi-build's front.tsv), with one example each:

| class (stage) | n | example: first error | input |
|---|---:|---|---|
| a body of the program's taken from the record (mono/codegen facts) | 12 | `unsized-locals/box-fnonce.rs`: main, "a cast [&String -> &str]"; also static values (`:index`, `:call`), "no callee for" (`<isize as Clone>::clone`, `<Foo<_> as Default>::default`), a path (`libc::close`, `Error::new`), "a variable", a promoted aggregate | C1, C3 |
| codegen refused | 7 | `coroutine/resume-live-across-yield.rs`: "Zero length BigInteger" at a coroutine aggregate (2); `traits/trait-upcasting/correct-supertrait-substitution.rs`: PointerCoercion(Unsize, AsCast); va_arg; "no layout for {?}"; "store of a memory aggregate from a value"; unevaluated `std::u16::MAX` | C1 |
| the pipeline failed | 5 | `macros/cfg-expr.rs`: "expand: no macro BAR"; `supertrait-shadowing/assoc-const.rs`: promoted unevaluated `<u32 as A>::CONST`; `async-drop-box.rs`: "no body for block_on::<()>"; `abi-sysv64-arg-passing.rs`: "no body for {}"; `cfg/true-false.rs`: "Don't know how to create ISeq from: Symbol" | C1 |

The check's 15 failures are all programs that ran on the pack's IR:

| class (stage: the run on ci) | n | example | input |
|---|---:|---|---|
| unclassed: the pack's x.ll calls a std/alloc/core instance that std's lowered library keeps `internal` | 13 (9 no flags, 4 flags) | `unsized-locals/box-fnonce.rs`: status 139, `cirun: fault: undefined function _RINvMNtCsl10jNU3mE6R_4core6optionINtB3_6OptionINtNtNtB5_3ptr8non_null7NonNullhEE5ok_or...5alloc` (alloc's cgu.2 defines it `internal`) | pack leg (C1 not own; C6) |
| known `:ci-param-width` | 1 | `abi/abi-sysv64-arg-passing.rs`: rust_int8_to_int32(-1) gives 255 | — (ci) |
| known `:c-variadic` | 1 | `c-variadic/valid.rs`: lowering refused | — |

C5: 84 of the 87 allocator shims Arbace's own (shims.tsv). C2, C4, C6 as rsi-build's defaults (the helper's std-iface with the
native interface's extra facts, the pinned std's lowered library). The 13 undefined functions are the pack path's, rustc's IR of
the program meeting the lowered std; no own program meets them.

**Measure**: rsi-build at the base 15 min, the probe 10 min (eight parts, `RF11_BATCH` 6, peak 2.8 GB a part), each after
`bin/rust-front core-attrs` rebuilt alone (about 30 min, 2.2 GB: its key holds mono.ae and the records' front dir, so the base and the
probe each rebuilt it; its content equal to H2's); the check four `--only` parts at once, `RSI_JOBS=2`, 2 to 6 minutes, peak
5.1 GB. Not run: the whole corpus (no pack, no ref, no records), run-fail and run-crash, `--record`, the AOT level, the gate.

## H4: the UI programs' two mono.ae blockers and the record-body class (2026-12-02, branch `rust-host-1202c`)

Queue 600's part H4 (the Mac's coordinator, after H3): H3's two blockers fixed, then the largest of the 24 not-own classes, "a
body taken from the record" (12), each cause diagnosed and fixed where it is the front end's own, stopped at the diagnosis where it
reaches std's or core's export; measured once over the 76 as H3, no `--record`. Base H3's 3763bc8a9; worktree
`.tmp/worktrees/rust-600r-1201`, scripts, lists and logs in its `.tmp/h4/` (`pr.sh` a diagnosis probe, rsi-build of named UI
programs with `BUILD_TRACE=1` and `RF_CORE_ATTRS=none`; `ca.sh` core-attrs alone; `rb.sh`, `c.sh` H3's; `m.sh` H2's measure;
`launch-*.sh` the run's order). H3's private store and pack reused: the rsi records' pin and manifest rewritten to H3's pack
(`463e7734...`, remade byte for byte from `.tmp/rust-front/records/make` by `oracle_make`) and the UI IR pin to the remade
pack's during the runs, both restored after.

**The blockers** (mono.ae, one commit each):
1. e1fb8ceee: `root-source`, the root file's text through RF_SRC_ROOT when `build/*root-file*` (a UI program's
   `tests/ui/...rs`) does not exist from the checkout, as build_check.ae's `source-file` resolves it; program-facts and
   derive-item? read it. No `tests` link.
2. c8d7df392: `program-crate-name`, a UI program's crate the stem after the last `%` of its rfr_name (a revision's `.rs%REV`
   cut), `-` made `_`; the records hold no crate field, and over the 76 records the rule equals the crate every `DefId(0:..)`
   prints. c1514738a (build_run.ae) takes it for the crate tokens of the ctor shims and of emit-and-lower's checks, which wrote
   `ui_tests%ui%...` and so found no token: "a local instance not collected" passed silently for UI programs (H3's probe).

**The record-body class** (H3: 12 programs, one body each taken from the record; probes `.tmp/h4/pr-a` to `pr-g`):

| program | the record's body, why | cause | done |
|---|---|---|---|
| unsized-locals/box-fnonce.rs | main, "a cast [&String -> &str]" | typeck's check-casts! tried the coercion only for a list of shapes; rustc's check_cast tries it for every cast (try_coercion_cast): `&call_it(..) as &str` is a deref coercion | fixed, typeck.ae (97e8d8b11): every `&`/`&mut` to `&` cast coerced |
| thread-local/thread-local-static-reference-70673.rs | main, "a cast [&&u8 -> &dyn Debug]" (dbg!'s `&&tmp as &dyn Debug`) | the same | fixed (97e8d8b11): main is ours; the program stays the pack's for another cause, below |
| self/arbitrary_self_types_unsized_struct.rs | main, "a cast [Rc<Foo<[u8; 3]>> -> Rc<Foo<[u8]>>]" | coerce!'s CoerceUnsized knew Box/Rc/Arc of `[T; N]` and of a trait object, not of a struct whose tail unsizes | fixed (97e8d8b11): struct-tail-unsize; codegen's unsize-array-len already reads the tail |
| array-slice-vec/vec-tail-matching.rs | main, "a variable [14 25 14 29]" | build's binding-key put a subpatterned binding's identifier at the pattern's start, `ref tail @ ..`'s `ref`; then typeck gave the rest of an array pattern a slice type (codegen: "no layout for [Foo; 2]") | fixed, build.ae (1980694c8) and typeck.ae (97e8d8b11): the keywords skipped; the rest `[T; N - k]` |
| consts/const-fields-and-indexing.rs | main, "a static's value :index" | static-bytes laid out literals and arrays of them only | fixed, build.ae (1980694c8): const-reduce through the crate's constants, constant indices, struct and tuple fields |
| pattern/issue-22546.rs | main, "no callee for <Foo<_> as Default>::default" | a pattern path's written type arguments (`let Foo::<i32>(a, b) = ..`) were dropped | fixed, typeck.ae (97e8d8b11): unify-written-args! |
| associated-type-bounds/struct-bounds.rs | main, "no callee for <(&i32, &i32) as PartialEq<(&<<_ as Tr1>::As1 ..)>>::eq" | three: a struct expression's written arguments dropped (`St4::<()> {..}`); `Self` in a struct's definition unresolved (`struct StSelf<T> where Self: ..`); the tuples' PartialEq macro-made, their attributes not in core-attrs | fixed: typeck.ae (97e8d8b11), collect.ae (168c96909), core-attrs.txt (f58b17b61: tuple.rs) |
| expr/if-generic.rs | derived `Pair::clone`, "no callee for <isize as Clone>::clone" | core::clone::impls' impl_clone! functions macro-made, their attributes not in core-attrs | fixed, core-attrs.txt (f58b17b61: clone.rs; result.rs beside it for the same refusal elsewhere) |
| threads-sendsync/task-comm-16.rs | test_tag, "promoted: an aggregate adt" | eval-promoted took a variant aggregate for one only when `Type::Variant` is capitalized (`t::tag3(10, 11, 'A')`); then its ctor shims (`SendTimeoutError::<R>::Disconnected`) were declared, not built, the instantiating crate a v0 back reference | fixed, build_run.ae (7fd6c6e11): variant-agg?, the crate token anywhere in the symbol |
| liveness/var-defined-after-early-return.rs | bar, "a path [nil [Error new]]" | `Error::new` is alloc's incoherent `impl io::Error` (rustc_allow_incoherent_impl) of core's Error; the helper's std-iface.edn lacks it, std-iface-native.edn has it, but RF_EXTRA_IFACE's impls were merged after typeck and only trait impls were indexed | fixed, build_run.ae (7fd6c6e11) with build_check.ae's *before-bodies* (7dde438e4): the incoherent inherent impls indexed before the bodies are typed |
| rfcs/rfc-1014-stdout-existential-crisis/rfc-1014.rs | close_stdout, "a path [[:unresolved (err)] [libc close]]" | `extern crate libc;` in a body (rustc_private): std-names.edn holds the names of core, alloc and std alone (no `names/mod "libc"`), libc's facts are in std/deps' libc-iface.edn (`libc::unix::close`) but not its module tree and `pub use unix::*` | diagnosis only: std's dependency's export (names) |
| consts/const-typeid-of-rpass.rs | main, "a static's value :call" (`static ID_ISIZE: TypeId = TypeId::of::<isize>()`) | the value is rustc's type hash: the record's allocation holds two pointers into a `typeid for isize` allocation at offsets `0x6e75a319e21f158f`, `0x9b3381b6c5de68eb` (CTFE's `type_id` intrinsic, tcx.type_id_hash's StableHasher) | diagnosis only: core's intrinsic, rustc's hashing |

So 10 of the 12 leave the class; 8 build own (box-fnonce, arbitrary_self_types_unsized_struct, vec-tail-matching,
const-fields-and-indexing, issue-22546, struct-bounds, if-generic, task-comm-16); two reach the next class, "a local instance not
collected": var-defined-after-early-return.rs's `Option::<&u8>::unwrap` (foo's `it.next().unwrap()`: core's generic instance, the
record holds none since rustc's foo is never reached through bar's early return; core's body would have to be native, the C3/C6
line's `--native-core`) and thread-local-static-reference-70673.rs's `Arguments::new::<163, 1>` where rustc's is `<82, 1>`: our
`file!()` expands to the canonical absolute path (expand.ae's builtin), rustc's to the path as given (`tests/ui/...rs`, as every
record's `loc` too), so dbg!'s inlined template is longer and its instance is not the record's (the front end's own, expand.ae;
not fixed here: expand.ae is in core-attrs' key, and the class is not this part's).

**Visible since the crate token** (c1514738a): emit-and-lower's "a local instance not collected" now runs for UI programs.
match-range-infer.rs, own in H3, declares `Arguments::from_str` (a crate-local instance) and does not define it: the program is
2015's, where std's `panic!("..")` is `panic_2015!`, `$crate::rt::begin_panic(msg)` (the record calls `begin_panic::<&str>`), but
expand.ae's panic builtin always takes `panic_2021` (format_args, `Arguments::from_str`). H3's run passed it because the calls are
on panic paths never taken. Diagnosed, not fixed (expand.ae, the edition's panic; it concerns every 2015 UI program that panics with
a literal).

**Measure** (7fd6c6e11 with the pins rewritten as above; core-attrs rebuilt alone first, 23 min 37 s, 2.3 GB, 10,399 functions;
rsi-build in H3's eight parts, four at a time 30 s apart, 1.5 to 11 minutes each, peak 2.8 GB; the check in H3's four `--only` parts,
two at a time, `RSI_JOBS=2`, 1.8 to 6.5 minutes, peak 5.1 GB; no `--record`):

| | H3 (probe, not committed) | H4 |
|---|---:|---:|
| the 76: built own | 52 | **59** |
| the 76: pass | 65 (52 own, 13 pack) | **67** (58 own, 9 pack) |
| the 11 with compile flags: pass | 7 | 7 |
| the 87: pass | 72 | **74** |

Of the check's 13 failures (H3's 13 less box-fnonce.rs, arbitrary_self_types_unsized_struct.rs and task-comm-16.rs, which now pass
own, plus if-generic.rs): 11 unclassed, 2 known (`:ci-param-width` abi-sysv64-arg-passing.rs, `:c-variadic` valid.rs). The 11 are
H3's class, an undefined function at the run on ci, a std/alloc/core instance that neither the unit nor std's lowered library
defines: 10 run the pack's IR (6 without flags, 4 with), and if-generic.rs is own: `<isize as Clone>::clone`
(`core::clone::impls::{impl#22}`, `#[inline(always)]` by the new core-attrs) is called by our derived clone, declared without the
crate's token (a non-generic core function), not in the record (no body or symbol of it there: H3's record had the derived clone
itself) and not exported by the lowered std: the C6 line's native core bodies.

The 17 of the 76 not own, by class (rsi-build's front.tsv), one example each:

| class | n | example |
|---|---:|---|
| codegen refused | 7 | `coroutine/addassign-yield.rs`: "Zero length BigInteger" at a coroutine aggregate (2); `correct-supertrait-substitution.rs`: PointerCoercion(Unsize, AsCast) of a trait upcast; va_arg; "no layout for {?}"; a memory aggregate's store; unevaluated `std::u16::MAX` (H3's seven) |
| the pipeline failed | 5 | H3's five: `macros/cfg-expr.rs` "expand: no macro BAR", `supertrait-shadowing/assoc-const.rs` a promoted `<u32 as A>::CONST`, `async-drop-box.rs` "no body for block_on::<()>", `abi-sysv64-arg-passing.rs` "no body for {}", `cfg/true-false.rs` "ISeq from: Symbol" |
| a local instance not collected | 3 | var-defined-after-early-return.rs, thread-local-static-reference-70673.rs, match-range-infer.rs (above) |
| a body taken from the record | 2 | rfc-1014.rs (libc's names), const-typeid-of-rpass.rs (TypeId's hash) |

**samples and synthetic** (`bin/rsi check --front own --corpus samples,synthetic` as H1 and H2: samples and synthetic's four
`--only` parts at once, `RSI_JOBS=2`, 21 to 30 minutes, peak 6.4 GB): synthetic **67 of 67, own 67**, samples **6 of 6, own 5**
(threads.rs, as H2): H2's numbers. The controls differ (std-vs-panics, synthetic-ints, -panic, -status).

Not run: `bin/rust-front essential` and `core-essential` (the front end's own judges), the record, the AOT level, the gate.
Not done: the two record-body causes that reach std's and core's export; the two front-end causes found on the way (`file!()`'s
path, the 2015 `panic!`, both expand.ae); the codegen and pipeline classes.

## H5: if-generic's run, expand.ae's two classes and the codegen class (2026-12-02, branch `rust-host-1202c`)

Queue 600's part H5 (the Mac's coordinator, after H4): H4's regression first (if-generic.rs own but failing at the run), then
the two expand.ae classes H4 found (`file!()`'s path, the 2015 `panic!`), both before one core-attrs rebuild, then the larger of
H4's two remaining classes, "codegen refused" (7); measured once over the 76 as H4, no `--record`. Base H4's 6b1c36984; worktree
`.tmp/worktrees/rust-600r-1201`, scripts, lists and logs in its `.tmp/h5/` (`prn.sh` the probe, `RF_CORE_ATTRS=none
BUILD_TRACE=1`; `cp.sh` a probe's check; `cgprobe.ae` each body of a kept `*.mono.edn` through codegen alone; `res.ae` a file
expanded and resolved, a line's resolutions; `launch.sh` the measure's order). H3's private store and pack reused as H4 did,
pins rewritten during the runs and restored after.

**The rsi records' header.** The working tree's `test/rust/records/rust-front-rsi.tsv` (H3's pack, never committed) names
rustc 1.100.0 in its header: `oracle_record_header` asks `rustc --version` of the PATH, where the system's 1.100.0 stood. The
contents are 1.99.1's: the helper `.tmp/repr-rust/rsdump` links the pinned tree's `librustc_driver-61690d3e4c729118.so`
(`tools/rsdump/RUSTC_VERSION`), and the records' core crate hash `Csl10jNU3mE6R` (StableCrateId hashes the compiler's version) is
the 11-23 1.99.1 records'. Only the header's probe saw 1.100.0.

**Task 1, if-generic.rs** (5de8b4552, build_run.ae): rustc's InstSimplify runs at -O0 on a non-generic item's MIR and turns
`<isize as Clone>::clone(&self.a)` into `copy (*_)` (simplify_primitive_clone); ours kept the call in the derived `Pair::clone`,
and since H4's core-attrs made core's macro-made clone impls `#[inline(always)]` neither the unit nor the lowered std defines it.
`primitive-clone-block` factored out of `o0-inst-simplify`, applied to a program body no generic instance names. Passes own.

**Task 2, expand.ae** (68452f863, with b1bc3a290 binding `*file-name*` in build_check.ae's with-program): `file!()` the path as
rustc was given it (source_util's expand_file), not the canonical one (thread-local-static-reference-70673.rs: dbg!'s
`Arguments::new::<163, 1>` against the record's `<82, 1>`); `panic!` and `unreachable!` by the call's edition as edition_panic.rs'
use_panic_2021 (before 2021 std's `panic_2015`, `rt::begin_panic`, core's for `core::panic!` and a no_std crate; a std macro other
than `debug_assert!` that transcribed the call keeps 2021), `assert!` with a message an unqualified `panic!` before 2021 (assert.rs'
panic_path) (match-range-infer.rs). Both build own and pass. The `file!()` fix made thread-local-static-reference own but faulting
at the run: its `#[thread_local] static A: &u8 = &42` initializer was refused ("a borrow but _0's") and declared external; fixed in
63d9bd196 (build_run.ae's tls-init: a nested value with relocations) and de0ce8ddc (codegen.ae: the thread-local a packed struct of
bytes and pointers to internal constants, as const_alloc_to_llvm).

**Found on the way** (one commit each): 5a84ab18f (expand_derive.ae: `#[cfg_attr(true, cfg(false))]`, the cfg a cfg_attr expands
to configures the item; cfg/true-false.rs, H4's "pipeline failed", passes own) and 4e1413478 (resolve.ae: a 2015 crate's prelude
import is `use {{root}}::std::prelude::rust_2015::*`, looked up with `{{root}}` in the path, so a 2015 crate had no std prelude:
`Option`, `Some`, `None`, `Vec` resolved to `(err)` and a pattern `None` became a fresh binding).

**Task 3, codegen refused** (H4: 7):

| program | refusal | cause | done |
|---|---|---|---|
| modules/primitive-type-module-deprecated-paths.rs | an unevaluated `std::u16::MAX` | std-const-value knew `<impl u16>::MAX`, not core's legacy module constants (`core::u16::MAX`, `core::f32::EPSILON`) | fixed, build_run.ae (63d9bd196) |
| lifetimes/rvalue-lifetime-drop-timing.rs | "no layout for {?}" | check-pat had no `:box` case: `box ref _x` left `_x` an inference variable | fixed, typeck.ae (93c2f5d8c): check_pat_box, P against the Box's T, references peeled |
| const-generics/type-dependent/issue-61936.rs | "store of a memory aggregate from a value" | `None => return None` in a 2015 crate: `None` a fresh binding (no prelude), `Option<&usize>` returned as `Option<[usize; 4]>` | fixed, resolve.ae (4e1413478) |
| coroutine/addassign-yield.rs, resume-live-across-yield.rs | "Zero length BigInteger" at a coroutine aggregate | no StateTransform: the coroutine's layout and resume body are not built | diagnosis only (a pass of its own) |
| traits/trait-upcasting/correct-supertrait-substitution.rs | PointerCoercion(Unsize, AsCast) | trait upcasting needs the vtable's TraitVPtr slots and codegen's upcast | diagnosis only |
| c-variadic/valid.rs | intrinsic va_arg | the known `:c-variadic` class | not taken |

The "pipeline failed" class (H4: 5): true-false.rs fixed above; cfg-expr.rs (`#[cfg($e)]` of an expr fragment: cfg-pred does not
see through the fragment), assoc-const.rs (a promoted `<u32 as A>::CONST`, `type const` of min_generic_const_args),
async-drop-box.rs and abi-sysv64-arg-passing.rs as H4.

**Measure** (de0ce8ddc with the pins rewritten as H4; core-attrs rebuilt alone first, 31 min 10 s, 2.3 GB, 10,399 functions;
rsi-build in H3's eight parts, four at a time 30 s apart, 1.5 to 13.5 minutes each, peak 2.8 GB; the check in H3's four `--only`
parts, two at a time, `RSI_JOBS=2`, 1.8 to 6.6 minutes, peak 5.2 GB; no `--record`):

| | H4 | H5 |
|---|---:|---:|
| the 76: built own | 59 | **65** |
| the 76: pass | 67 (58 own, 9 pack) | **70** (65 own, 5 pack) |
| the 11 with compile flags: pass | 7 | 7 |
| the 87: pass | 74 | **77** |

Every own program passes. The 10 failures (H4's 13 less if-generic.rs, rvalue-lifetime-drop-timing.rs and issue-61936.rs): 8
unclassed, H3's class, an undefined std/core instance at the run on ci with the pack's IR (const-typeid-of-rpass.rs,
resume-live-across-yield.rs, async-drop-box.rs, correct-supertrait-substitution.rs of the 76; segfault-no-out-of-stack.rs,
never-type-fallback.rs#e2021, issue-64655-extern-rust-must-allow-unwind.rs#thin0, static-align.rs with flags), 2 known
(`:ci-param-width` abi-sysv64-arg-passing.rs, `:c-variadic` valid.rs).

The 11 of the 76 not own, by class (rsi-build's front.tsv):

| class | n | programs |
|---|---:|---|
| codegen refused | 4 | addassign-yield.rs, resume-live-across-yield.rs (coroutines), correct-supertrait-substitution.rs (upcast), valid.rs (va_arg) |
| the pipeline failed | 4 | cfg-expr.rs, assoc-const.rs, async-drop-box.rs ("no body for block_on::<()>"), abi-sysv64-arg-passing.rs ("no body for {}") |
| a body taken from the record | 2 | rfc-1014.rs (libc's names), const-typeid-of-rpass.rs (TypeId's hash): H4's, std's and core's export |
| a local instance not collected | 1 | var-defined-after-early-return.rs (core's `Option::<&u8>::unwrap`, absent from the record: H4's) |

**samples and synthetic** (`bin/rsi check --front own`, samples and synthetic's four `--only` parts two at a time, `RSI_JOBS=2`,
25 to 36 minutes, peak 6.4 GB): synthetic **67 of 67, own 67**, samples **6 of 6, own 5** (threads.rs, "promoted: an unevaluated
constant"): H4's numbers.

**The front end's own judges** on de0ce8ddc: `env GOMEMLIMIT=1500MiB bin/rust-front essential` passed (the summary equals
`test/rust/front/essential-known.txt`, both controls differ, stub calls 0; 340 s, 1.8 GB) and `env GOMEMLIMIT=2000MiB
GOMAXPROCS=4 bin/rust-front core-essential` passed (the summary is `core-essential-known.txt`'s, equal 566, the control differs;
270 s, 2.3 GB).

Not run: the record, the AOT level, the gate. Not done: the coroutine and upcast refusals, the remaining pipeline failures, the
two record-body causes and the uncollected core instance (std's and core's export, C6's line).

## H6: trait upcasting's vtable slots, and coroutines diagnosed (2026-12-03, branch `rust-host-1202c`)

Queue 600's part H6 (the Mac's coordinator, after H5): trait upcasting's vtable slots (correct-supertrait-substitution.rs, from
600c's 27c nested supertrait vtable), then coroutines' StateTransform (addassign-yield.rs, resume-live-across-yield.rs) at least to
its diagnosis; measured once over the 76 and samples,synthetic as H5, no `--record`. Base H5's 609f983e9; scripts, lists and logs
in the worktree's `.tmp/h6/` (H5's scripts, `launch.sh` the measure's order, the essentials after it).

**27c taken first** (cherry-picked, one file each): 36f0ad4f2 (mono.ae, 27c's fd50ee4f4: vtable-alloc's `:vptr` a nested
vtable of a supertrait without parameters) and aa74d2f97 (build_run.ae, 27c's 2e56147e8: a `[:vtable NV]` entry its own
allocation, relocated).

**Trait upcasting** (correct-supertrait-substitution.rs: `trait Foo<T>: Bar<i32> + Bar<T>`, `x as &dyn Bar<bool>` of a
`&dyn Foo<bool>`):
- c1951e2c2 typeck.ae: dyn-upcast? took only the same principal; `upcast-principal!` takes the target principal when it is a
  supertrait of the source's, elaborated at its arguments (the TraitUpcasting candidate), its arguments unified. The cast then
  builds as H4's coercion cast, `PointerCoercion(Unsize, AsCast)`.
- 2ff23b316 mono.ae: vtable-entries at the principal's arguments walks prepare_vtable_segments by trait ref (`dyn Foo<bool>`:
  `[drop size align Bar<i32>::bar Bar<bool>::bar TraitVPtr(Bar<bool>)]`, two Bar segments where the walk by def saw one), each
  entry with its trait's arguments; vtable-alloc's `:vptr` is the supertrait's vtable at those arguments (27c's refusal of a
  generic supertrait kept for the walk by def, the fallback); vtable-instance and local-impl-method take the entry's arguments,
  the collector's vtable roots and unit-refs follow; supertrait-vtable-slot (the TraitVPtr's index, `:same` when the target's
  segment needs none: a prefix, or a trait without methods) and dyn-upcasts (a body's casts between trait objects of different
  principals) give program-facts' `:vtables` an `{:upcast SLOT}` entry per upcast (upcast-slot-in for lib units).
- 5cbfccec1 build_run.ae: fix-cast's cast from a trait object takes its body's upcast entry (no other cast takes one) and
  appends `[:upcast SLOT]`.
- 7b3e7d79a codegen.ae: unsized_info between trait objects: `[:upcast N]` loads the new metadata at N x 8 of the old vtable,
  `:same` keeps it. correct-supertrait-substitution.rs builds own and passes.

**Coroutines** (diagnosis, one piece done): 9f7ffc064 codegen.ae: the record's `Aggregate(Coroutine)`
was refused with "Zero length BigInteger": a coroutine's layout lists no discriminants (CoroutineArgs::discriminant_for_variant:
the variant's index, UNRESUMED 0) and its upvars are the prefix's fields, not the Unresumed variant's. With it addassign-yield.rs
builds with the record's `foo` ("a body taken from the record": `yield` is `:err`), and resume-live-across-yield.rs reaches "a
local instance not collected" (the coroutine's resume body `main::{closure#0}`, which the record holds but mono neither collects
nor builds). What own builds need, by layer (the front has none of it; passes.ae's StateTransform slot is the identity):
1. lower.ae: `Yield` (now `{:kind :err :ast Yield}`) and a `#[coroutine]` closure as a coroutine (movable or `static`).
2. typeck.ae and capture_check.ae: the coroutine type (ClosureArgs' coroutine parts: resume, yield, return, witness), the
   closure's parameter its resume type (`|mut _d|`), check_expr_yield (the value coerced to the yield type, the expression's
   type the resume type), the builtin `Coroutine<R>` impl (the coroutine candidate: `g.as_mut().resume(x)`), captures.
3. build.ae: the coroutine's body (`_1` the coroutine, `_2` the resume argument, `Yield` terminators with their resume and drop
   targets) and the parent's `Aggregate(Coroutine)`; also resume-live-across-yield.rs's `static DROP: AtomicUsize =
   AtomicUsize::new(0)` ("a static's value :call").
4. passes.ae, StateTransform (rustc_mir_transform's coroutine pass): the dataflows not yet ported (MaybeStorageLive,
   MaybeRequiresStorage, MaybeLiveLocals, MaybeBorrowedLocals) for the locals live across a suspension and their storage
   conflicts; the CoroutineLayout (saved locals, each Suspend<i> variant's fields); the transform as the record shows it:
   `_1: Pin<&mut G>`, a copy of `_1.0`, saved locals as `(*_6).downcast(3+i).field(j)`, the entry switch on the discriminant (0
   the start, 1 and 2 the "coroutine resumed after completion"/"after panicking" asserts, 3+i a resume point storing `_2`),
   `Yield` as `_0 = CoroutineState::Yielded(v); discriminant(*_6) = 3+i; return`, `Return` as `Complete` with discriminant 1,
   cleanup blocks setting POISONED (2); and the coroutine drop shim (the record's `DropGlue(Coroutine(..))` body: a switch on the
   discriminant, the current Suspend<i>'s saved locals dropped).
5. mono.ae: the coroutine's layout (rustc's coroutine layout: a prefix of upvars, the tag and the saved locals more than one
   variant holds; the variants overlapping by the storage conflicts; addassign-yield.rs's first: size 40, a u8 tag at 32 valid
   0..=3, Suspend0's fields at 0 and 24), `<G as Coroutine<R>>::resume` resolved to the closure's Item, G's drop glue the drop
   shim, v0 symbols and `{coroutine@..}`/`{static coroutine@..}` names.
6. The records: rsdump prints a coroutine type as `(other "Coroutine(DefId(0:4 ~ ad")`, truncated; an equality by probe of
   the coroutine bodies needs it printed as data.

**Measure** (9f7ffc064, pins rewritten as H5 and restored; core-attrs rebuilt alone first, 23 min 47 s, 2.3 GB,
10,399 functions; rsi-build in H3's eight parts, 1.6 to 11 minutes each; the check in four parts two at a time, 10 minutes):

| | H5 | H6 |
|---|---:|---:|
| the 76: built own | 65 | **66** |
| the 76: pass | 70 (65 own, 5 pack) | **71** (66 own, 5 pack) |
| the 11 with compile flags: pass | 7 | 7 |
| the 87: pass | 77 | **78** |

Every own program passes. The 76's five failures: abi-sysv64-arg-passing.rs (`:ci-param-width`), valid.rs (`:c-variadic`), and
three unclassed, an undefined std/core instance at the run on the pack's IR (const-typeid-of-rpass.rs, resume-live-across-yield.rs,
async-drop-box.rs). The 10 of the 76 not own: the pipeline failed 4 (abi-sysv64-arg-passing.rs, cfg-expr.rs, assoc-const.rs,
async-drop-box.rs, as H5), a body taken from the record 3 (rfc-1014.rs, const-typeid-of-rpass.rs, and addassign-yield.rs, from
"codegen refused"), a local instance not collected 2 (var-defined-after-early-return.rs, and resume-live-across-yield.rs, from
"codegen refused"), codegen refused 1 (valid.rs, va_arg).

**samples and synthetic** (H5's parts, 20 to 29 minutes, peak 6.4 GB): synthetic **67 of 67, own 67**, samples **6 of 6, own 5**
(threads.rs): H5's numbers; the four controls differ. `bin/rust-front essential` passed (278 s, 1.8 GB), `core-essential` passed
(equal 566, 217 s, 2.2 GB).

Not run: the record, the AOT level, the gate. Not done: the coroutines' front end and StateTransform (above).

## Beside H6: the other not-own cases of the 76 (2026-12-03, branch `rust-host-1203b`)

A host part beside queue 600's H6 (the main session's, not the Mac's queue): of H5's 11 programs of the 76 not built own, those
outside H6's topics (trait upcasting's vtable slots, coroutines' StateTransform), each diagnosed and fixed in the front end, one
commit per shared file, stopping at std's or core's export; measured once as H5, no `--record`. Base H5's 609f983e9; worktree
`.tmp/worktrees/rust-host-1203b`, scripts, lists and logs in its `.tmp/h/` (`pr.sh` a probe, `BUILD_TRACE=1` with the current
core-attrs; `attrs-key.sh` core-attrs' key, written over the old key for the probes alone; `cp.sh` a probe's check; `launch.sh` the
measure's order, H5's). H3's private store and pack reused as H5 did (rust-front-rsi's records and the UI IR pin rewritten during
the runs, restored after, never committed); the scratch `.tmp/rust-front`, `.tmp/rsi` and `.tmp/repr-rust` copied from H5's
worktree, their absolute paths rewritten (core-attrs reads `core/modules.txt` by path: with the old worktree's paths it wrote 0
functions, the first launch's, stopped).

| program | H5's class | cause | fix |
|---|---|---|---|
| macros/cfg-expr.rs | the pipeline failed (expand: no macro BAR) | `#[cfg($e)]` of an expr fragment: the predicate sits in the fragment's invisible group, which rustc_attr_parsing's MetaItemParser unwraps; cfg-pred read the group as an unknown name, false | expand_derive.ae (e52177ac2): cfg-pred reads an expr, meta, path or literal fragment through its group |
| liveness/var-defined-after-early-return.rs | a local instance not collected (`Option::<&u8>::unwrap`) | rustc's MirUsedCollector walks Body::reachable_blocks_in_mono: bar's `if true { return Err(..) }` leaves `foo(&mut it)` dead, so the private foo and the unwrap it calls are no mono items (the record has neither); ours walked every block | mono.ae (926180887): the collector walks the mono-reachable blocks, as codegen.ae's rpo emits them |
| abi/abi-sysv64-arg-passing.rs | the pipeline failed (no body for  {}) | two: resolve walked a fn pointer type's parameter patterns (`fn(s: S)` in indirect_call's parameter type bound `s`, "unsupported a variable"); the collector took the `extern "sysv64" { .. }` block's functions the bodies call as items, without a body or a name | resolve.ae (d6b5c68c9): TyKind::FnPtr resolves its types alone (resolve_fn_signature); mono.ae (926180887): a foreign function is no mono item. Own; its run is the known `:ci-param-width`, as the pack's |
| supertrait-shadowing/assoc-const.rs | the pipeline failed (promoted: an unevaluated `<u32 as A>::CONST`) | two: `i32::CONST` and `T::CONST` (T: C, C: B: A, A and B declaring CONST) resolved to A's, where supertrait_item_shadowing picks B's (probe.rs' collapse_candidates_to_subtrait_pick); then `impl<T> B for T`'s constant was taken only for an impl without type arguments | typeck.ae (413288d24): the subtraits first among the traits in scope naming the item; build_run.ae (09bbaf750): a generic impl's constant instantiated at the impl's arguments and evaluated |

`no body for NAME` now names the body's error (build_run.ae), and `BUILD_TRACE` prints a definition whose MIR name fails and an
item without a body's name (mono.ae). A probe of build_run.ae's fix alone left assoc-const.rs at the unevaluated `<u32 as B>::CONST`:
both commits are needed.

Not taken: valid.rs (`:c-variadic`: typeck lacks VaList's `next_arg`, codegen va_arg, and the lowering refuses `va_start` without
a named parameter, a deferred class of arbace/cpp/lower.ae and ci); async-drop-box.rs ("no body for block_on::<()>": async drop's
glue over coroutines, H6's StateTransform first); rfc-1014.rs (`extern crate libc;` in a body: std-names has no libc names) and
const-typeid-of-rpass.rs (a static's `TypeId::of::<isize>()`, rustc's type hash): std's and core's export, as H4 and H5 found.

**Measure** (09bbaf750 with the pins rewritten as H5; core-attrs rebuilt alone first, 24 min 29 s, 2.3 GB, 10,399 functions;
rsi-build in H3's eight parts, four at a time 30 s apart, 2 to 10 minutes each, peak 2.8 GB; the check in H3's four `--only` parts,
two at a time, `RSI_JOBS=2`, 1.8 to 6.5 minutes, peak 5.1 GB; no `--record`):

| | H5 | here |
|---|---:|---:|
| the 76: built own | 65 | **69** |
| the 76: pass | 70 (65 own, 5 pack) | 70 (**68 own**, 2 pack) |
| the 11 with compile flags: pass | 7 | 7 |
| the 87: pass | 77 | 77 |

The three that now build own (cfg-expr.rs, var-defined-after-early-return.rs, assoc-const.rs) passed on the pack's IR before, so
the pass count stays; they pass own. abi-sysv64-arg-passing.rs builds own and keeps its `:ci-param-width` class. The 7 of the 76
not own: codegen refused 4 (addassign-yield.rs, resume-live-across-yield.rs, correct-supertrait-substitution.rs: H6's; valid.rs:
`:c-variadic`), a body from the record 2 (rfc-1014.rs, const-typeid-of-rpass.rs), the pipeline failed 1 (async-drop-box.rs). The
failures of the 76 are H5's: 4 unclassed on the pack's IR (const-typeid-of-rpass, resume-live-across-yield, async-drop-box,
correct-supertrait-substitution) and the two known classes.

**samples and synthetic** (`bin/rsi check --front own`, samples and synthetic's four `--only` parts two at a time, `RSI_JOBS=2`,
19 to 27 minutes, peak 6.4 GB): synthetic **67 of 67, own 67**, samples **6 of 6, own 5** (threads.rs as H5): H5's numbers.

**The front end's own judges** on 09bbaf750: `env GOMEMLIMIT=2000MiB GOMAXPROCS=4 bin/rust-front core-essential` passed (equal
566, the control differs; 217 s, 2.2 GB) and `env GOMEMLIMIT=1500MiB bin/rust-front essential` passed (the summary equals
`essential-known.txt`, the controls differ, stub calls 0; 280 s, 1.8 GB). Its first run failed (built 51 of 62, locs 0 of 34) on
the copied `.tmp/rust-front/records/stage/`: `rfr_stage` puts the checkout's root for `@ROOT@` once per pin (`.done`), so a stage
copied from another worktree names that worktree's sources; the stages removed, it passed. A scratch copied between worktrees
needs its stages removed.

Not run: the record, the AOT level, the gate.

## C6: the runtime's IR assembled from lib-unit (2026-12-03/04, branch `rust-host-c6`)

Queue 600-7 (the VM's answer of 2026-12-03: C6's assembly is the host's): std's runtime IR, what rsi's ci leg lowers and links in
place of `test/rust/runtime/ir.sha256`'s build, made from lib-unit's own outputs, with rustc's IR kept only for the rows not yet
equal. Base 600-rust-l2-whole-closure bc044c6eb; worktree `.tmp/worktrees/rust-host-c6`, its scripts and logs in `.tmp/c6/`
(`pipe.sh` lib-unit's phases, `chain4.sh` build, compare and own under the lock, `check-fake*.sh` and `own-chain2.sh` the checks).

**The verb.** `bin/rsi std-assemble OUT [--own DIR] [--cases samples[,synthetic]] [--no-builtins]` (`arbace.rust.front.assemble`).
Its inputs are `bin/rust-front lib-unit own`'s tree (std's pinned IR with every define lib-unit's compares judged equal spliced
in, and `own.tsv`), the compares' logs (`CRATE-compare.log`), the own files (`CRATE-own.edn`), std's pinned IR (`std_ir_dir`), and
the cases' IR from the packs `test/rust/ir/CORPUS.tar.xz`, checked at their pins. The cases' undefined symbols are the roots.
- It keeps, unit by unit, only what the cases' closure reaches. That is lib-unit's closure (calls, vtables and constants alike;
  a private or internal symbol is its unit's own): the reached defines and globals, the declares and comdats they name, and the
  unit's header, types, attribute groups and metadata as they are.
- A define is own where lib-unit spliced it and rustc's otherwise. Its status is the compare's verdict: differs, refused,
  no-symbol, splice-fallback (judged equal, not spliced), or not-built (no compare row; why: lib-unit builds no CRATE, keyed
  with no compare row, no key, or a generic instance no L2 row reached). Decision 600-8's `equal-fold` counts as equal: own,
  never a claim.
- A global is own when our modules made its content (named globals by name, anonymous constants by content).
- compiler_builtins is copied whole (no closure reaches it; ci links it as the lowered C's libgcc).
- It writes `ir/`, `own.tsv`, `base.sha256` and `ir.sha256` (so `bin/rsi check --std own` takes the tree, `RSI_STD_OWN_DIR`),
  plus `rows.tsv` (every row of the closure), `summary.tsv` (by crate), `cases.tsv` (each case's closure and its rustc rows by
  crate) and `claims.tsv`. The claims are the rustc rows, one a line under the header `crate unit symbol status why path`. The
  committed copy is `test/rust/runtime/own-claims.tsv`, and the rows go to the VM through queue 600's notes (the VM files them).
- No rustc, Cargo or clang runs.

**The checks** (`check.txt`; the verb fails on any):
- Each assembled unit is read back by repr/llvm, and its defines' normal forms are the own tree's (a dangling row's: the
  pinned IR's).
- The tree's undefined symbols are among the whole own tree's (no row the closure needs was dropped). Control: a define another
  unit names is dropped and must be found.
- No unit names a symbol it neither defines nor declares. Control: a name added to one define must be found.
- Every root of the cases that the whole tree defines is defined. Control: one root is taken out and must be found missing.

**Three closure bugs, found by behaviour** (each a commit with its control):
1. **The panic runtime** (2075f7ac5). panic_abort and panic_unwind both define the `__rustc` items `__rust_start_panic` and
   `__rust_panic_cleanup` under one symbol. lib-unit's global index takes the first unit in the tree's order, panic_abort's. std
   links panic_unwind (std.edn's panic-unwind feature, rustc's `-C panic=unwind`), so the closure now resolves those symbols to
   panic_unwind's define. Run 1 of the trimmed pinned tree passed 1 of 6 samples; after the fix, 3 of 6 (intrinsics, panics,
   unwind).
2. **External globals** (228cf6b05). lib-unit's `scan-unit` takes `@G = external thread_local global T` (any external or
   extern_weak global declaration) for a definition, so the global index could resolve a thread-local to a unit that only
   declares it, and `program-roots` dropped a declared global from a case's roots. The assembly scans with `scan-defined`: such
   a line is a declare, and a root when a case names it. std.rs, threads.rs and vectors.rs faulted before the fix.
3. **Dangling own rows** (82da0fa0b). In two own rows, lib-unit's splice of an inlined body names a static the unit neither
   defines nor declares. runtime-build refused both units ("lower: unknown global"). Our codegen named the static from the
   instantiating crate's root:
   - object's `memchr::memchr::memchr_raw` instance names `..Cs..6object4arch6x86_646memchr10memchr_raw2FN`, where rustc's
     symbol is memchr's, `_RNvNvNtNtNtCsa0i9X4ULBdE_6memchr..memchr_raw2FN`, with FN under the fn's value (Nv) parent;
   - rustc_demangle's `core::unicode::unicode_data::white_space::lookup` names WHITESPACE_MAP under rustc_demangle's root, not
     core's.

   lib-unit own's check (equal up to names) and the assembly's undefined-symbol check (the whole own tree has the same name)
   did not see it. Such a row now takes rustc's define from the pinned IR (status `dangling`, a claim). Its body's callees join
   the closure: 76 of memchr's rows.

ci's signal handler (`go/arbace/ci/prog.ae`'s Handler) passes no siginfo. Any fault in a run shows as std's stack_overflow
handler faulting at 0x10 (libc's `siginfo_t::si_addr` read through a null pointer), whatever the real fault was. Findings for the
VM, not fixed here: (a) scan-unit's external globals in lib_unit.ae (own-std's closure counts move with it), (b) the Handler,
(c) the instance's static mangled under the instantiating crate.

**The trimmed pinned tree** (`--own` a copy of the pinned IR with every row rustc's, the samples' closure). It has 10,290
defines, 3,490 globals and 57 units written, plus compiler_builtins' 2,145 defines; 19,249 defines were dropped. After the three
fixes it passes **6 of 6 samples in eval** (`bin/rsi check --std own --corpus samples`, `RSI_JOBS=4`, 31 min, 6.4 GB) and **6 of 6
in `--aot`** (the gate's rsi-aot settings, 1 h 56 min, 3.0 GB), as the pinned records do.

**lib-unit's own tree on the host** (chain of 2026-12-03 11:10 to 2026-12-04 01:49 UTC, at bc044c6eb):

| phase | wall | peak |
|---|---|---|
| keys (13 crates, 3 at a time) | 11 min | 1.4 GB |
| deps (`std-iface --deps`) | 1 h 31 min | 2.7 GB |
| export (core alone, alloc then std then the rest beside it) | core 3 h 40 min, std 52 min | 2.8 GB |
| build (4 at a time) | std 1 h 31 min, core 13 min | 7.7 GB (std) |
| compare (6 at a time) | std 1 h 7 min, core 5 min | 2.0 GB |
| own | 5 min | 2.4 GB |

The compares: items 776 (766 equal, 3 differ, 7 refused), L2 callees 9,387 (9,358 equal, 3 differ, 26 refused). memchr's one item
was refused, "not exported". own: 120 units (55 with own defines), 31,684 defines, 10,000 own, none left rustc's by the splice;
both of own's controls differ.

**The real own tree, assembled** (`--cases samples,synthetic`: the 6 samples and 67 synthetic cases; 6 min, 2.4 GB). The closure
is 10,681 defines: **9,994 own and 687 rustc's**. Globals: 3,441 own and 187 rustc's. 73 units were written; 18,858 defines and
8,319 globals were dropped.

| crate | own | rustc's | of which |
|---|---:|---:|---|
| std | 6,772 | 74 | 31 no key, 13 a generic instance, 25 refused, 5 differ |
| core | 1,120 | 362 | 260 no key, 96 a generic instance, 6 keyed with no compare row |
| rustc_demangle | 592 | 1 | dangling |
| gimli | 481 | 0 | |
| alloc | 401 | 89 | 67 no key, 21 a generic instance, 1 refused |
| miniz_oxide | 278 | 0 | |
| addr2line | 241 | 0 | |
| adler2 | 46 | 0 | |
| object | 41 | 1 | dangling |
| hashbrown | 21 | 0 | |
| libc | 1 | 0 | |
| panic_unwind | 0 | 84 | lib-unit builds no panic_unwind |
| memchr | 0 | 76 | 73 no key, 3 a generic instance (reached through the dangling rows' rustc bodies) |

std's 25 refused rows:
- 14 "codegen: const unevaluated const": WRITE_ALL_EOF 5, small_c_string's NUL_ERR 8, READ_EXACT_EOF 1, INVALID_UTF8 1;
- 9 "not exported": core::io::error's `{impl#3}` methods, repr's drop, io_slice's advance and deref;
- 1 "an #[inline(always)] callee not built" (gimli line's next_row).

std's 5 differing rows:
- `sys::thread::unix::sleep` and `sys::pal::unix::time::to_timespec`: ours calls libc timespec's Default::default;
- addr2line's and backtrace_rs gimli's `find_frames`: allocas of [1 x i8] where rustc's are [88 x i8] and [48 x i8];
- object's elf symbol `parse`: a `br` where rustc loads.

None of the five is a load_operand fold.

Each case's closure is 9,094 to 9,810 defines, of which 294 to 534 are rustc's. A sample's 294 or 295 are panic_unwind 84,
memchr 76, std 67-68, core 59, alloc 6, object 1, rustc_demangle 1. So **no case is own yet**. `bin/rsi check`'s std.tsv
(lib-unit own-std's closure rule) counts 218 or 219 rustc defines for a sample.

**Behaviour of the real own tree** (`bin/rsi check --std own`, `RSI_STD_OWN_DIR=.tmp/c6/own-out`, `RSI_RUNTIME_DIR=.tmp/c6/rt-own`):
runtime-build lowered 57 of 57 units. Eval: **samples 6 of 6, synthetic 67 of 67** (the four controls differ; `RSI_JOBS=4`,
1 h 5 min, 6.5 GB). AOT (the gate's rsi-aot settings): **samples 6 of 6** (2 h 0 min, 3.0 GB); synthetic queued at this writing (`.tmp/c6/own-chain2.sh`, behind the hold file and the disk floor; `RSI_JOBS=2`), its result to follow.

**Score.** C6 stays rustc's: 687 rows of the closure are not own, and no case's closure is all own. `test/crops/independence.edn`
and the aot-inputs records are unchanged. What is left, by owner: lib-unit's keys and L2 targets (the 600-9 lists: core 362,
alloc 88, std 44, memchr 76), a panic_unwind lib-unit crate (84), std's refused and differing rows (30, plus alloc's 1), and the
mangling of (c) (2). The VM's slices 25 and 26, past this tree's base, already report 1 rustc row per closure and sample.

Not run: `--record`, the UI corpus, the gate.

## The host's C2 and C6 records (2026-12-06)

The procedure by which the host (amd64) records the Rust cases that the VM's slices make own, and the scores those records give.
Nothing in this section has been recorded yet. It describes the run that the C2 measurement (slice 31's kit) and slice 30's C6
tree feed.

**What scores.** Independence is the mean of five stages: read 1, print 1, judge 0.99996 (printed 1.0), eval and AOT each the
case-weighted mean over the cell's six samples (RFP53 (a): a case scores 1 when C1-C7 of `test/crops/crops.edn`'s `:own-inputs
:rust` are all `:own`, else 0.5). `crops.score`'s `case-inputs` reads each case's inputs from `test/rust/eval-inputs-linux-amd64.edn`
(`aot-inputs-` for AOT) and takes C6 alone from `test/rust/eval-inputs-own-std-linux-amd64.edn` (`aot-inputs-own-std-`), the
fact's `:from-other` (DECISION 596-1 (a)). A case missing from the own-std file, or an own-std file marked INTERIM, keeps the pinned
record's C6, which is always rustc's ("std's IR (Cargo, rustc, clang)"). So **C2 own without a C6 record moves nothing**, and
neither does C6 without C2. `arbace/rust/check.ae` writes the inputs: C2 `:own` only when rsi-build's front.tsv gives "core's bodies
from the pack 0", C3 only when every mono fact is native (`a/b` with a = b; the AOT record's vectors.rs is partial today), and C6
`:own` only when the case's closure through the own tree takes no define of std's IR that is rustc's (std.tsv).

**The kit and the front (Decision 600-16, the VM, 2026-12-06; mac/queue `b5e0c96cf`, tasks/ANSWERS.md).** Both the C2 record (the
pinned std's eval and AOT runs) and the C6 record (`--std own`, eval and AOT) take **one** `RSI_FRONT_DIR`, the record
configuration's front built from the VM's kit (`c2/sNN-c2-inputs.tar.xz` on `mac/600-c6-trees`, with its README and sha256): the
lib-unit exports, std-iface-native, the deps' interfaces, core-attrs and std-names, put to `bin/rust-front rsi-build --native-lib`
under `RF_NATIVE_IFACE=1`, `RF_NATIVE_NAMES`, `RF_EXTRA_IFACE` and `LIB_UNIT_DIR`, one sample per process (`RF11_BATCH=1`), all six
in one `RF11_WORK`. Never `--front pack` (its C1 would contradict the eval record), and never a front that a check builds itself
(no native interface, so C4 is not own). The VM measures each sample's N per slice. A sample is recorded own only at N 0, from the
head of a slice and its snapshot's kit.

**The script.** `/root/arbace/.tmp/runs/rust-c6-record.sh TREE KIT BASE` (queue 600; scratch, not committed) makes or reuses the
worktree `.tmp/worktrees/c6-rec-<BASE's 9>` detached at BASE (a `--record` run requires it clean). It links a stage 0 of BASE's
pins and checks the tree (its `base.sha256` must be BASE's `test/rust/runtime/ir.sha256`, and its `ir/` must match `ir.sha256`). It
also checks the kit's MANIFEST, runs the kit's rsi-build, and then runs four checks, each a job under `bin/heavy-lock`:

| run | command (with `RSI_FRONT_DIR` the kit's front) | writes in `test/rust/` |
|---|---|---|
| pinned-eval | `bin/rsi check --front own --corpus samples --record` | `check-linux-amd64.edn`, `check-times-linux-amd64.edn`, `eval-inputs-linux-amd64.edn` |
| pinned-aot | `bin/rsi check --aot --front own --corpus samples --record` | `check-aot-linux-amd64.edn`, `check-aot-times-linux-amd64.edn`, `aot-inputs-linux-amd64.edn` |
| own-eval | `bin/rsi check --std own --front own --corpus samples --record` (`RSI_STD_OWN_DIR` the tree) | `check-own-std-linux-amd64.edn`, `check-own-std-times-linux-amd64.edn`, `eval-inputs-own-std-linux-amd64.edn` |
| own-aot | `bin/rsi check --std own --aot --front own --corpus samples --record` | `check-aot-own-std-linux-amd64.edn`, `check-aot-own-std-times-linux-amd64.edn`, `aot-inputs-own-std-linux-amd64.edn` |

After the four runs the script runs `bin/crops-score --crop rust`, then `--record` (rewriting `test/crops/scores.edn`), then
`--judge --strict`. It commits nothing. The whole run takes about 7 hours (rsi-build 1 to 2.5 h, each eval about 45 min, each AOT
about 2 h 15 min). `--probe SAMPLE` checks the plumbing on one sample and records nothing.

**The dry run.** `--dry` puts every record into `WT/.tmp/c6/dry-records` (`RSI_RECORD_DIR`, seeded with BASE's records). It then
copies the dry inputs into `test/rust/` for crops-score's run alone and restores them afterwards, and it leaves `scores.edn` as it
is. The expected scores below were computed without any run. The records were copied, edited to the expected values, and
committed as a dangling commit object (a temporary `GIT_INDEX_FILE`, `git write-tree`, `git commit-tree -p HEAD`: no branch, no
working-tree change), which was scored with `bin/crops-score --ref SHA --crop rust` (`crops.score` reads a ref's records through
git). The C2 scenarios set C2 and C3 `:own` in both inputs files for the samples named, and the own-std files have every sample's C6
`:own`.

**Expected scores** (base `12ed0bdfd`; today eval 0.5, AOT 0.5, independence 0.8000):

| scenario | eval | AOT | independence | change |
|---|---|---|---|---|
| a. unwind and panics own in C1-C7, the other four not | 0.667 (2 of 6) | 0.667 | 0.8667 | +6.67 points |
| b. all six own | 1.0 | 1.0 | 1.0000 (0.999993: the judge's 0.99996) | +20.00 points |

Each sample owned in both cells adds (0.5/6) x 2 / 5 = 3.33 points. The Mac's "+6.67" for unwind and panics at N 0 with C6
recorded holds. It needs C6 `:own` for those two in **both** own-std inputs files (eval and AOT) and C2 and C3 `:own` in both
pinned inputs files. A sample own in only one cell adds 1.67 points.

**Before the record commit.** `bin/rsi` refuses `--record` unless every case passes. Then run `bin/reap` (its matrix is unchanged
while the samples stay 6 of 6; `bin/reap --record` only if a check's results moved), `bin/crops-score --judge --strict` (against
the rewritten `scores.edn`) and `bin/records-check`, which has no Rust pair but is cheap. The commit holds the twelve files above
that changed (the own-std ones are new) and `test/crops/scores.edn`. Its message names BASE, the kit's and the tree's paths and
sha256 on `mac/600-c6-trees` (the kit is not committed: these are what make the record reproducible), and each sample's N and
std.tsv rows. In the gate the commit touches `test/rust/` (`:crop-paths :rust`), which wakes the crop's essential steps
(rust-read-essential, rust-front-essential, rust-core-essential, rsi-shim-essential) besides the core's `reap` and `crops-score`
(`test/rust/*.edn` among their inputs). The pinned records are judged by the weekly `rsi-check` samples parts and `rsi-aot`'s
weekly samples part, which judge results only, not inputs. The records belong at BASE's code. The branch is the main session's
call: a branch from BASE, merged into the train (n2) like any record branch, so that the essential gate's `crops-score` passes at
the merge.
