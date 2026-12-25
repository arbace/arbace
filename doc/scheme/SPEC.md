# Scheme forms: the spec of repr/scheme (SM1)

Status: SM1, 2026-10-30. The spec of Scheme as Arbace forms for R6RS (SC1 (a)): the lexical syntax and the core
language. The decisions are doc/scheme/SCHEME-SURVEY.md's SC1-SC14 as recommended, "Decided (2026-10-30)"; what
this spec had to choose beyond them is SC20 onward ("As built: SM1, SM2"). The reader and the printer
(`arbace.repr.scheme`) are SM2's and follow this text; `bin/repr-scheme spec-check` reads the examples below with
the reader and requires the forms equal.

Words: *Scheme forms* are Scheme data spelled so that Arbace's reader (the Clojure reader, `read`, not strict EDN)
reads them back to the same datum; *the reference* is Chez Scheme 10.3.0 in R6RS mode; *a datum* is what Scheme's
`read` returns.

## 1. What a form is

A Scheme program is a sequence of data. A file's forms are its top-level data in order, each a *form*; nothing is
wrapped, and a form says nothing of what it means: `(define x 1)` is a list of two symbols and a number, as in
Scheme. Meaning is the expander's and the evaluator's (SM4, SM5), which read forms as data and tell code from
datum by context, as Scheme does.

The forms are held in `.ae` files, one top-level datum a line group, each form readable by `read`. A form is one of:

| a Scheme datum | its form |
|---|---|
| a boolean | `true`, `false` |
| the empty list | `()` |
| a proper list | a list |
| an improper list `(a b . c)` | `(scm/dot (a b) c)`: the proper prefix, then the tail |
| a vector | a vector `[...]` |
| a bytevector | `(scm/bytevector 1 2 3)` |
| a character | a Clojure character, or `(scm/char N)` |
| a string | a string |
| a symbol | a Clojure symbol, or `(scm/sym "name")` |
| an exact integer | a long, or a BigInt (`123N`) |
| an exact rational | a ratio `1/2` |
| a flonum | a double, or `(scm/flonum "+inf.0")` |
| a complex number | `(scm/complex RE IM)` |

Nothing else is a form: `nil` is no Scheme datum, a Clojure map, set, keyword or regex is none either. A list
whose first element is the symbol `scm/dot`, `scm/sym`, `scm/char`, `scm/flonum`, `scm/complex` or
`scm/bytevector` is one of the spellings above and never a Scheme list, because a Scheme symbol that contains
`/` is spelled `(scm/sym "...")` (3.2), so no Scheme list starts with a bare symbol of that form.

## 2. The reader's job

`repr/scheme read` takes R6RS lexical syntax (report chapter 4, appendix) as Chez reads it in its R6RS mode, and
gives forms. The comments are not data and are dropped in `:lines`: `;` to the end of the line, nested `#| |#`,
`#;` and the datum after it. So are the directives `#!r6rs`, `#!fold-case`, `#!no-fold-case` and `#!chezscheme`, which act
on reading (`#!fold-case` folds the case of identifiers and character names, 12; `#!r6rs` selects the mode, 6;
`#!chezscheme` is taken and changes nothing, 12). `[` `]` read as the list
brackets `( )`. `:full` (SM3) will keep every one of these in a layer beside the forms.

Examples (Scheme text, then its forms; `bin/repr-scheme spec-check` reads the first with the reader and compares
with the second read by `read`):

```scheme
(define (f x) (if (< x 2) x (+ (f (- x 1)) (f (- x 2)))))
```
```forms
(define (f x) (if (< x 2) x (+ (f (- x 1)) (f (- x 2)))))
```

```scheme
'(a . b) '(1 2 . 3) '() `(x ,y ,@z)
```
```forms
(quote (scm/dot (a) b)) (quote (scm/dot (1 2) 3)) (quote ()) (quasiquote (x (unquote y) (unquote-splicing z)))
```

```scheme
#(1 #(2)) #vu8(0 255) "tab\there" #\a #\space #\x41 #\x1F600
```
```forms
[1 [2]] (scm/bytevector 0 255) "tab\there" \a \space \A (scm/char 128512)
```

```scheme
[let ([x 1]) x] #;(hidden) visible #| block #| nested |# |# next
```
```forms
(let ((x 1)) x) visible next
```

## 3. The spellings

### 3.1 Quotation and syntax quotation

`'x` `` `x `` `,x` `,@x` are `(quote x)`, `(quasiquote x)`, `(unquote x)`, `(unquote-splicing x)`, plain lists.
`#'x` `` #`x `` `#,x` `#,@x` are `(syntax x)`, `(quasisyntax x)`, `(unsyntax x)`, `(unsyntax-splicing x)`. The
reader abbreviates nothing back (Chez's `write` prints `(quote a)`, 7).

### 3.2 Symbols

Scheme symbols are case sensitive. The symbol named `name` is the Clojure symbol `name` when its characters are
all ASCII letters, digits or one of `! $ & * + - . < = > ? _`, its first character is not a digit, it does not
start with `+`, `-` or `.` followed by a digit, it is not `.` alone and not `nil`, `true` or `false`; the
Clojure reader then reads it back as that symbol (the check validates the rule against the reader). Every other
symbol is `(scm/sym "name")`: `a/b`, `a:b`, `1+`, `λ`, `a b` (written `a\x20;b` in R6RS), the empty symbol
`(scm/sym "")`. R6RS's `...`, `+`, `-`, `->x` are bare.

```scheme
ABC ... -> ->x + - a\x20;b \x31;23 lambda
```
```forms
ABC ... -> ->x + - (scm/sym "a b") (scm/sym "123") lambda
```

### 3.3 Characters and strings

A character with scalar value below U+10000 is a Clojure character; above, `(scm/char N)` with N decimal. A
Scheme string is a string of the same characters; a character above U+FFFF is its UTF-16 pair in the form (the
runtime's strings are runes, SC8 (a): the conversion is the evaluator's boundary). A character is never a
surrogate (R6RS: a scalar value), in strings or as `#\x`.

Characters are read by name (`nul alarm backspace tab linefeed newline vtab page return esc space delete`,
case sensitive), by `#\xHEX`, or as the character after `#\`; strings by the escapes `\a \b \t \n \v \f \r \"
\\`, `\xHEX;` and the line continuation `\<intraline whitespace>*<line ending><intraline whitespace>*`.

### 3.4 Numbers

Exact integers are longs, or BigInts beyond a long (`12345678901234567890N`); exact rationals are normalized
ratios (`6/4` is `3/2`, `4/2` is `2`); flonums are doubles. `+inf.0`, `-inf.0` and `+nan.0` have no Clojure
spelling: `(scm/flonum "+inf.0")`. `-0.0` is Clojure's `-0.0` (the comparison tells it from `0.0`). Prefixes
`#x #b #o #d #e #i` (either order) are read and the value is the form: `#e1.5` is `3/2`, `#x-ff` is `-255`,
`#i1/3` is `0.3333333333333333`.

A complex number whose imaginary part is not an exact zero is `(scm/complex RE IM)` with both parts exact or both
flonums, as Chez holds them (`1+2.5i` reads as `1.0+2.5i`); `1+0i` is the real `1`, `+i` is `(scm/complex 0 1)`,
`+inf.0i` is `(scm/complex 0.0 (scm/flonum "+inf.0"))`. A polar number `r@a` is read to rectangular (inexact)
unless `a` is an exact zero. Complex numbers are read here and deferred as a class in the evaluator (SC7 (a)).

```scheme
1/2 6/4 -3 #xff #e1.5 1e3 -0.0 +inf.0 1+2i 1.5-2.5i +i 12345678901234567890
```
```forms
1/2 3/2 -3 255 3/2 1000.0 -0.0 (scm/flonum "+inf.0") (scm/complex 1 2) (scm/complex 1.5 -2.5) (scm/complex 0 1) 12345678901234567890N
```

### 3.5 Booleans

`#t #f #true #false` (and `#T #F`) are `true` and `false`. The empty list is `()`, never `nil`.

### 3.6 Nothing the reader cannot say

Datum labels (`#0=`), `#u8(` and the Chez-specific `#!eof`, `#!bwp`, `#{...}`, `|a b|` symbols, `{`, `#[`, `#%`
are refused in R6RS mode (6); the cyclic data they make are never forms.

## 4. Positions

`read` keeps, beside each top-level datum, its start and end offset in the text (Chez's `bfp` and `efp`: counted
in characters, scalar values, not UTF-16 units). In `:lines` positions are the reader's result beside the forms
(`{:off [start end] :form f}`), not inside them: metadata on lists would enter the equality of data (SC12 (a)).
A nested datum's position is SM3's (`:full`).

## 5. The core language as forms

The expander (SM4) produces, and the evaluator (SM5) and the AOT (SM7) consume, forms of the core language. Since
SM4 they are what psyntax's builders build (`scheme/psyntax/builders.ae` with Arbace's options, `config.ae` and
`patches.edn`: no annotations, `case-lambda` for every procedure, `letrec*`, no `library-letrec*`, no global
`define`), as `bin/si expand` prints them; doc/scheme/SCHEME-SURVEY.md, "As built: SM4".

