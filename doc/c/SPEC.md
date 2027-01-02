# C forms: C programs written in Clojure

Status: proposed (2026-10-28), milestone C1 of C23 at parity with the three crops
([C23-SURVEY.md](../C23-SURVEY.md) §11 and "C1: the plan after CS4 (b)"), for the user's acceptance,
which is C1's exit criterion. The user's decisions of 2026-10-28 bind it (the survey's "Decided
(2026-10-28): CS1-CS24"): CS3 (a) the language's scope, CS5 (a) the preprocessor inside read, CS6 (a)
Go forms' vocabulary, CS7 (a) literals as values, CS8 (a) the converter writes what reading needs,
CS9 (a) one flat address space, CS10 (a) the machine's behaviour at gcc `-O0`, and CS4 (b): the front
end is a port of cc into Arbace, cc kept as the oracle. Nothing implements it yet: the reader is C2-C3b,
the checker C4, ci C5, AOT C6. Where this text departs from the survey's sketch of §4 (spellings the
Clojure reader refuses, ambiguities found while writing it), §17 lists the change and why; the questions
it raises for the user are the survey's CS30-CS43.

This spec defines the **C forms**: how every construct of a C translation unit, as C23 (ISO/IEC
9899:2024; subclause numbers are WG14's N3220's) and the earlier standards and GNU extensions CS3 admits
define it, is written as Clojure data in ordinary `.ae` sources. It says what the forms mean, what the
converter writes and what a consumer derives, how the preprocessor's work is kept, which behaviour of
the memory and of undefined operations a program can observe, and what is read and printed but by
design not evaluated or compiled. It is the counterpart of the Go forms ([go/SPEC.md](../go/SPEC.md))
and the Java forms ([classes/SPEC.md](../classes/SPEC.md)), and follows the Go forms' structure and
principles.

Words used throughout:

- **the reader**: repr/c's `read` (`arbace.repr.c`, `bin/repr-c read`): the port of cc's lexer,
  preprocessor and parser (`arbace.repr.c.lex`, `.pp`, `.parse`; CS4 (b)) and **the converter**
  (`arbace.repr.c.convert`), which turns the parse into C forms. Every decision about forms is the
  converter's.
- **the printer**: `arbace.repr.c.print`, C forms → C text, in mode `:lines` (one canonical spelling,
  cemit's) or `:full` (the original text, byte for byte).
- **a consumer**: anything that reads C forms for their meaning: the checker `arbace.c.check`, ci's
  builder, the AOT translator (cf2g, CS17), and the printer.
- **cc**: go-whim's `crefactor/cc` (modernc.org/cc/v4 v4.29.7 with go-whim's C23 delta), the oracle of
  the port's trees (the survey's "C1: the plan after CS4 (b)"); never part of Arbace.
- **the reference**: the host's gcc 15.2.0 (`x86_64-alpine-linux-musl`, musl 1.2.6), at each file's
  standard, `-O0` the judge and `-O2` the witness (CS14 (a)); clang 23.1.4 a second opinion on acceptance.
- **the target**: linux/amd64, the SysV x86-64 psABI, LP64. It is the only one: the forms of a unit are
  for it (§4.2), as Go forms are for one configuration.
- **C context**: the inside of a C declaration form (§7.1), where the forms mean C.
- **the layer**: what the preprocessor consumed and the forms keep beside the program: the main file's
  directives, the macro invocations, and in `:full` the text itself (§9, §10).

Contents: 1 Principles · 2 A first example · 3 Equivalence: the round trip · 4 Units, files, namespaces,
names · 5 Types · 6 Declarations · 7 Code · 8 Constants and literals · 9 The preprocessing layer ·
10 Positions, comments and mode `:full` · 11 What the converter writes, what is derived · 12 The memory
model · 13 Undefined, unspecified and implementation-defined behaviour · 14 Read and printed, out of eval
and AOT · 15 Coverage · 16 Worked examples · 17 Changes to the survey's sketch, open questions · 18 Sources.

## 1. Principles

1. **Arbace keeps its meaning outside C context; inside, the forms mean C** (CS6 (a), as Go forms'
   principle 1). Inside a C declaration form `+`, `<<`, `==` are C's operators at the operands' types
   after C's conversions (6.3), `if`, `while`, `for`, `set!` are C's statements and expressions, `@p` is
   C's indirection. No Arbace code runs inside C context: no vars, no seqs, no Arbace functions.
2. **Declarations mirror C.** One form per external declaration, in source order; one declarator a form
   unless the declarators share a type the specifiers define (§6.7); one file of forms per translation
   unit. C's identifiers are written verbatim (case sensitive, no munging); the few that the reader
   would read as something else are `(c/id "...")` (§4.4).
3. **The forms are the program after preprocessing; the preprocessing is kept beside it** (CS5 (a)):
   the main file's directives as forms where they stand between items, every macro invocation that
   expanded to one whole node recorded on that node, the rest in mode `:full`'s text layer (§9). Eval and
   AOT never preprocess.
4. **Go forms' vocabulary wherever C means the same** (CS6 (a)): `(* T)`, `(array N T)`, `@p`,
   `(addr x)`, `(set! x e)`, `(set! x + e)`, `(aget a i)`, `(.-f s)`, `bit-and`, `bit-or`, `bit-xor`,
   `bit-not`, `and`, `or`, `not`, `(conv T e)`, `(goto :L)`, `(break)`, `(return e)`, `let` for a
   block's declarations, `byte-string`; C's own heads where Go has none (`?`, `comma`, `pre-inc!`,
   `sizeof`, `->`, `compound-lit`, `init`, `do-while`, `generic`).
5. **Plain Clojure syntax.** Everything reads with Arbace's reader (`arbace.core/read`, Clojure 1.12
   syntax) without data readers: metadata, qualified symbols, keywords, characters, BigInts, BigDecimals,
   ratios. Not EDN (CLAUDE.md, "Working conventions"); where in doubt the Clojure reader wins, and every
   example of this spec was read by it (§16). C's tokens the reader cannot read as C means them (`^`,
   `~`, `|`, `?:`, `'a'`, `1'000`, `0x1p-2`, `.5`) have other spellings (§7.5, §8).
6. **Types are tags and type forms, read from the name outward** (C-lisp's order, never C's inside-out
   declarator): `int (*(*x)[10])(int)` is `^{:tag (* (array 10 (* (fn [int] int))))} x`.
7. **Values, not spellings, in `:lines`; every byte in `:full`** (CS7 (a)). A literal is its value and,
   when not the default, its type; the radix, suffix case, digit separators, escapes, specifier order,
   `_Bool` against `bool`, white space and comments are `:full`'s (§10). The source's parentheses are
   kept in both modes (§7.5).
8. **One target.** The forms of a unit are for linux/amd64 with the reference's predefined macros and
   headers (§4.2); a `#if` on the target is decided at read, as Go forms decide build constraints.
9. **The converter writes what reading needs, never what checking derives** (CS8 (a)): structure (which
   the C grammar decides by name lookup: a typedef name is structure here), the layer, positions,
   literal types. Every expression's type, every conversion, every constant's value, layout and linkage
   are the checker's (§11).

## 2. A first example

`letters.c` (built and run by gcc 15.2 `-std=c23 -pedantic-errors -Wall`: prints `10 3`):

```c
#include <stdio.h>

static int count[26];

/* Counts the letters of s. */
static int tally(const char *s) {
    int n = 0;
    for (; *s; s++) {
        if (*s >= 'a' && *s <= 'z') {
            count[*s - 'a']++;
            n += 1;
        }
    }
    return n;
}

int main(void) {
    int n = tally("hello, world");
    printf("%d %d\n", n, count['l' - 'a']);
    return 0;
}
```

As C forms (`:lines`, each form on its C line):

```clojure
(in-ns 'c.letters) (c/file "letters.c" :std :c23)
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)

(c/var ^:static ^{:tag (array 26 int)} count)

;; /* Counts the letters of s. */
(c/defn ^:static tally ^int [^{:tag (* (const char))} s]
  (let [^int n 0]
    (for [] @s (inc! s)
      (when (and (>= @s \a) (<= @s \z))
        (inc! (aget count (- @s \a)))
        (set! n + 1)))
    (return n)))

(c/defn main ^int [void]
  (let [^int n (tally "hello, world")]
    (printf "%d %d\n" n (aget count (- \l \a)))
    (return 0)))
```

- A translation unit is a namespace (`c.letters`); `c/file` holds what is the file's (its name, its
  standard; in `:full` its text's layer). The alias `c` is `arbace.c`, as `go` is `arbace.go`.
- `#include <stdio.h>` is a form where it stands; its declarations are the **header unit** it names,
  `c.h.6f1d...` (the digest is illustrative), read once and shared by every unit that includes the
  header in the same context (§4.3, CS30).
- `c/var`, `c/defn` are external declarations; `static` is metadata on the name. Types are tags; the
  return type is the parameter vector's tag, as in `defn`; `(void)` is `[void]`.
- A block's declarations are a `let` whose body is the rest of the block (§7.2).
- `*s` is `@s`, `s++` is `(inc! s)` (postfix: its value is the old one), `count[i]++` is
  `(inc! (aget count i))`, `n += 1` is `(set! n + 1)`.
- `'a'` is `\a`: an integer constant of type `int` whose value is the character's code (§8.2).
- `return 0` stays `(return 0)`: C has no implicit result, and a function body's last form is a
  statement, never a value.
- The comment is a `;;` comment of the forms text, lost on reading (`:full` keeps it as data, §10.4).

## 3. Equivalence: the round trip

The round trip is *C → reader → forms → printer → C*. It checks the reader and the printer, and later
anything that writes C forms (hand-written forms, cf2g's inverse is not one).

### 3.1 Levels

For a unit read at its standard and configuration, the original and the printed text are
**equivalent** when (CS16 (a), the survey's §5.4):

1. **Forms.** The printed text read again gives the same forms (C → forms → C → forms), metadata
   included but `:line` (in `:lines`, lines can move where the printer breaks differently).
2. **Text.** In mode `:full`, the printed text is the original, byte for byte (no compiler needed).
3. **Code.** The `:lines` print compiled by the reference (`gcc -std=STD -O0 -fno-stack-protector -c`,
   the same base name in two directories) gives the original's object file byte for byte; `-g` is not
   given, since lines move (c23conf's judge 5). A unit the reference rejects is compared on the error's
   line and kind instead (§3.3).
4. **Behaviour.** A program built from the printed units runs as the original (status and stdout, E2's
   measure), which level 3 implies for the units it covers.

Level 3 is the read level's judge (the survey's §1, CS16 (a)); levels 1 and 2 localize a difference.
c23conf's other judge, the preprocessing tokens compared one for one, applies to the `:full` print (it
is level 2 seen through the lexer); on `:lines` it would refuse what CS7 (a) normalizes on purpose.

### 3.2 Normalizations

What `:lines` does not keep, and level 3 does not see:

- **N1 spelling of literals**: radix, suffix case and order (`10UL`, `10lu`), digit separators, escapes,
  string concatenation (`"a" "b"` is `"ab"`), the prefix of a character constant whose value and type a
  plain spelling gives (`L'a'` is `'a'`: both `int` 97), `u8` strings before C23 (§8).
- **N2 spelling of specifiers**: their order and words (`long unsigned int` is `unsigned-long`;
  `_Bool`/`bool`, `_Thread_local`/`thread_local`, `_Alignas`/`alignas`, `__typeof__`/`typeof`,
  `__inline__`/`inline`, `__const`/`const`, `[[__nodiscard__]]`/`[[nodiscard]]`).
- **N3 grouping of declarators** that share no defined type (`int a, *b;` prints as two declarations,
  cemit's rule; §6.7).
- **N4 null statements and braces**: a body is always braced in the print (cemit's rule), a `;` that is
  not a statement's own is dropped, `if (c) s;` and `if (c) { s; }` read the same (§7.3).
- **N5 comments and white space** (kept as `;` comments in the forms text, lost on reading).
- **N6 macro invocations that are not whole nodes** and inactive conditional groups: the print gives
  the active configuration's text (§9.4).

What `:lines` keeps although gcc's object code does not depend on it: the source's parentheses
(`^:c/paren`, §7.5), each macro invocation that is a whole node (§9.4), the directives that stand between
items (§9.2), attributes (§5.6). They make the `:lines` print cemit's canonical text up to N1 and N2,
which is what CS23 (a) compares with cemit (on the files cemit prints).

### 3.3 What equivalence does not cover

- **Diagnostics**: a unit the reference rejects is read as an error (§9.5, the survey's §5.5); the error
  tests (`dg-error`) are judged by line and kind, not by the forms.
- **Warnings**: `-Wparentheses` and the like may differ where N1-N4 normalize.
- **Debug information** (`-g`): lines and columns are `:full`'s; `:lines` keeps lines only (§10).
- **Other targets**: a `#if __aarch64__` group is inactive and kept as text in `:full` only.

## 4. Units, files, namespaces, names

### 4.1 Namespaces and layout

- A **translation unit** (5.1.1.1) is a namespace `c.NAME` and one forms file. NAME is the C file's
  path relative to the root its corpus or program gives (`test/c/corpora.edn`'s `:path`, a program's
  `src/`), `/` as `.`, the extension dropped, and a `.` inside a file's base name as `_`:
  `gcc.c-torture/execute/20000112-1.c` under ccorpus2's gcc root is `c.execute.20000112-1`,
  `pr12.3.c` is `c.pr12_3`. Two paths that give one name keep the first; the second gets `_2`, and
  `c/file`'s `:name` records the file. The forms file is the C file's path with `.ae` added
  (`letters.c.ae`), so `x.c` and `x.h` never collide.
- A **header unit** (§4.3) is a namespace `c.h.DIGEST` and one forms file `c/h/DIGEST.ae` beside the
  units that include it in a read's output.
- The reader writes the namespace and `c/file` as the file's first forms, on its first line (§10.1).

### 4.2 `c/file`

```clojure
(c/file "letters.c" :std :c23)
(c/file "20000112-1.c" :std :gnu17 :args ["-fpermissive"] :name "execute/20000112-1.c")
```

| key | value |
|---|---|
| the first argument | the file's base name, as written to disk by the printer |
| `:std` | `:c89` `:c99` `:c11` `:c17` `:c23`, or GNU's `:gnu89` ... `:gnu23` (CS3 (a)): the standard the file is read and checked at, from its corpus' action (§15.3) |
| `:args` | the reference's options that change the read or the program (`-D`, `-U`, `-I`, `-fpermissive`, `-funsigned-char`, `-fwrapv`..., the allow-list's modelled ones, §12.3), in order, the last of one variable alone; absent when none |
| `:name` | the path the namespace came from, when it is not NAME's plain image (§4.1) |
| `:host` | the digest of the host data the read used (§9.1: the reference's predefined macros, include paths and `__has_*` answers), so a read is reproducible from its record |
| `:positions` | `:full` when the unit was read in mode `:full` (§10.2); absent for `:lines` |
| `:c/...` | `:full`'s file-level layer (§10.2) |

`:std` changes meaning, not only acceptance: `f()` declares a function without a prototype before C23
and `f(void)` in C23 (6.7.7.4); `bool`, `true`, `false`, `nullptr`, `typeof`, `constexpr`, `static_assert`,
`alignas`, `thread_local` are keywords in C23 and identifiers or macros before (§4.4); implicit `int` and
K&R definitions exist before C23 only (§6.4). The target is not a key: there is one (§1, 8).

### 4.3 Header units (CS30 (a))

A header's text is preprocessed in the context of its inclusion (the macros defined before it), so the
declarations it contributes depend on that context (`_GNU_SOURCE`, `NDEBUG`). The reader writes, per
`#include` that is active and not suppressed by an include guard or `#pragma once`:

```clojure
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)
```

and, once per distinct content, the header unit's file:

```clojure
(in-ns 'c.h.6f1d0c2a9e43b871)
(c/header "<stdio.h>" :path "/usr/include/stdio.h" :std :c23)
(c/include "<features.h>" :unit c.h.0b4e...)
(c/typedef FILE (struct _IO_FILE))
(c/declare printf ^int [(restrict (* (const char))) &])
...
```

- **DIGEST** is the first 16 hex digits of the SHA-256 of the unit's forms text after the `c/header`
  form: two inclusions that give the same declarations share one unit, two that give different ones
  (another context) get two. No context is recorded: the content is the key.
- A header unit holds what the header contributed: declarations (and definitions: a `static inline`
  function of a header is defined in each unit that includes it, as in C), its own nested `c/include`
  forms, its `c/define` and other directive forms (the layer, §9). Its forms are laid out on the header's
  own lines (§10.1); `:full` keeps its text like a main file's.
- **Evaluating** `(c/include ... :unit U)` enters U's declarations into the including unit's scopes at
  that point, as the text's inclusion does (once per unit; a second inclusion the guard suppressed has no
  form). The printer prints the directive, never the unit.
- A header name that is an absolute path is opened as it stands and sought in no directory (include-absolute, 2026-12-25; libcpp's
  search_path_head): `#include`, `#import`, `#include_next`, `__has_include`, `__has_include_next`, `#embed` and `__has_embed`, quoted or
  between angles. Such a file is a system header only when its includer is; a quoted `#include_next` in it, or in the main file, is
  an `#include` (its own directory first). `#pragma once` and `#import` know a file by its own name, whichever name or symbolic
  link entered it (not a copy, which gcc compares by its text and time). `/dev/null` is an empty header. c.judge-test `include-absolute`.
- An include whose header is not found is a read error (the reference's message, §9.5); `__has_include`
  is answered from the host data (§9.1). A declaration that begins in one file and ends in another is
  refused with its position (such a file is classed `split-declaration`), unless every other file's token comes from an
  `#include` the declaration holds between the items of a statement list (CS275 (a)) or between the elements of an
  initializer or an enumerator list (CS329 (a), §9.2): that `#include` is a form there, its tokens the directive's. An
  element or an item that holds both the main file's tokens and such a file's (an element or statement begun in the main file
  and ended in the header beside it, or the reverse) is refused all the same (D342-1 (a)).
- The header units of musl (CS11) are those its own sources and the corpora's units produce; ci's
  `(c/include "<stdio.h>")` at the REPL reads the header in the REPL unit's current context.

### 4.4 Names

- **Identifiers** (6.4.2) are symbols, verbatim: ASCII letters, digits, `_`, `$` (a GNU extension the
  reader accepts), UCNs as the characters they name (`été` and `été` are the same identifier
  `été`; `:full` keeps the spelling). Every C identifier is a valid Clojure symbol. Its characters beyond ASCII are
  C23's (6.4.2.1, annex D): XID_Start first, XID_Continue after, one rule for a character's UCN and its UTF-8 (queue
  496); a character either spelling cannot place in an identifier there is a preprocessing token of its own (6.4p3),
  its kind the character, its text the spelling, and the same rule makes a pp-number's identifier-continue.
- **Identifiers the reader reads otherwise** are `(c/id "...")`: `nil`, `true`, `false` (identifiers
  before C23: `enum { false, true };` is common in old C). `(c/id "true")` means the identifier, `true`
  the C23 constant (§8.5). The converter writes `c/id` wherever such a name stands, a tag included
  (`^{:tag (c/id "nil")}`).
- **Identifiers equal to a reserved head** (§15.4: `at`, `init`, `lit`, `conv`, `when`, `generic`,
  `label`, ...) are written as themselves everywhere but as a callee, where the call is
  `(c/call name args...)` (Go forms' `go/call` rule): a function named `init` is called `(c/call init x)`.
  As a list head only a callee can collide: type forms are read in type positions only (§5.2).
- **Labels** are keywords: `(label :again)`, `(goto :again)`. **Members** are the names of `.-f`
  symbols and of member keywords in designators (`:x`). **Tags** are symbols in `(struct s)`.
- **Keywords of the standard** are never identifiers of the forms: type specifiers are type symbols
  (§5.1), storage classes metadata (§6.1), statements heads. A C23 keyword is an identifier in an older
  file (`int typeof;` in `:c89`), written as a symbol as any identifier.
- **Reserved identifiers** (`__x`, `_X`) are ordinary symbols; the builtins `__builtin_*` are callee
  symbols the checker knows (§7.9).

### 4.5 Programs and linkage

A program is a set of units, named outside the forms: a corpus' action, or a user's program's
`program.edn` (REAP7's shape, `:c` sources). Each unit's external declarations have C's linkage
(6.2.2): the checker derives it from storage classes and scope, the builder links the units by name, and
the tentative definitions and composite types of 6.9.2 and 6.2.7 are resolved per unit then across
units as a linker resolves common symbols (gcc 15's default `-fno-common`: two definitions of one
external object are a link error).
An array defined without a length after a declaration in the same scope that gave it one has that length (`extern int a[5];
int a[] = { 1 };`: five elements), as gcc merges the two before it reads the list; a block's `extern` gives the file scope
none (test/c/run/array-length-before.c).

**The node program is the same text in every run** (queue 885, after-tag 288). A static of no name of its own (a static local, a
compound literal outside a frame, a frame temporary of a static initializer) is keyed and named by a count in its item, the
function (its nested functions' included) or the object's initializer that makes it: `OWNER.LABEL.N`, the label `temp`, `clit` or
the static local's C name (`a_ctz_32.debruijn32.1`, musl's). A fresh object keyed and named it before, and its name printed an
identity (`java.lang.Object@HASH`): 146 of the 2,388 linked programs changed text from run to run. The key is still unique where
the fresh object made it so (two temporaries never share a static), and both links (the fragments', `link-text`, and
`build-program-direct`) name each static alike, so `CI_LINK_CHECK` compares their texts as they are.
`c.judge-test/anon-statics-reproducible` (test/c/judge/reproducible/).

**A function alias is its target** (item 281; gcc 15.2's and clang 23's answer to queue 867's alias.c). A function that an
`alias ("f")` attribute declares and the link takes (a weak one no strong definition overrides) is f: one function, one id
and one address, so `&alias == &f`, as gcc's and LLVM's alias names its target's symbol. Both links (`link-text` and
`build-program-direct`) choose the functions before anything takes an id, then resolve an alias's key to its target's,
through a chain of aliases (`fn-target`), wherever an id is taken: a call, an address in code or in a static initializer,
the constructors' arrays, `main`. The alias has no function of its own and the text no `fnalias` (before, it had its own id,
so `&dbl == &twice` was 0, and an alias of an alias faulted when its fnalias came first). A program its host calls by name
(`bin/ci nodes --by-name`: pyi's and Bun's C libraries, go/arbace/clib) also holds the names of the external aliases the link
took, each `(fn N NAME)` and `(fnalias N TARGET)` at its end, which no code of it refers to; the loader's table gives the name
the target itself (clib-names-1225: musl's `malloc` is a weak alias, and without its name every library lost it). A target no unit defines keeps its
`(fn ID NAME)` line, undefined, and C's link refuses it by its name alone. An object's alias was its target's address already
(`alias IDX TARGET 0`), and a thread-local object's alias has its target's own index, no `alias` line (doc/core/SPEC.md §12.19;
test/c/run/tls-alias.c). Rows in test/c/judge/884-run/ (`alias-*`).

**One symbol, several files** (c-real-1223; gcc 15.2's and ld's answers at -O0 and -O2, test/c/judge/link-symbols.edn). The link
takes one definition of a symbol, by one rule for objects, functions and aliases (`link-takes?`): a strong one over a common one,
over a weak one, over an inline one gcc emits no body of (`inline-only`), whatever the order of the files; of several weak ones the
first; of common ones the largest and the most aligned. Two strong definitions in two files are refused, class `link-multiple`,
with their names (ld's `multiple definition of`), a tentative definition counted as the definition it is at its file's end (C23
6.9.3; gcc's default is `-fno-common`); it is a common one under the attribute `common` or the option `-fcommon`. A thread-local
definition beside a plain one is refused too. Any declaration of the file makes its definition weak, before it or after, a block's
as well. The object taken gives the symbol its size, so another file's `extern long wk[]` reads all of it. A call of an
`always_inline` function gcc emits no body of takes the file's own body, its address the symbol's function. An inline definition
under a library builtin's name (`toupper`, not `random`) is emitted: gcc's own declaration of it is not inline.

**The link's order** (c-static-order-1223; main's ruling, built as recommended, not ruled by the user). Both links (`link-text`,
`build-program-direct`) keep the objects they take in a LinkedHashMap in the link's order, each symbol where its first candidate is
(`link-objects`), so the objects' statics are numbered and their initializers run in that order: a HashMap's order numbered them,
and a presized `putAll` (672cd99d6c) moved cross.c's `arena` from static 1 to 4. The aliases are resolved in the link's order too
(`link-aliases!`, by each candidate's unit and place), so a file's own object the link keeps for an alias, where another file's
definition takes the name, is numbered as the link meets its alias. The functions the link takes (`chosen`, new-prog's) stay a
HashMap, emitted and numbered in its order, and so are the aliases' own symbols (an object alias's static): it is filled by `.put`
alone and never presized, so its order is deterministic for one program (a HashMap's order hangs on its keys, the largest size it
reached and the order of the keys a bucket holds), the same in both links and in every run. Core-bound's sources part guards them:
cross.c, statics-order.c and statics-alias-b.c with -a.c built again by ci's builder against their node programs byte for byte
(through `link-text`), and statics-order.c and the alias pair with musl by both links, their texts required equal
(`CI_LINK_CHECK=1`, which holds `build-program-direct` to `link-text`). `chosen` becomes the link's order when those records are
renewed for another reason.

An alias is a symbol of its own file at its target's place there, as in ELF: where the link takes another file's definition for a
weak target, the file's own body or object is kept for the alias (`alias-target!`), so `f` is the other file's and its alias this
one's. Its references to the symbol, a call of itself too, are to the definition taken.

musl is the static link's archive (the coordinator's ruling, 2026-12-23: what Arbace builds is static). A definition of the
program's, a weak one too, satisfies a reference, and no unit of musl's comes for it; a unit that comes for another symbol
(`pulled`, asked only where the program and musl share a name) counts as a file of the program: its strong definition is taken
over a weak one and refused beside a strong one (`int optind;` with a call of getopt). A weak reference pulls no unit: the address
is 0 unless a unit pulled for something else defines the name. Other layers' links of several units (C++'s, Rust's and LLVM's
runtimes) take the same ranks without the refusal and without `pulled`: every unit they link counts.

Before, an object's weakness was not read and the first initialized definition was taken (a reader of a longer one went past its
end), two strong ones linked without a word, and an alias followed its target's symbol to another file. Known limits: a losing
weak definition that refers to a name nothing defines is linked, where ld refuses the program (its section stays in the file); a
binary constant converted to a decimal type when translated has the quantum of gcc's run-time conversion, not that of gcc's own
folding (the values are equal).

**An alias of nothing the unit defines** (item 281's follow-up and item 407; gcc 15.2's and clang 23's answers data/c282,
alias-undefined-target.c and chk2's alias-undeclared-target.c and alias-external-target.c, 2026-12-22). A file-scope function
whose `alias ("T")` attribute (not `weakref`'s) names a T the unit does not define (a function or an object), whether the unit
declares T, calls it or neither, is refused by the checker when it compiles or builds (`compile`, `results`), at the alias's
line, with gcc's message: `'A' aliased to undefined symbol 'T'` (gcc's handle_alias_pairs, cgraphunit.cc:1567; clang: "alias
must point to a defined variable or function"). gcc gives that message for a T the unit declares and calls too, not
:1583's "aliased to external symbol" its source reads (alias-external-target.c, line 6). A T that is itself a function's alias
is a symbol the unit has (alias-chain.c): it is refused, if at all, as that alias.

## 5. Types

### 5.1 Type forms

| C (6.2.5, 6.7.3) | type form |
|---|---|
| `void`, `char`, `int`, `float`, `double` | `void`, `char`, `int`, `float`, `double` |
| `signed char`, `unsigned char`, `short`, `unsigned short` | `signed-char`, `unsigned-char`, `short`, `unsigned-short` |
| `unsigned`, `long`, `unsigned long`, `long long`, `unsigned long long` | `unsigned`, `long`, `unsigned-long`, `long-long`, `unsigned-long-long` |
| `long double` | `long-double` |
| `bool`, `_Bool` | `_Bool` (all standards; `bool` in C23 is the same keyword type, N2) |
| `_BitInt(17)`, `unsigned _BitInt(7)`, `signed _BitInt(4)` | `(bit-int 17)`, `(unsigned-bit-int 7)`, `(bit-int 4)` |
| `float _Complex`, `double _Complex`, `long double _Complex`, `_Complex T` | `(complex float)`, `(complex double)`, `(complex long-double)`, `(complex T)` |
| `_Decimal32`, `_Decimal64`, `_Decimal128` | `_Decimal32`, `_Decimal64`, `_Decimal128` |
| `_Float16`, `_Float32`, `_Float64`, `_Float128`, `_Float32x`, `_Float64x`, `__bf16` (GNU) | the same symbols |
| `__int128`, `unsigned __int128` (GNU) | `__int128`, `unsigned-__int128` |
| `T *` | `(* T)` |
| `const T`, `volatile T`, `restrict T` (on pointers) | `(const T)`, `(volatile T)`, `(restrict T)`; nested in written order, outermost first: `T *const volatile` is `(const (volatile (* T)))` |
| `_Atomic(T)`, `_Atomic T` | `(atomic T)` (6.2.5: the same type), the specifier `_Atomic(T)` marked `:c/of`: its T has no qualifiers (6.7.3.5; the checker's), and the print writes each as it stood (silent-left-1224: `_Atomic CI` of a typedef of `const int` was printed `_Atomic(CI)`, which is wrong C) |
| `T[10]`, `T[]`, `T[n]`, `T[*]` | `(array 10 T)`, `(array T)`, `(array n T)` (a VLA when `n` is not a constant expression, derived), `(array * T)`; `T[nullptr]` is `(array nil T)`, refused by the checker |
| array parameter `T a[static 3]`, `T a[const 3]`, `T a[restrict static n]` | `^:c/static (array 3 T)`, `^{:c/quals [const]} (array 3 T)`, `^{:c/quals [restrict] :c/static true} (array n T)` |
| `R(int, char *, ...)`, `R(...)`, `R(void)`, `R()` | `(fn [int (* char) &] R)`, `(fn [&] R)` (C23), `(fn [void] R)`, `(fn [] R)` (§5.3) |
| `struct s`, `union u`, `enum e` | `(struct s)`, `(union u)`, `(enum e)` |
| `struct s { ... }`, `struct { ... }` | `(struct s [members])`, `(struct [members])` (§5.4) |
| `enum e { ... }`, `enum e : long { ... }` | `(enum e [enumerators])`, `^{:c/underlying long} (enum e [...])` (§5.5) |
| a typedef name `T` | `T` |
| `typeof(e)`, `typeof(T)`, `typeof_unqual(e)`, `typeof_unqual(T)` | `(typeof e)`, `(typeof-type T)`, `(typeof-unqual e)`, `(typeof-unqual-type T)` (GNU's `__typeof__` the same, N2; at C23 and later GNU's spelling marked `^:c/gnu`, which gcc reads keeping a function's `_Noreturn`, and printed back so; GNU's `__typeof_unqual__` and `__typeof_unqual` are keywords in every mode, as gcc's, since kernel-demo K1) |
| the type of `nullptr` | `(typeof nil)` (`nullptr_t` is a typedef name of `<stddef.h>`, §13.4) |

- **Type symbols are never C identifiers.** Every base type symbol is a keyword of every standard
  (`int`, `char`...), joins words with `-` (which no identifier contains), or is a reserved identifier
  (`_Bool`, `__int128`, `_Float32`): so `typedef int bool;` in a `:c89` file, `typedef float float32;`,
  `typedef long int128;` (legal, and common in old C) name typedefs, and the symbols `bool`, `float32`,
  `int128` are those typedefs. `signed`, `signed int` are `int`; `short int`, `signed short` are `short`;
  plain `char` is its own type (signed on the target, §12.2).
- **Qualifiers** are wrapper forms, in the order written, outermost first; a consumer compares types
  with the qualifier set (6.2.5's qualified types), so `(const (volatile int))` and
  `(volatile (const int))` are one type, and the converter writes C's order: `const volatile int x` is
  `(const (volatile int))`. A qualifier on an array type qualifies its elements (6.7.4.1):
  `const int a[3]` is `(array 3 (const int))`.
- **`T[*]`** occurs only in a prototype's parameter. **`static`** and qualifiers inside a parameter's
  brackets are metadata on the `array` form (`^:c/static`, `:c/quals`), since a literal size cannot carry
  metadata.
- **Function types** are `(fn [params] R)` (§5.3); `R` is a type form. GNU's `__attribute__((mode(DI)))`
  and vector types are attributes (§5.6, §14).
- **Address spaces, `_Nonnull`, `__ptr32` and Microsoft's `__declspec`** are read and printed only, as
  `:c/gnu-attrs` or `:c/quals` entries (§14); `__declspec(T...)` as a declaration's attribute `(__declspec "T...")` in
  `:c/decl-attrs`, its tokens as written (2026-11-17).

### 5.2 Where types are written

- As the **tag** of a declared name: `^int n`, `^{:tag (* (const char))} s`. Metadata `^T` is
  `{:tag T}` (the reader's rule for a symbol), so a type that is a symbol needs no map: `^size_t n`.
- As the tag of a **parameter vector**: the function's return type (§5.3).
- As the **first argument** of the heads that take a type: `conv`, `sizeof-type`, `alignof-type`,
  `compound-lit`, `typeof-type`, `va-arg`, `offsetof`, `types-compatible?`, `generic`'s associations,
  `lit` (§8), `c/typedef`.
- Inside type forms.

A symbol in a type position is a type: a base type symbol or a typedef name; the converter has decided
it (C's grammar needs the typedef names in scope to parse, 6.7.8, and the parse's decision is structure
here). A type form is never an expression: there is no ambiguity for a consumer.

**Where a declaration hides a typedef's name** (hidden-names-0102, closed-names-0102; C23 6.2.1p7; gcc 15.2.0's answers, test/c/neon-names/hides.c, again.c and apart.c as assertions): the parser
decides by it which of two forms a text is, so its scopes are gcc's. An enumerator's name is an ordinary identifier from the end of its own value on: in `enum { A, T = sizeof
(T), U }` the inner `T` is the type. A declarator's name begins behind the declarator, its array bounds and its GNU attributes (`int T __attribute__ ((aligned (sizeof (T))))` asks the type; gcc
declares it behind them, a parameter's too), and before its initializer, but `__auto_type`'s behind its own, also beside a qualifier, a storage class or an attribute. A variable of `__auto_type` and a label of `__label__` may have a typedef's name. The names of a
function type's parameters end with its parentheses, a nameless one's too (`(int (*) (int T)) 0`); a function's body has those of the list nearest its name alone: in `int (*f (int a)) (int T) { ... }` it has `a`,
and `T` is the type. What an old-style parameter's declaration declares (`int f (a) enum { A, T } a; { ... }`) ends with the function. In no scope, so any name, a typedef's too: an asm operand's (`[T] "r" (n)`), a label of
`asm goto`, a member in GNU's old designator `{ T: 1 }`. Behind the block, the loop or the statement that hid it the name is the type again. The reader
refused or misread the enumerator behind a comma, the attributes, `__auto_type`, `__label__` and the nameless function's names before; of the misread ones the checker refused the unit (`unexpected type name`).

**A type forgotten in a parameter list is refused** (closed-names-0102): in an old-style list a name that is a type's is none (`int f (crew_t, T);`, `crew_t` unknown), and a parameter has at least one specifier or attribute (`int f (T, crew_t);`:
`unknown type name 'crew_t'`; `int f (T, );`), in every standard, as gcc does under -fpermissive too. Both were read, the unknown name as an `int` or as a list that says nothing of the calls. What gcc takes under -fpermissive alone,
`int f (crew_t);`, the checker refuses but where it runs permissively (arbace.c.run's check-read), as before.

**A C23 attribute of gcc's** (`[[gnu::aligned (sizeof (long *))]]`) reads its arguments as expressions, a type name that ends in a star among them, in the parentheses of sizeof, _Alignof, typeof, _Generic, a `__builtin_`, a cast or a compound literal (test/c/neon-names/bracketed.c); but not yet
a star in the list of a function type inside them (`[[gnu::aligned (sizeof (int (*) (T *)))]]`), which is refused still, where `__attribute__` takes it;
words that are no expression (`[[gnu::unheard_of (T *)]]`) stay balanced tokens, which gcc ignores with the attribute.

### 5.3 Function types and parameters

```
(fn [param*] R)
param = T              ; an unnamed parameter of type T
      | ^T name        ; a named parameter (the name's tag is its type)
      | void           ; alone: (void), no parameters
      | &              ; last: ..., variadic
```

- `(fn [] R)` is `R()`: in a `:c23` file the same as `(fn [void] R)` (6.7.7.4), before C23 a function
  without a prototype (its calls' arguments get the default argument promotions, derived). The printer
  prints `[]` as `()` and `[void]` as `(void)` (N2 does not merge them).
- Parameter names in a prototype are kept (they are spelling, but cemit prints them, and they make the
  print readable); attributes of a parameter are metadata on its name, or on the type form of an
  unnamed one.
- An array or function parameter type is written as declared (`(array 10 int)`, `(fn [int] int)`); its
  adjustment to a pointer (6.7.7.4) is derived.
- A **function definition's** parameter vector is the same grammar (`c/defn`, §6.4); a C23 definition
  may have unnamed parameters (`[int]`).
- **K&R definitions** (before C23): `int f(a, b) int a; char *b; { ... }` is
  `(c/defn f ^int ^:c/kr [^int a ^{:tag (* char)} b] ...)`: the identifier list's order is the vector's,
  each parameter tagged with its declared type (an undeclared one `^:c/implicit-int`), `:c/kr` marks the
  form (the declarations' order and grouping are `:full`'s).

### 5.4 Struct and union types

```
(struct tag)                     ; a reference: struct tag
(struct tag [member*])           ; a definition: struct tag { ... }
(struct [member*])               ; an anonymous definition: struct { ... }
(struct tag [])                  ; an empty definition (GNU): struct tag {}
member = ^T name                       ; a member
       | ^{:tag T :c/bits n} name      ; a bit-field
       | (c/bits T n)                  ; an unnamed bit-field: T : n; (n may be 0)
       | (struct [...]) | (union [...]) ; an anonymous member (6.7.3.2), tag allowed (GNU, -fms-extensions: read and printed only)
       | ^{:tag (array T)} name        ; a flexible array member, last
       | (c/static-assert e msg?)      ; C11's static assertion among the members
```

`union` is the same. The vector keeps the members' order (a Clojure map would not, and the reader would
refuse duplicate keys). Attributes on the type are metadata on the form, attributes on a member
metadata on its name (§5.6):

```clojure
(c/struct point [^int x ^int y])                       ; struct point { int x, y; };
^{:c/gnu-attrs [packed]} (struct hdr [^char tag ^int len])
(struct [^{:tag unsigned :c/bits 3} kind
         (c/bits unsigned 0)
         ^{:tag unsigned :c/bits 5} flags
         (union [^int i ^float f])
         ^{:tag (array char)} name])
```

A definition inside a type form defines the tag in the scope where the form stands (a parameter list,
a cast, `sizeof`'s operand, a compound literal), as in C; the same tag defined twice with the same
content is C23's tag compatibility (6.7.3.4), derived. A function definition's parameter list shares
its scope with the body's block (C11 6.2.1p4): a tag and an enumerator the list declares are the body's
too (item 360, gcc 15.2's answer data/357 k4: `enum { PK = 2 } k` in the list, `int pl[PK]` in the body;
gcc warns that it "will not be visible outside of this definition or declaration", ci emits no
warnings), and none outside it; a prototype's (a declaration's) list is its own scope, ended with it.
A selection and an iteration statement is a block of its own since C99, and so is each substatement (6.8.4p3, 6.8.5p5; `with-head-scope`,
c-cures-2-1226): a tag or an enumerator its controlling expression declares ends with the statement and may be declared again in a
substatement. Until then only a `for`'s did: after `if (sizeof (struct foo { double b; }))` the enclosing block's `struct foo` had 8 bytes,
without a word, and a second one in the substatement was a redefinition. In C90 the enclosing block has them, as gcc does.
An ordinary identifier that the same C block declares already as another kind of symbol is an error,
gcc's "'SK' redeclared as different kind of symbol" (diagnose_mismatched_decls; `different-kind!`):
an object or a function against an enumerator, a typedef or a parameter, an enumerator against an
object, a function, a typedef or a parameter, a typedef against an object, a function, an enumerator
or a parameter. The C block is the file, a block, or a definition's parameters with its body's
outermost block; it is not the converter's `let`: a `let` that is an item of a block (the
declarations after a statement, a definition's body's first one) continues the block's scope
(`:cont`, `block-entry`). gcc 15.2's answers: item 367, data/885s k9 and k9b (an object after the
block's or the list's enumerator) and data/885t's other orders and kinds: an enumerator after an
object (k12, k16 at file scope), a typedef against an enumerator or an object (k13, k14, k17, k24),
an object or a function after an enumerator (k15, k18 to k21, k26, k27: static, extern,
uninitialized, after a statement, at file scope), a parameter after its list's enumerator (k22,
refused in `params-of`); item 369, a parameter that the body's outermost block redeclares (k28: "'a'
redeclared as different kind of symbol", not "redefinition of parameter"). Item 370: an object that
the same C block defines again, after a statement too, is "redefinition of 'a'" (k29,
`block-defined?`). Item 371: k24, `{ int SK = 2; typedef int SK; ... }`, is refused at the typedef
(ci refused it at the use, "unexpected type name 'SK'"). A `for` clause, an inner block, a switch body
and a statement expression are blocks of their own (k10, k25, k30, k31: ok). C23's `auto` has its own
error ("underspecified declaration"). gcc 15.2's answers data/885u (chk/, with each error's line)
settle the VM's probes 885u: refused as ci's, a parameter's enumerator after it (k35), a file-scope
typedef then an object (k37), a typedef, an enumerator, a function and an extern declaration in the
body's outermost block against a parameter (k40 to k43), an object after a statement there (k44), a
static object defined again after a statement (k45, "redefinition"); accepted as ci's, an enumerator
at file scope after a block's extern declaration of the name (k38: that entry is not the file's own).
**The omit round, items 372 to 376** (decision 86; asm-names' rows; ci got each wrong at fc5d2c58c):
- Item 372 (k23, `{ typedef int SK; int SK = 2; return SK; }`): the reader's checkTypeName (`typename-tok?`) takes a name as
  the typedef's no longer where the scope that has the typedef declares it after it as an ordinary identifier, an object's, a
  function's or an enumerator's: the declarator's identifier hides the typedef name from its end on (C11 6.2.1p4 and p7), as
  gcc reads it. ci's reader took `SK` at `return SK` as the type name ("unexpected identifier, expected primary expression");
  the checker now gives gcc's "'SK' redeclared as different kind of symbol". cc's Scope.ident, which the reader follows, takes
  a scope's first declaration of a name; only a typedef followed by an ordinary declaration of its name in its own scope, a
  constraint violation, reads differently (the census: no record program's or musl unit's forms move).
- Item 373 (k33, k34): an object with no linkage that the same C block declares again (block-entry: after a statement too),
  neither extern nor thread-local, of a compatible type and not both initialized (that is "redefinition"), is
  diagnose_mismatched_decls's "redeclaration of 'a' with no linkage".
- Item 374 (k32): an enumerator that the same C block declares again after a statement is "redeclaration of enumerator 'A'",
  as one the scope declares again was, but where the enumeration's tag is the block's already (a C23 repeated definition: the
  base's reading kept).
- Item 375 (k39, `int x; int x (void);`): an object and a function of one name in one scope are "'x' redeclared as different
  kind of symbol" (diagnose_mismatched_decls's different TREE_CODEs), where ci said "conflicting types for 'x'".
- Item 376 (k36, `int f (enum { SK = 1 } k, int SK);`): a prototype's parameter named as an enumerator its list declares
  before it is refused as a definition's is (k22).
These are gcc's answers now (data/885v chk/, each error's line): refused, `int a = 1; int a;`, `int a; int a = 1;`, two
`static int a;` and `static int a; int a;` in a block (k46 to k49, "with no linkage"), `int x; int x (void);` in a block and
`int x (void); int x;` at file scope (k51, k52, "different kind"), an enumerator of another tag after a statement (k56), a
typedef then an enumerator or an object of its name, used after (k57, k58), and `int a; double a;` ("conflicting types",
k50); ok, a tagged enumeration defined again after a statement (k55) and a nested prototype's enumerator (k59). ci's answer
is gcc's on each.

**Item 379 and k54** (decision 86; asm-names' rows, gcc 15.2's answers data/885v chk/, line 2 each; ci took k53 and k60 and
said "conflicting types for 'x'" on k54 at e3d1d2ee9):
- k53 (`int x; g (); int x (void);` in a block): an object and a function of one name in the same C block, after a statement
  too (block-entry), are "'x' redeclared as different kind of symbol", as item 375's in one scope.
- k54 (`int x;`, then `extern int x (void);` in a function): a block's extern against the file scope's declaration of the
  other kind is the same error.
- k60 (`int a;`, then `extern int a; int a;` in a function): an object with no linkage after a block's extern of an object the
  file defines before it (a tentative definition too) is "redeclaration of 'a' with no linkage": duplicate_decls merges the
  extern with the definition, so the object follows no extern declaration (c-decl.cc's "declaration of 'a' with no linkage
  follows extern declaration" is for an extern the file does not define).
Built on these and answered since (gcc 15.2, data/885w chk/, asm-names' rows): refused, a block's `extern int x;` against a
file-scope function (k62, "different kind"; "conflicting types" before), `extern int a; int a;` in a block after a file-scope
`static int a;` (k66, "with no linkage"), a function, a statement, then an object of its name in a block (k67) and an object,
a statement, then an `extern int x (void);` (k69, "different kind"; ok before); ok, an object and an inner block's function
(k68).

**Item 384** (decision 86, gcc 15.2's answers data/885w chk/; asm-names' rows; ci took the four at aeca3484d):
- k61 (`int x;`, then `int x (void);` in a function): a block's function declaration with no storage class has the linkage an
  extern one has (6.2.2p5), so it is "'x' redeclared as different kind of symbol" as k54's (line 2).
- k63 (`extern int a; int a;` in a block, no file-scope declaration, line 1) and k65 (the same after a file-scope `extern int
  a;`, line 2): the object follows a block's extern that no definition merged, still DECL_EXTERNAL: diagnose_mismatched_decls's
  "declaration of 'a' with no linkage follows extern declaration".
- k64 (`int a;`, then `extern int a; static int a;` in a function, line 2): a static object after a block's extern of an object
  the file defines is "redeclaration of 'a' with no linkage", as k60's.
Built on the same reading and answered since (gcc 15.2, data/885b chk/, asm-names' rows): `extern int a; static int a;` in a
block with no file-scope declaration "follows extern declaration" (b6), and so `extern int a; int a;` in a function before the
file's `int a;` (b7). A block's function declaration with no storage class is not compared with the file's function of its name for
conflicting types (the base's reading).

### 5.5 Enumerated types

```
(enum tag)                           ; a reference
(enum tag [enumerator*])             ; a definition; (enum [...]) anonymous
enumerator = NAME | [NAME expr]      ; with an explicit value
```

```clojure
(enum hue [RED [GREEN 3] BLUE])                         ; enum hue { RED, GREEN = 3, BLUE }
^{:c/underlying unsigned-char} (enum hue [RED [GREEN 3] BLUE])   ; enum hue : unsigned char { ... }
^{:c/underlying long} (enum big)                        ; enum big : long;  (a C23 forward declaration)
```

An enumerator's implicit value (the previous plus one) and the enumerated type's compatible integer type
(6.7.3.3; gcc's choice, §12.3) are derived, never written. Attributes on an enumerator: metadata on its
symbol or on its vector (`^{:c/attrs [deprecated]} [OLD 1]`). A directive between enumerators is an element of the vector
(§9.2, CS329 (a)).

### 5.6 Attributes

C23's attributes (6.7.13) are `:c/attrs`, GNU's `__attribute__((...))` `:c/gnu-attrs`, both a vector of
attributes in source order:

```
attribute = name                        ; [[deprecated]], [[fallthrough]]
          | [name arg*]                 ; [[nodiscard("why")]], [[gnu::aligned(8)]]
name      = symbol                      ; a standard attribute: deprecated
          | ns/symbol                   ; a prefixed one: gnu::packed is gnu/packed
args      = forms (C context)           ; a standard or gnu:: attribute's arguments: expressions
          | "balanced tokens"           ; another vendor's: the tokens' text, one string
```

An unprefixed or `gnu::` attribute whose arguments no expression list reads (gcc ignores an unknown attribute's
arguments as balanced tokens: `[[unknown_attribute(!)]]`) holds its tokens' text as one string too, on a vector marked
`^{:c/tokens true}`, printed as the tokens (n-c-last, round 54).

```clojure
(c/declare ^{:c/attrs [[nodiscard "why"]]} f ^int [void])     ; [[nodiscard("why")]] int f(void);
(c/struct ^{:c/gnu-attrs [packed [aligned 8]]} s [^char c ^int i])
                                    ; struct __attribute__((packed, aligned(8))) s { char c; int i; };
(c/declare ^{:c/gnu-attrs [[format printf 1 2]]} logf ^void [^{:tag (* (const char))} fmt &])
                                    ; format(printf, 1, 2): printf is the attribute's identifier
(c/var ^{:c/attrs [[clang/annotate "\"x\" , 1"]] :tag int} v)   ; [[clang::annotate("x", 1)]] int v;
```

The metadata goes where C puts the attribute: before a declaration (on its form's name, with
`:c/attrs-at :decl` when it precedes the specifiers rather than following the declarator; the
distinction is spelling for every standard attribute but N3220's appertainment rules, which the checker
applies), after a declarator's identifier (on the name), after a `*` (on the `*` form), on a struct,
union or enum (on the type form), a member, an enumerator, a parameter, a label (on the `label` form), a
statement (on the statement form). An attribute declaration is `(c/attr-decl attribute...)`:
`[[fallthrough]];` is `(c/attr-decl fallthrough)` (6.7.1). `[[__nodiscard__]]` is `nodiscard` (N2).

**The keys as built** (each a vector of attributes; GNU's are kept as `(__attribute__ attribute...)` items in it, and print as they
stood). The place decides the key, so the print puts each back where it stood:

| where it stood | key, and what it is metadata on |
|---|---|
| before a declaration's specifiers; after them (`struct s [[x]] v`) | `:c/decl-attrs`, `:c/type-attrs`, on the name (a parameter without a name: on its `:c/spec`) |
| after the declared name; after a `*`; after an array's `]` or a function's `)` (C23) | `:c/attrs`, on the name; on the `*` form; on the `array` or `fn` form |
| after the whole declarator | `:c/after-attrs` on the name (`:c/after-at` `:array` or `:function`: what C23's appertains to) |
| **after a parenthesized declarator's `(`** (queue 873): `void (__attribute__((ms_abi)) *r)(int)` | **`:c/paren-attrs`**, on the type form the parenthesized declarator is applied to (here the `fn` form); on the name in `c/declare` and `c/defn`, whose function type is taken apart. A vector of attribute vectors, one a pair of parentheses that has some, the outermost first. GNU's only: C23 has no `[[...]]` there |
| among an array's qualifiers (queue 873): `int a[static const __attribute__((x)) 3]` | `:c/index-attrs`, on the `array` form; printed after `static`, before the qualifiers (as a `*`'s are). The checker takes `static`, qualifiers and these attributes only on a parameter's own array declarator and refuses them anywhere else (`sizeof(int [const 3])`, a variable's, a typedef's, an inner one), gcc 15.2's "static or type qualifiers in non-parameter array declarator" (after-tag 271's family, 879's review 6 (b): main's run of q5.c; c-decl.cc:7220 and 7583; check.ae's `*param-type*`) |
| alone in a parameter list (queue 873): `int f(__attribute__((x)));` | `:c/lone-attrs`, on the parameter vector `[]`: no parameter (gcc ignores them) |
| after the comma before a later declarator | `:c/list-attrs` on its name where the declarators stay one declaration (`c/group`), else it is that declaration's `:c/decl-attrs`. Before a later member's declarator it is refused, as gcc 15.2 does |
| with a nameless bit-field's specifiers; with a type name's in `va_arg` (queue 873) | `:c/decl-attrs` and `:c/type-attrs` on the `c/bits` form; `:c/spec` on the type form, as every type name's |
| specifiers that do not go together, `short float`, `long struct S` (c-pp-dg-1224): on the declared name, a member's, a parameter's, or a type name's `:c/spec` | `:c/bad-specs`, the vector of the specifiers' words as written (a tag's, `typeof`'s or `_Atomic(T)`'s text one word); the type is the one the reader takes, the checker refuses it, the print writes the words |
| a parameter, or a function's definition, whose specifiers have `typedef` (c-pp-dg-1224) | `:typedef true`, for the checker to refuse |
| before a label; after its `:` | `:c/attrs`, on the `label` form: C23's print before it, GNU's after the colon (GNU's there are the label's, whatever follows; before `case`'s and `default`'s statements only an attribute statement, below) |
| an attribute and a `;` where a statement stands | the statement `(c/attr-decl attribute...)`, also `__attribute__((fallthrough));`; GNU's before an expression statement that is no block item is refused (gcc reads a null statement there and leaves the expression outside the `if`) |
| the first parameter of a function without a name: `int (__attribute__((x)) int a)` | the parameter's own, `:c/decl-attrs` (queue 873: it was dropped) |

`(c/var ^{:tag (* ^{:c/paren-attrs [[(__attribute__ ms_abi)]]} (fn [int] void))} r)` is the example; the fixtures of every place are
`test/c/judge/paren-attrs/`, one program a place. What a nested declarator's attribute means is gcc's "Attribute Syntax": a type attribute
(`aligned`, `mode`, `vector_size`) is the type's at that point (`char (__attribute__((aligned(16))) *p)` points to an aligned char, `p` itself is not
aligned); any other (`weak`, `alias`, `unused`) is the declaration's when no `*` stands between it and the name. `packed` there does nothing:
gcc 15.2 ignores it with a warning (`int (__attribute__((packed)) c);` is aligned as ever), where clang packs the member; after the declarator or before
the specifiers it packs in both. `vector_size` on a pointer is the pointed-to type's, on an array its element's, on a function its return type's, down to
the innermost. A pointer keeps its type under `mode`; an array or a function in parentheses under it is an error. A parameter's `mode` and `vector_size` count in its
function's type in every place (queue 873). GNU's type attributes after a `*` (`int *__attribute__((aligned(16))) p`) are the pointer's, as in parentheses there.
Of several `aligned` in one parenthesis the last counts, of nested parentheses the inner one (gcc 15.2). Outside a declarator's
parentheses, of several `aligned` on a type (a typedef, a struct or union, an anonymous member's struct) the last counts, on a
variable or a member the strictest (after-tag 258; gcc 15.2's run of data/873/for-main2/aligned-order.c, main 2026-12-20:
test/c/judge/aligned-order/, `c.judge-test/aligned-order`). Where a typedef's are in two places (before `typedef` and after the
name, or in the specifiers and after the name) ci takes the last as attrs-of lists them; gcc's answers for those four (aligned-order.c's
`?` rows) are not recorded.

GNU's calling attributes (`ms_abi`, `sysv_abi`, `interrupt`, `no_caller_saved_registers`, `no_callee_saved_registers`, `force_align_arg_pointer`) are a function type's in every place, `:cconv`
in the checker's type (kernel-attrs-1226): after a `*` they are the function's the pointer leads to, if it does, else the declaration's; on a type that is no function's gcc ignores them
with a warning. Types that differ in `ms_abi` or `no_callee_saved_registers` are not compatible (gcc's `ix86_comp_type_attributes`). ci refuses `ms_abi` as before; the core's printer of C as Rust reads them (doc/core/SPEC.md §15.50).

**Refused by name** (after-tag 277, 879's review 5; queue 870's rule): `mode` on a type name (`sizeof(int __attribute__((mode(DI))))`, gcc 8),
"the attribute mode in a type name", where a nameless parameter's counts; and `alias`, `weak`, `weakref`, `ifunc`, `constructor`,
`destructor` or `section` in parentheses that hold a function's parameter list too (`int (__attribute__((alias("g"))) f(void));`,
gcc gives f the alias), "the attribute alias in the parentheses around a function's declarator" (test/c/judge/refused-277/).
An attribute of the declaration after a `*` next to the name (`extern int *__attribute__((alias("x"))) p;`) is the declaration's
since 870's review F1. **Without a name** (c-silent-2-1223; read, printed and dropped before): `aligned` and `vector_size` on a type name
are the whole type's, a pointer's and an array's too, the last of several `aligned` counting, a lower one than the type's own as well;
`aligned` on a nameless bit-field moves it and what follows it, the structure's alignment left, and on any bit-field a lower
alignment than its type's is the field's (test/c/run/aligned-names.c). An enumeration's `aligned` straight after its `}` is ignored, as in gcc, in a type name, a
typedef, a member and a variable alike; before the type, after a qualifier that follows the `}` or after the declarator it counts; the same
for each of a list of declarators. C23's spelling after any specifiers is their type's (post-aligned): `int [[gnu::aligned(16)]] *p, i;` aligns i and what p points to, never p, a function's result
too; the declaration's own `aligned` replaces a typedef's or raises a member's; none counts beside an enumeration's `packed` that packs, and `[[gnu::packed]]` there is ignored. An attribute before `struct` in a declaration without a declarator is ignored, as in gcc. After a
structure's or a union's `}` C23's spelling aligns a variant of the type alone (`struct { char a; } [[gnu::aligned(8)]]` has size 1 and alignment 8, its tag 1),
and `[[gnu::packed]]` is ignored (c-silent-3-1223, test/c/run/attributes-after-body.c; both were taken as GNU's). After a pointer's star it
is the pointer type's, `int *[[gnu::aligned(16)]] p` (it was dropped), beside GNU's after the same star the greater of the two (c-silent-4-1223,
test/c/run/attribute-variants.c). Of several `aligned` among the specifiers of a typedef or a type name the last of the first place that has
one counts, a run of attributes being one place, C23's before GNU's in it, the declarator's after them (convert.ae's :c/place; the last
of all, before c-silent-4-1223); in a type name none beside an enumeration's `packed`, which on one of an underlying type changes
nothing (test/c/run/aligned-places.c).
`__alignof__` and `_Alignof` of an expression give, as gcc 15.2's, the place's alignment: a name's own; a member's as it is laid out, so 1 in a
packed structure and the pack under #pragma pack; of `*p` the larger of its type's and of what p pointed to before it was cast (`*(char *) lp` is a
long's 8), an address taken and read through being the object (`*&x`), `p[0]` as `*p`; a cast's without its typedef's `aligned`; else the type's
(check.ae's place-align; the type's for all but a name before c-front-1230; test/c/run/alignof-places.c). Not taken over: `*(p + 0)` and `0[p]`, which are
`*p` to gcc and here their type's. A
union's own counts as a structure's (aligned-names.c; the one taken everywhere, the other dropped, before c-silent-2-1223). An enumeration's `packed`
that an `aligned` precedes (`aligned(8), packed`) is dropped, as in gcc, which warns; before the `aligned` it packs. A type name may begin with an attribute wherever
one stands (`sizeof(__attribute__((aligned(16))) int)`, `_Generic`, `typeof`, `_Alignas`, a compound literal), not in a cast alone. A compound literal's type name may have alignment
specifiers (6.5.3.6; c-pp-dg-1224): the object is laid out at them, `alignof` of it is its type's, as gcc 15.2 answers; any other type name with
one is refused in gcc's words. ci also accepts two programs gcc refuses: an array element
aligned past its size, and `mode` on an array outside parentheses.

**Calling conventions** (queue 873). ci has one, the C target's own, x86_64's System V. `ms_abi`, and `preserve_none`, which gcc 15.2 does not know and ignores (ci is the stricter there), are refused by name
(`by-design`, "the calling convention ms_abi (SPEC §14)") wherever the attribute stands, in the program's forms or its headers', also in a cast or
a `sizeof`; until then they were read and ignored. In an object of our
own back end `ms_abi` is refused at a call and at a definition alone, not at a type nothing uses (khost-1226). `cdecl`, `stdcall`, `fastcall`, `thiscall` and `sseregparm` are i386's: gcc 15.2
ignores them on x86_64, with a warning, and so does ci; it accepts `regparm(2)` there without one, and `sysv_abi` is the default itself.

**Dropped on purpose,** the meaning unchanged: `__extension__` before a declaration or inside a declarator (it silences pedantic warnings only), and
in an expression wherever it decides nothing (§7.7's table);
parentheses in a
declarator that change nothing and hold no attribute (`int (*(*f))(int)` prints `int (**f)(int)`); the `;` of a null statement after a label that has a
statement after it. Not dropped: several `_Alignas` on one declaration (6.7.6: the strictest counts, §6.1), of which the last alone was kept until
queue 873, also when it was the weaker.

Which attributes mean something to a consumer: `[[deprecated]]`, `[[nodiscard]]`, `[[maybe_unused]]`,
`[[fallthrough]]` are diagnostics only; `[[noreturn]]`, `[[unsequenced]]`, `[[reproducible]]` are
promises (their violation is undefined, §13); GNU's `packed`, `aligned`, `mode`, `vector_size`,
`transparent_union`, `weak`, `alias`, `section`, `cleanup`, `constructor`, `destructor` change layout,
linkage or behaviour and are the checker's and the builder's (`vector_size` is out of eval, §14).

### 5.7 Named address spaces: `__seg_gs`, `__seg_fs`

GNU C's two on x86-64 (gcc 15.2's extend.texi, "x86 Named Address Spaces"; its answers below are its own runs, 2026-12-25): the
object lies at its address from the segment register's base. The checker holds the space as one more qualifier of the object's type
(`:seg-gs`, `:seg-fs`; `space`), so a member, an element and what a pointer reaches have it as they have `const`, a value has none, and
sizes and alignments don't change (seg-gs-1225; before it the words were read and dropped).

- `typeof` keeps it and `typeof_unqual` drops it, but for an array declared of elements there (`int __seg_gs a[4]`; `:space-own`); an array
  type put there whole, `__seg_gs row a` or a member of a structure there, loses it (gcc's c-parser.cc:4687, c-decl.cc:7554). `__builtin_types_compatible_p` ignores it at
  the top as any qualifier and compares it under a pointer, as `_Generic` does.
- **Two pointers into two spaces** (neither space encloses the other, and neither the generic one) convert by a cast alone: an
  initialization, an assignment, a `return`, an argument and a builtin's generic parameter are refused, "from pointer to non-enclosed
  address space"; so are a comparison, a subtraction and a conditional's two arms. A null pointer constant converts to each; `(void
  __seg_gs *)0` is none. gcc warns of a cast between two spaces and ci says nothing. Such a
  cast of an address is no constant (`int *p = (int *) &a;` of static storage: "initializer element is not constant"); one through an
  integer is.
- **Where an object may lie in one:** static storage only. An automatic or `register` object, a parameter (not one written as an array,
  whose pointer points into it), a member by its own type and a compound literal are refused in gcc's words, and so are two spaces on
  one type and a redeclaration in another. A function's return type and a cast's may name one, with no effect.
- **What runs it:** ci, the core's executors and cgo have one flat memory and no segment base, so the builder refuses the unit by
  name, "the address space __seg_gs (SPEC §14)" (`space-key`; the core's unit keeps the words, `:c.space`, so one read back is refused
  too). c2r's object alone prints the accesses (doc/core/SPEC.md §15.35).
- **A builtin's pointer** into a space is refused as an argument is, an atomic's under the name of its size (`__atomic_load_4`); one
  of any type takes it (`__builtin_constant_p`, `__builtin_add_overflow` and its kin).
- The fixture is `test/c/refused/spaces.c`; its mutant `CI_SPACE_MUTANT=one` (one flat space) misses 20 of its 28 lines.

### 5.8 The counter of a flexible array member: `counted_by` and `__builtin_counted_by_ref`

gcc 15's (kernel-survey-1-1226; from extend.texi, c-attribs.cc, c-decl.cc, c-parser.cc and c-typeck.cc at the pin). `counted_by (nr)` on a flexible array member names the
member that counts its elements: one of the same structure, an anonymous member's too, of an integer type. The checker keeps it in the member's record (`:counted-by`) and
refuses in gcc's words what gcc refuses; two definitions of a tag that name other counters are two types. It was read past before.

`__builtin_counted_by_ref (p->v)` had no rule (an unknown builtin's `int`). It is

- `&p->nr`, a pointer to the counter's own type with p's qualifiers, where the array has a counter. p is evaluated once, the array and the counter are not read;
- else, for any array, a null pointer constant of type `void *`, and the argument is not evaluated.

The checker marks the call's result with the counter's (`:by-ref`); the builder and the raise to the core build the address from it (`by-ref-form`), and the core's operation holds the call as
written, so the C is given back. The array counts only as a member access itself (`p->v`, `s.v`, in parentheses too): `*&p->v` has no counter here, nor in gcc's rule as read (its
`&` drops the mark). Refused by name: a counter that is a bit-field (gcc builds an address C has no word for). Tests: test/c/run/counted-by-ref.c, test/c/refused/counted-by.c,
test/core/kernel/object-counted.c with the mutant `counted-null`.

`__builtin_dynamic_object_size (p->v, 1)`, which gcc computes from the counter, is as before in ci; c2r answers it by the counter (doc/core/SPEC.md §15.83).

## 6. Declarations

### 6.1 Storage classes and specifiers

Metadata on the declared name: `^:static`, `^:extern`, `^:thread_local` (also `_Thread_local` and GNU's
`__thread`, N2), `^:register`, `^:auto`, `^:constexpr` (6.7.2), the function specifiers `^:inline` and
`^:noreturn` (`_Noreturn`; C23's `[[noreturn]]` is an attribute, §5.6), and `:c/alignas` (an integer
constant expression) or `:c/alignas-type` (a type): `alignas(16) char buf[64]` is
`(c/var ^{:c/alignas 16 :tag (array 64 char)} buf)`; the specifiers after the first are, in order,
`:c/alignas-more`, a vector of `[:value E]` and `[:type T]` (queue 873). GNU's
`__extension__` before a declaration is dropped (it silences pedantic warnings only; §5.6).

`^:auto` with a `:tag` is the storage class `auto`; `^:auto` without one is C23's type inference
(6.7.10): `auto x = 1.5;` is `(c/var ^:auto x 1.5)`, and the checker infers `double`.

### 6.2 `c/var`: objects

```
(c/var name)            ; T name;         the tag is T
(c/var name init)       ; T name = init;
```

```clojure
(c/var ^:static ^{:tag (* (const char))} name "x")       ; static const char *name = "x";
(c/var ^:extern ^int errno_copy)                         ; extern int errno_copy;
(c/var ^int counter)                                      ; int counter;  (a tentative definition, 6.9.2)
(c/var ^:constexpr ^int N 4)                              ; constexpr int N = 4;
(c/var ^{:tag (struct point)} p (init :y 2 :x 3))        ; struct point p = { .y = 2, .x = 3 };
(c/var ^{:tag (array int)} a (init (at 2) 5 1 2))        ; int a[] = { [2] = 5, 1, 2 };
(c/var ^{:tag (* (fn [int (* char)] int)) :c/asm-label "h0"} handler)   ; ... handler asm("h0");
```

Whether a `c/var` is a definition, a tentative definition or a declaration, and its linkage, are C's
rules over its storage class and scope (6.2.2, 6.9.2), derived.

**Variably modified objects** (queue 838, after-tag 59; its fix round). C23 6.7.7.3p2 (C11 6.7.6.2p2) is a constraint:
an identifier of variably modified type has no linkage and block or function prototype scope, and an object of static or
thread storage duration has no variable length array type. The checker refuses its breaches, each on its line with gcc
15.2's words (c-decl.cc), once where gcc gives one:
- grokdeclarator's `variably modified 'x' at file scope`: a file-scope object (`static`, `extern`, `_Thread_local`,
  `thread_local` or none), a pointer to a VLA too, a file-scope `typedef`, a member of a structure or union defined at
  file scope, a function declared or defined at file scope with a variably modified return type (after-tag 142). As gcc
  does, each VLA in the declared type then gets size 1, so a later use of the typedef, structure or object is not
  refused again, and an initializer is no "variable-sized object" (an array variable only through its element gets size
  1 too, where gcc keeps its own constant size);
- `object with variably modified type must have no linkage`: a block-scope `extern` object, and beside it finish_decl's
  `storage size of 'x' isn't constant` when its size is not constant (`extern int a[k];`, not `extern int (*p)[k];`);
- `non-nested function with variably modified type`: a block-scope function declaration, with no storage class or
  `extern`, whose return type is variably modified (a GNU nested function's definition is not one);
- finish_decl's `storage size of 'x' isn't constant`: a block-scope `static` object of variable size (a VLA, an array
  of them, a structure with a VLA member: GNU's);
- `function-scope 'x' implicitly auto and declared '_Thread_local'`: a block-scope `_Thread_local` or `thread_local`
  object with neither `static` nor `extern`, whatever its type, an automatic object after it (after-tag 140; gcc names
  `__thread` for that spelling, which the forms do not keep);
- grokdeclarator's `size of array 'x' has non-integer type` (`size of unnamed array ...` in a type name): a size whose
  type is not integral (6.7.7.3p1), its size then 1 as gcc's, not a VLA, so no "variably modified" follows it
  (gcc.dg/pr93573-2.c's dg-bogus).

**A size gcc folds.** gcc folds an address constant to an integer (c-fold.cc): the offsetof idiom `(char *) &((T *)
0)->m - (char *) 0`, `(size_t) &((T *) K)->m`. Such a size is no integer constant expression. At file scope gcc keeps it
constant with a pedwarn "variably modified 'x' at file scope" (c-decl.cc:7385-7398), an error under `-pedantic-errors`
(gcc.dg/vla-18.c), a warning otherwise (gcc.dg/pr25682.c). The checker folds what gcc folds of these forms: a member
(`->`, `.`, at a constant offset) or an element (a constant index) of a pointer constant `(T *) K`, its address, that
address cast to an integer type, and two such addresses' difference, with the arithmetic over the folded integer after
it. Such a size is constant, with the pedwarn at file scope when the size is the cast or the difference itself (the
pedwarn is not carried through arithmetic on it). A floating constant's cast (`(int)(3.0 + 0.5)`) was already folded,
with no pedwarn. What gcc also folds and the checker does not: the difference of two addresses of one named object (`&a[3]
- &a[1]`, `(char *) &s.b - (char *) &s`) and comparisons of addresses. Such a size is a VLA to the checker, refused at
file scope, where gcc only pedwarns. In a block, gcc takes a folded size that is no integer constant expression for a
variable one (c-decl.cc:7399-7400, 7463-7465), so by this reading of c-decl.cc gcc refuses a block-scope `static` of
such a size. The checker takes it as constant and accepts it (owed to a gcc run).

A block-scope `static` pointer to a VLA, an automatic VLA and a parameter's VLA stay as they were. Before, the checker
let these declarations through: the builder refused a static VLA ("size of an incomplete type"), and a pointer, a typedef
or a member at file scope ran. test/c/judge/static-vla.c holds the refusals and the cases that stay accepted,
static-vla-pedantic.c the folded sizes under `-pedantic-errors`, and static-vla-ok-run.c runs what the constraint
allows. c.judge-test pins every line's messages. Three choices, built as recommended, **not ruled**:

> **Q838-D1. A block-scope static's test.** (a) Its size is not constant (gcc's DECL_SIZE: a structure with a VLA member
> too); built. (b) Its type is a VLA (the constraint's words, a GNU structure of variable size let through).
> **Recommendation: (a)**: it is gcc's, and the builder could not lay such a static out anyway.

> **Q838-D2. Beyond objects.** (a) A file-scope `typedef`, a file-scope structure's member and a function's return type
> of variably modified type refused too, as gcc refuses them; built. (b) Objects alone (the item's words).
> **Recommendation: (a)**: the same grokdeclarator test in gcc, one diagnostic family.

> **Q838-D3. A size gcc folds from an address constant.** (a) Folded as gcc folds it, constant, gcc's pedwarn at file
> scope; built. (b) A VLA as before, with a pedwarn instead of the error where the size reads no object (the review's
> second option). **Recommendation: (a)**: the size and every `sizeof` after it are gcc's values, and a `static` of it
> runs; (b) would keep such a structure or typedef variable in size. The block-scope difference above is (a)'s.

### 6.3 `c/declare`: functions

```
(c/declare name ^R [param*])     ; R name(params);   a prototype or an old-style declaration
(c/declare ^T name)              ; T name;  where T names a function type (a typedef)
```

```clojure
(c/declare ^:extern printf ^int [^{:tag (restrict (* (const char)))} fmt &])  ; extern int printf(const char *restrict fmt, ...);
(c/declare ^:static ^:inline area ^int [^{:tag (* (const (struct point)))} p])
(c/declare ^handler_fn on_signal)                              ; handler_fn on_signal;
```

### 6.4 `c/defn`: function definitions

```
(c/defn name ^R [param*] stmt*)
```

The body is the function's compound statement, its statements in order (§7.3); no value is returned
implicitly. `main` that reaches its end returns 0 (5.1.2.3.4), derived. Metadata on the name: storage
class, function specifiers, attributes (both kinds), `:c/asm-label`. A definition's attributes after its
declarator (6.7.7.4) are `:c/attrs-at :declarator`. Old-style definitions are `^:c/kr` (§5.3); an
implicit `int` return type before C23 is `^:c/implicit-int` on the vector, the tag absent:

```clojure
(c/defn ^:static tally ^int [^{:tag (* (const char))} s] ...)
(c/defn f ^:c/implicit-int ^:c/kr [^int a] (return a))      ; f(a) int a; { return a; }   (:gnu89)
```

A GNU nested function is a `c/defn` among a block's declarations (§7.2): read and printed, out of eval
and AOT (§14).

### 6.5 `c/typedef`

```clojure
(c/typedef usize unsigned-long)                          ; typedef unsigned long usize;
(c/typedef handler_fn (fn [int] void))                   ; typedef void handler_fn(int);
(c/typedef node (struct node [^int v ^{:tag (* (struct node))} next]))
```

The type is the second argument (a typedef has no value, so no tag on the name is needed); attributes
and `:c/alignas` (GNU's `aligned` on a typedef) on the name.

### 6.6 Tag declarations

A declaration that declares only a tag (6.7.3.4) is `c/struct`, `c/union` or `c/enum` with the type
form's arguments:

```clojure
(c/struct point [^int x ^int y])        ; struct point { int x, y; };
(c/struct point)                        ; struct point;  (a forward declaration)
(c/enum hue [RED [GREEN 3] BLUE])
(c/union ^{:c/attrs [deprecated]} u [^int i ^float f])
```

Attributes of the tag are metadata on the tag's symbol.

### 6.7 `c/group`: declarators that share a defined type

A declaration whose specifiers define a struct, union or enum (with its member list, anonymous or
tagged) and that has several declarators gives them one type; printing them as separate declarations
would define the type again, or make two anonymous types that are not compatible. Such a declaration is
one `c/group`, its specifiers' type first and its declarators' forms after, with `c/base` standing for
the shared type:

```clojure
(c/group (struct [^{:tag unsigned :c/bits 3} kind ^{:tag (array char)} name])
  (c/typedef node c/base)
  (c/typedef node_ptr (* c/base)))      ; typedef struct { ... } node, *node_ptr;
(c/group ^:static (struct [^int x])
  (c/var ^{:tag c/base} a)
  (c/var ^{:tag (* c/base)} b (addr a)))  ; static struct { int x; } a, *b = &a;
```

Storage classes shared by the declarators are on each declarator's name; metadata on the group's type
form is the specifiers'. Other multi-declarator declarations (`int a, *b;`) are one form per declarator,
the later ones `^:c/grouped` (N3: the `:lines` print splits them, `:full` joins them again). Where a later one's specifiers hold a name
that an earlier one declares, `:lines` prints that one declaration joined too, for split it would be no C (`tag tag, more;`;
print-hidden-1231); one whose specifiers differ from the first's beside such a name is refused by name.
The checker reads a grouped declarator's type with the names as they were before the group: `tag tag, more;` declares two
objects of the typedef `tag`, `typeof (x) *x, y;` gives y the outer x's type (C23 6.2.1p7; `*group-hid*`,
test/c/run/typedef-group.c). An initializer, an array's bound and the
parameters read the new names.

### 6.8 Static assertions, attribute declarations, `asm`, empty declarations

```clojure
(c/static-assert (== (sizeof-type int) 4))               ; static_assert(sizeof(int) == 4);
(c/static-assert (== N 4) "N")                           ; _Static_assert(N == 4, "N");
(c/attr-decl fallthrough)                                ; [[fallthrough]];
(c/asm "\t.globl f")                                     ; asm("\t.globl f");  at file scope
```

An empty declaration `;` at file scope (GNU and C23 accept it) is `:full`'s only. `c/static-assert` and
`c/attr-decl` stand where declarations do: at file scope, in a block (§7.2), among members.

### 6.9 Initializers

```
init-expr = expr                       ; = e
          | (init element*)            ; = { ... }; (init) is = {} (6.7.11)
element   = init-expr                  ; positional
          | :member init-expr          ; .member = ...
          | (at designator+) init-expr ; [i] = ..., .a.b[2] = ..., [lo ... hi] = ... (GNU)
designator = :member | index-expr | [lo hi]
```

```clojure
(init 1 2 3)                     ; { 1, 2, 3 }
(init :y 2 :x 3)                 ; { .y = 2, .x = 3 }
(init (at 2) 5 1 2)              ; { [2] = 5, 1, 2 }
(init (at :pos 1) 7)             ; { .pos[1] = 7 }
(init (at [0 9]) -1)             ; { [0 ... 9] = -1 }  (GNU)
(init (init 1 2) (init 3 4))     ; { {1, 2}, {3, 4} }
"abc"                            ; = "abc" for a char array; (init "abc") for = { "abc" }
```

Elements keep source order; brace elision is written as the source elides (the checker fills the
aggregate as 6.7.11 says). `(c/embed ...)` may stand among the elements (§9.3), and directives (§9.2: an `#include`
inside a table, the `#define` and `#undef` around it, CS329 (a)).

**A vector's list takes no designator**: `v4 a = { [2] = 1 }` is "array index in non-array initializer" at every depth and `{ .x = 1 }` "field name not in record or union initializer", as of a scalar
(gcc 15.2; small-check-1230, taken in silence before; `test/c/refused/one-each.c`). Taken still: braces around a vector's element, `v4 a = { { 1 } }`, which gcc refuses.

**After a designator** (queue 826, after-tag 40; `test/c/run/desig-continue.c`). The elements after `(at D1 ... Dn) v` go on
with the next subobject after the one the path names, at the path's innermost level (C11 6.7.9p17), as gcc's `set_designator`
pushes an implicit level for each component but the last (c-typeck.cc): `{ [0].x = 1, 5 }` gives `[0].y` 5, `{ .a.b = 1, 2 }`
gives `.a.c` 2, `{ [1][2] = 3, 4 }` gives `[1][3]` 4, and past the subobject's end they go on in the enclosing ones (`{
[0].z = 1, 2 }` gives `[1].x` 2). A designator's value for an aggregate starts its brace elision (6.7.9p20: `{ [2] = 10, 11,
12 }` of `struct { int B; short C[2]; }` fills element 2). The next designator starts again at the braces' level (gcc pops the
implicit levels). The builder (`fill-list`'s `:path`) and the checker's count of an incomplete array's elements (`init-count`)
walk the same way; AOT takes the builder's stores. Before, ci went on at the braces' level (`[1].x` 5), so gcc.dg/c99-init-1.c
aborted. Two choices, ruled (the user, 2026-12-19: (a) both, D2 as restated with F2's converse and F3's union exception):

> **Q826-D1. A GNU range followed by a path and more elements** (`{ [0 ... 2].x = 7, 8 }`). (a) The value goes to each element
> of the range and the elements after go on in the range's last (8 is `[2].y`), as gcc's `process_init_element` keeps the
> levels of the range's last index; built. (b) They go on after the range at the braces' level (8 is `[3].x`), ci's before.
> **Recommendation: (a)**, gcc's (C has no ranges).

> **Q826-D2. A designated value reaching an element already written by brace elision** (`{ { 1, { 2, 3 } }, [0] = 9 }`). (a)
> It writes only the subobjects it reaches, the element's other earlier values kept (`{ 9, { 2, 3 } }`): 6.7.9p19 overrides
> "the same subobject", and gcc's `push_init_level` takes the subobject's earlier value for an implicit level
> (`find_init_member`); built, and a string's braces write the whole array, its rest zeroed (`[0].I = { "a" }` over `"foo"`,
> c99-init-1's `n`). Two limits, both gcc's and built (queue 826's review, F2 and F3): **explicit braces take no earlier value**
> (gcc calls `find_init_member` for an implicit level only): `{ [0].y = 9, [0] = { 1 } }` gives `{ 1, 0, 0 }`, the braced
> value's subobject zeroed first; and **a union keeps an earlier value only for the same member** (`find_init_member`'s union
> case): `{ [0].c = 5, [0].s.b = 7 }` of `union { struct { int a, b; } s; int c; }` gives `s.a` 0, the union zeroed when a
> path or an element chooses another member than the initializer's last write of it (`{ [0].s.a = 1, [0].s.b = 7 }` keeps
> `s.a`). (b) The whole element replaced (`{ 9, { 0, 0 } }`), ci's before. **Recommendation: (a)**.

**One walker** (queue 830, after-tags 49 and 50). The checker's count of an unsized array's elements (`init-count`) and ci's
builder walk an initializer with the same code, `arbace.c.check`'s `init-walk`: the current object, designators and their
continuation (above), brace elision (6.7.9p20), a union's first named member unless a designator names another (p17), a
GNU vector as the array of its lanes (CS320 (a)). The walk yields the stores as events at byte offsets (a scalar's, a
bit-field's, a whole aggregate's copy, a string's, a subobject zeroed), an overwritten subobject's dropped; the builder turns
them into its stores, the count is the outermost array's highest index plus one, 6.7.9p22's "largest indexed element".
Before, the count walked apart, by a count of scalars (`per`), and counted a vector member as one scalar (`struct { int k;
v4si v; int z; } a[] = { 0, 1, 2, 3, 4, 5, 6 }`: 3 elements where gcc gives 2) and a union as one (`union { struct { int a,
b; } s; int c; } c[] = { [0].s.a = 1, 2, 3 }`: 3 where gcc gives 2); `test/c/run/init-count.c`.

**What a later initializer overrides is not evaluated, and a range's value is evaluated once** (c-left-3-1223; built as recommended,
CL3-4 and CL3-5). C lets both go either way (6.7.11p20: it is unspecified whether an overridden initializer's side effects occur; ranges are GNU's),
and the user ruled on 2026-12-22 that ci follows gcc where C leaves the order open. gcc 15.2's answers, the same at -O0 and -O2, for
locals and compound literals (test/c/run/init-override.c, init-range-once.c):
- An event is dropped when a later one writes all its bytes (a bit-field's bits): `{[0] = f (), [0] = 2}`, `{.q = {f (), g ()}, .q.x = 3}`
  (g is called), `{.q.x = f (), .q = {4, 5}}`, a union's other member (`{.l = f (), .b = 2}`).
- **A value given whole that is no braced list goes whole when a later designator writes a part of it**, the rest of its subobject zero:
  `{.q = g (), .q.x = 5}` calls no g and gives q.y 0; an object's value and a compound literal's alike. (`find_init_member` gives
  `push_init_level` an earlier value only when it is a CONSTRUCTOR; a string's characters are made one, so `{.s = "hello", .s[1] = 'u'}`
  is "hullo"; so is a compound literal in a static object's initializer, whose other members stay: `static struct h c = {.q =
  (struct q){1, 2}, .q.x = 5}` gives q.y 2, an automatic one 0.) By C's text q.y would be g's; the alternative, keeping the value and its call, is Q826-D2 (a)'s for a braced list, and gcc's
  there alone.
- **A range's value is one value**, evaluated at the first element that still takes it and copied (`c_save_expr`); evaluated not at all
  when none does. A braced list that is not constant is saved whole too, so a part of an element written later overrides the
  element's whole list: `{[0 ... 2] = {f (), 2}, [1].y = 9}` gives [1].x 0, where `{[0 ... 2] = {5, 2}, [1].y = 9}` gives 5.
- The events carry it: `init-walk` gives no overridden event, and a range's have the metadata `:range`, the range's token: those of one
  token with the same value form are one evaluation. A reader that ignores the token evaluates once an element.
- A constexpr object's value given whole goes the same way (test/c/judge/init-constexpr/). In a static object's initializer it is the
  value whatever the object's storage: an automatic one's, whose frame is not there when the initializer runs, is built in a static of
  its own (`constexpr-static`; before, `constexpr struct q c = {5, 6}; static struct w s = {.q = c};` gave zeros in silence). The link runs the constexpr objects'
  initializers first, as declared (`init-order`): in its map's order `static struct n a = {.q = cq};` copied cq before cq had its bytes.

**An initializer that calls a library function or reads another object runs after what it reads** (c-static-init-1223). gcc folds `static
double x = sqrt (2.0) / 2;` and copies a const object's value (`static const struct t u = {7, 8, 9}; static struct w v[2] = {{u, 1}};`); ci
has no value there, and calls musl's function or copies the object when the program is loaded. musl's own constants (sqrt's and sin's tables,
floor's `toint`) and u are initialized by the same commands, which ran in the link's map's order: x was 0.5, `floor (2.5)` 2.5, v 0, without
a word. `init-schedule` puts the commands that call or read, and those that name their objects, after all others, and each after the ones
it names or a function it reaches names; a program with no call and every read after its object keeps its order and its text. What the calls
raised is cleared when the program reads the floating exceptions, gcc's constants raising none (`init-flags`). Every back end runs the
commands in the node program's order, the prebuilt units' too (`*link-trace*`'s lines follow). A call's value is musl's, which may differ
from gcc's correctly rounded one in the last bit.

**An object of static storage is initialized by constants alone** (6.7.11p5; c-silent-4-1223), at file scope, in a block, thread-local ones and
the lists of compound literals of static storage too: ci took `static unsigned v = f (1);` without a word and ran it when the program is loaded.
`init-constant!` asks each value for its class as gcc's `initializer_constant_valid_p` does of what `c_fully_fold` leaves (`const-class`,
`const-lval`): a number; an address of static storage (a function's, a string's, `&ar[2]`, `gs.b + 1`) and a number added; differences and
comparisons of addresses in one object; an address as an integer of its own width, "initializer element is not computable at load time" for a
narrower one, and for a `_Bool` of a part's address (`&ar[0]`, `&s.a`), a string's or a weak symbol's, while a whole object's or a function's is 1 (gcc's too the first time it meets the object so, an error after); a const object's value and its members' where the initializer gives them (`cs.a`, `car[1]`, not `*car`, `csp->a` or an element
no value initializes), as gcc's `decl_constant_value_1`; a call of a builtin gcc folds
(`folded-builtins`, each of gcc's own names asked of it), its arguments constant without a const object's value, but for a number's read under a comparison or a condition
there: `__builtin_abs (k < 0)`, `(!k)`, `(k ? 1 : 2)` are constant, `__builtin_abs (k)`, `(k + 1)`, the arm of `(k ? k : 2)` and `__builtin_expect (k, 1)` not, and in a function's compound literal none
(`*fold-arg*`, small-check-1230; gcc 15.2 asked of 79 forms in 7 places; mutant `C2R_FAULT=init-argument`); a whole compound literal of constants, no part of one. An operand that a constant one
or another leaves unread is not asked (`0 && f (1)`, `1 ? 2 : f (1)`), a comma never constant. gcc folds what is one value for every value of an integer object,
`gi - gi`, `(gi & 7) < 8`: `sampled` computes such an expression for several values and takes it when all agree, which gcc's rules may not. The
judge was gcc 15.2's `-fsyntax-only` on 1,222 declarations: test/c/run/static-init-const.c has what it takes, test/c/refused/static-init.c what it refuses. Taken still, though
gcc refuses them: a builtin's domain error (`sqrt (-1.0)`, `log (0.0)`) and `gi ? 0 : 0` for a pointer. A constant whose value the checker does not compute (a
builtin's, two addresses' difference) is a constant still, as a divisor or a condition too: the load computes it, and `100 / __builtin_strlen ("")` is left to it. Refused
though gcc takes them: a comma as a condition, `gp == gp` of a pointer object, `gp < 0`, `sizeof (int[ci])`; and of a builtin's argument a const pointer under a comparison, which gcc reads for
`__builtin_abs (cp == 0)` and `fabs` and not for `popcount`, `ffs` and `clz`, a cast, `__builtin_abs ((char) k)`, a builtin's call under a condition, `!__builtin_abs (k)`, and `(k < 2) * gi`. The initializers that remain ci's to
run are the calls and copies above.
Equal string literals are one object to a constant, as they are when the program runs (`"ab" - "ab"`). An array takes a list or a string literal, one of static storage an array
compound literal too; `char a[4] = str;` is refused (it was given str's address; test/c/refused/array-init.c).

**A value in a list is converted to what it initializes as by assignment** (6.7.11p13 and p23; c-static-init-1223): `struct t v = {u};` of a
struct t u is an error, v.x being given the whole u ("incompatible types when initializing type 'int' using type 'struct t'"), where a member
or an element of u's own type takes it whole. `list-conv!` asks the walker which scalar each value gives and `ptr-conv!` whether it can,
which refuses the same (`misfit`) in an assignment, a return and an argument. Not asked: a vector's conversions, and a list with a range
past 65,536 elements.

**The values left are evaluated in the order of their places** (cfacts-3-1223), a member's or an element's, a bit-field's by its bits, not
in the list's: `{.t = f (1), .h = f (2)}` calls f (2) first, `{[2] = y++, [0] = y++}` gives [0] the smaller. C leaves it open (6.7.11p23);
gcc 15.2 has this one rule at -O0 to -O3 and -Os for calls, reads, stores, struct values, elided braces, unions, ranges (at their first
element) and compound literals alike (`output_pending_init_elements` keeps its CONSTRUCTOR sorted; test/c/run/init-order.c, which fails
in the list's order). `init-walk` gives its events so. Rust's and Go's literals evaluate their values in the same order.

gcc refuses a range of non-constant braced lists for an array's elements
("array initialized from non-constant array expression"); ci takes it.

The walks differ in one input, the type of a value that is not braced, which decides whether an expression writes an
aggregate whole (6.7.9p13) or starts its brace elision: the builder takes it from the checked expression, the count, which
the checker needs before it checks the initializer against the completed type, from the form (`probe-type`): names, calls,
members, subscripts, `?:` and comma, casts and compound literals of base, typedef, tagged, enumerated, qualified and
`typeof` types, `offsetof`, gcc's builtins not declared (scalars, but for the vector ones), a statement expression's last
form (a name it declares typed by its declaration), and strings of any prefix, which never write a structure, union or
vector whole (6.7.9p14 under p20: `{ "a", 1, "b", 2 }` of `struct { const char *name; int v; }` is two elements). A form it
cannot type is taken whole (Q830-D1). A positional value that only starts its element's brace elision writes a part, as a
designated one does, so a later return to that element keeps its earlier values (`int a[][2] = { 1, 2, 7, 8, [0] = 0, 9, 5
}` keeps `a[1][1]` 8; queue 830's review, M2). The builder still refuses an element left past the count, "initializer
element past the counted size", never writing it (queue 826's review, F1): that guard covers a value `probe-type` types as a
scalar where the check finds an aggregate, the count low; a value it takes whole where the check elides makes the array
silently longer instead (Q830-D1).

> **Q830-D1. A value whose type the count cannot read from its form, for an aggregate** (a `_Generic` selection, a statement
> expression whose value uses a name it declares, a call through an expression `probe-type` does not follow, a vector
> builtin). (a) Taken whole: the count errs high by up to one element for each such value (four `_Generic` scalars for a
> structure of four ints give four elements where gcc gives one), nothing written past it; built. (b) Taken as the first
> scalar of its brace elision: the count errs low, and the builder's guard refuses the program by name. (c) Check the
> initializer's expressions before the count (a second check of each, or the checker reordered; after-tag 85).
> **Recommendation: (a)** for now, as queue 826's review asked ("count high, never low"), and (c) to end the class.

## 7. Code

### 7.1 C context

The inside of `c/defn` bodies, initializers, array sizes, enumerator values, `c/static-assert`'s and
attributes' arguments, and the operands of `c/var` is C context: the forms mean C. A form is a
statement where a statement list stands (a body, `do`, a `let` body, a `switch` body, the branches of
`if`, `when`, `cond`) and an expression elsewhere. An expression in a statement list is C's expression
statement. Labels are items of a statement list (§7.8).

### 7.2 Blocks and declarations: `let`

A declaration in a block scopes from its declarator to the end of the block (6.2.1). In the forms it is
a `let` whose body is **the rest of the block**, so a `let` is the last form of its statement list, and
consecutive declarations share one `let` (Go forms' rule):

```
(let [binding*] stmt*)
binding = name init                  ; T name = init;  (the tag on the name)
        | (c/var name)               ; T name;  any c/var, c/declare, c/typedef, c/struct,
        | (c/group ...)              ;          c/union, c/enum, c/group, c/static-assert,
        | ...                        ;          c/attr-decl, or a GNU nested c/defn
```

```clojure
(let [^int n 0
      (c/var ^int j)
      (c/var ^:static ^int calls 0)
      (c/typedef pair (array 2 int))]
  (inc! calls)
  ...)
```

- A binding vector's element that is a list headed by a `c/` declaration head is a declaration; any
  other element is a name followed by its initializer.
- A jump into a `let`'s body from outside it (a `goto` or a `case` label past the declaration) is C's
  jump over a declaration: allowed but into the scope of a variably modified type (6.8.6.1), and the
  object is then uninitialized, as in C.
- A `(do ...)` is an explicit compound statement `{ ... }`: a block of its own.
- GNU's local labels `__label__ a, b;` are `(c/local-labels :a :b)`, a binding of the block.

### 7.3 Statements

| C (6.8) | form |
|---|---|
| `{ ... }` | `(do stmt*)` |
| `e;` | the expression's form (`(c/expr e)` when `e` is a literal that needs metadata) |
| `;` | nothing in a statement list (N4); an empty body is an empty one: `while (c);` is `(while c)` |
| `if (c) s` | `(when c stmt*)` |
| `if (c) s1 else s2` | `(if c s1 s2)`, each branch one statement (a `do` for several) |
| `if (a) ... else if (b) ... else ...` | `(cond a s1 b s2 :else s3)`, each `s` one statement |
| `switch (e) s` | `(switch e item*)` |
| `while (c) s` | `(while c stmt*)` |
| `do s while (c);` | `(do-while c stmt*)` |
| `for (init; cond; step) s` | `(for [init] cond step stmt*)` |
| labels: `L:`, `case 3:`, `case 1 ... 3:` (GNU), `default:` | items: `(label :L)`, `(case 3)`, `(case 1 3)`, `(default)` |
| `goto L;`, `goto *p;` (GNU) | `(goto :L)`, `(goto* p)` |
| `continue;`, `break;` | `(continue)`, `(break)` |
| `return;`, `return e;` | `(return)`, `(return e)` |
| `asm(...)` statement (GNU) | `(c/asm ...)` (§7.9) |
| an attribute declaration, `[[fallthrough]];` | `(c/attr-decl fallthrough)` |
| an attribute on a statement, `[[likely]] { ... }` | `^{:c/attrs [likely]} (do ...)` |

- **Bodies.** `(when c s1 s2)` is `if (c) { s1; s2; }`; `if (c) s;` without braces reads the same (N4:
  a selection or iteration statement's substatement is a block in C, 6.8.4, 6.8.5, so the braces do not
  change scopes). `if`'s branches are single statements as in Clojure, a `do` holding several.
- **`for`'s init** is a vector: `[]` none, `[expr]` an expression, or bindings as `let`'s:
  `(for [^int i 0] (< i n) (inc! i) ...)`, `(for [(set! i 0)] (< i n) (inc! i) ...)`. An omitted
  condition or step is `_`; a C identifier `_` in an expression is `(c/id "_")` there. An infinite
  `for (;;)` is `(for [] _ _ ...)`; `while (1)` stays `(while 1 ...)`.
- **Labels are items** (C-lisp's rule, and C23's 6.8.2: a label may precede a declaration and end a
  block): `(label :again)` labels what follows it; at a block's end it labels nothing (C23; before C23
  the printer prints `L: ;`). Labels may stand in any statement list, so a `case` inside a nested
  loop of the `switch` (Duff's device) is a `(case n)` item of that loop's body (§16.3). Attributes on a
  label are metadata on the `label` form.
- **`switch`**'s items are its body's statement list: `(switch x (case 1) (case 2) (f) (break) (default)
  (g))`. A body that is not a compound statement (`switch (x) case 1: f();`) is `^:c/bare` on the form.

### 7.4 Assignment, increment

```
(set! place e)            ; place = e
(set! place op e)         ; place op= e, op one of + - * / % << >> bit-and bit-or bit-xor
(aset a i e)              ; a[i] = e, the same as (set! (aget a i) e)
(inc! place) (dec! place)            ; place++ place--   (postfix: the old value)
(pre-inc! place) (pre-dec! place)    ; ++place --place
```

All are expressions (6.5.17, 6.5.3.2): their value is the value stored (postfix: the value before), not
an lvalue. A **place** is a modifiable lvalue: a name, `@p`, `(aget a i)`, `(.-f s)`, `(-> p f)`, a
compound literal, a parenthesized place, and GNU's `(? c a b)` of lvalues is not one (rejected by
gcc 15). The converter writes `(aset a i v)` for an assignment whose place is a subscript and whose
value is not used, `(set! (aget a i) v)` otherwise. The place's operands are evaluated once.

### 7.5 Operators

Operators mean C's at the operands' types after the usual conversions (6.3.1.8), derived: `+` on `int`
wraps (§13), on a pointer and an integer is pointer arithmetic, `/` truncates, `<<` by a count beyond the
width is §13's.

| C | form | arity |
|---|---|---|
| `a + b`, `a - b`, `a * b`, `a / b` | `(+ a b)`, `(- a b)`, `(* a b)`, `(/ a b)` | n-ary, left to right |
| `a % b`, `a << n`, `a >> n` | `(% a b)`, `(<< a n)`, `(>> a n)` | binary |
| `a & b`, `a \| b`, `a ^ b` | `(bit-and a b)`, `(bit-or a b)`, `(bit-xor a b)` | n-ary, left to right |
| `a && b`, `a \|\| b` | `(and a b)`, `(or a b)` | n-ary, short-circuit, `int` result |
| `a == b`, `a != b`, `a < b`, `a <= b`, `a > b`, `a >= b` | `(== a b)`, `(!= a b)`, `(< a b)`, `(<= a b)`, `(> a b)`, `(>= a b)` | binary only, `int` result |
| `-x`, `+x`, `~x`, `!x` | `(- x)`, `(+ x)`, `(bit-not x)`, `(not x)` | unary |
| `&x`, `*p` | `(addr x)`, `@p` | unary |
| `c ? a : b`, `a ?: b` (GNU) | `(? c a b)`, `(? a b)` | ternary; the two-operand form evaluates `a` once, and a constant `a` is taken at the type of both: `(-5) ?: 4u` is 4294967291 (native-obj's fixture spares) |
| `a, b, c` | `(comma a b c)` | n-ary, left to right, sequenced |

- **Names.** `^` is the reader's metadata character and `~`, `|` are not usable, so the bit operators
  are Clojure's `bit-*` names (Go forms' rule); `?:` is not a symbol the reader accepts (a symbol cannot
  end in `:`), so the conditional is `?`.
- `@p` reads as `(arbace.core/deref p)`; in C context that list is indirection whatever its qualifier.
- **n-ary forms** are left-nested chains of one operator, as Go forms': `(+ a b c)` is `(a + b) + c`; the
  converter flattens a left-nested chain of one operator and keeps any other nesting. The order of
  evaluation of the operands is unspecified in C (6.5); §13.3 says which order ci takes (CS31).
- **Comparisons** are binary only: `(< a b c)` is refused.
- **Parentheses** the source wrote and C's precedence does not need are kept: `^:c/paren` on the
  parenthesized form (`^:c/paren (+ a b)`), and for a literal operand, which cannot carry metadata, its
  index in the parent's `:c/aparen` set (`^{:c/aparen #{1}} (* 10 x)` for `(10) * x`). A redundant
  pair the precedence needs is not marked: the printer adds what precedence needs (CS41 (a)).
- **Negative literals.** A negative number is the unary minus of the literal of its magnitude, as C
  parses `-1` (§8.1). `(- 1)` is never written; `(- x)` for a non-literal.

### 7.6 Members, subscripts, calls

| C | form |
|---|---|
| `s.f`, `p->f`, `p->a->b`, `p->a.b` | `(.-f s)`, `(-> p f)`, `(-> p a b)`, `(.-b (-> p a))` |
| `a[i]`, `i[a]` | `(aget a i)`, `^:c/swapped (aget a i)` (the operands in the source's order are `i`, `a`) |
| `f(a, b)`, `(*fp)(x)`, `fp(x)`, `s.fn(x)` | `(f a b)`, `(@fp x)`, `(fp x)`, `((.-fn s) x)` |
| a call of a function named like a reserved head | `(c/call init x)` (§4.4) |

A call's callee is any expression of function or pointer-to-function type; whether a name is a
function or an object holding a pointer is the declarations', derived. Arguments of a variadic or
unprototyped function get the default argument promotions, derived.

### 7.7 Casts, sizes, generic selection, compound literals

| C | form |
|---|---|
| `(T)e`, `(void)e` | `(conv T e)`, `(conv void e)` |
| `sizeof e`, `sizeof(T)` | `(sizeof e)`, `(sizeof-type T)` |
| `alignof(T)`, `_Alignof(T)`, GNU's `__alignof__(e)` | `(alignof-type T)`, `(alignof e)`; GNU's `__alignof__(T)` is `(alignof-type T)` with `:c/gnu` metadata: C's is at most 16 but where the program aligned T, GNU's the type's own (c-reads-1224); of an expression both are the place's (below) |
| `_Generic(e, int: a, char *: b, default: c)` | `(generic e [int a] [(* char) b] [:default c])` |
| `_Generic(int, ...)` (a type operand, C2y; gcc 15 accepts it with a pedantic diagnostic) | `(generic ^:c/type int ...)`: the operand is a type form |
| `(T){1, 2}`, `(static T){...}` (C23 6.5.3.6) | `(compound-lit T 1 2)`, `^:static (compound-lit T ...)` (storage classes on the form) |
| `({ s1; s2; e; })` (GNU) | `(stmt-expr s1 s2 e)`: its value is the last expression statement's |
| `&&L` (GNU) | `(label-addr :L)` |
| `__real__ z`, `__imag__ z` (GNU) | `(real z)`, `(imag z)` (§14) |
| `__extension__ e` (GNU) | `e`'s form, the word dropped; but `sizeof __extension__ (T) e`, and so behind `__alignof__`, `++` and `--`: `^:c/extension` on the `conv`, the text of a macro's invocation as its value when one gave the cast |

`compound-lit`'s elements are an initializer list's (§6.9): `(compound-lit (struct point) :x 1 :y 2)`.
A compound literal is an lvalue with storage (6.5.3.6), not a constant: `lit` (§8) is never one.

One in a block, neither `static` nor `constexpr`, has automatic storage, even in a static object's initializer: its address is
no address constant (6.6), so a block-scope static object's initializer that takes it is refused, gcc 15.2's "initializer
element is not constant" (queue 885: main's runs of 885's anon-statics.c, `static int *a = (int[]){10};` in a function; clang
23's "not a compile-time constant"; ci built it as a static). check.ae's `auto-complit-address?` asks `&` of one, of its member or
element, one of array type converted to a pointer, and an element read from an array one by a subscript (gcc refuses
`static int x = (int[]){1, 2}[1];` too; clang folds it); not an element of a brace-enclosed list (the type it initializes
unknown there), nor another read from one (a struct literal's value is taken: `static struct S s = (struct S){5, 6};`, gcc and
clang alike); a `static` one (`(static int[]){10}`, C23) is static (`c.judge-test/auto-complit-static-init`: main's runs of the
thirteen shapes, data/885/round2, gcc's answer ci's on each; clang refuses the storage class in a compound literal).

### 7.8 Control flow notes

- `break` leaves the innermost `while`, `do-while`, `for` or `switch`; `continue` goes to the innermost
  loop's step or condition. `(goto :L)` jumps anywhere in the function (§7.2's rule on declarations).
- A label's scope is the function (6.2.1); GNU's `__label__` narrows it to a block. **Item 389** (decision 86, gcc 15.2's
  answers data/885b b21 to b24; asm-names' rows; ci accepted the four at aeca3484d): a function's label defined twice is
  "duplicate label 'L'" at the second, and so is a nested function's definition of a label a `__label__` around it declares
  (c-decl.cc's define_label); a label one `__label__` declares twice is "duplicate label declaration 'L'" (declare_label); a
  declared label some goto uses, the function's own or a nested function's, and the function never defines is "label 'L' used
  but not defined" at the declaration (pop_scope). Since c-left-3-1223 the scope is the block for the run too (before, one name in
  two blocks was "duplicate label"): two blocks, a block inside another, the function's own label beside, a statement
  expression's, a nested function's goto to one. The checker gives each `__label__` whose name another block's or the
  function's own label has a name of its own, `L__N`, in the forms it checks and builds (`scope-labels`, before anything reads
  a label); a goto outside the block to a name only a block declares is "label 'L' used but not defined", every message in the
  source's spelling, and the reader's forms and the print are untouched. test/c/run/local-labels.c. **Not covered, refused**: a
  `__label__` inside a type, whose forms are metadata the renaming does not walk: two array sizes, or two `typeof`, that use one
  macro with a `__label__` (`int v[SZ (n)]; int w[SZ (n + 1)];`) are "jump into statement expression"; gcc takes them.
- **`setjmp`/`longjmp`** are library functions (7.13) with the usual restrictions on where `setjmp`
  may be called; their forms are calls. ci implements them as natives (the survey's §6.5).
- **A longjmp resumes at its setjmp's statement** (the node program's `sj`, entered again by its code), never at the
  function's start. Decided (queue 814, review 805's P1; carried as recommended, a non-author's review to follow): a
  declaration whose initializer calls setjmp (`int r = setjmp(b);`, signal-sync.c's `sigsetjmp`; outside 7.13.1.1's
  contexts, but gcc and the corpora accept it) is such a statement itself, each declarator of its own, so the block's
  earlier declarations are not run again and their objects keep their values (C11 7.13.2.1: the values at the longjmp for
  the volatile ones; a non-volatile one changed after setjmp is indeterminate). Until then such a declaration had no `sj`
  of its own and the whole body ran again from its start, every initializer before it with it (p/sj3.c's `a` looped
  forever). One change in the builder (arbace.c.build's local-decl) serves ci, cf2g's compiled programs and the core's
  evaluator, which all run the node program; test/c/run/setjmp-decl.c is the control. Every declarator whose initializer
  calls setjmp is wrapped, the first, the only and the last of a block alike (the builder tests the initializer's
  presence, `(seq more)`, and the call). The `sj` statement runs again whole on a longjmp: a setjmp outside 7.13.1.1's
  contexts (`int r = (side++, setjmp(b));`, `x = f() + setjmp(b);`) has the rest of its statement's expression evaluated
  again (side++ twice), where gcc resumes at the call; that call is undefined (7.13.1.1p5), so this is the model's rule,
  not a divergence classed.
- **A setjmp inside a statement expression** (queue 814, review 814's M2) is no `sj` of its own: ci's SjStmt and the
  evaluator find a longjmp's code among statements, never inside an expression, so the statement enclosing the
  statement expression (a declaration or an expression statement, whose expressions call setjmp) is the setjmp statement,
  run again whole (the builder's `*in-sx*`; a nested function defined there builds its own statements). Until then a
  declaration in it was wrapped (since queue 814's item 11: ci and the evaluator fell off the body's end, "0" where AOT gave
  32), and so was an expression statement in it (before 814 too). test/c/run/setjmp-sx.c is the control.

**Dead code and the link** (queue 880, decision 86; the user, 2026-12-20: C's link drops the references gcc 15.2 drops at -O0,
and only those). **Ruled:** the rules of this note, queues 880's, 884's and 885's, are confirmed as built (the user, 2026-12-21,
decision 98), with one change, roundeven as gcc (below, and §7.9). ci builds dead code as any other, and no run reaches it;
what changes is which references C's link counts (doc/core/SPEC.md §13.12: `kept-refs`, `unresolved-fns`). The builder's
`dead-forms` marks, in each function's body, the statements, declarations and operands gcc -O0 drops, and a reference built
inside one is owned by `::dead`, which nothing reaches (`unreached`: the candidate's `:unreached`, which the kernel's fragment
unit carries). gcc's table is test/c/judge/dead-code/ (145 programs, gcc's answer for each, and for 884's y01 to y19 at -std=c23 too;
`c.judge-test/dead-code-link`), test/c/judge/869-left/ (nine, `c.judge-test/link-869-left`) and test/c/judge/884-run/ (884's
nineteen programs run, and queue 885's beside them; `c.judge-test/link-884-run`). What it drops is what control cannot reach once the conditions are folded:
- **The arm or operand a folded condition excludes**: of `?:` (and GNU's `?:` of two), `&&`, `||`, `__builtin_choose_expr`, `if`,
  `while`, `for` (its body and its step), `do`'s condition, and a `switch` on a constant (the cases it does not select, and what
  precedes its first label). A condition folds when it is an integer constant (the checker's value, when it reads no object but a
  `constexpr` one: a `const` object is no constant, s04 and s09), a floating one (a long double by its exact value, not its
  double: item 332 under decision 86, gcc 15.2's answers data/885c q06 and q08, `if (1e-400L)` and `(ug, 1e-400L)` true, as
  gcc's x87 value; 884-run's q06 and q08; not an overflow nor a division by 0, which gcc does not fold under trapping math:
  item 351, §13.4's NaN note), a complex one (item 327, below), `nullptr`, `false`, an enumeration constant, a
  string, the address of an object or a function no declaration makes weak (gcc's decl_with_nonnull_addr_p: one the unit defines,
  e19 to e21, s13; one it only declares, x05; a local, x11; a weak one's is not, x06), `n == n`, `n != n` and `n >= n` of an
  integer object (x12; `<=`, `<` and `>` by the same rule of gcc's match.pd), `n && 0` and `n || 1` after any operands, which are
  still evaluated (e07, s10; a call's, x01, x03, x10; a volatile object's, x09: gcc's fold makes them `(f (), 0)`), `(n, 0)` after
  any operands (e08, s22; x02), `n & 0` and `n * 0` of integers, of any operand, which is still evaluated (e24; x04; queue 885,
  gcc's answers y08, y09, y19: `side () * 0`, `side () & 0`, a volatile `vn * 0`, fold's omit_one_operand making them
  `(side (), 0)`), `!` of one that folds, the address of a member of an object (gcc's get_base_address: y15's `!&gs.b`),
  `__builtin_constant_p` of such an object (0: e14, s14) and `__builtin_expect`'s first operand (s15).
- **A folded condition without side effects** (queue 885, gcc's answers y07, y15, x05): gcc's front end replaces it by its
  constant, so what it names goes too (`if (!und)`, und a function only declared; `if (!&gs.b)`). One with a side effect
  (`effects?`: a call, an assignment, an increment, a volatile or atomic read) stays, and what it names with it (y08's `side`,
  y19's `vn`), its excluded arm dead all the same. Built as before, but for one that names an object its unit does not define
  (`foreign-object?`), which is built as its constant: ci's program puts an object nothing defines at address 0, and gcc's
  `if (!&ug)` refers to no ug (884-run's obj-addr-cond). Of any arithmetic type (item 318, the non-author review's F2: gcc's
  and clang's answers e1, e2, e5, e6 and e9, an `__int128` or `_BitInt(200)` `ugw * 0`, `(ug, 0.0)` in `if`, `?:` and `while`,
  which ci's program read at address 0 before, status 139; e4 and e7 the int-like controls): an integer-like condition's
  constant is 1 or 0 of its type, a floating, wide or `_BitInt` one's that int converted to its type (`ex`; data/885f2's f's
  and w's too: float, long double, `_Float128`, `__int128`, `unsigned _BitInt(100)`), a complex one's real part 1 or 0 and
  its imaginary 0. **A complex constant condition** (item 327) folds under decision 86 (the user's "drop what gcc 15.2 drops
  at -O0, and only that"), gcc 15.2's answers in data/885f2: m1 to m6, `(ug, 0.0i)`, `(ug, 1.0i) ? 13 : 1`,
  `(ug, (_Complex double) 0)` and `1`, `(_Complex int) 0`, `(_Complex float) 0`, where gcc takes the constant's branch and
  refers to no ug (c_common_truthvalue_conversion: the parts' truth values; clang 23 the same). The checker gives an imaginary
  constant (`(imaginary 0.0)`, `(lit (complex float) (imaginary 2.0))`) and a constant converted to a complex type (`conv`)
  their parts, `:cv` (`complex-cv`: each converted to the part type as a real constant is, rounded once, its exact value kept;
  `:v` stays nil, its readers taking a real value), cfold takes one as not 0 when either part is not (6.3.1.2: `(_Complex
  float) 1e-50`, `(_Complex int) 0.5` and `(_Complex char) 256` are 0, `(_Complex long double) 1e-400L` is not), and
  `effects?` counts an imaginary constant as no effect. Only constants fold: a complex value read from an object (a `const`
  one too, s04's rule), a volatile one or a call's stays, and a `constexpr` object converted folds as the object does (s05's
  rule). **Item 333** (decision 86, gcc 15.2's answers data/885c: q01 41, q02 42, q03 43, q04 44; 884-run's q01 to q04): the
  checker gives arithmetic on complex constants its parts too (`complex-arith-cv`, as c-typeck.cc's build_binary_op and
  fold-const.cc fold them: a real and a complex operand part by part, `+` and `-` the real part alone, real minus complex
  negating the imaginary part, `*` both parts, a complex divided by a real both parts; two complex operands `+` and `-` part by
  part, `*` MPC's correctly rounded product when every part is finite and the result is held by the part's mode (do_mpc_ckconv),
  integer parts as (ac - bd) + (ad + bc)i; since item 353 `/` of floating parts MPC's correctly rounded quotient alike, a real
  divided by a complex converted to the complex type first, its imaginary part 0 (mpc_div: gcc 15.2's answer data/885p c08,
  `2.0 / 1.0i`, 78; 884-run's c08; a 0 divisor folds none); integer parts' quotient (const_binop's wide algorithm) folds none,
  nor do _Float16 and __bf16 parts), unary `-`
  and `+`, `~` (the conjugate), and `__builtin_complex` of two constants (q03's `(0.0, 0.0)` false). **A complex condition part
  by part** (item 351's complex round, decision 86, gcc 15.2's answers data/885r, v11 and v13 to v20; 884-run's rows): the
  checker keeps a complex constant's parts one by one (`complex-pcv`): a part const_binop declines (an overflow or a division by
  0, item 351, §13.4), or one of an operand that is no constant (`side () + 1.0i`'s real part, `side () + 0.0`), has no value,
  the other part its own, through `+`, `-` and `*` of a real and a complex operand, `/` of a complex by a real, `+` and `-` of two
  complex operands, unary `-`, `+` and `~`. cfold takes a complex condition (c_common_truthvalue_conversion's `re != 0 || im !=
  0`) as true when one part is a constant not 0, whatever the other part, a part with a side effect too (v18, `if (side () +
  1.0i) return 18 + calls;`: gcc 19, ci 19, the call made: cleaf keeps the condition), false when both parts are 0, and folds
  nothing otherwise, a 0 part beside one with no value too (v13's `(1e308 + 0.0i) * 10.0`, v15, v16: gcc's link refuses
  `nowhere`). v11's `(1e308 + 1.0i) * 10.0` folds by its imaginary part, 10.0 (1). `__builtin_constant_p` of a complex constant
  is 1 when both parts are constants (item 362, `full-cv`: v20's `2.0 * 1.0i`, 20), 0 when a part has no value (v17, 27). gcc
  15.2's answers data/885s settle the rest of the round's shapes: unary `-` and `~` of `(1e308 + 1.0i) * 10.0` and a second
  operation on it fold by the rule (v21 to v23, v28, as ci's), and so does every reader of the parts below (**item 368** and
  item 359's part, v24 to v27; 884-run's rows; ci kept `nowhere` on the four at b05e57fc0). The condition is judged part by
  part, not by the whole condition's const-free?: the checker gives a part read from an object no value (an object has none
  but a `constexpr` one's, which gcc folds too, s05), so that `double d = 2.0; if (d + 1.0i)` is `[nil 1.0]` and the imaginary
  1.0 decides (v24, 24; a volatile object's read is kept, cleaf). A conversion to a complex type keeps a complex operand's
  parts one by one (v25's `(_Complex float) ((1e308 + 1.0i) * 10.0)`, 25), and so does `__builtin_complex` (v26's
  `__builtin_complex ((double) side (), 1.0)`, 26, the call made); `__real__` and `__imag__` of a complex constant read its
  part, a value when the part is a constant (v27's `__imag__ ((1e308 + 1.0i) * 10.0) > 0.0`, 27; v14's `__real__` of it
  none). A product or quotient of two complex operands still folds both parts or none (do_mpc_ckconv, v19). gcc 15.2's
  answers data/885t (to the VM's probes 885t, v29 to v42) match the rules: a `static const` object's part is no constant
  either (v30's `cd + 1.0i` folds, v29's `cd + 0.0i` does not), a volatile object's (v32), `__builtin_complex (d, 1.0)`
  (v33), a conversion of `side () + 1.0i` (v41), `__real__ (2.0 + 1.0i)` (v36), `__builtin_constant_p` of a part that is a
  constant (v35: 1) and a `||` of the parts' comparisons (v42) fold, while a cast of a real object to a complex type (v40: no
  parts), `d * 1.0i` (v38: both parts read d) and `d + 0.0i` (v39) do not. They settle two more (884-run's rows; ci kept
  `nowhere` on both at 4fc26ea86): `__imag__` of a real floating constant is the constant 0.0 (v34's `__imag__ 2.0`, 34:
  c-typeck.cc's build_real of dconst0), and `__real__` or `__imag__` of a complex operand whose part it takes is a constant
  reads no object (v37's `double d = 2.0; if (__imag__ (d + 1.0i) > 0.0)`, 37: fold's IMAGPART_EXPR of the COMPLEX_EXPR (d +
  0.0, 1.0) is 1.0, omit_one_operand dropping the real part; const-free?), unless the operand has a side effect (effects?).
  gcc 15.2's answers data/885u: `__builtin_constant_p (__imag__ 2.0)` is 1 (v46), `__builtin_constant_p (__imag__ (d +
  1.0i))` 1 (v48), and `if (__imag__ (d + 1.0i))` folds (v50), as ci's. **The omit round** (decision 86; 884-run's rows, ci
  kept `nowhere` or gave 61 at fc5d2c58c): c-common.cc's build_real_imag_expr gives `__real__` of an integer or real operand
  the operand, and `__imag__` omit_one_operand's 0 of its type, the operand's read dropped where it has no side effect. The
  checker gives `__imag__` of an integer or real operand 0 (0.0 of a real one) where the operand is a constant or the name of an
  object neither volatile nor atomic (v43 `__imag__ 2`, 43; v44 `double d = 2.0; if (__imag__ d)`, 44; v51
  `__builtin_constant_p (__imag__ cd)` of a `static const double`, 51), and `__real__` of such an operand a constant's value
  (v45 `__real__ 0.0`, 45); another operand's part none, as before. `__imag__ (vd + 1.0i) > 0.0` of a volatile object folds,
  the read kept (v47, 47): const-free? takes the part of a complex operand whatever the other part's effect, cleaf keeps the
  condition live, and the builder builds a form that takes a part of an operand with a side effect rather than the checker's
  constant (`part-effects?`). Until this round it built the constant and dropped the call of `if (__imag__ (side () + 1.0i) >
  0.0) return 40 + calls;` (884-run's v49b, the VM's own: 40 at fc5d2c58c, 41; gcc's 41, data/885v). **Item 377's round**
  (decision 86; 884-run's v63, gcc's 43, and v64 to v71, the VM's own): a builtin's call the checker folds over an operand with
  a side effect makes the effect, as gcc's gimplification makes it before it folds the call of the operand's constant.
  `part-effects?` looks through the operands such a call evaluates (`folded-operands`): of `__builtin_isnanf`, `isnanl`,
  `isinff`, `isinfl`, `finite`, `finitef` and `finitel`, of `__builtin_assoc_barrier`, the first operand of `__builtin_expect`
  (gcc's fold_builtin_expect of a constant first operand drops the second, as ci's builder does), every operand of the bit
  builtins (`__builtin_popcountg` and the rest of `bitg-builtins`) and of `__builtin_add_overflow_p` and its kin
  (omit_one_operand keeps the third), and the operand `__builtin_choose_expr` chooses, which the builder now builds itself
  (it was refused as an unimplemented builtin where the checker gave the operand no value). `__builtin_constant_p`,
  `__builtin_classify_type`, `__builtin_object_size` and `__atomic_always_lock_free` evaluate no operand, as gcc's. gcc's
  answers (data/885w) are ci's on v64 to v71, and `__builtin_choose_expr (1, side (), 0.0)` is built (43, gcc's; refused
  before). **The unfold round** (decision 86, gcc 15.2's answers data/885w v72, v82 and v85; 884-run's rows): such a fold
  needs the argument of the parameter's mode. gcc's convert_arguments (c-typeck.cc) converts an argument after c_fully_fold
  made it the COMPOUND_EXPR `(side (), 2.5)`, and convert_to_real_1 (convert.cc) puts the conversion inside it unfolded,
  `(side (), (float) 2.5)` (fold_binary_loc folds no COMPOUND_EXPR whose first operand has a side effect), which gimplifies
  to a temporary: the call is no constant before the gimplification nor after it (gimplify_call_expr's fold_call_expr) and
  runs at -O0. A conversion of no change of mode (gimplify_conversion drops it), or none, keeps the fold: an explicit cast
  is folded into the COMPOUND_EXPR by c_fully_fold (fold_unary_loc), as v81's `__builtin_roundevenf ((float) __imag__ (side
  () + 2.5i))`, 43. So the checker gives no value to a classification builtin it folds (`__builtin_isnanf`, `isnanl`,
  `isinff`, `isinfl`, `finite`, `finitef`, `finitel`) of an operand marked :eff whose mode is not the parameter's
  (`converted-effect?`: v72, `if (__builtin_isnanf (__imag__ (side () + 2.5i)))`, keeps `nowhere`; v85,
  `__builtin_roundeven` of that call plus 2.5, calls roundeven), and
  `roundeven-const` folds no such argument (v82, `__builtin_roundevenl (__imag__ (side () + 2.5i))`, calls roundevenl). ci
  folded the three at d4e52db02 (41, 43, 43); v65, v71 and v80 give the same value at run time. The rule reaches only what
  :eff marks (a part of an operand with a side effect, not a conversion or an operator over one), as `__builtin_constant_p`'s
  item 378 does. gcc's front end also makes isnan of an operand with a side effect `x unord x` of a SAVE_EXPR
  (builtins.cc's fold_builtin_classify: tree_expr_maybe_nan_p of a COMPOUND_EXPR is true), no constant whatever the mode;
  ci folds `__builtin_isnanf` of a float part with a side effect still, a shape no answer settles. The omit round's
  probes are gcc's answers now (data/885v), ci's on each: `__real__ 0` and `__imag__ n` of an int object fold (v52, v53),
  `__builtin_constant_p (__imag__ d)` is 1 (v55), `case __imag__ n:` is 0 (v60), and `__real__ d` keeps its read (v61).
  **Item 378's round** (decision 86; 884-run's rows, ci kept `nowhere` or gave 58 at 63938cd43): `__imag__` of an integer or
  real operand is 0 whatever the operand, `(x, 0.0)`, its side effect kept: `if (__imag__ side ())` folds and calls side ()
  (v54, 54), `if (__imag__ vd)` of a volatile object folds and reads it (v56, 56), and `if (__imag__ s.a)` folds (v62, 62).
  The checker gives that 0 to an operand of the shapes these settle (`omit-shape?`: a name, a call, a member of either) whose
  effect it can tell (`operand-effects`); a dereference, a subscript, an assignment or a comma keeps the base's rule (no value)
  until gcc answers (the VM's probes 885w). A part, or that 0, of an operand with a side effect is marked `:eff`, which
  `__builtin_constant_p` takes as no constant (fold_builtin_constant_p's TREE_SIDE_EFFECTS): `__builtin_constant_p (__imag__
  (vd + 1.0i))` is 0 (v58, 68: item 378); the builder's `const-free?` takes `__imag__` of a scalar whatever its effect, which
  `part-effects?` builds. Built on these and not yet answered (the VM's probes 885w): `__builtin_constant_p (__imag__ (side ()
  + 1.0i))` is 0 (1 before), `__builtin_constant_p (__imag__ s.a)` 1 (0 before), `if (__imag__ n ())` of an int call and `if
  (__imag__ s.a)` of a volatile member fold, the call or read kept. **Items 382 and 392** (decision 86, gcc 15.2's answers
  data/885w v98 to v101; asm-names' rows): a value marked `:eff` is no constant in a constant context: a case label is
  "case label does not reduce to an integer constant" (c-common.cc's check_case_value: no INTEGER_CST; `case __imag__ n ():`,
  v98, the builder failed at an earlier base; `case __imag__ (n () + 1i):`, v101), and so is a label with no value (round A's
  x1 and x2, `case __builtin_isless (d, 2.0):` and `case __builtin_isnan (d):` of an object d, and `case k:`, gcc 15.2's
  answers data/885b b1 to b3: the builder threw a NullPointerException). Since item 382's fix-up (gcc 15.2's answers
  data/885b b27, b28) a label with no value is refused only when it reads an object that is not constexpr, a const one too
  (`const int k = 3; case k:`, b27: a C const is no integer constant expression), or calls a function (`case-label-reads?`),
  else kept as at the base; and a member of a C23 constexpr struct or union object, through `.` and nested members, has its
  initializer's value (`cx-member-value`: the last element that initializes it, 0 for a struct's member none does; unknown
  through a nested designator, brace elision or a union's other member), so `case s.a:` is accepted (b28, gcc.dg's
  c23-constexpr-1.c and gnu23-constexpr-1.c) and built (b31, 30), and a static or file-scope object's initializer is "initializer element
  is not constant" (digest_init; `static double x = __imag__ vd;`, v99, and `__imag__ (vd + 1.0i)`, v100). So is a
  block-scope static object's initializer with no value that calls a function the unit defines (`static int x = g ();`, b4) or
  reads an object neither an array, constexpr nor const (`static int x = v;`, b5; `static-init-reads?`; c-fold.cc's
  decl_constant_value_1 gives a const object's constant initializer), through casts, operators, `?:`, commas and members, not
  under `&`, sizeof, alignof, typeof or _Generic (gcc 15.2's answers data/885b). A brace-enclosed initializer's element, a
  compound literal's, a file-scope object's of that kind and another shape (another call, a subscript, a dereference) keep the
  base's reading, evaluated at run time. **Items 381 and 386** (decision 86, gcc 15.2's answer data/885w v94, 22; link-884-run's rows): a conversion, a unary `+` or
  `-`, and an arithmetic, shift, bitwise or comparison operator over a value marked `:eff` carry it (`eff-of`): fold-const.cc's
  fold_unary (a tcc_unary code) and fold_binary (tcc_binary, tcc_comparison) move the operator into the COMPOUND_EXPR, whose
  side effect stays, so `__builtin_constant_p ((double) __imag__ (vd + 1.0i))` is 0 (v94; 1 before), and, by the same
  mechanism (the VM's probes 885b b16, b17, b20): `__builtin_isnanf (__imag__ (side () + 2.5i) * 2.0)` is
  no constant (converted-effect?: `(side (), (float) 5.0)` a temporary), `__builtin_roundevenl (__imag__ (side () + 2.5i) +
  0.5)` calls roundevenl, and `__builtin_constant_p` of the product is 0 (gcc's answers since, data/885b: the same). **Item
  385** (decision 86, gcc 15.2's answers data/885b b18, b19): isnan of an operand marked `:eff` with no change of mode is no
  constant either (builtins.cc's fold_builtin_classify: `x unord x` over a SAVE_EXPR, the effect kept). **Item 383** (decision 86, gcc 15.2's answers data/885w; link-884-run's rows): `__imag__` of a real
  operand is 0 of other shapes too (`omit-shape?`: a dereference, of a volatile too, a subscript, `->`, an assignment, a comma:
  v89 to v93 and v97, 6 to 15), `operand-effects` telling a dereference's, a subscript's or `->`'s effect by its operands and
  its own type (one nested deeper stays unknown); a roundeven builtin's call of an argument with a value has its value in the
  checker (`roundeven-call`, the builder's rounding), `:eff` kept, so `if (__builtin_roundeven (__imag__ (side () + 2.5i)) !=
  2.0)` folds after side () is called (v73, 41: gcc folds the call once the argument is gimplified, gimplify_call_expr's
  fold_call_expr); and the builder folds roundeven of a comma by its last operand's constant, the comma's effect made (v74,
  `__builtin_roundeven ((side (), 2.5))`, 43), not where that effect is converted with a change of mode (converted-effect?).
  gcc 15.2's answers to the VM's probes (data/885b run/, link-884-run's rows): `if (__builtin_roundeven (2.5) != 2.0)` folds
  (b8) and `__builtin_constant_p (__builtin_roundeven (2.5))` is 1 (b9), the call a constant to the checker now;
  `__builtin_roundevenl ((side (), 2.5))` calls roundevenl (b11); and a comma's roundeven in a condition folds once the comma
  is gimplified (b10, 41): the checker gives a comma whose last operand has a value, another operand none, that value as
  `:gv`, which `roundeven-call` takes (`:eff` set) and nothing else reads, and the builder's `part-effects?` makes such a
  comma's effect. `__builtin_nan ("")`,
  `__builtin_nanf ("")` and `__builtin_nanl ("")` are constants, the quiet NaN the builder builds (fold_builtin_nan folds them at
  -O0; another argument, a payload, is left to run time), and a NaN part is not 0 (real_compare: q01's `(_Complex double)
  __builtin_nan ("")` true). A NaN compares unordered (fold_relational_const): `==` folds 0, `!=` 1, and an ordered
  comparison (`<`, `<=`, `>`, `>=`) 0 in a static initializer, where trapping math is off. **Item 353's c10 rule, under
  decision 86, gcc 15.2's answers in data/885p and data/885q:** elsewhere an ordered comparison with a NaN constant is no
  constant, but a condition folds it false (data/885p's c10, `if (__builtin_nan ("") < 1.0)` at -O0, 80, clang 23 too;
  data/885q's n01 to n07, n18, n19 and n23: the four operators, the NaN on either side, float, double and long double alike).
  The checker's value (`:v`) stays nil and the comparison carries `:cfv` 0 (`nan-ordered?`), which cfold alone reads; a long
  double's (`wide-cmp`) was a constant before, and is no longer. **n22:** gcc gives 123 for `__builtin_constant_p
  (__builtin_nan ("") < 1.0) ? 122 : 123` (clang 122), so its trees do not fold the comparison under flag_trapping_math and
  only the condition's jump folds (RTL's simplify_const_relational_operation, as the VM reads it: gcc's sources are not on the
  VM); ci gives 123 since the 885q fix-up (884-run's n22), and a long double's alike (n24, 125). **Item 363 and its parity** (decision 86,
  gcc 15.2's answers data/885r, data/885s and data/885t): cfold reads `:cfv` through the comparison's chain (`cfv-chain`) where
  the chain is not inverted at an even count of inversions outside it, or inverted at an odd one (`*cfv-jump*`, which `!`
  outside a chain flips). A chain's links are `!`, which flips it, `x != 0` and `__builtin_expect`'s first operand, which keep
  it, `x == 0` of an operand not inverted, which inverts it, and `x == 1` of an operand not inverted, which keeps it (either
  operand order, the 0 or 1 an integer constant). `x == 0` of an operand already inverted is no link: gcc does not invert it
  back (data/885t's n38 `(x == 0) == 0` and n50 `!x == 0` keep `nowhere`, where clang and ci at 4fc26ea86 folded, counting two
  inversions). Neither is `x != 1` (n45 keeps `nowhere`) nor `x == 1` of an inverted operand: there the base's reading stays, a
  fresh comparison, since no answer says what an operator over them does (main's reading, "`== 0` of an inverted operand leaves
  it inverted, `!= 1` flips", fits every answered row too and differs only over such shapes: the VM's probes 885u n51 to n61).
  The count outside a chain is kept by the condition itself, an operand of `&&` or `||` (gimplify's shortcut_cond_r gives each
  its jump; n26's `x && 1`, 126), the predicate of `?:` (n23) and a comma's last operand. gcc's answers: an inverted chain does
  not fold, `!x` (n25: invert_tree_comparison refuses an ordered comparison under trapping math, so the jump tests a
  temporary; ci gave 125 before item 363), `x == 0` (n28, clang 128), `!(x != 0)` (n40), `__builtin_expect (!x, 0)` (n41) and
  `!__builtin_expect (x, 0)` (n42); one not inverted does, `!!x` (n30, 130: fold_truth_not_expr's `!!x` is x), `x != 0` (n29,
  129), `0 != x` (n48), `!(x == 0)` (n39), `x == 1` (n44, 144: ci kept `nowhere` before the 885t round), `__builtin_expect (x,
  0)` (n31, 131: the 885s round read it as a call's value and kept `nowhere`, a regression of what ci gave before, 131) and
  `__builtin_expect (!!x, 1)` (n43). `!` still folds what decides its operand otherwise: `!(x && 0)` (n36, 136), not `!(x &&
  1)` (n37, `nowhere`: `!x`), and `!!(x && 1)` folds (n46). gcc folds `|| 0`, `1 &&`, a comma and `?:` in a condition (n32 to
  n35), as ci does. A chain's links take `x && k` and `k && x` (k an integer constant not 0), `x || 0` and `0 || x` as x
  (fold's TRUTH_ANDIF_EXPR and TRUTH_ORIF_EXPR drop the constant that does not decide), so that `(x && 1) != 0` folds (n47,
  147; ci kept `nowhere` at 4fc26ea86). `x == 0` and `x != 0` of an object's `n && 0` fold (n49, 149: c_fully_fold's `n &&
  0` is 0, omit_one_operand dropping the read; `andor-const`, for operands that are numbers or objects neither volatile nor
  atomic). gcc 15.2's answers data/885u: `(1 && x) != 0` (n62), `(x || 0) != 0` (n63), `!((x && 1) == 0)` (n64), `(x && 1)
  == 1` (n65), `(n || 1) == 0` (n68) and `(n && 0) != 0` (n70) fold, as ci's, and `(x && y) != 0` of an object y (n66) does
  not. **The omit round** (decision 86): `(x && 0) == 0` folds whatever x, a volatile object's read (n67, 167), a call (n69,
  169) or a NaN comparison (n71, 171), where ci kept `nowhere` at fc5d2c58c: c_fully_fold's `x && 0` is omit_one_operand's
  `(x, 0)` when x has a side effect (0 when it has none), and fold_binary takes `(x, 0) == 0` as `(x, 1)`. `andor-const` takes
  an integer constant that decides `a && b` or `a || b` (0 of `&&`, not 0 of `||`, either side, no side effect of its own)
  whatever the other operand, and cleaf keeps a condition with a side effect live, the read or call made (884-run's n69b,
  the VM's own: 169, the call counted). Built on these and not yet answered (the VM's probes 885v): `||` with 1 (`(vn || 1)
  == 0`, `(side () || 1) != 0`, `(x || 1) == 0`), the constant on the left (`(0 && vn) == 0`), `!= 0` (`(side () && 0) !=
  0`), an assignment or a comma as x, `&ug` (a reference dropped), `?:` and `while`. An object's value is not folded (n27). An object's ordered comparison
  with a NaN is folded by neither compiler (data/885q's n20, as ci's: 884-run's n20). **Item 359's round A:** `==` and `!=` of
  an object and a NaN constant (the checker's quiet NaN, or a signaling one of a tag real_nan reads), in either order, fold
  false and true as a condition (cfold's `nan-object-cmp?`), as match.pd's comparison with a NaN constant takes `==` and `!=`
  under trapping math, the object dropped (data/885q's n21, `d == __builtin_nan ("")`, 121; clang keeps `nowhere`; 884-run's
  row): an object of a real floating or integer type, not volatile nor atomic (simple-operand?). Built on the rule and not yet
  answered (the VM's probes 885z): the NaN on the left (f6a), an int object (f6c), long double's `!=` (f6d), float's (f6e),
  `!(d == NaN)` (f6h), a signaling NaN (f6i) and a local (f6j) fold. **Its family 7** (decision 86, gcc 15.2's answers
  data/885z; 884-run's rows): any operand of a real floating or integer type, as fold's `x == NaN` under !HONOR_SNANS, x dropped
  unless it has a side effect, which stays (omit_one_operand; cleaf keeps the condition live): a volatile object's read made
  (f6b, 2) and `d + 1.0 == NaN` (f6f, 6) fold false (clang keeps `nowhere` on both); with no side effect (operand-effects
  `:none`) the comparison is a constant to `__builtin_constant_p` (`nan-obj-val`, `:nanv`: f6g, 7; clang 70); and a NaN builtin
  the checker folds evaluates nothing (effects?), so that the condition's operand goes and an extern object the unit does not
  define is never referenced (f6k, 11; clang's link refuses `ud`). Built on these and not yet answered (the VM's probes 885z):
  `__builtin_constant_p (d + 1.0 == NaN)` is 1 (f7d; 40 before), `f () == NaN` folds with the call made (f7i), and `d ==
  -__builtin_nan ("")` folds (f7k); `__builtin_constant_p (vd == NaN)` stays 0 (f7c). Also: `__builtin_isless`,
  `__builtin_isgreater`, `__builtin_islessequal`, `__builtin_isgreaterequal`, `__builtin_islessgreater` and
  `__builtin_isunordered` of two constants are constants, as builtins.cc's fold_builtin_unordered_cmp folds them when the call
  is built (fold_build_call_array_loc): the operands converted to the wider real type (an integer to the real one's),
  isunordered 1 when either is a NaN, else 0, and the others the negation of an unordered comparison (`!(x UNGE y)` for
  isless, UNLE for isgreater, UNGT for islessequal, UNLT for isgreaterequal, UNEQ for islessgreater), which
  fold_relational_const folds with no trapping guard: 0 when either is a NaN, else the ordered comparison (islessgreater's
  `!=`); data/885q's n11 to n17 (111 to 117, clang too; 884-run's rows). Not folded, as before: an operand that is no
  constant (an object, `d`: the VM's probe 885z f4f), hides a side effect (`:eff`), or is of a decimal or complex type, and
  two integers. Built on the rule and not yet answered (the VM's probes 885z): `__builtin_constant_p` of one is 1 (f4a; 2
  before), `case __builtin_isless (1.0, 2.0):` is a case of 1 (f4j; the builder threw a NullPointerException at 2d66cda64),
  and isunordered of two numbers (f4b, 0), islessgreater of equal numbers (f4c, 0), an int and a float (f4d), a long double
  NaN (f4e), a float NaN (f4h) and an infinity (f4i) fold. A binary signaling NaN (`__builtin_nans`, `__builtin_nansf`,
  `__builtin_nansl` of a tag real_nan reads: `:snan-const`) compares as any NaN (`binary`): fold_const_builtin_nan makes it a
  REAL_CST, and with HONOR_SNANS off by default (no -fsignaling-nans) neither fold_relational_const nor match.pd tells it from
  a quiet one, so `==` is 0 and `!=` 1 (constants), and an ordered comparison folds false at the condition's jump alone (`:cfv`,
  c10's rule; data/885q n08 `__builtin_nans ("") < 1.0`, 108, n09, 109, and n10 `== 1.0`, 110; 884-run's rows); it has no
  value elsewhere (`:v` nil). Its family 7 (decision 86, gcc 15.2's answers data/885z; 884-run's rows): as a condition it is
  true (cfold's `:snan-const`, `if (__builtin_nans (""))`, f5i, 10; clang keeps `nowhere`), and a negated one is one too, its
  comparisons folded alike (`-__builtin_nans ("") == 1.0`, f5n, 15, clang too); built on these and not yet answered (885z):
  `if (-__builtin_nans (""))` is true (f7a). Built on the rule and not yet answered (885z): `__builtin_constant_p (__builtin_nans ("") == 1.0)` is 1
  (f5h; 0 before), and `>=` (f5f), long double's `!=` (f5g) and a tag `"1"` (f5l) fold. An imaginary
  constant is built from its part's exact value (a long double's `1e-400Li`, which item 327 folded true, was built from its
  double, 0, so that its run reached the dead arm, 139: 884-run's x2, gcc 91). **Item 359's round A** (decision 86, gcc 15.2's answers data/885q; 884-run's
  rows): `==` and `!=` of two complex constants fold part by part, as fold-const.cc's fold_relational_const folds two
  COMPLEX_CSTs (`complex-eq-val`): each part's comparison a real or integer constant's (a NaN part unordered: `==` 0, `!=` 1),
  `==` true when both parts' are, `!=` when either is, a real operand converted to the complex type first, its imaginary part 0
  (p05 `1.0i == 1.0i`, 135; p06 `1.0i != 2.0i`, 136; p07 `(_Complex double) 2.0 == 2.0`, 137). `__builtin_nan`, `__builtin_nanf`
  and `__builtin_nanl` of any tag real.cc's real_nan reads (`nan-tag?`: blanks, a sign, ignored, and digits of base 16 after
  `0x`, 8 after another `0`, else 10, to the string's end) are constants, the quiet NaN, as fold-const-call.cc's
  fold_const_builtin_nan folds them (p01 `if (__builtin_nan ("1"))`, 131; p02 `__builtin_nan ("1") == __builtin_nan ("1")`,
  132; p03 `if (__builtin_nan ("0x8"))`, 133; clang keeps `nowhere` on p01 and p03); not "x" (p04, a call of nan, as gcc's).
  Its family 7 (decision 86, gcc's and clang's answer data/885z x3: `double d = __builtin_nan ("1");`'s low byte 1; 884-run's
  row): a double's payload is kept, real_nan's number in the significand's low bits under the quiet bit (`nan-payload`:
  0x7ff8000000000001); a tag with a sign or a number from 2^51 up, and `__builtin_nanf`'s and `__builtin_nanl`'s payloads,
  keep the base's payload 0 (no answer: the VM's probes 885z f7e to f7g and f7j). The checker's value is that double; the builder builds every NaN builtin's call,
  and a negation, unary plus or cast of one (`nan-builtin-tree?`, the 12-22 sweep's row 14), from its own node with the
  payload of every format (`nan-node`), never from the checker's constant, so `static long double s = -__builtin_nanl ("0x123")`
  keeps 0x123 and `(double)__builtin_nanl ("0x12345678")` its top bits, 0x7ff800000002468a, as real.cc folds them (control:
  test/c/run/nanl-payload.c). Built on the rule and not yet answered (885z): `__builtin_constant_p (__builtin_nan ("1"))` is 1 (f5a; 2
  before), `" -017"` (f5b) and `__builtin_nanf ("7") != __builtin_nanf ("7")` (f5d) fold, `"08"` (f5c) does not. The comparison is a constant
  (`:v`) only when every part of both operands is a constant. Its family 7 (decision 86, gcc 15.2's answer data/885z f1d,
  `double d = 1.0; ... if (d + 1.0i == 2.0i)`, 5; clang keeps `nowhere`; 884-run's row): where a part is none (a part
  const_binop declined, or one read from an object), a part whose comparison is a constant that decides (`==` 0, `!=` 1)
  decides the whole as a condition, as fold_binary compares two COMPLEX_EXPRs or COMPLEX_CSTs part by part, the other parts
  dropped or their side effects kept (`complex-eq-pv`, `:pv`, read by cfold alone; built on it and not yet answered, 885z:
  `d + 1.0i != 2.0i`, f7h; `__builtin_constant_p` of it stays 0, f7b). The constant one: built on the rule and not yet answered (the VM's probes 885z): `__builtin_constant_p (1.0i == 1.0i)` is 1
  (2 before), and a NaN part's `==` (f1b), an integer complex `==` (f1c), `0.1fi == 0.1i` (f1f, false), a real `!=` a complex
  (f1g) and long double complex `==` (f1h) fold. `?:` of a complex type whose condition is a constant has the parts of the
  operand it chooses (`:cv`), converted to the result's part type, a real operand's imaginary part 0, as c_fully_fold's
  fold_ternary takes that operand (p08 `if (1 ? 1.0i : 0.0i)`, 138; p09 `if (0 ? 1.0i : 0.0i)`, 139; clang keeps `nowhere`);
  a part the operand has none of is none (cfold judges part by part). Built on the rule and not yet answered (the VM's probes
  885z): `__builtin_constant_p (1 ? 1.0i : 0.0i)` is 1 (2 before), and `1 ? d + 1.0i : 0.0i` (f2b, by its imaginary 1.0), a
  real operand beside a complex one (f2c), `__imag__` of one (f2d), mixed complex types (f2e), `==` of one (f2f) and a complex
  int one (f2h) fold. GNU's `?:` of a complex operand is built since c-complex-1222 (§11.2; f2g). An
  integer complex quotient folds by const_binop's wide algorithm (C's flag_complex_method is 2, c-opts.cc), each step a
  TRUNC_DIV_EXPR, MULT_EXPR, PLUS_EXPR or MINUS_EXPR in the part type: when |c| < |d|, ratio = c / d, div = d + c ratio, and
  ((a ratio + b) / div) + ((b ratio - a) / div)i, else ratio = d / c, div = c + d ratio, and ((b ratio + a) / div) + ((b - a
  ratio) / div)i; a step's division by 0 folds none (p10 `(4 + 2i) / (1 + 1i)` is 3 - i, 140; clang keeps `nowhere`). Built on
  the rule and not yet answered (the VM's probes 885z): `__builtin_constant_p` of it is 1 (f3d; 2 before), and `(1 + 1i) / (1 +
  3i)` (f3b, 0), `4 / (1 + 1i)` (f3e), an unsigned one (f3f) and `(-1 - 1i) / (-3 + 5i)` (f3g, 0) fold. gcc 15.2's answers
  data/885z settle the round's open rows as ci builds them: `__builtin_constant_p` of `1.0i == 1.0i` (f1a), of `1 ? 1.0i :
  0.0i` (f2a) and of `(4 + 2i) / (1 + 1i)` (f3d) is 1, of `__builtin_nans ("") == 1.0` 1 (f5h, 9), and `case __builtin_isless
  (1.0, 2.0):` is a case of 1 with no diagnostic (f4j, 11); clang gives the same five.
- **Code no path reaches**: after `return`, `goto`, `break`, `continue`, a loop that has no exit (its condition folds true and no
  `break` of its own is reached), a `switch` or an `if`/`else` that never completes, a statement expression that does not
  complete, and a call of a function that does not return: abort, exit and `_Exit` by their names (gcc's builtins; x07), `_exit`
  too in a GNU mode (x08: builtins.def's DEF_EXT_LIB_BUILTIN), `__builtin_unreachable`, `__builtin_trap`, any other by
  `_Noreturn` or `noreturn`. A label is reached by falling into it, by a `goto` of reached code (u16's label, reached only from
  itself, is not; s20's, inside `if (0)`, is), by its address taken or a nested function's `goto`; an `asm goto` makes every label
  reached.
- **A statement without side effects** (queue 884, after-tag 253): gcc's gimplifier throws away an expression statement whose
  expression has none, and what it names: a function designator, its address, either cast to void (e253, f253, g253:
  `nowhere;`, `&nowhere;`, `(void) nowhere;`), wherever control stands; since queue 885 (gcc's answers y01 to y06) an object's
  name neither volatile nor atomic (`ug;`, `(void) ug;`: gimplify_expr drops a declaration at statement level), the address of
  a name or of a member of one (`&ug;`), `*f` of a function, a comma whose operands are each such a statement (`(und, 0);`:
  gimplify_compound_expr gimplifies each as a statement) and `==` or `!=` of two operands that load nothing (constants,
  function designators, addresses: `und == 0;`, which the front end folds). Another form keeps what it names: `*p` of an object
  pointer and an operator's object operands are loads, kept. A statement expression's value (its last statement, a block's
  last) is no such statement. `free-statement?`. Built as before, but for one that names an object its unit does not define,
  which is not built (`build-stmt`, queue 885: ci's run would read address 0 where gcc's object reads nothing, 884-run's
  obj-statements).
- **Objects** (queue 885, after-tag 296): C's link asks for an object as for a function. A reference to an object of external
  linkage that what gcc -O0 keeps makes (`kept-obj-refs`: the kept functions' code and the objects' initializers; one in dead
  code is `::dead`'s, its `[:o L]` in the candidate's `:unreached`) and that neither the program nor musl defines refuses the
  link, as gcc's `undefined reference` (r19: `extern int ug; ... return ug;`). Not one a declaration of its unit makes weak
  (`weak-names`, a block's declaration too: gcc's link leaves it at address 0, as ci's), a tentative definition (a definition),
  an `extern` array of unknown size the program defines, nor musl's objects (errno is a function's, environ, stdin and optind
  musl's own). doc/core/SPEC.md §13.12's runtime rule (`check-unresolved`, `text-undefined-objects`).
- **gcc -O0 keeps** (the nine): `0 * und (n)` (e09), `0 ?: und (1)` (e28), s20's label, a loop with a `break` (u09), code after a
  conditional `abort` (u19), a `const` object's condition (s04, s09), the address of a weak object (x06), and what a plain static
  function that dead code alone names calls (g01: gcc emits the function, queue 869). A `static inline` one is not emitted (g02,
  g03, g04).
- **Where gcc 15.2 drops a constant statement's dead code** (item 134, decision 86; the user, 2026-12-22: "ci folds what gcc
  -O0 folds in constant statements (`if (0)`, `if (sizeof (int) == 8)`, a constant switch, ...)"). Not in the C front end,
  which keeps both arms: c-typeck.cc:13112 c_finish_if_stmt builds the COND_EXPR unfolded, and gimplify.cc:5464
  gimplify_cond_expr emits a GIMPLE_COND with both arms, a constant condition too. The front end folds only the condition
  itself (c_fully_fold: `sizeof (int) == 8` is 0) and a switch's index (c-typeck.cc:13011, c_start_switch). gcc drops the code
  when it builds the CFG, a pass every level runs (passes.def:41, pass_build_cfg, no gate): tree-cfg.cc:369
  execute_build_cfg calls cleanup_tree_cfg, whose cleanup_control_flow_pre (tree-cfgcleanup.cc:892) walks the blocks from the
  entry and folds each block's last statement (cleanup_control_flow_bb, :252):
  - **`if` on a constant** (`if (0)`, `if (sizeof (int) == 8)`): cleanup_control_expr_graph (:129) folds the GIMPLE_COND by
    gimple_simplify to an INTEGER_CST (:151-157), and find_taken_edge_cond_expr (tree-cfg.cc:2510) keeps one edge. The other
    is removed (remove_edge_and_dominated_blocks, :189).
  - **A constant `switch`**: the GIMPLE_SWITCH's index is an INTEGER_CST (:161); find_taken_edge_switch_expr (tree-cfg.cc:2540,
    find_case_label_for_value) keeps the selected case's edge, or default's. What precedes the first label has no edge in
    (make_gimple_switch_edges, tree-cfg.cc:1428).
  - **Code after `unreachable ()`** (`<stddef.h>`'s `__builtin_unreachable ()`, builtins.def:1108
    ATTR_CONST_NORETURN_NOTHROW_LEAF_COLD_LIST) and after any call that does not return: such a call ends its block
    (tree-cfg.cc:501 gimple_call_initialize_ctrl_altering, ECF_NORETURN), and make_edges_bb (tree-cfg.cc:909) gives it no
    fallthru edge.
  - **`__builtin_constant_p` of a parameter** (20030330-1.c): builtins.cc:10649-10658 fold_builtin_1 gives 0 when not
    optimizing ("To avoid link error types of regressions, return false now"), so its `if` is on a constant.
  - **An `if (0)` body entered by a label** (medce-1.c's `case 1:`): the label's block keeps the switch's edge, and only the code
    before it loses its one way in.

  What no edge reaches is then deleted: tree-cfgcleanup.cc:988-999, "Remove all now (and previously) unreachable blocks".
  Only then does pass_build_cgraph_edges (passes.def:45) record the calls, so a dropped call is no reference of the object.
  ci builds the same reading from its forms (dead-forms, above). The three rows the class `:link-test` held since queue 837
  pass: torture-execute/20030330-1.c and medce-1.c since queue 880 (3e549f8f1's records), and gcc-c23-run's c23-unreachable-1.c
  since item 134 recorded it. Its `<stddef.h>` is Arbace's c/include/stddef.h (`#define unreachable() (__builtin_unreachable())`),
  so the row runs on any host. The class is retired. `c.judge-test/link-134` holds each shape, the ruling's three beside them,
  and the class's control: the same call in live code is the link's refusal by name.
  **Item 433** (decision 86, gcc 15.2's answers data/c134/answers-amd64.txt, main's run of 2026-12-22: c134's probes q01 to
  q14, now dead-code's rows; q06 and q12 kept, every other dropped at -O0). Three folds ci did not make, built:
  - **A switch whose index folds but is no integer constant expression** (q01 `n * 0`, q02 `n & 0`, q03 `(n, 2)`, q04 `!&gv`,
    q05 `__builtin_constant_p (n)`, q13 `n == n`, q14 `live (1) * 0`): c_start_switch folds the index (c-typeck.cc:13011,
    c_fully_fold), the gimplifier evaluates a comma's first operands as statements and leaves the switch an INTEGER_CST, and
    cleanup_control_expr_graph (tree-cfgcleanup.cc:161) keeps the edge find_taken_edge_switch_expr picks, as for a constant
    switch. ci's switch read the checker's constant alone; it now reads `switch-index`: a comma's last operand, cfold's false as
    0, and cfold's true as 1 where the index is a comparison, `!`, `&&` or `||` (a true fold of anything else, whose value is not
    known, folds nothing). What the index evaluates stays (q14's call). A comparison's NaN value (:cfv, item 353's c10 rule),
    which gcc folds only at the jump that tests it, is not read in a switch's index (no answer there). q06's `switch (sc)`, a
    `const` object, is no constant at -O0 and stays kept (s04, s09).
  - **Code after `__builtin_longjmp` and `__builtin_return`** (q07, q08): builtins.def:1079 gives `__builtin_longjmp`
    ATTR_NORETURN_NOTHROW_LIST, so make_edges_bb (tree-cfg.cc:909) gives its call no fallthru edge; `__builtin_return` (:1096,
    ATTR_NORETURN_NOTHROW_LEAF_LIST) is "really a return statement" (tree-cfg.cc:900-905: an edge to the exit, no fallthru). Both joined `noreturn-names`.
  - **A computed goto to a known label** (q09, `goto *&&a;` while `b`'s address is taken in a static initializer): gcc reaches a
    label whose address is taken (FORCED_LABEL, gimplify.cc:2012 and :19976) only from a computed goto, through the dispatcher
    make_edges factors them into (tree-cfg.cc:1036, handle_abnormal_edges), and cleanup_control_flow_bb turns a computed goto
    whose destination is the address of one of the function's own labels into a plain edge (tree-cfgcleanup.cc:276-318, "a
    computed goto which has a compile-time determinable destination"). ci reached every label whose address is taken; dead-forms
    now, when the function has computed gotos and each names one of its own labels (none in a nested function), takes each as a
    goto of its label and the addresses as reaching nothing. A function with a computed goto whose destination is not known stays as
    before: it reaches every such label (data/c433's q18, kept; `link-134`'s control). **And with no computed goto at all**
    (gcc 15.2's answer data/c433 q17, dropped at -O0 and -O2, clang 23 alike: `b`'s address taken in a static initializer, `b:
    und (1);` reached by no jump): make_edges collects no block for the dispatcher (tree-cfg.cc:986-989, ab_edge_goto empty),
    handle_abnormal_edges returns before it creates one (tree-cfg.cc:756-764, "If there are none, return early"), so no edge
    reaches the forced label and tree-cfgcleanup.cc:988-999 deletes its block. dead-forms reads it so: a label's address taken
    reaches nothing unless a computed goto whose destination is not known is there (one in a nested function counts as not
    known); a plain goto reaches it as any label (`link-134`'s control).
  `c.judge-test/dead-code-link` holds the nineteen (data/c134's fourteen, data/c433's five) with gcc's and clang's answers
  (clang 23 keeps twelve of them at -O0, nine differ from gcc: never followed), `c.judge-test/link-134` each fold's live arm; `*dead-trace*` (bound to an atom) records each
  fold where it decides. **Item 434:** `link-134` also holds a case label reviving a dead body, kept, under a constant switch
  and under a folded index (`case 0: ... if (0) { case 2: nowhere (); }`-like); gcc's answers (data/c433) put it in the table
  too: q15, and q16 under a folded index, kept.
  **Item 442** (decision 86, gcc 15.2's answers data/c442, main's run of 2026-12-22: q01 to q03 dropped at -O0 and -O2, q04 to
  q07 kept at -O0; clang 23 keeps all seven at -O0, never followed). **A case label outside the range of the controlling
  expression's own type is no case.** The C front end keeps the switch's type before promotion (SWITCH_STMT_TYPE, the
  SWITCH_EXPR's type), and c_add_case_label converts each case's value to the promoted type. gimplify_switch_expr reads that
  type as the index type (gimplify.cc:2970-2972) and preprocess_case_label_vec_for_gimple (gimple.cc:3314-3400; gimplify.cc:3022)
  removes a value below its minimum or above its maximum, and a range wholly outside it, and clips a range that overlaps it
  (`case 250 ... 300` of an `unsigned char` is 250 ... 255). The label stays in the body, so its code is still reached by
  fall-through or a goto; only the switch's edge to it is gone. dead-forms reads it so (`switch-range`, `case-outside?`): for
  an index of type `_Bool`, `char`, `signed char`, `unsigned char`, `short` or `unsigned short` (narrower than its promoted
  type; neither a bit-field, whose own type gcc gives its width, nor an enumeration: no answer), a case whose values, converted to
  the promoted type, lie wholly outside the type's range does not take the switch's edge. Dead-code's q20 to q22 (data/c442's q01
  to q03: `case 2` of a `_Bool`, `case 300` of an `unsigned char`, `case -1` of `(unsigned char) n`); `link-134` holds the live
  controls: the other case of the same switch (data/c442's q07), the clipped range, fall-through and a goto to the label's
  code, and an `int` or `unsigned` index (the case's value converted to it, in range). data/c442's q04 confirms ci's
  `*cfv-off*` reading at -O0 (gcc -O2 drops it); convert_single_case_switch (tree-cfgcleanup.cc:84-123) adds no drop at -O0
  (q05, q06 kept). `*dead-trace*`'s `:case-outside` records each label where it decides.
- **What gcc emits of a static function** (`static-lazy`, queue 869; 884's after-tags 252 and 273): every one, called or not, but
  one declared `inline` or `always_inline` up to its definition and made a constructor, a destructor or `used` by no declaration.
  Of `always_inline` and `noinline` the first given counts and the other is ignored (attribs.cc's exclusions, over the
  declarations so far, in decl-attr-items' order: b252's `noinline` then `always_inline` emits u and refuses its link, c252's
  other order does not). A block-scope declaration of the function counts for constructor, destructor and `used`: gcc merges it
  into the function (d273: a block's `extern void u (void) __attribute__ ((constructor));` emits the static inline u, a
  constructor).
- **An asm's operands** (884's after-tag 252): gcc keeps every operand of an asm it keeps, so a name in one counts (a252:
  `"i" (u)` alone makes the static inline u emitted). The checker types every asm's operands as expressions, whatever the template
  (item 340: gcc's c_parser_asm_operands, so a name no declaration in scope declares is "'x' undeclared", main's gcc 15.2 on
  data/865f's n1-shim.c; a file-scope asm's too; an `asm goto`'s labels are gotos, lookup_label_for_goto's jump into a variably
  modified identifier's scope refused, and since item 352 a label the function never defines is c-decl.cc's "label 'L' used
  but not defined", once, at its first use, as main's gcc 15.2 on data/885p's f3, `__asm__ goto ("" : : : : missing)`, which
  ci's checker accepted before (a plain `goto`'s undefined label is the reader's "label undefined";
  test/c/judge/asm-names/, `c.judge-test/asm-operand-names`); since item 387 (decision (a)) a label a `__label__` of a block
  around a nested function's definition declares is its enclosing function's, a nonlocal goto that lookup_label_for_goto returns
  at once, as main's gcc 15.2 on data/k2c's g1 (it runs, 4 0); and the builder builds an
  empty template's for their references (`asm-refs!`); what an operand of an asm with an output evaluates is lower-asm's, as before. An asm
  lower-asm leaves (one with no output, `volatile` or not) evaluates its inputs that have a side effect (`effects?`: a call, an
  assignment, an increment, a volatile read, ...), in order, as gcc's gimplify_asm_expr does (queue 885, after-tag 295: r17's
  `__asm__ ("" :: "r" (f ()))` calls f, gcc 15.2 and clang 23 give 5, ci gave 0; test/c/judge/asm-inputs/, `c.judge-test/asm-input-operands`).
  Since cgo-alias-1224 an input with an effect the reader's forms show (a call, an assignment, an increment) is a C statement beside the
  asm (`lower-inputs`), so that the raising, cgo and c2r evaluate it too: cgo printed nothing for it (test/c/run/asm-inputs.c: 1 20 5, cgo 0 0 4);
  `"m" (*p++)` is its address; a statement expression or a compound literal stays asm-refs!'s, and cgo leaves the function to ci's machine.
  An `asm goto` is out of eval (§14), refused as before. **Ruled by the user (2026-12-21, on the non-author review's F1:
  "inputs as gcc, outputs refused")**: an input's side effect is evaluated, in order, as gcc does (this line's rule above,
  which stays), and an output's side effect outside lower-asm's grammar is refused. The second lands with the merge of K2,
  whose `empty-asm?` refuses an asm whose operands have an effect (777's M2, "inline assembly (SPEC §14)"): the K2 line has
  narrowed its `asm-effects?` to the outputs (37575845e), so after the merge an input's effect makes no refusal and an output's
  does. The review's s2, `__asm__ ("" : "+r" (a[(int) f ()]))` (gcc 15.2 and clang 23 give 1, f called), is refused once K2
  merges; on this line alone it stays as it is, a barrier whose output's call is never made (ci 0, item 321).
- **The roundeven builtins** (884's after-tag 253): gcc folds `__builtin_roundeven`, `roundevenf` and `roundevenl` of a constant
  (as a condition folds: not a `const` object's value; ties to even, h253), else it calls the library's function of that name,
  which musl 1.2.6 lacks: ci calls the function the unit defines or declares under the name, its own static one included (i253:
  gcc's call binds to it), else the name, which C's link then refuses as gcc's does (`roundeven-fold`, `builtin-calls`). The
  plain names are gcc's builtins too, in C23 and the GNU modes (builtins.def's DEF_C23_BUILTIN; not -std=c17 and before, nor
  `-fno-builtin`): a call of `roundeven` of a constant, a function of that name and type the unit declares with external
  linkage, is folded alike (queue 885, gcc's answer r12: 2; at c17 gcc's link refuses `roundeven`, as ci's), and so is one the
  unit defines, before the call or after it (gcc's 2; clang's 12, its definition called): roundeven as gcc, the user's decision
  98 (2026-12-21), §7.9. **Item 377** (decision 86, gcc 15.2's answer data/885v v63, 43; 884-run's row): an argument with a side
  effect whose value the checker gives is built for its effect before the folded constant, as gcc gimplifies the argument
  (`__imag__ (side () + 2.5i)`: side () called, then the call of 2.5 folded to 2.0, gimplify_call_expr's fold_call_expr);
  `roundeven-fold` built the constant alone and dropped the call until this round (42). **The unfold round** (decision 86, gcc
  15.2's answer data/885w v82): such an argument converted to the parameter's type with a change of mode is not folded
  (`converted-effect?`, item 377's round above): `__builtin_roundevenl (__imag__ (side () + 2.5i))` calls roundevenl.

These are gcc's answers now, no longer open: queue 884's shapes beside each rule (data/884, the main host's runs of 2026-12-21:
dead/ y01 to y19 at -std=gnu23 and -std=c23, run/ r01 to r19) are in the tables, and ci gives gcc's answer on every one (queue
885: y04 to y09, y15 and y19 were kept, y01 to y03 not asked, r12, r17 and r19 differed). y14 (`_exit (0); und (1);`) is dropped
at gnu23 and kept at c23, where `_exit` is no builtin, by gcc and ci alike; y17 (`({ und; })`'s value) is kept. The shapes queue
885 adds beside its rules (884-run's other twenty rows) are gcc's answers too (data/885, the main host's runs of 2026-12-21),
and ci's on every one: the two that define roundeven since queue 891 (decision 98, §7.9; ci gave clang's 12 before). Anything the walk
does not expect leaves the function's references as they were (every one counts). Queue 884 follows gcc where 880's choices said otherwise: 880 folded only the
address of what the unit defines (x05 and x11 fold too) and only `n && 0` after simple operands (x01, x03 and x09 fold after a
call or a volatile object).

**clang 23's column, recorded and never followed** (data/880/clang-23-amd64.tsv, test/c/judge/dead-code/clang-23-amd64.tsv; the
main host's clang 23.1.5, 2026-12-20, the same command): ci follows gcc's column. Of the 92, clang -O0 keeps 25 and gcc -O0 8;
they differ on 23:

| kept by clang -O0 only (20) | kept by gcc -O0 only (3) |
| --- | --- |
| e07, e08, e18, e19, e20, e21, e22, e24, s06, s10, s12, s16, s17, s18, s21, s22, s24, s25, u12, u17 | g01, s04, s09 |

Of x01 to x12 clang -O0 keeps x01 to x04 and x09 to x12 besides x06 (gcc: x06 alone). Of the nine of 869-left, clang 23
differs from gcc on four: it emits neither b252's nor d273's u, and it neither folds h253 nor binds i253's call to the unit's
static roundeven (both leave `roundeven` undefined). Of 884's y01 to y19 clang -O0 keeps y08 to y13, y17 and y19 at gnu23
(gcc: y17 alone), and y14 too at c23 (gcc: y14 and y17; test/c/judge/dead-code/c23-amd64.tsv). Of 884's r01 to r19 it differs
from gcc on twelve (test/c/judge/884-run/answers.tsv): it links r01 to r03 (status 0) and runs r05 with 0 (no `nowhere`, no
constructor), folds no roundeven (r06, r09 to r12 refused by `roundeven`), and refuses r15, r16 and r18 (errors). Of queue
885's twenty it differs on five: it keeps y-shapes-run's `und`, folds no plain roundeven (roundeven-plain-spellings), calls
the unit's own roundeven (roundeven-plain-defined and -after, 12), and does not emit obj-static-fn's uncalled static function (0).
Of queue 891's four it differs on one: it refuses roundeven-plain-defined-oldstyle at gnu23 (an old-style definition; gcc 12).

### 7.9 Builtins and GNU expression forms

The overflow builtins that name a type (`__builtin_uadd_overflow`, `__builtin_smull_overflow` and the rest) have a prototype in gcc: an
operand becomes that type's before the arithmetic, so `__builtin_uadd_overflow (y, -1, &y)` adds 4294967295 and overflows for every y but 0
(until 2026-12-30 ci's builder took the operands as they were given, as for the generic ones, and answered 0). The result's pointer is converted
too, one to the other sign, to void or, where the error is turned off, to a narrower type: `__builtin_uadd_overflow (b, -1, &m)` of an int m and
b = 0 fits, and the whole of the name's type is stored. c2r's text does the same (object-overflow-room.c,
its mutant `overflow-room`). The fixture is `test/core/native-obj/overflow-typed.c`, its mutants `overflow-as-given` and
`overflow-result-as-given`.

**A program that defines roundeven: roundeven as gcc** (ruled by the user, decision 98, 2026-12-21; queue 885's second round,
queue 891 (a)). gcc 15.2 folds a call of `roundeven` of a constant even when the unit defines the function, before the call or
after it: the declaration matches the builtin's, and the call is folded as `__builtin_roundeven`'s (main's runs,
data/885/answers-amd64.txt, 2026-12-21: roundeven-plain-defined.c and roundeven-plain-defined-after.c, both 2). clang 23 calls
the definition (12 and 12), recorded beside gcc's. The name is reserved (C23 7.1.3: an identifier of the library with external
linkage), so the program's behaviour is undefined and either answer conforms; the user ruled for gcc's, and ci gives 2 for both
(`call-node`: the plain name's fold no longer asks that the unit not define it; it gave clang's 12 until queue 891). gcc's
c-decl.cc says why: merge_decls keeps a redeclared builtin built in, a prototyped definition too ("If redeclaring a builtin
function, it stays built in"). What still calls the unit's definition, as in gcc (gcc's source read, and gcc's answers, 12 on
each: the main host's runs, data/891a/answers-amd64.txt; clang 23 gives 12 on the first three and refuses the old-style
definition at gnu23, C23 having removed them):
- an argument that is no constant (`roundeven-fold`: a volatile one, roundeven-plain-defined-volatile.c, 12): gcc -O0 calls the
  builtin's library name, which is the unit's function;
- `-fno-builtin` (roundeven-plain-defined.c at `-std=gnu23 -fno-builtin`, 12): no plain builtin is declared (builtins.def's
  DEF_C23_BUILTIN's plain name, which c-family/c-common.cc's def_builtin_1 declares only under `!flag_no_builtin`);
- a static definition (roundeven-plain-defined-static.c, 12) and an old-style definition no prototype precedes
  (roundeven-plain-defined-oldstyle.c, 12): diagnose_mismatched_decls discards the builtin ("If you declare a built-in function
  name as static, or define the built-in with an old-style definition ... the built-in definition is overridden"); ci asks for
  external linkage and a prototype (the entry's `:proto`).

As before, the plain names are no builtins in ISO C before C23 (-std=c17 and earlier), and a call of a function whose type is
not the builtin's is not folded.
`c.judge-test/link-884-run` requires ci = gcc on the two rows and counts them, the rows decision 98 moved.

`__builtin_*` functions are callees: `(__builtin_expect x 1)`, `(__builtin_memcpy d s n)`. The checker
knows gcc's builtins the corpora and musl's headers use (122 distinct in c-torture/execute, 13 in musl
1.2.6), their types and constant folding (`__builtin_constant_p`, `__builtin_choose_expr`,
`__builtin_inff`). Builtins that take a type or a member designator are forms of their own:

| C | form |
|---|---|
| `__builtin_va_arg(ap, T)` (`va_arg`) | `(va-arg ap T)` |
| `__builtin_offsetof(T, m.a[2])` (`offsetof`) | `(offsetof T :m :a 2)` (the designator path as `at`'s) |
| `__builtin_types_compatible_p(T1, T2)` | `(types-compatible? T1 T2)` |
| `__builtin_classify_type(T)` (with a type) | `(classify-type T)` |
| `__builtin_has_attribute(x, attr)` | `(has-attribute? x attribute)` |
| `__builtin_convertvector(v, T)`, `__builtin_shufflevector` | `(convertvector v T)`, a call (vector types, §14) |
| `__builtin_bit_cast(T, e)` | `(bit-cast T e)` |

`va_start`, `va_end`, `va_copy` and C23's one-argument `va_start` (`__builtin_c23_va_start`) are calls
of their builtins. `__builtin_va_copy (d, s)` is never `d = s`, which cc's prelude makes of it and gcc refuses, `va_list` being an
array.

**`va_list` is x86-64's array** (after-tag 276, 879's review 4). The checker's `__builtin_va_list` is gcc's x86-64 type
(i386.cc's `ix86_build_builtin_va_list_64`), `struct __va_list_tag { unsigned int gp_offset; unsigned int fp_offset; void
*overflow_arg_area; void *reg_save_area; }[1]`, in place of cc's prelude typedef `void *__builtin_va_list` (repr/c's text and the
forms it reads are unchanged: `check-unit` puts the type in place of that one builtin typedef, `va-list-forms`). So, as gcc:
`sizeof (va_list)` is 24 and its alignment 8; a `va_list` parameter is adjusted to `struct __va_list_tag *` and a `va_list` object
decays to it (`_Generic` on a `va_list` object sees the pointer); `&ap` is a `va_list *`, and a function given `ap` works on the
caller's `va_list`, not on a copy. The builtins take the operand's decayed value, the tag's address A:
- `va_start (ap, …)` (and C23's one-argument form) stores gp_offset 48 and fp_offset 176 at A (every register used up: SysV's
  overflow path, which is what ci's cursor is) and the frame's first variadic slot at A+8, overflow_arg_area (the node `vastart`);
  reg_save_area is left as it was (no path reads it once gp_offset is 48 and fp_offset 176);
- `va_arg (ap, T)` reads the slot at the cursor at A+8 and advances it (the node `vaarg`, a slot of 8 bytes or the type's size
  rounded to 8, as before), the cursor first moved to the next multiple of T's alignment when that is 16 or more (c-va-align-1224);
  a variably modified T has its sizes evaluated once, before the read, and its row sizes kept, as a cast's (c-cures-2-1226,
  test/c/run/va-arg-size.c: `va_arg (l, typeof (int (*)[++i]))` lost the `++`, without a word), and so has a compound literal's type,
  before its initializer (test/c/run/vla-literal.c), and an empty declaration's typeof (`typeof (int[n++]);`), a structure behind a typeof too
  (c-cures-3-1226, test/c/run/typeof-empty.c);
- a `_Float32` and a `_Float16` are not promoted (6.5.3.3p6 names `float` alone): the caller writes their own bytes at the start of the slot,
  where va_arg reads them; until c-cures-2-1226 it wrote the double, and va_arg read its low bytes, 0 (test/c/run/va-narrow.c);
- `va_copy (d, s)` copies the 24 bytes of s's tag to d's, so `va_copy` into a `va_list` parameter writes the caller's `va_list`
  (data/879/review/va4.c: gcc 0, ci 139 before the model, 0 since; gcc's va-arg-14.c, `va_copy (param, local)`, stays a pass);
- `va_end (ap)` evaluates its operand.

**The places of the variadic arguments** (c-va-align-1224) are the x86-64 psABI's in memory (3.5.7): each in slots of 8 bytes, one aligned at 16 bytes
or more (long double, `__int128`, `_Float128`, a structure of such a member or of `_Alignas(16)` and more, a vector) at the next multiple of its
alignment, the area's start at a multiple of the greatest. A typedef's `aligned` attribute does not count, as in gcc. The rule is
`arbace.c.build/va-boundary`; the builder writes the alignment beside the argument (`(aw X ALIGN)`, `(am ADDR SIZE ALIGN)`, absent for 8) and ci's
`vaPlace` alone turns it into an offset, for cirun, the AOT, cgo's `ci.Arg` and the flat evaluator; the native templates' is `va-layout`
(arbace.kernel.native), which the templates' judge holds to the evaluator's. `__builtin_va_arg_pack ()` passes the caller's own area on as it
lies; behind own arguments whose size is no multiple of the program's greatest variadic alignment, the native executable refuses the call by
name, and ci lays each argument again. Until then every argument followed the last at 8 bytes, for the caller and va_arg alike: a program saw it
only by an address, or where another compiler's va_arg read the area (clang's IR, C++). `test/c/run/va-align.c`, `test/core/kernel/cgo-va-align.c`,
`native-va-align.c`: gcc 15.2's output.

The nodes are those of the cursor model with their address operand moved to A+8, so cirun and AOT (cf2g) are unchanged. musl's
`va_list` is the same type (its `<stdarg.h>`: `__builtin_va_list`), so its `vfprintf`'s `va_copy (ap2, ap)` and `printf_core (…,
&ap2, …)` take the array and its address as under gcc. Where ci's layout cannot be gcc's it is not: the variadic arguments are
not in registers (no reg_save_area of ci's), so a program that reads gp_offset or reg_save_area itself sees ci's values above,
not gcc's (one that compares them is undefined anyway). **Ruled as built** by the user, 2026-12-22 (after-tag 427): ci keeps its own values inside gcc's layout
(gp_offset 48 and fp_offset 176 after `va_start`, reg_save_area unwritten, the cursor in overflow_arg_area), and the checker
supplies the type over the prelude's unchanged text, so repr/c's reader key and forms do not move. The crops whose lowered C runs on ci held ci's `va_list` as the cursor:
LLVM's lowering for llvmi (arbace.cpp.lower's `*ci*`) wrote its own `va_start` (a `void *` cursor copied into the IR's SysV
`va_list`) and passed a `va_list` to libc's v* functions as its overflow_arg_area; C++'s (cppi) read clang's inline va_arg
fields through `cx$va_f0` .. `cx$va_f3` defined onto that cursor. Both now take ci's `va_list` as the IR's own SysV `va_list`:
llvmi lowers `llvm.va_start`, `va_end` and `va_copy` to the builtins and passes a `va_list` as its address, as for gcc, and
cppi's macros are the fields' addresses, as for gcc. A native in Go that C gives a `va_list` reads the cursor at the tag's 8
too: pyi's `Py_VaBuildValue` alone (pydt-1230; it had kept the old model, and failed once its C was built again). cc's
checker types `va_list` as `void *`, so the annotations of a file whose items print a `va_list`'s type differ from cc's
there: the class `cc-va-list` (`bin/ci annotations`).

`__builtin_huge_vall ()` is a `long double` (queue 874). The rest of the builtins in scope for eval and AOT is C5's list (the corpora's and
musl's); a builtin outside it is a class `builtin` (deferred): since queue 854 (after-tag 151) the builder refuses a call of a
`__builtin_` name it has no implementation of by name, before the program runs (`refused builtin: the builtin NAME (not
implemented by ci)`, the records' class `missing-builtin`), where cirun faulted on the undefined function at its first call
(and a program that never made the call passed). gcc's sign builtins of the `_FloatN` and decimal types are built since
then: `__builtin_copysignf128` and `__builtin_signbitd32`, `signbitd64`, `signbitd128` inline as the wide
fabs and signbit below (the operand converted to the builtin's type, the sign bit copied or read in its frame temporary),
`__builtin_fabsf32`, `fabsf64` and `fabsf32x` the library's `fabsf` and `fabs`, each with gcc's prototype in the checker.
test/c/run/builtin-sign-names.c checks them; the judge test `unknown-builtin-is-refused` the refusal.

**Where the refusal is made** (854's fix round, its review's F0 and F2). Not at the call: the builder records each call of an
unimplemented `__builtin_` name in the item that makes it (`[:b NAME]` beside the item's references; the fragments' format 2), and
the link (`link-text` and `build-program-direct` alike, `unimplemented-builtin`) refuses the program by the first such name,
`refused builtin: CALLER: the builtin NAME (not implemented by ci)`, only when (1) the caller counts: a function of external
linkage, an object's initializer, or a static function or an inline definition those reach by a call, an address taken or an
alias; and (2) the link defines no function of that name. A static function nothing reaches does not count because no run can get
to its call, not because gcc drops it: gcc -O0 emits it unless it is `inline`, `always_inline` or nested (gcc 15.2,
gcc/cgraphunit.cc:488-501), and gcc's link would then refuse the program, which ci runs. An inline definition gcc emits no body of
(C99's without `extern`, `gnu_inline`'s and gnu89's `extern inline`; `inline-only`, gcc/c/c-decl.cc's merge_decls) is taken the
same way; a nested function's calls are its parent's, called or not. The exception on the other side (after-tag 134): a call in
code that a constant condition or a return leaves dead in a function that counts is refused, where gcc -O0 drops it. As for (2): a
program's own `__builtin_X` (test/rust/runtime/ci/builtins.c's `__builtin_powi`, `__builtin_ldexpl`, which arbace.cpp.lower's C
calls) is the call's function, and so is a static one its own unit defines (a header's fallback under `#if !__has_builtin`). A
library builtin whose function musl 1.2.6 defines and whose prototype the checker has (repr/c's parser prelude,
its table `builtin-prototypes`) is musl's call, as gcc -O0 makes it (`builtin-aliases`: the lowering's f and l math names,
`frexpf`, `ldexpl`, `powl`, and the review's 42 musl-defined names but `siglongjmp`, which has no prototype, and `dprintf`,
`vdprintf`, `reallocarray` and `strcasestr`, which are no builtins of gcc's). `__builtin_roundeven`, `roundevenf` and
`roundevenl` (`builtin-calls`, prototypes in `builtin-prototypes`) are no builtins ci implements either: gcc folds one of a constant
and else calls the library's function of the name, which musl lacks, so ci folds it as gcc does and else calls the function of
that name, the unit's own static one first, and C's link refuses an undefined one by name (queue 884, §7.8).
`__builtin_fabsf128`, `fabsf64x` and `fabsd32/64/128/64x` convert their operand to the builtin's type, as `copysignf128` does.
`__has_builtin` agrees with the builder:
c/target/has.tsv is gcc 15.2's answers (gcc's `names_builtin_p`, gcc/c/c-decl.cc: 1 for every builtin function gcc declares), so
the builder builds the builtins that answer 1: `__builtin_extract_return_addr` and `__builtin_frob_return_addr` (the address
unchanged, x86-64), `__builtin_ia32_pause` (no effect), `__builtin_return` (the function returns the value its `__builtin_apply`
block holds, its own return type's class), `__builtin_LINE` (the call's presumed line, as `__LINE__`'s: a main-file call's line under the read's `:line-map`, §10.3, item 415; gcc's and clang's "100 100" for data/c406's run/builtin-line.c),
`__builtin__Exit` (musl's `_Exit`), `__builtin_complex` (the complex value of its parts). One is not: `__builtin_has_attribute`
(gcc answers 1; its second operand is an attribute, which ci's checker does not evaluate): refused. has.tsv
holds every name gcc 15.2 answers other than 0, in each standard (c-front-silent-1224; before it, those the corpora spell, and
17,929 answers of other names were 0), so a name it does not hold answers 0, gcc's answer (ci builds or refuses it; test/c/run/has-builtin-agrees.c).
Since queue 870 (after-tag 202) every library builtin has its prototype (in `builtin-prototypes` now: gcc 15.2's builtin-types.def,
checked against musl 1.2.6's headers): 29 of `builtin-aliases` had none, so their result was an `int` (`__builtin_strnlen`,
`fwrite`, `index`, `mempcpy`, `strdup`, `atol` and the like) and their arguments were not converted (`__builtin__exit (3.9)`);
test/c/run/builtin-lib-types.c. `__builtin_printf_unlocked` and `__builtin_fprintf_unlocked` call the program's own function;
musl defines neither, so a program without one is refused by name, as gcc's link refuses it (`builtin-unlocked`).
The control (item 202, the VM's c282, as queue 854's review asked the 78 names of its fix round by script):
`c.judge-test/builtin-alias-prototypes` spells each prototype the checker has for a name of `builtin-aliases` (but
`builtin-unlocked`'s two) in C, the prelude's first as `call` looks it up, and asserts it compatible with `&NAME` as musl
1.2.6's headers declare it, in one unit under the C target's headers: 261 of the 273 are, and two classes stand, each named.
Nine take a `FILE *` the prelude and the checker's table spell `void *` (`fprintf`, `fputc`, `fputs`, `fputs_unlocked`, `fscanf`,
`fwrite`, `putc`, `vfprintf`, `vfscanf`; gcc's builtin-types.def has `fileptr_type_node` for it), and `nan`, `nanf` and `nanl`
take a `char *` where gcc 15.2 (builtins.def:580-582, `BT_FN_DOUBLE_CONST_STRING`) and musl take a `const char *`. The prelude is
cc's Builtin, which the annotation check's reference (tools/ccdump) reads too, and no diagnostic of ci's tells the two apart
(ci gives none for a discarded `const`), so it stays as it is, a `const char *` in the checker's own tables over the prelude's to
come once ci diagnoses a discarded qualifier: **ruled as built** by the user, 2026-12-22. Before queue 870 the control failed on its 29
names (no prototype).

**What a builtin is given is brought to its parameter's type first** (31 December 2026, builtin-args-0102; built as recommended, not ruled by the user). A builtin that is no library's function had a result's
type and no parameters here: `__builtin_clzll (2.9)` was 64 (gcc 62) and `popcount`, `parity`, `ctz`, `ffs` and `clrsb` of a float, a `long double` or an `__int128` as wrong, `__builtin_expect (0.5, 0) ? 1 : 2`
was 1 (gcc 2), `__builtin_signbitl` of a whole number false, `__builtin_isinff (1e300)` 0 (gcc 1, it is a float first), all without a word. **One table** (`arbace.c.check/builtin-prototypes`, asked by `builtin-fn`)
has the result's and the parameters' types of each builtin whose parameters have types of their own, 1122 names as gcc's manual has them, each asked of gcc 15.2; a type-generic one (`__builtin_isnan`, `__builtin_clzg`,
`__builtin_add_overflow`) isn't in it and takes its operand as it stands. The checker's constants and ci's builder, so the compiled road and the native objects, take the types from there; arguments too many, too few or of
no such type are gcc's errors. What has the parameter's type already is built as it was. test/c/run/builtin-args.c asks each builtin with each class of argument, constant and variable, and arguments with an effect
(2,451 answers, gcc 15.2's); CI_ARGS_MUTANT `as-given` (no parameters) and `const` (a constant as it was written); objects: test/core/native-obj/weighbridge.c, mutant `args-as-int` (each argument an int), and hosted-weighs.c, mutant `args-as-given` (a class asked of the operand as it stands).

*A builtin that gcc computes in place is never a call of the unit's own function* (same date and branch): `abs`, `labs`, `llabs`, `imaxabs`, `isdigit`, `isascii`, `toascii`, and `fabs`, `copysign`, `creal`, `cimag` and
`conj` with their `f` and `l`. A unit that defines `fabs` by `__builtin_fabs` called itself until the stack ended, and `__builtin_abs` elsewhere in a unit that defines `abs` ran that one. They are computed in place there
(`in-place-by-name`, `own-named?`; cgo leaves such a function to the machine tier); a unit that defines no such function is built as it was. **Left:** a function `abs` that *another* unit of the program defines is still what
`__builtin_abs` calls. test/c/run/builtin-own-named.c, CI_ARGS_MUTANT `own-called`.

**Constructors and destructors** (queue 870, after-tag 201). The functions a `constructor` or `destructor` attribute
names run as gcc 15.2 -O0's do on x86-64 with musl. The link (`link-text` and `build-program-direct` alike,
`cdtor-arrays!`) makes the program's `.init_array` and `.fini_array` as two objects under the names of their bounds
(`__init_array_start`, `__init_array_end`, and fini's), and musl's own code runs them: `libc_start_init` first to last
before `main`, `libc_exit_fini` last to first when `exit` runs, after the `atexit` functions and before stdio's flush;
`_exit` and `abort` run none. A program of neither is the text it was. The arrays' order: by priority, the default
(65535, what an attribute without one has) last, as ld sorts gcc's `.init_array.PPPPP` (varasm.cc:8877); then the units
in link order (gcc's program of two units, linked both ways, the main host, 2026-12-20: within each priority the
constructors follow the link order and the destructors reverse it); then the order gcc -O0 writes the unit's functions
in (final.cc:4290; cgraphunit.cc's `output_in_order`), which is that of their definitions, but for a function whose
first declaration gives a priority: its place is that declaration's (tree.cc:5957 makes its node there), and one a
declaration puts in a section, likewise. A redeclaration adds the attribute (c/c-decl.cc:2901), after the definition
too, but a priority it gives is lost and the default's (c-decl.cc:3199 drops the node that held it). An entry is the
symbol: a weak definition another unit's overrides keeps its entry, which then calls the other. An inline definition gcc
emits no body of is no constructor. A priority that is no integer constant from 0 to 65535 is gcc's error, a bare
identifier too (`constructor (E)`; `((E))` is the constant). The checker keeps the attributes over a function's
declarations (`note-fn-decl!`, `cdtors-key`), a fragment holds the unit's (`:cdtors`; the fragments' format 3), and a
constructor counts as called for the unimplemented builtins above. A program linked without musl (no start code) is
refused, class `no-libc`. arbace.rust.run still runs its lowered `llvm.global_ctors` by a `_init` of its own, before the
array (arbace.cpp.run did until llvm-composed-1223). test/c/run/ctor-dtor-order.c, ctor-exit.c and dtor-none-exit.c, and judge_test's
`cdtor-arrays-over-units`. gcc's run of ctor-dtor-order.c on the main host (2026-12-20) gives the same trace, the
order's two quirks with it.

**A nested function's constructor or destructor attribute** (queue 870's correction; gcc 15.2's runs, -std=gnu23 -O0,
the main host, 2026-12-20). ci ignored it, on a wrong reading of handle_constructor_attribute, which tests
`decl_function_context (decl) == 0` (c-family/c-attribs.cc:2285): the attributes are applied before the declaration has
its context, so the test passes for a nested function too. With the default priority (none given, or 65535) gcc emits
the function and its entry with the enclosing function, whether anything calls it or the enclosing function or not, but
for an enclosing static inline function nothing reaches. With another priority gcc emits nothing of it, so it doesn't
run, and a call makes gcc's link fail: the priority makes the function's symbol table node (tree.cc:5957) while it has
no context, so the node is on no parent's list (maybe_record_nested_function, tree-nested.cc:129), and the definition's
own cgraph_node::get_create (c/c-decl.cc:11547) finds it made. ci emits nothing of it either and refuses a reference to
it by name, class `by-design`. Read from that source, not run: a `section` attribute beside the constructor's does the
same, a priority only a later declaration gives is the default's, and a nested function's place in the order is its
definition's end, before its enclosing function's. ci's test of what reaches a static inline function is by name, so one
named only under `sizeof` counts. The call sets no static chain, so
in a nested function a name whose value is discarded (`(void) v;`) is not read, as gcc emits nothing for it.
test/c/run/ctor-nested.c (gcc's runs, case by case) and judge_test's `nested-constructors`.

**The cleanup attribute** (queue 870, after-tag 201; doc/extend.texi:7216 of gcc 15.2). `cleanup (f)` on an automatic variable
calls `f (&v)` when `v`'s scope is left. What follows the declaration in its block is the region (c/c-typeck.cc:13480 puts it
in a TRY_FINALLY), so several variables' handlers run the last defined first, and a declaration's own initializer isn't in its
region. The checker checks the call where the declaration ends (`cleanup!`: the argument is an identifier without parentheses
that names a function in scope there; c-family/c-attribs.cc:5950, c/c-decl.cc:6127) and keeps it in the declarator's record;
the builder puts it on every way out (`*cleanups*`, `in-regions`): the region's end; `break` and `continue`, out to the loop's
or the switch's own scope; a `goto`, for the regions its label isn't in (`cleanup-regions`), so one back over the declaration
runs the handler and one within the region doesn't; `return`, whose value is computed, converted and held first, an aggregate's
too (gimplify.cc:1863). A `for`'s own variable is left once, after the loop; a statement expression's value is held before its
handlers run (c-typeck.cc:13417); a handler runs before its scope's VLAs are released. None runs for a computed or a non-local
goto (tree-eh.cc:626), `longjmp` or `exit`. The attribute is ignored, gcc's warning, on a static or file-scope variable, a
parameter, a typedef and a field. A block's `extern` declaration runs the handler, with the object's address and on its value at
the block's end, when no definition of the object, a tentative one (`int gl;`) included, precedes the declaration in the unit,
and runs none when one does (queue 880, item 272; ci follows gcc, C's reference, test/c/ref-gcc15.edn; its argument is checked
either way). gcc 15.2's statuses and clang 23.1.5's, test/c/judge/extern-cleanup/ (main's runs of 2026-12-20; the fixtures of
`c.judge-test/extern-cleanup`):

| program | the case | gcc 15.2 | clang 23.1.5 |
|---|---|---|---|
| c1-later.c | the definition after | 5 | 0 |
| c2-before.c | the definition before (870's program g's shape) | 0 | 0 |
| c3-tentative.c | a tentative definition before, the definition after | 0 | 0 |
| c4-declared.c | an `extern` declaration before, the definition after | 5 | 0 |
| c5-both.c | a block before the definition and one after (a*10 + n) | 55 | 0 |
| c6-changed.c | the value changed in the block (7) | 7 | 0 |
| c7-tentative-only.c | a tentative definition only, after (9) | 9 | 0 |
| extern-cleanup.c | queue 879's program, the definition after | 5 | 0 |
| g-extern-local.c | 870's program g, the definition before | 0 | 0 |

clang never runs the handler. The checker notes each file-scope object defined so far (`:obj-defined`), and `cleanup!` keeps
no call for a block's `extern` declaration of one. Of several on one variable the last applied is the handler, the declarator's before the
specifiers'. Like constructor, destructor, weak and alias, it may stand inside the declarator: GNU's syntax after a `*` next to the
name, an array's or a function's declarator (`int *ATTR p`, `int *ATTR a[2]`, `void *ATTR f (void)`) or after a `(` is the
declaration's (grokdeclarator, c/c-decl.cc:7235; 870's review, F1; arbace.c.check's `decl-attr-items`, the one reading of a
declaration's attributes); `[[gnu::cleanup (f)]]` after the `*` is the type's, and ignored. No new node: eval and AOT run the same calls. A handler only the attribute names is a reference (arbace.c.musl's
`refs`). Not ruled, read from gcc's source and owed to the oracle tier's run. A jump taken out of a statement expression runs
the handlers at AOT; ci's eval drops the jump itself, cleanup or not, until queue 680's fix is merged: no fixture takes one,
judge_test's `cleanup-before-a-jump-out-of-a-statement-expression` reads the nodes. test/c/run/cleanup-scope.c and
cleanup-exit.c; judge_test's `cleanup-diagnostics`.

**What §14 leaves out is refused, not ignored** (queue 870). Each row of the table was run: inline assembly with a template,
`__bf16`, `_Float128x` and the `__sync_*` functions of an `__int128` were refused by name; an address space, the three pragmas
above, `weakref` and `ifunc` were ignored without a word and are refused now, class `by-design`. The checker notes a pragma or
an address space for its unit (`unsupported-key`, `space-key`) and the attribute in the name's entry (`:sym-attr`, kept over
redeclarations); the builder refuses the unit, or the reference. An unused weakref or ifunc name is built. A declaration's asm
name, silent then, is read since c-left-3-1223 (§7.9, "The label is the symbol"). The `scalar_storage_order` attribute was another:
**ruled 2026-12-22: refused by name; building it after the tag** (the user, after-tag 419, below and §14). An
undefined weak function's address is 0 since c-left-3-1223, as gcc's and as an object's, and one only called links too since
c-static-init-1223, the call ending the run by its name (gcc's: SIGSEGV) (before, `if (f)` took it for one, and only a
corpus's link named it); the link decides it, where every definition is known (`weak-undefined?`; a function ci's natives have is
defined; a unit of a prebuilt AOT library keeps the old address; test/c/run/weak-undefined.c). Built since c-words-1224: `__start_SEC` and
`__stop_SEC` of a section the program has (test/c/run/sections.c). Those of a section it has not, and any object no unit defines
(`extern int nowhere;`), are refused by the link by name (`link-unresolved`), where gcc's ld has its `undefined reference`; `bin/ci
run` too since c-words-1224: before, it linked with no id, the link did not ask, and such an object lay at address 0 (a read of it a
fault, the difference of two bounds 0 in silence, as this section wrongly called loud). Refused by name since
main's gcc 15.2 runs (after-tag 227, data/c276: gcc 0, ci 1 without a word; test/c/judge/refused-227/): the attribute
`hardbool` on a declaration or a typedef ("the attribute hardbool"; its stored values are not built); an object put in
`.init_array`, `.fini_array` or `.preinit_array` (or a numbered one, `.init_array.NNNNN`) by `section` ("the attribute section
(\".init_array\") on an object"; the start and exit code does not run what it holds), an object in a section of another name
built as before; a block's `register` variable bound to the stack pointer (`rsp`, `esp`, `sp`, a leading `%` allowed: "a
register variable bound to the stack pointer (rsp)"; gcc reads the register there, ci read an unset local), one bound to another
register built as before. Refused by name since the user's ruling of 2026-12-22 (after-tag 419): GNU's `scalar_storage_order`
attribute ("the attribute scalar_storage_order"; ci laid the scalars out in the target's order without a word: s227-sso.c,
data/870/silent1.c's `struct BE` line, gave 8 on ci, gcc 0), on a structure's or union's definition wherever it stands (after
the keyword, after the `}`, `[[gnu::scalar_storage_order (...)]]`) and after a typedef's declarator when the typedef's type is a
structure or union (gcc's handler gives a TYPE_DECL's type the order). Not refused where gcc ignores it with a warning, as read
from its source (c-family/c-attribs.cc's handle_scalar_storage_order_attribute, and c/c-parser.cc for a reference; confirmed by
the oracle tier: gcc 15.2 on data/c419's nine programs, 2026-12-22, each 0, the ignored ones with "'scalar_storage_order' attribute
ignored"): on an object, on a typedef of another type and on a structure's reference without its body. Only
`"big-endian"` is refused since the user's ruling of 2026-12-22 07:26 UTC (after-tag 429, narrowing 419's, which refused both
orders): `"little-endian"` is x86-64's own order (gcc's `reverse` false, no effect), built as before, and ci's result equals
gcc's (test/c/judge/refused-227/sso-little.c and sso-little-typedef.c, the controls). An argument that is neither order, gcc's
error, stays refused (not ruled: the recommendation of after-tag 429's author, since the ruling names only the two orders). The
torture tests that write the big-endian order (pr86659-1.c, pr87623.c) passed only because their checks don't observe the byte
order; their four rows (eval and AOT) are the class `scalar-storage-order` (test/c/divergences.edn, deferred). pr86659-2.c,
which writes `"little-endian"`, is `:pass` at eval and AOT again. The pragma likewise since the user's ruling of 2026-12-22
09:08 UTC (after-tag 461): `#pragma scalar_storage_order little-endian` is built, as `default` (queue 870), and `big-endian`
refused by name (test/c/judge/refused-227/pragma-little.c, gcc 15.2 0, the queue's data/c429). gcc 15.2 answered the attribute's
controls 0 and sso-neither.c's argument with its error (data/c429/answers-amd64.txt). Building the order is after the tag. GNU's `copy
(EXPR)` was another (kernel-attrs-1226): on a type it brings the other type's `packed` and `aligned`, and the layout was the plain one. "the
attribute copy on a type or an object" is refused by name on a structure's, union's or enumeration's definition, a typedef, a member and an
object, whatever the expression has (test/c/judge/refused-227/copy-*.c; built as recommended, not ruled by the user); on a function it is read
as before (copy-function.c, the control). `_Pragma` was another
(`_Pragma ("pack (1)")` packed nothing): the main file's own is a form since after-tag 227 (§9.2), a macro's `pack` one refused
by name.

**A wide fabs and signbit are bit operations** (queue 840, after-tag 61). `__builtin_fabsl`, `fabsf128`, `fabsf64x` and the
decimal `fabsd32`, `fabsd64`, `fabsd128`, `fabsd64x` of a long double (x87's 80 bits, `q80`), `_Float128` or decimal operand
clear the operand's sign bit, and `__builtin_signbit` and `signbitl` of one read it, on every value as gcc's do (IEEE 754's
`abs`): fabs of -0 is +0, of a NaN with its sign set that NaN with its sign clear, its payload kept; signbit of a negative NaN
is 1. The builder holds the operand in a frame temporary (as before) and clears or reads the top bit of its sign byte there
(q80's byte 9, binary128's and a decimal's last), on every path that reaches the inline lowering: run time, a static's
initializer, eval and AOT alike. It was `x < 0 ? -x : x` and `x < 0 || (x == 0 && 1/x < 0)`, which kept -0's sign and a
negative NaN's and read a negative NaN's as 0. test/c/run/fabsl-sign.c checks it. A choice, built as recommended, **not
ruled**:

> **Q840-D1. Where a wide fabs clears the sign.** (a) In the builder, a byte of the operand's frame temporary (`st` and `ld`
> of `u8`, nodes every back end has); built. (b) A wide node of its own (`wabs`, crt's wide.ae and cf2g), its sign cleared in
> the limbs. **Recommendation: (a)**: no new node for the back ends to keep in step, no cirun rebuild; the cost is a store
> and a load of the operand, which held already paid.

**Inline assembly** (GNU, `asm`): `(c/asm "template")` for a basic `asm`; extended `asm` is
`(c/asm ^:volatile "template" :outputs [["=r" x]] :inputs [["r" y]] :clobbers ["memory"] :goto [:L])`,
each operand `[constraint expr]` or `[[name] constraint expr]` for a symbolic name. Read and printed;
out of eval and AOT (§14): musl's uses of it are natives in `crt` (the survey's §6.5).

**As built (kernel-demo K1, 2026-12-07; doc/C23-SURVEY.md, "As built: kernel-demo K1").** The converter writes this form
(CS76 (a)'s `(c/asm "TEXT")` before): the template a string literal's form (§8.4, its pieces concatenated), then one key a
section the statement writes, in order and empty or not (`asm("nop" :)` is `(c/asm "nop" :outputs [])`, extended asm, whose
`%` is an operand's; `asm("nop")` is `(c/asm "nop")`, basic asm), `:outputs` and `:inputs` operands `[constraint expr]` or
`[[name] constraint expr]` (`name` a symbol), `:clobbers` strings, `:goto` labels as keywords (as `goto`'s); the qualifiers are
the form's metadata, `^:volatile`, `^:inline`, `^:goto` (metadata cannot sit on the string). The `:lines` print writes GNU's
spellings, keywords in every mode: `__asm__ __volatile__ __inline__ goto ("template" : "=r" (x) : [y] "r" (y) : "memory" : L)`;
`asm`, `__asm` and `__volatile` are `:full`'s. A file-scope asm statement is the same form. An asm label on a declaration
(`int x asm("name")`) stays the declared name's `:c/asm-label`.

**The label is the symbol** (c-left-3-1223; before, ci ignored it and a call died "undefined function"). In ci's link a function or
an object with external linkage goes by its symbol: its asm label's when a declaration of the unit gives one (the first that does,
for the uses before it too, as gcc -O0's), else its name. So two C names of one symbol are one thing, in one unit or two; a library's
function is reached by its symbol under any name, and linked for it; a C name that is another's symbol is not that one; an `alias`
attribute and a file-scope asm name symbols; a program's own function of a library's name under another symbol leaves the library's in
place. A label reaches the unit's own `static` function or object as well, and a block's static object, which a declaration of the
unit then reads by the symbol (it was a segmentation fault). A function gcc expands in place at every level is its builtin still, the
label changing no call, only its address: `fabs`, `isnan`, `isinf`, `finite` and theirs of `float` and `long double`, `isdigit`, `isascii`,
`toascii` and `abs`' (`in-place-builtins`: gcc 15.2's answers over 112 functions, each under a label, at -O0; the GNU ones in GNU modes
alone, none under -fno-builtin). -O2 expands others (`floor`, `strlen`), which ci calls, as -O0. test/c/run/label-builtin.c. 
Not modelled: a register variable's label is its register's
(the asm forms'), and a label with a backslash in it is ignored. test/c/run/asm-label.c, test/c/judge/asm-label-units/.

## 8. Constants and literals

C's constants (6.4.4) and string literals (6.4.5) are Clojure literals with the same value; a constant
whose type is not its default is `(lit T v)` (CS7 (a)). The spelling a value does not keep is `:full`'s
(N1).

### 8.1 Integer constants

| C | form | type |
|---|---|---|
| `42`, `0x2A`, `052`, `0b101010`, `1'000` | `42`, `42`, `42`, `42`, `1000` | `int` |
| `2147483648`, `4294967295` | `2147483648`, `4294967295` | `long` (a decimal constant's list: `int`, `long`, `long long`) |
| `0x80000000`, `0xFFFFFFFF` | `(lit unsigned 2147483648)`, `(lit unsigned 4294967295)` | `unsigned` (a hexadecimal, octal or binary constant may be unsigned: 6.4.4.2's table) |
| `42u`, `42l`, `42ul`, `42ll`, `42ull` | `(lit unsigned 42)`, `(lit long 42)`, `(lit unsigned-long 42)`, `(lit long-long 42)`, `(lit unsigned-long-long 42)` | the suffix's, widened by the value as the table says |
| `0xFFFFFFFFFFFFFFFF` | `(lit unsigned-long 18446744073709551615N)` | `unsigned long` |
| `3wb`, `3uwb`, `255wb` | `(lit (bit-int 3) 3)`, `(lit (unsigned-bit-int 2) 3)`, `(lit (bit-int 9) 255)` | `_BitInt(N)`, N the smallest width that holds the value (and a sign bit for `wb`) |
| `-1`, `-2147483648` | `-1`, `-2147483648` | the unary minus of `1` (`int`) and of `2147483648` (`long`): `long` |
| `-0x80000000` | `(- (lit unsigned 2147483648))` | `unsigned` |

- **A bare integer** is a C integer constant whose type is the decimal unsuffixed rule's at its
  magnitude (`int`, `long`, `long long`); every other type is written by `lit`, the type the converter
  computed from the suffix, the radix and the value (lexical, so the reader's). A decimal constant beyond
  `long long` is gcc's `__int128` with a pedantic diagnostic: `(lit __int128 v)`.
- **Negative numbers** are the unary minus of the magnitude's constant (6.4.4.2 has no negative
  constants), so `-2147483648` is `long` as in C, and the type of `-0x80000000` needs its `lit`.
- The reader reads `0x2A`, `052` and `2r101010` as `42` (Clojure's radix syntax); the converter writes
  decimal (N1). BigInts (`N`) where the value exceeds a `long`.

A constant gcc's lexer rejects (CS291 (a)) is `(c/bad-lit T "spelling" "message")`: a binary-prefixed constant libcpp's
cpp_classify_number refuses (`0b`, `0B2`, `0B02`, `0b1.1`, `0B0p0`: an invalid suffix, digit or prefix) and a `u8` character
constant that is empty, multi-character, wider than a byte or with an escape out of range. The checker reports the message at its
line (the value is 0 of type T); the printer writes the spelling back. Since c-pp-dg-1224 also: every suffix no constant of its kind has
(`1w`, `1.0dff`, `0x1p0dd`; the constant had been read without it), an exponent without digits, a digit past the base, an empty character
constant of any prefix, an escape that is none (`\x` without a digit, an unfinished or surrogate `\u`, an empty or open `\x{`), a
character no unit of a `u` or `u8` constant holds, and string literals of two different prefixes side by side (the first's was taken). An
escape is asked where the constant is read: a macro never used, a skipped group and the operand of `#` may hold any. A named universal
character, `\N{...}`, is refused by name.

### 8.2 Character constants

| C | form | type and value |
|---|---|---|
| `'a'`, `'\n'`, `'\0'`, `'\x7f'` | `\a`, `\newline`, `\u0000`, `\u007F` | `int`, the character's code |
| `L'a'`, `L'é'`, `L'\x263A'` | `\a`, `\é`, `\☺` | `int` (`wchar_t` is `int` on the target, UTF-32): the code point; N1 for `L'a'` |
| `L'\xffffffff'`, `L'\x80000000'`, `'\200\0\0\0'` | `-1`, `(lit int -2147483648)`, the same | `int`: the value's 32 bits (queue 874); the least one needs its `lit`, for a bare `-2147483648` is `long` (§8.1), and prints as `L'\x80000000'` |
| `u8'a'` (C23) | `(lit unsigned-char \a)` | `unsigned char` (`char8_t`) |
| `u'é'`, `U'é'`, `U'😀'` | `(lit unsigned-short \é)`, `(lit unsigned \é)`, `(lit unsigned 128512)` | `char16_t` (`unsigned short`), `char32_t` (`unsigned`) |
| `'ab'`, `'é'` (two UTF-8 bytes), `'\377'`, `'\200'` | `24930`, `50089`, `-1`, `-128` | `int`: gcc's value for a multi-character or high-byte constant (6.4.4.5, implementation-defined: each byte as a `char`, signed, shifted in), N1 keeps the spelling |

- **A Clojure character in C context** is an `int` constant whose value is the character's code point.
  The printer spells it `'c'` (with C's escapes: `'\n'`, `'\0'`, `'\x7f'`) when the code is below 0x80,
  and `L'c'` otherwise (on the target `L'é'` is `int` 233, as `\é` is), so a character prints back to
  a constant of the same type and value.
- Characters outside the Basic Multilingual Plane are integers (`128512`), as are surrogates; `(lit T v)`
  with a character or an integer gives the prefixed constants' types.
- The converter writes a character where the source wrote a character constant whose value is its
  character's code; else the integer.

### 8.3 Floating constants

| C | form | type |
|---|---|---|
| `1.5`, `1e10`, `.5`, `0x1p-2`, `1'0.5` | `1.5`, `1.0E10`, `0.5`, `0.25`, `10.5` | `double` |
| `1.5f`, `0.1f` | `(lit float 1.5)`, `(lit float 0.1)` | `float` |
| `1.1L`, `1.10000000000000000001L` | `(lit long-double 1.1)`, `(lit long-double 1.10000000000000000001M)` | `long double` |
| `1.5dd`, `1.50dd` | `(lit _Decimal64 1.5M)`, `(lit _Decimal64 1.50M)` | `_Decimal64` (the scale is the quantum) |
| `2.0i`, `2.0fi` (GNU) | `(imaginary 2.0)`, `(lit (complex float) (imaginary 2.0))` | `(complex double)`, `(complex float)` |

- **A number denotes its exact decimal value** (a double: `Double/toString`'s, the shortest that reads
  back to it; a BigDecimal or a ratio: itself), and the C constant is that value **rounded once** to the
  constant's type (6.4.4.3, round to nearest on the target). So `(lit float 0.1)` is `0.1f`, not the
  double 0.1 rounded again. The converter writes, of the literals that round to the constant's value at
  its type, the shortest: a double when one does (always for `float` and `double`), else a BigDecimal
  with the digits needed, or a ratio for a hexadecimal constant whose decimal expansion is longer than
  80 characters (Go forms' rule). For `long double` "its type" is x87's (a 64-bit significand), the
  reference's and ci's (§12.5).
- **A wide type's constant expressions fold in its own format** (decided, queue 814, review 805's P3; carried as
  recommended, a non-author's review to follow). `+`, `-`, `*` and `/` whose evaluation type is `long double` or
  `_Float64x` (x87's extended format on x86-64: a 64-bit significand, exponents to ±16383) or `_Float128` (binary128), on
  operands that have exact values (a constant, a cast of one, a double or an integer converted, an earlier such result),
  fold to the exact result rounded once to that format, to nearest even at the smallest exponent too (subnormals), as gcc
  15.2 folds them (gcc/real.cc: the operation on a 160-bit significand with a sticky bit, then rounded to the mode's
  format; read at the tarball's pin) and as the program computes them at run time; the result
  keeps its exact value (the checker's `:ld`), which the builder emits. So `2.0L/3.0L` has the significand
  0xaaaaaaaaaaaaaaab (the double's 0xaaaaaaaaaaaaa800) and `1.0L + 0x1p-63L` is 1 + 2^-63 (the double's 1); the control
  test/c/run/ldfold-q80.c compares each folded constant, in a function and in a static initializer, with the same
  operation at run time. Until then such a constant was folded in double and rounded to the wide format after. An operand
  with no exact value, a division by zero, a zero result (its sign the double's) and a result past the format's range keep
  the double's folding (an infinity or a NaN there is the same). A constant conditional, `c ? a : b` and GNU's `a ?: b`,
  keeps its chosen arm's exact value, converted to the result's type as a cast converts it (review 814's M3: until then
  only the double, so `1 ? 2.0L/3.0L : 0.0L` was 0xaaaaaaaaaaaaa800 and `1 ? 0.1L : 0.2L` 0xccccccccccccd000). The rounding is to nearest whatever `<fenv.h>`'s mode, as
  gcc's folding without `-frounding-math`. This is x86-64's rule on every host; an arm64 C target, whose `long double` is
  binary128, would need the checker's `wide-formats` entry for it made binary128's (113 bits, as `_Float128`'s); none is
  made.
- **A constant whose place lies beyond every binary floating type's range** (c-float-huge-1224) is written `1E+5100` or `1E-5100`
  (the form's `1E+5100M`, in its type's `lit`): one of the literals that round to the constant's value at its type, as above, the
  same infinity or zero gcc 15.2 gives with its -Woverflow warning ("floating constant exceeds range", "floating constant truncated
  to zero") in each of them (`_Float128`'s largest place 2^16384, near 1.19e4932, its least denormal 2^-16494, near 6.5e-4966).
  The place is the mantissa's first nonzero digit's plus the exponent, read whole: a decimal place above 5100 or below -5100, a
  hexadecimal one above 2^16500 or below 2^-16600, so beyond the range with a margin (a place between the range's end and these
  bounds is kept as written). A zero mantissa whose exponent has more than 6 characters is 0.0 (`0x0p99999999999L`). Until then
  the reading built the power exactly or read the exponent into an int: `0x1p4294967297` and `0x0p99999999999L` threw
  (toIntExact), `0x1p-1000000000L` ran out of memory, `1e3000000000` threw in BigDecimal's reading, `0x1p100000` was a form of
  30,103 digits. The round trip: mode `:full` prints the constant as written, byte for byte; mode `:lines` prints `1E+5100L`,
  whose reading is the same form (level 1). A decimal floating type's constant is clamped by its own bounds: one whose place lies
  above 6200 or below -6250, beyond _Decimal128's range (its largest 9.99e6144, its least subnormal 1e-6176), is written `1E+6200`
  or `1E-6250`, the type's infinity or zero (`1e3000000000DD` had thrown in BigDecimal's reading), and a zero one whose exponent
  lies beyond those bounds `0E+6200` or `0E-6250` by the exponent's sign, a zero of the quantum's side; within them the constant
  and its quantum are kept. A decimal floating suffix on a hexadecimal constant, which C has not, is a `c/bad-lit` (§8.1; it had
  thrown in BigDecimal's reading, or been clamped). The row: test/c/float-huge-read.bash, the forms and the reprint of
  test/c/float-huge-read.c.
- An integral value keeps a decimal point or exponent (`1.0`, `16.0`), so its kind stays floating.
- C has no literal for an infinity or a NaN: `INFINITY` and `NAN` are calls of `__builtin_inff` and
  `__builtin_nanf("")` with their macro recorded (§9.4).
- Decimal floating constants keep their quantum as the BigDecimal's scale; their arithmetic is folded in
  their own format (§14's "Constant expressions of the wide types").

### 8.4 String literals

| C | form | type |
|---|---|---|
| `"abc"`, `"a" "b"`, `"a\0b"` | `"abc"`, `"ab"`, `"a\u0000b"` | `char[N]`, the UTF-8 bytes and a NUL |
| `"\xff\x00a"` (not UTF-8) | `(byte-string 0xff "\u0000a")` | `char[N]` |
| `u8"x"` | `(lit unsigned-char "x")` in C23; `"x"` before (a `char` array then, N1) | `unsigned char[N]` (`char8_t`) |
| `L"x"`, `u"x"`, `U"x"` | `(lit int "x")`, `(lit unsigned-short "x")`, `(lit unsigned "x")` | arrays of `wchar_t`, `char16_t`, `char32_t`: UTF-32, UTF-16, UTF-32 code units |
| `L"\xD800"` (a lone surrogate) | `(lit int (code-units 0xD800))` | |

- A Clojure string in C context is an array of `char` holding its characters' UTF-8 encoding and a
  terminating NUL (the reference's execution character set is UTF-8). It must not contain unpaired
  surrogates.
- `(byte-string part...)` is Go forms' form: each part a string (its UTF-8 bytes) or an integer 0-255,
  concatenated. The converter splits a literal into maximal valid UTF-8 runs and single invalid bytes.
- `(lit E s)` with a string gives a prefixed literal's element type `E`; `(code-units part...)` holds
  code units that a string cannot (each part a string or an integer).
- Adjacent literals are concatenated at read (6.4.5): one form. Mixing `L` with `u8` is rejected by the
  reference, as by the reader.

### 8.5 `true`, `false`, `nullptr`, predefined identifiers

| C | form | |
|---|---|---|
| `true`, `false` (C23 keywords) | `true`, `false` | `bool` constants 1 and 0 |
| `true`, `false` before C23 (`<stdbool.h>`'s macros) | `1`, `0` with the macro recorded (§9.4) | `int` |
| `nullptr` | `nil` | `nullptr_t` |
| `NULL` | `(conv (* void) 0)` (musl's `((void*)0)`) with the macro recorded | |
| `__func__` | `__func__` | the implicit `static const char __func__[]` (6.4.2.2): an object of its own in each function, never a literal's array (c-cures-3-1226, test/c/run/func-object.c) |

An object of type `nullptr_t` is null whatever bytes it holds (a union's other member, `memset`'s), as in gcc 15.2: every road reads it
for its effect alone and goes on with a null pointer (small-c2-1231; test/core/kernel/c2r-nullptr.c, the fault null-bytes).

From C23 on the three are keywords to the reader too (queue 874), so they mean the same out of the program's own macros
(`#define N nullptr`, `f(n, N)`), `#ifdef true` is false and `#undef true` does nothing; `#define true 5` replaces the keyword, as any.
In `#if`, `true` is 1, `false` and `nullptr` are 0. go-whim's cc, whose grammar the reader's is, has them as macros of its prelude for 1,
0 and `((void*)0)`; the tree dump alone still writes those, to be compared with cc's.

## 9. The preprocessing layer

C's translation phases 1-4 (5.1.1.2) are the reader's: phase 4's result is the program, which the forms
hold (CS5 (a)); what phases 1-4 consumed is the layer.

### 9.1 The configuration

The reader preprocesses as the reference does for the file's `:std` and `:args`:

- **Predefined macros**: the reference's (`gcc -std=STD -dM -E` on an empty file; `__STDC_VERSION__` is
  `202311L` for `:c23`, `__STDC_HOSTED__` 1, `__x86_64__`, `__linux__`, `__GNUC__` 15...), recorded as
  data per standard by `bin/repr-c host record` (C2), never asked at read time.
- **Include paths**: the reference's search list (`gcc -v -E`), recorded with the headers' contents'
  digests: `/usr/include/fortify`, `/usr/include` (musl 1.2.6's headers, Alpine's), gcc's
  `include` directory (CS32 discusses its place).
- **`__has_include`, `__has_embed`, `__has_c_attribute`, `__has_attribute`, `__has_builtin`**: answered
  as the reference answers (gcc 15.2 answers `__has_c_attribute(nodiscard)` 202311, clang 23 answers
  202003: the reference's numbers are the recorded ones). Their operand is read as gcc 15.2's libcpp reads it
  (gcc/c-family/c-lex.cc, through cpp_get_token): macro-expanded, one token at a time, for `__has_attribute`,
  `__has_c_attribute`, `__has_builtin`, `__has_feature` and `__has_extension` alike (PR63831, PR65238), and over several lines
  outside a directive (after-tags 443 and 444, shared with C++'s reader; C's answers moved toward gcc's: `#define C unused` /
  `__has_attribute(C)` is 1, was 0; `__has_c_attribute(ID(deprecated))` with a function-like `ID` is 202311, where the stream
  ended there with no error).
- **`__DATE__`, `__TIME__`, `__TIMESTAMP__`**: from one fixed epoch, the reference's runs recorded with
  the same `SOURCE_DATE_EPOCH` (CS43), so a read is reproducible.
- `__FILE__`, `__LINE__`, `__COUNTER__`, `__BASE_FILE__`, `__INCLUDE_LEVEL__`: as the text gives them.
- A file's last line that ends in a backslash: with a new-line after it the line is kept (gcc warns); without one the backslash is a
  stray token, `stray '\' in program` where it is read (gcc, g++ and clang; after-tag 247).
- `#error` (active) makes the read fail with its message; `#warning` (C23) is a read warning, recorded in
  the read's report.
- **What the text gets wrong is an error, in libcpp's words where it is one there** (c-front-silent-1224; the reading, a port of
  cc's, had gone on with a default): an unknown or malformed directive, an operator's missing operand, a macro's wrong number of
  arguments, a paste that makes no one token, an `#if` with anything after its expression, a call of what is no macro in it, a
  constant that is no pp-number's value (`08`, `1''0`). A definition with an error defines nothing; a `#line` or linemarker with
  a bad file name leaves the lines as they were; the error of a `_Pragma`'s text stands at the operator. What gcc only warns of is
  taken with gcc's value: `4 >> -1` in an `#if` is a shift the other way, `#line 99999999999` its low 32 bits. An argument is
  macro-expanded once a call, however many `__VA_OPT__` ask for it, in the order of their places, one within a `__VA_OPT__` that is left out too, and the
  variable ones last where only the `__VA_OPT__` asks for them (`__COUNTER__` tells, and an error in one is said; pp-cures-1228).
  In a string `#` makes, a blank at either end of the variable arguments is none (`F( ,a)`: `,a`), and one that a macro of nothing leaves within, at the end of a
  `__VA_OPT__`'s tokens too, is one; but no blank begins a `__VA_OPT__`'s tokens, and none ends them before a `##`; several `##` in a row are one, behind an empty argument as well.
  test/c/run/pp-answers.c, variadic-blanks.c; test/c/refused/pp-macros.c, pp-directives.c, pp-numbers.c.
- **The options** a file is read with: the allow-list (arbace.repr.c.host's `option-rules`, §12.3's "Every option is judged by an
  allow-list"), each family's last spelling, and one reading of them for every road, ci's, c2r's and cgo's alike (§12.3's "One
  reading of the options for every road", c-options-1224; the table of what each option does there too).

- **`-include FILE`** (kpp-1226; built as recommended, not ruled): read before the main file as a quoted `#include`, each in its order,
  looked for from the working directory. In the forms it is the unit's first, `(c/include "\"FILE\"" :unit U :forced true)`, its
  declarations its header unit's (§4.3) as any header's; the print leaves it out, since `c/file`'s `:args` name the option, which reads
  it again. test/c/options/forced-include.c, by ci, c2r and cgo (rows.tsv, roads.tsv) and its forms and reprint (test/c/float-huge-read.bash). `-imacros` stays refused.
- **`__FILE__` in a header** (kpp-1226) is the name libcpp makes: the directory as the option or the including file's own name writes it, a slash when
  it ends in none, and the header's name as the `#include` writes it, nothing shortened (`-I./inc` with `<a//b.h>`: `./inc/a//b.h`; the Linux kernel's
  trace headers are included so). A file is still known by its shortest name (the forms' paths, `#pragma once`, the messages). Before, `__FILE__` had that one. An `-include`
  file's directory is `./` where the working directory has it (`-include pre.h`: `./pre.h`, and `./q.h` for the `"q.h"` it includes; pp-cures-1228).
  A header found in a system directory (`-isystem`, `-idirafter`, the compiler's own, and beside a header that is a system header itself) has its file's
  own absolute name, the `..` and the links gone, where that is shorter (libcpp's `maybe_shorter_path`; pp-file-1228): g++'s <bit> is
  `/usr/include/c++/15.2.0/bit`. Not so one of an `-I` directory, whoever includes it, nor one an absolute name entered, nor any under
  `-fno-canonical-system-headers` (C's table of options has it; C++'s refuses it). gcc has the same name in its line markers, `-M`'s and `-H`'s lists and its
  messages. Texts test/repr/c/pp-answers/stamps and stamps-as-written, mutant `system-as-written`.
  Fixture test/repr/c/pp-units/src/c.c, mutant `file-cleaned`. A `#line` that gives a header its own shortest name again is not told apart.
- **A header's name between `<` and `>`** (pp-cures-1228; confirmed as built with the rest, the user, 2026-12-28 20:31 UTC) is one token, taken as it is written, after
  `#include`, `#include_next`, `#import` and `#embed`, and after the `(` of `__has_include`, `__has_include_next` and `__has_embed` in an `#if` or
  `#elif`: no macro is expanded in it and `//` begins no comment (`__has_include(<linux/x.h>)`, where `linux` is a macro of the GNU standards). So too
  where a macro's name gave the operator. In a macro's argument, or in a replacement list, the `<`, the words and the `>` are tokens as any other.
  Held to gcc's answers, as the rules after it, by test/repr/c/pp_answers_test.ae with a fault for each.
- **An `#include` among a call's arguments** is an error, as gcc's (pp-cures-1228): the header's end ends the arguments, "unterminated argument list
  invoking macro", whatever it holds, a `#define` alone or nothing; the macro's name stays, and the text goes on after the header. Before, the
  arguments were read on. Every other directive may stand there.
- **A header's name that macros make** has the blanks its tokens have in the text or in a replacement list, the one behind the `<` too, as gcc's
  (pp-cures-1228): `#define A <` and `#include A stdio.h>` name ` stdio.h`, which no directory has. A blank before a macro's name, before a parameter or
  before the `>` is none of the name. Behind a macro of nothing the name is read all the same (`#include EMPTY "a.h"`).
- **Smaller rules** (pp-cures-1228): a `#line`'s file name is a string whose escapes are read, up to a null character, and `__FILE__` writes a new-line in
  it `\n`; `pop_macro` gives back that a builtin macro was undefined, or was not; `_Pragma` is a defined name; `#` writes a raw string's new-line `\n`; a
  digit separator joins a line spliced behind it; C89, C94 and gnu89 read `\u00e9b` as a stray backslash and the name `u00e9b`. gcc macro-expands
  `#pragma message` and `#pragma redefine_extname`, which this reader doesn't: the converter takes the main file's pragmas as they are written. What else differs from gcc is in doc/core/LIMITS.md §2.
- **A `..` in a header's name or a directory's** is answered by the file system, as gcc's (pp-cures-1228): `no/../a.h` is no file where there is no
  directory `no`, and `l/../a.h`, where `l` is a link, lies beside what `l` leads to. `join` takes a `..` off with the word before it only where that is
  a directory and no link; the name `__FILE__` gives is the one written, as before. A name in the sysroot's tree is
  taken as text, for g++'s recorded directories pass through its own (`/usr/lib/gcc/TARGET/15.2.0/../../../../include/c++/15.2.0`), which the tree hasn't. Two `-I` names of one directory are one, a link's too.
- **`#include_next` and `__has_include_next`** go on behind the place where their file was found, in one chain: the `-iquote` directories, the `-I`
  ones, the system's (pp-cures-1228). A header found beside its includer was found before the chain, so they begin at its head, though the header's
  directory is in it too. In the main file and in one an absolute name entered they are `#include` and `__has_include`.
- **`__LINE__` in a call's arguments** that stand on the lines after the macro's name (pp-line-1227) is its own line, `F(` NEWLINE `__LINE__)`,
  unless an object-like macro in the text began the call, `#define ALIAS F` and `ALIAS(` NEWLINE `__LINE__)`: then it is the line of the name
  `ALIAS`, for every `__LINE__` of the arguments, in a macro or a call of theirs too, and in those of a further call its expansion begins. An
  alias inside another call's arguments changes nothing, nor one that a function-like macro's expansion gives. A name in the text that began the call
  and is no macro any more when the arguments have been read, an `#undef` among them, gives its line as an alias does; one defined again there does not
  (pp-cures-1228, the text sign of test/repr/c/pp-answers). A directive's own lines, joined by
  splices, are read by the same rule. The standard leaves it open; gcc 15.2.0 does so, in C, C++ and assembler sources. Before, each had
  its own line. Held to gcc's answers by test/repr/c/pp_line_test.ae with a mutant, `line-alias`; 3,232 calls, most of them generated, were compared
  by hand, without a difference.
- **A build's units in one process** (kpp-1226; `bin/repr-c pp-units [--jobs N] LIST`): each unit preprocessed as its compiler was given
  it, in the compiler's directory and with its options, and written one token a line, a pragma `#pragma TEXT` where it was met: what
  `gcc -E` has, its line markers apart, and without the pragmas libcpp executes itself (`once`, `push_macro`, `pop_macro`, `GCC poison`,
  `system_header`, `dependency`, `warning`, `error`).
  - What the units share, on the caller's word that no file changes while they are read (`arbace.repr.c.pp/*stable*`; not ruled): a header's
    parsed lines; a `#define`'s macro, one object for every unit read with the same options; and a text line's expansion, taken again
    when every name it could meet, through the replacement lists and the pasted names, is the same macro object or none as before. A line
    whose expansion read on into the next, asked for its place or the count, met a pragma or gave a message is expanded each time. The
    tokens are the same as without sharing: test/repr/c/pp_units_test.ae, with a mutant for each of the two memos.
- **A build's units read and printed back in one process** (kread3-1227; `bin/repr-c reprint --units [OPTION...] -o DIR`): a line of the standard
  input is NAME, the compiler's directory, the file and its options, tab-separated; `reprint`'s row for it is written before the next line is read,
  so that a caller can make a text of megabytes just before and remove it just after. The files are taken as not changing meanwhile
  (`*stable*`). A line that names no unit is a row `error` and fails the run; so does a run of no line. Held by test/repr/c/pp_units_test.ae.
- **An assembler source** (klink-1226): a file named `.S`, which gcc reads as `assembler-with-cpp`. `__ASSEMBLER__` is defined and
  `__STDC_VERSION__` isn't, whatever the `-std`; `$` is in no identifier; a `#` line that is no directive is text; a `#` before no parameter
  and a `##` that makes no token are no errors. `bin/repr-c pp --text` and `pp-units` write its text, a line a line, for the assembler's
  statements end there; a line that isn't the next of its file has a linemarker before it. The spaces are `gcc -E`'s: one that the source
  has, and one between two tokens an expansion or a `##` brings together that would read as another; anywhere else a space more would part an argument
  of an assembler's macro. `-m16` and `-m32`, refused for C, are taken where gcc's macros for all the machine options together are recorded.
  `bin/lib/kernel-link` assembles such units again from a build's recorded commands (`arbace.asm.gccas`). Held to gcc's lines by
  test/repr/c/pp_asm_test.ae, every pair of 48 tokens and every operand of a `##` in it, and by two mutants. A linker's script made from a
  `.lds.S` is read the same way.

### 9.2 Directives as forms

A directive of the main file (or of a header, in its unit) that stands **between two items** (top-level
declarations, members, enumerators, parameters, statements of a body, initializer elements, arguments
of a call) is a form there:

| C (6.10) | form |
|---|---|
| `#include <stdio.h>`, `#include "x.h"`, `#include HDR` | `(c/include "<stdio.h>" :unit U)`, `(c/include "\"x.h\"" :unit U)`, `(c/include "<stdio.h>" :unit U :c/text "#include HDR")` |
| `#define N 10` | `(c/define N "10")` |
| `#define MAX(a, b) ((a) > (b) ? (a) : (b))` | `(c/define MAX [a b] "((a) > (b) ? (a) : (b))")` |
| `#define F(a, ...) f(a __VA_OPT__(,) __VA_ARGS__)`, GNU's `#define G(a, rest...) ...` | `(c/define F [a &] "...")`, `(c/define G [a & rest] "...")` |
| `#define g\u00e9(\u00e9) 1`: a name spelled with a universal character name | `(c/define "g\\u00e9" ["\\u00e9"] "1")`, the name a string: a symbol cannot hold the backslash |
| `#define true 5`: a name the Clojure reader takes for a value (`nil`, `true`, `false`) | `(c/define "true" "5")`, a string too (c-reds-1230) |
| `#undef N` | `(c/undef N)` |
| `#if X > 1`, `#ifdef X`, `#elifdef Y`, `#else`, `#endif` (and the rest of the conditional family) | `(c/directive "#if X > 1")`, ...: the line's text after the `#`'s white space is normalized to one space |
| `#pragma pack(1)`, `_Pragma("pack(1)")` | `(c/pragma "pack(1)")`, `^:c/operator (c/pragma "pack(1)")` |
| `#line 10 "x.c"` | `(c/directive "#line 10 \"x.c\"")`; positions stay the file's raw ones (§10.3) |
| `#error "x"`, `#warning "x"` in an inactive group | text of the group (§9.4) |
| `#ident`, `#sccs`, `#assert`, `#unassert` (GNU), a null directive `#` | `(c/directive "...")` |

- The replacement list is its tokens' text with single spaces (6.10.4.1 compares replacement lists so);
  `:full` keeps its spacing.
- `(c/pragma ...)` is read by the checker for the pragmas that change the program: `pack` (layout),
  `STDC FP_CONTRACT`, `STDC FENV_ACCESS`, `STDC CX_LIMITED_RANGE`, GCC's `weak`, `redefine_extname`,
  `visibility`; the others (`once`, `GCC diagnostic`, `GCC optimize`) are the layer's only.
- The `_Pragma` operator (after-tag 227): one written in the main file, which the preprocessor executed, is placed by the offset
  of its `(` as a `#pragma` line is, between items or a body's statements, its text the destringized pragma's tokens with single
  spaces; the print writes it back as `_Pragma ("TEXT")`, `\` and `"` escaped again. One a macro's expansion made is placed at the
  invocation the same way when no token of the tree came of it (c-left-3-1223: `#define P _Pragma("...")`, `P`; before, it left no
  form); a line's several are executed, and stand, in their order (`_Pragma("pack(push, 1)") _Pragma("pack(2)")`, which cc's
  preprocessor ran backwards). A `push_macro` or `pop_macro` is seen by the rest of its own line (c-left-3-1223; before, only by the
  next, so `_Pragma("pop_macro(\"X\")") int x = X;` read the old X in silence): it is executed where the text or a replacement list has
  it, and in a macro's argument after the argument is expanded, as gcc's (test/c/judge/pragma-operator/inline.c). One among the arguments of an invocation that gave tokens is that invocation's text's alone (it was
  printed twice). One the forms hold no place for (its macro gives a declaration's or a statement's tokens too, all of which stand
  at the invocation; one inside a declaration or an expression) leaves no form, as before, but a `pack` one is refused by name (class `:pragma-operator`): it would lay out the records after it silently unpacked;
  so are `weak`, `redefine_extname` and `scalar_storage_order` big-endian, which the checker refuses where it sees them (c-silent-2-1223). A header's
  `_Pragma` is its unit's, by the token stream (CS299 (a)), as its `#pragma` lines. test/c/judge/pragma-operator/.
- A statement-level `c/pragma` (a main-file `#pragma` inside a body, placed by its offset) changes the checker's state from there
  on, as gcc's pragmas, which are tokens, do (CS290 (a)): `#pragma pack` inside a function lays out the records after it. In ci's read one among a
  structure's or a union's members is a `c/pragma` form in its member vector (c-silent-3-1223; dropped before; the print's read still leaves it out). In ci's
  read (`*include-inside*`), the pragmas of a re-entered main file (`MAIN#again`, whose offsets do not tell its copies apart) are
  placed by the token stream instead: the preprocessor hands each to the parser with the next token, and the body's items get a
  `c/pragma` before the item that token starts.
- **In an initializer list or an enumerator list** (CS329 (a)) a directive between two elements, or before the first or after
  the last, is an element of the list's forms: of `(init ...)` (and of a compound literal's elements), of an `(enum tag [...])`'s
  vector. An `#include` there (quickjs's `#define DEF(id, size) { #id, size },` `#include "libregexp-opcode.h"` `#undef DEF`
  inside a table) is `(c/include "\"x.h\"" :unit U)`, and the elements its file brought in are the directive's, as a body's
  `#include` keeps its statements (U holds none of them): the print writes the `#include` and the reread expands it again.
  Each directive on a line of its own; the main file's commas around it, which the print must write and a header's elements
  may bring themselves, are its metadata: `:c/comma-before` (a comma between the element before it and it) and `:c/comma-after`
  (a comma between it and what follows):

  ```clojure
  (c/typedef Op (enum [(c/define DEF [id size] "OP_ ## id,") (c/include "\"tbl.h\"" :unit c.h.e3b0c44298fc1c14) (c/undef DEF) OP_COUNT]))
  (c/var ^{:tag (array int)} sizes (init 7 ^:c/comma-before (c/define DEF [id size] "size") (c/include "\"one.h\"" :unit c.h.e3b0c44298fc1c14)
                                         ^:c/comma-after (c/undef DEF) 9))   ; { 7,  #define ... #include "one.h" #undef DEF , 9 }
  ```

  An `#embed` is the elements it expands to (§9.3), not one of these. The checker reads the elements alone (it drops these
  forms, `arbace.c.check/strip-list-directives`); ci's read (`*include-inside*`) places none and keeps the included elements.
- A directive that does not fall between two items (inside an expression, between a declaration's
  specifiers) is `:full`'s only; the `:lines` print gives the active configuration (N6).
- **Eval and AOT ignore** `c/define`, `c/undef`, `c/directive`; `c/include` enters its unit (§4.3); the
  checker reads `c/pragma` as above.

### 9.3 `#embed`

`#embed` (6.10.4) expands to a comma-separated list of integer constants; in the forms it is one
element of the initializer list where it stands, holding its bytes:

```clojure
(init (c/embed "#embed \"data.bin\"" (byte-string "AB" 1)))
(init (c/embed "#embed \"data.bin\" limit(2) prefix(0,) suffix(,9)" :prefix [0] (byte-string "AB") :suffix [9]))
```

Its elements are the bytes as `int` constants (unsigned values 0-255), in order; `:prefix`, `:suffix`
and `:if-empty` hold those parameters' tokens as forms. A consumer splices them. The resource is read at
read time (the reference's search, `__has_embed` the same) and its bytes are in the forms: eval never
reads the resource.

### 9.4 Macro invocations

- An invocation whose expansion is **one whole node** of the program (its first and last tokens the
  node's, nothing else in the node) carries it on that node: `^{:c/macro "MAX(x, 3)"}` on a list or
  symbol; for a literal, which cannot carry metadata, the parent's `:c/amacro {index "text"}`
  (`^{:c/amacro {1 "LIMIT"}} (< i 10)` for `i < LIMIT`). The text is the invocation's tokens with single
  spaces (`:full` keeps the spacing). The `:lines` print writes the invocation in place of the node
  (cemit's recovery): the macro is defined where the print is compiled, by a `c/define` or a header.
- CS82 (b) (2026-11-18): a concatenated string literal whose pieces are each one invocation's, one after
  another (`k(#) k(#undef k) k(x)`, `BOX_24 BOX_24`), carries their texts joined by a space; a piece no
  invocation made leaves the literal expanded. A statement one invocation made but for the `;` written
  after it (`NEEDBITS(16);`, a do-while macro) carries `:c/macro-stmt "NEEDBITS(16);"`. An extended or
  basic `asm`'s text stays the expansion's (ci parses its operands); an invocation inside it after its
  first token is the `:lines` print's, `^{:c/asm-text "..."}` on the `c/asm`. A callee named as a
  function-like macro of the main file defined where it stands (a name an expansion hid from the macro)
  is `^{:c/paren true}`, printed `(square)(2)`, which no macro takes.
- Queue 371 (2026-11-18): an invocation whose arguments hold directive lines (`ARR({1,` / `#ifdef X` /
  `2,` / `#endif` / `3})`, gcc's directives inside a macro's arguments) keeps each of them on a line of its
  own in its text, as the source has it (`"ARR({1,\n#ifdef X\n2,\n#endif\n3})"`), so the print reads back;
  the directives inside it are the invocation's, never placed between items or elements (§9.2), and are
  left out with it when the invocation is printed expanded. An invocation whose directives do not make
  whole conditional families (an `#if` inside it whose `#else` or `#endif` comes after it) is printed
  expanded. Queue 378 (item 2): an executed directive inside such an invocation that is not a conditional
  family's line (`#define`, `#undef`, `#pragma`) and that no invocation printed as its text holds refuses the
  file (`:macro-directive`; its known class `:converter-gap`): the expansion would leave it out, and moving it
  before the expansion is not exact (an invocation before it in the item, printed as its text, would read it).
  ci's read keeps it.
- An invocation **inside** a node (`#define BEGIN {`, `#define ARGS a, b`), or nested so that its
  expansion is part of a node, is `:full`'s only: `:lines` prints the expansion (N6).
- The macros of a header (`EOF`, `errno`, `assert`, `va_arg`) are recovered the same way; `errno` is
  `^{:c/macro "errno"} @(__errno_location)`.
- `#` and `##` leave no trace beyond the invocation's text: the forms hold their result.
- Where C23 6.10.5.5 leaves open whether a name is replaced again, gcc's answer is taken (c-pp-context-1224, 2026-12-24; cc's hide sets
  before): a macro is off while its own expansion is read, an argument's expansion included, and on again with the first token read past
  it. A name met while its macro is off stays a name for good; one made by `##` is a new one. So `f(2)(9)` of `#define f(a) a*g` and
  `#define g(a) f(a)` is `2*9*g`, and the idioms that repeat a macro (`__VA_OPT__` with a deferred name, `EVAL (REPEAT ...)`) are
  replaced. The look for a function-like macro's `(` passes new-lines, but no directive and no end of an included file: the name before
  one is no invocation. Such a callee is printed parenthesized, as CS82 (b)'s: `(W)(4)`, and `(G)(4)`, `(H (1))(4)` where another
  macro's invocation gave the name, for the print has the directive elsewhere or not at all. The same reader reads C++'s sources
  (arbace.repr.cpp), and its converter writes `W` so too, `G` where the text loses a conditional line. The
  preprocessor says which names these are (its `:kept`), wherever the macro was defined; a name painted in a header's macro too. A
  callee whose last name is one is parenthesized whole, `(a.op)(4)`, `(p->op)(4)`, C++'s `(n::f)(4)`; so is a function's name where it is
  declared, `int (W)(int x)` (`^:c/paren-name` on the name). Where the forms have no place for it (an attribute's name, a keyword that is
  a macro), C's read is refused by name (class `:kept-macro-name`), and C++'s declaration or statement is its text, `(T)` in it.

### 9.5 Errors

A file the reference rejects is a read error carrying the reference's message where a corpus judges
messages (gcc's `dg-error` tests, C7), as GP6 made gc's errors the Go read's. The port's own messages are
cc's (the oracle's) where cc gives one, and the error tests are judged by line and kind (error or not),
not by text, as goi's errorcheck (the survey's §5.5).

A broken program's read ends (endless-enum, 2026-12-25): an `enum` just before the end of the text (what is left of `enum e;` after a
header not found) is taken by the error it gives, where cc leaves it and reads it for ever; and a parse that gives 100,000 errors with
no token taken between them stops (`parse/*max-stuck*`), the errors before it the read's errors and no `panic:` (cc's one other loop: the
qualifiers of a pointer or an array at the end of the text; the tree check still compares its panic with cc's). c.judge-test
`broken-programs-end` cuts every construct of C after each of its tokens.

### 9.6 Assembler sources (c-tails, 2026-11-22)

A main file named `.S` is an assembler source that gcc preprocesses as `assembler-with-cpp` (libcpp's `CLK_ASM`) and
assembles: no C translation unit. Its forms are the preprocessing layer's alone: its directives as §9.2's forms
(`c/define` and `c/undef` as a C unit's, the others `c/directive` with their text normalized; a backslash-continued
directive one line, its comments dropped) and the assembler text between them as `(c/asm-text "TEXT")`, the lines as
written with their new-lines (a line whose `#` begins no directive name is text, as `CLK_ASM` reads it: `# comment`,
`# 33`). `c/file` carries `:lang :asm`. Mode `:lines` prints the directives and the texts in order; mode `:full` keeps
each form's lines as `:c/text`, the original byte for byte. Eval and AOT have nothing to run: the preprocessed text is
the assembler's. The round trip and `bin/repr-c read` read a `.S` so; the checker's reads (ci, the dg and annotation
checks) and the token and tree checks read it as C text, as before (the token check preprocesses it in `CLK_ASM`'s way).

```clojure
(c/file "12.S" :std :c99 :lang :asm)
(c/define SRC [& y] "9999: y; .section __ex_table, \"a\"; .long 9999b, 6001f ;")
(c/asm-text "\n    SRC(1: movw (%esi), %bx)\n6001:\n")
```

## 10. Positions, comments and mode `:full`

### 10.1 Mode `:lines` (the default)

As Go forms' §10.1, with less to keep: gcc's object code at `-O0` without `-g` depends on no position.

- **The forms file has the C file's lines**: each form that begins a C line is written on that line of
  the `.ae` file; the `in-ns` and `c/file` forms share the first line. A C line with several forms keeps
  them on one line; a form whose line would be taken is written after it with an explicit `:line`.
- The reader attaches `:line` to every list; a symbol or vector that begins a C line gets `^{:line n}`
  written. Literals that begin a line carry nothing (no consumer needs their lines: C's diagnostics and
  ci's reports cite the enclosing form's).
- A function's closing brace's line is `:c/end` on `c/defn`, for ci's reports of a function's end.
- Header units are laid out on their header's lines likewise.
- **What `:lines` does not keep**: columns, and lines of literals not at a line's start.

### 10.2 Mode `:full`

Every byte of the main file is in exactly one place of the forms or the layer, so the printer gives it
back byte for byte (level 2):

- **Node positions**: every list and symbol carries `:c/pos`, `[line column]` of its first token, and
  the positions of the tokens a form absorbs (`:lparen`, `:rparen`, `:lbrace`, `:rbrace`, `:semi`,
  `:colon`, `:op` for an operator, `:ops` for a chain's inner operators); literals' positions are in the
  parent's `:c/apos {index [line column]}`. Columns count bytes from 1.
- **Spellings**: `:c/text` on a form or `:c/atext {index "text"}` on a literal's parent where the value
  or the canonical words do not give the source's tokens: literal spellings (N1), specifier words and
  order (N2), a UCN in an identifier, a trigraph (before C23), a line splice inside a token.
- **The file-level layer** on `c/file`: `:c/comments [[line col "text"] ...]` (every comment, as the
  source spells it), `:c/space [[line col "ws"] ...]` (the white space before each token where it is not
  exactly one space: newlines with the indentation after them, tabs, several spaces; keyed by the token
  it precedes), `:c/splices [[line col] ...]` (backslash
  newlines outside tokens), `:c/tail` (what follows the last token), the semicolons and commas the forms
  do not imply (`:c/semis`, `:c/trails`).
- **The preprocessing layer**: each directive form's `:c/text` (the directive line as written, its
  white space and comments); the inactive groups' text on the conditional directive form that opens
  them (`:c/inactive "..."`); the text of every invocation (`:c/macro` with its spacing, and for an
  invocation that is not a whole node `:c/invocations [[line col "text"] ...]` on `c/file`, which the
  printer writes in place of the expansion's tokens).
- **Grouping**: `^:c/grouped` declarators (§6.7) print joined; a K&R definition's declaration list,
  an empty declaration, a null statement and the braces of a bare substatement are positions of their
  tokens.

The exact encoding of these runs is C3b's to settle with the round trip over the corpora, as repr/go's
`:full` got its "As built" (doc/go/SPEC.md §10.2); the rule it must keep is the first sentence above.

**As built (C3b, 2026-10-29; doc/C23-SURVEY.md, "As built: C3b").** `:full` keeps the text per top-level item: each
top-level form's `:c/text` is the main file's bytes from its first token to the next item's, and `c/file`'s `:c/head`
the bytes before the first; the printer writes them in order (a form without `:c/text`, written or changed by hand, as
`:lines` prints it). The finer encoding above (per token) is CS70's. C3b also departs from §3.2's N4 (`^:c/bare`, CS71),
§5.6's keys (CS72), §4.3's units (CS74), §9.3 (CS75) and §7.9's asm (CS76), each a proposal of the survey.

### 10.3 Line directives

`#line` is a directive form (§9.2); positions in the forms are the file's raw positions (as Go forms'
§10.3), so the printed directive adjusts them again in the reference.

The checker's diagnostics name the presumed line, gcc's (item 406, 2026-12-22): the read carries `:line-map`
(`arbace.repr.c/line-map`, `[[RAW N] ...]`: from the main file's raw line RAW on, its lines are N, N+1, ...). Since item 414 it
has one source, the preprocessor's own numbering, which also gives `__LINE__` and `__FILE__` and the preprocessor's positions:
the preprocessor numbers the lines after each `#line` and GNU linemarker it *executes* and records the number on the directive's
layer entry (`:next`, the offset of the line after it; `:presumed`, that line's number), which `line-map` reads. `#line`
is libcpp's do_line: its operands macro-replaced (6.10.4p5: `#line L`, L any macro, a header's, a function-like one's or a `-D`'s
too; `#line __LINE__`, the directive's own presumed line: `#line L` with L 900, then `#line __LINE__`, number the lines 900 and
901, gcc's and clang's answers, data/c406), a digit sequence (C23's digit separators dropped) and at most a string literal.
A linemarker `# N "FILE" FLAGS...` is do_linemarker's (no macro replaced). The line numbered is the one after the directive's
end, past a block comment or a splice that spans its new-line (gcc's count; clang numbers from the `#line`'s first line, one
more after such a comment). A directive of an inactive group numbers nothing (6.10.1p6; data/c406's pp-line-inactive.c: `__LINE__`
6 after `#if 0`'s `#line 700`, 701 before item 414), and one ci's read places no form for (between an initializer's elements,
inside an expression) numbers the lines all the same. cc numbers every `#line` of a digit sequence as it parses the file, an
inactive group's too, and reads no linemarker: the port still does so at parse time for a `#line` outside every conditional
group whose operands are a digit sequence and at most a string literal (the same for every execution, so the parse's errors after
it are presumed too), and numbers the rest when it executes them; a file with such a directive is parsed for each unit (its
own positions), not shared (pp.ae's file-cache). A file entered twice in a unit keeps one numbering (one CFile, the last execution's
at a directive). `arbace.c.check`'s errors of the main file and its lexical pedwarns (`arbace.repr.c.pedantic`'s notes, in the
read's errors too) apply it; the forms' `:line`, the `__extension__` lines and the annotations' lines stay raw; the builder's
`__builtin_LINE` applies it to a main-file call (§7.9, item 415). Not read: a header's own `#line` (a header's errors are `FILE:LINE`, raw). C++'s read (repr/cpp) shares the
preprocessor and its numbering. In the checker's `-pedantic-errors` mode each linemarker the main file executes is also
libcpp's pedwarn at its own line, "style of line directive is a GCC extension" (item 416, gcc's and clang's answers data/c406;
`arbace.repr.c`'s linemarker-notes, among the lexical notes; clang says "this style of line directive is a GNU extension",
recorded, not followed). **Ruled as built** by the user, 2026-12-22: the new message takes gcc's words, since the checker had none; the
'0o' pedwarn keeps the checker's "'0o' prefixed constants are a C2Y feature" where gcc 15.2 adds "or GCC extension" (its line
agrees), as dg-wording.edn's rule keeps the checker's wording. c.judge-test `line-directive-presumed`
(test/c/judge/line-directive/'s rows).
**Ruled as built** by the user, 2026-12-22: a main-file diagnostic stays `LINE: message` when a `#line` names another file (gcc writes
`FILE:LINE:`), the form every judge of ci's reads as the main file's.

An error in a header is `FILE:LINE: message`, the file where the text stands (error-place, 2026-12-25, built as recommended, not ruled by
the user), though a header that a header includes is folded into the unit of the main file's `#include` (§4.3: the main file's form holds one
unit; the print, the unit's name and the round trip rest on it). ci's read (`*include-inside*`) gives a unit `:form-pos`, each form's
`[FILE LINE]` beside `:form-sys`, and the read `:places`, an identity map from a form's parts to their lines where they stand on another line
than the form: beside the forms and never in them, so the forms, their metadata and the units' names are the text levels' to the byte. The
lines are raw, those of the first token, a macro's at its invocation; the checker asks them for `__extension__` too. Not so placed: the text
of another file inside a declaration (a table's `#include` between its elements), which keeps the declaration's file and line. The text
levels' reads and a unit read back from `.ae` keep neither, and their errors name the unit's header as before. c.judge-test `error-place`.

A raw string literal (gnu99's and later GNU modes') is read as the file's characters, but a CRLF line end in it is one new-line,
as libcpp and clang read the file (after-tag 267; arbace.repr.c.lex's `raw-string`, C++'s too): its value, its length and the
print hold no `\r` of a line end. Its lines are no directives, and a `c/define`'s text holds one whole.

### 10.4 Comments

`:lines` writes every comment as a `;` comment of the forms text at its C line (`;;` on a line of its
own, `;` at a line's end, each line of a block comment on its line); they are lost on reading. C has no
doc comments: no comment becomes a doc string. `:full` keeps them as data (§10.2).

## 11. What the converter writes, what is derived

### 11.1 Written by the converter

| what | why it is the reader's |
|---|---|
| declaration against expression, cast against parenthesized expression, `sizeof(T)` against `sizeof(e)`, a type against an expression in `typeof`, `_Generic`, `_Alignas` | C's grammar decides them by the typedef names in scope (6.7.8); the parse's decision is the forms' structure |
| which name is a typedef in a type position | the same |
| literal types (`lit`) | lexical: the suffix, the radix and the value (6.4.4) |
| parentheses, macro invocations, directives, attributes | the text |
| `:std`, `:args`, `:host` | the read's configuration |
| `^:c/kr`, `^:c/implicit-int`, `^:c/grouped`, `c/group` | the declaration's shape |
| positions, comments, spellings (`:full`) | the text |

**The classifications of a wide operand** (c-byval-1222; test/c/judge/long-double-class-run.c, 117 rows of gcc 15.2's values and flags):
`__builtin_isunordered`, `__builtin_isnormal`, `__builtin_isinf_sign` and `__builtin_fpclassify` of a `long double`, `_Float128` or decimal
operand compare it in its own format, ordered comparisons only once it compares equal to itself, so nothing is raised for a quiet NaN,
an overflow or an inexact value. ci's natives read a `double`: isunordered raised the conversion's exceptions, and the other three, whose
argument was not converted, answered as for 0 (`fpclassify (1.0L / 3)` FP_ZERO). fpclassify evaluates only the class it answers. x87's
denormal-operand flag (0x02, not in FE_ALL_EXCEPT) is not modelled.
A `float` and a `_Float16` are asked for by their own least normal number too (c-cures-2-1226, test/c/run/builtin-float-family.c): the
native's double holds a subnormal one as a normal number, so isnormal was 1 and fpclassify FP_NORMAL, where gcc says 0 and FP_SUBNORMAL.
So too a call that binds to one of those natives by a declaration of the unit's own (x87-inf-1224): an asm label naming it, the way
arbace.cpp.lower declares clang's call of a builtin it does not know (torture-execute/pr39228.c's IR, `call i32 (x86_fp80, ...)
@__builtin_isinfl`, lowered as `unsigned g(...) __asm__("__builtin_isinfl")`). An operand it classifies passed wide (a `long double`,
`_Float128` or decimal through `...`, which keeps it as it is, or as a parameter of that type) is classified inline at the type it is
passed at, as the builtin called directly classifies it: isnan, isinf, isinf_sign, isfinite, isnormal, signbit, fpclassify and
isunordered, and the spellings the table holds as their generic native (isnanf and isnanl, isinff and isinfl, finite, finitef and
finitel, signbitf and signbitl: each answers of the value as passed, not converted to its own type). The native read the double a wide
argument does not have, 0.0: isinfl of x87's infinity 0, finitel of a NaN 1 (test/c/run/builtin-classify-native.c, each call against
the direct builtin's answer over nine values of each wide type; gcc links no `__builtin_` symbol, so its reference is the program's
`-DDIRECT_ONLY` build, the direct calls alone). The direct emission does the same for an x86_fp80 by is.fpclass's reading of its bits
(arbace.kernel.llvm.emit's wide-native-call; test/core/kernel/llvm-fp80-classify.ll, its control `:wide-native-as-is`). The natives
of a double alone (`__builtin_fabs`, `__builtin_sqrt` and the like) are left out: a long double passed where a double is read is
undefined in C, and no lowering writes it. Built as recommended, not ruled by the user.

**`__builtin_issignaling`** (llvm-direct-cures-1223; arbace.cpp.lower's is.fpclass of a signaling NaN calls it, and ci had built
none, C's link refusing it by name; test/c/run/builtin-issignaling.c): by the value's bits as gcc 15.2 answers. float, double and
_Float16 as gcc/builtins.cc's expand_builtin_issignaling reads them, on the double ci holds (crt's widening keeps a signaling
NaN signaling), `((b ^ quiet bit) & ~sign) >u (exponent and quiet bit)`; binary128 by its high and low words; a decimal's six
bits below the sign. x87's extended by the pinned gcc 15.2's runs at -O0 and -O2 over 60 encodings (the row holds them all), not
by that source's generic expansion: an exponent other than 0 with the integer bit clear is signaling (a pseudo-NaN, a
pseudo-infinity, an unnormal: x87's invalid operands), and so is a NaN with the integer bit set, the quiet bit clear and another
mantissa bit set; an exponent of 0 never is. The operand is evaluated once and nothing is raised; a constant folds
(fold-const-call.cc), so a static initializer takes it. Built as recommended, not ruled by the user.
The checker folds it too, and the type-generic `__builtin_isnan`, over a constant (ad027's reading of llvm-direct-cures-1223:
both had no value there, so a file-scope array bounded by either was refused, "variably modified at file scope", where gcc 15.2
folds them by fold_builtin_classify and fold-const-call.cc): a nans builtin's signaling NaN of a tag real_nan reads (`:snan-const`;
another tag's call is no constant to gcc, which refuses such a bound: test/c/refused/nans-junk-bound.c, a80665d's F2) is a NaN and
signaling; cast to another real binary type a quiet one, real_convert quieting it, isnan 1 and issignaling 0, and to its own type
still signaling (`:snan-conv`, F3: such a cast had no value; test/c/run/builtin-classify-conv.c), and so through a second
operation (x87-inf-1224, `snan-conv-to`; test/c/run/builtin-classify-chain.c, its 14 pairs once refused as variably modified): a
cast of a cast, a quiet NaN quiet through any conversion and a signaling one signaling only through casts to its own type,
`(double)(float)` quiet, `(double)(double)` signaling; unary `-` and `+` keeping it as it is; a conditional whose condition is a
constant, its chosen operand at the result's type; and a cast to any real binary type, `_Float128` and the _FloatN types among
them; a number by its value (the
checker's NaN values are quiet); an operand hiding a side effect none; test/c/run/builtin-classify-bound.c. Built as
recommended, not ruled by the user.

### 11.2 Derived by a consumer (the checker, `arbace.c.check`, C4)

What the checker meets and has no rule for is an error by name, never a default (c-front-silent-1224): the operands of each
operator, the conversions as if by assignment, conditions, initializers, declarations, attributes and builtins' arguments that
gcc 15.2 refuses are refused in its words. test/c/refused/operand-types.c, builtin-arguments.c and declarations.c hold a line of
each rule, both compilers' words.

The Constraints paragraphs of C23 (N3220 6.4 to 6.10) were asked one by one of both (c-constraints-1224; 1,161 programs of a line).
Refused since, in gcc's words, test/c/refused's jumps.c, linkage.c, names.c, alignments.c, initial-values.c and places.c: a case, a
default, a break or a continue outside its statement and a switch into a variably modified name's scope; linkages and storage classes
that contradict each other, a function defined twice; members, parameters and tags declared twice or of another kind, incomplete
parameters and results, a declaration without a type; alignment specifiers; designators outside their arrays; constexpr's pointers
and ranges; the address of a register object, a member of what is no lvalue; a static assertion that reads or calls and that no fold
makes a constant (`never-constant?`: gcc takes `x || 1`, `x * 0 == 0`, `uc < 256`; the forms it does not say, `x + 1 == 2`, are not
judged); a nested function's `auto int g (int);` that its block does not define, or defines with another type (nested-auto.c, `nested-undefined!`; one in a block
around the definition is another function). Under `:permissive`, gcc's permerrors among them (no
type, parameter names alone, `_Atomic int *` from `int *`) are none, but for `auto x = 1.75;` before C23, a double since: it is refused on the run route too, where
neither -fpermissive nor -Wno-implicit-int is the unit's own (`:auto-typed`; no-type.c). The reader's recovered errors (`arbace.repr.c.convert/*soft-errors*`:
two storage classes, `constexpr` or `auto` without an initializer or with a second declarator, 18 of the programs) are the dg
route's alone: `ci run` does not ask for them and takes such a program. Left without a word, for no program was found that breaks
them: `[*]` in a definition, `const void` as a parameter list, a variable length type in `_Generic`, `_Atomic (const T)`, a difference of
pointers to arrays of no size, `{"ab", "c"}` for a character array, an asm operand's `=`, the arguments of `section`, `visibility`,
`format` and `alias`.

gcc's pedwarns, errors under `-pedantic-errors`, are the checker's `:pedantic :errors` mode: the dg judge's reads
(`arbace.c.dg`) and the annotations' (`arbace.repr.c.annot/port-dump`) pass the file's `-pedantic-errors`, with the lexical
notes. ci's run path (`arbace.c.run/check-read`: `bin/ci check`, `run`, the link's judges) passes neither, so no pedwarn is an
error there whatever the options say (item 405, 2026-12-22: a `const char *` passed to a `char *` parameter is the dg judge's
error at gcc's line, `passing argument 1 discards qualifier from pointer target type`, and ci's run accepts it under
`-pedantic-errors`; c.judge-test `discarded-qualifier-pedantic`). **What the run path's mode would need (open, not built):**
check-read passing the file's `:pedantic` and the read's `:notes` and `:ext-lines`; a census of every record read with a
`-pedantic*` option (the gcc.dg files at their dg-options), each new refusal gcc's; and the user's word on the wording, since
the checker keeps its own (test/c/dg-wording.edn's `:qualifier-discard`: gcc names the qualifier and the function).

The type of every expression; the integer promotions, the usual arithmetic conversions, lvalue, array
and function conversions (6.3); the default argument promotions; null pointer constants; which `+` is
pointer arithmetic; constant expressions and their values (6.6): enumerators' implicit values,
`sizeof`, `alignof`, `constexpr` objects (6.7.2), case labels, array sizes completed by an initializer;
layout (§12.3); linkage, tentative definitions, composite types (6.2.2, 6.2.7, 6.9.2); `auto`'s and
`typeof`'s types; `_Generic`'s selection; the parameter adjustments; whether an array is variably
modified; `main`'s implicit `return 0`; the enumerated types' compatible types; the meaning of `(fn [] R)`
per `:std`. cc's checker is the oracle where it succeeds (`bin/ci annotations`, the survey's §6.2); its
gaps (`_BitInt`, `typeof(type-name)`, `constexpr`'s values, a VLA's `= {}`) are the checker's to fill,
the reference's acceptance their judge.

GNU's complex integer types (CS105; queue 886, 886-D1, ruled by the user, 2026-12-21 (decision 98)): the usual arithmetic conversions form
an operation's part type as gcc's c_common_type does, a complex operand's part unpromoted (default_conversion
promotes integer types only) and a real operand promoted; of two parts narrower than int the wider, of one
width the unsigned one; any other pair 6.3.1.8's. So `_Complex unsigned char / _Complex unsigned char` is
`_Complex unsigned char` (sizeof 2), computed in unsigned char, and `_Complex unsigned char + 6` is
`_Complex int`. ci's builder (icarith) computes each step of `+ - * /` in 64 bits wrapped to the part type,
the division by gcc's wide method, its |c| < |d| ABS_EXPR in the part type (the minimum its own absolute
value) compared in the part type's signedness (886-D2), and divides the wrapped values in that signedness;
c2r prints the same (doc/core/SPEC.md §15.16, 864-D4). gcc 15.2 wraps each step likewise (its run of
c2r-complex-idiv.c, the queue's data/864p2).

A postfix `++` or `--` of a complex value (integer or floating parts) yields the value before the step, its
real part stepped by 1 or -1 in the operation's type and stored converted back (6.5.2.4; gcc's build_unary_op):
ci's builder copies the old value into a frame temporary before the store (incdec; queue 887's third round,
item 310: it saved the place's address, so every complex postfix's value was the new one, `_Complex int i =
1i, a = i++;` giving `__real__ a` 1 where gcc gives 0). The judge test complex-postfix-run (`bin/ci
judge-test`) checks 46 values against gcc's.

**Complex arithmetic as gcc's** (c-complex-1222, 2026-12-22; the reference gcc 15.2 on x86-64, -O0 and -O2 alike; each rule a
judge test of `bin/ci judge-test`, test/c/judge/):

- **A real operand stays real** (complex-mixed-run; c-typeck.cc's build_binary_op, as `complex-arith-cv` folds constants): it is
  converted to the part type and given no imaginary 0. `z + r`, `r + z` and `z - r` change the real part alone, `r - z` negates
  the imaginary one, `z * r`, `r * z` and `z / r` take each part by itself; only `r / z` is the quotient of `r + 0i`. So an
  imaginary -0 is kept, and `(inf + 1i) * 2` is `inf + 2i`, where ci gave `inf + nan i` (`carith`). `++` and `--` are a sum with
  a real 1: they step the real part alone (an imaginary -0 became +0). Integer parts are `icarith`'s: the 0 changes no value there.
- **Products and quotients of two complex operands are Annex G's** (complex-annexg-run: C23 G.5.2; gcc calls libgcc's `__mulsc3`,
  `__muldc3`, `__mulxc3`, `__multc3` and the `__div?c3`): a result of two NaNs beside an operand with an infinite part, an
  overflowed product or a divisor 0 is recovered as G.5.2.1 and G.5.2.2 say (`cx-mul`, `cx-div`, in the node program: every back
  end takes them). A quotient's bits are gcc's: a float's (and a `_Float16`'s) parts in double by the textbook formula, rounded
  once; a double's, a long double's and a `_Float128`'s by Smith's method (R. L. Smith, Algorithm 116, CACM 5(8), 1962) with M.
  Baudin and R. L. Smith's scaling (A Robust Complex Division in Scilab, arXiv:1210.4539). The code is written from the
  standard and the papers, no text of libgcc's; its thresholds (max / 2, least normal, epsilon, max / 2 * epsilon) are checked by
  gcc's bits: a C model of the nodes equals gcc 15.2 on the test's table (7,840 pairs a type, every bit but a NaN's) and on 50
  million random pairs over the exponents of float, double and long double. ci computed `(ac - bd) + (ad + bc)i` and
  `((ac + bd) + (bc - ad)i) / (cc + dd)` alone, an infinity squared a NaN and `1e200 (1 + i)` over itself one too.
- **The rule, for another back end to copy** (cgo's and c2r's own functions; test/c/judge/complex-bits-run.c is its table, 52 rows with
  gcc's bits, one or more a branch). Every operation rounds to the part type but where said; `inf`, `nan` and `fin` ask one part.

  ```
  (a + bi) * (c + di):                       ; never fused: arm64's compiler may (Go's x*y + z), so round each product
    ac = a*c, bd = b*d, ad = a*d, bc = b*c;  x = ac - bd, y = ad + bc
    if nan(x) and nan(y):
      r = inf(a) or inf(b) or inf(c) or inf(d) or inf(ac) or inf(bd) or inf(ad) or inf(bc)
      if inf(a) or inf(b): a = box(a), b = box(b)          ; box(v) = 1 for +inf, -1 for -inf, else 0
      if inf(c) or inf(d): c = box(c), d = box(d)
      if r: each of a, b, c, d that is nan = 0;  x = inf * (a*c - b*d), y = inf * (a*d + b*c)

  (a + bi) / (c + di), float and _Float16 parts: all in double, then rounded to float once
    x = (a*c + b*d) / (c*c + d*d), y = (b*c - a*d) / (c*c + d*d)
  double, long double and _Float128 parts:   ; s = |c| < |d|; h = s ? d : c the larger part, l = s ? c : d the smaller
    if |h| >= BIG: a, b, c, d each * 0.5
    if |h| < EPS, or |a| < MIN and |b| < BIGEPS and |h| < BIGEPS, or |b| < MIN and |a| < BIGEPS and |h| < BIGEPS:
      a, b, c, d each * (1 / EPS)
    q = l / h, t = l*q + h
    |q| > MIN:  s: x = (a*q + b) / t, y = (b*q - a) / t        else: x = (b*q + a) / t, y = (b - a*q) / t
    otherwise:  s: x = (c*(a/d) + b) / t, y = (c*(b/d) - a) / t  else: x = (d*(b/c) + a) / t, y = (b - d*(a/c)) / t
  then, for every type, if nan(x) and nan(y) (a, b, c, d as scaled):
    c = 0 and d = 0 and (a or b not nan):    x = copysign(inf, c) * a, y = copysign(inf, c) * b
    (inf(a) or inf(b)) and fin(c) and fin(d): a = box(a), b = box(b); x = inf * (a*c + b*d), y = inf * (b*c - a*d)
    (inf(c) or inf(d)) and fin(a) and fin(b): c = copysign(inf(c) ? 1 : 0, c), d alike; x = 0 * (a*c + b*d), y = 0 * (b*c - a*d)

  BIG = max / 2, MIN = the least normal, EPS = the format's epsilon, BIGEPS = BIG * EPS:
    double       BIG 7fdfffffffffffff  MIN 0010000000000000  EPS 3cb0000000000000 (2^-52)  BIGEPS 7c9fffffffffffff  1/EPS 2^52
    long double  BIG 7ffd:ff..ff       MIN 0001:80..00       EPS 2^-63                     BIGEPS 7fbe:ff..ff       1/EPS 2^63
  ```

  A real operand first, before either: `r / z` alone takes the quotient with a = r, b = +0; the other mixed operations are the first
  rule's. The branches and the constants are those of the pinned gcc 15.2's libgcc.a itself (_divsc3.o, _divdc3.o, _divxc3.o
  disassembled, their read-only data read), beside the bits; `_Float128`'s constants are checked by the bits alone.
- **A product or a quotient of constants** is folded, each part correctly rounded (complex-const-run: MPC's in const_binop, the
  checker's `complex-arith-cv`; the builder takes it when the operands read no object and have no effect), in a static
  initializer too: `(1.1 + 2.2i) * (3.3 + 4.7i)` differs from the run time's in both parts' last bits. One that overflows or
  divides by 0 is computed at run time. A part that is 0 has the sign MPC gives it, IEEE's sum of its two products: `-1.0i * 1.0i`
  is 1 - 0i, `-1.0i / (1.0 + 0.0i)` is -0 - 1i. `__builtin_complex(..)` is its parts, no call. An imaginary constant of a wider format is its decimal rounded once, as a real one is:
  `0.1Li` was 0.1's double (`imaginary-cv`).
- **GNU's `a ?: b`** of a complex, floating or wide operand (complex-elvis-run): evaluated once, tested as its own type (a complex
  by either part), converted to the result's type. It was refused by name.
- **The operands' order** (complex-order-run; C leaves it open, §13.3): ci and cgo read the left operand before the right one is
  evaluated, `G * setg (z)` with G's old value, with one exception, gcc's own (fold-const.cc's tree_swap_operands_p, a variable
  last): a left operand that names a variable of the operation's own type is read AFTER the right one in `+`, `*`, `==` and `!=` of two
  complex operands and in a floating variable + a complex; `-`, `/`, a member, an element or a converted variable are read first.
  The left operand's type alone is asked, so `z + gf ()` with z a double complex and gf a float complex reads z after the call,
  gcc's 44 9 (review-c2r-481-1222's finding 6; c-order-1222).
  That is gcc's -O0 order for these forms, not for all: a unary operator before the variable (`-G + setg (5)`, `+G + setg (5)`,
  `-(-G) + setg (5)`, which gcc folds to an operation of G itself) and a local a nested function changes (`l - set (5)`, `l / set (5)`)
  gcc reads last, ours first; and `setg (5) / -G` has an imaginary part of +0 in gcc (its sign likely moved to the dividend: not
  established), of -0 here. Scalars take the same rule since c-order-1222 (the user's ruling of
  2026-12-22: C's plain scalar operands follow gcc's order): `g + f ()` reads g after the call, gcc's 103 (`swap-late?`, §13.3). A compound assignment's right
  operand is evaluated, and its value kept, before the left one is read: a complex and a wide one as the others.
- **An integer beside `_Complex _Float16`** is converted to float, in which the operation is computed (complex-mixed-run: `h + 2049` is
  2050 as gcc's, not 2048).
- **A function named only in an array size of a declared name** (vla-size-link-run), `char text[strlen (s) + 1]`, is linked:
  `arbace.c.musl/refs` reads the array sizes in a declared name's type and in a definition's parameters'.

Not gcc's yet: a chain of `_Complex _Float16` operations, which gcc evaluates in `_Complex float` until a conversion or an
assignment (`h * g + h`), rounds each operation's parts to _Float16 here (complex-1); a constant product gcc
folds within a longer chain, `1.1i * 2.2i * z`, or behind a comma's effect, `(i++, 1.1i) * 2.2i`, is computed at run time
(complex-2). c2r's own complex arithmetic (doc/core/SPEC.md §15.16's 818-D2) prints the formulas ci had (complex-3); cgo's
follows the rule above (doc/core/SPEC.md §14.15).

### 11.3 The machine a unit is read and checked for (kernel-arm64-c2r-1226)

What gcc decides by its target is one value, `arbace.c.target/targets`, a map of facts a machine; the reader, the checker and c2r ask it
by a fact's name, and none of them asks the machine's name to decide a type. x86-64 is the default and the one machine ci builds and runs
for: a unit read for another is refused by name (`arbace.c.build`). aarch64's column is gcc 15.2.0's for aarch64-linux, asked;
the numbers stand in `test/c/target-aarch64.c` as `_Static_assert`s, which that gcc accepts too, and `test/c/target-aarch64.bash` holds
the checker to them without gcc. A fact set back to x86-64's fails there, one at a time.

| fact | x86-64 | aarch64 |
|---|---|---|
| plain `char` | signed | unsigned; `-fsigned-char` and `-funsigned-char` win over either |
| `wchar_t`, `L'x'` | `int` | `unsigned int` |
| `__builtin_va_list` | an array of one structure of 24 bytes | a structure of 32 bytes aligned to 8, `__va_list` |
| an unnamed bit-field | does not align its record | aligns it as a named one of its type, under `packed` and `pack(N)` too; one of width 0 by its type whatever packs the record |
| `ms_struct` | Microsoft's layout | ignored, with gcc's warning |
| `_BitInt(N)`, N over 64 | limbs of 64 bits, aligned to 8 | of 128 bits, aligned to 16 |
| a vector's alignment | its size | its size, 16 at most |
| `__alignof__` of a function | 1 | 4 |
| `long double`, `_Float64x` | x87's 80 bits in 16 bytes | binary128 in 16 bytes |
| `__float128`, `__float80` | types | no such names |
| `__builtin_ia32_*` | builtins | functions not declared, an error |
| type names of the compiler's own | none | 72 (`__Int8x8_t`, `__mfp8`, `__SVInt8_t`, `__builtin_aarch64_simd_hi`), below |

Type names of the compiler's own (`:type-names`; neon-names-0102): gcc's headers of vectors (`arm_neon.h`) are written over types that no line of C declares.
The reader declares them as typedef names of the file's scope before the first token, on aarch64 alone; they are no keywords, so a block, a parameter, a member
or a label may have such a name of its own, and on x86-64 each is an identifier like any other. The list is gcc 15.2.0's own answer: every word its compiler
proper holds, and the shapes of such names beside them, asked as `typedef NAME x;` and as a block's variable; the same 72 with `-mgeneral-regs-only`, `+nosimd`,
`+nofp`, `+crypto`, `+sha3`, `+sve2`, `+sme2`. More such names exist from a pragma on that gcc's headers hold (`:pragma-type-names`): `#pragma GCC aarch64
"arm_neon.h"` makes 96, the structures of two to four vectors (`int8x8x2_t`), `"arm_sve.h"` 56 (`svint8_t`), `"arm_acle.h"` one; the reader declares them there,
in the file's scope, and before it they are identifiers. For reading and printing only: the checker has no type for one and refuses a unit that uses one by the
name (`unknown type name '__Int8x8_t'`), and so ci, c2r and native-obj do. `bin/repr-c reprint --target=aarch64` reads for the machine (the other verbs take no
`--target`). test/c/neon-names.bash holds it, with a planted fault a text; `--gcc`, by hand, asks the pinned gcc for each name again.

The machine is bound (`*target*`) round the whole work on a unit. `strict!` makes a fact asked where none is bound an error: a process that
works for two machines sets it, so no answer is x86-64's because nobody said which was meant. The description a unit is read with
(`c/target-aarch64/`: gcc's predefined macros of gnu11 and its `__has_` answers, Arbace's own headers) names its machine in `host.edn`,
and one of another machine than the bound one is an error. A checked unit carries its machine where it is not x86-64, and
`arbace.kernel.cstruct` raises it under that one only.

Options: an `-m` option of a machine other than x86-64 is read by that machine's rows (`:options`), and one they do not name is refused by
name, `-mno-sse` and `-m64` as gcc does. Of the standards gnu11 alone is described; a unit of another is refused by name.

The sign of a plain character constant in `#if` follows the same fact and options since kernel-arm64-c2r-1226: `#if '\xff' < 0` held under
`-funsigned-char`, on x86-64 too, where gcc 15.2 has 255 (C17 6.10.1p4 leaves it to the implementation).

i386's column (`:i386`, k16-1227) is x86-64's but for these, each asked of gcc 15.2.0 with `-m16 -march=i386`; `test/c/target-i386.c` has them as assertions and
`test/c/target-i386.bash` holds the checker to them:

| fact | i386 |
|---|---|
| `long`, pointers, `size_t`, `ptrdiff_t` | 4 bytes, `size_t` `unsigned int` and `ptrdiff_t` `int`; `int64_t` is `long long`; an integer literal past `long` goes on to `long long` |
| `wchar_t`, `L'x'` | `long` |
| `__builtin_va_list` | a `char *` |
| `long long`, `double` | aligned to 8 by themselves, to 4 as a member |
| `long double` | x87's 80 bits in 12 bytes, aligned to 4 |
| `_BitInt(N)` | limbs of 32 bits |
| an 8-byte vector as a member | aligned to 8 |
| `__int128` | no such type |
| an object | 2^31 - 1 bytes at most |

Only `arbace.kernel.native.obj` builds for it (doc/core/KERNEL-HOST-SURVEY.md §13); there a static array or structure stands at 32 when it has 32 bytes or more, at 8 when a
`double` is first in it, else at 4 when it has 4 bytes or more.

## 12. The memory model

CS9 (a): one flat 64-bit virtual address space per program, the same in eval and AOT. This section
states what a program can observe; how ci and `crt` implement it is GOI-SPEC's kind of document, C5's.

### 12.1 The address space

- Addresses are 64-bit, little-endian; a pointer is its address (8 bytes, `sizeof(void *) == 8`);
  pointers to objects and to functions are addresses in the same space, so casts between them and
  `uintptr_t` round-trip (6.3.2.3, implementation-defined: the identity).
- The **null pointer** is address 0 (all bits zero, so `memset(&p, 0, sizeof p)` gives a null pointer);
  no object or function is at 0, and a load or store at an address with no object traps (§13.1).
- **String literals and `const` objects of static storage** are read-only (the reference puts them in
  `.rodata`): a store traps as the reference's `SIGSEGV`.
- **Static storage** is zero-initialized (including padding) before the program starts; **automatic
  storage** holds what the stack's memory held (zero on a fresh stack): an uninitialized automatic
  object's value is that memory's (§13.2). **Allocated storage** is musl's `malloc` (16-byte aligned,
  musl's mallocng over `mmap`/`brk` natives), so reuse after `free` is musl's.
- **Adjacent mappings** are one range of memory to every access: a load, a store (16-byte and `long double` ones too), an
  aggregate's assignment or zeroing, `memcpy` or `memset` across the end of one mapping and the start of the next (`MAP_FIXED`
  at its end) reads and writes both, as the machine does page by page, and so does a system call's buffer or path (the 12-22
  sweep's row 21, mmap-straddle-run; the c-left-rows review's row 21, mmap-adjacent-run and struct-across-run: crt's memory
  faulted at the access's first byte, a store through `W` wanting one slab). crt writes guest memory through one
  pieces-aware way, `Mem.Put`; `W1` gives the bytes of one slab to write through, for a range proved one mapping (a static,
  the TLS block, a mapping just made), and `W` is its old name, kept for the callers outside crt and ci.
- **A fault**: a byte of the access no mapping holds, a `PROT_NONE` one, or a read-only one for a store, is a synchronous
  SIGSEGV with `si_addr` that byte, the first one (not the access's start: mmap-adjacent-run). When the handler returns the
  access is made again, as Linux reruns the instruction, each time it returns and as often (segv-rerun-run: a cure on the
  handler's second call holds, "2 calls"; a handler that never cures runs until it leaves by `siglongjmp`), and each fault
  reaches the handler once (one route, `Mem.segv`). A fault where the signal is blocked (inside its own handler:
  segv-in-handler-run), its action `SIG_DFL` (after `SA_RESETHAND`'s one run: segv-resethand-run) or `SIG_IGN` ends the run with
  status 139. A store across two pages writes nothing before its fault.
- **A system call's buffer** that runs into an unmapped byte is no SIGSEGV (syscall-efault-run): a call that moved a part
  first answers the short count (`read`, `readv` and `pread` fill the writable prefix and answer its length, `write` and
  `pwrite` send the readable prefix), and one that moved nothing answers `-EFAULT`, as does a call with a fixed output
  (`uname`, `stat`, `getcwd`, ...). "In a system call" is each thread's own: one thread waiting in `read(2)` leaves another's
  fault its SIGSEGV (syscall-fault-thread-run). A `readv` whose later iovec is not mapped answers the earlier ones' bytes
  (`/dev/zero`'s, and a pipe's whose chunks the earlier iovecs hold whole); of a descriptor whose read may block it is one
  read into all its iovecs, answering what the descriptor holds as Linux's pipe_read does, never a second read that would wait
  (readv-pipe-once-run). A read fills the program's own bytes when one mapping holds the buffer, or takes at most 64 KiB from
  the host at once (with several threads, and across adjacent mappings), so its memory does not grow with the count asked
  (read-big-count-run, its peak bounded by `getrusage`'s `ru_maxrss`: crt's `getrusage` reports the host process's usage, its
  own for `RUSAGE_SELF` and `RUSAGE_THREAD`, its children's for `RUSAGE_CHILDREN`); across adjacent mappings it reads through
  a buffer of at most 64 KiB a turn, turn after turn while the descriptor's read cannot block (read-across-turns-run). With
  several threads a read that may block waits first and looks at its buffer after, as Linux's pipe_read copies at the copy: a
  buffer another thread unmapped meanwhile is EFAULT, a page mapped afresh there gets the bytes (read-wait-unmap-run,
  read-wait-remap-run); its memory bounded too (read-big-count-thread-run). Linux's pipe moves all of a chunk or none (a
  small write joins the last chunk: two writes of 4 are one of 8), its partial chunk `EFAULT`, the bytes left for the next
  read, one chunk across two iovecs too (page-protect.c, chunkRoom), a socket's alike; a device (`/dev/zero`, `/dev/urandom`)
  and a terminal give the part before the fault. The limits: crt does not know where the pipe's or the socket's chunks end;
  it takes a pipe's whole pages before the fault, right for one long write read from its start, and answers `EFAULT` for a
  socket's bytes that do not fit whole, where Linux gives the chunks before the fault; and a read from a
  descriptor whose read may block (a pipe, a terminal, a socket, a device) across adjacent mappings, with several threads, or
  by `readv` answers at most 64 KiB, crt's turn, where Linux may give more: a device, a socket, and a pipe past its default 64
  KiB (`F_SETPIPE_SZ` raises it to 1 MiB). A `write` or `writev` whose host write may block (a pipe, a socket) and whose
  buffer runs into an unmapped byte is the host's own write of the whole count, the readable bytes copied to end at a host
  page mapped `PROT_NONE` in a mapping made for that write alone (faultWrite: faults are rare, and a write that blocks would
  hold a mapping kept for all), so that Linux's pipe_write answers by its own rule: the iovecs one stream, a page copied whole
  or counted not, and first, when the pipe holds bytes, the write's `total_len & 4095` bytes merged into its last page (10
  bytes before the fault: `EFAULT`; 5000: 4096; 10 bytes held and 4500 readable, a write of 5000: 904; pipe-write-fault-run,
  pipe-write-merge-run, the review of 52a10acebd). On a full pipe that write waits for room, as pipe_write does, unless the
  description is `O_NONBLOCK` (`EAGAIN`): the host's descriptor is itself `O_NONBLOCK`, so its `EAGAIN` waits on Go's poller
  (pipe-write-full-run, the review of ccdadab15a, H1). With several threads a write that waits (a pipe's, a socket's; its
  buffer all readable or not) is interrupted by a signal for its thread as pipe_write's wait is: `EINTR` with nothing written,
  or made again under `SA_RESTART`, its count when it moved bytes (crt cancels the host write by a write deadline of now:
  waitWrite; pipe-write-intr-run, rv-crt-four-2's ctl-intr2 and fw-intr2, where it waited on past the handler); a host
  descriptor Go does not poll (one `fcntl` made blocking) is waited on to the write's end, a limit. The limits: more than 1
  MiB readable before the fault, and where TamaGo has no raw descriptor, crt sends the whole pages of the buffer (pipeFault).
  A `writev` gathers at most `MAX_RW_COUNT` (0x7ffff000) bytes, Linux's cap of a write's total (no row: two GiB).
- **A read at end of file and O_NONBLOCK**: a read at end of file answers 0 before it looks at its buffer, one with no
  writable byte too (a pipe with no writer, `/dev/null`; read-eof-no-room-run); with no writable byte and bytes to give, a
  pipe's read answers `EFAULT` and leaves them to the description's next read, a `dup`'s too (`poll` readable), as Linux's
  pipe_read leaves a chunk it cannot copy, the next read taking as many as it asks (crt keeps a whole turn's, 64 KiB, whatever
  the refused read asked: pipe-efault-keep-run; emu-protect-1223's reading, where the next read gave the 16 refused bytes
  alone); a file's position is given back, a standard input redirected from a file's too (stdin-no-room-run, its input
  `stdin-no-room.stdin`: bin/ci check runs a ci-run row with `test/c/run/NAME.stdin` when there, else an empty file).
  `O_NONBLOCK` (by `open`, `pipe2`, `fcntl`'s `F_SETFL`, `ioctl`'s `FIONBIO`) is kept by `read`, `readv`, `write` and `writev`
  of a description whose host I/O may block (a pipe, a terminal, a socket): `-1` `EAGAIN` where they would wait, a full pipe's
  write after the bytes that fit (nonblock-pipe-run), through one host call that never waits on the host file's own
  descriptor; `writev` of such a description is one write of its iovecs gathered, so that their sum decides `PIPE_BUF`'s all
  or nothing and the count (writev-nonblock-run). The flag is the host description's too, as Linux keeps one flag on the
  description a child process shares (the review of b0cac56b92, F4): crt sets it when the program's changes (`F_SETFL`,
  `FIONBIO`) and when a child starts, and takes a host descriptor's number through Go's RawConn, never Go's `Fd`, which made
  the description blocking for good (a child's start, `flock`, `fcntl`'s locks, `mmap`: the read then waited); a child sees
  the parent's flag and the parent a child's pipe EAGAIN at once (nonblock-child-run), and Rust's `Command::output()` waits in
  `poll` (read2-spawn-run). The flag is set and cleared on any host file crt holds, a standard stream's too, through RawConn
  (Go's `Fd` changes nothing on a file Go never made non-blocking: the review of b291726ef9, F6, a standard input left
  non-blocking; stdin-flag-run). The limits: rv64i's and a64i's children start by Go's `os.StartProcess`, which makes their
  descriptions blocking (crt sets the flag again at its next read that keeps it), and that belt races a child that clears the
  flag on the shared description itself (bash's sh_unset_nodelay_mode on its standard input): crt's flag still on, its next
  read that keeps it sets the host's again behind the child, whose reads then answer EAGAIN, where Linux's parent would find
  the flag off (crt reads the host's `F_GETFL` only to set it again: the review of b291726ef9); bytes left by an `EFAULT` are
  crt's own, which a child process sharing the pipe does not see; a standard stream crt holds as a reader or a writer (not a
  host file) still waits; and where TamaGo has no raw descriptor the flag is not kept.
- **poll, ppoll, select and pselect** (poll-pipe-run) ask the host of each descriptor whose host I/O may block (its host
  file's own descriptor, a poll that does not wait): `POLLIN`, `POLLOUT`, `POLLHUP` when the writer is gone, `POLLERR` on a
  write end with no reader; a read's pending bytes (kept by an `EFAULT`, or a thread's read that has ended) are readable at
  once, a read still under way owns the host's next bytes; any other descriptor (a file, `/dev/null`, a standard stream crt
  holds, where TamaGo has no raw descriptor) is ready to read and to write, and an unknown one `POLLNVAL`. Nothing ready, they
  wait up to the timeout (`poll`'s milliseconds, below 0 none; `ppoll`'s timespec, NULL none, a `tv_nsec` past 999999999
  `EINVAL`; select's timeval written back as what remains of it), looking again between the other threads' turns and real
  waits of 0.2 to 5 ms; with nothing that may become ready the wait is `nanosleep`'s (`poll(NULL, 0, ms)` sleeps). `ppoll`'s
  and `pselect6`'s mask is the thread's for the wait, a pending signal it unblocks delivered (its handler run, `-1` `EINTR`),
  the mask given back after. A signal during the wait answers `EINTR`, never restarted. The limit: `ppoll`'s timespec is not
  written back, as musl's and glibc's copy it. An `O_PATH` descriptor is `POLLNVAL` to `poll` and ready in each of select's
  three sets it is in (3 for one in all three; gcc 15.2 on Linux 7.3.9). A write end with no reader is writable, not
  exceptional; its write raises SIGPIPE before `-1` `EPIPE` (`write`, `writev`), its default action the end of the run, status
  141, as Linux's pipe_write sends it (pipe-epipe-run).
- **A signal mask is each thread's** (the review of b0cac56b92, F5; crt held one for the program): the running thread's is
  `Sys.mask`, the others' kept in their tasks, swapped where the scheduler passes the baton (`pass`); `pthread_create`'s
  thread starts with its creator's, `sigprocmask` and `pthread_sigmask` change the caller's alone, `execve` and `posix_spawn`
  hand the caller's to the child, and `ppoll`'s and `pselect6`'s mask is the polling thread's alone (thread-mask-ppoll-run). A
  signal sent to a thread (`tkill`, `tgkill`, `pthread_kill`) that blocks it stays pending in that thread (`rt_sigpending`:
  the process's and the thread's own), delivered when the thread unblocks it; a signal of the process (`kill`) the running
  thread blocks stays in the process's queue, and a thread that does not block it, the main thread first, is woken to take it
  at its next turn (Linux's complete_signal; crt filed it in that thread's own queue, where it merged with a `tkill` pending
  there: twoq-threads-run); one every thread blocks stays pending in the process, delivered to the first thread that unblocks
  it (thread-sigmask-run). A signal for another thread that does not block it (`tkill`, `tgkill`, `pthread_kill`, and a `kill`
  routed there) is pending in that thread and interrupts its wait (crt's `Interrupt`, as Linux's signal_wake_up): its handler
  runs on that thread, on its stack, and ci's system calls (`Sys.SyscallSig`) deliver a thread's pending signals at each
  call's end, as Linux's exit_to_user_mode, a call a signal interrupted (`-ERESTARTSYS`: a read, a write, a futex wait with no
  timeout) made again when every handler that ran has `SA_RESTART`, else `EINTR`; a call Linux never restarts after a handler
  (`nanosleep`, a timed futex wait, `poll` and its kin) answers `EINTR` (thread-signal-target-run, futex-signal-restart-run;
  leftovers-1223 row 3, where the handler ran on the sender's thread, on the main thread's stack, and the target's read went
  on waiting). Each thread has its own `sigaltstack` (none at a new thread's start, as Linux's clone with `CLONE_VM` gives
  it), a handler under `SA_ONSTACK` runs on it, and `sigaltstack` answers as Linux's do_sigaltstack (`EPERM` on it, `EINVAL`,
  `ENOMEM` below `MINSIGSTKSZ`; sigaltstack-edges-run; it answered 0 and kept nothing). A handler runs as Linux's
  handle_signal and rt_sigreturn make it run (the reading of crt-signals-1223, F1, O1, O3; crt blocked nothing around a
  handler of an asynchronous signal): `sa_mask` and the signal itself (not under `SA_NODEFER`) blocked while it runs, the
  handler `SIG_DFL` again under `SA_RESETHAND`, the flags kept, `SA_RESETHAND` among them, as get_signal sets only the handler
  (resethand-flags-run, the reading of crs23-signals, S2; crt cleared the bit, for a fault too); the pending signals that mask
  leaves deliverable are delivered before it runs, as the kernel sets up each frame on the last, so of signals pending
  together the lowest is taken first and the highest's handler runs first; at the handler's return the mask before it again,
  the pending signals it unblocks delivered; a handler left by `longjmp` leaves the mask as it was, as on Linux, and one left by `siglongjmp` has the mask that
  `sigsetjmp` saved, when it was asked to (handler-leaves-run; ci saved none, and a handler that a wait's end ran could not leave at all:
  status 70) (an interval
  timer's expiries during a long handler coalesce, never nested: handler-mask-run, resethand-async-run). A signal generated
  while its action ignores it (`SIG_IGN`, or a default that ignores it: `SIGCHLD`, `SIGCONT`, `SIGURG`, `SIGWINCH`) is discarded only
  when the thread asked first for it (below; crt asked the one that ran till crt-wait-1224) neither blocks it nor blocked it before a `sigtimedwait` it is in (Linux's sig_ignored, `blocked` and
  `real_blocked`: a blocked signal is never ignored, and the set waited for does not count: waitset-unblocked-run), and
  setting such an action discards the signal pending, the process's and every thread's, blocked or not (sigwait-ignored-run;
  F4, O2). A signal of the process is the main thread's while that one does not block it, whichever thread sends it or runs (complete_signal;
  handler-leaves-run; crt gave it to the sender, a named limit till crt-fifo-1223), a child's end's the thread's that made the child
  (do_notify_parent; signal-first-run): no other thread takes it from the process's queue then, and one that waits for its vfork child takes it
  at the child's end. A default action that ends the program does not while the thread asked waits for the signal (`real_blocked`: SIGTERM in a
  `sigtimedwait`). A named limit: a second signal while the first asked waits for its vfork child, which Linux gives to another thread, waits too. A host signal (`Wake`) that comes while every thread waits interrupts the one with the earliest deadline, a
  poll's and select's looks among them.
  The limits (the reviews of 52a10acebd): a new thread's mask taken from its creator at `clone` is seen by no program through musl, whose `pthread_create` blocks
  the application's signals around `clone` and whose new thread sets its creator's mask itself before any signal can reach it
  (thread-create-pending-run passes with the task's mask left empty: f5b); rv64i's and a64i's threads keep their own mask in
  their CPU (`SigMask`), per thread already. `rt_sigpending` answers the pending signals the caller blocks, as Linux's
  do_sigpending (no row tells: crt delivers an unblocked pending signal before the call).
- **Interval timers and pause** (crt-signals-1223; leftovers-1223 row 4, where `alarm` never fired and `pause`, `getitimer`,
  `setitimer`, `sigsuspend`, `sigwait` and `sigtimedwait` answered ENOSYS): `ITIMER_REAL` is kept on the host's clock:
  `setitimer` and `getitimer` as Linux answers them (`EINVAL` for a timeval past its range or another `which`; `NULL` disarms;
  the old value written, its time left at least 1 µs while armed, which no row checks: a timer within 1 µs of its expiry),
  `alarm` its seconds left rounded as alarm_setitimer (musl's `alarm` calls `setitimer` and rounds the old value up: 1.5 s,
  1.3 s and 0.2 s left give 2, 2 and 1; alarm-round-run), and at its expiry `SIGALRM` for the process, given to the main
  thread when it does not block it, else to the running one, else to one that does not (complete_signal), the timer reloaded by its interval
  (itimer-real-run). `sigwait`, `sigwaitinfo` and `sigtimedwait` (rt_sigtimedwait) take the lowest pending signal of their
  set, the thread's own first (dequeue_signal), its siginfo's `si_code` `SI_USER` for `kill`, `SI_TKILL` for `tkill` and
  `raise`, `SI_KERNEL` for `ITIMER_REAL`'s, `SI_USER` for a write's `SIGPIPE`; crt keeps Linux's two queues, the thread's own
  (`raise`, `tkill`, a write's `SIGPIPE`) and the process's (`kill`, `ITIMER_REAL`), each keeping the first siginfo of a
  standard signal pending twice (legacy_queue), every one of a real-time signal's with its value (sigqueue, `RLIMIT_SIGPENDING`'s `EAGAIN`:
  sigqueue-rt-run, doc/core/SPEC.md §44.10), a signal pending in both taken or delivered twice, the thread's queue first
  (sigcode-first-run, sigqueues-run, where a handler's `si_code` is its queue's; crt held one queue, and a handler's `si_code`
  was 0), else wait with the set unblocked for them (a signal of the set from another thread comes to the waiter), `EAGAIN` at
  the timeout, `EINVAL` for a bad timespec, `EINTR` for a handler's signal outside the set; `sigsuspend` waits under the mask
  given, the signal delivered under it, then the old mask back (crt's handlers run within the call; Linux gives it back at the
  handler's return), `EINTR` (sigwait-suspend-run). The signal interrupts a wait (`pause`: `EINTR` once a handler ran;
  `nanosleep`, its `rem` written; a read or a write that waits, `EINTR` or made again under `SA_RESTART`: alarm-io-intr-run,
  rv-crt-four-2's ctl-intr1 and fw-intr1), and reaches a thread that computes at the end of ci's preemption budget: once a
  program has several threads or has armed a timer (crt's `Watch`), each call and each back edge of a loop counts against the
  budget (20000), the timer looked for and the pending signals delivered at its end, the other threads run (a loop that spins
  on a flag without a call: itimer-real-run, alarm-spin-exit-run, alarm-default-run, thread-spin-run). The interpreter's every
  loop counts once `Watch` is set; cf2g's compiled loops count unless every turn surely passes a call through `ci.Enter` (a
  call of a function of the program's code that cf2g compiles, in the loop's condition, its step, or its body outside any
  branch, with no `continue`, `goto`, label or `switch` in the body: a native's or a builtin's call, a call through a pointer
  or a library unit's, and one in a branch never spare a loop; the reading of crt-signals-1223, F2, loop-call-count-run), when
  the program names a function that can bring a signal or a thread (cf2g's `watch-names`: `__libc_sigaction`, `alarm`,
  `setitimer`, `__clone` and their kin, and `syscall`, through which a program reaches any of them without naming one:
  syscall-timer-spin-run), every other program's Go as before. A loop counts its turns in a local and counts them against the
  budget every 1024 (ci's `EdgeTurns`): a tight loop of 2e7 turns on the interpreter, 10 runs each on a host at load 11, took
  43.6 ns a turn before and 45.7 after with no thread or timer, 44.4 and 46.7 with `Watch` set (+5% both; counting each turn
  against the budget had cost +17%), accepted for the interpreter (the coordinator, 2026-12-23); compiled by cf2g with a
  thread (its Go counts), 1.01 ns a turn without the count and 0.97 with it (no difference past the noise). A loop made of jumps, C's
  `goto`s or LLVM IR's branches between blocks (whichever road made the nodes), counts in the same way since llvm-loop-switch-1225:
  the statement list that takes a jump counts it, in a local, when its label stands at or before the statement left, a loop's or a
  switch's body when it takes a jump itself; cf2g counts before a `goto` whose label it has already written, and before each computed one. A `longjmp` counts as one back edge.
  Until then such a loop with no other call in it, `again: if (!flag) goto again;` or `while (!flag) ;` compiled by Clang, never let the handler or
  the thread run that sets its flag, on the evaluator, on ci and in cf2g's Go (goto-spin-run; test/core/kernel/llvm-loop-switch.ll). Its
  price on the evaluator, 8 runs each in turn at load 31: a block of 2e7 turns 2.86 s before and 2.81 after, 5e6 turns over three
  blocks 1.42 and 1.45 (the noise is as large). The native code
  of the core's emitter (flatrun --native) counts too: a back edge's poll that runs out yields to Go (CR12-P9), and that yield is
  its `pollBudget` back edges (16384), each counted against the budget as the interpreter counts its own (`ci.BackEdges`), so a
  native spin is preempted after as many back edges as an interpreted one (atomic-spin-1223: a C11 spin on `atomic_load` and an
  `atomic_flag` lock held across a call ended on every route but the native one). An exit that is no yield (a call of a native
  function of ci's, a step) takes 3 of them from the next entry's count while a thread or a timer could run, so a spin that leaves the image each turn
  yields as well. What the count's register had counted since the entry is lost at
  an exit, so with k back edges between two exits (fewer than 16384) it yields after about (16384 - k) / 3 exits: some 5500 for a loop
  whose every turn exits, some 22 million back edges, 0.05 to 0.2 s, at the worst, k near 8192. That yield counts as 16384 back edges
  too, here and for `CI_BACKEDGES_FAULT`, whatever ran (native-poll-1224: each entry began the count again, and `while (!stop)
  feclearexcept(63);` in a thread never let main run). `CI_BACKEDGES=off` counts none, the control:
  test/core/kernel/spin-atomic.c's spins (`bin/core-kernel native-sample --only spin`, on the evaluator and natively) end under
  the count; without it, `CI_BACKEDGES_FAULT=N` ends a run by a named fault once N times `EdgeTurns` back edges went uncounted
  while a thread or a timer could run (SIGALRM's 142, "a spin past its budget: M back edges uncounted"), so each control says why
  it ended rather than meeting a timeout; every case that waits on another thread or a signal is controlled on both routes (a
  leaf's spin has its call, an uncontended CAS loop nothing to wait for), and the two that leave the image also with their exits uncounted (`--native-yield-state exits`). The limits:
  `ITIMER_VIRTUAL` and `ITIMER_PROF` answer ENOSYS (crt raises nothing by the processor time; Linux
  keeps them); a signal reaches a
  computing thread within a budget's turn, not at once; a library unit's loops compiled once
  (arbace.c.aotlib) count only at their calls; a `pause` nothing can end is the deadlock fault, 134 (one thread with no timer
  armed and no child; several, the scheduler's; wait-forever-run: until crt-wait-forever-1224 the call answered `EFAULT` and the program ran on),
  where Linux waits for a signal from outside, and with a child it waits on. `wait4`
  without `WNOHANG` waits for the host's wait on a goroutine of its own, as a pipe's read does: the other threads run, a
  signal ends the wait (`EINTR` after a handler without `SA_RESTART`, else made again), the host's wait kept for the restarted
  call, and `wait4(-1)` waits for whichever child ends first, as do_wait does, the eldest of those already ended, as do_wait
  walks the children in the order they were made (wait-any-run, where crt waited for one child of its map alone;
  wait-both-ended-run, where it took them in Go's map order; wait4-intr-run; F3: the host's wait held the thread to the
  child's end). A child's end is a `SIGCHLD` for the process (crt-silent-1223; sigchld-run), as do_notify_parent sends it: found
  by a `waitid` that leaves the child to be waited for, raised at the next look as `ITIMER_REAL`'s signal is, before any wait
  gives the child; `si_code`, `si_pid`, `si_status` and the times the host's; two ends while one is pending one signal, the
  first's siginfo; the wait that the child itself ends is answered with it and never `EINTR` (do_wait looks at the children
  again before it looks for a signal); under `SIG_IGN` and `SA_NOCLDWAIT` the child is gone at its end and a wait for it lasts
  to then and is `ECHILD`. A `vfork` child begins with no pending signal, its parent's kept.
  It stops the thread that made it alone, and is a process of its own: descriptors, actions, pending signals, directory, limits and umask are an object each thread
  points to, put in place when the baton passes to it (crt/spawn's process; c-silent-3-1223, vfork-threads-run: built as recommended, not
  ruled). A signal sent meanwhile to the thread that waits is delivered as its `clone` returns. The child has an id of its own (`getpid`, `gettid`; `getppid`
  is its parent's), so a signal it sends its parent, by `kill`, `tgkill` or `sigqueue`, is its parent's: that one's action, mask and queue, taken at the
  child's end, a default action's end of the program too (vfork-signals-run; crt-wait-1224: built as recommended, not ruled). A signal that another thread of the parent sends the child while it runs is the child's,
  and one whose default action ends a process ends the child alone (`WIFSIGNALED`, no core written); a stop sent to it (`SIGSTOP`, or `SIGTSTP`, `SIGTTIN`, `SIGTTOU` by
  default) is `ENOSYS`, and what ci does not run, met in
  the child, ends the program by name: named limits. A fault of the child's own that no handler takes ends the child alone (`WIFSIGNALED`; crt-wait-2-1224: the program ended). A thread in `waitpid(-1)` sees a
  child made after it began to wait, and one that runs still is a child (`WNOHANG` is 0): wait-any-new-run. The id, above Linux's largest
  `pid_max`, is the one `clone` returns when the child exits; after an `execve` that is the host process's, another number: a named limit. musl's `raise` and `abort` read the thread's id from its descriptor, which in a
  vfork child is its parent's, as on Linux. A thread made by such a child is refused by name (its `clone` ends the program). The limits: a child's stop and its
  going on raise none (`wait4` sees them under `WUNTRACED` and `WCONTINUED`), and no signal from outside the process reaches
  the program (an exec'd child's `kill` of its parent: the program's own `getppid` answers 1).
- **Answers of the process and the host** (crt-silent-1223; each was given in silence, the call answering as if done):
  the auxiliary vector musl's start reads (`getauxval`) holds the four ids, `AT_SECURE`, one program header (`PT_GNU_STACK`'s, ci's program having no image),
  the page size, 16 random bytes and `AT_EXECFN`, the name run, no `AT_HWCAP`, `AT_CLKTCK`, `AT_BASE` or `AT_SYSINFO_EHDR`; `getresuid` and `getresgid` give the
  effective id as the saved one (c-silent-3-1223, auxv-ids-run);
  `CLOCK_PROCESS_CPUTIME_ID`, and so musl's `clock()`, is the host process's processor time, as `getrusage` reports it (the
  runner's own reading and compiling of the program counted), and `CLOCK_THREAD_CPUTIME_ID` the same, a thread's own time not
  kept apart (clock-cpu-run; they gave the time since the start plus 1000 s, so a sleep counted). `madvise` checks as Linux
  does, and `MADV_DONTNEED` makes private anonymous pages read as zeros, keeps a shared mapping's bytes and gives a file's
  mapping the host's own answer (madvise-dontneed-run), `MADV_REMOVE` makes a hole in a shared mapping's file, and `MADV_FREE` is `EINVAL` for all but
  private anonymous pages (emu-shared-atomics-1225); the other advices change no byte. `setrlimit` and `prlimit64` keep a
  limit that binds nothing a crt program does and `RLIMIT_NOFILE`, which binds the descriptors, and `getrlimit` shows them
  (rlimit-set-run), a `vfork` child's its own (child-rlimit-run); a hard limit raised is `EPERM`, as for a program that is not root's.
  `RLIMIT_STACK`'s soft limit from crt's own size up to the hard one is kept and shown, answer 0, since programs raise it before a
  deep recursion (rlimit-stack-run), and binds nothing: a named limit, ci's own bound of calls stays what ends a run. A handler's `si_pid` and `si_uid` are the program's own for `kill`, `tkill` and a `SIGPIPE`
  (handler-pid-run); the four ids are the host's, as whom the files are opened (ids-files-run; they were 0 whoever ran it).
  `CLOCK_TAI` and `CLOCK_REALTIME_ALARM` are the host's clocks, 10 is none, and a clock that has no sleep says `EOPNOTSUPP`
  (clocks-kinds-run). `open` gives the host `O_SYNC`, `O_DSYNC`, `O_DIRECT` and `O_NOATIME`, `F_SETFL` `O_APPEND`, `O_DIRECT`
  and `O_NOATIME`, and a new file's mode its set-id and sticky bits, less the process's umask, which is the caller's at the start as
  for any process, changed by `umask` alone, given to what the program execs and not left by a `clone`'s child (umask-own-run; it was 022
  whatever the caller had) (open-given-run; `F_GETFL`
  showed the flags and the file had none). `mknod` and `mknodat` make a regular file, a FIFO and a socket as the host does; a device is
  `EPERM`, as for a process without `CAP_MKNOD`, whoever runs it. A FIFO's open is Linux's `fifo_open` (fifo-open-run; crt had no
  `mknod`, and an open waited on the host, `O_NONBLOCK` or not, with every other thread stopped): a reader waits for a writer and a writer for
  a reader, the other threads running, one of which may be the other end's; a signal ends the wait (`EINTR`, or made again under `SA_RESTART`)
  and leaves no end open; with `O_NONBLOCK` a reader is there at once and a writer without a reader is `ENXIO`; `O_RDWR` never waits. The host's own open never
  waits, crt looks again as `poll` does, every 5 ms at most, the other threads running meanwhile (wait-baton-run; a call that waits holds its open file for its length, whoever closes the descriptor,
  and a read looks its buffer up after the wait: wait-closed-run; a named limit: the bytes that a read took from the host and could not give, `EFAULT` or interrupted, are the next read's
  alone, a short count where Linux adds what has come since): a writer that waits is not yet a writer for another process's `O_NONBLOCK`
  reader, and does not see a reader that comes and goes between two looks; a reader's open takes bytes that a writer now gone left (another reader
  has the FIFO open) for a writer, where Linux waits for the next one: the host tells a reader opened with `O_NONBLOCK` of neither; the descriptor's number is taken at the open's end, not at its
  start. A lowered break unmaps the whole pages above it (brk-again-run). `ioctl`'s `FIONREAD` and `TIOCGWINSZ` are the host's answers for the descriptor (ioctl-fionread-run); a
  closed descriptor's `ioctl` is `EBADF`. What crt cannot do of these is `EOPNOTSUPP`, which Linux gives none of them
  (crt-refused-run): a soft limit it would not enforce (`RLIMIT_CPU`, `RLIMIT_FSIZE`, `RLIMIT_DATA`, `RLIMIT_AS`, a
  `RLIMIT_STACK` below crt's own stack), `MADV_DONTNEED` of static data (its first bytes are not kept),
  `MADV_REMOVE` and the memory-failure and guard advices, a `clock_nanosleep` on the process's clock, a child's limits by
  `prlimit64`. The limits: a child process does not get the program's resource limits; `tcgetattr` is `ENOTTY`.
- **Answers that were a default** (crt-silent-1224; silent-answers-run, setlkw-wait-run, kill-group-run, clone-flags-run): `unlinkat` with a flag but
  `AT_REMOVEDIR` is `EINVAL` (it removed the file); a count of bytes that wraps the address space is `EFAULT` and an iovec's length below 0 `EINVAL`, before any
  byte moves (`write(fd, b, -1)` wrote all that was mapped after `b`); `rt_sigprocmask` and `rt_sigaction` read the new set and action before they write the
  old, which may be the same object; `POLLRDNORM` and `POLLWRNORM` are ready where a description always is. A directory's `lseek` goes to the place `d_off`
  gave, and at 0 the directory is read again; `SEEK_END` there is `EINVAL`, a named limit where the file system knows its end. `getdents64` puts each entry as filldir64 does (its fields and its name's NUL, not the padding): one the buffer cannot hold ends the call, the entries before it given, `EFAULT` when it is the first, the rest left to be read; its count is an unsigned int held in an int (`EINVAL` from 2^31 on while entries remain), and "." and ".." have the directory's inode and its parent's; `mremap` with no mapping at the old place is `EFAULT` before the lengths are weighed, a shrink's and the same size's too (Linux 7.3); `rt_sigpending` writes a size below 8 that many bytes; `poll`'s and `ppoll`'s nfds and `getrlimit`'s and `setrlimit`'s resource are unsigned ints; an `F_SETFL` or `FIONBIO` that leaves `O_NONBLOCK` as it was touches no host flag, so the host file stays one whose waiting write a signal ends (crt-calls-1225, calls-answers-run, test/asm/a64i/linux-getdents.s). `wait4` refuses an option Linux has not (`EINVAL`), knows
  `__WALL`, `__WCLONE` (no child: every one's exit signal is `SIGCHLD`) and `__WNOTHREAD`, matches pid 0 and below -1 by process group, and gives the
  child's `struct rusage` (zeros for a vfork child that ended before its `execve`). `getpgrp` and `getpgid` are the host's. `kill` of the program's group or of a child's reaches the program
  and its children there; a child's own children, and other processes of the group, are not told, a named limit, and any other group is `ESRCH`. A close of any descriptor of a file ends the process's record locks on it, a `dup`'s too, which here shares its host descriptor: once the program has asked for a lock, such a close makes one more of the host's and closes it (crt-lock-close-1224, `test/c/run/lock-close.c`); a child's closes are its own. A named limit: a locked file that a child's file actions
  open anew loses the parent's lock when the child's descriptor is closed, the host's process being one. A wait in `F_SETLKW` whose descriptor another thread closes gets no lock, `EBADF`. `F_SETLKW` is asked again
  and again while other threads run, an interval timer is armed or a child's `SIGCHLD` has a handler (a signal from outside the process reaches no program, above), so it gives way to both; that wait tells no deadlock (`EDEADLK`) and one there never ends, a named limit, the host's own wait does.
  `clone` of a vfork child with a flag that would share or tell more (`CLONE_FILES`, `CLONE_FS`, `CLONE_PARENT_SETTID`, no `SIGCHLD`), and of a
  thread that would not share the descriptors, the directory and the actions, or with a flag not known, ends the program by name (it went on without: built as recommended, not ruled).
- **Options that were read past** (crt-silent-2-1224, silent-options-run; each answered as if it were not there): a flag `fstatat`, `faccessat2`, `dup3`, `pipe2`,
  `getrandom` or `faccessat2`'s mode does not know is `EINVAL`; `AT_SYMLINK_NOFOLLOW` and `AT_EMPTY_PATH` of `faccessat2` are done, `pipe2`'s `O_DIRECT` the host's, the
  write end's alone; `faccessat2` with an empty name asks of the open file itself, a pipe or a file removed too, and `fstatat` takes no name as the empty one. A
  descriptor not open for a read or a write is `EBADF` whatever the count, a `pread` or `pwrite` place below 0 `EINVAL`. `mmap` checks as do_mmap: no kind `EINVAL`, no room in the address space
  `ENOMEM`, `MAP_FIXED_NOREPLACE` over a mapping `EEXIST`, `MAP_32BIT` below 2 GiB, `MAP_SHARED_VALIDATE` with a flag not known `EOPNOTSUPP`; from 1 GiB on the host is asked
  whether it would map as much (its overcommit; `ENOMEM`, where Go ended the run) and the mapping lies below the others; `mremap` to such a size (`realloc`'s) asks about the growth, keeps the old bytes at a refusal and has the host move its pages, so holes
  stay holes. `MAP_DROPPABLE` is `EINVAL`, a named limit. `munmap` past the
  address space is `EINVAL`. `mprotect` with `PROT_WRITE` of a file's mapping made without asks the host: `EACCES` for a shared one of a descriptor not open for
  writing, else the page is writable (a store there ended the run by Go's own fault); the mappings before one refused, or before a hole, are changed, as Linux does. `fsync` and `fdatasync` give the host's answer, a pipe's `EINVAL`, and `EINVAL` for a stream in memory.
  `SS_AUTODISARM` takes the alternate stack from the thread for the handler's time; after a `longjmp` out of such a handler it is armed again, where Linux leaves it off: a named limit.
  `sigaction` keeps the flags Linux knows alone and no `SIGKILL` or `SIGSTOP` in its mask. `futex` checks the word's place, a requeue's counts and `FUTEX_CLOCK_REALTIME`; a wake whose count is 0 or below wakes one,
  as futex_wake counts, but a requeue's 0 none. `clock_getres` is the host's,
  the program's own processor clocks by number (`clock_getcpuclockid`) are its clocks, `sync` and `sysinfo` the host's.
- **What a program is started with and what it writes** (crt-spawn-1224, descriptors-kept-run): the descriptors above 2 its runner was given and that are not
  close-on-exec are the program's, by number, place and flags, from a shell or another ci program (it had none: `EBADF`). The standard ones are the host's files, with their size, places, modes and flags (they were character devices without places; `0<>FILE` is read
  and written; `F_GETFL` said `O_RDONLY` and `O_WRONLY` whatever they were). ci's own harness closes its descriptors before it starts a program (`ci_close`). A `write` of 1 is the host's at once: the runner had a buffer of
  64 KiB between, so a reader of a pipe saw nothing before the program's end, and two programs that ask and answer waited for good. What musl's stdio holds back it holds
  back as under gcc. The standard output and error are copies of the runner's descriptors, since Go ends a process whose write of 1 or 2 is an `EPIPE`, whatever its `SIGPIPE`;
  the runner's own 0 and 1 are `/dev/null` from the start on, so a program's close of its is seen at the other end. The limits: the signals ignored or blocked at the start (`trap '' PIPE`) are not the program's, each has its default action and none is
  blocked (Go has put its own handlers in and unblocked what it needs before crt runs, and a harness started by `nohup` would change a row's answers), nor does another
  program that it execs start with those it ignores or blocks (itself run again does: by a variable of the environment that the start takes away, wait-masks-run); a program that closes 2 does not end that pipe (the runner's fault line goes there); a 0, 1 or 2 closed at the start is `/dev/null`;
  an inherited `O_PATH` descriptor stays a child's though the program closed it; the REPL's C program has the standard three alone, as streams without places.
- **What random programs found** (crt-diff-1224, doc/core/SPEC.md §50.1; each answered differently from gcc's program on Linux 7.3.9). `RLIMIT_NOFILE` starts as the
  host process's (it was unlimited, and `dup2(fd, 1 << 30)` succeeded; first-limits-run); its soft limit is the hard one, since Go's runtime raised it: a named limit. A
  `read` or `write` of 0 bytes at an address no program has is `EFAULT`. `preadv`, `pwritev`, `preadv2` and `pwritev2` are the host's, flags too (placed-io-run): musl's `pwrite` is
  `pwritev2` with `RWF_NOAPPEND`, and without that call one to an `O_APPEND` file or a closed descriptor was `EOPNOTSUPP`; a pipe's with `RWF_NOWAIT` still is, by name.
  A page of a file's mapping past the file's end is a `SIGBUS`, `BUS_ADRERR` with the byte's address, by the way a `SIGSEGV` takes, so on ci, the evaluator, the native emitter and in `--aot` alike
  (map-past-end-run; it was Go's own fault and the run's end), after the protection's `SEGV_ACCERR`, `EFAULT` in a system call; the mapping sees the program's own `ftruncate`,
  `truncate` and `O_TRUNC` at once and the file's growth, by whomever, at the next access. A file that another process makes shorter under a mapping still ends the run by Go's
  fault, and an emulated machine's code gets a `SIGSEGV` there: named limits. A growing `mremap` of a file's mapping is the host's, the file's next pages, a private page's own bytes kept (mremap-file-run);
  a shared anonymous one's pages past the object that it was made with are a `SIGBUS` (they were zeros), also after an `mremap` that made it shorter, where Linux has the old bytes: a named
  limit, as is a hint of `madvise`'s for a part of a mapping, which makes two of it for Linux and so `EFAULT` of an `mremap` over both. `msync` is the host's. `waitid` is over `wait4`'s wait (waitid-kinds-run); `EOPNOTSUPP`, by name: a wait without `WEXITED` when there is a child, and `WNOWAIT` for a stop without `WNOHANG`.
  `renameat2` has `RENAME_NOREPLACE` and `RENAME_EXCHANGE` (rename-flags-run), `RENAME_WHITEOUT` `EOPNOTSUPP`, by name. `O_TMPFILE` is the host's; a link made from such a file is `EOPNOTSUPP`, by name.
  `sigsuspend`, `ppoll` and `pselect6` give the caller's mask back at the first handler's return, as Linux's saved mask is the frame's, so of three signals queued one is handled; they tell a ready descriptor
  before a signal, and an interrupted `select` leaves its sets (wait-masks-run). `linkat`, `renameat2`, `flock` and `ftruncate` give the first of two errors that Linux gives.
  A read of a pipe into a buffer that can be written only at its beginning takes the bytes that fit; Linux gives `EFAULT` and leaves the pipe's bytes when the first of the pipe's own buffers
  does not fit, and crt does not see where those end: a named limit.
  Not in crt, each `ENOSYS`, whatever its arguments: `epoll`, `eventfd` and `socketpair` (the generator's family `absent`): named limits.
- **`fallocate`, `copy_file_range` and `close_range`** (crt-files-1224, file-ranges-run; `ENOSYS` before). The first two are the host's own calls on the descriptions' host files,
  so the modes (`FALLOC_FL_PUNCH_HOLE`, `FALLOC_FL_ZERO_RANGE`, ...) are those of the file system the file is on, and Linux judges the mode, the range, the kind of file and the overlap, in its order; a shared mapping
  sees a hole at once, and one past the end of a file that `FALLOC_FL_COLLAPSE_RANGE` made shorter is a `SIGBUS`, as after `ftruncate`. A place given to `copy_file_range` moves by the count and the description's
  own does not; one that cannot be stored is `EFAULT` after the bytes are copied. A stream crt keeps in memory is a pipe to `fallocate` (`ESPIPE`) and no regular file to `copy_file_range` (`EINVAL`).
  `close_range` closes or, with `CLOSE_RANGE_CLOEXEC`, marks the program's descriptors in their order; `CLOSE_RANGE_UNSHARE` changes nothing in a program of one thread or a vfork child, and is `ENOSYS` beside
  other threads, since crt has one table of descriptors: a named limit. Under TamaGo's syscall, which has neither call, the first two are `ENOSYS`.
- **Zeroing across adjacent mappings**: crt's `Fill` across them is reached by a system call's fixed output alone
  (gettimeofday's timezone: struct-across-run); ci's zero node writes only an automatic or a static object, each in one
  mapping, and musl's `memset` is the program's own stores. `nanosleep` writes `rem` only when interrupted, as Linux does.
- **Page protections** are kept (leftovers row 53, page-protect-run): `mmap`'s `prot` and `mprotect`'s, as x86 reads them (no
  `PROT_READ`, `PROT_WRITE` or `PROT_EXEC`: no access; no `PROT_WRITE`: read-only; else read-write). A store into a read-only
  page and any access to a `PROT_NONE` page is a SIGSEGV at the first byte refused, its `si_code` `SEGV_ACCERR` (an unmapped
  byte's `SEGV_MAPERR`; a store into the static read-only storage `SEGV_ACCERR` too); a handler that cures it by `mprotect`
  and returns has the access made again (the 12-22 sweep's run/a13.c, rvclr-a13.c: 5). `mprotect` splits a mapping it covers
  in part and answers as Linux's do_mprotect_pkey, in its order (mprotect-edges-run, the review of ccdadab15a, L1 and M2):
  `EINVAL` for both `PROT_GROWSDOWN` and `PROT_GROWSUP`, then for an address not page-aligned; 0 for a length of 0; the length
  rounded up to whole pages (a length of 1 protects the page), `ENOMEM` for an end that wraps; `PROT_SEM` accepted, any other
  bit past `PROT_READ`, `PROT_WRITE` and `PROT_EXEC` `EINVAL`, a single GROWS bit too (no mapping of crt's grows); `ENOMEM` at
  the first unmapped page, the pages before it changed; a system call's buffer in a page it may not write (or read) is its
  short count or `EFAULT` as above. A growing `mremap` moves the mapping's protection with its pages; a range of two
  protections (two mappings to Linux) is `EFAULT` (mremap-protect-run, the review of ccdadab15a, M1). Its lengths' edges are
  `EINVAL` with nothing unmapped, as Linux's raw `mremap` answers: a length that rounds to 0 (an old one of 0 is a shared
  mapping's alone) or one past the user address space, 47 bits (mremap-huge-run, the review of 2dc6514e3e; musl's wrapper
  answers `ENOMEM` itself for a new length past `PTRDIFF_MAX`). `PROT_EXEC` is kept beside them, a slab's X, for the machine
  emulators alone (emu-protect-1223: crt the one keeper of the pages' protection, emu's fetch asks X): no access of crt's
  reads it, so a C program's answers are the same with it and without, a mapping split where only `PROT_EXEC` changes included
  (mprotect-exec-run).
- **Where `mmap` maps** (native-windows-1223; mmap-side-by-side-run): an anonymous mapping of under 64 MiB with no address
  asked goes beside the one before it, in the lowest hole an unmapping left that holds it, or after the last; its bytes are
  zeros either way. Private neighbours of one protection are one slab to crt, as they are one VMA to Linux; a shared one stays by itself, as
  each is an object of its own there (an `mremap` across two is `EFAULT`). So an
  access that overruns one mapping may land in the next, as on Linux, where until then a page nothing was mapped in lay between
  any two and the access was a fault. `CI_MMAP_APART=1` maps as before (each by itself, that page after it), for a run
  that looks for such overruns: the 30 or so programs of test/c/run that map or protect pages answer the same both ways.
  Hosts other than Linux always map so.
- **Go's bytes in the program's memory** (crt-pin-1225): the core's pins (`bound.pin`) and pyctypes' `from_buffer` map a Go array with no copy
  (`Mem.MapGo`), each in a slab of its own in a region of its own (`PinBase`, the 1 TiB below `MapBase`), an unmapped page on either side.
  Such a slab is never joined with a neighbour. `munmap`, `mremap`, `mprotect`, `MAP_FIXED` and an `madvise` that drops pages answer
  `EOPNOTSUPP` over one, since Go goes on using the bytes. Before, a pin took a mapping of `mmap`'s and put Go's bytes in its slab, and once
  neighbours were joined (native-windows-1223) the slab was crt's again: C wrote elsewhere and Go read zeros, in silence; a pin that ended
  inside a page also gave the next mapping an address inside a page. Whoever keeps a slab over a later mapping takes `Mem.Kept`.
- **The stack**: each thread's stack is 8 MiB (the reference's default limit); a call beyond it traps as `SIGSEGV`. A thread's
  stack is the run of adjacent mappings below its top (Mem.StackLo: a stack of several mappings is one,
  thread-stack-two-maps-run), its guard page among them: a frame's access into the guard is a fault there, `SEGV_ACCERR` to
  the program's handler on its `sigaltstack`, as Linux's, and with no handler the program's end, 139 (stack-guard-handler-run,
  stack-guard-default-run, the review of e2b2989a27, S1). Frames are allocated downward; comparing addresses of different
  objects is undefined (§13).
- **Object representations** are bytes (6.2.6): a `char *` walk over any object, `memcpy` of structs
  holding pointers, unions that pun types, all see the bytes the reference lays out (§12.3), since
  layout, not the address values, is the observable part.
- **Address values** themselves differ from the reference's (the reference randomizes them per run):
  output that prints addresses is compared on status only (CS14 (a)'s `-O0`/`-O2` disagreement rule
  catches it).

### 12.2 Representations

| type | size | align | representation |
|---|---:|---:|---|
| `_Bool` | 1 | 1 | 0 or 1; another stored value read as `_Bool` is undefined (§13) |
| `char`, `signed-char`, `unsigned-char` | 1 | 1 | `char` is signed (gcc on x86-64; `-funsigned-char` in `:args` changes it), two's complement |
| `short` | 2 | 2 | two's complement |
| `int`, `unsigned` | 4 | 4 | |
| `long`, `long-long` and unsigned | 8 | 8 | |
| `__int128`, `unsigned-__int128` | 16 | 16 | |
| `(bit-int N)` | 1 for N ≤ 8, 2 ≤ 16, 4 ≤ 32, 8 ≤ 64, else 8·⌈N/64⌉ | as its size up to 8, else 8 | the psABI's: two's complement, the unused high bits of the last unit unspecified on store (gcc 15.2 measured: `_BitInt(129)` is 24 bytes, align 8; `BITINT_MAXWIDTH` 65535) |
| `float`, `double` | 4, 8 | 4, 8 | IEEE 754 binary32, binary64 |
| `long-double` | 16 | 16 | x87's 80-bit extended, as the reference's (§12.5) |
| `_Float128` | 16 | 16 | IEEE binary128 (in software, §14) |
| `(complex T)` | 2·T | T's | real then imaginary |
| `_Decimal32/64/128` | 4, 8, 16 | 4, 8, 16 | BID encoding (in software, §14) |
| pointers | 8 | 8 | the address |
| `wchar_t`, `char16_t`, `char32_t` | 4, 2, 4 | 4, 2, 4 | `int`, `unsigned short`, `unsigned` |
| `size_t`, `ptrdiff_t`, `intptr_t` | 8 | 8 | `unsigned long`, `long`, `long` |
| `max_align_t` | 32 | 16 | musl's `struct { long long __ll; long double __ld; }`, as the reference's; `malloc` returns 16-byte aligned blocks (mallocng's unit) |

Floating-point: `FLT_EVAL_METHOD` 0 (each operation rounds to its type), round to nearest, IEEE 754
arithmetic (Annex F) for `float` and `double`, x87's in software for `long double` (§12.5).
The floating environment (`fesetround`, exception flags) is CS34's: round to nearest only (CS34 (a)). `fesetround` of another mode,
and `fesetenv` of an environment with another rounding, answer -1 and change nothing, as C has a mode that cannot be set
(7.6.4.2; c-left-3-1223: they answered 0, `fegetround` gave the new mode, and `float`, `double`, `rint`, `nearbyint` and `lrint`
went on to nearest). `feupdateenv` answers as `fesetenv`
did (arbace.c.run's patch-feupdateenv, c-silent-2-1223): musl's own does not look and gives 0. The software formats have all
four modes in crt; a unit's own fixture turns them by musl's internal `__fesetround`, no program's name. A native executable's
two units have the four modes, and its `fesetround` answers 0 for each (arbace.kernel.native.exe). test/c/run/fesetround-refused.c;
gcc.dg/bitint-31.c, which does not read the answer and asks `_BitInt`'s conversions in each mode, is class `fenv`'s.

### 12.3 Layout

The SysV x86-64 psABI's, which gcc follows (cc's `abi.go` holds the same tables for linux/amd64):

- A struct's members at increasing offsets, each at the next offset that satisfies its alignment; the
  struct's alignment is its members' greatest, its size a multiple of it; a union's size is its largest
  member's rounded to its alignment.
- **Bit-fields** are allocated in units of their declared type's size, packed from the least significant
  bit, never straddling a unit's boundary for their type (a field that does not fit starts the next
  unit); `T : 0` ends the unit; an unnamed bit-field does not affect the struct's alignment; plain `int`
  bit-fields are signed. Measured: `struct { char a; int b : 3; char c; }` has size 4, `c` at 2.
  **A bit-field's type** (c-silent-4-1223): gcc gives one narrower than its declared type a type of its own of as many bits (c-decl.cc's
  finish_struct, c_build_bitfield_integer_type), `int`, `signed char`, `short` or `long`, or unsigned, where it is as wide as that. The
  checker's `field-type` gives it, `{:k :bitint :n 40 :u true :bitfield T}`, and every result keeps it: `~s.b`, `(s.b - 3) * 2`, a comma's,
  a conditional's, an assignment's, a `switch`'s, `typeof(s.b + 0)`'s; the greater precision is the common type, a _BitInt less than such a type of its
  own precision; narrower than int it promotes to int. It matches no `_Generic` association but itself; its size is its machine mode's. ci had
  the width for an operand that is the field itself alone. A `_BitInt` field promotes to its declared type and a `_Bool` stays one. C2r and cgo
  read the declared type, as before (`declared-results`). C++'s fields have their declared type by its standard, and its front its own checker.
  test/c/run/bitfield-types.c.
- A **flexible array member** adds no size beyond the alignment it imposes. An object of static storage whose initializer sets it
  (GNU) is as large as the initializer, designated, braced or not (after-tag 264; build.ae's `flex-extra`). An automatic one whose
  initializer gives the member an element is refused, gcc 15.2's error "non-static initialization of a flexible array member"
  (after-tag 271; main's run of `struct X x = { 1, { 2, 3, 4 } };` in a function; check.ae's `flex-init`, the walker's count): the
  elements would lie past the object's storage. gcc refuses it designated, in elided braces, as a string, with empty braces (any
  initializer of the member, `{}` too: the walker's `:flex-given`) and in a compound literal in a block, and takes a `constexpr`
  one (queue 884: main's runs of data/880/for-gcc/271-flex; ci did not refuse the empty braces nor the compound literal). A
  `static` compound literal and one at file scope are static (gcc's source; their runs owed, the branch author's
  .tmp/for-main/884/run/). Of any object, a flexible array member given an element below the object's own members (a union's
  member's, a structure member's, an array element's) is refused, gcc 15.2's "initialization of flexible array member in a nested
  context" (879's review 6 (a): main's run of fx1.c; c-typeck.cc's pop_init_level, constructor_depth above 2), and a string for
  one in an array's element (process_init_element's in_array_p); a string for one in a union's member is taken (check.ae's
  `flex-init`, the walker's `*iw-levels*`). gcc's runs agree on each of data/880/for-gcc/271-nested (queue 884); an automatic
  object's member in a nested context has both errors, the nested context's first (n6.c).
- **Enumerated types**: with a fixed underlying type, that type (over `bool` a value enters as a `_Bool`'s does, `!= 0`, a pointer's too: `chk/bool-type?`, enum-bool-1224,
  `test/c/run/enum-bool.c`, `test/c/refused/enum-bool.c`); else gcc's choice from the values (values needing 65 to 128
  bits: `unsigned __int128`, or `__int128` when one is negative, gcc 15.2's c-decl.cc finish_enum 10175-10205 with
  c-common.cc's c_common_type_for_size; queue 826, after-tag 42, `test/c/run/enum-wide.c`: `enum { A = -1, B =
  0x8000000000000000 }`, `long` in ci before, is `__int128`; an implicit value past a 64-bit predecessor's type is computed
  in `__int128` or `unsigned __int128` of the predecessor's signedness, as build_enumerator does (10506-10530; refused
  before); up to 64 bits):
  `unsigned int` when none is negative and all fit, `int` when some is negative and all fit, else
  `unsigned long` or `long` (measured: `enum { A0, A1 }` is `unsigned`, its constants `int`;
  `enum { X = 1, Y = 0x100000000 }` is `unsigned long`). **The constants**: inside the braces `int` for a value int holds, else
  their expression's type; after them, once one of the list is outside int's range, all of the enumerated type, in every
  standard: C23's rule, which gcc 15.2.0 takes with -std=gnu89 to gnu23 alike (measured, kread-1226; ci took it for C23
  alone, so in gnu11 `enum { A, B = 0x80000000u }`'s A stayed `int` and `x & ~A` of a long kept the bits gcc clears;
  `test/c/run/enum-consts.c`, CI_FAULT enum-consts).
  **Packed** (GNU's `packed` after `enum` or after the list's `}`, queue 816, K3-D5): without a fixed underlying type, the
  narrowest of `signed`/`unsigned char`, `short`, `int`, `long` holding the values, signed when one is negative (gcc 15.2's
  c-decl.cc `finish_enum` with `TYPE_PACKED`): `enum { A, B = 255 } __attribute__((packed))` is `unsigned char`, size and
  alignment 1; `-1` and `128` need `short`. A fixed underlying type keeps its own; the constants stay `int` when all fit it. The forms keep the
  attributes after `}` as the declaration's `:c/type-attrs`, which the checker gives the enumeration being defined there (so
  `} const __attribute__((packed))`, which gcc gives the declaration, reads as packed too); a member's `packed` before the
  specifiers stays the member's, and a defined function's result type is the enumeration so packed. `-fshort-enums` is not
  read. Measured from gcc's source, its run owed: `test/c/run/packed-enum.c`.
- `#pragma pack(n)`, `__attribute__((packed))`, `aligned(n)`, `alignas` change the layout as gcc does.
  Under `#pragma pack` a bit-field lies from its own first byte, however many units it crosses; a named one aligns the record by its type as far as the pack,
  `packed` or not; a zero-width one's own `aligned` is not cut to the pack (gcc's update_alignment_for_field; c-silent-2-1223, 174 random records:
  test/c/run/layouts-random.c). The state is gcc's (c-pragma.cc; c-silent-3-1223, test/c/run/pack-spellings.c): the one in force at a record's `}` lays it
  out, so a pragma among the members counts and stays after them; `push` alone or with a name keeps the limit, `pop` with a name goes back to its
  push, `pack(0)` is none, and what gcc warns of and ignores (`pack(3)`, `pack(1+2)`, a macro's name) changes nothing (C++'s front reads it by the same function,
  arbace.repr.c.pp/pack-step). A bit-field of a type aligned past its size (`typedef int A8 __attribute__((aligned(8)))`) starts at that alignment,
  each one, unless its width is 8, 16, 32 or 64 and it stands aligned for it (excess_unit_span and layout_decl). C++'s front refuses such a field by name.
- `__attribute__((ms_struct))` lays a structure out as gcc's documented Microsoft layout (x86 type attributes, `-mms-bitfields`):
  bit-fields share a unit of their type's size only while the types' sizes agree and the next one fits; a new unit at the type's
  alignment (1 when packed, capped by `#pragma pack`); an unnamed bit-field's type aligns the record; a zero-width bit-field ends
  the run it follows and aligns the record and the next member to its type, and is ignored after a non-bit-field. `gcc_struct`,
  the default here, undoes it (of the two, the first written wins); `-mms-bitfields` itself is refused by name (below). Measured:
  `test/c/run/ms-struct.c`.
- **gcc's options the read does not model are refused by name** (K1, crops-silent-2-1223, and its review's F2; the one table built as
  recommended, not ruled by the user): one table,
  arbace.repr.c.host's `unmodelled-options`, a row an option with the crops that refuse it and why. `-mms-bitfields`,
  `-fpack-struct` (and `=N`), `-fshort-enums`, `-mlong-double-64`, `-mlong-double-128`, `-m96bit-long-double`,
  `-m32`, `-mx32`, `-m16`, `-mabi=ms`, `-fpcc-struct-return` (every aggregate returned in memory) and `-fsso-struct=big-endian`
  (C only, as gcc's; its attribute's form the checker refuses) change a type's size, its layout or the calling convention, which
  the forms do not carry; `-mpc32`, `-mpc64` and `-mfpmath=387` (or `both`, `sse+387`) x87's arithmetic, where ci computes in
  SSE's precision. The read refuses a file given one (`read-refused option`, class `abi`) where it dropped the option and ci ran
  the program in another meaning. Their defaults are taken. C++'s own route refuses the same rows but `-I-` and
  `-fsso-struct` (arbace.cpp.codegen's `gen-file`; the auto route gives such a program to clang), and `-funsigned-bitfields`,
  which it does not model.
- **Every option is judged by an allow-list** (c-options-1223, D1-D7; built as recommended, not ruled by the user): no option
  is dropped. arbace.repr.c.host's `option-verdict` reads gcc 15.2's own option records (test/c/gcc-options.edn, generated
  from the pinned tarball's x86_64-linux `.opt` files by `bin/repr-c gcc-options`, checked by `--check`: a record's class,
  Warning, Optimization, Param, its arity and whether it is one variable) and gives each spelling one of three verdicts, the
  first row that matches deciding (`unmodelled-options` above, then file-config's own branches, then `option-rules`):
  - *modelled*: kept in `:args`, so the reference is given it (bin/lib/ci/record-ref) and a read configured again from the run
    list's line (`list-args`, `list-opts`: arbace.c.run's nodes-list, cf2g's compile-list) is the read's (D1): the standard,
    `-D`, `-U`, `-I` and the directory flags, `--embed-dir`, `-O`'s levels (`__OPTIMIZE__`, `__OPTIMIZE_SIZE__` for `-Os` and
    `-Oz`, `__NO_INLINE__` kept under `-fno-inline`), the char and bit-field signedness, `-trigraphs`, `-fpreprocessed`,
    `-pedantic`, `-Wpedantic`, `-pedantic-errors`, `-fpermissive`, `-Wno-implicit-int`, the `-Wno-` of the C23 and C2y
    compatibility pedwarns, `-fno-builtin` (and `-fbuiltin`), `-fwrapv`, `-fwrapv-pointer`, `-fno-strict-overflow` (ci's own
    rule), `-ftrapv` (§13.2: the abort gcc's code makes, ftrapv-1224; the reference is given it too), and `-fexec-charset=` (the read judges no character constant; a run refuses it). Every
    `-D` and `-U` acts, in their order, after what the other options define, wherever they stand, as gcc's: `-U__OPTIMIZE__ -O2` leaves
    `__OPTIMIZE__` undefined (c-front-1230; test/repr/c/pp-answers/orders, fault `macro-in-place`);
  - *modelled by gcc's macros* (D5): an option whose whole effect on what ci computes is a set of predefined macros, plus
    effects ci already has (no builtins, inlining off), given its macros by gcc's own `-dM -E` difference
    (test/c/gcc-macros.edn): `-ffreestanding`, `-fpic` and its kin, `-pthread`, `-fexceptions`, `-fstack-protector*`,
    `-fcf-protection`, `-march=` and `-mtune=`, and the x86 ISA options (a builtin ci lacks is refused by name when called).
    While that file records no answer for a spelling, the spelling is refused; one recorded without a change is taken; one gcc
    refuses (`-mtune=i686` on x86-64) is refused with gcc's words; one that changes `__BIGGEST_ALIGNMENT__` (`-mavx`'s 32,
    `-mavx512f`'s 64) is refused, since `_Alignof` of a wide vector follows it (a bare `aligned` is 16 whatever the option). The file is main's run of
    bin/lib/repr-c/gcc-macros with the pinned gcc and g++ 15.2.0 (Alpine 15.2.0-r9, the oracle tier's, never at check time);
    a read for the text's sake (`bin/repr-c read` and its round trip, the attached read's `:text`; arbace.repr.c.host's
    `text-config`, c-reds-1230) takes such an ISA option, and `-finstrument-functions`, `-ffast-math`, `-frounding-math`,
    `-fsignaling-nans`, `-mfpmath=387`, `-mpc64`, `-fpack-struct`, `-fprofile-generate` and `-Werror`, by the macros measured for it, since the
    forms and the print hold nothing else of it (`c/file`'s `:args` keep the option); `read` names the option on the standard error, and every run, check and
    compile refuses it as before (`-fopenmp`, a language the read does not read, and an option that changes a constant's type
    are refused by both);
    Alpine's own `_FORTIFY_SOURCE` 2 from `-O1` up is left out (host's `alpine-macros`; GCC's gcc defines none, as main
    ruled, not ruled by the user), and its baseline holds Alpine's default `-fPIE`'s `__PIE__`;
  - *modelled for the builder*: `-fgnu89-inline` and `-fno-gnu89-inline` (built as recommended, not ruled by the user): their macros
    (`__GNUC_GNU_INLINE__` or `__GNUC_STDC_INLINE__`) and the unit's `:gnu89-inline`, which arbace.c.build's `inline-only`
    takes over the standard's default (an `extern inline` definition emits no body); `-fcommon` and `-fno-common`, the unit's
    `:common` (crops-silent-2-1223);
  - *taken*: changes nothing a UB-free program computes or the dg judge compares, so left out of `:args` and the reference's
    arguments: gcc's Warning class (the dg judge compares error lines only), Optimization class (ci gives `-O0`'s answers),
    Param class, dumps, reports and debug information, the defaults of x86-64 Linux restated (`-m64`, `-mlong-double-80`,
    `-mfpmath=sse`, ...), code generation and the link (`-mno-stv`, `-flto`, `-Wno-psabi`, ...), and the preprocessor's output
    form (`-P`, `-M`, `-fdirectives-only`);
  - *refused by name*, the file a refusal of class `option` with the option and its kind: gcc's arithmetic past IEEE's
    (`-ffast-math` and its parts, `-Ofast`, `-fexcess-precision=`); `-frounding-math` and `-fsignaling-nans`, since ci folds
    what gcc then leaves to run time (an inexact `long double` operation's `FE_INEXACT`, a signaling NaN constant folded
    quiet: op-fcv-1223's rules; `native-obj --hosted` alone takes `-frounding-math` and folds nothing that rounds, `arbace.c.check/*rounds*`, doc/core/KERNEL-NATIVE-SURVEY.md §17); instrumentation (`-finstrument-functions*`, `-fsanitize=`, coverage; `-pg` and its kin are read, and refused by every road but c2r's object, doc/core/SPEC.md §15.64); which diagnostics
    are errors (`-Werror*`, `-Wno-error=`, the `-Wno-` of gcc 15's permerrors but implicit int's); a language, dialect, search or
    character set the read does not read (`-traditional-cpp`, of which only the C23 directives' absence was modelled;
    `-include`, `-imacros`, `-undef`, `-x`, an input character set other than UTF-8); options handed
    to another tool (`-Wl,`, `-Xlinker`, ...); the build host's processor (`-march=native`); a standard gcc's C has not
    (`-std=c++20`); a Separate option without its argument; an option no row names, or not gcc's.
  A judge of a compile's diagnostics alone (the dg route's compile and preprocess tests) reads with `judge-config`: the refused
  options only a run would notice are taken there, `-finstrument-functions*` and an ISA option that raises the largest alignment
  (its macros and `:biggest-align` given to the read); every other reader refuses them still (c-reads-1224, built as recommended, not
  ruled by the user). `-frounding-math` stays refused there too: gcc then takes no inexact constant. `-nostdinc` is modelled:
  no standard directory, none of stdc-predef.h's macros.
  The last spelling of one variable wins (D3: `-O2 -O0` is `-O0`, `-mfpmath=387 -mfpmath=sse` is SSE's, `-fwrapv -fno-wrapv`
  is neither), each spelling of an accumulating one counts (`-D`, `-Werror=`); a Separate option takes its next word (`-isystem
  DIR`, `-MF FILE`, `--param N=V`). The dg route's preprocess tests refuse as its compile tests do. C++'s code generator
  (arbace.cpp.codegen's `gen-file`, D6) refuses by the same table's `:cpp` column: g++'s standards, C++'s own options
  (`-fno-rtti`, `-fstrict-enums`, ... the ones its run lists keep), g++'s `-dM` differences (test/cpp/gxx-macros.edn) where they
  are not gcc's, and an option of C's alone taken, as gcc warns and ignores it (and the other way round). C++'s run lists
  (bin/lib/cppi/lists.bash's `cppi_opts`) keep their named options and drop the rest on both sides, but the ones the run route
  refuses by name (below).
- **C++'s run lists and run route** (c-options-cpp-1223, main's rulings, built as recommended, not ruled by the user): the
  lists read every `dg-options` and `dg-additional-options` directive of a test in DejaGnu's order (bin/lib/cppi/dgopts.awk:
  quoted, braced or one bare word; `dg-options` replaces the flags so far, `dg-additional-options` appends), a target-selected
  one counted when its selector holds on the reference host, read as GCC's target-supports-dg.exp reads it (619-760; the
  reader's CP1): `target WORD` an effective-target keyword, `target {E}` E's selector expression (`! A`, `A && B` or `A || B`,
  two or three elements exactly; one braced word, `{ c++11 }`, that word again, a keyword or a triple: the reader's CP1R), any
  other list (`target A B`, `{ A B }`, `{ A && B && C }`) target triples, matched against the host's triple and never a
  keyword; `c++NN`, `c++NN_only` and `c++NN_down` at the flags so far
  (check-flags: their `-std=` words, neither `-ansi` nor `--std=`, else the run's own standard); the other keywords from
  test/cpp/dg-targets.edn, then test/c/dg-targets.edn (a selector neither decides fails the list by name when it would change
  the program's STD or ARGS); `-ansi` is `c++98` in the STD column, `--std=` is `-std=` (g++'s driver), and the last of them
  wins. The run route refuses by name, before either route
  (bin/lib/cppi/route.bash's `cppi_run_refusal`, the row `option-refused OPTION: WHY`, test/cpp/divergences.edn's `permissive`
  and `option-refused`): `-fpermissive` (errors made warnings, which our front end does not know), an `-fabi-version=` other
  than g++ 15.2's default 20 (0 is the latest; a larger one is warned of and 20 used: c-family/c-opts.cc) and an
  `-fabi-compat-version=` other than 13, `-fnew-ttp-matching` and `-fno-new-ttp-matching`, `-fno-implicit-templates`, an `-O`
  level in a program whose code (its comments and literals aside, bin/lib/cppi/code.awk) names `__OPTIMIZE__` or
  `__NO_INLINE__` (neither side is given an `-O` level, the judge's `-O0` is
  C's rule), `-fno-threadsafe-statics` in a program whose code names threads, `-funsigned-bitfields` (a layout, as the table has
  it), the sanitizers' `-f(no-)sanitize` spellings and the rest of the table's instrumentation row (`-fprofile-arcs`,
  `-ftest-coverage`, `--coverage`, `-fprofile-generate`, ...: a run with no report or profile is not the test the option asks
  for), and the last of `-frange-for-ext-temps` and `-fno-range-for-ext-temps`, or of `-fstrong-eval-order`,
  `-fno-strong-eval-order` and `-fstrong-eval-order=`, when it is not the program's standard's default (range-for temporaries
  extended from C++23, the evaluation order `all` from C++17 and `some` before: c-family/c-opts.cc); one that is the default is
  taken, left out of ARGS as the default ABI's spellings are. `-Wabi=N` is taken (a warning's): besides its warnings it moves
  only the default of the ABI compatibility aliases (c-family/c-opts.cc), symbols no program calls. The table's `:cpp` column agrees: those refused
  (`:abi`, `:meaning`, `:link`), `-fstrict-enums`, `-fno-threadsafe-statics`, `-fdelete-null-pointer-checks` and the default ABI's
  spellings taken, `-fconcepts-diagnostics-depth=` a diagnostics' option. An alias whose target takes an argument from it
  (POSARG or NEGARG: `-faligned-new` is `-faligned-new=1`) goes back to the row that names its own spelling, when one does.
  The two sides read one rule, each spelling matched whole (the reader's CP3): the lists keep `-faligned-new=N` with the
  family's spellings (clang's route is given it, the table's family row models it), and the table's `:std-default` rows take
  the range-for temporaries' and the evaluation order's spellings at the standard whose default they are and refuse them at
  another (`:meaning`), at the program's standard on our route (arbace.cpp.codegen/gen-file) and at g++ 15.2's `gnu++17` when
  none is given. A libstdc++ program runs here at `-O0`, where libstdc++.exp gives each test without an `-O` level `-g -O2`
  (libstdc++-v3/testsuite/lib/libstdc++.exp 323-325): c++config defines `_GLIBCXX_ASSERTIONS` when neither `__OPTIMIZE__` nor
  `_GLIBCXX_NO_ASSERTIONS` is defined (libstdc++-v3/include/bits/c++config 601-603), so each such program runs with the
  library's assertions, which the testsuite's own run lacks. A named limit, no corpus row affected today: a g++.dg file that
  mentions `-std=` anywhere runs in DejaGnu with no base standard (g++-dg.exp's g++-dg-runtest; cxx_default, c++17, where
  its directives give none), while the lists decide `c++NN` selectors at the list's input STD (the dg-do selector's).
- **The allow-list after a300's review** (c-options-1223; each built as recommended, not ruled by the user): an alias
  has its target's verdict, read from gcc's own Alias records (test/c/gcc-options.edn's ALIAS column, a target the one
  record of its opt_enum name, mangled, that has an enum name, neither an Alias nor an Ignore, as opth-gen.awk gives them:
  `--optimize` is `-O`, `--pedantic` is `-Wpedantic`, `-freg-struct-return` is `-fno-pcc-struct-return` by NegativeAlias), and
  file-config reads it as its target. A row never takes or models a spelling gcc's records lack (`-fno-trivial-auto-var-init`,
  an error of gcc 15). Under `-pedantic-errors` a pedwarn's `-Wno-` (`-Wno-pedantic`, `-Wno-vla`, `-Wno-long-long`, ... host's
  `pedwarn-warnings`: the options of the pedwarns of gcc's C front end and libcpp that are on by default or by `-pedantic`,
  and `-Wno-c90-c99-compat` and `-Wno-c99-c11-compat`, which suppress every pedwarn_c90 and pedwarn_c99 pedwarn) takes
  an error away and is refused; alone it is a warning's; no corpus gives one, so the dg route and the run route refuse
  it alike. For C++, g++'s errors by default turned off (`-Wno-narrowing`, `-Wno-changes-meaning`, `-Wno-template-body`,
  `-Wno-delete-incomplete`) are refused, `-I-` is refused as for C, and an option modelled by gcc's macros is refused by
  name until C++'s route applies the macros (c-options-cpp-1223). Two ISA options on one line (ix86_isa_flags' records,
  `-march=`; one taken, as `-m64` or `-march=x86-64`, the host's defaults restated, is none, a taken `-mno-X` one only
  where another's measured delta defines X's macro, `__X__` (`-mno-sse4`'s `__SSE4_1__`, `-mno-3dnowa`'s `__3dNOW_A__`,
  else the whole delta of `-mX` where it lacks `__X__`), which it takes back, or where X or the other is unmeasured;
  `-mno-xsave` always one, its UNSET mask every AMX feature's while only `-mamx-tile` implies XSAVE) are refused by name
  unless gcc's `-dM` measured that pair (a key of gcc-macros.edn's :checked): the deltas measured alone do not add up
  (`-mavx2 -mno-avx` keeps neither `__AVX2__` nor `__AVX__` in gcc). `-ftrapv` and `-fwrapv`: judged on the order given
  before the families' last spellings (opts.cc 3357-3372: a later `-fwrapv` or `-fno-strict-overflow` clears `-ftrapv`,
  whatever follows in their families, and a later `-ftrapv` clears `-fwrapv`). `-fno-strict-overflow` is both of its options, so a later
  `-fno-wrapv` leaves `-fwrapv-pointer` of it, a later `-fno-wrapv-pointer` `-fwrapv`, and a later `-fstrict-overflow` none (gcc 15.2 and 16.2 run).
  `-ffp-contract=` is taken: the judge is
  `-O0`'s, which fuses nothing. The run route's read ends with the judge's own tail after ARGS, `-O0 -fno-stack-protector`
  (arbace.repr.c.host's `judge-tail`, which bin/lib/ci/record-ref gives gcc too; arbace.c.run's `run-options`, nodes-list
  and cf2g's compile-list), so a file whose options say `-O2` or `-fstack-protector-all` is read without `__OPTIMIZE__` or
  `__SSP_ALL__` as gcc's judge compiles it; the dg route keeps the file's level. C++'s gen-file takes each family's last
  spelling too. `bin/repr-c gcc-options --check` extracts the option files afresh from the pinned tarball each time, found
  at its pin's place (test/c/corpora.edn's :fetched-into, the main checkout's too) and never fetched: a check never fetches,
  and an absent tarball fails by the pin's name, naming `bin/repr-c gcc-tarball`, the verb that fetches, which checks the
  download's digest before it takes the place and leaves no part; and is the oracle tier's step c-gcc-options.
- **Two former false passes, now refusals** (c-options-1223's record rows): torture-execute/eeprof-1.c (`-finstrument-functions`:
  the option was dropped on both sides, gcc's code and ci's both abort, status 134, where the test means exit 0 with its option;
  the reference, given the option now, ends 0, and the file stays refused by name, built as recommended, not ruled by the user) and
  torture-execute/pr39501.c (`-ffast-math`, dropped on both sides).
- **One reading of the options for every road** (c-options-1224, main's rulings, built as main ruled, not ruled by the user): ci,
  the evaluator, the native executable and cf2g's AOT read a file by arbace.c.run's `read-unit`, c2r and cgo by
  arbace.kernel.cstruct's `read-tu`; both now take the unit's options past the checker from one function, `unit-options`
  (`:no-builtin`, `:common`: file-config's `:args`, each family's last spelling in place; `:no-builtin` by the last of `-fbuiltin`,
  `-fno-builtin`, `-ffreestanding` and `-fhosted`, gcc's one `flag_no_builtin`, so `-ffreestanding -fbuiltin` and `-fno-builtin
  -fhosted` expand the builtins, `-fhosted` kept in `:args` for it: a1385's reading; cgo's tier of a unit without main,
  arbace.kernel.cgo's `plain-only`, reads `:no-builtin` too), refuse by one, `run-refusal` (`-fexec-charset=`,
  the execution character set, its last spelling, but UTF-8 in any spelling gcc takes: `read-refused option`), and c2r's
  `tu-options` reads plain char's signedness and the builtins from the checked unit. Before, c2r and cgo read the raw list:
  `-fno-signed-char` printed a signed char, `-funsigned-char -fsigned-char` an
  unsigned one, `-fno-builtin -fbuiltin` and `-ffreestanding -fhosted` turned the builtins off, `-fexec-charset=` was translated in
  UTF-8 and `-fcommon` failed c2r's link. The raise carries `:c.common` and `:c.gnu89-inline` (`-fgnu89-inline` or `-fno-`), there
  alone when the unit has one, so a unit without them raises as before. c2r refuses by name (`c2r-symbol`) a pair (X.c with X.main.c)
  whose two units define one object under `-fcommon`: one object in C, it would be two statics of the crate (arbace.kernel.c2r's
  `translate-pair`, `common-objects`); cgo translates one unit, where `-fcommon` changes nothing. `bin/ci options`
  (test/c/options/rows.tsv: char's signedness, the builtins, `-fexec-charset=`, C90 and C94, `-frounding-math`, gcc 15.2's answers,
  main's runs) and `bin/ci options --roads` (roads.tsv: the spellings of one meaning printed the same by c2r and cgo, or refused on
  both; `-fcommon`'s pair refused by c2r; then arbace.kernel.cstruct's own judge on each row, which links the lowered unit again:
  test/c/options/gnu89-inline.c, an inline `rand` of no other declaration, is musl's `rand` since C99 and its own body under
  `-fgnu89-inline`, so a raise without `:c.gnu89-inline` fails it).
- **A constant of type char is the unit's char's value** (kernel-random-1226). Under `-funsigned-char` ci built `(char)-16`, a constant, as -16; C's value is 240, which
  ci gave for the same conversion at run time. The builder wrapped a constant to its type outside the unit's options. Row `uchar-const` of test/c/options.
- **C90 and C94 read** (c-options-1224): the checker's builtin prelude (arbace.repr.c.parse's `builtin`) held a `//` comment, which
  `-std=c90`, `-ansi` and `-std=iso9899:199409` read as two `/` tokens, so `__builtin_va_list` was unknown and every program with a
  header failed to check; it is a block comment now. `4 //**/ 2` is 2 there and 4 from gnu90 and C99 on; digraphs from gnu90 and C94;
  `inline` an identifier in C90 and C94 alone (test/c/options/std-c90.c, digraphs.c, inline-ident.c). In every ISO mode `asm` is
  an identifier, and `typeof` before C23; both keywords in every gnuNN (arbace.repr.c.parse's `keywords`, gcc 15.2's answers:
  test/c/options/asm-ident.c, typeof-ident.c, typeof-kw.c); `__asm__` and `__typeof__` stay keywords.
- **What each option of main's list does now** (c-options-1224's table): honoured: `-fwrapv` (ci wraps always; gcc folds
  `x + 1 > x` to 1 without it, even at -O0, an undefined overflow), the char signedness spellings, `-fno-builtin`, `-ffreestanding`,
  `-fgnu89-inline`, `-f(no-)common` (c2r: a pair's object of both units refused by name), `-std=`, `-ftrapv` (§13.2); taken,
  rightly: `-fno-strict-aliasing` (ci's answer is the option's), `-finput-charset=UTF-8`, `-fexec-charset=UTF-8` (`UTF8`, either
  case; gcc 15.2: it changes nothing); refused by name on every C road: `-fshort-enums`, `-finput-charset=` and
  `-fexec-charset=` other than UTF-8, `-fpack-struct(=N)`, `-mlong-double-64`, `-m32`, `-ffast-math` and every part of it
  (`-ffinite-math-only`, `-fno-signed-zeros`, `-fassociative-math`, `-freciprocal-math`, `-fno-math-errno`, `-fno-trapping-math`,
  `-funsafe-math-optimizations`),
  `-frounding-math`, `-fsignaling-nans`, `-fno-builtin-abs` (one builtin alone). C++'s run route (bin/lib/cppi/lists.bash's
  `cppi_mean`, route.bash's `cppi_run_refusal`) refuses the same and, since c-options-1224, `-ffreestanding` (g++'s
  `__STDC_HOSTED__` 0, kept 0 by a later `-fhosted`) and `-fno-builtin`, which its lists dropped in silence; `-fno-builtin-abs` it
  takes (g++ calls a program's own `abs` with or without it), and an `-fno-builtin` a later `-fbuiltin` undoes it drops (g++ has no
  `-fhosted`).
- **The Linux kernel's options** (kernel-1226; built as recommended, not ruled by the user; the meanings gcc 15.2's, measured, the rows
  of test/c/options/rows.tsv). C's reads and checker model them; C++'s refuse each by name.
  - `-fms-extensions`: a member that is a structure or union type alone, tagged or a typedef's name, is an unnamed member, its type
    complete (`check.ae`'s `ms-member`); of any other type it declares nothing. Without the option such a member is dropped, as gcc
    drops it, with gcc's pedwarn: the layout differs, and that is C's meaning without it (ms-members.c).
  - `-fshort-wchar`: `wchar_t` is `unsigned short`: gcc's macros, and an `L` constant or string is a `u` one (wchar16.c), signed no more in
    `#if`. Refused with it in C90, C94 and C99, whose reads have no `u` literal.
  - `-fmacro-prefix-map=OLD=NEW`: `__FILE__` and `__BASE_FILE__`, the last map given that fits; two `=` or none are refused.
  - `-mno-sse`, `-mno-sse2`, `-mno-80387`, `-mno-fp-ret-in-387`: their macros, and a unit with a floating or vector value is refused by
    the checker (`no-fp!`), for how one is passed and computed changes. Under `-mno-80387` an object of a floating type that only memory holds
    stands (kernel-survey-1-1226, `fp-stands?`; no-fp-place.c): a static one with a constant for its value, its address, its `sizeof`, and an asm's
    operand whose constraint is memory alone. gcc's rule (i386.cc's `construct_container`) is an error where a value would be in an SSE or
    x87 register, passed or returned; arithmetic becomes soft-float calls, whose arguments are such. Refused here and not by gcc: a copy of one,
    a local one, a member or an element, arithmetic folded outside a static's initializer. Without `-mno-80387` none stands: x87 without SSE
    gives ISO C's constants long double's precision (`ix86_get_excess_precision`). Beside other instruction set options the whole
    combination's macros must be recorded (gcc-macros.edn), as before.
  - `-mcmodel=`: its macro was gcc's default whatever the model; recorded now (code-model.c).
  - `-ftrivial-auto-var-init=zero` and `-fzero-init-padding-bits=all`: c2r's objects alone (doc/core/SPEC.md §15.33); ci, the AOT route,
    cgo and c2r's hosted programs refuse them by name (zero-init-road.c).
  - Taken, with the reason in their row: `-fstrict-flex-arrays=N` (flex-size.c), `-fno-builtin-wcslen`.
- **`-funsigned-bitfields` is modelled** (F1, crops-silent-2-1223, modelled rather than refused as built as recommended, not ruled by
  the user; `-fno-signed-bitfields` its other spelling, the last of it and
  `-fsigned-bitfields`/`-fno-unsigned-bitfields` winning): a bit-field of an integer type is unsigned unless its declaration
  says `signed`: a typedef of plain `int` gives an unsigned one, a typedef declared `signed` (through a chain of typedefs too) a signed
  one, as gcc's grokdeclarator (`explicit_signed_p`, `INTEGER_TYPE`; `C_TYPEDEF_EXPLICITLY_SIGNED`, read back by declspecs_add_type);
  `_BitInt`, `_Bool` and enumerations keep theirs (gcc.dg/bitint-34.c; test/c/judge/unsigned-bitfields-run.c). So are
  `-fno-signed-char` and `-fno-unsigned-char`, `-funsigned-char`'s and `-fsigned-char`'s other spellings (CS133).
- Padding bytes' values: zero in static storage; otherwise unspecified (6.2.6.1), and a struct
  assignment copies them (as gcc's `-O0` code does with `rep movs` or moves of the whole object).

**A volatile aggregate named for its effects alone** (c-volatile-1222, 2026-12-22; test/c/judge/volatile-agg-run.c, gcc 15.2's answers, -O0
and -O2 alike): `*p;` of a volatile structure, union or complex object converts the lvalue (6.3.2.1p2), so it reads the object, which
5.1.2.4 makes an effect; so do `(void) *p;`, a comma's operand, a conditional's arm and a `for`'s first and last expressions, and `({ *p; })`.
Such an expression's node is its address, and ci read nothing until this change: with p null gcc's program dies and ci's ran on.
`for-effect` copies the object to a temporary of the frame. Which objects: those gcc reads. Its gimplifier drops the read of a type
of BLKmode, and `whole-mode` gives that mode on x86-64: a record or an array of 1,
2, 4, 8 or 16 bytes, or whose one member as large as itself has a mode, is read; one with a BLKmode member, a union with an x87 member and
any other size is not. 90 of 91 shapes agree with gcc. The other is `*b;` of a volatile `_BitInt(200)`: ci reads it as it reads any scalar,
gcc drops it by the same accident of its modes. DECISION CS-volatile-1 (not ruled): (a) **gcc's rule, as built**, by decision 86's "drop what gcc
15.2 drops at -O0, and only that"; (b) every volatile aggregate read, as the standard's text reads. *Recommended: (a).*
Every volatile access is marked in the node text, `(vol NODE)`, and a volatile local is memory, never a slot (doc/core/SPEC.md §12.11).

**An object aligned above 16** (c-byval-1222, 2026-12-22; test/c/judge/byval-align-run.c, gcc 15.2's answers at eight offsets of the
stack). A frame of ci is 16-aligned, so such an object takes its alignment less 16 bytes more and its address is rounded up at each
use (`frame-loc!`, `:align-up`). A parameter's bytes are stored by the call at an offset of the callee's frame, which cannot be rounded:
an over-aligned one lands in a place of its own and is copied to the object at entry (`param-spec`, `:param-moves`; until then it was
stored at the offset not rounded and read at the address rounded, so every member read 0 or the frame's bytes). It holds for structures,
unions, 32- and 64-byte vectors, and scalars of a type with an `aligned` attribute whose address is taken; K&R, variadic and nested
functions' too. A compound literal, a VLA and `__builtin_alloca_with_align`'s block have their alignment as well (they were 16-aligned).
A block's end gives its VLAs' room back, a `for`'s after the loop; not where the block calls `alloca` too, before or after: nothing is given back then, as
gcc does (PR 65958; its manual frees what alloca took after the VLA with it), so what alloca gave lives as long as the function (test/c/run/vla-alloca.c).
An alloca that isn't evaluated is no call of it (`calls-alloca?`): in `sizeof` or `typeof` of an operand not of variable size, `_Alignof`, a `_Generic`'s
controlling expression and arms not chosen, `__builtin_constant_p`, `__builtin_object_size`.
An aggregate above 16 bytes stands 8-aligned as a parameter, whatever its type (SysV's stack slot). Not aligned above 16, and seen only
by an address: the temporary of a call's result (`&f ().a[0]`) and va_arg's storage. C++: a class the IR passes `byval` with an
alignment above 8 is copied at entry to an object of that alignment (`arbace.cpp.lower`), its C type being a structure of bytes.
Such a byval passed to a variadic function keeps its alignment (cpp-loud-1224's `byval-ctype`) and stands at a multiple of it, where the
IR's va_arg looks (c-va-align-1224, §7.9; `test/cpp/selftest/silent/abi-int128-va.cpp`, `abi-va-aligned.cpp`).

### 12.4 Values crossing into Arbace

At the REPL (CS20 (a)): integers as `Long` (`BigInt` beyond, `__int128` and `_BitInt` included),
floating values as `Double` (`long double` included), a pointer as a
`CPointer` (its address and type), a struct or array by its bytes on request; `(c/string p)` copies a
NUL-terminated string out of the program's memory. From Arbace: numbers in range, strings copied into a
fresh block. The C program's memory is its own: no Arbace object is ever in it.

### 12.5 `long double` is x87's extended

Since queue 522 (CR3 (a), the user's ruling of 2026-11-22, which reversed CS35's) `long double` is the reference's in eval and
AOT: 16 bytes, alignment 16, x87's 80-bit extended in software (crt's `WType` Float, N 80: a 64-bit significand, exponents to
±16383; `LDBL_MANT_DIG` 64), `(complex long-double)` 32 bytes, the layout of every struct that holds one gcc's, and musl, ci's
libc (C5), read in the same configuration. The operations, the constants' folding and what stays outside are §14's.

Before it (CS35, 2026-10-28: no software x87 arithmetic) it was a type of its own for the checker with `double`'s 8 bytes and
arithmetic, and a program whose run differed from the reference's because of it was in the class `long-double`. The class stays
in `test/c/divergences.edn` as a guard: no program is in it.

## 13. Undefined, unspecified and implementation-defined behaviour

CS10 (a): ci gives the behaviour gcc 15.2's `-O0` code gives on x86-64 where the machine defines one,
traps what the checked mode detects, and the corpora are UB-free by their suites' rules. A program whose
reference runs differ between `-O0` and `-O2` is compared on status alone (CS14 (a)). A difference due to
undefined behaviour is a class `ub` (by design).

### 13.1 Undefined behaviour the machine defines

| behaviour (N3220 J.2) | ci, eval and AOT | measured on the reference |
|---|---|---|
| signed overflow of `+`, `-`, `*`, `++`, conversions to a signed type | wraps, two's complement | `INT_MAX + 1` is `INT_MIN` |
| `x / 0`, `x % 0` (integers) | `SIGFPE`: status 136 | status 136 |
| `INT_MIN / -1`, `INT_MIN % -1`, the same for `long` | `SIGFPE` | status 136 |
| a shift count negative or ≥ the promoted width | the count masked to the width's bits (5 for 32-bit, 6 for 64-bit), as `shl`/`sar` | `1 << 33` is 2 |
| `>>` of a negative value (implementation-defined) | arithmetic shift | `-8 >> 1` is -4 |
| a load or store through a null or unmapped pointer | `SIGSEGV`: status 139; the checked mode reports the C position | status 139 |
| a store into a string literal or a static `const` object | `SIGSEGV` | `.rodata` |
| `abort()`, an `assert` failure | `SIGABRT`: status 134 (musl's `abort`) | status 134 |
| stack exhaustion | `SIGSEGV` at 8 MiB | |
| floating division by zero, overflow, invalid | IEEE results (Annex F: not undefined) | |
| a floating value out of a signed integer type's range converted to it | the "integer indefinite" value of the conversion's width (`INT_MIN` for `int`, `LONG_MIN` for `long`; `SHRT_MIN` for a `long double` to `short`), as `cvttsd2si` and `fistp`: the table below | `(int)1e20` is `INT_MIN` |
| the same to an unsigned type | as gcc's `-O0` sequence gives (`(unsigned)1e20` and `(unsigned long)1e20` are 0; clang 23 gives `9223372036854775808` for the latter): the table below | |

**Floating to integer conversions** (decided, queue 814, review 805's P2; carried as recommended, a non-author's review to
follow). Every source type (float, double, long double) to every integer type follows one table, x86-64's as gcc 15.2's `-O0`
code makes it: gcc/optabs.cc's `expand_fix` over i386.md's patterns (read at gcc-15.2.0.tar.xz's pin, test/c/corpora.edn's
`:gcc-15.2.0`) takes, for a target type, the narrowest signed conversion the source's unit has at least the target's width
(for an unsigned target, wider than it), the target's value its low bits; an unsigned 64-bit target takes the two-step
sequence `x >= 2^63 ? conv(x - 2^63) ^ 2^63 : conv(x)` (an unordered compare, a NaN, takes the second). SSE (float, double)
has `cvttss2si`/`cvttsd2si` to 32 and 64 bits, x87 (long double) `fistp` to 16, 32 and 64. A NaN, an infinity or a value
whose truncation is out of the conversion's range gives its integer indefinite value, -2^(w-1) (Intel's SDM). Its one place
is ci's `fixWidth` (go/arbace/ci/expr.ae), read by ci's `f2i` (float, double) and `X87Fix` (long double, over crt's `Fist`
and `FistU64`), which cf2g's programs, the core's evaluator (the flat table's `w2i`) and cgo's Go call:

| target | float, double (SSE) | long double (x87) |
|---|---|---|
| `long long`, `long` | 64 | 64 |
| `unsigned long long`, `unsigned long` | the two-step sequence | the two-step sequence |
| `int` | 32 | 32 |
| `unsigned` | 64, its low 32 bits | 64, its low 32 bits |
| `short` | 32, its low 16 bits | 16 |
| `unsigned short` | 32, its low 16 bits | 32, its low 16 bits |
| `signed char`, `unsigned char` | 32, its low 8 bits | 16, its low 8 bits |
| `_Bool` | `x != 0` | `x != 0` |
| `_BitInt(N)`, N at most 64 | its container's row (`char` to 8, `short` to 16, `int` to 32, `long` above), its low N bits | the same (a `_Float128`: 64 bits for every N, below) |

`_BitInt(N)`'s row since op-corners-1223: the table answered 32 for each of them, and `(_BitInt(40))1e10`, a value it holds,
was `INT_MIN` (test/c/run/bitint-of-float.c). Past N bits gcc leaves the container's bits (`(_BitInt(5))1000.0` is -24), ci wraps
to N; C defines neither.

So `(short)40000.0L` is -32768 where `(short)40000.0` is -25536, `(long long)-9223372036854775809.0L` and `(long long)1e4000L`
are `LONG_MIN`, `(int)9223372036854774784.0L` is `INT_MIN`. Until then a long double's conversion was crt's `Uint64` (the
truncated value modulo 2^64, a NaN or an infinity 0), where float and double were x86's already (test/c/run/nan-to-unsigned.c,
gcc's run recorded). The oracle tier's C records (test/c/ref-gcc15.edn: gcc's runs, their status, output digest and
first line) hold no run of a program made to show a long double's conversion out of range, so the long double column is
read from gcc's source, not its output; its run is owed to the oracle tier (test/c/run/ftoi-x86.c under gcc 15.2 -O0).
A `_Float128` converts as gcc calls libgcc for it (the 12-22 sweep's row 4; before, crt's `Uint64`, the truncation's low
bits: `(int)(1e10F128 * one)` was 1410065408): `expand_fix` has no TFmode instruction, so a target of 32 bits or fewer takes
`__fixtfsi` or `__fixunstfsi` (a narrower one converted to SImode first, its signedness kept, then its low bits) and a 64-bit
one `__fixtfdi` or `__fixunstfdi`. Those are soft-fp's `_FP_TO_INT`: truncation; out of range, an infinity or a NaN the end
of the range on the operand's sign (an unsigned conversion's 0 for a negative operand) with FE_INVALID; else FE_INEXACT for
a fraction dropped. Its place is ci's `WFix` over crt's `QFix`, which W2I, cf2g's programs, the flat table's `w2i` and cgo's
Go call (the native pilot refuses the conversion, as before; c2r's own translation is its slice's). Control:
test/c/run/q128-to-int.c (its own verdict, which gcc 15.2's run gives too). The decimal types keep crt's `Uint64` (gcc
calls `__bid_fix*`, not modelled), and a narrow `_BitInt` (outside gcc's table) converts as `int` does. The native pilot (doc/core/BACKEND-PILOT.md)
emits the same table: arm64's `gen-f2i` (CR12-P35) and `gen-x87-fix` (the x87 column, from the value's exponent and
significand), amd64's wide class its step (CR12-A13). Each conversion that gives its integer
indefinite value (or the unsigned 64-bit sequence's 0 past 2^64) raises FE_INVALID, as `cvttsd2si` and `fistp` do: crt's
FFlags, set by ci's `cvtt64` and `cvtt32` and crt's `Fist` and `FistU64` (the 12-22 sweep's row 5; before, no flag:
`(int)1e30` with `fetestexcept(FE_INVALID)` 0, gcc's 1); a value truncated into range raises none, and FE_INEXACT is
raised by these conversions, as by ci's double arithmetic, only in a program that asks for the flags (`(fpflags)`, below). The native pilot follows: arm64's `gen-f2i` and `gen-x87-fix`
raise it on their indefinite paths (fcvtzs never runs there); amd64's `gen-f2i` when cvttsd2si's result is the indefinite
value and the operand is a NaN, below the range, or past its upper end, and its `x87-to-int!` from the x87's own IE
(cleared on the u64 path of 2^63 to 2^64); the control `--f2i-no-invalid` drops it. Control: test/c/run/ftoi-invalid.c
(its own verdict, which gcc 15.2's run gives too). This is x86-64's rule on every host; an arm64 C target would need its
own column (A64's `fcvtzs`/`fcvtzu` saturate, a NaN 0; long double there is binary128, libgcc's `__fixtfdi`); none is made.

**A constant's conversion** (decided, queue 814, review 814's H1; carried as recommended, a non-author's review to follow)
follows gcc 15.2's folding by context, read from its source at the pin. gcc's `fold_convert_const_int_from_real`
(gcc/fold-const.cc:2201-2276) truncates a floating constant and gives the value when the type holds it; else (a NaN, an
infinity, a value out of range) it saturates (the bound, a NaN 0) when trapping math is off, and folds nothing when it is
on (2274-2276, -ftrapping-math the default). The checker's `fix-val` (arbace/c/check.ae) is that rule:

| context | gcc 15.2 | Arbace |
|---|---|---|
| an initializer of static storage, explicit cast or implicit conversion | folded with trapping math off (c-typeck.cc:8899-8901 and 9304, c-fold.cc:502-504, fold-const.cc:14085-14095's START_FOLD_INIT): saturated, `(int)1e10` 2147483647, `(unsigned long long)1e20` 18446744073709551615, a NaN 0; a bit-field's to its width (its narrow type, c-decl.cc:9727-9736, c-typeck.cc:12056 and 12167: `int a:3` from 1e10 is 3) | the same: the checker under `*static-init*`, the builder's `static-fix` for an implicit conversion (`static int s = 1e10;`) of a double, q80 or q128 constant (the decimal types' not decoded: they convert as the table above), a bit-field's to its width |
| a constexpr object's initializer | refused: "'constexpr' integer initializer is not an integer constant expression", judged before the fold (c-typeck.cc:8891-8893, check_constexpr_init 9172-9173) | the checker's same error (814's second review, M1: until then saturated as a static initializer's) |
| an automatic object's initializer, any other expression | not folded: the conversion runs, the table above (`(int)1e10` -2147483648) | the same: no value, the conversion's node |
| an enumerator's value | refused: "enumerator value for 'E' is not an integer constant" (c-decl.cc:10373-10386) | the checker's same error |
| a case label | refused: "case label does not reduce to an integer constant" (c-typeck.cc:13043, c-common.cc:2319-2330) | the checker's same error |
| a block's array size | not an integer constant: a variable-length array, its size converted at run time (c-decl.cc:7361, 7409-7416) | the same |
| an enumerator, an array size or a case label inside a static initializer (`static int s = sizeof(enum { Q = (int)1e10 });`) | folded with in_init false, as anywhere | the same: `*static-init*` bound false there (814's second review, L1) |
| a file-scope array's size | refused: "variably modified 'a' at file scope" (c-decl.cc:7404-7408) | refused by the builder ("size of an incomplete type"): the checker has no file-scope variably modified error |

A value in range is folded in every context, a wide one from its exact value (`(long long)9223372036854775807.0L`). A product
by an integer 0 is 0 whatever the other operand (gcc/match.pd:303-304 folds `x * 0` for an x with no side effects in GENERIC):
`enum { E = (int)1e10 * 0 }` and `case (int)1e10 * 0:` are the constant 0, gcc's -Wpedantic pedwarn apart (814's second review,
L3; read from gcc's source, its -fsyntax-only owed to the oracle tier). Until then
the checker folded every such constant modulo 2^w (`(int)1e10` 1410065408 everywhere), which neither gcc's fold nor its run
gives. The controls: test/c/run/ftoi-static.c, ftoi-auto.c and ftoi-vla.c (their own verdicts, gcc's values from its source),
and test/c/refused/ftoi-enum.c, ftoi-case.c, ftoi-constexpr.c and ftoi-file-array.c (gcc's refusals as dg-error directives, judged by bin/ci dg
as test/c/corpora.edn's :ci-refused, in test/c/essential-dg.txt; ftoi-file-array.c's refusal the builder's until queue 838's file-scope variably
modified check made it the checker's, in gcc's words, at task 892's merge; test/c/refused/README); gcc's runs and -fsyntax-only of all seven are owed to the oracle tier. Other integer
constant expressions (a bit-field's width, `_Static_assert`, `alignas`) are not given gcc's refusal: the checker's value is
nil there, which its own rules take.

**A constexpr object's arithmetic** (c-words-roads-2-1224, c-constexpr-ops-2-1225; gcc 15.2's answers at -std=c23): the
checker's `constexpr-status` evaluates the initializer once and gives each operation the marks the one around it passes on or
drops, as gcc does:

- No constant ("initializer element is not constant"), wherever it is evaluated and whatever the object's type: a division or
  remainder by 0, a negative shift count (but 0 by any, and 1 or -1 to the right, which gcc folds: `1 >> -1` is 0), a comma, a
  compound literal that is no constexpr. `0 && 1 / 0`, `1 ? 3 : 1 / 0`, sizeof's operand and what _Generic doesn't choose are not
  evaluated.
- An overflow of a signed `+`, `-`, `*`, `/` or `%` (of `%`, its quotient's; ci wrapped it): "'constexpr' integer initializer is
  not an integer constant expression", for a floating object "'constexpr' initializer is not an arithmetic constant expression".
- What gcc leaves to its later folding: a shift past the type (`1 << 31`, `1 << 40`, `-1 << 1`), and an overflow under a
  comparison, `&&`, `||`, a cast to bool or in the chosen arm of `?:`. No overflow counts in what is computed from it, so
  `(1 << 31) - 1` is taken; an element of a brace list may not be one.
- No integer constant expression, in an operand that isn't evaluated too: an operation on a floating value or an address, a
  comparison of null pointers, an array's element, `!` over an overflow. A floating object takes these.

Beside gcc's verdicts, 19 of 1,182 initializers written for it differ and 47 of 9,500 drawn at random. Still taken though gcc
refuses: `__builtin_strlen ("abc") + 2147483647`, a member read through a constexpr array's element (`constexpr int v =
deep[1].b[0].y;`), an overflow from a member of a constexpr compound literal, some comparisons of
a division by 0 in an unsigned type (gcc drops others of them: `0u > 1 / 0`), an infinity cast to an integer in a floating
object's initializer. Refused though gcc takes: where gcc's folding drops an operand with a division by 0 or a negative shift
count (`(4 / 0) & (1 / 9223372036854775807L)`); `9223372036854775807L >> -1` to a narrower object; and, in a brace list, a few
conditions with a shift past the width in them. The value of a shift past the width stays the masked one of undefined behaviour's
table (`1 << 40` is 256, gcc's constant 0), in a constexpr object too.

The row: test/c/refused/constexpr-ops.c (its mutant CI_WORDS_MUTANT=cxops). Not yet: an
enumerator `1 << 33`, which gcc takes with a warning, the checker refuses ("enumerator value for 'e' is not an integer
constant"), loudly; so too a bit-field's width and a case label with such a shift in it (gcc 15.2 takes both, and refuses an
array's length at file scope).

**A bit-field** converts at run time through its declared type's column, a known difference (review 814's L1): gcc gives a bit-field
the narrow type of its width (gcc/c/c-decl.cc:9734-9736), so `expand_fix` picks the mode of that width. `unsigned u:12`
(HImode) from 3e9L is x87's `fistp` to 32 bits, the indefinite value's low 12 bits 0, and from the double 3e9
`fixuns_truncdfhi2`, a 32-bit conversion, 0; `int s:5` (QImode) from 40001.0L is `fistp` to 16 bits, 0x8000, its low 5
bits 0. Arbace gives 3584, 3584 and 1 (the declared types' columns: unsigned 64 bits, int 32), only for values out of the
narrow mode's range (review 814's p/b1.c).

**`__int128` and `unsigned __int128` targets** are not modelled after gcc (review 814's L3): gcc calls libgcc's
`__fixdfti`, `__fixunsdfti`, `__fixsfti`, `__fixxfti` and their kin, which x86-64 builds from gcc/libgcc/libgcc2.c's
`__fixunsdfDI` and `__fixdfdi` (2135-2163: the high and low 64-bit halves each converted to `unsigned long` by the
two-step sequence, a negative value through the magnitude), so an out-of-range value has no single rule there (by the
source, `(__int128)1e40` would be 0 and a NaN 0x8000000000000000 in both halves; owed to the oracle tier). Arbace converts
through crt's `f2w`, which saturates (`(__int128)1e40` 2^127-1, -1e40 -2^127, a NaN 2^127-1, `(unsigned __int128)-1.0` 0,
1e40 2^128-1); a value in range is the same in both.

### 13.2 Undefined behaviour ci does not define

Reading an uninitialized automatic object (its memory's value: §12.1), accessing outside an object's
bounds (the neighbouring bytes, whose layout is not the reference's), using an object after its lifetime
(musl's allocator decides what is there), unsequenced modifications (`i++ + i++`), a `_Bool` holding
another value, reaching the end of a non-`void` function whose value is used, `__builtin_unreachable`
reached (the checked mode traps; unchecked, execution continues as the reference's `-O0` code does),
a violated `[[unsequenced]]` or `restrict` promise, data races, `longjmp` to a returned frame, modifying
an object through a `const`-qualified lvalue that is not in read-only memory. Their results are a class
`ub`; the checked mode (the REPL's default, CS9 (a)) reports the ones its block table sees: a load or
store outside a live block, a `free` of what was not allocated, a null dereference.

**A 32-bit parameter called through a pointer of another type** (6.5.2.2p9, undefined; param-width-1224, the user's decision of
2026-12-24): gcc's callee reads its `int` in the low 32 bits of what the caller passed, whatever the caller's pointer says, and so
does ci's: a function whose address the program takes reads each parameter of 32 bits at its own width at its entry, `(x (ei (is K (cv
"i32" (il K)))))`, as every function reads one of 8 or 16 bits (crops-silent-1223, test/c/run/param-narrow.c). It was a named limit: given
`0x1ffffffff`, ci's callee held 8589934591.
- **The link decides**, since another unit may take the address (r4's): link-text and build-program-direct look for each `(fa N)` of the
  program's commands and add the conversions to the code of the functions so named, by the candidate's `:sig` (arbace.c.build's
  `narrow-taken!`). The fragments are as they were. A prebuilt unit's Go package is translated under the decision (`:narrow` in the
  link's trace, c-aot-steps-1224's `:own`), so a program that takes the address of another function of musl's may ask for a package more.
- **Its cost**: one conversion for each such parameter at each call of such a function, direct calls too; musl's `__stdio_seek`, whose
  address each FILE holds, is one in most programs. A function whose address nobody takes is as it was, and so is a parameter in
  the frame, stored at its width by the call.
- **A nested function** (GNU C) decides in its unit: narrowed where the enclosing body names it otherwise than to call it.

**A call between two declarations of other integer widths** (ci-call-types-1223; built as recommended by main, 2026-12-23, not
ruled by the user). Two units may declare one function with other integer types (6.5.2.2p9; an LLVM module's i32 is lowered as
`unsigned`, musl's `int` is signed). The x86-64 ABI holds the width at each end: the caller reads a narrow result at its own type,
the callee a narrow parameter at its own. ci did neither for a direct call, so `unsigned getc_unlocked(void *)` kept musl's -1 and
never compared equal to 4294967295u (Lua's io.lines on llvmi looped). Now the width is decided where the call is resolved
(arbace.c.build's `call-width`): link-text decides a fragment's `(cv ?yN ...)` by the chosen definition's `:sig` (fragments'
format 4), and build-program-direct by the same chosen definition, both through one helper (`link-sig`), which follows an alias
to its target as the call's own id does (fn-target), so both texts agree. An alias is no exception: musl's
`weak_alias(getc_unlocked, fgetc_unlocked)` and its other int functions of that kind (`fputc_unlocked`, `fseeko`,
`fileno_unlocked`, `_IO_getc`, ...), or a unit's `__attribute__((alias))`, take their target's widths.
- **A result** the caller declares narrow, which the definition returns at another width: converted to the caller's type,
  `(cv DECL (call ...))`.
- **An argument** the definition takes narrow, which the caller passes at another width: converted to the definition's type,
  `(ai (cv DEF ...))`. Without a prototype (an unprototyped or an implicit declaration) the caller's width is the argument's
  promoted type's, held to the definition's parameter all the same.
- **Equal widths keep their text:** no conversion is written, so a program whose declarations agree links to the text it had
  (musl's whole text unchanged). A native's widths are not known at the link: its calls are left as they were.
- **A call through a pointer** converts its narrow result already (LLS21 (a)); a callback's result reaches the library through
  one (qsort's comparator, r3). Its argument is the callee's to narrow, above.
- **From an LLVM module** (arbace.cpp.lower under llvmi): the module's own functions whose address it takes read their i32
  parameters at entry (`addressed-fns`), so a pointer call of another declaration reaches them at their width; and a call
  through a pointer hands an i32 argument as an `int`, sign-extended, since the library's int is signed and a C callee reads it as
  ci holds it. The IR does not say which (x86-64's clang marks no i32 `signext`), so an `unsigned` C parameter given 2^31 or more
  through a pointer gets it sign-extended and reads it at its own width since param-width-1224: musl's `alarm (2^31)` through a
  pointer set nothing before, and its next call gives the 2147483648 seconds left now (`call-ptr3.ll`).
- **Rows**, each failing first, in `test/c/call-types/` (`rows.tsv`, run by `bin/lib/ci/call-types`, each output held to
  gcc's or lli's `NAME.out`): r1 (a result: `0 0` before, `1 1` now), r2 (an argument: `1 -1`, now
  `-1 -1`), r3 (a callback: passing before and now), r4 (through a pointer: `1 1` before, `1 -1` now), r5 (through aliases, musl's fgetc_unlocked and a unit's
  attribute: `1 0` and `0 1` before, gcc's `1 1` and `1 -1` now), r6 (gnu89: an unprototyped and an implicit declaration, `1 1`
  before, gcc's `-1 -1` now), r7 (gnu17, the unprototyped one, `1` before, `-1` now), `call-widths.ll` on llvmi (`0 0 1 0 -1` before,
  `1 1 1 1 -1` now, lli's), `call-ptr.ll` (r2 through a pointer in IR, musl's abs of -5: `0 -5` before, `1 5` now, lli's) and
  `call-ptr2.ll` (srand's, equal before and now), and param-width-1224's r8 and `call-ptr3.ll`. Each `.out` is lli 23.1.5's on the module without its target lines.

**A call between two shapes of one aggregate** (mixed-ordinary-1225; built as recommended by main, 2026-12-25, not ruled by the
user). A struct of at most 16 bytes goes in registers (x86-64's psABI, §3.2.3), and the crops write that in three ways: C's
builder passes one argument, its bytes; clang's IR the registers' parts one by one (`struct {float x, y, z}` is `<2 x float>, float`,
musl's `div_t` an `i64`); rustc's IR one value of two parts (`{ double, float }`, 16 bytes). ci's call pairs arguments with
parameters by position, so `std::div(-17, 5)` of a C++ program reached musl's `div` with its arguments moved by one (the hidden
address of the result) and stopped at a division by zero, and a C function given Rust's struct of floats printed `1 4 -0` for `6 4 -3`,
without a word.
- **Now** the link compares them. A unit records the shape of a function that takes or gives back such an aggregate (a fragment's
  `:abis`, a definition's `:abi`: `abi-of` in arbace.c.build and in arbace.kernel.llvm.emit; the letters are arbace.c.bridge's);
  the other side's is read off its nodes. Where the definition the link takes has another shape than the call, the call goes to a
  small function between them (`NAME$abiN`, `bridged`), which lays the arguments out by eightbytes and reads them as the
  definition takes them, the result likewise. Both roads link through link-text, so ci, the evaluator and the native back end have
  it alike.
- **A library builtin's call** (`__builtin_conj`, conj-1226) has no declaration in the unit to record a shape of, so it records the
  shape of its own type. Without that the link read its complex result as one at an address, and refused the program by name from
  2026-12-25 to 26 ("an aggregate its unit does not describe"; test/c/run/builtin-complex-lib.c, test/core/kernel/cgo-complex.c).
- **A result of more than 16 bytes** goes to an address the caller gives. C's builder reads it at the address the call gives back;
  IR's function (`sret`) is void and gives none, so a C unit that called such a C++ function stopped at address 0. The function
  between gives the address back. The address is a parameter of IR's function and none of C's, so a call's integer widths are
  paired after it (`fn-sig`): before, a C++ call `c_g(-3)` of a C function with such a result gave it 4294967293.
- **A small result that C's builder gives at an address and clang's IR in a register** (a struct of one `long double`, of one `int`
  aligned to 16, a union of a vector and four floats): the function between lends the definition an address in its own frame and
  gives back what the register would hold, by name and through a pointer. Before, the first argument was read as the address.
- **Where the shapes agree nothing is written:** the program's text is the one it had.
- **A pair no register reconciles** (a double for a struct of two longs, an x87 value, a variable argument list) is refused by name:
  `ci link: NAME is called as (...) -> ... and defined as (...) -> ...`. A pair of scalars alone is left as it was (above).
- **A call through a pointer** names no function. Its unit records its shape (a `:convs` entry `[nil :site SHAPE]`, its pointer written
  `(cv ?yN X)` in the fragment, which the link drops): C's builder where the type has such an aggregate, and in a unit lowered from
  LLVM IR every one with a prototype, whose scalars may be an aggregate's registers; the direct emitter every one that is not
  variadic. Where the program takes the address of a function another unit defines in another shape of the same registers, the
  pointer is asked at the call: `abi$pickN` answers the function between for that address and any other address itself, so a
  callback with a small struct by value works between C and C++ or Rust in either direction, and pointers stay equal.
- **Left as it is:** a call through a pointer whose registers are not the function's (undefined in C too), a type without a
  prototype or variadic, a pointer called inside a library's own units (musl's take no such aggregate), and
  `build-program-direct`, the builder's twin that links C's units alone.
- **Rows**, in `test/c/call-types/`: shape-div (the C++ program alone), shape-cx (our C units and clang's C++), shape-rs (our C units
  and rustc's), shape-ir (clang's and rustc's), shape-ptr, shape-prs and shape-pir (callbacks both
  ways: our C with clang's C++ and with rustc's Rust, clang's C with rustc's), shape-mem (the widths after a result's address),
  shape-lent (the small results at an address), shape-no (the refusal). `CI_SHAPES_MUTANT=apart` leaves each call as it stood; shape-mem fails without `fn-sig`'s address.

**`-ftrapv`** (ftrapv-1224, the user's decision of 16:05 UTC, relayed by main; before it a named limit, crops-silent-2-1223's
review): gcc's code ends the program by `abort` (status 134, no message: libgcc's `__addvsi3` and its kin) where a signed `int`,
`long`, `long long` or `__int128` `+`, `-`, `*` or unary `-` overflows, `++`, `--` and the compound assignments included, at the
operation's type after promotion (`unsigned short * unsigned short` is `int`'s); a later `-fwrapv` or `-fno-strict-overflow` turns
it off (the last one wins, host.ae's `last-spellings`). ci does the same on every road: the builder (arbace/c/build.ae's `trapv?`,
`trapv-node`) computes such an operation's exact result in a wider type (`long` for an `int`, `__int128` for a `long`, a `_BitInt`
for an `__int128`) and calls `abort` by its symbol before the value where it does not fit, which the musl closure then links
(arbace/c/runtime.ae), so ci, eval, the native executable and cf2g's AOT run it from the nodes; c2r prints c2r_rt's `addv_T`,
`subv_T`, `mulv_T` and `negv_T` (`checked_*`, abort where it is None); cgo leaves such a function to its machine tier (cf2g's).
A GNU complex integer's parts are checked as gcc checks them (`__complex__ int` `+`, `-`, `*`, unary `-`, `+=` and `++`, and `~`'s
imaginary part, which it negates). An enumerator or a `_Bool` promoted to `int` is `int`'s. Untouched, as gcc's: `/` and `%`
(SIGFPE, status 136, with or without), shifts, pointer arithmetic, the overflow builtins, an atomic's arithmetic, a narrower type's
conversion back (`signed char` `+`, `short +=`, `short ++`), unsigned arithmetic (`int += 1u` among it), a constant expression (gcc
folds it, wrapped) and a static object's initializer. gcc 15.2's answers to the branch's rows (main's runs, at -O0 and -O2;
test/c/ftrapv/rows.tsv names each row's source, `~`'s imaginary part first by the rule, then measured with the rest by main's
third run, 112 of 112): at `-O2` gcc folds a known
value and does not trap (`int a = INT_MAX; a + 1` aborts at `-O0` alone); ci follows `-O0`, the judge's level, as far as it goes.
A difference, kept (a1385's reading of the branch, ftrapv-1224's cure): gcc's fold-const.cc folds at `-O0` too, and an
expression it folds no longer holds the operation that overflows, so these do not trap in gcc's code and do in ci's: `i + one -
one` (`i` reassociated), `-(-m)`, `-m == 5` (a comparison rewritten), `(i + one) * 0`, and an operation narrowed by its
conversion (`(unsigned char) (i + one)`, `short s = l * two`: gcc does the arithmetic at the narrower type, wrapped). ci checks
every such operation as the source writes it; only a program that overflows sees the difference. `bin/ci ftrapv`
runs the rows (bin/lib/ci/ftrapv). Not checked yet, no answer measured: a GNU vector's lanes and `abs`. Without the option no node,
form or text changes. C++ (repr/cpp): our route's generator (arbace/cpp/codegen.ae's `arith!`) checks the operations of the
source the same way (`llvm.sadd.with.overflow` and its kin, a branch to `abort`), never the generator's own arithmetic; the clang
route's IR is clang's own and ends as clang's code ends; a GNU complex integer the generator refuses with or without the option.
The C++ rows: test/cpp/ftrapv/rows.tsv (g++ 15.2's answers, the same as C's), run by `bin/cppi ftrapv` (bin/lib/cppi/ftrapv;
the programs the generator refuses named with their refusal's line in test/cpp/ftrapv/refused.tsv, `--controls` the judge's).
arbace/repr/c/host.ae's row of `-ftrapv` says this since c-options-1224 (it had called it a named limit).

### 13.3 Unspecified behaviour

- **The order of evaluation** of operands and arguments (6.5.1). **A call's arguments right to left**, the order gcc 15.2's
  `-O0` code takes on x86-64 (measured: `g(f(1), f(2), f(3))` calls `f(3)`, `f(2)`, `f(1)` under gcc at `-O0` and `-O2`, `f(1)` first
  under clang 23). **The operands of an operator in gcc's order**, which is left to right but for one case: gcc's `-O0` reads a
  variable operand after the other one where fold-const.cc's tree_swap_operands_p puts the variable last (`G + f ()` reads G after
  f's call). ci follows gcc there, for complex operands and for plain scalars (§11.2, "The operands' order"; arbace/c/build.ae's
  `reads-late?` and `swap-late?`): the user's ruling of 2026-12-22 21:28 UTC, built by c-order-1222.
  The alternative is CS31's. c-order-core-1222 states the rule once (build.ae's `reads-after?` and `reads-before?`), which the
  core's raising asks too, so that cgo and c2r follow it (doc/core/SPEC.md, "Operand order (`:c.late`)"), and its review added
  gcc 15.2's answers to its probes (-O0 and -O2 alike; the review's data/rv-c-order-core/ and the cure round's
  data/c-order-core-cure/): a right operand that begins with an evaluation of its own, a comma expression's left part, a compound assignment's
  value of an effect (below) or a variably modified type's size (a COMPOUND_EXPR: fold-const.cc's fold_binary_loc hoists its first part before the operation
  for every binary operator, after STRIP_NOPS, and fold_unary through a conversion), is evaluated before a variable on the
  left whatever the operator and the mode (`g + sizeof (int[f ()])`, g an int: 112, `g - sizeof (int[f ()])` 88, `g - (f (),
  0)` 100, `g / (f (), 1)` 100; build.ae's `hoisted-form?`; size-order.c, operand-order.c); a real operand added to or
  subtracted from a complex variable is evaluated last where the real part alone is taken (`double d = gd () + z` reads z first: 4, `gd () -
  z` 2; a complex object given the same is 104 and -98; `gd () * z` and `gd () == z` keep the source's order; operand-order.c); an assignment takes
  its place before the call on its right (`arr[ix] = fi ()` stores to arr[0]), a compound one after it (`arr[ix] += fi ()`
  updates arr[2]; place-order.c). What `__builtin_choose_expr` or `_Generic` chose is the operand itself, as gcc's parser has it (c-cures-1226;
  build.ae's `chosen-form`, reorder.ae's `chosen-at`): `_Generic (0, int: i) + f (&i)` reads i after the call, and either is a place where the
  operand is one (test/c/judge/chosen-operand-run.c).
- **An assignment's order is gcc's** (c-assign-order-1224, of the same ruling; build.ae's `store-order`, asked by ci's `assign` and by
  the core's raising, so that cgo and c2r follow it). gcc 15.2's gimplify.cc (`gimplify_modify_expr`) takes the right side first,
  down to what a single statement still holds, then the place, then the statement. Measured with 340 forms at -O0 and -O2,
  alike: `arr[ix] = fi () + 1`, where fi sets ix, stores to the element fi chose. With P the place's call and V, W the value's:

  | the value, under conversions that change nothing | the order | |
  |---|---|---|
  | a call, `a[P ()] = h (V ())` | V P h | its callee, its arguments right to left, the place, the call; an aggregate argument is read at the call, what a comma puts before it first (`h ((V (), s))`), but one gcc copies, a structure's `?:` or a statement expression of several statements, is copied before the place |
  | a read, `a[P ()] = b[V ()]` | V P, then the read | the object's address, the place, the read: `a[P ()] = g` stores what P left in g |
  | an assignment or `++x`, `a[P ()] = g = V ()` | V, g stored, P, g read again | `x++`, a volatile or an _Atomic object's: all of the value first |
  | a comma, `a[P ()] = (V (), W ())` | V P W | its left parts, then as its last part alone |
  | a volatile structure passed by value, `a[P ()] = h (v)` | P, then v read, h | read once, at the call, what a comma puts before it first; `(V (), v).x` is an access to x alone, after the place |
  | a volatile structure right of an argument with an effect, `f (g (), v)` | g, then v read, f | the same rule in any call: every argument evaluated right to left, then the structures read (the fault volatile-turn reads it in its own turn) |
  | a complex or a vector value, or an aggregate gcc copies (a conditional's, a statement expression's of several statements), as an argument | in its own turn, right to left | a register's value or a copy, never the object at the call (arg-turn.c). An argument that assigns a local another argument reads, `f (z, z = E (), z)`, is undefined (C23 6.5.1) and not followed: gcc reads a local in a register at the call, ci in its turn |
  | a volatile structure assigned as a value, `a[P ()] = h (v = t)` | t read, v stored, P, h | v is not read again: the value is what was assigned (c-volatile-struct-1224; volatile-struct.c) |
  | a structure's `?:` or compound literal | the place first | assigned part by part; `?:` of a constant is the arm it chooses |
  | a member of a structure's `?:` or of a statement expression of several statements, `a[P ()] = (c ? s : t).x` | all of the value, the place | gcc copies the structure chosen; `(V (), s).x` is a read of s |
  | anything else: an operation, `&&`, `?:`, a value converted, an _Atomic read or place, a statement expression of several statements | all of the value, the place | `a[P ()] = g + 1`, `l[P ()] = V ()` (l long) |

  A conversion changes nothing between types of one precision and signedness, one floating format, or two pointers (gcc's
  useless_type_conversion_p; `l[P ()] = Vll ()`; not `(char)` of an int, nor int to long; a bit-field's type is its width's),
  and with it go the operations gcc's fold drops: `x + 0`, `x * 1`, `x / 1`, `x | 0`, `x << 0`, `+x`, `- -x`, `1 ? x : y`,
  `d * 1.0`, `d - 0.0` (not `d + 0.0`), a scalar compound literal, a statement expression of one expression. **A compound
  assignment** takes a value of an effect first, and one of none after the place's effects (`a[P ()] += g + 1` adds P's g).
  Rows: assign-order.c, assign-order-types.c (gcc's lines). The node program differs only where the place and the value can
  see each other, an effect on one side and an effect or a read of an object other than an unaddressed local on the other.
  **A local that the value itself assigns** and the place reads is seen too, though no other function sees it (chn-1227, `written-too`):
  `a[i] = ({ i = 2; 9; })`, `*p = ({ p = q; 9; })`, `a[i] = (i = 2, 9)`, `s->a[i] = c ? ({ i = 2; 9; }) : 3`, `a[i] = f (({ i = 2; 9; }))`, `a[i] = i = 2` and
  `a[i] = i++` store to the new place, by the same table; with an update (`a[i] += ({ i = 2; 9; })`) the same. 40 forms, gcc 15.2.0 for aarch64, alike at -O0, -O1 and
  -O2; C leaves them undefined. Fixture test/core/kernel/object-assign-local.c, mutant `store-mark`. The other way round, `a[i++] = i + 5`, is a limit (doc/core/LIMITS.md).
  **Named limits**: a local that a nested function changes and whose address nothing takes is a register to gcc, read when it
  is needed, so `a[x] = nest ()` stores to the element nest chose (ci takes the place first); a structure of variable size is
  assigned the place first. Those the random assignments found (order-random-1224; test/core/diff/order.py leaves them out): **a
  compound assignment through a pointer or an index variable that its own place changes**, `gp[P ()] += 1`, `(p + g)[P ()] += 1`, where gcc reads gp twice and stores
  into another object than it read, and ci into the one it read (C 6.5.17.3: the place is evaluated once, so gcc's is not
  followed); and what gcc's fold makes of an operation before it orders it: `x | x` and `c ? x : x` are x (the second after c),
  `f () % 1` is a 0 after f's call, a comparison that its operands' types decide is a constant.
- **An operation gcc computes in a narrower type is ordered in that type** (c-order-narrow-1224, of the same ruling;
  order-random-1224's seed 1189). `int i = g + fl ()`, g an int and fl a long's: convert.cc computes the sum as an int's, so g
  has the sum's own type and is read last (103); `long l = g + fl ()` reads g first (4). The checker marks the operations a
  conversion to a narrower integer type reaches (check.ae's `narrow!`), and `reads-after?`, the one rule ci's builder and the
  core's raising ask, reads the marks (`order-facts`, `narrow-late?`); cgo and c2r follow the raised order. The operations are
  `+ * & | ^`; `-`, `/`, `%`, `<<` and `>>` read a left variable first in every type. The variable counts by its width under
  conversions that change none of its bits: `(long) g` and `(unsigned) g` are g, `(short) g` is a value of its own, read first.
  Measured beside gcc 15.2 at -O0 and -O2, alike: 24,206 forms (an operator, a variable's type, a function's, a target's), and
  random forms up to four conversions and operations deep; order-narrow.c has a row of each kind.
  The fault narrow-marks reads no mark: since the order model below, it shows only where nothing is rewritten, as in an expression of more than 256 operands
  (a volatile variable's too, until c-order-mask-1231). It and the model's fault stand in the front that ci, cgo and c2r share, so gcc's output judges them
  (test/core/kernel/c-gcc-order.c and its .gcc).

  | the variable is read last where its width is | |
  |---|---|
  | the operation's own | `gl + fl ()` whatever takes it but a cast to a narrower type |
  | the width of the assignment, initializer, argument or return that narrows it | `int i = g + fl ()`, `short s = sh + f ()`; a bit-field counts as the machine's type that holds it (`unsigned n : 12` is 16 wide); not `short s = g + fl ()` |
  | the width of a cast that narrows it, each by itself | `(int) (g + fl ())` 103, `(int) (gl + fl ())` 4, `(short) (int) (g + fl ())` 103, `(short) (g + f ())` 4 |
  | that of both operands' one type, for `&`, `\|`, `^` | `sh & fs ()`, whatever takes it; not `sh & fuc ()` |
  | not less than the right one's, both narrower than the comparison and of one sign | `sh == fs ()`, `sh < fsc ()`; not `sh == fuc ()` |
  | that of both operands' one type, under a mask that fits it | `(uc + fuc ()) & 63` |

  The conversion reaches the operation through `+ - & | ^ ~`, a sign, a product's factor that is a product, `<<` by a constant
  into an unsigned type (into a signed one under a sum or a sign, or of a product), `>> 0`, `%` of an unsigned value by a power
  of 2, a `?:`'s arms (a cast: of a signed one), a comma's last operand, wider conversions, and, but for a cast, a statement
  expression of one expression. Not through `*`'s other factors, `/`, `>>`, another `<<`, `c ?: x`, a float, a bool, a compound assignment
  (`i += g + fl ()` reads g first) or a statement expression of several statements.
  An _Atomic variable is read by a call, in the source's order. What gcc rewrites before it orders is the next rule's.
- **An expression gcc rewrites is evaluated in the rewritten one's order** (c-order-rest-1224, the user's ruling of 2026-12-24).
  gcc folds a tree of operations first, then orders the operands of what is left: `gu + 1 + fu ()`, unsigned, is
  `(fu () + gu) + 1` and reads gu last; `gu - (fu () - hu ())` is `gu + (hu () - fu ())` and calls hu first. arbace.c.order is a
  model of those rewrites, pure: from the typed tree to the order of its leaves. arbace.c.reorder, called once by check-read, above
  ci, cgo, c2r and the core, evaluates the leaves in that order into temporaries and then the expression AS WRITTEN:
  `({ unsigned t1 = fu (); unsigned t2 = gu; t2 + 1 + t1; })`. So the model gives an order and never a value: a rewrite it lacks or
  has wrong is another of the orders C leaves open. Each leaf evaluated once and no effect lost is asserted.

  | gcc's rewrite | seen in |
  |---|---|
  | constants and variables brought together, where the type wraps or one variable is left | `gu + 1 + fu ()` |
  | a difference taken apart, a negation or a complement moved; but no term taken out of a difference whose sign is changed around it | `gu - (fu () - hu ())`, `-gu + fu ()`, `~g ^ f ()`, `~(g - f ())`; `-(x + f () * 12)` is `f () * -12 - x`; `(unsigned) (f () - g) + g` stays |
  | a mask by a constant and a comparison made wider: a value of the wider type, computed there | `g ^ (long) (f () & 15)`, `(long) g \| (f () == 3)` read g first; `g ^ (long) (f () \| 1)` calls f |
  | a common factor, term or operand taken out, both reads made one | `a * f () + a * g ()`, `(a & x) ^ (a & y)`, `(a - x) - (a - y)` |
  | the address of a static object a constant beside the variables | `((unsigned long) a - fl ()) + gul` is `(gul - fl ()) + a` |
  | a constant factor taken out, a power of two of two products or a product's of a constant beside it too | `(gu * 2) * fu ()`; `(f () * 12 + g * 4)`; `(f () * 2 - 6) * g` |
  | a comparison times a constant made the constant or 0, one operand | `h () * ((f () < 5) * 3)` calls h first, `h () * (f () * 3)` f |
  | a comma's left part put before the whole operation | `g + (h (), f ())` calls h, f, then reads g |
  | an operation cut to the type its value is converted to | `int i = gl - (fl () - hl ())` calls hl first, `long l = ` the same calls fl first |
  | the same in a _BitInt's own width | `vb + fb ()` |
  | an operation with a constant, a sign or a complement put into a conditional's arms | `-(c ? 7 : gu) + ((fu (), a) ^ b)` |
  | a signed comparison with a sum whose constant can be made one smaller: that sum first | `f () < g () + 1` is `g () >= f ()`; `x <= f () - 5` is `f () - 4 > x` |
  | a comparison of two negations: the operands without them, in their places | `-f () < -g ()` is `f () > g ()`; `~f () < ~g ()` is `g () < f ()` |
  | a shift by 0: its operand; a complement of `^`: of its left operand where that is a difference or a negation, else of its right one | `(g + f ()) >> 0` is `g + f ()`; `~(-f () ^ (g () - h))` is `(f () - 1) ^ (g () - h)` |
  | a complement beside `^` goes to the whole and from there into an operand that takes it, an unsigned one of an int's too where that has no effect; `(unsigned) ~f ()` stays, and so does a sign before it (test/c/judge/fold-order-run.c, as the five below) | `(g - f ()) ^ ~i` is `((f () - g) - 1) ^ i`; `(g - f ()) ^ ~h ()`, h an int's, reads g first |
  | `~(x + 3)` is `-4 - x`, signed too, so a xor takes nothing from it | `(g + f ()) ^ ~(i + 1)` |
  | a product with a sign outside: the sign goes into a difference of no effect that wraps | `(g - i) * -f ()` is `f () * (i - g)`, f first; `(g - f ()) * -i` stays |
  | the sign of a sum of two differences goes into the first where that has no effect and the second has one, else into the second | `-((g - i) + (f () - h ()))` is `(i - g) + (h () - f ())`, `-((f () - i) + (g - i))` is `(i - g) + (i - f ())` |
  | `^` and `\|` of two _Bool objects or calls made in _Bool, the variable last, and `&` of two in an unsigned type; `b & f ()` in int stays | `b \| f ()` calls f, then reads b; `b & (unsigned) f ()` too |
  | what the bits a value can have decide | `(f () == h ()) \| 3` is `f () == h (), 3` |
  | `x & -b` made `b * x`, b a value of one bit and of no effect, unsigned or cast to the operation's type too; not where an unsigned `-b` was widened | `f () & -(g == 1)`, `f () & -(g & 1)`; `f () & (unsigned char) -(g & 1)` stays |
  | an operand a constant decides made `f (), K`: `f () \|\| 3`, `f () && 0` (`0 \|\| (f () \|\| 3)` too), `f () % 1`, `0 << f ()`, an unsigned value beside a bound it can not pass; not `f () \|\| 3 \|\| h ()`, nor one asked as a condition | `g + (f () \|\| 3)` calls f, then reads g; `h () + (f () \|\| 3)` calls f first |
  | `({ e; })` of one expression, and `0 ?: e`, are e | `h () + ({ f () \|\| 3; })` calls f first, `h () + ({ f (); 3; })` h |
  | but a cast's narrower type, and that of an operator, do not reach into `({ e; })`: gcc's parser wraps it till the whole is folded; an assignment's, an argument's or a return's does | of `g + fl ()`, g an int: `(int) ({ g + fl (); })` reads g first, `int i = ({ g + fl (); })` last; `(int) (0, g + fl ())` last |
  | `f () ? x : x`, x of no effect, made `f (), x` | `g () * (f () ? 2 : 2)` calls f first |
  | a conditional one arm of which repeats the other operand, the other arm no constant, no address of an object either | `x - (c () ? x : f ())` is `c () ? 0 : x - f ()`: c, x, f; `x - (c () ? x + y : x)` is `c () ? -y : 0`; `p - (c () ? p : arr)` reads p first; `i < (c () ? l : i)` is `c () && i < l` |
  | two values under one mask compared for equality: the bits in which they differ, under the mask; not under two masks, nor under `<` | `(g & 8) == (f () & 8)` is `((f () ^ g) & 8) == 0` and reads g last; `(g & 3) == (f () & 1)` stays |
  | a floating negation moved, constants not brought together | `-d + fd ()` is `fd () - d`; `d + 1 + fd ()` stays as written |
  | an index's constant added to the pointer first; two sums' common pointer or index dropped | `p + (i - 3)` is `(p - 3) + i`; `(p + i) - (p + f ())` is `i - f ()` |
  | a cast to another pointer type hides the sum in a difference, not in a comparison; nor does a cast to an integer of its width; `p + i < p + 2` keeps both; the indices left are compared as signed | `(char *) (p + f ()) - (char *) p` reads p first; `(long) (p + f ()) - (long) p` is `f () * 4` |
  | a cast of a sum goes to the sum's pointer where that is itself a cast | `(int *) ((char *) p + f ()) - p` is `f () / 4` |
  | an element of what a pointer points to is `*(p + i)`, its sum ordered as any; an array's takes the array first | `(p + g)[f ()]` reads g last |
  | a pointer made of an integer is added to as that integer, the index first; one that a call, a `void *` or a `?:` gives is not (15.2 and 16.2, both machines alike; test/c/judge/cast-sum-run.c) | `(int *) f () + g ()` and `((int *) f ())[g ()]` call g first, `h () + g ()` h; not taken over: the index written first, `g ()[(int *) f ()]` |
  | a comma out of an index, the pointer read after it, also before a comma of the arm a constant chooses | `p + (f (), 1) - a`; `(1 ? (f (), p) : q) + (h (), i)` calls h first |
  | a complex and a real operand's result made of parts, the complex one evaluated once | `double d = gd () + z` reads z first |
  | a real part taken of an operation, of its operands alone | `__real__ (z + g1 ())` reads z last |

  Known and not taken over, each with its smallest expression: a mask no bit passes under a cast to a wider type, `fl () == ((f () == 8) & 8)`, gcc fl, f; a _Bool's negation cast to a narrower signed type, `f () & (short) -b`; two _Bool beside each other that are such only after a rewrite or by
  way of a cast to a narrower unsigned type, `b & 1u & f ()`, `(unsigned char) b & (unsigned char) f ()`; an arm that repeats x and has an effect after it, `x - (c () ? x - f () : x)`, where gcc reads x nowhere; the negation of a
  signed _BitInt narrower than the type a sum is cut to, `(signed char) ~(-v () + f ())`; the
  difference of pointers cast to integers, `(long) p - (long) (c () ? q () : p)`; a pointer that goes out of a difference beside an integer, `((void *) (p - f ()) - (void *) p) + h`, gcc h, f; a product by a power of two under a cast of its own
  as the right operand of a product cut again, `(unsigned char) ((f () | c) * (signed char) (g () * 8))`, gcc f, g; and where signed types wrap two products by constants, `h * -4 + f () * 12` and `(f () * -4 * 6) * (g () * 4 * -12)`.
  *Measured* after the rows of this table, before the comparison's was in it, beside gcc 15.2 for arm64 at -O0 (-O2 has two rows otherwise), 18,000 fresh rows of twelve seeds: 4,500 of all kinds together 4 in another order, 4,500 of integers 4, 4,500 with _BitInts 1, 4,500 with pointers and complex numbers 3;
  under `-fno-strict-overflow` 3,000 of the integer rows 7.

  Only an operation (`+ - * / & | ^ ~`, a sign, a comparison, `<<`, a pointer's sum or difference, `__real__`, `__imag__`) of integers,
  floating, complex or pointer operands whose new order can be SEEN is rewritten: another sequence of effects, or a read of what an effect
  may change on another side of one. Every other form stays as it was read, and so does one with an _Atomic operand (the
  rules above order it), and one of more than 256 leaves, those of its conditionals' arms counted: the model's time grows with their
  square. To gcc a comma, and so moved alike, is also a compound assignment of a value with an effect: its value alone, then the place and the store in the assignment's
  turn (`g - (a[1] += f ())` calls f, then reads g; `h () - (a += f ())` calls f, then h, which finds the old a; `h (3) - (b[h (2)] += f ())` calls f, h (3), h (2)). reorder.ae's `:update` keeps the value a leaf of its own;
  build.ae's `hoisted-form?` has it where nothing is rewritten, as with a volatile variable until c-order-mask-1231 (small-check-1230: only commutative operations read g last before; gcc 15.2 for arm64 at -O0 and -O2, 270 forms by hand and 3,000 random rows, none in another
  order, 243 of the 3,000 before; test/c/judge/update-order-run.c, the fault hoist-update). `++x`, `a = f ()` and `a += 1` begin with nothing. Not taken over: a volatile variable beside a place with an
  effect, `v - (b[h ()] += f ())`, where v is read first, and an operand of `__builtin_abs`, `g - __builtin_abs (a += f ())`, where gcc takes f out of the call. So is an assignment of a constant that is converted (`h () < (sh[L ()] = 5)`: L first), and an operation on any of them (`(f (), x)
  % 3`). A variable array's length in its declarator is ordered like any expression; one in a function's parameter is not. Measured beside gcc 15.2, -O0 and -O2
  alike, on rows of test/core/diff/order_rest.py that no rule was made from: 1,050 random expressions one to three operations deep
  (constants, signs, commas, casts, conditionals), 1,007 with _BitInts among them, 600 of the shapes the integer expressions with a call
  of our C corpora have, 1,046 with floating operands, 1,050 with pointers, 1,050 with complex ones and 1,049 with all three: none in another order
  than gcc's. Two kinds added after a reading: casts of pointers to others and to integers, a set of 1,100 fresh rows with none; products by
  constants (4, 8, -12), 5 of 2,084 fresh rows in another order; and 2,178 more fresh rows of integers had 2. The seven are cured.
  After them a reader's 3,500 fresh rows of seven kinds had one, cured, and 1,200 of an earlier set four, one cured. So a rewrite of gcc's that the model lacks is still to be expected about once in a thousand such rows; ours is then the source's order or the model's, one C leaves open
  (doc/core/LIMITS.md §2), and the same on every road.
  gcc 15.2's fold-const.cc and match.pd were read to understand the rewrites; the rules are in our own words and code, nothing copied.
  **Where signed types wrap** (`-fwrapv`, and `-fno-strict-overflow`, which is it and `-fwrapv-pointer`; the last given wins, and `-ftrapv` takes the first away: `run/wrapping`), gcc regroups a signed operation as an unsigned
  one, so its order is that one's: `s (1) - (s (2) - s (3))` calls 1, 3, 2, without the option 1, 2, 3; `(s (1) - s (2)) * -4` calls 2 first either way. Where a pointer wraps, `<` of two sums of one pointer no longer compares their indices alone. The
  kernel is built so. *Measured* beside gcc 16.2, -O0 and -O2, on random rows of order_rest.py under `-fno-strict-overflow`: 21 of 2,300 in another order before, about 3 in 1,000 since, most of them products of sums; without the option the rows are as
  they were. test/c/judge_test.ae's wrapping-order, test/core/kernel/object-order-wraps.c.
  **A complement beside a constant**, `~(z + c)`, unsigned or where signed types wrap: gcc puts the complement into z where z takes it (`x ^ 9`, a `-` by its left operand) and the constant after, else it is `~c - z`, z whole; `~((f () ^ (9 + h ())) - g ())` calls f, h, g.
  Measured by gcc 15.2's own dump of the folded tree and by 1,270 random rows of `~ - + ^ & | *` in int, unsigned and long, each with and without the option: about 4 in 1,000 still in another order, each so before too.
  **A pointer made of an integer** is added to index first; one made of an integer that holds a pointer whole, `(int *) (unsigned long) p ()`, is that pointer and keeps its place (object-order-cast.c).
  **A mask or a shift by a constant under a conversion, and a volatile operand** (c-order-mask-1231): gcc moves the mask out of the conversion before it orders the operands, so
  `(g & 3) != (f () & 3)`, g signed and f () unsigned, calls f and then reads g; a volatile variable's read is a variable's to its folds, `(v & 28) == (f () & 28)` and `-v + f ()`
  read v last, but never the same value as another read of it. test/c/judge/mask-order-run.c, the faults mask-order and volatile-order.
  **A value an assignment cuts to a narrower type** (small-c2-1231): behind a comma that evaluates something, a product or a shift is not computed in the narrower type,
  so `short v = (f (), us * f ())`, us an unsigned short, reads us first, where `short v = us * f ()` and a cast, `(short) (f (), us * f ())`, read it last. A complement goes into a difference
  or a sum with a constant, also beside `^`, and into the arms of a `?:` there: `short v = ~l ^ (us - f ())` is `((f () - us) - 1) ^ l`, f called before us is read; to an
  unsigned type only the arms take it, a cast does not do it, and where signed types wrap a type narrower than int keeps the complement in front. An arm that goes into a temporary keeps the order of
  the narrower type. And the y that `(x | y) & y` absorbs is read where the kept one is: `(s | t) & (f (), s)` is s after f. test/c/judge/cut-order-run.c, also with `-fno-strict-overflow`; the fault order-cut.
  The fault order-model (CI_FAULT, CGO_FAULT, C2R_FAULT; test/c/run/order-rest.c) rewrites nothing.
- **A nested function and the sizes around it** (c-cures-3-1226, test/c/run/nested-sized.c): the slots that hold the sizes of a variably modified type are
  written to the frame's memory too in a function that has nested ones (`elab`, `:mirrors`), and a nested function reads them there through its static
  chain (`outer-rtt`): of a variable's type, a record's, a typedef's. A structure of variable size returned by one goes to room the caller takes from the
  stack by its own sizes, its address the hidden argument; the result was a copy of no bytes until then, zeros without a word. Not
  done, refused by name: a parameter of such a type. That room, and a variadic argument's copy, is given back after the expression statement, a for
  statement's first and third expressions too (`full-effect`: `vlamark`, `vlarestore`). A limit: not where the statement calls alloca as well,
  holds a statement expression or calls setjmp, nor in a condition, a switch's value or an initializer: there it lives to the end of a block with
  a VLA or of the function, so a loop of very many such can still meet the stack's end ("stack overflow (alloca)").
- **A declarator's variable sizes are evaluated from the elements outwards** (c-order-rest-1224; vla-order.c, 38 rows): `int a[f ()][g ()]`
  calls g, then f, and so do a parameter's, a cast's, `sizeof (T)`'s and a member's; `typeof (int[f ()]) a[g ()], b` calls f, once for the
  declaration, then g. `typeof (e)` of a variably modified type is evaluated for each declarator, as gcc does.
- **Padding values**, the values of unnamed bit-fields, the bytes of a union beyond the member stored:
  §12.3.
- **Whether two string literals with the same content share storage**: they do within a unit when their
  contents are equal (gcc's merging); across units, not.
- **`qsort`'s order of equal elements**, `rand`'s sequence, `printf`'s digits: musl's, so equal by
  construction (CS11 (a)).
- **The number of a true `isinf`**: gcc 15.2 (arm64, -O0 and -O2) folds `__builtin_isinf`, `isinff` and `isinfl` of a constant minus infinity to -1, and answers 1 for a variable's; ours is 1 for both. C and gcc's manual
  promise only that it isn't 0.

### 13.4 Implementation-defined behaviour

The reference's, all fixed by the target: `char` signed; `CHAR_BIT` 8; integers two's complement with
no padding bits; conversion to a signed type modulo 2^N; `>>` arithmetic; plain `int` bit-fields
signed; multi-character constants as §8.2; the source and execution character sets UTF-8; `wchar_t`
`int`; `long double` the reference's x87 type at read, in eval and in AOT (§12.5);
`__STDC_IEC_559__` 1; the headers' answers are musl 1.2.6's with gcc's freestanding headers as
CS32 settles (musl 1.2.6's `<stddef.h>` defines no `nullptr_t` and no `unreachable`, its `<stdarg.h>` no
one-argument `va_start`, its `<limits.h>` no `BITINT_MAXWIDTH`, and there is no `<stdbit.h>`: measured
with the reference's default include order).

## 14. Read and printed, out of eval and AOT

CS3 (a): what the reader reads and the printer prints, but ci and cf2g refuse by design, each a class
(`by-design`, naming this section) when a corpus file needs it:

| construct | why out |
|---|---|
| ~~GNU nested functions (`c/defn` in a block)~~ | in since 2026-11-17 (CS321 (a), the user; doc/C23-SURVEY.md, "As built: GNU nested functions"): a command of their own, a static chain through a global per nested function (since cr4b-last-1222 a hidden first argument, and a function's address one an activation: doc/core/SPEC.md §14.15), the enclosing locals in frame memory, two blocks' functions of one name each their own (c-left-3-1223: the last one's ran for both), a non-local goto as a longjmp to a jmp_buf set at the enclosing function's entry |
| ~~`__real__`, `__imag__` (`real`, `imag`)~~ | in since 2026-11-17 (h-c-run, doc/C23-SURVEY.md, "As built: h-c-run"): a complex operand's part, an lvalue of a complex object's; `__real__` of a real object is that object, a place too (c-left-3-1223; test/c/run/real-of-real.c) |
| a function of another calling convention (`ms_abi`, `preserve_none`) | ci calls by the target's one convention; refused wherever the attribute stands since queue 873 (§5.6, "Calling conventions") |
| inline assembly (`c/asm` in a function, extended `asm`) with a template | the target's instructions; musl's are natives in `crt`. An empty template is in (h-c-run, 2026-11-17): its operands parsed from the text, a tied output given its input's value converted, the operands' side effects evaluated where lower-asm builds them (an asm with no output's inputs too, in order, since queue 885, §7.8), an output's side effect outside lower-asm's grammar refused once K2 merges (the user's ruling of 2026-12-21, "inputs as gcc, outputs refused", §7.8: on this line alone the review's s2 is a barrier whose output's call is never made, item 321), and what every operand names counted by C's link (queue 884, §7.8). A file-scope basic `asm` is in (queue 522c, the user's decision of 2026-11-22): its templates assembled by repr/asm and arbace.asm's amd64 assembler, each `.text` label a function of machine code (`(mcode ...)`), run on x86i over ci's memory by the System V ABI (go/arbace/cix86; tools/cirun's and cf2g's programs, not the executable's embedded ci); not yet relocations or data sections. `__builtin_apply_args` and `__builtin_apply` are in too, over ci's arguments in gcc's x86-64 block layout (no machine runs them); what they do not take is refused by name, "(not built)": a variadic function or one without a prototype, an unnamed parameter, a `_Float16`, aggregate, wide or long double argument or result |
| ~~GNU vector types (`vector_size`, `__builtin_shufflevector`, `__builtin_convertvector`)~~ | in since 2026-11-17 (CS320 (a), the user; doc/C23-SURVEY.md, "As built: GNU vector types"): lanes in memory, element-wise operators, comparisons, subscripts, broadcast, the shuffles, `convertvector`, SSE2's `cmp*pd` and `movmskp[ds]`; the `_mm_*` functions of Arbace's headers still declared only |
| `__int128` beyond `+ - * / % << >> & \| ^ ~`, comparisons and conversions | the survey's CS3 (a): `__int128` arithmetic is in, its library (`printf` has none) and atomics out |
| ~~`_Decimal32/64/128` arithmetic and conversions~~ | in since queue 522 (CR3 (a), the user's decision of 2026-11-22): BID in software (crt's WType Dec), musl's `printf` still prints none |
| ~~`_Float16`, `_Float128`~~ `__bf16`, `_Float128x` arithmetic | `_Float16` and `_Float128` in since queue 522 (CR3 (a)): binary16 kept in a double, rounded once at loads, stores and conversions; binary128 in software (crt's WType Float), each operation rounded once; `_Float32x` is `double`, `_Float64x` `long double` (x87's extended, below) |
| `__declspec`, address spaces (`__seg_fs`), `_Nonnull` | other targets' and other compilers'; a unit of an address space is checked (§5.7) and refused by name since queue 870 (it read plain memory) |
| ~~the `constructor`, `destructor` attributes~~ | in since queue 870 ("Constructors and destructors", above): ci ignored them without a word |
| ~~the `cleanup` attribute~~ | in since queue 870 ("The cleanup attribute", above): ci ignored it without a word |
| C2Y's `break NAME;` and `continue NAME;` | read and printed; a unit with one is refused by name since 2026-12-31 (flow-1231), on every road: each left the innermost loop or switch, whatever the name, without a word |
| the type of a `__builtin_` name that the checker doesn't know (`sizeof (__builtin_saveregs ())`) | a unit that asks it where nothing is called is refused by name since 2026-12-31 (left-0102), on every road: it was an undeclared function's `int`. What the table of §7.9 has (`builtin-prototypes`, 1122 names) is known, whether ci can call it or not: `sizeof (__builtin_erf (x))` is 8. C2R_FAULT `builtin-int`: the `int`, as before |
| `#pragma` other than §9.2's | the layer's only; a unit of `#pragma weak`, `redefine_extname` or `scalar_storage_order` (but `default` and, since after-tag 461, `little-endian`), whose effects gcc's program depends on, is refused by name since queue 870 |
| the `scalar_storage_order` attribute | a structure's scalars in the other byte order: ci laid them out in the target's without a word; refused by name on a structure's or union's definition and on a typedef of one since the user's ruling of 2026-12-22 (after-tag 419, §7.9), its own class `scalar-storage-order` (deferred: building it after the tag); `"little-endian"`, x86-64's own order, built since after-tag 429 (the user, 2026-12-22 07:26 UTC) |
| the `weakref` and `ifunc` attributes | another symbol's, or none's: a reference to the name is refused by name since queue 870 (a call faulted, "undefined function") |

CS35 (decided 2026-10-28): `__int128` and `_BitInt` beyond 64 bits are in (as 64-bit limbs in `crt`);
`long double` was in as `double` (§12.5, CS35), not as x87 extended arithmetic, its differences the class
`long-double` (until queue 522, below).
Since queue 522 (CR3 (a), the user's ruling of 2026-11-22) `long double` (and `_Float64x`) is x87's extended in software
(crt's WType Float, N 80: 16 bytes, 16-aligned, a 64-bit significand with its integer bit, LDBL_MANT_DIG 64), as c/target's
ABI has it, musl read in the same configuration; x87's `fsqrt` and `fpatan` templates are lowered to `sqrtl` and `atan2l`.
`<fenv.h>`'s flags and rounding directions are crt's (FFlags, RoundMode): raised and honoured by the software formats and
the wide integer conversions; float and double arithmetic raises FE_INVALID for a NaN result of an invalid operation or a
signaling operand, nothing else (no FE_INEXACT, FE_OVERFLOW, and round to nearest only, for the hardware formats), unless the
program asks: one that names `fetestexcept`, `fegetexceptflag`, `fegetenv` or `feholdexcept` has the command `(fpflags)` first in its
node program, and its float and double operations then raise every flag x86-64's do (fp-flags-1224, doc/core/SPEC.md §12).
A conversion between two of these formats, or one of them and `_Float16`, is an operation too (Annex F): it quiets a signaling NaN
and raises FE_INVALID (`r32` and `r16`; test/c/run/snan-convert.c), where a copy at one type keeps its bits (op-fcv-1223).
A program reaches no other direction: `fesetround` and `fesetenv` refuse them (§12.2, c-left-3-1223).
**A wide NaN keeps its sign and payload** (queue 854, after-tag 149 and 150). An operation of the software formats with a NaN
operand gives that NaN, quieted (FE_INVALID when an operand is signaling): of two, long double takes x87's (Intel SDM vol. 1,
Table 4-7: the larger significand, so a QNaN before an SNaN; equal ones the positive) and `_Float128` libgcc's soft-fp on x86
(config/i386/sfp-machine.h's `_FP_CHOOSENAN`: the larger fraction, equal ones the first operand for `+` and `*`, the second
for `-` and `/`); a subtraction keeps a NaN operand's sign. An invalid operation of no NaN operand gives the format's default
NaN, negative in both: x87's indefinite and soft-fp's `_FP_NANSIGN_Q` 1 (`_Float128`'s was positive before). A NaN
converted between the two keeps its sign and the top of its payload, quieted, as soft-fp's FP_TRUNC and FP_EXTEND (the
fraction shifted by 49). test/c/run/wide-nan-prop.c, wide-nan-rules.c, f128-nan-to-ld.c and wide-nan-conv.c check them by
bits.
**An invalid operation's NaN has gcc -O0's sign at each stage, on every host** (queue 854, after-tag 126; the host's default
NaN is negative on x86, positive on arm64, and both the checker's folds and crt's double arithmetic took it). The checker
folds a NaN operand to itself, quieted, its sign and payload kept (fold-const.cc's const_binop); an operation of no NaN
operand whose result is a NaN only in the initializer of an object of static storage, of a constexpr object or of a
file-scope, static or constexpr compound literal (gcc's `in_init`, folding with `flag_trapping_math` off), there real.cc's
canonical NaN: positive for `inf - inf`, the operands' signs' xor for `0 * inf`, `0 / 0` and `inf / inf`. Elsewhere it is
not a constant (gcc -O0 computes it), and crt's double arithmetic gives x86's: a NaN operand quieted, the left one's
first (SSE's first source), else the default NaN 0xfff8000000000000 (float 0xffc00000 by its rounding), as long double's
and `_Float128`'s defaults above. test/c/run/nan-fold-sign.c checks both stages by bits.
**An overflow and a division by 0 fold only where an invalid operation does** (item 351, decision 86; main's gcc 15.2 on
data/885p's f1: `if (1e308 * 10.0) return 1; return nowhere ();` does not link). const_binop declines, under
flag_trapping_math, a division by +0 or -0 (whatever the dividend, a NaN too: the test comes before it returns a NaN operand)
and a result that is an infinity of finite operands in the operation's format (a float's after rounding to float, a long
double's in x87's format), as it declines an invalid operation's NaN. The checker folds each only in a static initializer
(there the infinity, or the NaN above); elsewhere it is no constant, computed at run time, its condition unfolded (884-run's
f1). An inexact result and an underflow (to a subnormal or 0) still fold, as gcc folds them without -frounding-math; so do an
infinite operand's results (`__builtin_inf () * 2.0`) and a conversion that overflows (`(float) 1e300`,
fold_convert_const_real_from_real). **A complex constant's part alike** (item 351's complex round, decision 86, gcc 15.2's
answers data/885r, which settle it): c-typeck.cc's build_binary_op splits a real and a complex operand's operation into its
parts, and const_binop declines a part that overflows or divides by 0 as it declines a real one (`trap-refused?`, the same
rule). The other part keeps its value: the checker keeps a complex constant's parts one by one (`complex-pcv`), a declined part
none, and a condition is true when a part is a constant not 0, whatever the other (§7.8). So `if ((1e308 + 1.0i) * 10.0)`
folds by its imaginary part, 10.0 (v11, 1), and `(1e308 + 0.0i) * 10.0`, `(1e308 + 0.0i) + (1e308 + 0.0i)` and `(1.0 + 1.0i)
/ 0.0` fold nothing (v13, v15, v16: gcc's link refuses `nowhere`). The 885q fix-up, which folded a complex part's overflow
(`*cx-part*`), is undone. A product or quotient of two complex operands (`mpc-part`, `mpc-quot-part`: do_mpc_ckconv) folds both
parts or none (v19); a conversion to a complex type converts each part as a real one (`complex-pcv`, `conv-res`: an overflow
too), a declined part staying none (item 368's round, data/885s v25, 25). 884-run's v11, v13 to v20 and v24 to v27.

**Decimal constant expressions too** (c-real-1223). They were folded through doubles, in silence: `0.1DD + 0.2DD == 0.3DD` was 0,
`1E-383DD > 0` 0, `(_Decimal128) 0.1DD` a double's digits. A decimal constant's `:ld` is its exact value on its format's grid
(`dec-grid`: rounded once, half to even, IEEE 754's preferred quantum, a subnormal's digits dropped), and it goes the way of the wide
types' below. A binary value converted to a decimal format that holds it has the quantum nearest 1, as libgcc's at run time (gcc's
own folding gives 100.0 as 10E1: equal, other bytes). A decimal operand beside a binary floating or a complex one is refused, the
constraint of C23 6.5 (`dec-mix!`). A decimal NaN compares unordered in ci's evaluator too (`WCmp`). test/c/run/decimal-const.c,
decimal-nan.c.

**Constant expressions of the wide types fold in their own format** (queue 836, after-tag 58 and its addendum). gcc folds a
`long double` constant expression in x87's format (real.cc at XFmode, at -O0 as at -O2); ci's checker folded it through a
double, so `1.0L / 3` was the double 1/3 widened (its low 11 significand bits 0), `(long double)18446744073709551615ULL - 1`
was 2^64 (gcc 2^64 - 2) and `0x1p-16440L * 2` was 0 (gcc the denormal 2^-16439). The checker's result keeps the exact value
(`:ld`, a BigDecimal on the format's grid) beside its double (`:v`, the nearest) through `+ - * /` (rounded once, half to
even, the quotient from the integers' ratio, denormals at the format's quantum, 2^-16445 for x87's and 2^-16494 for
binary128's, past the range an infinity), unary `-`, `?:`
(either form), the comma, `__builtin_assoc_barrier`, `_Generic` (the chosen operand's result) and a constexpr object's uses;
a comparison takes the exact values (an infinity beyond every finite value, a NaN unordered); a conversion from one, cast or
implicit in `?:` or a constexpr object, rounds the exact value once (to `float`, `double`, `_Float16`, `__bf16`: not through
the double; to an integer truncated, as before for a double, and a value past the integer's range wrapped where gcc's fold
saturates, after-tag 122; to `bool` 1 unless 0); `!`, `&&`, `||` and `?:`'s condition take
its truth from the exact value (a denormal below double's range is true); `__builtin_isinfl`, `isnanl` and `finitel` of one
are finite (`1e4000L`'s double is infinite). The builder takes `:ld` as before (const-node's q80 and q128 constants), so the
static, automatic and constexpr objects and every folded use carry the 64 (113) bits. An infinity, a NaN, a zero divisor
and a zero sum take IEEE 754's classes as gcc's real.cc does (do_add, do_multiply, do_divide; queue 836's review, M1 and M3),
each operand classed by its exact value, never by its double (`1e4000L`'s double is infinite, `0x1p-16000L`'s 0): `inf -
1e4000L` is an infinity, `0x1p-16000L / 0.0L` one of the quotient's sign, `1e4000L - 1e4000L` +0 (an exact zero sum is -0
only for -0 + -0), `inf - inf` a NaN of sign +, `0 * inf`, `0 / 0` and `inf / inf` one of the product's sign, a NaN operand
itself. Not folded at the format, as before: complex `long double` arithmetic (its parts through double), a conversion to a
decimal type, and `__builtin_fabsl` and `copysignl` (built as run-time operations on the exact constant). A folded NaN
is queue 854's, above: an invalid operation is folded in a static initializer alone and left to run time elsewhere, and a NaN
operand is the value, quieted, its own sign kept. ci-run's ldouble-fold.c holds the cases, each against its bits derived from the format and against the same
operation at run time on volatile operands. Two choices, built as recommended, **not ruled**:

> **Q836-D1. Where the exact value lives.** (a) Beside the double: `:ld` on every result of a wide type, `:v` its nearest double
> for the readers of doubles, the readers of truth, comparison and conversion taught `:ld`; built. (b) `:v` itself a BigDecimal
> for the wide types, every reader of `:v` (the builder, the annotations, the constexpr rules, c2r's `:value`) taught it.
> **Recommendation: (a)**: the checker had `:ld` already for literals and casts (CS235, review 110), and (b) changes every
> consumer of `:value` at once. Under (a) a consumer of the checker's results that takes a folded wide value must read `:ld`
> (the raised forms' `:c.res`), not `:value` alone: cgo does (cgo.ae's `wide-folded`), c2r must (its `f80-folded` and
> num.arith's fold; the K2 line's diff in 836's review, point 8).

> **Q836-D2. `_Float128` and `_Float64x` too.** (a) Every kind of `wide-formats` folds in its format: `long double` and
> `_Float64x` at x87's 64 bits, `_Float128` at binary128's 113 (`1.0F128 / 3` is 0x3ffd5555...5555); built. (b) `long double`
> alone, `_Float128` still through double. **Recommendation: (a)**: gcc folds `_Float128` in its format too, and the
> code is one path.

**The x86 intrinsics** (c-mm-1224). `<immintrin.h>` and the headers it includes (c/include/) had declarations alone, and a call stopped the run. Each function now has a body, C over
the GNU vector types above, so every road that has those has it, on every host: what postgres (`_mm_crc32_u8`, `_u32`, `_u64`, `_mm_pause`), OCaml's libraries (`_mm_set_sd`, `_mm_min_sd`,
`_mm_max_sd`, `_mm_cvtsd_f64`, xxhash's) and the corpora name, of SSE to SSE4.2 and AVX. The row ci-run/x86-intrinsics.c holds each to the answers of gcc 15.2's own headers over
the values where lanes go wrong: the integers' ends, saturation, shifts at and past the width, zeros' signs, infinities, a NaN on either side. ci-run/x86-intrinsics-bits.c holds what its hashes leave out: `_mm_round_pd`'s exception flags and quiet NaN, and which operand min and max give,
bit for bit. What stays apart:
- `_mm_rcp_ps`, `_mm_rsqrt_ps` and `_mm256_rsqrt_ps` are declared only, and a call is refused by name (class `intrinsics-declared`): the Guide gives a bound for their error, each processor its own table
  within it. Not ruled: the exact quotient is within the bound too, but differs from any processor's answer, silently.
- The functions need no `-msse4.2` or `-mavx`, which gcc asks for; and a count or a selector that gcc wants constant may be a variable.
- An aligned load or store of a misaligned address is done, where the processor faults (undefined in C).
- Any other name of the Guide's is not declared: the checker refuses it where its result is used as a vector, and a call for its effect alone (`_mm_setcsr(n);`) stops by name,
  "undefined function _mm_setcsr".

**Words taken and dropped without a word** (c-words-1224; built as main ruled, not ruled by the user). The cures:
- `__start_SEC` and `__stop_SEC` bound the objects of a section whose name is a C identifier (GNU ld's orphan sections). At the link's end, each such
  section's objects are one block in the link's order, each at its alignment: file-scope objects, static locals, both links (arbace.c.build's
  section-blocks!). A section of functions is bounded by the lowest of their addresses and by 16 bytes past the highest. gcc refuses a section
  of read-only and writable objects, or of objects and functions, as a section type conflict, and so does ci. A thread-local object in a section
  is refused by name (`by-design`). The blocks are laid out as ld lays them: each unit's objects in its place in the link's order, as the unit
  declares them. The order may differ from gcc -O0's where a static local stands between them (ci puts the unit's static locals after its
  file-scope objects, as the link meets them: 1 3 5 4 2 where gcc has 1 2 3 4 5) or an `extern` declaration comes first (gcc's place is the
  declaration's). A definition the link does not take (a weak one another unit's overrides) keeps its bytes there under no name. An object alias
  of a member is the member's place in the block. A section named on any of the unit's file-scope declarations is the definition's.
- An object has an alignment from its size (c-align16-1224; built as main ruled, not ruled by the user; arbace.c.build's room-align), on both hosts
  gcc's on x86-64. A static array, structure or union of 32 bytes or more stands at 32, one of 16 at 16, one of 8 at 8 (ix86_data_alignment;
  at most 16 in a thread's storage), unless its own declaration gives an alignment, a lower one too. An automatic one of 16 bytes or more
  stands at 16, but a `va_list` at its type's 8 (ix86_local_alignment). The x86-64 psABI promises the arrays' 16 (3.1.2), so a program may rely on it. A section of such objects
  has gcc's padding: a walk from `__start_` needs `aligned (8)`, the linker-set idiom's, on ci as with gcc. A string literal of 31 bytes or more,
  the NUL's counted, stands at 8, a wide one by its bytes too (ix86_constant_alignment; not gcc's at -Os, which ci has no part of); a shorter
  one and a parameter's object have their type's alignment. `__func__` stands as the static array it is (c-cures-3-1226). The rows: ci-run/align-room.c (mutants CI_ALIGN_MUTANT=room, string and va-list).
- The symbols of ld's default script (`__executable_start`, `etext`, `_etext`, `__etext`, `edata`, `_edata`, `__bss_start`, `end`, `_end`) are
  placed when no unit defines them. They go at crt.Text, at crt.Rodata0 (above every function and label) and at crt.Heap (above every static;
  ci keeps no .bss apart). `bin/ci run` links under its own id (`CI_RUN_LINK_ID`, default `bin-ci-run`), so an object or a function nothing
  defines is refused by name, as gcc's link refuses it. the MLIR runner stays unbound. `bin/ci nodes` asks the same of a program
  without an id (nodes-missing-1230; `arbace.c.runtime/*told*`): the refusal says who names each missing name and in which file, and a name only code
  that gcc -O0 drops names is told, on the standard error and in the node program's last lines (`; dead-only FN NAME WHO`, a comment to every reader but
  native-exe, doc/core/BACKEND-PILOT.md §27.10). `--host-natives` leaves both out: a library whose host registers functions of its own at run time
  (`bin/pyi-clib`, Bun's `ccomp.bash`, the MLIR runner's object).
- GNU's mode on an enumeration's definition is its precision: the integer type of the mode's bits, unsigned when no value is negative
  (enum-mode-type). Values the mode cannot hold get gcc's "specified mode too small for enumerated values".
- aligned(N) on a function puts it at a multiple of N: the link gives it an id that is a multiple of N/16, the ids before it gaps. Past 4 MiB
  is refused by name. A declaration after the definition that raises it, a function's or an object's, counts too (check.ae's late-aligns!), and so does a
  block's declaration of the name (`extern int o __attribute__ ((aligned (1024)));` in a function: gcc merges it into the symbol).
- `__builtin_return_address (0)` is crt.LabelBase - 1, a place in the text that no function or label begins at. It is not 0, but it is not
  a return address: ci keeps none. A level above 0 is refused by name.
- `__builtin_object_size` and `__builtin_dynamic_object_size` of an object's address (`&x`, `&x.m`, `&a[2]`, an array that decays) are folded
  as gcc folds an ADDR_EXPR at -O0. Types 0 and 2 give the bytes to the end of the declared object, types 1 and 3 the bytes to the end of
  the closest subobject. An object whose flexible array member its initializer gives bytes counts them (a file-scope object of another unit,
  or a static local, stays unknown): it ends where that array does, or at its type's size where that is more, for the array may begin in the
  padding of a structure's tail, and in a union begins at the start (c-cures-3b-1226: ci added the array's bytes to the type's size, 24 for
  `union { char a; int b[]; } u = { .b = { 1, 2, 3, 4, 5 } }`, gcc 20; ci-run/object-size-flex.c). The closest subobject of an array's element is that array (`&m[1][2]` of `int m[3][4]`: the row). A
  string literal, a pointer conversion and a constant added to a known pointer are followed (the sum's subobject unknown). So are an address through an integer of its
  size, a comma's last operand, the arm a constant condition takes (`1 ? ga : lb`), either of two arms written alike (`k ? ga : ga`) and what a `_Generic` or a `__builtin_choose_expr`
  chooses (`os-chosen`, small-check-1230). One of two by the running program's condition, `k ? b : b + 4` of `char b[12]`, is the unknown, -1 -1 0 0, as gcc 15.2's at -O0; at -O1 and -O2 gcc has
  12 12 8 8, the most of the two for types 0 and 1, which c2r's kernel objects answer too (doc/core/SPEC.md §15.56, §15.83), and the least for 2 and 3, the unknown there. One moved back (`&buf[16] - 4`) is unknown, as with gcc. A pointer's
  object stays unknown: ci follows -O0, where gcc -O2 may know it. Where gcc -O0 knows more, ci gives the unknown, which never stops a
  right program: a member through a pointer conversion of a known pointer (`&((struct s *) ga)->b`, `((struct s *) ga)->a`), an index
  gcc folds that the checker does not (`&ga[n * 0]`), a conditional whose condition gcc folds and the checker does not (`k * 0 ? ga : lb`, `ga ? ga : lb`), or whose
  arm not taken has an effect (`1 ? ga : f ()`), a place through a conditional (`(1 ? &g1 : &g2)->a`), a statement
  expression's value (`({ ga; })`), a parameter's object for types 0 and 1 (`&argc`), and the dynamic builtin of a null pointer for
  type 0 (gcc's 0). Where ci knows more: a constexpr object is a constant to ci, so `&ga[kx]` of `constexpr int kx = 2` is 14, the
  true size, which gcc -O0 leaves unknown (it knows `ga + kx`, 14 too); ours (c-words-roads-2-1224, abf570's ow.c).
  An argument with a side effect anywhere (`effects?`, a volatile read too: `(row++, buf)`, `&buf[row++]`) has the unknown, and nothing of it is
  evaluated, as gcc's (ab9aa's a.c).
- The checker refuses, in gcc's words, a mode on a pointer (other than its own), on a function or on an array; an asm operand's or goto
  label's name used twice; an input's matching constraint that is not an output's; an array in a block whose size is a comma's (no
  constant expression: a VLA, so an extern one has linkage); and aligned on a parameter.
- `__builtin_expect` and `__builtin_expect_with_probability` of a first operand gcc folds to a constant are that constant: the others are dropped,
  and what they do with them (c2r-hosted-noted-1226; gcc 15.2 at -O0 to -O2). gcc folds more than C's constants: `x * 0`, `0 && x`, `x - x`, `(unsigned) x >= 0`. An
  effect in the first is kept, and the others' then too (`f () && 0`, `v * 0` of a volatile v, `(x, 0)`). ci tells the folded and the not folded of usual shapes apart
  (arbace.c.build's fold-shape: a constant; the objects read, none twice, under operators no constant makes trivial); one it cannot tell, another `__builtin_expect` among them (gcc keeps the inner one alone), is refused by name, but only where
  the other operands have an effect. A const object is read, as at -O0; from -O1 gcc folds it, so cgo and c2r refuse it, and so does an object of ours (native-obj's `refused-expect-const`; confirmed as built with the rest, the user, 2026-12-28 20:31 UTC). cstruct leaves dropped operands out of the operation, so cgo and c2r follow.
  An address is a constant only in static storage (`&ox`, its constant offset too); an automatic or a thread-local object's, one at a running index or from a pointer that is
  read, and a weak name's itself are not, and the effect is kept (expect-1228; gcc 15.2 on arm64, 485 first operands at -O0 and -O2). Where fold-shape cannot tell,
  `two-answers?` evaluates the first operand exactly for values made of its constants: two that give two answers, neither with undefined behaviour, and no fold makes a
  constant of it (`x * 2 == 4`, `p != 0`, `(x & 3) == 2`); one answer says nothing, and it stays refused. In an object for a machine whose arguments go left to right (§15.69) the first
  operand is read before the others' effects. **The two gccs differ here, and so do we on purpose:** with `g` 4 and a call in the second operand that sets it to 7, arm64's gcc 15.2 gives
  `__builtin_expect(g, f())` 4, x86-64's (15.2 and 16.2, -O0 and -O2) 7; x86-64's objects and ci do the effects first, arm64's objects alone read first.
  Rows in ci-run/builtin-operands.c; judge/words/expect-fold.c refused; mutants `expect-drop`, `expect-fold`; native-obj's `wagers` and `a64/turns`.
- The rows: ci-run/fn-aligned.c, sections.c, enum-mode.c, return-address.c, object-size.c, object-size-back.c (each checking itself), ci-refused/words.c, and
  c.judge-test's words-link-run, words-refused-run, words-section-weak-run and words-fragment-unit (the fragment unit's key lists,
  arbace.kernel.llvm's). Each fails under its mutant `CI_WORDS_MUTANT` (`align`, `sections`, `sectorder`, `sectdecl`, `sectweak`, `mode`,
  `retaddr`, `objsize`, `osflex`, `osrow`, `osback`, `osarm`, `osarms`, `oseffect`, `alignlate`, `linksyms`, `linkid`, `refusals`, `llvmkeys`).
- The other roads, run (c-words-roads-1224; built as main ruled, not ruled by the user). The core's evaluator and native code
  (`bin/core-kernel flat` and `native`) raise ci's node program, linked under the program's id, so they carry every word of the
  link and the builder: fn-aligned.c, sections.c, enum-mode.c, return-address.c, object-size.c and link-syms.c give gcc -O0's
  answers on both, and nowhere.c, section-conflict.c, section-tls.c and return-address-1.c are refused by name when the unit is
  built. c2r prints from the checker's forms, not from the node program, and four words were silently wrong there; each is now
  refused by name (arbace.kernel.c2r, each fixture of test/core/kernel pinned by its `c2r-expect:` lines):
  - aligned(N) over 16 on a function: no attribute of stable Rust aligns a function, so it is refused `c2r-symbol`
    (c2r-fn-aligned.c; translate-fn), an alignment a declaration after the definition gives too (the checker's late-aligns!).
  - `__builtin_object_size` of an operand whose object ci may know: c2r printed the unknown where ci folds, so it is not yet,
    unless ci surely answers the unknown (os-unknown?): a pointer loaded or returned, a conversion or a constant offset of one,
    a varying offset or index (a constexpr object's load is no varying one, os-const?, nor an offset's integer operand an
    unknown pointer, os-pointer-val?: ci folds `ga + kx`), a place through such
    a pointer (`sp->a`, FORTIFY's shape, `&gp[3]`), or an operand with a side effect anywhere (os-effect?: `(k++, a)`,
    `&a[k++]`, gcc's unknown, nothing evaluated). c2r does not fold it itself while
    ci's fold is still settling (c2r-object-size.c, c2r-object-size-unknown.c; builtin-value, os-folded!).
    c2r-constant-p.c asks pointers' objects, which are the unknown on every road. The dynamic one's unknown is gcc's and ci's,
    0 for types 2 and 3.
  - An object nothing defines: c2r's link of the C was unbound, so `nowhere` sat at 0 on both sides, a hollow both-fault. The C
    is now linked under the program's id, and the link's refusal is a `c2r-symbol` row (c2r-link-nowhere.c; -main's sample).
  - What the checker notes of a unit (its unsupported-key: `scalar_storage_order` of the other order, `hardbool`, `#pragma weak`,
    `#pragma redefine_extname`, a mode in a type name, an address space, an object in `.init_array`, a block's register variable of
    rsp): ci's builder refuses it, and c2r printed it without a word. Refused `c2r-symbol` by the same name, `(unit)` its key
    (c2r-hosted-noted-1226; c2r-noted-order.c, -hardbool.c, -weak.c, -extname.c and the pair c2r-tu-noted.c; unit-note, C2R_FAULT
    noted). An object alone is not asked here. No program recorded as passing moves: of the run corpora two hold such a word,
    torture-execute/pr87623.c and torture-execute-mirror/pr86659-1.c, both refused by ci's own record.
  - `__start_SEC` and `__stop_SEC`: the judge's route lowers the crate's IR to C without its globals' sections
    (arbace.cpp.lower), so the bounds bound nothing (a copy of sections.c without weak bounds printed 55). Refused
    `c2r-symbol` (c2r-section-bounds.c; weak-ref!).
  - enum-mode.c and link-syms.c are translated and their runs equal ci's: the mode is the checker's type, and the linker's
    symbols are placed in the route's link too (link-syms.c judged through a copy that takes no address of main, since c2r's
    `(char *) main` is the types judge's E0308). return-address.c is refused `c2r-frame` and sections.c `c2r-symbol`, as
    before.

## 15. Coverage

These tables check the spec against cc's productions (what the port parses) and N3220's syntax summary.

### 15.1 cc's productions

cc's `ast.go` (go-whim `80c49bf5`, crefactor/cc) has 85 node types and their cases; each case maps to:

| cc node (cases) | form |
|---|---|
| `TranslationUnit`, `ExternalDeclaration` (`FuncDef`, `Decl`, `AsmStmt`, `Empty`) | the unit's forms (§4); `c/defn`; a declaration form; `(c/asm ...)`; `:full`'s |
| `FunctionDefinition`, `DeclarationList` (K&R) | `c/defn`, `^:c/kr` (§6.4) |
| `Declaration` (`Decl`, `Assert`, `Auto`), `InitDeclaratorList`, `InitDeclarator` (`Decl`, `Init`) | `c/var`, `c/declare`, `c/typedef`, `c/group`, `c/static-assert`; `Auto` is the old GNU `__auto_type` (`^:c/auto-type` with no tag); since kernel-demo K1 `__auto_type` among qualifiers and storage classes (`static const __auto_type x = ...`, a `TypeSpecifierAutoType` in the specifiers) is the same `c/var`, its storage classes the name's metadata and its qualifiers `:c/auto-quals [const ...]` |
| `DeclarationSpecifiers` (`Storage`, `TypeSpec`, `TypeQual`, `Func`, `AlignSpec`, `Attr`), `SpecifierQualifierList` | metadata (§6.1) and type forms (§5.1) |
| `StorageClassSpecifier` (`Typedef`, `Extern`, `Static`, `Auto`, `Register`, `ThreadLocal`, `Declspec`, `Constexpr`) | `c/typedef`; `^:extern` ... `^:constexpr`; `__declspec` read and printed (§14) |
| `TypeSpecifier` (`Void` ... `BitInt`, `Int128`, `Uint128`, `Float16`, `BFloat16`, `Float32`...`Float128x`, `Decimal32/64/128`, `Complex`, `Imaginary`, `StructOrUnion`, `Enum`, `TypeName`, `TypeofExpr`, `TypeofType`, `Atomic`) | the type symbols and forms of §5.1 (`_Imaginary`: gcc does not implement Annex G's imaginary types; refused as the reference refuses) |
| `TypeQualifier` (`Const`, `Restrict`, `Volatile`, `Atomic`, `Nonnull`, `Attr`), `TypeQualifiers` | `const`, `restrict`, `volatile`, `atomic` forms; `_Nonnull` §14; attributes §5.6 |
| `FunctionSpecifier` (`Inline`, `Noreturn`) | `^:inline`, `^:noreturn` |
| `AlignmentSpecifier` (`Type`, `Expr`) | `:c/alignas-type`, `:c/alignas` |
| `AtomicTypeSpecifier` | `(atomic T)` |
| `StructOrUnionSpecifier` (`Def`, `Tag`), `StructOrUnion`, `StructDeclarationList`, `StructDeclaration` (`Decl`, `Assert`), `StructDeclaratorList`, `StructDeclarator` (`Decl`, `BitField`) | `(struct ...)`, `(union ...)`, members (§5.4) |
| `EnumSpecifier` (`Def`, `Tag`), `EnumTypeSpecifier`, `EnumeratorList`, `Enumerator` (`Ident`, `Expr`) | `(enum ...)` (§5.5) |
| `Declarator`, `DirectDeclarator` (`Ident`, `Decl`, `Arr`, `StaticArr`, `ArrStatic`, `Star`, `FuncParam`, `FuncIdent`), `Pointer` (`TypeQual`, `Ptr`, `Block`) | the name and its type form read outward (§1, 6); `FuncIdent` is the K&R identifier list; `Block` (Apple's `^`) is refused as gcc refuses it |
| `AbstractDeclarator`, `DirectAbstractDeclarator` (`Decl`, `Arr`, `StaticArr`, `ArrStatic`, `ArrStar`, `Func`), `TypeName` | type forms |
| `ParameterTypeList` (`List`, `Var`), `ParameterList`, `ParameterDeclaration` (`Decl`, `Abstract`), `IdentifierList` | parameter vectors (§5.3) |
| `Initializer` (`Expr`, `InitList`), `InitializerList`, `Designation`, `DesignatorList`, `Designator` (`Index`, `Index2`, `Field`, `Field2`) | `init`, `at`, `:member` (§6.9); `Index2` is GNU's range, `Field2` GNU's `field:` designator (`:field` the same) |
| `StaticAssertDeclaration` | `c/static-assert` |
| `AttributeSpecifierList`, `AttributeSpecifier`, `AttributeValueList`, `AttributeValue` (`Ident`, `Expr`) and the delta's `BalancedTokenSequence` | `:c/attrs`, `:c/gnu-attrs` (§5.6) |
| `Statement` (`Labeled`, `Compound`, `Expr`, `Selection`, `Iteration`, `Jump`, `Asm`), `CompoundStatement`, `BlockItemList`, `BlockItem` (`Decl`, `Label`, `Stmt`, `FuncDef`), `LabelDeclaration` | §7.2, §7.3; `FuncDef` a nested `c/defn`; `LabelDeclaration` `c/local-labels` |
| `LabeledStatement` (`Label`, `CaseLabel`, `Range`, `Default`) | `(label :L)`, `(case v)`, `(case lo hi)`, `(default)` |
| `ExpressionStatement` | the expression; an empty one: nothing (N4) |
| `SelectionStatement` (`If`, `IfElse`, `Switch`) | `when`, `if`, `cond`, `switch` |
| `IterationStatement` (`While`, `Do`, `For`, `ForDecl`) | `while`, `do-while`, `for` |
| `JumpStatement` (`Goto`, `GotoExpr`, `Continue`, `Break`, `Return`) | `goto`, `goto*`, `continue`, `break`, `return` |
| `AsmStatement`, `Asm`, `AsmArgList`, `AsmExpressionList`, `AsmIndex`, `AsmQualifierList`, `AsmQualifier` (`Volatile`, `Inline`, `Goto`) | `c/asm` (§7.9) |
| `ExpressionList` (`Assign`, `Comma`), `AssignmentExpression` (`Cond`, `Assign`, `Mul` ... `Or`), `ConditionalExpression` (`LOr`, `Cond`) | `comma`; `set!`; `?` |
| `LogicalOrExpression`, `LogicalAndExpression`, `InclusiveOrExpression`, `ExclusiveOrExpression`, `AndExpression`, `EqualityExpression`, `RelationalExpression`, `ShiftExpression`, `AdditiveExpression`, `MultiplicativeExpression` (each case one operator) | the operators of §7.5 |
| `CastExpression` (`Unary`, `Cast`) | `conv` |
| `UnaryExpression` (`Postfix`, `Inc`, `Dec`, `Addrof`, `Deref`, `Plus`, `Minus`, `Cpl`, `Not`, `SizeofExpr`, `SizeofType`, `LabelAddr`, `AlignofExpr`, `AlignofType`, `Imag`, `Real`) | `pre-inc!`, `pre-dec!`, `addr`, `@`, `+`, `-`, `bit-not`, `not`, `sizeof`, `sizeof-type`, `label-addr`, `alignof`, `alignof-type`, `imag`, `real` |
| `PostfixExpression` (`Primary`, `Index`, `Call`, `Select`, `PSelect`, `Inc`, `Dec`, `Complit`), `ArgumentExpressionList` | `aget`, calls, `.-f`, `->`, `inc!`, `dec!`, `compound-lit` |
| `PrimaryExpression` (`Ident`, `Int`, `Float`, `Char`, `LChar`, `String`, `LString`, `Expr`, `Stmt`, `Generic`), `GenericSelection`, `GenericAssociationList`, `GenericAssociation` (`Type`, `Default`) | symbols, §8's literals, `^:c/paren`, `stmt-expr`, `generic` |
| `ConstantExpression` | an expression in a constant position |

### 15.2 N3220's syntax (Annex A)

A.2.1 expressions: every production is §7.5-§7.7's (and C23's `nullptr`, `true`, `false`, §8.5;
`constexpr` constants are identifiers). A.2.2 declarations: §5, §6 (C23's attribute specifier sequences
in every position, §5.6; the fixed enum, §5.5; `typeof`, `typeof_unqual`, §5.1; `_BitInt`, §5.1;
storage classes in compound literals, §7.7; the empty initializer, §6.9; `static_assert` without a
message, §6.8; `auto` and `constexpr`, §6.1). A.2.3 statements: §7.3 (labels before declarations and
at a block's end, §7.3). A.2.4 external definitions: §6.4 (unnamed parameters, §5.3). A.3 the
preprocessor: §9 (`#elifdef`, `#elifndef`, `#embed` and its parameters, `#warning`, `__has_include`,
`__has_embed`, `__has_c_attribute`, `__VA_OPT__`). A.1 the lexical grammar: §8 (digit separators, binary
constants, `wb`/`uwb`, `u8` character constants, UAX #31 identifiers, §4.4).

### 15.3 The corpora

`test/c/corpora.edn` lists every corpus with its pin (ccorpus2 v1.6.0, go-whim's c23conf at `80c49bf5`,
gcc 15.2.0's C23 tests from its source tarball, musl 1.2.6's release); each file's `:std` comes from its
corpus or, for gcc's tests, from its `dg-options`.

### 15.4 Reserved heads in C context

- Statements: `let do when if cond switch case default while do-while for label goto goto* break
  continue return`, and the qualified `c/asm c/attr-decl c/local-labels c/expr c/include c/define c/undef
  c/directive c/pragma`.
- Expressions: `+ - * / % << >> == != < <= > >= and or not bit-and bit-or bit-xor bit-not addr set! inc!
  dec! pre-inc! pre-dec! aget aset .-NAME -> conv sizeof sizeof-type alignof alignof-type generic ? comma
  compound-lit init at stmt-expr label-addr real imag va-arg offsetof types-compatible? classify-type
  has-attribute? convertvector bit-cast`, `deref` (from `@`), and the qualified `c/call c/id c/embed`.
- Literals (data, never code): `lit byte-string code-units imaginary`.
- Types (in type positions): `* const volatile restrict atomic array fn struct union enum typeof
  typeof-type typeof-unqual typeof-unqual-type bit-int unsigned-bit-int complex c/bits c/base`.
- Declarations (qualified, at top level or in a `let`): `c/file c/header c/var c/declare c/defn c/typedef
  c/struct c/union c/enum c/group c/static-assert`.

## 16. Worked examples

Each C text below was built by gcc 15.2 (`-std=c23 -pedantic-errors -Wall`, the last `-std=gnu23`) and
run; each forms block was read by Arbace's reader (the main checkout's stage 0, `arbace.core/read` until
end of input). The forms show `:lines` without the layout's metadata; header units' digests are
illustrative. The files are in the C1 worktree's scratch, `.tmp/c1/examples/`.

### 16.1 Declarations and types (`decls.c`, prints `6 8 12 4`)

```c
#include <stddef.h>

struct point { int x, y; };

typedef struct {
    unsigned kind : 3;
    unsigned : 0;
    unsigned flags : 5;
    union { int i; float f; };
    char name[];
} node, *node_ptr;

enum hue : unsigned char { RED, GREEN = 3, BLUE };

static int (*handlers[4])(int, char *);

int (*(*grid)[10])(int);

extern int printf(const char *restrict fmt, ...);

[[nodiscard("check it")]] static inline int area(const struct point *p) {
    return p->x * p->y;
}

int sum(int n, int a[static n]) {
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}

int main(void) {
    struct point p = { .y = 2, .x = 3 };
    int a[] = { [2] = 5, 1, 2 };
    node_ptr q = nullptr;
    (void)q; (void)handlers; (void)grid;
    printf("%d %d %zu %d\n", area(&p), sum(5, a), offsetof(node, name), (int)BLUE);
    return 0;
}
```

```clojure
(in-ns 'c.decls) (c/file "decls.c" :std :c23)
(c/include "<stddef.h>" :unit c.h.2b7e9d01c4a3f586)

(c/struct point [^int x ^int y])

(c/group (struct [^{:tag unsigned :c/bits 3} kind
                  (c/bits unsigned 0)
                  ^{:tag unsigned :c/bits 5} flags
                  (union [^int i ^float f])
                  ^{:tag (array char)} name])
  (c/typedef node c/base)
  (c/typedef node_ptr (* c/base)))

(c/enum ^{:c/underlying unsigned-char} hue [RED [GREEN 3] BLUE])

(c/var ^:static ^{:tag (array 4 (* (fn [int (* char)] int)))} handlers)

(c/var ^{:tag (* (array 10 (* (fn [int] int))))} grid)

(c/declare ^:extern printf ^int [^{:tag (restrict (* (const char)))} fmt &])

(c/defn ^{:c/attrs [[nodiscard "check it"]] :c/attrs-at :decl :static true :inline true} area
  ^int [^{:tag (* (const (struct point)))} p]
  (return (* (-> p x) (-> p y))))

(c/defn sum ^int [^int n ^{:tag ^:c/static (array n int)} a]
  (let [^int s 0]
    (for [^int i 0] (< i n) (inc! i) (set! s + (aget a i)))
    (return s)))

(c/defn main ^int [void]
  (let [^{:tag (struct point)} p (init :y 2 :x 3)
        ^{:tag (array int)} a (init (at 2) 5 1 2)
        ^node_ptr q nil]
    (conv void q) (conv void handlers) (conv void grid)
    (printf "%d %d %zu %d\n" (area (addr p)) (sum 5 a)
            ^{:c/macro "offsetof(node, name)"} (offsetof node :name) (conv int BLUE))
    (return 0)))
```

- `struct point { int x, y; }` declares a tag only: `c/struct`. The shared declarators of the typedef
  of an anonymous struct are a `c/group` (§6.7).
- `static int (*handlers[4])(int, char *)`: read outward, an array of 4 pointers to functions.
- `int a[static n]` is `^:c/static (array n int)`, the metadata inside the tag's form.
- `offsetof(node, name)` is `<stddef.h>`'s macro over `__builtin_offsetof`: the node with its macro.
- The anonymous member `union { int i; float f; }` is an element of the member vector.

### 16.2 Control flow (`control.c`, prints `11 -1 1 abcdefg 3`)

```c
#include <stdio.h>

static int classify(int c) {
    int r = 0;
    switch (c) {
    case 'a':
    case 'e':
        r = 1;
        [[fallthrough]];
    case 'x':
        r += 10;
        break;
    default:
        r = -1;
    }
    return r;
}

static void copy(char *to, const char *from, int count) {
    int n = (count + 3) / 4;
    switch (count % 4) {
    case 0: do { *to++ = *from++;
    case 3:      *to++ = *from++;
    case 2:      *to++ = *from++;
    case 1:      *to++ = *from++;
            } while (--n > 0);
    }
}

int main(void) {
    char buf[8] = {};
    copy(buf, "abcdefg", 7);
    int i = 0;
again:
    i++;
    if (i < 3) goto again;
    int k = i, j;
    for (j = 0; j < 2; j++, k--) continue;
    if (k < 0) goto end;
    printf("%d %d %d %s %d\n", classify('a'), classify('q'), k, buf, i > 2 ? i : -i);
end:
}
```

```clojure
(in-ns 'c.control) (c/file "control.c" :std :c23)
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)

(c/defn ^:static classify ^int [^int c]
  (let [^int r 0]
    (switch c
      (case \a)
      (case \e)
      (set! r 1)
      (c/attr-decl fallthrough)
      (case \x)
      (set! r + 10)
      (break)
      (default)
      (set! r -1))
    (return r)))

(c/defn ^:static copy ^void [^{:tag (* char)} to ^{:tag (* (const char))} from ^int count]
  (let [^int n (/ ^:c/paren (+ count 3) 4)]
    (switch (% count 4)
      (case 0) (do-while (> (pre-dec! n) 0)
                 (set! @(inc! to) @(inc! from))
                 (case 3) (set! @(inc! to) @(inc! from))
                 (case 2) (set! @(inc! to) @(inc! from))
                 (case 1) (set! @(inc! to) @(inc! from))))))

(c/defn main ^int [void]
  (let [^{:tag (array 8 char)} buf (init)]
    (copy buf "abcdefg" 7)
    (let [^int i 0]
      (label :again)
      (inc! i)
      (when (< i 3) (goto :again))
      (let [^int k i
            (c/var ^:c/grouped ^int j)]
        (for [(set! j 0)] (< j 2) (comma (inc! j) (dec! k)) (continue))
        (when (< k 0) (goto :end))
        (printf "%d %d %d %s %d\n" (classify \a) (classify \q) k buf (? (> i 2) i (- i)))
        (label :end)))))
```

- `copy` returns `void`: the vector's tag is `void`, as any return type.
- Duff's device: the `case` labels are items of the `do-while`'s body, inside the `switch`.
- `*to++ = *from++` is `(set! @(inc! to) @(inc! from))`: postfix increments, their old values
  dereferenced.
- `[[fallthrough]];` is an attribute declaration among the items; `end:` at the block's end labels
  nothing (C23).
- `int k = i, j;`: one binding with an initializer and one `c/var` marked `^:c/grouped` (N3).

### 16.3 C23 (`c23.c`, prints `500 0 z 1 4`)

```c
#include <stdio.h>

constexpr int N = 1'000;
static_assert(N == 0b11'1110'1000);

typedef typeof(N) n_type;

static unsigned _BitInt(12) wrap(unsigned _BitInt(12) x) { return x + 1uwb; }

int main(void) {
    auto half = N / 2.0;
    typeof_unqual(N) m = 0;
    unsigned char c = u8'z';
    int *p = nullptr;
    int zeros[4] = {};
    bool ok = p == nullptr && !zeros[3];
    m += (int)wrap(4095);
    printf("%g %d %c %d %d\n", half, m, c, ok, (int)sizeof(n_type));
    return 0;
}
```

```clojure
(in-ns 'c.c23) (c/file "c23.c" :std :c23)
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)

(c/var ^:constexpr ^int N 1000)
(c/static-assert (== N 1000))

(c/typedef n_type (typeof N))

(c/defn ^:static wrap ^{:tag (unsigned-bit-int 12)} [^{:tag (unsigned-bit-int 12)} x]
  (return (+ x (lit (unsigned-bit-int 1) 1))))

(c/defn main ^int [void]
  (let [^:auto half (/ N 2.0)
        ^{:tag (typeof-unqual N)} m 0
        ^unsigned-char c (lit unsigned-char \z)
        ^{:tag (* int)} p nil
        ^{:tag (array 4 int)} zeros (init)
        ^_Bool ok (and (== p nil) (not (aget zeros 3)))]
    (set! m + (conv int (wrap 4095)))
    (printf "%g %d %c %d %d\n" half m c ok (conv int (sizeof-type n_type)))
    (return 0)))
```

- `1'000` and `0b11'1110'1000` are both `1000` (N1; `:full` keeps them).
- `1uwb` is `unsigned _BitInt(1)`: `(lit (unsigned-bit-int 1) 1)`.
- `auto half` has no tag: the checker infers `double` (6.7.10).
- `bool` is `_Bool` (N2); `nullptr` is `nil`; `= {}` is `(init)`.

### 16.4 The preprocessing layer (`square.c`, prints `101`)

```c
/* square.c: macros and conditionals. */
#include <stdio.h>
#define SQUARE(x) ((x) * (x))
#define LIMIT 10

#if LIMIT > 5
static int big = 1;
#else
static int big = 0;
#endif

int main(void) {
    int s = SQUARE(LIMIT) + big; // 101
    printf("%d\n", s);
    return 0;
}
```

`:lines`:

```clojure
(in-ns 'c.square) (c/file "square.c" :std :c23)  ; /* square.c: macros and conditionals. */
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)
(c/define SQUARE [x] "((x) * (x))")
(c/define LIMIT "10")

(c/directive "#if LIMIT > 5")
(c/var ^:static ^int big 1)
(c/directive "#else")

(c/directive "#endif")

(c/defn main ^int [void]
  (let [^int s (+ ^{:c/macro "SQUARE(LIMIT)" :c/paren true :c/aparen #{1 2}} (* 10 10) big)] ; 101
    (printf "%d\n" s)
    (return 0)))
```

The `:lines` print is cemit's text with the directives in place: the inactive group empty, the
invocation recovered (`int s = SQUARE(LIMIT) + big;`). In `:full`, `c/file` carries the comments and
white space, `(c/directive "#else")` the inactive group's text (`:c/inactive "static int big = 0;\n"`),
and every form its `:c/pos`; the print is the file byte for byte:

```clojure
(in-ns 'c.square) (c/file "square.c" :std :c23 :positions :full
  :c/comments [[1 1 "/* square.c: macros and conditionals. */"] [13 34 "// 101"]]
  :c/space [[13 5 "\n    "]])
^{:c/pos [8 1] :c/inactive "static int big = 0;\n"} (c/directive "#else")
```

(Only the layer's shape is shown; §10.2's encoding is C3b's.)

### 16.5 GNU C (`gnu.c`, `-std=gnu23`, prints `2 4 5 2`)

```c
#include <stdio.h>

#define MAX(a, b) ({ __typeof__(a) _a = (a), _b = (b); _a > _b ? _a : _b; })

struct __attribute__((packed)) hdr { char tag; int len; };

static int grade(int score) {
    switch (score) {
    case 90 ... 100: return 4;
    case 80 ... 89: return 3;
    default: return 0;
    }
}

int main(void) {
    static void *jump[] = { &&one, &&two };
    int n = 0;
    goto *jump[n];
one:
    n = MAX(n + 1, 2);
two:
    printf("%d %d %zu %d\n", n, grade(95), sizeof(struct hdr), (int)__builtin_expect(n ?: 7, 1));
    return 0;
}
```

```clojure
(in-ns 'c.gnu) (c/file "gnu.c" :std :gnu23)
(c/include "<stdio.h>" :unit c.h.6f1d0c2a9e43b871)

(c/define MAX [a b] "({ __typeof__(a) _a = (a), _b = (b); _a > _b ? _a : _b; })")

(c/struct ^{:c/gnu-attrs [packed]} hdr [^char tag ^int len])

(c/defn ^:static grade ^int [^int score]
  (switch score
    (case 90 100) (return 4)
    (case 80 89) (return 3)
    (default) (return 0)))

(c/defn main ^int [void]
  (let [(c/var ^:static ^{:tag (array (* void))} jump (init (label-addr :one) (label-addr :two)))
        ^int n 0]
    (goto* (aget jump n))
    (label :one)
    (set! n ^{:c/macro "MAX(n + 1, 2)"}
            (stmt-expr
              (let [^{:tag (typeof (+ n 1))} _a ^:c/paren (+ n 1)
                    ^{:c/aparen #{2}} (c/var ^:c/grouped ^{:tag (typeof (+ n 1))} _b 2)]
                (? (> _a _b) _a _b))))
    (label :two)
    (printf "%d %d %zu %d\n" n (grade 95) (sizeof-type (struct hdr))
            (conv int (__builtin_expect (? n 7) 1)))
    (return 0)))
```

- The statement expression's `let` is the body of `stmt-expr`; its value is its last expression
  statement's, the conditional.
- `n ?: 7` is `(? n 7)`; `case 90 ... 100` is `(case 90 100)`; `&&one` is `(label-addr :one)`.
- `__typeof__(a)` is `(typeof (+ n 1))`: the parentheses are `typeof`'s own. `(b)` is a parenthesized
  literal, so its mark is the `c/var`'s `:c/aparen` (index 2, the initializer); `_b` shares `_a`'s
  specifiers and is `^:c/grouped` (N3).

## 17. Changes to the survey's sketch, open questions

### 17.1 Changes to the survey's §4

The survey's §4 was a sketch; writing this spec against the reader and the reference found these, each
folded in above:

- **A1** `(?: c a b)` is unreadable (the reader refuses a symbol ending in `:`): `(? c a b)`, and GNU's
  `a ?: b` `(? a b)` (§7.5).
- **A2** `(array ^:static 3 T)` is unreadable (a number cannot carry metadata): `^:c/static (array 3 T)`
  (§5.1).
- **A3** `(lit T 1 2)` for a compound literal clashed with `(lit unsigned 42)` for a constant (CS7 (a)):
  compound literals are `(compound-lit T ...)` (§7.7).
- **A4** `(struct ^:anon {fields})` held members in a map (no order, duplicates refused): member vectors
  (§5.4), and `c/struct`, `c/union`, `c/enum` take the type form's arguments (§6.6).
- **A5** Type symbols that are C identifiers (`bool`, `int128`, `decimal64`, `float32`, `wchar_t`,
  `char8_t`) would collide with typedefs of older code: keywords, hyphenated words or reserved
  identifiers only (§5.1); a prefixed literal's type is the base type (`(lit unsigned-char "x")`, §8.4).
- **A6** `c/let` is `let`, as Go forms' (CS6 (a)): in C context it can only mean C's block declaration;
  its bindings take declaration forms too (§7.2).
- **A7** A function's return type is always its parameter vector's tag, `void` included
  (`(c/defn copy ^void [...] ...)`), and a body never yields a value (§6.4).
- **A8** `:includes` on `c/file` is replaced by `c/include` forms where the directives stand (their
  order relative to `c/define` matters), with header units (§4.3, CS30).
- **A9** Doc strings: C has no doc comments, so no comment becomes one (§10.4).
- **A10** `(c/declare ^:extern f (fn [int] int))` is `(c/declare ^:extern f ^int [int])`, the
  signature as `c/defn`'s (§6.3).
- **A11** `(char-const "ab")` is the integer value (`24930`, §8.2), and `L'é'`, `u8'a'` are values of
  their types (CS7 (a)).
- **A12** Labels and `case` labels are items (as the survey had), and `(label :L stmt)` (Go forms') is
  not used.

### 17.2 Open questions

The survey's CS30-CS43 (doc/C23-SURVEY.md, "C1: the plan after CS4 (b)") are this spec's open
questions; the spec follows each recommendation:

- CS30 header units (§4.3); CS31 the order of evaluation (§13.3); CS32 the reference's headers (§13.4);
  CS34 the floating environment (§12.2); CS35 the extended arithmetic types (§12.5, §14); CS41
  parentheses in `:lines` (§7.5); CS43 the fixed epoch (§9.1).
- **Decided (2026-10-28)**: CS30-CS34 and CS36-CS43 as recommended, CS35 with `long double` as `double`
  (§12.5): doc/C23-SURVEY.md, "Decided (2026-10-28): CS30-CS43".

## 18. Sources

- ISO/IEC 9899:2024 (C23); WG14 N3220 (2024-02-22), the working draft whose subclause numbers this spec
  uses, `https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf`.
- System V Application Binary Interface, AMD64 Architecture Processor Supplement (sizes, alignments,
  bit-fields, `_BitInt`); gcc 15.2.0's behaviour on the host (`x86_64-alpine-linux-musl`), measured in
  the C1 worktree's `.tmp/c1/probe/` (`types.c`, `en.c`, `order.c`, `pp.c`, `div.c`, `ovf.c`, `nul.c`,
  `ab.c`, `c23lib.c`), with clang 23.1.4 beside.
- go-whim at `80c49bf53cd6340487ac623f3d6d135b77ac1db6`: `crefactor/cc/ast.go` (the productions of §15.1),
  `crefactor/cc/README.md` (the C23 delta), `crefactor/cemit` and `crefactor/clisp/SPEC.md` (the
  canonical spelling and the outward reading of declarators), read, not copied.
- musl 1.2.6's release (`include/`), pinned in `test/c/corpora.edn`.
- Arbace: doc/go/SPEC.md (the model: §1, §4.4, §7.3-§7.8, §8, §10, §13.5), doc/classes/SPEC.md,
  doc/C23-SURVEY.md (§4-§8, CS1-CS43), doc/classes/JAVA-FRONTEND-SURVEY.md ("As built: JN8").