| core form | shape |
|---|---|
| constant | `(quote d)` (psyntax quotes every constant; a self-evaluating datum unquoted is a constant too) |
| reference | a symbol: a lexical variable when a binder above binds it, else a location (a library's global) |
| primitive | `(primitive name)`: the procedure the host's runtime provides as `name` (`car`, `+`, `make-record-type-descriptor`) |
| `case-lambda` | `(case-lambda (FORMALS body) ...)`, FORMALS a list of symbols, a symbol or `(scm/dot (a b) rest)`; also each `lambda` |
| `if` | `(if test then else)` |
| `set!` | `(set! id expr)`, a lexical variable or a location |
| `begin` | `(begin expr ...)` |
| `letrec`, `letrec*` | `(letrec ((id init) ...) body)`, `(letrec* ...)` |
| application | `(operator operand ...)` |

The unspecified value is `((primitive void))`. A top-level program is one `letrec*` whose bindings are its
definitions and, for each expression between them, a binding of a fresh variable (`dummy.N`); a library's invoke
code binds its definitions by `letrec*` and assigns each export's location by `set!`. Lexical variables are
gensyms, printed `NAME.N` (numbered in the order met, never the name of a free symbol of the form; SC43).

A top-level program is `(import ...)` then body forms; a library is `(library (name version?) (export ...)
(import ...) body ...)`, with the report's export and import specs (`rename`, `only`, `prefix`, `for`). Derived
forms (`define`, `let`, `let*`, `do`, `case`, `cond`, `and`, `or`, `when`, `unless`, `let-values`,
`define-record-type`, `guard`, `parameterize` as Chez has it) stay as written in the forms and are the
expander's to expand; there is no node kind for them here.

```scheme
(library (counter (1))
  (export make-counter)
  (import (rnrs))
  (define (make-counter)
    (let ([n 0]) (lambda () (set! n (+ n 1)) n))))
```
```forms
(library (counter (1))
  (export make-counter)
  (import (rnrs))
  (define (make-counter)
    (let ((n 0)) (lambda () (set! n (+ n 1)) n))))
```

```scheme
(define-record-type point (fields (immutable x) (mutable y)))
(let loop ([i 0] [acc '()]) (if (= i 3) (reverse acc) (loop (+ i 1) (cons i acc))))
```
```forms
(define-record-type point (fields (immutable x) (mutable y)))
(let loop ((i 0) (acc (quote ()))) (if (= i 3) (reverse acc) (loop (+ i 1) (cons i acc))))
```

```scheme
(case-lambda [() 0] [(x) x] [(x . rest) (apply + x rest)])
```
```forms
(case-lambda (() 0) ((x) x) ((scm/dot (x) rest) (apply + x rest)))
```

## 6. The mode of the reference

Chez has two readers: its default one, which accepts extensions (`|a b|`, `{`, `#!eof`, `1+` and `+a` as
symbols, `#3(a)`, datum labels), and the R6RS reader that `#!r6rs` selects, which refuses them. This spec's
reader is the second: the check reads every file in Chez after a `#!r6rs` directive (the dump takes the seven
characters off its offsets), so a file with an extension is *refused* by both, and the refusal is judged by
class (8). Chez's default mode is a possible later layer (SC20).

In R6RS mode the delimiters of a token are whitespace, `( ) [ ] " ;` and `#`; the characters `' ` , { } |` inside
a token are errors; an identifier is an `<initial>` then `<subsequent>*` or one of the peculiar identifiers `+`
`-` `...` `->...`, with inline hex escapes `\xHEX;` anywhere (and the `;` of an escape is no comment); initials
and subsequents are the report's, over the general categories of the Unicode Character Database 16.0.0 (since
SCS9 (c): `arbace/repr/scheme/unicode.ae`, generated by `bin/repr-scheme ucd gen` from the database pinned by
`test/scheme/ucd.edn`; before, Chez's answers, the same ranges), checked against the report's classes by an
exhaustive scan of the scalar values (9). So is the whitespace, R6RS 4.2.1's `<whitespace>` (tab, line feed, line
tabulation, form feed, carriage return, next line, Zs, Zl, Zp) and `<intraline whitespace>` (tab, Zs) in a string's line
continuation (since SCS13 (b), the same file and si's `go/arbace/scm/unicode.ae`; before, Java's `Character/getType` and
Go's `unicode` tables, equal to it), checked by the whitespace scan (9).

## 7. The printer, `:lines`

`repr/scheme print` writes forms as Scheme text: Chez's `write` of each datum, one datum a line, with no layout of
its own; `--layout` (11) lays them out. Chez's choices, which the check compares to the byte:

- strings: `\"` `\\` and the escapes `\a \b \t \n \v \f \r`; every other character below U+20, U+7F, U+85 and U+2028 as
  `\xHEX;` (upper case); everything else as it is;
- characters: `#\nul #\alarm #\backspace #\tab #\newline #\vtab #\page #\return #\esc #\space #\delete`, `#\xHEX`
  for 1-6, E-1A, 1C-1F, 85, 2028, otherwise the character itself;
- symbols: the characters that are not `<subsequent>` (`<initial>` first) as `\xHEX;`, so `a b` is `a\x20;b` and `-a`
  is `\x2D;a`; `||` for the empty symbol; `+`, `-`, `...` and `->x` as they are;
- numbers: integers and ratios in decimal; flonums by the shortest digits that read back (Java's, with Chez's
  layout): positional from 0.001 to below 1e10 (`0.001`, `1000000000.0`), else exponent form without a sign or
  padding (`1e10`, `1.5e-7`), a subnormal with `|` and its bits of precision (`5e-324|1`); `+inf.0 -inf.0 +nan.0`;
  complex `RE+IMi` with the sign of the imaginary part always written (`0+1i`);
- `#t #f`, `#(a b)`, `#vu8(1 2)`, a quote form as the list `(quote a)`, an improper list `(a . b)`.

Since SCS17 (c) (the user, 2026-11-09) the escapes are si's stated rules, each with an id, over the Unicode Character
Database 16.0.0's categories (R6RS 4.2.7 gives `write` none; these are Chez Scheme 10.3.0's choices, measured equal over
every scalar value, and what si's printer and repr/scheme's write):

| id | the rule |
|---|---|
| `:print-string` | in a string, `"` and `\` are written `\"` and `\\`, U+0007 to U+000D by their mnemonic escapes `\a \b \t \n \v \f \r`, and every other character that is a control of the ASCII range (a character of Cc below U+0080: U+0000 to U+001F, U+007F) or starts a `<line ending>` (R6RS 4.2.1: U+0085 next line, U+2028 line separator) as `\xHEX;`, HEX the scalar value in upper case without leading zeros; every other character as itself (U+2029, Zp, is no `<line ending>`: as itself; U+0080 to U+009F, Cc, as themselves) |
| `:print-char` | a character is written by its name when it has one (`#\nul #\alarm #\backspace #\tab #\newline #\vtab #\page #\return #\esc #\space #\delete`), else as `#\xHEX` when it is a control of the ASCII range or starts a `<line ending>`, else as `#\` and itself |
| `:print-symbol` | a symbol's name is written as it is, but each character that is no `<subsequent>` (the first: no `<initial>`) as `\xHEX;`, by the reader's classes (6, generated from the same database); a `<peculiar identifier>` (`+`, `-`, `...`, `->` and what follows it, its characters `<subsequent>`) as it is; the empty name as `\|\|` |

The tables are generated from the rules by `bin/repr-scheme ucd gen` (`arbace.repr.scheme.ucd`: `arbace/repr/scheme/unicode.ae`'s
`string-hex?` and `char-hex?`, si's `unicode.ae`'s `IsStringHex` and `IsCharHex`), and the check judges the four printing scans
(9) by the rules stated a second time in `arbace.repr.scheme.report` (`written-escaped-in-string?`, `written-hex-char?`,
`written-escaped-symbol-first?`, `written-escaped-symbol-rest?`), no dump read; `bin/repr-scheme report-scans` (by hand) holds
the rules to Chez's recorded scans and reads each written text back by the report's grammar.

## 8. Errors

A text Chez refuses is refused. The reader's error is `{:class K :message S :at N}`; the classes are those of
`arbace.repr.scheme.check/chez-classes`: `:unexpected-close`, `:unexpected-eof`, `:bad-dot`, `:invalid-sharp`,
`:bad-char-name`, `:bad-string-escape`, `:bad-number`, `:bad-bytevector`, `:bad-symbol`. The check requires Chez's
message to fall in the same class as the reader's error; the data before the error are compared too. Messages
and offsets of an error are informational (Chez reports positions its own way).

One refusal is Arbace's own, with no class of Chez's (queue 829, after-tag 39; doc/VENDOR-NOTES.md, hand change 40): a datum
nested deeper than `arbace.repr.scheme.read/max-nest` (2,000 data being read around it) is refused with the class
`:nest-limit`, where the compiled reader recursed until Go's fatal stack overflow (a list about 92,000 deep on stage 0; Chez reads
it). The deepest text of the corpora nests 49 deep; no record holds the class. The bound was 10,000 until leftovers-1222 row 25:
where stage 0 evaluates the reader's source (a source newer than the seed's), the evaluator's depth (`Evaluator/MAX_DEPTH`, 10,000
calls, three a level) ended a list of 3,330 from `bin/repr-scheme read` with a StackOverflowError, not `:nest-limit`. **Decision
(built as recommended, not ruled):** 2,000, a third of that depth left to the callers; the alternative, an explicit stack in
`read-datum`, `read-datum*` and `read-seq`, keeps 10,000 at the cost of rewriting the reader's recursion. `repr-scheme check`'s
nest-test reads a list `max-nest` deep and refuses one level more, on whichever reader runs it.

## 9. The oracle and the check

`tools/schemedump/dump.ss` (Chez 10.3.0, `chez --script`) reads files after `#!r6rs` with Chez's own `read` and
writes one map a file: `{:file F :mode :r6rs :data [{:off [S E] :form FORM :write "TEXT"} ...] :error {...}}`.
FORM is the datum spelled in the forms of 1-3 by an independent implementation in Scheme; TEXT is Chez's `write`.
`--scan KIND` writes the ranges of the code points for which a lexical or printing predicate holds
(`whitespace`, `ident-initial`, `ident-subsequent`, `string-escaped`, `char-hex`, `symbol-escaped-first`,
`symbol-escaped-rest`).

`bin/repr-scheme check` compares, per file or probe: E-tree (the forms equal, lists apart from vectors, exact
from inexact, flonums by bits), E-off (the datum's offsets), E-write (the printer's text equal to Chez's), E-error
(the same class), and per scan the ranges equal. A difference not in `test/scheme/check-known.edn` fails, and so
does a listed one that no longer occurs.

Since SCS5 (b) a probe is judged by the report instead of Chez's dump wherever the report decides it:
`arbace.repr.scheme.report` reads the text by R6RS 4.1-4.3's grammar rule for rule, apart from the reader, its numbers
by exact arithmetic (an inexact one the binary64 nearest its exact value, ties to even, by its own conversion), and the
check compares Arbace's reading with it: E-tree, E-off, the count, E-error (an error where the grammar has no
production; a run that is no lexeme any of the token classes) and E-write as a property (each datum written and read
back the same datum). The report leaves `#!<identifier>` (4.1), an exact ratio with a zero denominator, `#e` on an
infinity or a NaN, a mantissa width below 53 or with `#e`, a complex number of mixed exactness and a polar number but
for an exact zero angle to the implementation: those probes, and the 37 where Chez's R6RS mode reads past the grammar
(`test/scheme/report-chez.edn`), are judged by their dump. `bin/repr-scheme report-check` compares the three readings.

Since SCS7 (c) a corpus file is judged the same way (`arbace.repr.scheme.check/judge-file`): by the report wherever it
decides the whole text, else (a datum it leaves to the implementation, or a rule of `test/scheme/report-chez.edn` naming the
file) by its dump. Since SCS9 (c) the three reading scans (`whitespace`, `ident-initial`, `ident-subsequent`) are judged
by the report's character classes over the Unicode Character Database 16.0.0 (`arbace/repr/scheme/category.ae`,
generated from the pinned database), no dump read; the four printing scans stay judged by their dumps (`write`'s
choices are the implementation's). `bin/repr-scheme report-scans` compares the report's classes with Chez's recorded
scans (equal: Chez 10.3.0's data are 16.0's; `test/scheme/report-scans.edn`). Since SCS10 (b) the report applies si's
choices (12) where R6RS defers, so the probes and files they decide are judged without a dump too; the polar numbers
stay on their dumps.

## 10. The corpora

`test/scheme/corpora.edn`: Racket's R6RS tests (`racket/r6rs`, `r6rs-test/tests`, Apache-2.0 OR MIT), Larceny's
`test/R6RS` (`.sch`), Chibi Scheme's R7RS tests (BSD-3-Clause; the file is R7RS, which Chez refuses: the corpus
of refusals, and SM8's suite) and go-whim's whimsical (read in place, pinned by tree hash), each file pinned by
SHA-256; fetched by `bin/repr-scheme corpus fetch` into `.tmp/scheme/corpora/`. The probes
(`test/scheme/probes.edn`): SCHEME-SURVEY 2.4's, batteries of tokens (prefixes by bodies of numbers, the report's
character names, delimiters, comments, dots), 3,000 random numbers and exhaustive character classes.

## 11. `:full` and the layout printer

**`:full`** keeps what the forms leave out, so that the text prints back byte for byte. The forms are those of
`:lines` (1-3); beside them is the *layer*, a tree of nodes parallel to the forms, one per datum, `(arbace.repr.scheme.read/*full*)`:

| node | for | holds |
|---|---|---|
| `[pre sp]` | an atom (symbol, number, boolean, character, string) | `pre`, the atmosphere before it; `sp`, its spelling when that is not Chez's `write` of the form (`#true`, `#\x41`, `1.50`, `"s\x41;t"`, `Foo` under `#!fold-case`), else `nil` |
| `[pre :q prefix inner]` | a quote form | the prefix text (`'` `` ` `` `,` `,@` `#'` `` #` `` `#,` `#,@`), the node of the datum after it |
| `[pre :l open kids close-pre close]` | a list, vector or bytevector | `open` is `(`, `[`, `#(` or `#vu8(`; `kids`, one node a datum; the atmosphere before the closer and the closer |
| `[pre :d open kids dot-pre tail close-pre close]` | a dotted list | the nodes before the dot, the atmosphere before the dot, the node of what follows it (a list, when the tail was spliced: `(a . (b c))`), the closer |

*Atmosphere* is the text between data: whitespace, `;` comments, nested `#| |#` comments, `#;` with the datum it
comments out, and the directives `#!r6rs`, `#!fold-case`, `#!no-fold-case`, all as text. The layer ends with the
text after the last datum: all of the remainder when the reader stopped at an error, so a refused text also prints
back. Printing walks the forms and the layer together: atmosphere, then the spelling or `write` of the atom, then
the brackets, and for a dotted node the remaining items rebuilt as the reader would have formed them.

The `.ae` file of a text in `:full` is its forms, one a line as `read` writes them, then one last line
`#_(scm/layer {:nodes [...] :end "..."})`, which the Clojure reader skips: a file in `:full` reads as the `:lines`
forms. `read --full`, `print --full`.

**The layout printer** (`print --layout`) writes forms as a person writes Scheme, with no comments. A datum that
fits in 80 columns is one line; quote forms are abbreviated (`'x` `` `x `` `,x` `,@x` `#'x`), which reads back as
the same forms. A datum that does not fit is broken by its head: `define`, `lambda`, `let` (two arguments for a named
let), `let*`, `letrec`, `letrec*`, `let-values`, `when`, `unless`, `case`, `guard`, `parameterize`, `do` (two),
`syntax-case` (two), `library`, `define-syntax`, `define-record-type`, `syntax-rules` and the others of
`arbace.repr.scheme.layout/body-forms` keep that many arguments on the line and indent the rest by two; any other
call with a symbol head up to 18 characters aligns its arguments under the first one (longer: indented by two); a
list headed by a non-symbol aligns its items under its first; a vector or bytevector of atoms is filled to the
width. A dotted tail is a line of its own, `. tail`. Top-level data are separated by a newline, and a blank line
when either takes more than one line. The reading of the layout is the same forms (`tree=`), and the layout of
those forms is the same text (idempotent): both are checked by `roundtrip`.

## 12. si's choices where the report defers

R6RS leaves some readings to the implementation (4.1, 4.2.8, 11.7.4.1). si's reader makes these choices, stated
as rules that `arbace.repr.scheme.report` applies (SCS10 (b); each has an id, which `read-all` reports as
`:choices`; with `*choices*` bound false the report alone leaves them undecided):

| id | where R6RS defers | si's choice |
|---|---|---|
| `:mixed-exactness` | a complex number whose parts differ in exactness (`1+2.5i`; an exact zero imaginary part makes it a real, the report's rule) | both parts inexact, an exact part its nearest binary64 (si's tower, SM5): `1.0+2.5i`; `+inf.0i` is `0.0+inf.0i` |
| `:ratio-over-zero` | an exact ratio with a zero denominator | exact (`1/0`, `#e1/0`, `#x1/0`): no number, so a syntax violation (the run is no lexeme); inexact (`#i1/0`): the binary64 quotient, `+inf.0` or `-inf.0` by the numerator's sign, `+nan.0` for `0/0` |
| `:exact-naninf` | `#e` on an infinity or a NaN (no exact equivalent, 11.7.4.1) | no number, a syntax violation (`#e+inf.0`, and a complex number with such a part) |
| `:mantissa-width` | a mantissa width below 53, or with `#e` | read and ignored: si's flonums have 53 bits, the greater precision 4.2.8 allows (`1.5\|10` is `1.5`); with `#e` the exact value of the digits (`#e1.5\|53` is `3/2`) |
| `:fold-case` | `#!fold-case`, `#!no-fold-case` (4.1's `#!<identifier>`) | directives, as R7RS 2.1 names them: after `#!fold-case`, until `#!no-fold-case`, the identifiers and the character names are folded by full case folding (since SCS12 (c): the Unicode Character Database 16.0.0's `CaseFolding.txt`, its C and F mappings, the Turkic T left out, as R6RS's `string-foldcase` and Chez: `ẞ` to `ss`, `ﬁx` to `fix`, `ΣΑΣ` to `σασ`; `#\SPACE` is `#\space`; `arbace/repr/scheme/casefold.ae` and si's `unicode.ae`, generated by `bin/repr-scheme ucd gen`); the `x` of `#A` is not folded (`#\X41` stays an error); a port keeps the directive between reads (si's runtime) |
| `:hash-bang` | any other `#!<identifier>` but `#!r6rs` | `#!chezscheme` is taken and changes nothing (since SCS12 (c); the reading stays R6RS's, so an extension after it, `#!chezscheme \|a\|`, is still a violation: Chez reads its own syntax there and si's runtime its R7RS one, classed `:chezscheme-extensions`); any other a syntax violation (R6RS mode alone: `#!eof`, `#!bwp`) |
| `:polar` | a polar number `m@a` but for an exact zero angle (`m@0` is `m`, the report's), 11.7.4.1's transcendental functions | since SCS14 (b): an exact zero magnitude is the exact `0` (`0@2`, `#e0@2`); with `#e` any other is no number, a syntax violation (`#e1@2`: no exact equivalent); else `m cos a + i m sin a` in binary64: each part's nearest binary64 taken (an exact `2` is `2.0`), the cosine and the sine of the angle correctly rounded (the binary64 nearest the exact value), each product rounded once (`1@2` is `-0.4161468365471424+0.9092974268256817i`, `#i0@2` is `-0.0+0.0i`, `1@1e500` is `+nan.0+nan.0i`); the report computes the cosine and the sine by integer arithmetic with a proven error bound (`arbace.repr.scheme.report`'s `cr-cos`, `cr-sin`) |

Where Chez reads past R6RS's grammar (SCS18 (b), the user 2026-11-09; `test/scheme/report-chez.edn`'s three rules before), si's
choice is the report, not Chez: both readers refuse a `<naninf>` not in lower case (`+INF.0`, `#i-NaN.0`: 4.2.1 spells `inf.0`
and `nan.0`), a `<mantissa width>` after a radix other than 10 (`#x1|53`: only `<decimal 10>` takes one), and end a prefixed
number's token at a `#` (a `<delimiter>`: `#e1#t` is `1` and `#t`, where Chez keeps the R5RS digit placeholder and refuses the
token); in R7RS's syntax (si's `#!r7rs` and string ports in R7RS mode) and with Chez's own lexical syntax (`SI_CHEZ_LEXICAL`,
the mats) si's runtime reads as before. Since SCS19 (b) (the user, 2026-11-09) `string->number` follows the reader (R6RS 11.7.4.3: the
same syntax): in R6RS's syntax it answers `#f` for `+INF.0`, `#i-NaN.0`, `#x1|53`, `#b1|53` and `#e1#` (the same `r6rsRefused`); in
R7RS's syntax, with Chez's lexical syntax and with the extended third argument (`(string->number s 10 #t)`, SMR4) it takes Chez's. Each is classed against Chez in `test/scheme/choices.edn` (`:chez-naninf-case`,
`:chez-radix-mantissa-width`, `:chez-hash-after-prefixed-number`, with the 37 probes they cover; cases with `:rule :grammar`, no
choice applying), `report-check` holds those probes to differ from Chez's dumps, and the check judges them by the report.

Left to Chez's dumps: an exact exponent beyond the implementation's limits (no probe has one). `test/scheme/choices.edn`
holds cases of each choice with Chez's and si's runtime reader's readings, recorded by hand. Since SCS12 (c) the folding,
the character names and `#!chezscheme` agree three ways (SCS10's three classes are gone); two classes remain:
`:chezscheme-extensions` (an extension after `#!chezscheme`, above) and `:polar-last-bit`, a polar number's part one unit
in the last place off the correctly rounded value, which the test verifies is no more: repr/scheme's reader takes its
cosine and sine from jrt's `StrictMath` (fdlibm's algorithms) and Chez from its C library (musl's, fdlibm's descendant),
both within one ulp but not correctly rounded everywhere; si's runtime (Go's `math`) agreed with the correctly rounded
values on 2,008 sampled angles. A case where repr/scheme's reader reads otherwise than the report names its class
(`:reader-class`). `bin/repr-scheme check` runs `choices-test` over them, and `report-check` compares the choices' cases
among the probes and files with Chez's dumps (they agree: the probes' polar numbers are `1@2`'s, `#i0@2`'s and
`1@1e500`'s, Racket's `base.sls` has `1.1@2.2`).

## 13. (chezscheme)'s printer parameters

si's printer (go/arbace/scm's `WriteValue`) honours `print-radix` and `print-vector-length` as Chez 10.3.0 does (scheme-params-1224,
the row `si/chez-printer-params`, its golden Chez's own output): under a radix `write` gives each number, and each element of a
bytevector, fxvector or flvector, with its prefix (`#b`, `#o`, `#x`, else `#36r`; a flonum with no exponent
above radix 10, however many digits, as `number->string`; none before an infinity or a NaN, nor before a complex
number that begins with one) and `display` its digits alone; under `print-vector-length` `write` gives a vector's length and its last
run once (`#5(1 2 3)`, `#2vu8(1)`, `#0()`), `display` the whole vector. The two are the runtime's own state, set by the parameter's
filter (`$print-check!` with a name and a value), so every printer of si sees them, R7RS's too.

It reads neither of Chez's two limits. `print-length` and `print-level` take Chez's values (`#f` or a count), and a print they would
change is refused by name, an `&assertion` whose who is the limit and whose message is "si's printer does not carry this limit":
a list, vector or bytevector longer than `print-length` (under `print-vector-length` the elements written count, `#3(17)` one); one nested deeper than `print-level` (the outermost at depth 1; an empty
vector or bytevector there is printed, as Chez prints it; a box counts). They are `write`'s alone: `display` (and `~a`) prints in
full under them, as Chez's does (main's reading against the pinned Chez, F1, F2). A box's content is
checked one level down, and a sublist shared by two places is checked at each (crops-silent-1223 and its review's T3 and T4).
The check is the runtime's: (rnrs)'s `write`, `display` and `put-datum`, and so `format`, `printf`,
`fprintf` and `pretty-print`, call (chezscheme)'s `check-print` before they print once one of the two has been given
a value other than its default (`$print-check!`, a primitive of `(psyntax system $all)`); a program that never sets one prints at
no cost, and (chezscheme) exports (rnrs)'s own printers, so the two libraries' printers import side by side (the
review's T1 and T2).

A box of (chezscheme) is written `#&v`, `equal?` and `equal-hash` go by what it holds, and `record?` is `#f` of it (it is a record of
si's underneath: `record-rtd` of one names it `not a non-opaque record instance`, Chez `not a record`). The reader takes no `#&`, by name.

A syntax object (psyntax's `stx` record) is written and displayed `#<syntax DATUM>`, its expression as `syntax->datum` strips it, written
or displayed as the printer was asked (scheme-ordinary-1225, row `si/syntax-print`, Chez's output), not as the record with its marks
and substitutions. Named limits: Chez adds the source position of a datum it read from a file (`#<syntax 1 [line 20, char 26 of
f.sps]>`), si keeps none (its reader makes no annotations); and psyntax's own reports keep their wording, `not an identifier with
irritant #<syntax 7>` where Chez says `#<syntax 7> is not an identifier` (one kind of error to the check, `:not-an-identifier`).
The review's cures (row `si/syntax-print-2`, Chez's output): DATUM is what `syntax->datum` gives, so under the top mark a syntax object
a program put inside a datum stays one, `#<syntax (1 #<syntax y>)>`; in a condition's text a syntax object is one level of the cut, as
Chez's records are, written `#[...]` past the third; a circular expression is a circular datum, cut there as any other (outside a
condition's text R6RS's `write` of one does not end, as of any circular list); and the printer knows psyntax's type by its identity
(`syntaxRTDs`), so a program's own record named `rtd:stx` with four fields is written as a record.

The parameters of the reader, `eval` and `gensym` (row `si/chez-reader-eval-params`, Chez's output): under `(case-sensitive #f)` `read` and
`get-datum` fold a port's data as `#!fold-case` does (`#!no-fold-case` in the text wins; printing does not change); `eval` calls
`current-eval`'s procedure with its own arguments; `(gensym)` is named by `gensym-prefix` (any value, displayed) and `gensym-count`,
which it advances. Named limit: si names a gensym when it is made, Chez when its name is first asked, so the numbers differ where a
program makes several and asks for their names in another order, or reads the count in between.
A second named limit, older than these and of every parameter and generative record type of (chezscheme): in a program compiled ahead of
time, the code `eval` runs in its default environment sees a second instance of the library, so a parameter the program set has its
default there (`(gensym-count 50)`, then `(eval '(gensym-count))` 0; interpreted 50, as Chez). `print-radix`, `print-vector-length` and
`case-sensitive` are the runtime's own state and a box's type is one by name, so these hold in both.

`pretty-print` writes one line, whatever its length (as before). `pretty-line-length`, `pretty-one-line-limit`, `pretty-initial-indent`,
`pretty-standard-indent` and `pretty-maximum-lines` take Chez's values; under a value other than the default, a text too long for one
line there is refused by the parameter's name (built as recommended, not ruled by the user).

`call/1cc`'s continuation is one-shot: entered after its call has returned, or a second time, it raises Chez's `attempt to invoke shot
one-shot continuation`. si does not call its procedure in tail position, so a loop through `call/1cc` keeps a frame a turn.

Named limits, not refused: `print-gensym` and `print-brackets` are parameters si's printer does not read (a gensym is written
with its unique name, `pretty-print` writes parentheses); R7RS's printers ((scheme write)'s `write`, `display`, `write-shared`,
`write-simple`) do not call the check of the two limits; a record's fields are not
walked. Rows: `si/print-limits` (each limit, Chez's answer beside each line) and `si/chez-rnrs-printers` (the T1 imports).

## 14. Immutable objects, fxvectors and flvectors (crops-silent-3, scheme-display-1223)

Chez's answers, the facts si follows. Their sources: Chez 10.3.0's mats (`5_1.ms`, `5_4.ms`, `5_5.ms`, `5_6.ms`, `6.ms`, `misc.ms`
of the corpus `chez-mats`), and main's run of Chez 10.3.0 at its pin (`tools/schemedump/chez-apks.sha256`) on amd64, 2026-12-23,
`--script` and `--program`:

- Mutable: a string literal (`(string-set! "abc" 0 #\x)` gives `"xbc"`; `string-fill!` gives `"zzz"`), a vector literal
  (`#(9 2)`), a bytevector literal (`#vu8(9 2)`), a quoted list (`set-car!` gives `(9 2)`), `number->string`'s result (`"x2"`),
  `string-append`'s (`mutable-string?` is `#t` of `(string-append)` and `(string-append "" "")`). A literal is one object:
  after `(define (lit) "abc")` and `(string-set! (lit) 0 #\z)`, the next `(lit)` is `"zbc"`.
- Immutable: `symbol->string`'s result, one object from call to call (`eq?` is `#t`; `mutable-string?` is `#f`), and the results
  of `string->immutable-string`, `string-append-immutable`, `vector->immutable-vector`, `immutable-vector` and its kin, and
  `bytevector->immutable-bytevector`. Their mutation raises `Exception in string-set!: "abc" is not a mutable string`
  (`string-fill!`, `string-truncate!` the same, each with its own name; `vector-set!`: `#(1 2) is not a mutable vector`).
- fxvector is a type of its own: `(fxvector? (vector 1 2))` and `(vector? (fxvector 1 2))` are `#f`, and it is neither a
  flvector nor a bytevector (`5_1.ms`); it is never immutable (`misc.ms`'s `fasl-immutable`); the empty one is one object
  (`(eq? (fxvector) '#vfx())`, `5_6.ms`); it is written `#vfx(9 2)` (`6.ms`; with `print-vector-length` on, `#8vfx(...)` drops a
  repeated tail), and a literal one may be set. In `--program` (R6RS) mode the reader refuses `#vfx(` with `#vfx(...) fxvector
  syntax is not allowed in #!r6rs mode`.

As built. The runtime marks an immutable string, vector or bytevector (`RO`; `$immutable!` and `$immutable?`, primitives of
`(psyntax system $all)` that (chezscheme)'s makers and predicates use), and every mutator checks the mark with Chez's message and
its own name: `string-set!`, `string-fill!`, `string-truncate!` (now in place, the runtime's), `substring-fill!`, `string-copy!`'s
destination, `vector-set!`, `vector-fill!`, `vector-sort!`, the bytevector setters, `bytevector-copy!` and
`bytevector-fill!` (`get-string-n!`, `get-bytevector-n!` and `vector-copy!` checked it too until immut-table, below). `symbol->string` makes the symbol's string once. Literals stay mutable, one object,
interpreted and compiled. An fxvector is the runtime's `Fxvector` (fixnums): `fxvector?`, `fxvector`, `make-fxvector`,
`fxvector-length`, `-ref`, `-set!`, `->list`, `list->fxvector`, `fxvector-copy` and `fxvector-fill!` are primitives, and
`fxvector-copy!` and `$fxvector-ref-check?` (chezscheme)'s over them; `equal?` compares two element by element; the printer
writes `#vfx(`; the reader reads `#vfx(` and `#Nvfx(` into one in Chez's lexical mode (`SI_CHEZ_LEXICAL`, the mats) and in
`ReadAOT` (a compiled unit's constant), and refuses it elsewhere with Chez's `#!r6rs` message; psyntax takes one as
self-evaluating (a patch of the expander, `scheme/psyntax/patches.edn`, psyntax rebooted). Rows: `si/chez-immutable` and
`si/chez-fxvector` (interpreted and compiled), the reader's and printer's unit tests; the mats `5_1`, `5_4`, `5_5`, `5_6`, `6`,
`misc` and `primvars` go from 130 passing mats of 262 to 144 (failing: 53 to 39), with 32 failing clauses gone and none new.

Built as recommended, not ruled by the user: the fxvector procedures' errors take si's shapes (`fxvector-ref: #(1) is not an
fxvector`, `fxvector: a is not a fixnum`), not probed on Chez; the refusal of `#vfx(` outside Chez's lexical mode covers
R7RS's mode and string ports too, where Chez, reading a port in its own mode, takes it.

Named limits: flvector was still a vector here (a type of its own since scheme-display-1223, below); the printer limits (section 13) did not
walk an fxvector (since scheme-display-1223 they refuse one, below); a conversion of an immutable vector
(`immutable-vector-copy`, `immutable-vector-append`) copies it where Chez returns it; an immutable string or bytevector
compiled as a constant reads back mutable (`ReadAOT`); the class `:mats-chez-immutable-typed` holds what remains of the mats.

The review of crops-silent-3 (S1 to S4), built as recommended, not ruled by the user, from 5_6.ms, bytevector.ms and 6.ms's
mats: `vector->immutable-vector` of an empty mutable vector returns the empty immutable one and leaves its argument (and the
empty literal `'#()`) mutable, where it marked the argument itself; `vector-copy!` refused an immutable destination (wrong:
Chez writes into it, immut-table below); `vector-set-fixnum!`, `vector-cas!` and the 24- to 56-bit bytevector
setters refuse an immutable object with Chez's `~s is not a mutable vector` (bytevector) under their own names (`vector-cas!`'s
message was not a format string); the reader's `#vfx(`, `#vfl(`, `#Nvu8(` and `#N(` errors are Chez's words, `non-fixnum found
in fxvector`, `non-flonum found in flvector`, `too many fxvector elements supplied` (flvector, bytevector, vector), each
element's type checked before the count (6.ms:1916-1926, 1953). Rows: `si/chez-mutators` (interpreted and compiled) and
TestReadChezLexical. The mats record (`bin/si mats` of `5_1`, `5_4`, `5_5`, `5_6`, `6`, `misc`, `primvars`, `bytevector`, `5_7`
and `3`, one run) leaves out a gensym's counter (`#{x g8583}` is recorded `#{x g*}`: the counter moves with every change to how
many gensyms are made before; `regress-test`'s row). Over the seven files the mats go from 130 passing of 262 to 146 (failing:
53 to 37) across crops-silent-3 and its review; over the ten, from 208 of 370 to 226 (failing: 59 to 41). The class
`:mats-chez-immutable-typed` holds 24 items, named in its why. The earlier sentence's 144 and 39 were the seven files before
the review, with bytevector.ms and 5_7.ms (which crops-silent-3 moved, 34 clauses) left unrecorded.

immut-table (built as recommended, not ruled by the user, 2026-12-23: si follows Chez, silent writes included). `si/immut-table`
(`test/scheme/si/programs/immut-table.sps`) calls every mutator of Chez's strings, vectors and bytevectors on a fresh immutable
object, with n = 0 and a wrong index too, and prints what each did and the object after; its golden is Chez 10.3.0's run of the
same file at its pin (main, `--program`, queue 72fb4a4db7), never si's. Chez refuses under the mutator's own name everywhere
but in five procedures, which write into the immutable object silently, as Chez's own behaviour: `vector-copy!` (n = 0 included;
its range still checked first, `index 9 + count 1 is beyond the end of #(3 1 2)`), `get-string-n!`, `get-string-some!`,
`get-bytevector-n!` and `get-bytevector-some!`. `vector-set-fixnum!` asks for the fixnum before the mutability (`a is not a
fixnum`); `vector-sort!` refuses an immutable vector of one element and of none, and `vector-fill!` the empty immutable one.
As built: `vector-copy!`'s copy is the runtime's `$vector-copy-into!` (which never asks for the mark), `get-string-n!` and
`get-bytevector-n!` no longer check it, `get-string-some!` and `get-bytevector-some!` are new, (chezscheme)'s over the `-n!`
ones (built as recommended, not ruled by the user: on si's string and bytevector ports they read the same), and
`bytevector-truncate!` is new, in place, refusing an immutable bytevector, n = 0 returning the empty bytevector and leaving its
argument (bytevector.ms's `bytevector-truncate!` 16, Chez's); `format-condition?` is new, true of a condition whose message
holds a format directive (built as recommended, not ruled by the user). Chez's optimizer may make one object of
`(vector->immutable-vector (vector 3 1 2))`, and a silent `vector-copy!` then changes every later use; si makes a fresh one each
time (the table computes the vector's last element at run time, so that Chez's run has no such sharing either). The row's calls
hold no quote: `display` abbreviates quote forms in Chez (`'a`), and si's did not yet (a separate finding; it does since scheme-display-1223). `si/chez-mutators`'s
golden is now Chez's run of it (it had been si's, against the rule). The mats of `5_6`, `5_7`, `6`, `bytevector`, `io`, `misc`,
`primvars` and `unix` recorded again: `bytevector.ms` 65 to 67 passing (`bytevector-truncate!` runs), `5_6.ms` 32 to 31 (its
`vector-sort!` 16, the timing clause of `:mats-timing`, over its 20 s at the host's load of 10 to 12).

scheme-display-1223, built as recommended, not ruled by the user; each golden Chez 10.3.0's run at its pin (main, `--program`):

- `display-condition` (CSUG 12.1) writes a condition as Chez's REPL reports it, `Exception in WHO: MESSAGE` (the runtime's
  `$condition-text`, the top level's report). A reader error's message is Chez's `~? at char ~a of ~s`; the runtime's format had
  no `~?` then (a named limit), and has since scheme-format-1223 (`~?` and `~@?`, unit row TestFormatIndirect): `unexpected close
  parenthesis at char 0 of #<input port string>` from a port since scheme-format-1223 (below). The mats' items hold the message
  unformatted, as `condition-message` gives it.
- `display` and `format`'s `~a` abbreviate a proper list of exactly two elements whose first is `quote`, `quasiquote`, `unquote`,
  `unquote-splicing`, `syntax`, `quasisyntax`, `unsyntax` or `unsyntax-splicing` (`'a`, `` `a ``, `,a`, `,@a`, `#'a`, `` #`a ``,
  `#,a`, `#,@a`), at every depth, in lists and vectors; `(quote)`, `(quote a b)` and `(quote . a)` stay long; `write` and `~s`
  never abbreviate (no parameter rules it: `print-abbreviate-quote` is not bound in Chez). Row `si/display-probe`.
- The copies' words, as Chez's: a start `invalid start value ~s`, a count `invalid count ~s`, a range `index ~s + count ~s is
  beyond the end of ~s` (the source's first), a type `~s is not an vector` (Chez's own spelling), `an fxvector`, `an flvector`:
  `vector-copy!`, `fxvector-copy!`, `flvector-copy!` and `string-copy!`'s (`bytevector-copy!`'s were Chez's already). Row
  `si/range-words`, which writes each error with `display-condition`.
- flvector is a type of its own, the runtime's `Flvector` (flonums, always mutable): `flvector?` is false of a vector and
  `vector?` of an flvector; the empty one is one object (`flvector`, `make-flvector 0`, `flvector-copy`); `eqv?` is identity,
  `equal?` element by element as `eqv?` (`+nan.0` equal to itself, `0.0` not to `-0.0`); written `#vfl(1.0 2.0)` by `write`,
  `display` and `~a`; read from `#vfl(` and `#Nvfl(` in Chez's lexical mode (and `ReadAOT`), into an flvector; self-evaluating
  (the expander's patch); every procedure's errors in Chez's words: `~s is not an flvector` (`flvector-fill!`: `a flvector`, Chez's),
  `~s is not a flonum`, `~s is not a valid flvector length`, `~s is not a valid index for ~s`; the vector procedures refuse an
  flvector (`#vfl(1.0) is not a vector`). `make-flvector` without a fill gives 0.0s, which Chez leaves unspecified (the row
  asks only the type and length). Row `si/flvector-type` (Chez's `flvector-probe.sps` less seven lines, below).
- Named limits. Chez's `read` takes its own lexical syntax on any port, even in an R6RS program; si takes it only in Chez's
  lexical mode, and elsewhere refuses `#vfl(` by its name, `#vfl(...) flvector syntax is not allowed in #!r6rs mode`, as
  `#vfx(` (TestReadChezLexical's row; a program row would need a golden from si, never Chez's). Under
  `print-vector-length` Chez writes `#3vfl(1.0)`; si's printer refuses an fxvector or flvector by the limit's name, as a vector
  and a bytevector (section 13's rule), and carrying the limit is later work.

`utf8->string` (scheme-display-1223): a byte F5 to FF leads no sequence (Unicode 3.9, table 3-7), so it is one U+FFFD and each
continuation byte after it one more: `61 F5 80 80 80 64` is `a`, four U+FFFD, `d`, as bytevector.ms's refimpl-tests expect of
Chez; si took F5 to F7 as a four-byte sequence's lead (one U+FFFD). The mat ran once `display-condition` existed; run alone
with a `syntax-error` of its own, its one failing test was this one (data_test's row `utf8 f5`).

The review's edges (scheme-display-1223, edges.chez, Chez 10.3.0; row `si/edges-row`, edges.sps less its target-defined lines:
a box's printing, a record's uid, `equal-hash`'s value), built as recommended, not ruled by the user:

- `display-condition` formats a message only of a `&format` condition, Chez's own errors' (`errorf`, `assertion-violationf`):
  si's primitives' conditions carry the runtime's `&format` part when their message holds a directive, and the library's own
  errors are raised by `$assertion-violationf`; `format-condition?` asks for the part, and `simple-conditions` lists it since
  scheme-format-1223 (below). Any other condition, `(error who msg
  irritant ...)`'s, has its message written as it stands, then ` with irritant X` for one irritant and ` with irritants (X ...)`
  for more, each written (never abbreviated): `(error 'f "bad ~a" ''x)` is `Exception in f: bad ~a with irritant (quote x)`.
  Unit row TestConditionMessageFormat. si's missing library, `cannot locate library in library-path with irritant (x y)` since,
  is still `:library-not-found` (arbace.scheme.check's error-kinds and its control).
- The radix directives `~x`, `~o`, `~b` and `~r` abbreviate quote forms as `display` does (`'A`, `(10 '11)`), and
  `pretty-print` writes them abbreviated (`'a`) on its one line (si's `pretty-print` breaks no lines; under `print-length` or
  `print-level` it is `write`'s text, the limits' own).
- `string-copy!`'s types in Chez's words: the source `~s is not a string`, the destination `~s is not a mutable string`;
  `vector-copy`'s (start and count) `invalid start value ~s`, `invalid count ~s` (as the copies'; Chez's not probed) and `index ~s
  + count ~s is beyond the end of ~s`.
- `utf8->string`: one U+FFFD a whole ill-formed sequence (`E0 80 80` one, `F0 80 80 80` one, `FF 80` two, `F8` and four
  continuation bytes five), as Chez's, not Unicode's maximal subparts (which bytevector.ms leaves to the implementation).

scheme-format-1223, built as recommended, not ruled by the user; each golden Chez 10.3.0's run at its pin (main, `--program`):

- The runtime's format (the text `display-condition` writes) takes `~a`, `~s`, `~d`, `~c`, `~%`, `~n`, `~~`, `~?` (a control
  string and its list of arguments), `~@?` (a control string over the arguments that follow) and `~(` `~)`: the text between
  lower-cased, `~:(` each word capitalized, `~@(` the first word, `~:@(` upper-cased (CSUG's format), so an i/o error reads `failed
  for /x: no such file or directory`. Unit rows TestFormatIndirect, TestFormatCase.
- `&format` sits after a condition's kind, as Chez's (`&assertion &format &who &message &irritants`), and `simple-conditions`
  lists it: `(apply condition (simple-conditions e))` keeps it and displays formatted. larceny/exceptions' golden lists it too.
  `errorf` and `warningf` raise `&format` conditions, the control string their message and the arguments their irritants
  (`Exception in w: a 1`, `Warning in w: a 1`, the warning continuable); `assertion-violationf` and `make-format-condition` are
  bound in `(chezscheme)`. A user's own message condition without the part stays written, `Exception: n ~s with irritant 7`.
- `read` from a port raises `&i/o-port &lexical &i/o-read &format &who` with `read`, the port the message's last argument
  (`#<input port string>`); an end-of-file error is at the position where the list, string, symbol or character began, an invalid
  character name and `#!` directive at their `#`, and a `#` before a character that starts no syntax `invalid sharp-sign prefix
  #<`. From text that is no port (a program's source), no `&who` and `#f`.
- Rows `si/format-indirect` (format-indirect.chez) and `si/fmt-edges` (fmt-edges.chez). Named limits, the goldens holding si's
  line: si has no `&continuation` (Chez lists it after `&irritants`); si's reader takes no `|...|` inside a symbol, Chez's
  extension (`a|B|C` is aBC, `|a|b` ab), and refuses it by name since scheme-params-1224: `a|B|C` had been a symbol with its bars, `|a|b` two.

The review's cases (sfmt-review.chez, Chez 10.3.0; row `si/sfmt-review`), built as recommended, not ruled by the user:

- One formatter: `(chezscheme)` gives the runtime its `format` (`$condition-formatter!`), and a `&format` condition's text, for
  `display-condition` and the top level's report alike, is that `format`'s, every directive of Chez's: `errorf`'s `~{~a~^, ~}`
  is `1, 2, 3`, `~x` `FF`, `~8,'0d` `00000042`. When `format` refuses the control string or its arguments (too few, `~?` without
  a string, `~c` of no character) the message is written as any other's, then its irritants: `Exception in w: ~c with irritant
  65`. Without `(chezscheme)` (si's own errors in an `(rnrs)` program) the runtime's format above.
- `errorf`, `warningf` and `assertion-violationf` check their arguments as Chez's `errorf`: `invalid message argument 5 (who = w,
  irritants = ())` and `invalid who argument 5 (message = "x", irritants = ())`, an `&assertion` of the procedure itself under
  its own name (the who checked first when both are wrong, sfmt-cure.chez; sfmt-print-limits.chez probes warningf's and
  assertion-violationf's).
- A condition's text cuts what it writes, never what it displays, as Chez's report (sfmt-print-limits.chez, row
  `si/sfmt-print-limits`): `~s` and the irritants after `with irritant` are cut, `~a`, `~d` and `~{~a~}` whole. A list or vector
  past six elements ends in ` ...`, `(0 1 2 3 4 5 ...)`, an improper tail after the sixth kept, `(1 2 3 4 5 6 . 7)`; one nested
  deeper than three levels is its opener, `...` and its closer, `(1 (2 (3 (...))))`, `#(#(#(...)))` (the irritants' list the first
  level of `with irritants`); strings are whole. si's own errors' texts too: `10 is not a valid index for
  `#(0 0 0 0 0 0 ...)`. Unit rows TestConditionMessageCut, TestConditionMessageCutDisplay. `write` elsewhere is whole. A box is
  cut the same way, `#&#&#&#&...` (scheme-params-1224).
- A read error in a program's own source (`ReadProgram`, before the program runs) is reported as an uncaught condition, status
  255, never a Go panic (row `si/source-read-error`): no `&who` and `#f`, the position counted from the end of the datum before it
  (Chez's `at line L, char C of FILE`, its load's form, a named limit).
- `(scheme)`'s exports are `(chezscheme)`'s, in their order: `scheme/lib/scheme.sls` is `tools/scheme/gen-scheme-sls.sps`'s
  output (run from the checkout, `.tmp/si/si-light --pp .tmp/si/psyntax.pp.ss --lib scheme/lib tools/scheme/gen-scheme-sls.sps >
  scheme/lib/scheme.sls`), and the row `si/scheme-exports` checks the two lists agree; it gained `assertion-violationf`,
  `make-format-condition`, `format-condition?`, `display-condition`, `get-string-some!`, `get-bytevector-some!` and
  `bytevector-truncate!`.
- A warning raised with no handler (`warningf` at top level) is reported on stderr, `Warning in w: top 1`, and the raise returns:
  the program goes on, status 0. A warning raised non-continuably is reported the same, and its return then raises
  `&non-continuable`, uncaught: `Exception occurred with condition components:` and `  0. &non-continuable`, status 255 (a
  condition with no message is reported by its components, numbered).
- `read`'s positions count from the port's start (each text port counts the characters read, `unget-char` one back,
  `set-port-position!` sets it): the second read of `(a) (1 2` fails at char 4. A quote's or a `#;` comment's end of file is at
  its own start (`reading quote`, `reading s-expression comment`); an invalid number at its `#`; `#q` and `#qq` are `invalid
  sharp-sign prefix #q`; a `t` or `f` after `#` that spells no boolean is `invalid boolean #fo` up to its first wrong character, or
  at the end of the text `reading boolean`; `get-datum`'s errors are its own (`Exception in get-datum`).
- Named limits, the golden holding si's line: `#9q` and `#@x`, Chez's fasl texts (`outdated object file format`, `unsupported old
  fasl format detected`), are si's `invalid syntax #9q` and `invalid sharp-sign prefix #@`; `#!eof` is the eof object in Chez's
  lexical mode alone (scheme-display-1223's named limit of Chez's lexical syntax). Out of the row, as it writes no file: a file port's error is
  Chez's `before file-position 6 of #<input port F>; the character position might differ`, si's `at char 4` (characters, not
  bytes after the token), and `load`'s `at line 2, char 1 of F` (Chez's `$&src` part), si's the port's form `at char 13 of
  #<input port F>`.

The cure's review (sfmt-cure.chez, Chez 10.3.0; row `si/sfmt-cure`), built as recommended, not ruled by the user:

- The report binds its own limits, six and three, over the user's: under `print-length` 2 or 10 and `print-level` 1 or 5 alike
  `(0 1 2 3 4 5 ...)`; the library's format runs with both unset, and only format's own refusals (who `format`) fall back to
  the plain message, never another error (SFC1). A bytevector is cut as a list, `#vu8(7 7 7 7 7 7 ...)`; a circular list is cut,
  `(1 2 1 2 1 2 ...)`, with no graph marks; a quote form written long, `(quote (a b c d e f ...))`.
- `errorf`'s who is checked before its message: `(errorf 5 6)` is `invalid who argument 5 (message = 6, irritants = ())`.
- A boolean after `#` folds case: `#Fo` is `invalid boolean #fo`, `#Tr` at the end of the text `reading boolean`, `#tru x`
  `invalid boolean #tru ` (the delimiter); after a whole boolean, `#t1` and `#true1`, `invalid delimiter 1 for boolean`; `#abc`
  `invalid sharp-sign prefix #a`. Positions after `unget-char`, `peek-char`, `set-port-position!`, `get-line`, `get-string-n`, a
  `#;` comment and non-ASCII text are Chez's.
- Named limits, the row holding si's line: `#&1` (Chez's box syntax, which si's reader does not take), and `read` of a `transcoded-port`
  over a bytevector port, which si refuses as `not permitted on closed port` (Chez reads it and names its file position; si's
  `transcoded-port` closes the port it wraps and its reads find it closed, a fault of its own, left for later). With the earlier
  ones: `&continuation`, Chez's `warning` procedure (si's `(chezscheme)` has none), the fasl texts, and a file's and `load`'s
  positions.
- The report's formatter under the user's `print-radix` and `print-vector-length` (SFF1, row `si/sfmt-report-limits`): it honours
  both, as Chez's does (scheme-params-1224; `print-length` and `print-level` it unsets, its own limits standing), so
  `(display-condition c)` under `(print-radix 16)` gives `Exception in w: #xFF and FF`; any raise out of the formatter falls back to
  the plain message with the machine's state restored, so a report never ends in a Go panic (built as recommended, not ruled by the
  user). Named limit: a warning with no message raised continuably at top level (SFF2) prints `Exception occurred with condition
  components:` and `  0. &warning` on stderr and the program goes on, as si's componentsText makes it, not checked against Chez.
- An uncaught raise and the dynamic-winds it is in (SC223 (b), the user, 2026-12-24, about 16:05 UTC: match Chez; rows `si/uncaught-*`,
  `si/exit-winds`): a serious condition (`error`, a violation) no handler takes first runs the after thunks, innermost first, so leaves
  every `parameterize`, and is then reported under the outer values; any other object (`(raise 'x)`, a plain message condition, the
  `&non-continuable` after a warning's `raise`) is reported where it was raised and the after thunks run after that. `exit` runs them
  too. An after thunk's own error replaces the first one, its `exit` the status, and a continuation it invokes takes the program on.
  A handler that returns from `raise` gives Chez's plain `&non-continuable`. `exit`'s statuses are Chez's: an object that is no
  integer 1, `#t` too (0 in R7RS). Named: a condition of no parts, and a part's field (`0. &who: w`), are not written as Chez does.
- A formatter that raises (SFR1, row `si/sfmt-formatter-wind`, a user formatter through `(psyntax system $all)`'s si-own
  `$condition-formatter!`, so the golden is si's): formatCondition winds the machine back to its wind list before the plain message,
  so the formatter's `dynamic-wind` after thunks run and its `parameterize` ends at once, not at a later continuation jump; the
  library's formatter guards every raise, `(guard (e (#t #f)) ...)`; and the report of an uncaught raise flushes the output ports
  after its text is made, so what a formatter wrote before it raised is written.
- Rows `si/sfmt-wind-raise` and `si/sfmt-nested-report` (SFW1, SFW2; user formatters again, the goldens si's): an after thunk of
  the formatter's that raises while the report winds back is passed over as the formatter's own raise is, the winding going on
  from the next one, so the report still gives the plain message and never a Go panic; and a report made inside another (a
  formatter's `display-condition`) saves and restores the outer one's cut, so both are cut. Named limit: a continuation captured
  inside a formatter is one-shot as every nested run's is (re-entering it after the report has given its text loses that
  report's text).
- scheme-ports-1223, row `si/ports-look` (ports-look.chez, Chez 10.3.0's run of a systematic look at ports): `transcoded-port`
  gives a new port over the bytes of the one it wraps and closes that one, as Chez's (`port-closed?` of it `#t`), so reads,
  `read`, positions and every eol style and error mode work through it, and a bytevector output port's extractor gives what was
  written through it (the read of a transcoded port named above as a limit is cured; A3). `unget-char` and `unget-u8` step the
  port back over the last item read, the item given unused, as Chez's input index (an end of file pushed back is still read
  first; the console keeps the item given). `port-closed?` is Chez's. A custom port's `read!` error names the caller (`get-char`),
  and `get-output-string` of another port and the many-values error carry `&format`: the first's message Chez's control string
  (`~s is not a string output port`), the second's made before the condition (`returned 2 values to single value return
  context`, no irritants; Chez's run of `si/complex`). Named limits, the row holding si's line: an encoding error under error
  mode `raise` comes at `put-string` (Chez buffers and raises at `flush-output-port`), `(eol-style bogus)`'s syntax error carries
  `&who` and `&trace` besides Chez's `&syntax` and `&message`, and `read`'s error on a transcoded port names a character position
  (`at char 3`) where Chez names a byte position (`before file-position 5 ...; the character position might differ`, `si/sfmt-cure`).
- scheme-ports-1223, round 2, row `si/ports-look2` (ports-look2.chez): output through a transcoded port at each eol style,
  positions, transcoded file ports and decoding errors are Chez's; a utf-8 sequence the end of the bytes cuts short is one bad
  character (one replacement), and `read-char`'s decoding error after a `get-char` names `get-char` (below). Its two named
  limits (D3, `port-position` after a decoding error; D5, `get-string-all` after one) are cured by row `si/ports-q4`'s buffer
  (below), and the golden is Chez's run whole.
- SFX1 (row `si/ports-formatter-handlers`, a user formatter, the golden si's): the formatter runs with no handlers, and a frame
  under its run gives the program's back, so a continuation captured in the formatter and entered after the report finds them
  (before, the rest of `display-condition`'s continuation ran with none).
- `parameterize` of `current-output-port`, `current-input-port` and `current-error-port` (row `si/ports-param`, ports-param.chez):
  SRFI 39's `dynamic-bind` (scheme/lib/srfi/%3a39/parameters.sls) swaps a parameter it did not make in and out as Chez's
  `parameterize` does, the parameters it makes still bound by its cells. Named limit: si has no `set-timer`, and its
  `timer-interrupt-handler` is a parameter nothing calls; `watchdog`, psyntax's own name in `(psyntax system $all)` for the mats'
  harness, does not fire in a tight named let whose body sets a variable (it fires in one that does not).
- `si/complex`'s `(angle 1.0)` stays `0.0` under `(rnrs)` where Chez's run at the pin gives `0`: the user's decision of 2026-11-22
  (SCS4 (d), doc/scheme/SCHEME-SURVEY.md), R6RS's answers for `(rnrs)`, Chez's exact `0` for `(chezscheme)`'s `angle`.
- Row `si/ports-q3` (ports-q3.chez, a80665d's questions run on Chez at the pin): `parameterize` takes its bindings in order on
  entry and on exit, a made parameter's at its turn, and a swap that raises leaves those before it in place, undoing nothing
  (`((p 3) (current-output-port 5))` leaves `p` 3, the other order 1; `((current-output-port o4) (current-output-port o5))`
  writes to `o5`). A utf-8 sequence cut short, at the end or by a byte that cannot follow, is one replacement (its maximal
  subpart: `E2 82 42` is U+FFFD then `B`, `E2 82 E2 82` two). A decoding error names the read that first decoded the port (Chez
  decodes its buffer at once: a first `read-char`, `peek-char` or `lookahead-char` names itself, `get-char` then `read-char`
  names `get-char`). `unget-char` of a character after an ungot end of file drops it and steps back (`"ab"` at its end: `#\b`,
  then the end); after an end reached past ignored bytes, `unget-char` is `cannot unget`.
- Row `si/ports-q4` (ports-q4.chez, a80665d's PQ1 to PQ6 run on Chez at the pin, the golden Chez's run whole), correcting the
  bullet above where they differ. `parameterize` swaps as Chez's does, on entry and on exit alike: every binding's value read
  first, then every binding set in its order, then the values read kept for the next swap (`((current-output-port o4)
  (current-output-port o5))` leaves the console; an exit whose second swap raises has restored the first). A parameter
  `make-parameter` made has its converter run at its turn, after the swaps before it (`((current-output-port o2) (g 'bad))`
  leaves `o2`), at every swap (row `si/ports-q5`, below). Under error mode `raise` a decoding
  error is Chez's buffer's: the read that fills the buffer raises it, naming itself (`read` names `read-char`), the
  characters decoded before it are dropped, and its bad bytes are consumed, so the next read goes on after them (`41 E2 82 42`:
  the first `get-char` raises; `FF 41`: a raising `peek-char`, then `#\A`). The buffer is 1024 characters, by ports-q5 (si's
  counted as committed from the read that began it, scanned as far for an error). Named limit: an `unget-char` moves the
  position back without adding to the count, so si's window drifts one character per unget from Chez's. An end of file read
  or peeked on a decoded port leaves nothing to step back over (`unget-char` then: `cannot unget`). A bad utf-8 sequence is
  Chez's: a lead byte `C2` to `F4` and the continuation bytes that follow it up to its length, one replacement whether cut
  short or whole and refused (`E0 80`, `ED A0 80`, `F4 90 80 80` one; `C0 80` and `F5 80` two).
- PQ7 (row `si/ports-pq7`, the golden si's own model, built as recommended, not ruled by the user): `set-port-position!`
  empties the buffer above, so the next read fills it anew, naming itself (2000 `A` then `FF 42`, five `read-char`s, the
  position set to 1990: the first `get-char` raises, named `get-char`, and the next reads `#\B`). Unknown: how Chez repositions
  a transcoded utf-8 port and its buffer (no Chez run).
- Row `si/ports-q5` (ports-q5.chez, R1 to R5 run on Chez at the pin, the golden Chez's run whole): `parameterize` swaps a
  parameter `make-parameter` made as any other, through its one-argument call, so its converter runs at every swap, on entry and
  on exit, re-entries by a continuation included (one `parameterize`: 2 calls; a body entered twice: 4; a doubling converter
  over 1, bound to 3: 6 inside, 4 after; a converter `(* x 10)` over 1, bound to 2, `(e 7)` in a body entered twice: 20 then
  700 seen, 1000 after). SRFI 39's dynamic environment of cells is no longer used by `dynamic-bind`. `set-port-position!` that
  raises (`out of range`, a port with no position) changes nothing, its checks made before the port's state is reset.

## 15. A symbol's parts and a port's lexical mode (scheme-reader-port-1224)

Built as recommended, not ruled by the user; row `si/chez-reader-modes`, the golden Chez 10.3.0's run whole, interpreted and compiled.

- A port keeps the mode its text names, `#!r6rs`, `#!r7rs` or `#!chezscheme`, for its later reads, as it keeps `#!fold-case`. It went back
  to the program's at every `read`.
- In R7RS's mode a symbol is read in parts: bars anywhere in it (`a|b c|d` is `ab cd`, and was `a|b` and `c|d`), each character between them
  itself; `\x41;` and a backslash before any character outside the bars; a symbol with a bar, or a backslash that is no `\x`, is not folded. What
  begins as a number does (`+a`, `1+`, `.b`; not `->` nor `..`) has bars of its own characters, up to a backslash. `'`, a backquote, `,`, `{` and `}`
  end a token (`a'b` is `a` and `'b`).
- `|...|` and `#&` under `#!r6rs` are refused with Chez's text, the port left after the character refused.

Named limits: a `#` ends a token that begins as a number does (`1#` and `+a#b` are one datum in Chez); such a token that can be no number any more keeps bars of its own
  characters (`1->| \(|`, `+é|`, `1!|`; Chez reads it in parts from there on); the escapes in a symbol that begins with a bar are R7RS's (`|a\x41;b|` is `aAb`, `|a\|b|` is `a|b`), where Chez has the backslash
itself; Chez's own syntax beyond R7RS's (`#&` boxes, `#!eof`, `#36r`, `#\101`, gensyms, `{` as a symbol) stays refused by name on a port outside
the mats' mode; a symbol refused under `#!r6rs` for a character inside it is named whole (`a|b symbol`), where Chez names the character.
