# C++ forms: C++ programs written in Clojure

Status: proposed (2026-10-30), milestone CX1 of the C++ crop ([CPP-SURVEY.md](CPP-SURVEY.md) §11, "As built: CX1"), for
the user's acceptance, which is CX1's exit criterion. The user's decisions of 2026-10-30 bind it (the survey's "Decided
(2026-10-30): CP1-CP14"): CP1 (a) C++23 as g++ 15 and clang 23 accept it, read and print for the whole language but
named modules' compiled interfaces; CP2 (a) clang's `-ast-dump=json` through a filtering helper, the libTooling dumper
later if the numbers call for it; CP3 (a) the reader is oracle-fed; CP4 (a) eval is clang's LLVM IR lowered to C forms;
CP5 (a) templates are instantiated by the oracle; CP10 (a) **C++ forms extend C forms** ([../c/SPEC.md](../c/SPEC.md));
CP11 (a) g++ the judge; CP13 (a) modules read and printed as single-TU forms. Nothing implements it yet: the shared
lexer and preprocessor are CX2, the helper `tools/cxxdump` has a first version (§13), the converter and the printer
are CX4-CX5. Where this text departs from the survey's sketch of §3, §17.1 lists the change and why; the questions it
raises for the user are the survey's CP20 and on ("As built: CX1").

This spec defines the **C++ forms**: how a C++ translation unit, as C++23 (ISO/IEC 14882:2024; the clause numbers are
its) and the extensions g++ 15 and clang 23 accept define it, is written as Clojure data in ordinary `.ae` sources. It
says what each form means, what the converter writes and what the oracle gives instead, how the preprocessor's work is
kept, and what is read and printed but by design not evaluated. It is the counterpart of the C forms
([../c/SPEC.md](../c/SPEC.md)), the Go forms ([../go/SPEC.md](../go/SPEC.md)) and the Java forms
([../classes/SPEC.md](../classes/SPEC.md)), and follows the C forms' structure and principles; **everything the C forms
say holds here unless this text says otherwise**, and §1 to §11 only add.

Words used throughout:

- **the reader**: repr/cpp's `read` (`arbace.repr.cpp`, `bin/repr-cpp read`): the shared lexer and preprocessor (CX2),
  the oracle's filtered AST (`tools/cxxdump`, CX3) and **the converter** (`arbace.repr.cpp.convert`, CX4). Every decision
  about forms is the converter's.
- **the printer**: `arbace.repr.cpp.print`, C++ forms → C++ text, in mode `:lines` (one canonical spelling) or `:full`
  (the original text, byte for byte).
- **the oracle**: clang 23.1.4 (`Alpine clang version 23.1.4`), its AST after Sema and its LLVM IR; **the judge**: g++
  15.2.0 (survey §2). **A fact** is what the oracle says about a node and the converter attaches (§12).
- **a consumer**: anything that reads C++ forms for their meaning: the printer, the LLVM-forms lowering (CX6) and the
  checkers of C23's C4 (which does not read C++ forms in v1, survey §9).
- **the target**: linux/amd64, the Itanium C++ ABI, LP64, musl 1.2.6 and libstdc++ 15.2.0 (the host's: `-std=c++23`
  accepted by both compilers on one set of headers).
- **C++ context**: the inside of a C++ declaration form, where the forms mean C++ (the C forms' "C context" with C++'s
  rules: overloading, conversions through constructors, references).
- **the layer**: what the preprocessor consumed and the forms keep beside the program (§10), as the C forms'.

Contents: 1 Principles · 2 A first example · 3 Equivalence: the round trip · 4 Units, files, namespaces, names ·
5 Types · 6 Declarations · 7 Classes · 8 Templates, concepts, constraints · 9 Code · 10 The preprocessing layer ·
11 Positions, comments and mode `:full` · 12 The oracle's facts · 13 `tools/cxxdump`: design and first version ·
14 The host data and the layouts · 15 Read and printed, out of eval and AOT · 16 Coverage · 17 Worked examples ·
18 Changes to the survey's sketch, open questions · 19 Sources.

## 1. Principles

The C forms' nine principles hold. What C++ adds or changes:

1. **C++ forms extend C forms** (CP10 (a)). A declaration or a statement that is valid C++ *and means what it means
   in C* is the C form (`c/var`, `c/defn`, `let`, `if` as `when`/`if`/`cond`, `for`, `while`, `(set! x + e)`,
   `bit-and`, `(conv T e)`, `(* T)`, `(array N T)`, `(fn [...] R)`, `(addr x)`, `@p`): one reader of those heads in
   the printer, one lowering target, `extern "C"` natural. Heads in the `cpp/` family carry everything else. No `cpp/`
   head means what a C head means with other rules; where C++ changes a C construct's meaning (a `struct` is a class,
   `char` literals have type `char`), the C form is kept and the change is the unit's language (the file's `cpp/file`).
2. **The forms are the source as written, not as instantiated.** A template is its definition, its dependent names as
   written (clang keeps them as `UnresolvedLookupExpr`, `CXXDependentScopeMemberExpr`, `DependentScopeDeclRefExpr`);
   its instances are facts beside it (§8.5). Implicit members (`isImplicit`: the special members the compiler
   declares, deduction guides, lambda closure types) are not forms; `= default` and `= delete` are (§7.4).
3. **Resolution is the oracle's** (CP5 (a)): overload resolution, ADL, deduction, SFINAE, conversions, lifetimes of
   temporaries and the order of destructors are not in the forms. The source has no destructor call; nothing is
   written for it. A consumer that needs them takes them from the facts (§12) or from the oracle's IR (CP4).
4. **Qualified names are single symbols with `/`.** `std::chrono::seconds` is `std/chrono/seconds` (the Clojure
   reader refuses `::` inside a symbol); the first `/` of the reader's symbol is its namespace part and the rest its
   name part, which the printer joins back; a consumer splits on `/`. A leading `::` is `(cpp/global x)`. A member of
   a template-id is `(cpp/scope (<> W int) get)` (§5.2).
5. **A template-id is `(<> name arg*)`** in type, expression and declarator position alike, as C++ writes `name<args>`
   (§8.1). The head `<>` is a symbol the reader accepts and no C head uses.
6. **Operators, special member names and literals keep C++'s spellings through heads, not through the lexer.** The
   operator functions are `(operator ==)`, `(operator call)`, `(operator subscript)`, `(operator "new[]")`, `(operator
   conv T)`, `(operator lit "_km")` (§6.3). The destructor has its own head (`cpp/dtor`) because `~` is the reader's
   unquote. Alternative tokens (`and`, `or`, `not`, `bitand`, ... and the digraphs) are `:full`'s: the forms have the
   canonical symbolic operator (§9.1).
7. **Values, not spellings, in `:lines`; every byte in `:full`** (the C forms' principle 7): digit separators, raw
   strings, literal suffix case, `u8`/`u`/`U`/`L` prefixes where the value and type do not need them, specifier order
   and `class` versus `typename` are `:full`'s. The source's parentheses are kept (`^:c/paren`).
8. **One target, one library.** The forms of a unit are for linux/amd64 with g++'s and clang's common predefined
   macros and headers (the host data, §14); a `#if` on the target is decided at read.
9. **The converter writes what reading needs, never what checking derives** (the C forms' principle 9), and what
   reading needs is larger here: which `<` brackets a template, whether `T(x)` is a declaration or a call (survey P6)
   and which names are types are decided by the oracle's AST and are *structure* in the forms; every type, every
   conversion, every constant value, every layout is a fact.

## 2. A first example

`a.cpp` is the survey's probe P1 (`g++ -std=c++23` and `clang++ -std=c++23` accept it; built and run by g++ 15.2 `-O0` it
exits with status 7, clang's build too):

```cpp
#include <vector>
template<class T> struct W { T v; T get() const { return v; } };
template<class T> concept Num = requires(T t){ t+t; };
template<Num T> T twice(T x){ return x+x; }
struct S { S(){} ~S(){} };
int f(){ S s; auto l=[&](int a){ return twice(a)+W<int>{1}.get(); }; try { throw 1; } catch(int){ } return l(2); }
int main(){ std::vector<int> v{1,2}; return f()+v.size(); }
```

As C++ forms (`:lines`, each item on its line; the facts are not shown, §12):

```clojure
(in-ns 'cpp.a) (cpp/file "a.cpp" :std :c++23)
(c/include "<vector>" :unit cpp.h.3a9c0e41d2b7f685)

(cpp/template [(typename T)]
  (cpp/struct W []
    (c/var ^T v)
    (c/defn ^:const get ^T [] (return v))))

(cpp/concept Num [(typename T)]
  (cpp/requires [^T t] (cpp/simple (+ t t))))

(cpp/template [(typename T :constraint Num)]
  (c/defn twice ^T [^T x] (return (+ x x))))

(cpp/struct S []
  (cpp/ctor S [] [])
  (cpp/dtor S))

(c/defn f ^int []
  (let [(c/var ^S s)
        ^auto l (cpp/lambda [&] [^int a]
                  (return (+ (twice a) ((.-get (cpp/brace (<> W int) 1))))))]
    (cpp/try (do (throw 1))
             (cpp/catch [int]))
    (return (l 2))))

(c/defn main ^int []
  (let [^{:tag (<> std/vector int)} v (cpp/brace (<> std/vector int) 1 2)]
    (return (+ (f) (.-size v)))))
```

- A translation unit is a namespace (`cpp.a`); `cpp/file` is `c/file`'s counterpart (§4.2). `#include <vector>` is a
  form where it stands, naming the **header unit** its declarations are (§4.3), read once and shared.
- `template<class T> struct W {...}` is a `cpp/template` form holding the declaration it templates; the parameter
  vector is `[(typename T)]` (`class` and `typename` are one: `:full` keeps the word, §8.1).
- `cpp/concept` is a template of its own (its parameters are its first operand); `requires(T t){ t+t; }` is
  `cpp/requires` with the parameter vector and its requirements (§8.3). `template<Num T>` is the type-constraint
  `:constraint Num` of the parameter.
- A member function is `c/defn` inside the class body, with `^:const` (the cv-qualifier after the parameters) as
  metadata on the name; the return type is the parameter vector's tag, as in C.
- `S(){}` is `(cpp/ctor S [] [])`: the class name, the parameters, the member initializers (none), then the body (empty).
  `~S(){}` is `(cpp/dtor S)`.
- `S s;` is `(c/var ^S s)` among the `let`'s bindings; the constructor call and the destructor call at the end of
  the block are the oracle's, not the forms' (principle 3).
- The lambda is `cpp/lambda`: the capture vector `[&]`, the parameters, the body; no return type was written, so the
  vector has no tag. Its closure type is a fact (`:cpp/closure`).
- `W<int>{1}.get()` is a call of a member access whose object is the braced construction of the template-id
  `(<> W int)`; `v{1,2}` is `(cpp/brace T e*)` as an initializer (§9.4).
- `try {...} catch(int){}` is `cpp/try` with its handlers; `(catch [int])` has an unnamed parameter, as C's
  unnamed parameters (`[int]`).
- `v.size()` is a call of `(.-size v)`: C's member access, a call as C's call of a member function pointer; whether it
  is a data member or a method is the declaration's (a fact).

## 3. Equivalence: the round trip

The C forms' §3.1 gives the levels. For C++ (survey §4.3) they are:

1. **Forms.** The printed text read again gives the same forms (C++ → forms → C++ → forms), metadata included but
   `:line`.
2. **Text.** In mode `:full`, the printed text is the original, byte for byte (no compiler needed).
3. **AST.** The `:lines` print through `tools/cxxdump` (clang's AST of the main file) equals the original's AST
   modulo positions and the dump's per-run ids: the declarations' kinds, names and types, and the expressions' kinds,
   types and referenced declarations (by mangled name or path), compared as data. A unit clang rejects is compared on the
   error's line and kind instead (§3.3).
4. **Code.** The `:lines` print compiled by the judge (`g++ -std=STD -O0 -fno-stack-protector -c`) and by the oracle
   (`clang++ ... -c`), the same base name in two directories, gives each compiler's object file of the original
   byte for byte. Survey probe P7 shows the objects of one compiler are deterministic for the same program.
5. **Behaviour.** A program built from the printed units runs as the original (status and stdout).

Levels 1 and 2 localize a difference; levels 3 and 4 are the read level's judges (the survey's §1). Level 3 is new to
C++ and exists because the forms' meaning is the oracle's: a print that changes how clang reads the program is
visible there even when the code is the same.

### 3.2 Normalizations

The C forms' N1-N6 hold (literal spelling, specifier order and words, grouping of declarators, braces, comments and
white space, macro invocations that are not whole nodes). C++ adds:

- **N7 alternative spellings**: `and`/`&&`, `not`/`!`, `bitand`/`&`, `compl`/`~`, `not_eq`/`!=`, the digraphs
  `<: :> <% %> %: %:%:` (`:full` keeps them, §9.1).
- **N8 `class`/`typename` in a template parameter**, `struct` versus `class` is **kept** (it sets the default access),
  `typedef` versus `using` is **kept** (two heads).
- **N9 elaborated type specifiers**: `struct S s;` and `S s;` are one form when both name the same type; the elaborated
  `enum E` and `class C` in a declaration are kept as written by the oracle's `ElaboratedType` (a fact says it was).
- **N10 trailing and leading return types**: `auto f() -> int` and `int f()` are different forms (`:cpp/trailing`),
  kept (clang keeps the written type location).
- **N11 inline definitions**: a member function defined in the class and one defined outside are different forms; an
  implicit `inline` (a class-body definition, `constexpr`, a template) is derived.

### 3.3 What equivalence does not cover

As the C forms' §3.3: a unit the oracle rejects has no forms (the diagnostics are the oracle's, no Arbace
diagnostics for Sema, survey §4.2); error tests are judged on rejection and the first diagnostic's position against
g++'s. Differences the oracle and the judge legitimately have (survey §5.6: argument evaluation order, undefined
behaviour, `long double`) are classes of the run levels, not of the read.

### 3.4 Nothing lost silently (queue 872)

Two reads by one reader agree on what both lose, so level 1 does not see a loss, and mode `:full` prints the kept text. What the forms
have no place for is kept as its text (`cpp/text`, counted in the read's `:texts`), never dropped. Held by
`test/cpp/selftest/forms-loss.sh`: whole programs, one a kind, whose print's tokens are the source's (`test/cpp/selftest/forms/`), or whose
print stands beside them where the printer's spelling is another (`test/cpp/selftest/forms-head/`).

**The accounting rule.** What stands in the source between a declaration's first token and its name, and between its declarator and its end,
the form accounts for, or the declaration is its text. The reader compares the tokens of the declaration's head, the parser's (macros
expanded, no comment, no directive), with the tokens of the form's print, its own macros expanded: every specifier, the type in its order, the
declarator, the parameters, what follows them, a template's headers, a class's bases, an enumeration's type. A token on one side alone is a
difference in both directions. The two kinds it counts: `requires`, a requires-clause the form has no place for (after a header, after a
declarator), and `unaccounted`, anything else. The rule reads namespace members, class members, local declarations and the declaration of a
range-for. A class or an enumeration defined inside a declaration's type is compared by itself; a deduction guide and a concept are always
text; a lambda's form keeps the whole lambda as text when its head has more than `mutable` and a return type.
Each declarator of a declaration resumes the rule's scans of the declarators before it (their commas, their macro invocations), where the
scan is known to read the same tokens, so the rule's time is linear in a declaration's declarators (after-tag 245: 3,000 declarators read
in 13.1 s, now 1.2 s; `test/cpp/selftest/head-linear.sh`).

What it lets differ, and nothing else (`head-norms`; `test/cpp/selftest/head-rule.sh` shows each where it holds and where it must not):
`:spelling` (`__inline__`, `1U`), `:order` (of the specifiers in one run, of `override final`), `:cv-order` (`int const`, `const volatile`,
in one run: never across a `*` or the parameters), `:int` (`unsigned int`), `:key` (`struct S *p`, `class` in a header), `:parens` (around the
declared name alone, or a whole declarator with nothing behind it), `:param-names` (a type's or a nested declarator's, when no other
parameter and nothing after the list uses the name), `:void` (`(void)`), `:enum-int` (a scoped enumeration's `: int`), `:constexpr-const`
(the variable's own `const` that `constexpr` gives), `:this` (`this->` the print alone writes), `:implicit-int`, and `:attr`, an
attribute that only a compiler's warnings read (below).

Outside the rule: initializers, default member initializers, function bodies and a constructor's member initializers, which are compared with
nothing. There a braced list's elements are counted against the source's at each level (a level or element of the tree alone is left out or
the list is text; `{}` is always an empty list); an expression's lost parts are not found by the reader.

**Where a kept text stands.** A declaration's text is whole, from its first attribute or template header to its `;`, and prints once: in an
init part (`for`, `if`, `switch`) with no second `;`, as a condition `(cpp/decl "P p{1}")`. A parameter's, a catch clause's and a lambda's
have no text of their own: what they stand in is kept.

Its extent is the parser's, never a scan of the source's characters. It begins at the declaration's first token, the attributes of any kind,
`__extension__` and the template headers before it included. It ends with the node when that ends in its `;` or in the `}` of a body; else
at the next `;` of the parser's tokens outside brackets, so that a comment or an empty macro before the `;` is in the text. The items of one
list do not overlap: where two extents do, the two are one text, and a declaration's several declarators are one text when one of them is
(each form of the others goes). Nor is anything between them lost: tokens of the source between two items of a file, a namespace, a linkage
specification or a class that no item has are a text in their place, counted as `unplaced` (a module declaration under an `#if`; a `;` alone
is an empty declaration and is not kept); between two statements of a block they make its function or statement a text.
`test/cpp/selftest/kept-text.sh` keeps each declaration of its programs in turn, at every place one can stand, and each kind of declaration
and of statement with each kind after it.

**Attributes.** An attribute of the source, `__attribute__((...))`, `[[...]]`, `alignas` or `__declspec`, is in the form or the declaration
is its text, kind `attribute`: none is left out because nobody knows it. Beside the head, every attribute inside a declaration is counted,
by its name and arguments, against those of the print: the ones on statements, labels, members, enumerators, template parameters, catch
clauses and local declarations. GNU's attributes belong to the declared entity wherever they stand in its declaration but after a `*` or
`&`, the standard's only before the specifiers or just after the name; one elsewhere is part of a type and must stand there in the print.
`__x__` is `x`, and a name in GNU's list is the standard's `gnu::` name; `[[noinline]]` is another attribute than `[[gnu::noinline]]`. A
namespace's attributes are metadata on its form. The one exception is `warning-only-attrs`, a fixed list of names (`unused`, `maybe_unused`,
`deprecated`, `nodiscard`, `warn_unused_result`, `fallthrough`, `format`, `format_arg`, `fd_arg*`, and clang's thread-safety, lifetime and
typestate annotations, without a namespace or with `gnu::` or `clang::`): a form may leave these out, and the read counts each by name in
`:dropped`. A program can still ask whether a declaration has one (`__builtin_has_attribute`), and gcc at -O0 may keep a local's stack
slot because of `unused`.

Declarators of one declaration that have attributes of their own (`int c, d __attribute__((unused));`, or behind a class defined there) have
no form for it: the declaration is text. An attribute before such a class or behind its one declarator is that declarator's, and prints
before the class. A form that the printer refuses is a text too, never the end of the read.

**Directives.** A directive keeps its place among the statements, the members and the declarations, by its line. Those that count are the
ones the preprocessor acted on in the main file: `#define`, `#undef`, `#include`, `#pragma`, `#line`, `#error`, `#warning`, `#ident`, also in
a conditional group that was taken. The conditionals themselves (`#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`) and the groups not
taken, with every directive in them, are not in the forms, in a body as outside one: **the print has the one branch that was read, and no
conditional.** A run of local declarations is one `let` up to the first directive that stands between two of them, which is followed by the
rest as a `let` inside the first: `(let [(c/var ^int a 1)] (c/directive "#define N 2") (let [(c/var ^int b)] ...))`. Where a directive stands
inside one declaration or statement with no place for it there (between two declarators, parameters, enumerators or operands, before the
body of an `if`, of a loop or of a label that has no braces), that declaration or statement is its text, kind `directive`, as small as it can
be: the statement, not its block. What an `#include` brought in has no form: the line stands for it, at the top, in a class and in a body.
A declaration that ends in an included file (`int c =`, then the line) has no form either: its tokens in the file are `unplaced`, the line
among them. A line inside a comment or a raw string is no directive.

A kept text has the conditionals inside it as the source has them when each `#if` there has its `#endif`. One that holds one without the
other (an `asm` with `#endif` before its `;`) would leave the print unbalanced: it is cut, counted as `conditional-cut`, and is then not the
source's own words. It loses its conditional lines and its groups not taken; it keeps the groups taken, each active directive in them too.
When it is read again it may be a form. `test/cpp/selftest/directive-place.sh` puts directives and conditionals before, after and between
the tokens of every kind of statement and declaration.

Forms: a function declared through a typedef of its type (`F f;`, `virtual F p = 0;`, `friend F q;`) is a `c/var` of that type, `(c/var ^F f)`;
a class with no name and no declarator has its specifiers as metadata, `^:const (cpp/union [] ...)`; an asm label is the name's
`:c/asm-label`, its text, as C's; `^:register` is a variable's or a parameter's; `s[5, 2]` is `(aget s 5 2)`; an import inside a linkage
specification, an export block or a conditional group is its `(cpp/import a)`. `__inline` and `__inline__` are `inline` (N2), and
`__extension__` before a declaration, which changes diagnostics alone, is not kept.

Text, for want of a piece in the parser's tree, each counted in the read's `:texts` under its own kind (a declaration's as
`:VarDecl/designator`): `designator`, a braced list with a designator at its level other than `.x = value` (`[2] =`, `.a.b =`,
`.x{1}`, GNU's `x:`), with an element that has none, out of the members' order, with a directive in it, or written by a macro together
with its value (`SET(b, 1)`); `explicit`, the condition of
`explicit(e)` (`^{:explicit (cpp/text "e")}`); `template-args`, a friend operator's (`operator==<>`); `global-name`, a declared name
written `(::f)`; `binding-pack`, `auto [a, ...b]`; `register`, an unnamed parameter's; `restrict`, a member function's after its
parameters; `qualified-name`, one whose qualifier or arguments do not read as a name (`decltype(s)::v`).

## 4. Units, files, namespaces, names

### 4.1 Namespaces and layout

Each source file is a namespace `cpp.NAME` of an `.ae` file `NAME.ae`, the C forms' §4.1: the base name's image, one
file of forms per translation unit, a header read as a **header unit** `cpp.h.DIGEST` (§4.3). The alias `cpp` is
`arbace.cpp`, as `c` is `arbace.c`.

### 4.2 `cpp/file`

```clojure
(cpp/file "a.cpp" :std :c++23)
(cpp/file "pr12345.C" :std :gnu++20 :args ["-fpermissive" "-DX=1"] :host "3f2a...")
```

The keys are `c/file`'s: the first argument the base name, `:std`, `:args` (the options that change the read: `-D`,
`-U`, `-I`, `-include`, `-fpermissive`, `-fno-exceptions`, `-fno-rtti`, `-fchar8_t`, `-fno-char8_t`, `-fno-operator-names`,
`-fconcepts`, ...), `:name`, `:host` (the digest of the host data the read used, §14), `:positions`, and `:full`'s
layer. `:std` is one of `:c++98 :c++03 :c++11 :c++14 :c++17 :c++20 :c++23 :c++26` or GNU's `:gnu++98` ... `:gnu++26` (the
`-std=` names; the host data has the predefined macros of all sixteen, §14); the default of a file whose corpus names no
standard is its action's (`:gnu++17` for gcc's `g++.dg`, the compilers' default). `:std` changes meaning, not only
acceptance (`auto`, `char8_t`, `constexpr`, `noexcept`, `export`, `concept`, `requires`, `co_await` are keywords or
identifiers by standard; template argument deduction for class templates, `static_assert` without a message,
lambda syntax, `if constexpr`, structured bindings, and the resolution of `>>` and `<:` by standard).

### 4.3 Header units

As the C forms' §4.3 (CS30 (a)): the declarations of a header are read once per context (standard, relevant
macros, `-D` options that reach it) into a unit `cpp.h.DIGEST`, which every unit that includes the header in the
same context shares. C++'s headers are far larger than C's: `<vector>` preprocesses to 21,443 lines (745 KB),
`<iostream>` to 48,213 lines, `<print>` to 1.56 MB (survey P1), and clang's JSON AST of a four-line program that
includes three of them is 608 MB (survey P3). Two consequences:

- **The header unit's forms are not read in v1's read path**: the oracle's AST of an included header's declarations is
  dropped by the helper (§13) and the unit keeps the include **as a name and a digest**. Reading libstdc++'s headers
  as forms is a corpus of its own (survey §7: 862 files of the tarball, 834 installed), done by translation units
  that include the header with `-main` set to it, or by `cpp/file` of the header itself.
- **The token streams** of the headers are cached by digest (survey P1: 16 GB for 10,000 files including
  `<iostream>`).

A header unit has the forms of its declarations *when asked for* (a corpus entry for the header, `:until :CX5`); the
units of a program's own headers (wpp's `editor.hpp`) are read as headers always.

### 4.4 Names

Identifiers are written verbatim (case sensitive, no munging); the few that the reader would read as something else are
`(c/id "...")` (the C forms' §4.4): an identifier with a universal character name or one that is a symbol the reader
cannot read. **Qualified names** are one symbol with `/` between the parts (`std/vector`, `a/b/c`, `Base/f`); the
leading `::` is `(cpp/global x)`; a name through a template-id is `(cpp/scope (<> W int) get)` (principle 4). The
`operator` names (§6.3) and the destructor (§7.2) are forms of their own. The special names `this`, `true`, `false` are
symbols and `nullptr` is `nil`, as C23's `nullptr` (C's §8.5): the type is a fact (`std::nullptr_t`).

A C++ identifier that is also one of the reserved heads of §16.1 or of C's §15.4 (a variable called `init`, `at`,
`label`, `case`, `access`) is reached through `(c/id "...")`, as in C. The `cpp/` heads cannot clash with a C++
name: `cpp/x` is a qualified symbol and a program's own namespace called `cpp` is written `(cpp/global ...)` or never
(the unit's namespace alias `cpp` is `arbace.cpp`, §4.1; a program that uses a namespace `cpp` has its names read as
`c/id`; proposal CP28).

### 4.5 `namespace`, `using`, aliases, `extern`

```
(cpp/namespace name decl*)        ; namespace name { ... }; name may be a/b/c (C++17 nested definition); nil: unnamed
^:inline (cpp/namespace name decl*)   ; inline namespace
(cpp/namespace-alias n a/b)       ; namespace n = a::b;
(cpp/using a/b)                   ; using a::b;      (a using-declaration; several names: several forms)
(cpp/using-namespace a/b)         ; using namespace a::b;
(cpp/using-enum E)                ; using enum E;
(cpp/alias name T)                ; using name = T;
(cpp/linkage "C" decl*)           ; extern "C" { ... }; (cpp/linkage "C" decl) for extern "C" decl
```

- `typedef` is `c/typedef`, as in C; `using name = T` is `cpp/alias`. An alias template is a `cpp/template` around a
  `cpp/alias`.
- `extern "C"` (and `"C++"`) holds declarations that are C forms or C++ forms; its functions have C linkage (derived).
- A `using` of a base class member inside a class is the same form in the class body (§7.5); `using typename` is
  `^:typename`.
- `namespace` names its members as items; a re-opened namespace is another form.
- Attributes on a namespace, `[[deprecated]] namespace` and `namespace [[...]] n`, are metadata (C's §5.6).

## 5. Types

### 5.1 Type forms

C's type forms (§5.1 there) hold; `bool` is a C++ keyword type: the symbol `bool` (C's `_Bool` is not used in a C++
unit). The additions:

| C++ | type form |
|---|---|
| `T &`, `T &&` | `(& T)`, `(&& T)`; a forwarding reference is a `(&& T)` with `T` a template parameter (derived) |
| `auto`, `decltype(auto)` | `auto`, `decltype-auto` (as types: `^auto x`; also `(& auto)`, `(const auto)`) |
| `decltype(e)` | `(decltype e)` |
| `char8_t`, `char16_t`, `char32_t`, `wchar_t` | the same symbols |
| `std::nullptr_t` | `std/nullptr_t` (a typedef name); the type of `nullptr` is `(decltype nullptr)` |
| `X::*` pointer to member | `(member-ptr C T)`: `int C::*` is `(member-ptr C int)`, a pointer to member function `void (C::*)(int)` is `(member-ptr C (fn [int] void))` |
| a class, union, enum name | `X` (a symbol; qualified `a/X`); `struct X`, `class X` elaborated is `^:cpp/elaborated X` |
| template-id `std::vector<int>` | `(<> std/vector int)` |
| a dependent name `typename T::type` | `(typename T/type)`; `typename W<T>::type` is `(typename (cpp/scope (<> W T) type))` |
| `typename T::template X<int>` | `(typename (cpp/scope T (template (<> X int))))` |
| `T...` in a parameter pack expansion | `(pack-expand T)`; a parameter declaration `Ts... ts` is `^{:tag (pack-expand Ts)} ts` |
| `decltype(auto)` in a trailing return | `decltype-auto` |
| `T[N]`, `T[]`, `T *`, `const T` | C's `(array N T)`, `(array T)`, `(* T)`, `(const T)`, `(volatile T)` |
| the type of a constrained placeholder `Num auto x` | `(constrained Num auto)` |
| `noexcept` function types | `^{:noexcept true} (fn [...] R)`, `^{:noexcept expr} (fn ...)` |
| a function type with ref-qualifier and cv (member functions' types) | `^{:const true :cpp/ref :&} (fn ...)` |
| `T(x)` as a type (functional cast, P6) | never a type form (see §9) |

- A type symbol is never an expression and the converter has decided it (the C forms' §5.2), from the oracle: in
  `U u(T());` the AST gives a function declaration `u`, and the forms are a `c/declare` (survey probe P6).
- **Cv-qualifiers** are wrappers outermost first, C's rule; on a member function they are metadata (`^:const`).
- A template-id's arguments are types, expressions or template names (§8.1).

### 5.2 Where types are written

As C's §5.2: the tag of a declared name, the tag of a parameter vector (the function's return type, or none when
deduced), the first argument of heads that take a type (`conv`, `cpp/new`, `cpp/static-cast`, `sizeof-type`, ...),
inside type forms. The **trailing return type** `auto f(int) -> int` is `(c/defn ^{:cpp/trailing true} f ^int [^int x] ...)`:
the tag is `int`, the metadata says it was written after the parameters; `auto f() -> decltype(x)` has the tag
`(decltype x)`. A deduced return type has no tag (`^auto` in the tag is `auto f()`; no tag is `auto f()` in a lambda
or a `constexpr auto`: the tag is `auto` in a function, absent in a lambda, §9.5). The placeholder is written whole (queue 872):
`auto &at()` has the tag `(& auto)`, `const auto *p()` `(* (const auto))`, `decltype(auto) f()` `decltype-auto`, `C auto g()`
`(constrained C auto)`. The native parser's type has it; clang's holds what was deduced, so on its route the source's words are read,
and a declarator they do not read (`auto (*f())()`) keeps the declaration as its text. Until then each was `auto`, a function of another type.

### 5.3 Function types and parameters

C's §5.3 holds, with these additions:

- **Default arguments** are metadata on the parameter's name: `^{:tag int :cpp/default 4} n`; a literal's parentheses, which it cannot
  hold, are a count beside it: `int n = (4)` is `^{:tag int :cpp/default 4 :cpp/default-paren 1} n` (after-tag 255; a variable's
  literal initializer has its declaration's `:c/aparen`, as in C).
- **Spellings that are C++11's keywords' older names** stay as written (after-tag 269): GNU's `__decltype(e)` is
  `^{:spelling "__decltype"} (decltype ...)`, C11's `_Static_assert` is `^{:spelling "_Static_assert"} (c/static-assert ...)`: below
  C++11, where `decltype` and `static_assert` are no keywords, g++ and clang take `__decltype`, and clang `_Static_assert`.
- **A parameter pack** is `^{:tag (pack-expand Ts)} ts`; **an explicit object parameter** (C++23's deducing this) is
  `^{:tag (& Self) :cpp/this true} self`.
- **No parameters** is `[]` in a C++ unit (`f()` and `f(void)` are the same C++ declaration; the converter writes `[]`
  and `f(void)`'s spelling is `:full`'s `:c/text`). The C-style variadic `...` is `&` last, as C; a parameter pack is not.
- **Attributes** of a parameter are `:c/attrs` metadata on its name (`[[maybe_unused]]`).

## 6. Declarations

### 6.1 Specifiers

C's metadata (`^:static ^:extern ^:thread_local ^:inline ^:constexpr ^:noreturn`) holds, GNU's `__thread` as `^{:thread_local "__thread"}`; `^:constexpr`, `^:consteval`
and `^:constinit` are C++'s three, `^:inline` on a variable is C++17's, `^:mutable` on a member, `^:explicit` and
`{:explicit expr}` for `explicit(e)`, `^:virtual`, `^:friend` (in §7), `^:register` is gone in C++17 and read in
earlier standards. A declaration's attributes are C's §5.6 (`:c/attrs`, `:c/gnu-attrs`), with the C++ namespaces
(`[[gnu::always_inline]]`, `[[clang::...]]`, `[[msvc::...]]` as symbols with `/`: `gnu/always_inline`).

### 6.2 Objects and functions

`c/var`, `c/declare`, `c/defn`, `c/typedef`: C's, with initializers of C++'s three kinds:

| C++ | form |
|---|---|
| `T x = e;` | `(c/var ^T x e)` |
| `T x(e1, e2);` | `(c/var ^T x (cpp/paren e1 e2))` |
| `T x{e1, e2};`, `T x = {e1, e2};` | `(c/var ^T x (cpp/brace e1 e2))`; `T x = {...}` is `^:cpp/copy (cpp/brace ...)` |
| `T x;` | `(c/var ^T x)` |
| `T x{};` | `(c/var ^T x (cpp/brace))` |
| designated `T x{.a = 1, .b = 2}` | `(cpp/brace :a 1 :b 2)`, C's `(init :a 1 :b 2)` spelling with keyword designators, as C; so wherever a braced list is (`f({.a = 1})` is `(f (cpp/init-list :a 1))`, `T{.a = 1}` `(cpp/brace T :a 1)`); a keyword in a list is never an element, it designates the next; other designators are text (§3.4) |
| `auto x = e;`, `auto &&x = e;` | `(c/var ^auto x e)`, `(c/var ^{:tag (&& auto)} x e)` |
| `auto [a, b] = e;` | `(cpp/structured ^auto [a b] e)`; `auto &[a, b](e)` is `(cpp/structured ^{:tag (& auto)} [a b] (cpp/paren e))` |
| `constexpr int N = 4;`, `constinit int g = 1;` | `(c/var ^:constexpr ^int N 4)`, `(c/var ^:constinit ^int g 1)` |
| `static const int k = 3;` in a class | `(c/var ^:static ^{:tag (const int)} k 3)` |

A function is `(c/defn name ^R [params] stmt*)` and its prototype `(c/declare name ^R [params])` as C. Specifiers and
what follows the declarator are **metadata on the name**: `^:const` `^:volatile` (cv of a member), `^{:cpp/ref :&}` `^{:cpp/ref :&&}`,
`^:noexcept` and `^{:noexcept expr}`, `^:override`, `^:final`, `^:virtual`, `^:pure` (`= 0`), `^:static`, `^:explicit`,
`^:constexpr`, `^:consteval`, `^:inline`, `^{:cpp/trailing true}`, `^{:cpp/trailing-requires expr}`. A body that is
`= default;` or `= delete;` is `(cpp/defaulted)` or `(cpp/deleted)` or `(cpp/deleted "reason")` (C++26's message), the sole body form.
A **function-try-block** `f() try { } catch (...) { }` is a body `(cpp/function-try (do stmt*) (cpp/catch ...)*)`. A **coroutine** is a
function whose body holds `co-await`, `co-yield` or `co-return` (§9.7); no marker is written.

### 6.3 Operator functions, conversions, literals

The name of an operator function is a list headed by `operator`, in the name position of `c/defn`/`c/declare` or inside a class:

| C++ | name |
|---|---|
| `operator==`, `operator<=>`, `operator+`, `operator!`, `operator->`, `operator->*`, `operator,`, `operator&&` | `(operator ==)`, `(operator <=>)`, `(operator +)`, `(operator not)`, `(operator ->)`, `(operator ->*)`, `(operator comma)`, `(operator and)` |
| unary and binary overloads of `+ - * &` | the same name; the parameter count (with the implicit object) tells |
| `operator()`, `operator[]` | `(operator call)`, `(operator subscript)` (C++23: several parameters allowed) |
| `operator new`, `operator delete`, `operator new[]`, `operator delete[]` | `(operator new)`, `(operator delete)`, `(operator "new[]")`, `(operator "delete[]")` |
| `operator T()` conversion function | `(operator conv T)` (a type form: `(operator conv (& int))`) |
| `operator co_await` | `(operator co-await)` |
| `operator""_km(long double)` literal operator | `(operator lit "_km")` (the suffix, with `operator "" _km`'s spelling in `:full`) |
| a call `a + b` of an overloaded `operator+` | `(+ a b)`: the same as a built-in operator; the oracle's fact says it is a call to a function (`:cpp/call`) |
| an explicit call `a.operator+(b)` | `(cpp/member-call a (operator +) b)` (the member access and the call in one form, since `operator+` is not a symbol) |

The operator forms follow C's names for the operators C writes with words or other symbols: `(operator not)` is `operator!`,
`(operator and)` is `operator&&`, `(operator or)` `operator||`, `(operator bit-and)` `operator&`, `(operator bit-or)`,
`(operator bit-xor)`, `(operator bit-not)` `operator~`, `(operator comma)` `operator,`, `(operator inc)` and `(operator dec)` for
`operator++`/`operator--` (the postfix overload has an `int` parameter, as the standard says); the others are the symbols
`+ - * / % << >> == != < <= > >= <=> -> ->* = += -= ...`. A compound assignment operator is the symbol with `=`:
`(operator +=)`, `(operator <<=)`.
An operator whose spelling is no symbol is a string, as `new[]` is: `(operator "/=")` (`/=` would read as a symbol and a number
in one; the reader's tokens end at `/`), the same for any spelling the reader cannot read back as one symbol.

### 6.4 Enumerations

```
(cpp/enum E [A B (C 3)])                       ; enum E { A, B, C = 3 };
^{:cpp/underlying unsigned-char} (cpp/enum E [...])   ; enum E : unsigned char { ... }
(cpp/enum-class E [A B])                        ; enum class E { A, B };
(cpp/enum-struct E [A B])                       ; enum struct E { A, B }
(cpp/enum E)                                    ; opaque: enum E : int;  (with :cpp/underlying)
```

C's enum forms (`c/enum`) are used for an unscoped enumeration whose constants do not need C++ (the converter writes
`c/enum` when valid C and `cpp/enum` otherwise: the underlying type of an unscoped enum, an enumerator initialised by a
constexpr call). **The simple rule: a C++ unit uses `cpp/enum` always**, so a printer has one head. `c/enum` is C-only.

### 6.5 Static assertions, attribute declarations, `asm`

`c/static-assert` (with the message optional, C++17) and `c/attr-decl`, `c/asm` as C. An empty declaration `;` at namespace
scope is dropped (`:full`'s). `[[...]]` attribute declarations as C (`(c/attr-decl fallthrough)`).

## 7. Classes

### 7.1 Class heads

```
(cpp/struct Name [base*] member*)       ; struct Name : bases { members };  default access public
(cpp/class Name [base*] member*)        ; class Name ...;                   default access private
(cpp/union Name [] member*)
(cpp/struct Name)  (cpp/class Name)     ; a forward declaration (no bases vector)
^:final (cpp/struct Name [...] ...)     ; class Name final : ...
(cpp/struct [] member*)                 ; an unnamed class (a variable's or a typedef's type)
base = Name | ^:public Name | ^:private Name | ^:protected Name | ^:virtual Name | ^:virtual ^:public Name
```

A class in a type position is a type form `(cpp/struct Name [...] ...)`, as C's `(struct s [...])`; a class declared
and a variable of its type in one declaration is a `c/group` (C's §6.7). A class template or a specialization is a
`cpp/template` around the class head (§8).

**Declaration groups (CP75 (b)).** C++'s counterpart of C's `c/group` is `(cpp/group head declarator*)`: a class or enum definition (or an
elaborated forward declaration, `struct A *p;`) and the variables and typedefs declared with it in one declaration. `head` is the class
form, unnamed or named; each declarator is a `c/var` or `c/typedef` whose type names the head as `c/base` (`c/base`, `(* c/base)`,
`(const c/base)`). The printer writes the head in place of `c/base` in the declarators' common specifiers and the declarators after it,
separated by commas; a local group is a binding of a `let`, a member group a member. The unnamed class thereby has one definition, as in the
source, and the AST of the print is the original's:

```clojure
(cpp/group (cpp/struct [] (c/var ^int a)) (c/typedef T1 c/base))                         ; typedef struct { int a; } T1;
(cpp/group (cpp/struct S2 [] (c/var ^int a)) (c/typedef S2 c/base) (c/typedef PS2 (* c/base)))
(cpp/group (cpp/enum E3 [e1]) (c/var ^c/base ev))                                         ; enum E3 { e1 } ev;
; struct A {...} x(65535);
(cpp/group (cpp/struct A [] (c/var ^long-long a)) (c/var ^c/base x (cpp/paren 65535)))
```

The reader makes a group when the oracle's declaration of the class overlaps the extent of a variable, field or typedef (clang lists them
one after the other); where a declarator's type cannot be rewritten the union of the extents is `(cpp/text ...)` as before. CP65 (c)'s
normal form (template parameters' names) is not built: the print names an unnamed template parameter by what the converter has. A member class is a member (nested). A local class is a binding in a `let`.

### 7.2 Members

A member is an item of the class body:

| member | form |
|---|---|
| data member | `(c/var ^T x)`, `(c/var ^T x init)` (a default member initializer; `{}` and `=` forms as §6.2); `^:static`, `^:mutable`, `^:inline`, `^:constexpr`; a bit-field `^{:tag unsigned :c/bits 3} x` |
| member function | `(c/defn name ^R [params] stmt*)` (inline) or `(c/declare name ^R [params])`, with the metadata of §6.2 |
| constructor | `(cpp/ctor Name [params] [meminit*] stmt*)`; `(cpp/ctor Name [params] (cpp/defaulted))`; a delegating one has a single `meminit` naming the class |
| destructor | `(cpp/dtor Name stmt*)`, `^:virtual`, `^:noexcept`, `(cpp/dtor Name (cpp/defaulted))` |
| conversion function | `(c/defn (operator conv T) [] stmt*)` (no tag: the type is the name's) |
| operator | `(c/defn (operator ==) ^bool [^{:tag (& (const S))} o] ...)` |
| access specifier | `(access :public)`, `(access :private)`, `(access :protected)`: an item, like a label in C (`(label :L)`) |
| nested class, enum, typedef, alias | the declaration forms |
| `using Base::f;`, `using Base::Base;` (inheriting constructors) | `(cpp/using Base/f)`, `(cpp/using Base/Base)` |
| friend | `(cpp/friend decl)`, `(cpp/friend T)` (a type), `(cpp/friend (c/defn ...))` (a defined friend) |
| static assertion | `(c/static-assert e msg)` |
| member template | `(cpp/template [params] member)` |

`meminit` is `(member e*)` for `member(e, ...)`, `^:brace (member e*)` for `member{...}`, `(Base e*)` for a base, `(Base ... )`
with `^:pack` for `Bases(args)...`; the delegating form is `(Name e*)`. Out of class a member definition has a
qualified name: `(c/defn S/f ^int [] ...)`, `(cpp/ctor S/S [] [] ...)`, `(cpp/dtor S/S)`.

### 7.3 Implicit members and special member functions

None is a form (principle 2). Which ones the compiler declared, whether they are trivial or deleted, the class's
data (`polymorphic`, `aggregate`, `standard_layout`, `trivially_copyable`, ...: clang's `definitionData`) are
**facts on the class** (`:cpp/def-data`). A user-declared special member is a form. A `= default` out of class is
`(cpp/ctor S/S [] (cpp/defaulted))`.

### 7.4 Virtual functions, abstract classes, RTTI

`^:virtual`, `^:override`, `^:final`, `^:pure` on member functions; the class's vtable layout, `typeid`, `dynamic_cast`
are the IR's (the Itanium ABI); `typeid(e)`/`typeid(T)` are `(typeid e)`/`(typeid-type T)`; `dynamic_cast<T>(e)` is
`(cpp/dynamic-cast T e)`.

### 7.5 Access, friends, nested names

The default access of `cpp/struct`/`cpp/union` is public, of `cpp/class` private; an `(access ...)` item switches it for
the items after it. `private`/`public` before the first member that equals the default is *kept* (an item), so the
print repeats it (`:lines` writes every access item that was written).

## 8. Templates, concepts, constraints

### 8.1 Template parameters

```
(cpp/template [param*] decl)
param = (typename T opt*)                  ; template<typename T>  or  template<class T>
      | (value ^T N opt*)                  ; template<T N>          a non-type parameter (a type tag), also  auto N
      | (template [param*] T opt*)         ; template<template<class> class T>
opt   = :default type-or-expr | :pack true | :constraint C | :constraint (C arg*)
```

```clojure
(cpp/template [(typename T) (typename Alloc :default (<> std/allocator T))] (cpp/class Vec [] ...))
(cpp/template [(value ^size_t N)] (cpp/struct A [] (c/var ^{:tag (array N int)} a)))
(cpp/template [(typename ^:pack Ts)] (c/defn count ^size_t [] (return (sizeof... Ts))))
(cpp/template [(typename T :constraint std/integral)] (c/defn half ^T [^T x] (return (/ x 2))))
```

`template<class T>` versus `typename` is `:full`'s (N8). `template<>` (an explicit specialization) is
`(cpp/template [] decl)`; a partial specialization is a template whose declaration's name is a template-id
(`(cpp/struct (<> V T *) [] ...)`). An explicit instantiation `template class W<int>;` is `(cpp/instantiate (cpp/class (<> W int)))`
and `extern template ...` is `^:extern (cpp/instantiate ...)`. A deduction guide `template<class T> A(T) -> A<T>;` is
`(cpp/template [(typename T)] (cpp/deduction-guide A [T] (<> A T)))`.

**Template arguments** in `(<> name arg*)`: a type is a type form; a template name is a symbol; a non-type argument is
a literal (`3`, `true`, a string, a character) or `(expr e)` for anything else, because a symbol in the position could be a
type or a value and the oracle's `TemplateArgument` kind (`type`, `integral`, `expression`, `template`, `pack`) is the
converter's decision. A pack expansion is `(pack-expand arg)`.

### 8.2 Function, variable, alias, member templates

A `cpp/template` holds any declaration: `c/defn`, `c/declare`, `c/var` (a variable template), `cpp/alias` (alias
template), `cpp/struct`/`cpp/class`/`cpp/union`, a member (member template), a `cpp/concept` is itself a template.
**Explicit template arguments** in a call: `((<> twice int) 2)`; a template-id as a callee is the head of the call.
`typename`/`template` disambiguators are in `typename` types (§5.1) and `(template (<> X int))` inside a scope.

### 8.3 Concepts and requires

```
(cpp/concept Name [param*] e)                        ; template<class T> concept Name = e;
(cpp/requires [^T t ...] req*)                        ; requires(T t) { ... }   an expression
req = (cpp/simple e)                                   ; e;
    | (cpp/type-req T)                                 ; typename T::type;
    | (cpp/compound e opts*)                           ; { e } noexcept -> C;     opts: :noexcept true  :returns C
    | (cpp/nested e)                                   ; requires e;
```

A requires-clause on a template is `^{:cpp/requires e} (cpp/template ...)` (metadata of the template form), on a
function `^{:cpp/trailing-requires e}` (§6.2); a `requires requires(...) {...}` is the clause `(cpp/requires ...)`.
Whether a constraint is satisfied is compile-time only (the oracle); an unsatisfied constraint is a rejection.

The reader does not write that metadata yet: a template with a requires-clause is the whole declaration's text, `(cpp/text ...)`. So is
a class template's member enumeration defined outside it (`template <class T> enum A<T>::E : T { e };`, [temp.mem.enum], else
`(cpp/template [...] (cpp/enum ...))`) when its header has a template template parameter, a requires-clause or a parameter no form is
written for (`auto... Ns`); an enumeration from a macro keeps its header in the macro's text, which prints it once. A constraint from a
macro (`template <CON T>`, `#define CON C`) is read as its expansion, `(typename T :constraint C)`, as in any template's header: the
accounting rule compares a head with its macros expanded (§3; 855 had it a text, a gap of the scan of the source's text that the rule
replaced, enum-header-1222). The native parser says which (`:_treq`, the parameters' kinds, the header's begin `:_tbegin`), not a search
of the text (855's reviews; `rtcheck/enum-header-test`). Since enum-header-1222 the header stands in the enumeration's own extent, from `:_tbegin` unless another form covers it (before,
when its node began in a macro or `__extension__` stood before the header, the header's tokens were a second text, unplaced, and the
print wrote it twice; `test/cpp/selftest/forms-head/ext-enum-out.cpp`). Not yet: `__extension__ template <class T> enum A<T>::E : T
{ e };` is two texts, the `__extension__` unplaced and the declaration, where a form would hold: the accounting rule's scan back to the
header (header-begin) stops at `__extension__`. An enumeration's attributes are compared in place, GNU's apart as everywhere: since
enum-header-1222 (its review's I1) no standard one is moved before the key first, which made `enum __attribute__((packed))
[[gnu::aligned(4)]] G {...}` a text, its print writing the standard one first (`test/cpp/selftest/forms-head/enum-attr-order.cpp`). And
the accounting rule
reads the header before the enumeration's attributes (`template <class T> enum [[deprecated]] A<T>::E : T {...}` is the form).

### 8.4 Dependent expressions

An expression that depends on a template parameter is written as any expression (a call `(f x)`, `(.-m x)`, `(-> p m)`,
`(cpp/scope T type)`); the oracle gives it as `UnresolvedLookupExpr`, `CXXDependentScopeMemberExpr`,
`DependentScopeDeclRefExpr`, `CXXUnresolvedConstructExpr`; the converter writes the forms the same as non-dependent ones:
the dependent/non-dependent difference is a fact (`:cpp/dependent`).

### 8.5 Instances as facts

Under every `ClassTemplateDecl`, `FunctionTemplateDecl`, `VarTemplateDecl` the AST lists its implicit instantiations
(survey P2). They are not forms; each is a map in the template form's metadata `:cpp/instances`:

```clojure
^{:cpp/instances [{:args [int] :kind :function :mangled "_Z5twiceITk3NumiET_S0_" :used true}]}
(cpp/template [(typename T :constraint Num)] (c/defn twice ^T [^T x] (return (+ x x))))
```

`:args` are the template arguments as type forms; `:mangled` is the Itanium name; the instantiation's bodies (the
`TemplateInstantiationPattern` below) are not kept. An explicit specialization written by the user is a form (a
`(cpp/template [] ...)`), not an instance.

## 9. Code

### 9.1 Operators and their spellings

C's operators (§7.5 there) with the same forms; the C++ ones: `<=>` as `(<=> a b)`; `a->*p` as `(->* a p)`, `a.*p` as `(.* a p)`;
`co_await` etc. in §9.7. The tokens `and`, `or`, `not`, `xor`, `bitand`, `bitor`, `compl`, `and_eq`, `or_eq`, `xor_eq`, `not_eq` and
the digraphs are N7: the forms have the symbolic operator, `:full` keeps the spelling (`:c/ops` on the form). The AST has
no trace of the alternative spelling: the tokens are the only source, so the converter reads them from the shared
lexer (survey §3.3). A call of an overloaded operator is the operator's form (the fact says it calls a function).

### 9.2 Names and scopes in expressions

A name is a symbol (`x`, `std/cout`); `this` is the symbol `this`; `*this` is `@this`; a qualified call
`Base::f(x)` is `(Base/f x)`; a member of a template-id `W<int>::size` is `(cpp/scope (<> W int) size)`;
`::x` is `(cpp/global x)`; a pointer to member `&C::m` is `(addr C/m)` (the oracle tells a member pointer from an address).

### 9.3 Calls, members, subscripts

As C (§7.6 there): `(f a b)`, `((.-m s) x)`, `((-> p m) x)`, `(aget a i)` (a built-in subscript; an overloaded one is
the same form, the fact says the call), `(@fp x)`. Template arguments on the callee: `((<> f int) x)`; on a member
`x.f<int>(1)`: `((<> (.-f x) int) 1)`. Pseudo-destructor calls (`p->~T()`) are
`(cpp/dtor-call p T)`. A call with a default argument leaves the default out (it is a fact on the call).

### 9.4 Construction, initialization, new and delete

| C++ | form |
|---|---|
| `T(e1, e2)` (functional cast / construction) | `(cpp/construct T e1 e2)`; a single-argument one is a conversion (`T(e)` is `(cpp/construct T e)`, the oracle tells `CXXFunctionalCastExpr` from `CXXTemporaryObjectExpr` and the fact says which) |
| `T{e1, e2}`, `T{}` | `(cpp/brace T e1 e2)`, `(cpp/brace T)`; `{e1, e2}` alone (a braced list in a return, an argument) `(cpp/brace e1 e2)` with the type a fact |
| `new T`, `new T(a)`, `new T{a}` | `(cpp/new T)`, `(cpp/new T (cpp/paren a))`, `(cpp/new T (cpp/brace a))` |
| `new (p) T(a)` placement | `(cpp/new T (cpp/paren a) :place [p])` |
| `new T[n]` | `(cpp/new-array T n)`, with an initializer `(cpp/new-array T n (cpp/brace ...))` |
| `delete p`, `delete[] p`, `::delete p` | `(cpp/delete p)`, `(cpp/delete-array p)`, `^:cpp/global (cpp/delete p)` |
| `static_cast<T>(e)` `const_cast` `reinterpret_cast` `dynamic_cast` | `(cpp/static-cast T e)`, `(cpp/const-cast T e)`, `(cpp/reinterpret-cast T e)`, `(cpp/dynamic-cast T e)` |
| `(T)e`, `T(e)` with a C-style meaning | `(conv T e)` (the C form; the AST's `CStyleCastExpr`) |
| `std::bit_cast<T>(e)`, `std::move(e)`, `std::forward<T>(e)` | calls: `((<> std/bit_cast T) e)`, `(std/move e)`, `((<> std/forward T) e)` (library, not language) |
| `sizeof...(Ts)` | `(sizeof... Ts)` |
| `alignof(T)`, `sizeof(T)`, `sizeof e` | C's |
| `noexcept(e)` | `(noexcept e)` |
| `typeid(e)`, `typeid(T)` | `(typeid e)`, `(typeid-type T)` |
| `throw e;`, `throw;` | `(throw e)`, `(throw)` |
| `nullptr`, `true`, `false`, `this` | `nil`, `true`, `false`, `this` |
| a fold expression `(... + args)`, `(args + ...)`, `(init + ... + args)` | `(cpp/fold :left + args)` (unary left), `(cpp/fold :right + args)`, `(cpp/fold :binary + init args)` |
| a pack expansion `f(args...)` | `(f (pack-expand args))` |
| a user-defined literal `5_km`, `"x"s` | `(cpp/udl 5 "_km")`, `(cpp/udl "x" "s")`: the value then the suffix (the call to the literal operator is a fact) |

### 9.5 Lambdas

```
(cpp/lambda [capture*] [param*] stmt*)
(cpp/lambda [capture*] ^R [param*] stmt*)             ; with a trailing return type
(cpp/lambda [capture*] ^{:cpp/specs [mutable constexpr noexcept]} [param*] stmt*)
(cpp/lambda [capture*] ^{:cpp/template [(typename T)]} [param*] stmt*)     ; [] <class T> (T x) { }
capture = & | = | x | (& x) | (= y e) | (& y e) | this | @this | ^:pack x
```

A lambda with `static` or `consteval` or `noexcept(e)`, `requires`: specs in `:cpp/specs` and `:cpp/requires`. The lambda's
parameter vector has no tag if no return type was written. The closure type and its call operator are facts and, in the IR,
a class with `operator()` (the survey's §5: the IR is the oracle's).

### 9.6 Statements

C's statements (§7.3 there) hold. Additions:

| C++ | form |
|---|---|
| `try { ... } catch (T e) { ... } catch (...) { ... }` | `(cpp/try (do stmt*) (cpp/catch [^T e] stmt*) (cpp/catch [&] stmt*))` (the `...` catch-all is the vector `[&]`: C's variadic marker) |
| `for (auto x : xs) s` | `(cpp/for-each [^auto x xs] stmt*)`; with an init-statement `(cpp/for-each [(c/var ^int i 0) ^auto x xs] ...)` |
| `if (init; c) s`, `switch (init; e) s` | the C forms with `^{:cpp/init [binding*]}` on the form |
| `if constexpr (c) a else b` | `^:constexpr (if c a b)`; `if consteval { } else { }` `(cpp/if-consteval a b)` / `^:not (cpp/if-consteval a)` |
| a declaration in a condition `if (auto p = f())` | the condition is `(cpp/decl ^auto p (f))`, as `while`'s |
| `co_return e;` | `(co-return e)`, `(co-return)` |
| a statement-expression is GNU's (C forms) | same |
| a local `static_assert`, `using`, class, alias | bindings of the block's `let` (the declaration forms) |
| `[[likely]] s` | C's `^{:c/attrs [likely]}` |
| a label, `goto` | C's |

The `catch` parameter is `[^T e]` or `[T]` (unnamed). `try` and function-try-block share `cpp/catch`.

### 9.7 Coroutines

`co_await e` is `(co-await e)`, `co_yield e` is `(co-yield e)`, `co_return` is `(co-return e)`. A function with any of them is
a coroutine: its `promise_type`, the frame, `initial_suspend`/`final_suspend` and the lowering are the oracle's (clang's
CoroutineBodyStmt; the IR is the split ramp, resume, destroy, cleanup functions, §14.3). No marker is written in the
forms; the printer needs none (the C++ text has none).

### 9.8 Constant evaluation

`constexpr`, `consteval`, `constinit`, `if constexpr`, `static_assert`: specifiers and statements as written; **no
constexpr interpreter in v1**: the value of a constant expression is a fact (`:cpp/value` on the node, from clang's
`ConstantExpr`). A `consteval` function has no run-time code (the IR lacks it).

## 10. The preprocessing layer

The C forms' §9 (directives as forms, macro invocations, `:full`'s text) with these changes:

- **Shared with C.** `c/include`, `c/define`, `c/undef`, `c/directive`, `c/pragma`, the macro-invocation recovery: the
  same forms and the same encoding; repr/cpp's preprocessor is repr/c's, extended (CX2).
- **Additions.** `__cplusplus`, `__has_cpp_attribute`, `__has_include`, `#include_next`, `__VA_OPT__`, raw string literals
  `R"d(...)d"` (a raw string never has directives inside), `import` and `module` and `export` as pp-tokens at the start of a
  line (C++20's module directives: `(cpp/import <h>)` forms, §15), `#pragma once` and `#pragma GCC ...` (C's), `_Pragma`.
- **The `_Pragma` operator** (after-tag 249) is C's form, `^:c/operator (c/pragma "pack(push, 1)")`, its text the `#pragma` line
  the preprocessor makes of it, placed by its offset between the items, members and statements as a `#pragma` line is, and
  printed as the operator, `_Pragma("pack(push, 1)")`, on its own line; one inside an item makes that item its text, which keeps it.
  Before, the reader dropped it, written or through a macro, and `pack`'s changed the sizes. **Open for the user (the author's
  recommendation, as built):** a macro invoked between the items whose expansion is only `_Pragma` operators is the operators it
  makes, at the invocation: the macro's name is not kept, its pragmas are. The alternative, the invocation as its text, keeps the
  name but makes the pragma a text the forms do not read.
- **Search list.** The C++ list has the compiler's own include directory **last** (g++ and clang agree on the first five
  entries: libstdc++'s three directories, `/usr/include/fortify`, `/usr/include`; then `/usr/lib/gcc/.../15.2.0/include` for g++
  and `/usr/lib/llvm23/lib/clang/23/include` for clang); in C, CS32 (a) puts the compiler's directory first. The host data
  records both lists (`test/cpp/host/search-gxx.txt`, `search-clang.txt`). Which compiler's list the preprocessor uses is
  the oracle's: clang's, since the AST is clang's (proposal CP23).
- **A named divergence, clang's dialect: `<stdfloat>`** (cpp-concepts-table-1223, the header census; built as recommended,
  not ruled by the user). The code generator's native parser reads with clang's predefined macros
  (`cpp/target/host/predefined/clang/STD.h`, `cpp/target/clang.edn`), as the oracle's AST was made with them, and clang 23.1.5
  defines none of [basic.extended.fp]'s `__STDCPP_FLOAT16_T__`, `__STDCPP_FLOAT32_T__`, `__STDCPP_FLOAT64_T__`,
  `__STDCPP_FLOAT128_T__`, `__STDCPP_BFLOAT16_T__` (none in `predefined/clang/c++23.h` or `gnu++23.h`), which g++ 15.2 and
  `cpp/target/dialect.edn` define from C++23 on (`predefined/gxx/c++23.h`). So libstdc++'s `<stdfloat>` declares no
  `std::float32_t` for our route, and a program that tests the macros takes the other branch: the census's `stdfloat.use`
  (C++23, `#if defined(__STDCPP_FLOAT32_T__) && defined(__STDCPP_FLOAT64_T__)`) generates with the string
  `"no float32_t/float64_t\n"` alone, where g++ prints `1.500 2.250`, `5.250` and `1`; clang++ answers as we do. Class:
  clang's dialect, the program's own verdict that of clang, not a fault of the route; `<stdfloat>` included alone
  (`stdfloat.inc`) generates.
- **compiler-rt's public headers** (decision 97 (a), the user 2026-12-21; queue 890). The target tree's clang resource directory,
  the list's last entry, holds compiler-rt's public headers beside clang's own, so that `<sanitizer/asan_interface.h>` is found
  as clang finds it with compiler-rt installed. They are made from the same pinned llvm-project-23.1.5 tarball, as
  `compiler-rt/include/CMakeLists.txt` installs its component `compiler-rt-headers` (`test/cpp/target.ae`'s `compiler-rt-plan`;
  `cpp/target/clang.edn`'s `:compiler-rt-include`, each file's sha256 pinned there, a file off its pin refusing the tree): the 17
  `sanitizer/` headers of `COMPILER_RT_BUILD_SANITIZERS` and `fuzzer/FuzzedDataProvider.h`, which the same option installs (the
  tarball's `sanitizer/nsan_interface.h` is installed by no command). **Ruled by the user (2026-12-21, "the 18, sanitizers
  only"):** the build's options are the sanitizers' alone; memprof's `sanitizer/memprof_interface.h`, xray's three headers,
  orc's `orc/c_api.h` and profile's two are not taken. No read of the corpora reaches them. CMake's defaults (every option on),
  which would add those seven, are not taken. **Ruled by the user (2026-12-21, "no download"):** Alpine's compiler-rt package
  is not pinned, so which of these headers it installs is not read here, and `bin/repr-cpp target oracle` has no package to
  compare the 18 with. The oracle's clang keeps the asan row rejected (`test/repr/cpp/roundtrip-oracle.edn`, `--judge
  clang`) while it has no compiler-rt.
- **Predefined macros.** `test/cpp/host/predefined/{gxx,clang}/STD.h`: g++'s 495 (c++23) and clang's 502; the two sets differ
  (compiler-specific `__GNUC__`/`__clang__`, `__VERSION__`, `__cpp_*` feature macros of different dates, `__STDC_UTF_16__`
  and so on). The preprocessor uses **clang's** (the oracle's AST is made with them); the judge's set is data for the
  `#if`s that differ (a unit that `#if`s on `__GNUC__` differs between the oracle and the judge and is a class,
  `gxx-clang`). The date macros are the fixed epoch's (2026-10-28 00:00:00 UTC, C's CS43 (a)).
- **`__has_*` answers** (`test/cpp/host/has.tsv`): `__has_cpp_attribute(n)`, `__has_attribute(n)`, `__has_include(<h>)`
  for both compilers (e.g. `likely` 201803L in clang; `carries_dependency` 0 in g++ and 200809L in clang).
  Outside a directive `__has_builtin`, `__has_attribute` and `__has_cpp_attribute` are answered as in an `#if`, as g++ answers
  them (GCC 15.2's libcpp/macro.cc and c-family/c-lex.cc; only `__has_include` and `__has_embed` are refused there, "used outside
  of preprocessing directive"): the form is the answer, a number, and the print writes the number, not the operator (after-tag
  222, test/cpp/selftest/forms-head/has-outside-if.cpp; built on the recommendation, not ruled: the spelling could be kept as a
  macro's is, `(cpp/macro "__has_builtin(n)" 1)`, so that the print asks the compiler that reads it). `__has_feature` and
  `__has_extension` too since review 495's question 3: libcpp makes all six builtin macros of every line (init.cc:462-470,
  macro.cc:738-769; clang's alike), so `static_assert(__has_feature(cxx_rtti), "")` reads `(c/static-assert 1 "")`, and a
  `__has_*` an operand's expansion gives is answered there, its number no name (gcc's "requires an identifier"); the reader
  left them as text before. No recorded list's file writes either outside a directive (clang's SemaCXX has two
  `static_assert(__has_extension(...))`).
  `__has_warning`, `__is_identifier` and `__has_declspec_attribute` are clang's alone: the reader, which reads GCC's dialect
  of the preprocessor, takes them for plain identifiers, as g++ does (`defined(__is_identifier)` false, so libstdc++'s
  c++config takes the branch g++ takes), though the predefined macros and the `__has_*` answers are clang's.
  **A name with no recorded answer is refused by name** (after-tag 401, the user's ruling of 2026-12-22: "first record the
  corpora's missing `__has_*` answers from the pinned g++, then refuse an unrecorded name by name, after a census"): the read is
  `{:refused :has-unrecorded :message "FILE:L:C: __has_builtin(__builtin_abs) has no recorded answer (bin/repr-cpp has-add
  __has_builtin:__builtin_abs)"}`, in an `#if` and outside it, at the operator's place (a macro's invocation where the operator
  came from one), in a header as in the main file. Before, it was answered 0 with no word, so the print could say what g++ does
  not (`static_assert(__has_builtin(__builtin_abs), "")` printed `static_assert(0, "")` before after-tag 401 recorded the name). The names the corpora ask were
  recorded first (the census: every row of the recorded lists and of the corpora's files that can ask one, read as the round
  trip reads them, the preprocessor's own lookup instrumented; test/cpp/host/has-extra.tsv and cpp/target/probes.tsv). The rule
  is C++'s configuration's (`:has-refuse`, arbace.repr.cpp.host/config); C's reader keeps its 0. pp-check's collector
  (`--add-missing`, its `:missing` set) still gathers such names instead of refusing. `__has_extension(n)` asks its own row,
  has-add's key `__has_extension:n` (after-tag 446, review 495's F3: it asked `__has_feature`'s row before, so that
  `gnu_asm_goto_with_outputs`, an extension and no feature in both compilers, answered 0 where both answer 1); under
  `-pedantic-errors` it asks `__has_feature`'s, as both compilers answer it there (c-lex.cc's c_common_has_feature). C's
  configuration asks c/target's own `__has_extension` rows alike. The 61 names the corpora ask (the census of 401's lists, the
  reader's lookup instrumented, .tmp/for-main/444f) are recorded from g++ 15.2.0 and clang 23.1.5 (q/data/444f;
  test/cpp/host/has-extra.tsv), the target's from cpp/target/dialect.edn's and clang.edn's `:extensions-on` beside
  `:features-on`. The table still holds one answer a name, at c++23 with no option (item 446's other halves: `omp::` attributes
  under -fopenmp, `__has_feature` at other standards). **The operand is judged by its tokens** (review 495's F1, as
  c-lex.cc's c_common_has_attribute and c_common_lex_availability_macro read it): a name; for the three attribute operators also
  a name, the scope and a name, the scope `::` one token, or in C's configuration two `:` with nothing between them (libcpp's
  COLON_SCOPE below C23; never in C++, where `gnu: :noreturn` is no scope). Anything else is gcc's error, answered 0 with no
  lookup: no name first (`operator "OP" requires an identifier`: a string, an empty expansion, `__has_attribute()`,
  `__has_builtin(1+2)`), no name after the scope ("attribute identifier required after scope"), another token before the
  closing parenthesis or none (`missing ')' after "OP"`: `nodis card`, `cxx_rtti && 1`, `__has_builtin(gnu::x)`). The
  reader once judged the joined text, so `__has_cpp_attribute(nodis card)` read 201907 with no word. The reader reads the
  operand to the first closing parenthesis in every case (gcc's attribute operators stop at the token in error, leaving the rest
  in the line; the program is in error either way). **Open for the user (the author's recommendation, as built):** a malformed
  operand has the error and 0 and is not refused under `:has-refuse`: the refusal says the reader lacks a recorded answer, and
  there no answer is asked; the error is the compiler's own, which the checks see as any preprocessing error (the alternative:
  refuse it too, so that no read gives a form for an operand gcc rejects). **Open for the user (the author's
  recommendations, as built):** (a) the operand is answered as its line is expanded, before `||` and `&&` are evaluated
  (libcpp answers it as it expands the line too), so `#if 1 || __has_builtin(n)` refuses too; (b) the refusal covers every C++ preprocessing made with
  arbace.repr.cpp.host/config (the native reader's, so the round trip's and the dg checks' and the own front end's; the dg
  preprocess check's; `bin/repr-cpp pp` and `lex`), not only the round trip's; pp-check's check gathers instead.
  **The operand as libcpp reads it** (gcc-15.2.0's gcc/c-family/c-lex.cc, c_common_has_attribute and
  c_common_lex_availability_macro, each token through get_token_no_padding, so cpp_get_token): outside a directive the operator,
  its parenthesis and its operand may stand on several lines, and the new-lines are blanks there as the spaces are (after-tag 444:
  `__has_attribute (` NL `unused` NL `)` asked "\n  unused\n", no name, answered 0 with no word; test/cpp/selftest/has-operand).
  The operand is macro-expanded, one token at a time from the stream, for all six operators (after-tag 443; PR63831, PR65238): a
  macro to a name or to a scoped name, a function-like macro's invocation, an empty expansion; the expanded name is the one
  asked, and the one refused when unrecorded (`#define d deprecated` / `__has_attribute(d)` asks `deprecated`). **Open for the
  user (the author's recommendation, as built):** libcpp's rule for all six, though clang 23, whose column of has.tsv the native
  reader answers from, expands the operand of `__has_attribute`, `__has_cpp_attribute` and `__has_c_attribute` only, not of
  `__has_builtin`, `__has_feature` and `__has_extension` (llvm-project-23.1.5's clang/lib/Lex/PPMacroExpansion.cpp,
  EvaluateFeatureLikeBuiltinMacro's ExpandArgs): for a macro operand of those three the reader asks the expanded name in clang's
  column, which clang would not; the alternative is the rule of the column's compiler (a configuration key). No recorded list's
  file has such an operand. Main's probes (q/data/444, g++ 15.2 and clang 23.1.5 by hand) bear both rules out: with `BI`, `FE`
  macros, g++ answers `__has_builtin(BI)`, `__has_feature(FE)`, `__has_extension(FE)` 1, clang 0. **Clang's behaviour, not
  modelled:** clang's `__has_attribute` takes no scope: `__has_attribute(gnu::noreturn)` (also from a macro) is clang's error
  "missing ')' after 'gnu'" and 0, where g++ answers 1; the reader answers clang's recorded 0 with no error.

## 11. Positions, comments and mode `:full`

The C forms' §10 holds: `:lines` (positions off; comments as `;` comments, lost), `:full` (positions, spellings, the
layer, **item-granular text** as built by C3b: each top-level item's text from its first token to the next item's,
CS70 (a)). Additions: the comment forms of C++ (`//` and `/* */` and doc comments `///`, `/** */` kept as data in `:full`);
raw strings' text; `export`/`module`/`import` lines as items; the items of a class body are items of their own (a member
function's text is its item's); alternative tokens (N7) as `:c/ops`. Sub-item layers (per token) are not v1. A macro invocation that stands for declarations, statements or an expression is the form of what it expands to,
with the invocation as written in the metadata, `^{:cpp/macro "ASSERT (x);" :cpp/line 12}` (`:cpp/line`: the line it stood at,
for `__LINE__`): the printer writes the text; the nodes of one invocation after the first carry `:cpp/macro ""`. The form is the expansion's
whole: a name in it is read from the parser's tokens of the expansion, its qualifier and template arguments with it, as outside a macro
(`E(q::g)` is `q/g`, `E(y<int>())` `((<> y int))`; after-tag 231: they were `g` and `(y)`, which the print, writing the invocation, hid), and
an expression in it that has no form is the text of those tokens (`(cpp/text "b.A::v")` in `E(b.A::v())`), never the invocation's; the
check: test/cpp/selftest/macro-expanded.sh, the forms less their spellings print the tokens the parser read, and that spellings stand where an
expansion ends inside the syntax around it (no round trip holds a lost one). A value that cannot carry metadata (a number, `nullptr`
as `nil`, a boolean: `INT_MAX`, `NULL`, `SIGSEGV`) is wrapped, `(cpp/macro "INT_MAX" 2147483647)`: the printer writes the text (an operand of
precedence 0), the forms keep the value (CP73 (c)); the wrapper is only for expressions. A value the macro's body parenthesises
(`#define P (2)`) keeps its parentheses in the wrapper's `:c/aparen`, as any form's parent keeps its operands' (review 495's F2:
the wrapper held the converter's paren mark itself, an object the .ae text wrote as `#object[...]` and could not read back;
test/cpp/selftest/macro-paren). The census of that leak, before the cure (49cef7da2's reader, the base's arbace/ first on
ARBACE_PATH with stage 0 called directly, checked by a control first: the fixture's two programs showed their 4 and 1 marks):
the recorded round-trip lists only (3,890 rows: 401's census rows and libstdcxx-testsuite-every-40), 3,881 read, 9 refused by
the preprocessor, **none** with a mark; the other corpora were not read (the coordinator's cut). An earlier run that reported 0
over 7,706 rows is void: arbace_tool puts the checkout before the caller's ARBACE_PATH, so it read the cured converter.
`:cpp/line` is on every
macro form of a statement or a declaration and on an expression whose expansion depends on the place (a token spelled in the oracle's scratch
space: `__LINE__`, `__FILE__`, `##`, `#`); the wrapper then has the line as a fourth element, `(cpp/macro "__LINE__" 12 12)`.
The printer writes `#line N` before the text (on a line of its own, inside an expression too: CP79 (b), CP91 (b)), the text's own
lines then number as in the source. In a list (arguments, initializers) the elements one invocation expands to carry the text once on
the first (`:cpp/macro ""` on the others, CP81), and the first carries the line when any of them depends on it; a first element marked
`^:cpp/nosep` has no comma printed after it (the expansion holds its own, `EPSILONGC_ONLY_ARG(x)` is `x,`: CP92 (b), decided by the
source: no comma stands between the invocation and the next element). A preprocessing directive that stands between the elements of an
initializer list (`#define VM_CLASS_NAME(name, symbol) ...` before `VM_CLASSES_DO(VM_CLASS_NAME)`) is an element `(c/directive "...")`,
printed on lines of its own with no comma; a `#pragma`, or one that stands before the comma of the element it follows, makes the
declaration its text (§3.4). Where the expansion
cannot be converted the invocation is `(cpp/text "...")`. The
oracle's `range`s (begin and end offsets with macro-expansion pairs) place each node among the lexer's tokens.

## 12. The oracle's facts

### 12.1 What a fact is

The converter attaches to the forms what the oracle gave and the forms do not carry (survey §3.2). They are data **beside**
the forms, not in `:lines`: a unit read with facts has a file `NAME.facts.ae` of one map
`{path fact-map ...}` where a path is a vector of child indices from the unit's items (`[3 1 0]`: item 3's second child's first
child) and a fact map holds:

| key | value | from |
|---|---|---|
| `:type` | the expression's type as a type form | `type.qualType`, `desugaredQualType` (parsed by the converter) |
| `:value-category` | `:lvalue :xvalue :prvalue` | `valueCategory` |
| `:ref` | the referenced declaration (an id: unit-local path or a mangled name) | `referencedDecl` |
| `:call` | the function a call or an operator expression calls, with its mangled name | `CXXOperatorCallExpr`, `CXXMemberCallExpr`, `CallExpr` + `referencedDecl` |
| `:conv` | the implicit conversion chain (castKind: `LValueToRValue`, `IntegralCast`, `UserDefinedConversion`, `FunctionToPointerDecay`, `DerivedToBase`, ...) | `ImplicitCastExpr` |
| `:temp` | a temporary is materialized/bound; `:cleanups` an `ExprWithCleanups` | `MaterializeTemporaryExpr`, `CXXBindTemporaryExpr`, `ExprWithCleanups` |
| `:ctor` | the constructor a construction calls | `CXXConstructExpr.ctorType`, `hadMultipleCandidates`, `constructionKind` |
| `:value` | the constant value of a constant expression | `ConstantExpr.value` |
| `:instances` | a template's instances (§8.5) | the `ClassTemplateSpecializationDecl` etc. under the template |
| `:def-data` | a class's properties: `polymorphic`, `aggregate`, `standard_layout`, `trivial`, ..., and the implicit special members | `definitionData` and implicit children |
| `:layout` | a record's size, alignment, field offsets, bases, vptr | §14.2 |
| `:mangled` | the Itanium mangled name | `mangledName` |
| `:closure` | a lambda's closure class (its name and call operator's mangled name) | `LambdaExpr` |
| `:dependent` | the expression depends on a template parameter | `isDependent`, `isInstantiationDependent` |

`:ref` ids are the oracle's hex ids in the dump (`0x7f...`, per run) renamed by the converter to the stable
**mangled name** where the declaration has one, else the qualified source path with the position
(`"a.cpp:3:12"`). The facts are optional input to later consumers; the printer does not read them.

### 12.2 The node kinds and their forms (the converter's table)

The converter is a table from clang's node kinds to forms; the kinds below were observed in the dumps of P1 and of
whim++'s style of code; the table is closed in CX4 against the whole g++.dg compile corpus.

| clang kind | form |
|---|---|
| `NamespaceDecl`, `NamespaceAliasDecl`, `UsingDirectiveDecl`, `UsingDecl`, `UsingEnumDecl`, `TypeAliasDecl`, `LinkageSpecDecl` | `cpp/namespace`, `cpp/namespace-alias`, `cpp/using-namespace`, `cpp/using`, `cpp/using-enum`, `cpp/alias`, `cpp/linkage` |
| `CXXRecordDecl` (non-implicit), `EnumDecl`, `FieldDecl`, `VarDecl`, `ParmVarDecl`, `FunctionDecl`, `CXXMethodDecl` | `cpp/struct\|class\|union` (`tagUsed`), `cpp/enum*`, `c/var`, `c/var`, a parameter, `c/defn`/`c/declare` |
| `CXXConstructorDecl`, `CXXDestructorDecl`, `CXXConversionDecl`, `CXXDeductionGuideDecl` | `cpp/ctor`, `cpp/dtor`, `(c/defn (operator conv T) ...)`, `cpp/deduction-guide` |
| `ClassTemplateDecl`, `FunctionTemplateDecl`, `VarTemplateDecl`, `TypeAliasTemplateDecl`, `ClassTemplatePartialSpecializationDecl`, `ClassTemplateSpecializationDecl` (explicit), `ConceptDecl`, `TemplateTypeParmDecl`, `NonTypeTemplateParmDecl`, `TemplateTemplateParmDecl` | `cpp/template`, `cpp/template`, `cpp/template`, `cpp/template`, `cpp/template` with a template-id name, `cpp/template []`, `cpp/concept`, the parameter forms |
| `FriendDecl`, `StaticAssertDecl`, `AccessSpecDecl`, `DecompositionDecl` + `BindingDecl`, `ExportDecl`, `ImportDecl` | `cpp/friend`, `c/static-assert`, `access`, `cpp/structured`, module forms (§15) |
| `LambdaExpr`, `CXXNewExpr`, `CXXDeleteExpr`, `CXXThrowExpr`, `CXXTryStmt`, `CXXCatchStmt`, `CXXForRangeStmt` | `cpp/lambda`, `cpp/new`/`cpp/new-array`, `cpp/delete`, `throw`, `cpp/try`, `cpp/catch`, `cpp/for-each` |
| `CXXStaticCastExpr`, `CXXDynamicCastExpr`, `CXXReinterpretCastExpr`, `CXXConstCastExpr`, `CStyleCastExpr`, `CXXFunctionalCastExpr`, `CXXTemporaryObjectExpr`, `CXXUnresolvedConstructExpr` | the casts of §9.4, `conv`, `cpp/construct`, `cpp/construct` |
| `CXXConstructExpr` | the initializer's form (`cpp/paren`, `cpp/brace`) when written; nothing when implicit (default initialization, copy); a fact |
| `CXXOperatorCallExpr`, `CXXMemberCallExpr`, `CallExpr`, `MemberExpr`, `CXXDependentScopeMemberExpr`, `DeclRefExpr`, `DependentScopeDeclRefExpr`, `UnresolvedLookupExpr`, `UnresolvedMemberExpr` | the operator form or a call, a call of a member access, `.-`/`->`, a name, the name, the name, the name |
| `CXXThisExpr`, `CXXBoolLiteralExpr`, `CXXNullPtrLiteralExpr`, `IntegerLiteral`, `FloatingLiteral`, `StringLiteral`, `CharacterLiteral`, `UserDefinedLiteral` | `this`, `true`/`false`, `nullptr`, literals (C's §8), `cpp/udl` |
| `InitListExpr`, `CXXStdInitializerListExpr`, `ParenListExpr`, `DesignatedInitExpr` | `cpp/brace`, (a fact), `cpp/paren`, designators |
| `PackExpansionExpr`, `SizeOfPackExpr`, `CXXFoldExpr`, `CXXNoexceptExpr`, `CXXTypeidExpr`, `RequiresExpr`, `ConceptSpecializationExpr`, `CoawaitExpr`, `CoyieldExpr`, `CoreturnStmt` | `pack-expand`, `sizeof...`, `cpp/fold`, `noexcept`, `typeid`, `cpp/requires`, a constraint name, `co-await`, `co-yield`, `co-return` |
| `CXXRewrittenBinaryOperator` | the operator as written (`a == b` whose reversed or `<=>` rewrite clang found) |
| **dropped, facts only** | `ImplicitCastExpr`, `ImplicitValueInitExpr`, `CXXBindTemporaryExpr`, `MaterializeTemporaryExpr`, `ExprWithCleanups`, `CXXDefaultArgExpr`, `CXXDefaultInitExpr`, `ConstantExpr`, `SubstNonTypeTemplateParmExpr`, `SubstNonTypeTemplateParmPackExpr`, `FullExpr`, `ParenExpr` (kept as `^:c/paren`), implicit declarations, the instantiations under templates (→ `:cpp/instances`), `CoroutineBodyStmt`'s synthesized parts |

## 13. `tools/cxxdump`: design and first version

### 13.1 What it does

`tools/cxxdump` (CP2 (a)) is the oracle's filter: it runs `clang++ -Xclang -ast-dump=json -fsyntax-only ARGS FILE` and
**streams** the JSON, keeping the declarations whose location is in the main file. It is a Go program (TamaGo's go,
`CGO_ENABLED=0`, no cgo, no apk): `bin/repr-cpp cxxdump-build`, `cxxdump`, `cxxdump-test`.

### 13.2 The dump's facts the design rests on

- clang prints a location as a **delta**: `file` only when it changes from the last printed location, `line` likewise, `col` and
  `offset` always; `includedFrom` is printed on every location of an included file. A filter must therefore follow every
  location in document order, in the nodes it drops too.
- A macro location is `{spellingLoc, expansionLoc}`; the main file's nodes have no `includedFrom`.
- `-ast-dump-filter` filters by declaration *name* only; the stream is the only way to filter by file.
- The huge nodes are containers: the translation unit, `namespace std` (one or several nodes), `extern "C"`. Everything
  else is small.

### 13.3 Algorithm (built)

1. Stream the translation unit's `inner` array element by element with `encoding/json`'s token API (nothing else is held).
2. For each element, read its keys in document order into an **ordered** tree (a list of keys and values), tracking
   `file` and `line` at every location (`loc`, `range.begin`, `range.end`, nested macro locations), making them
   absolute.
3. A **container** (`TranslationUnitDecl`, `NamespaceDecl`, `LinkageSpecDecl`, `ExportDecl`) is not read whole: its `inner` is
   streamed recursively; the container is kept when it is in the main file or has a kept child, with only the kept children
   inside.
4. Any other node is kept when its `loc` (the expansion's, for a macro) is in the main file, and whole (with its inner
   nodes and the instances under a template, which are in the main file's template). `-implicit=false` drops
   `isImplicit` nodes.
5. Output, one form a line: a header `{:cxxdump 1 :main "a.cpp"}`, then one form per kept top-level declaration, **Clojure-reader
   data** (maps with keyword keys in clang's order, vectors, strings escaped for the Clojure reader; Arbace has no JSON reader,
   so the helper writes what the converter reads, as `tools/godump` and `tools/hsdump` do), locations absolute (`:file`, `:line`,
   `:col`, `:offset`, `:tokLen`). `-format json` writes JSON Lines instead (the test's and a debugging aid).
   The output of P1's file reads with Arbace's reader on stage 0 (6 declarations and the header); the converter works on that
   data (CX4) and the dump's `:inner` trees are the converter's input as C3b's cc trees are repr/c's.

### 13.4 First version: numbers (CX1)

`tools/cxxdump/main.go` (about 500 lines, two unit tests, `go vet` and `gofmt` clean): on `io.cpp` (the survey's P3: `<iostream>`, `<vector>`,
`<algorithm>`, a sort and a loop; clang's JSON is 607,664,490 bytes) it keeps one declaration of 28,968 bytes, drops 7,618,
in **9.9 s wall** (clang's 8.5 s; the filter keeps pace with the pipe) and **199 MB** peak (RSS) with the heap never
holding a header node beyond the current one. On P1's `a.cpp` it keeps 6 top-level declarations (46,540 bytes) of 2,736.
The filter's result equals a full-parse reference (Python) on the small dump of a header-including program. The numbers
are the survey's P3 answered: the 608 MB is no obstacle to a Go helper.

### 13.5 What a libTooling dumper would add (CP2 (b))

Real tokens (and so alternative spellings, comments and macro-invocation text), `ASTRecordLayout`s, the preprocessor's
callbacks, no JSON. Its packages on this host (`apk search -e`, nothing installed; `apk fetch` file lists read): `clang23-dev`
(the headers `usr/lib/llvm23/include/clang/...`, 1,084 of them, 32 MiB installed; `libclang-cpp.so` link), `llvm23-dev`
(`include/llvm/...`, `llvm-config`, the cmake config; 37 MiB), and their dependencies not on the host: `clang23-libclang` (56 MiB),
`clang23-extra-tools` (47 MiB; it brings `clang-tidy`, `clang-query`), `llvm23` (111 MiB) and `llvm23-test-utils` (1 MiB). Already
installed: `clang23`, `clang23-libs` (95 MiB, `libclang-cpp.so.23.1`), `clang23-headers`, `llvm23-libs` (180 MiB, `libLLVM`). A dumper
that links the monolithic `libclang-cpp.so` needs **no static libraries** (`clang23-static`, 828 MiB, and `llvm23-static`, 445 MiB, are for
linking `libclangTooling.a` and friends; not needed). The simulation `apk add -s clang23-dev llvm23-dev` installs 7 packages, **about 250 MiB** in all.
It would be C++ (a helper in the repository's one allowed exception for helpers, like `tools/hsdump` on GHC and `tools/rsdump` on
rustc), the first C++ the repository builds with a host compiler. Not done; the numbers above (CX1 §13.4) say the JSON does not force it.

## 14. The host data and the layouts

### 14.1 The host data

`test/cpp/host/` (recorded by `bin/repr-cpp host record`, checked by `host check`; the C23 `test/c/host/`'s twin):

| file | content |
|---|---|
| `host.edn` | the compilers' versions, the include directories, the fixed epoch, the list of standards, `:has-std` |
| `predefined/{gxx,clang}/STD.h` | `CXX -std=STD -dM -E` on an empty file, sorted, then the date macros; 16 standards each (`c++98 c++03 c++11 c++14 c++17 c++20 c++23 c++26`, and the `gnu++` ones); g++ 495 and clang 502 macros at `c++23` |
| `search-{gxx,clang}.txt` | the `#include <...>` list, in order |
| `has.tsv` | `__has_cpp_attribute`, `__has_attribute`, `__has_include` for named questions: operator, name, g++'s answer, clang's |
| `sizes.tsv` | `sizeof` and `alignof` of 38 types, **both compilers' runs equal**: the fundamental types (`bool` 1, `wchar_t` 4, `long double` 16/16, `__int128` 16/16, `max_align_t` 32/16), pointers and pointers to member (8), and libstdc++'s `std::string` 32/8, `std::string_view` 16/8, `std::vector<int>` 24/8, `std::unique_ptr<int>` 8/8, `std::shared_ptr<int>` 16/8, `std::map<int,int>` 48/8, `std::optional<int>` 8/4, `std::variant<int,double>` 16/8, `std::function<void()>` 32/8, `std::type_info` 16/8, `std::exception` 8/8, `std::initializer_list<int>` 16/8 |
| `headers.sha256` | libstdc++ 15.2.0's 834 installed header files (`/usr/include/c++/15.2.0`) |

The target is LP64 (`long` 8), `char` signed, `wchar_t` 4 (`int`), `long double` x87 80-bit stored in 16 bytes (the IR's
`x86_fp80`, survey §5.6, CP12), `std::size_t` `unsigned long`.

### 14.2 Record layouts (survey P5, settled)

`-Xclang -fdump-record-layouts[-simple]` prints **nothing for a record the program does not use in generated code**
(the survey's P5 finding: the layout is computed when CodeGen needs it); with `-S -emit-llvm` it prints, per record used, the
**AST layout** (bit offsets for the `-simple` form: `Size`, `DataSize`, `Alignment`, `BaseOffsets`, `VBaseOffsets`, `FieldOffsets`;
a text table with byte offsets, bit-field ranges `0:0-2`, the `vtable pointer`, primary bases, `sizeof`, `dsize`, `align`,
`nvsize`, `nvalign`) and the **IR layout** (the `CGRecordLayout`: the LLVM type, the non-virtual base type, bit-field storage).
Example, `struct B { int b; virtual void f(); };`, `struct D : B { char c; double d; void f() override; };`,
`struct F { unsigned a:3; unsigned b:5; char c; };` (used in global variables):

```
 0 | struct D            sizeof=24, dsize=24, align=8, nvsize=24, nvalign=8
 0 |   struct B (primary base)
 0 |     (B vtable pointer)
 8 |     int b
12 |   char c
16 |   double d
 0 | struct F            sizeof=4, dsize=4, align=4
0:0-2 |   unsigned int a
0:3-7 |   unsigned int b
    1 |   char c
```

and, in the IR: `%struct.D = type { %struct.B.base, i8, double }`, `%struct.B.base = type <{ ptr, i32 }>`, `%struct.F = type
{ i8, i8, [2 x i8] }` with the data layout `e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128`.
gcc's `-fdump-lang-class` prints sizes, bases and vtables for the same classes (`Class D size=24 align=8 base size=24 base align=8`,
the vtable `D::_ZTV1D: 3 entries`), the second opinion on the layout. **Recommended (proposal CP20):** layouts are facts
(`:layout`) taken from the oracle by a **CodeGen pass of its own**: the helper runs the program through
`-S -emit-llvm -Xclang -fdump-record-layouts-simple -o file` once and parses the AST layouts, which exist only for the
records used; a record not used by the unit's code gets no layout (the converter does not need one); for eval the IR's
struct types are the layout.

### 14.3 Coroutines in the IR (survey P8, settled)

A coroutine that suspends (a generator with `co_yield`, `suspend_always` and `final_suspend`) compiled at `-O0` by clang
23.1.4 gives **no `llvm.coro.*` intrinsic call** (a count of 0 in the IR of the 9-line probe): the coroutine passes ran
and the IR holds the **split functions**: the ramp `@_Z5counti` (allocates the frame by `operator new`, constructs the promise,
runs `initial_suspend`'s `await_ready`/`await_suspend`/`await_resume` as calls, returns the handle), `@_Z5counti.resume`
(the body, with a `switch` on the frame's suspend index), `@_Z5counti.destroy` and `@_Z5counti.cleanup`, and
`internal` wrappers `@_Z5counti.__await_suspend_wrapper__init|yield|final`. The frame is a struct holding the resume and
destroy function pointers, the suspend index and the promise and locals. The probe (`count(3)` yields 0, 1, 2 and
`main` returns their sum) exits with status 3 under both g++ and clang. **The lowering to C forms (CX6) therefore
sees ordinary functions, `switch` and indirect calls**; `std::coroutine_handle<void>::resume` is the library's call through the
frame's first word. libstdc++'s coroutine types live in the inline namespace `std::__n4861` (the mangling `St7__n4861`).

## 15. Read and printed, out of eval and AOT

Read and printed (the whole language but named-module interfaces, CP1) and not evaluated or compiled (v1):

- **Modules** (CP13): `export module a.b;`, `module a.b:part;`, `module :private;`, `import a.b;`, `import <h>;` (header units),
  `export` declarations: `(cpp/module a.b)`, `(cpp/module a.b :partition part)`, `(cpp/module-private)`, `(cpp/import a.b)`,
  `(cpp/import "<h>")`, `^:export` on a declaration and `(cpp/export decl*)` for a block. As built (CX9): `^:export` marks
  `export module` and `export import` too (`^:export (cpp/module a.b)`); `(cpp/module)` is the global module fragment's
  `module;`; `(cpp/import :partition part)` is `import :part;`; `(cpp/import "\"h\"")` a quoted header unit. clang's AST has no
  node for a module declaration and drops an import it cannot resolve, so these lines are read from the text, each a top-level
  item placed between the declarations as the directives are; one the forms do not spell (an attribute on a module
  declaration) is a `cpp/text` form. A unit is read alone (a single translation unit): an importer whose module the oracle has
  no compiled interface for is the oracle's rejection (CP13 (a)). `import std;` is not read by g++ 15
  here (survey P10: the standard module is not built on the host) and clang has no `std` module for libstdc++; a class
  `modules` of the read corpora (`g++.dg/modules`, 1,655 files). Compiled module interfaces (gcm, pcm) are not forms.
- **Threads** (`std::thread`, `std::jthread`, mutexes, `thread_local` in a multi-threaded program), **the filesystem**, locales
  other than "C", signals: read and printed, not run.
- **Compiler extensions beyond the corpora's needs**: `__attribute__` as C's `:c/gnu-attrs`, vector types, `_Complex`, `__int128`
  (C's), `asm` (C's), `#pragma omp`. The attributes of clang (`[[clang::...]]`) are read; they are metadata.
- **Reflection, contracts, `std::execution`** (GCC 15 has none) and C++26 features beyond what `-std=c++2c` of the
  oracle accepts: the dialect is data.

### 15.1 Answered wrongly in compiled C++, without a word

**The checker's part in a build** (cpp-checker-road-1224). The code generator does not make every diagnosis: of 24 small wrong programs (g++ 15.2
refuses all) it built 16 without a word. With `CPP_GEN_CHECK=1` a build asks Arbace's checker (`arbace.repr.cpp.diag`) before it
generates, over the same parse, for the diagnoses of one list, `road-diagnoses`, and an error among them refuses the program, class `:checker`, with its place:
a private or protected member or destructor, an explicit constructor in copy-initialization, a final base, `override` and `final` that do
not hold, an overrider's other return type, a const or reference member left without an initializer, functions that differ in their return
type alone, a default argument given twice, a static assertion that fails.

The list is short because the checker had also refused right programs. A diagnosis enters it only when it was wrong for none of the right
programs measured; the others, "cannot convert", "call is ambiguous", an abstract class's object, a private base among them, remain
`bin/repr-cpp check`'s alone, and a program wrong in that way alone may still be built. That whole check refuses 8 of the 136 oldest samples
without a header (37 of 139 on main `feb96a3116`); the build's list refused none of 214 without a header and of 421 with
headers or a silent row, once the three it had were cured (2026-12-25).
It runs the semantic analysis and the two tree checks its list needs, not the 130 others. **The check is off by default** (the user, 2026-12-25; for
one day it had been on), for every verb that generates: programs, the corpora and the runtime's own units. `CPP_GEN_CHECK=1` turns it on for any of them, and
`bin/cppi codegen --check` is the same. Without it a wrong program may be built without a message; what the reader and the code generator refuse
themselves, by name, they refuse either way. The cost, which was in the question: it is a second semantic analysis, 31 % more processor time over four programs with large headers, the sources interpreted on stage 0
(15algorithm 331 s to 472 s, 17memory 637 to 694, 21map 537 to 751, hdr-functional 230 to 354), the same code byte for byte; the file is read
once for both. That was before a build stopped asking for the undeclared and the ambiguous names, which it refuses no program for
(`sema/*cx-lookup-diags*`), and before the covariant check left the headers alone where the main file derives from no class; the four
then took, on a busier host, 368 s to 483 s, 468 to 591, 423 to 589 and 167 to 204: from 22 % to 39 % by program, together 31 % again.
The checks that judge refusals ask for the checker by that name, whatever the default: `test/cpp/selftest/road-check.sh`, which holds the
list and the default itself, `silent-defaults.sh` (through `lib.bash`'s `cpp_gen`) and `bin/cppi codegen-gen`, whose right samples hold the checker to
no false refusal. A program the reader refuses, or whose error lies in another file than its own, is not refused here.
The checker does not judge everything: where it gives up on a place of the program's own file, or refuses the file whole, the build goes on
and says so in one line, `NOT ALL CHECKED`, with the count, the first place and the reason (40 of 184 samples without a header have such a
place). Where the checker itself fails, the build fails too, and the message says that it was the checker, not the program, and names the
switch.

*Left, a proposal: one analysis for both.* The checker and the code generator run the same `analyze-program` over the same tree, one after
the other; 1916 places in `sema.ae` and `template.ae` ask `(checking?)`, which of the two is running.
Shared would be the declarations, the classes' layouts, name lookup, deduction, overload resolution, the constraints' answers and the
instantiated bodies: all but what the checker adds. Saved would be at most what the check costs now, 115 s of 483 over 15algorithm.
In the way: the checker goes on after an error and drops the declaration, the generator stops; the checker leaves undecided what it does not
know, the generator refuses it; and some places answer differently on purpose, so that a table kept for one is wrong for the other.
A first step: sort those places into three kinds, a diagnosis added (it may run in the generator too), a recovery after an error (only once
there is one), another answer (each a fault of one of the two, or a reason written there). When the third kind is empty, the generator's
analysis makes the list's nine diagnoses itself, and the checker runs only for a program already refused, for its words.

**Access in a substitution** ([temp.deduct.general]/8, [class.access.general]/4). A private or protected member that a substitution names
counts as not usable, in the checker and in the code generator, by the friends and members of whoever asks
(`test/cpp/codegen/access-askers.cpp`, `test/cpp/selftest/silent/friend-*`). So this program prints 8, as g++ 15.2's; before, 1:

```cpp
class P { P(int) {} public: P() {} };
template <class A, class = decltype(A(1))> char f(int);   // P(int) is private: a substitution failure
template <class A> long f(...);
int main() { printf("%d\n", (int)sizeof(f<P>(0))); }
```

**Other operands of a substitution** (the review of fault-classes-2-1223: 308 rows, `X` over a type `A` in `decltype(X)`; 48 answered
wrongly, the 260 right ones `test/cpp/codegen/expression-operands.cpp`). Eleven are access, above. Counted as well-formed and not so:

- a type formed of `A` that does not exist: `A *` and `A[2]` of a reference, `A &` of void, a function returning a function or an array,
  `A *` and `A &` of a function type with a cv-qualifier, `int A::*` of a type that is no class;
- `sizeof` of void, of an incomplete class, of a function and of an array of unknown bound;
- `(A)0`, `static_cast<A>(0)`, `A(1)` and `A{1}` for `A` = `int &`, `A{1}` for a pointer and for an unscoped enumeration, `new A` of a
  const int and of an array of unknown bound, `A{}` of a class with a reference or const member left without an initializer;
- `static_cast` from a pointer to an integer or to an unrelated pointer, `reinterpret_cast` to an integer from an integer type or a
  double, `const_cast` to a reference to another type;
- `x[0]` of an int, of a `void *` and of a pointer to an incomplete class, `+ 1` to the last, `++` of an array, `&x.b` of a bit-field,
  `delete` of a pointer to function;
- a call that returns a class by value, its result discarded in a requirement, where the class is incomplete or its destructor deleted;
- a cast that drops a qualifier: `static_cast<int (*)[3]>` of a `const int (*)[3]`, and a non-const member called on
  `static_cast<const B &>(d)` of a derived `d`, whose const is lost; `new H{t}` and `new H(1)` of an aggregate `H` whose member's
  destructor is deleted;
- three `new` of a `T` whose destructor is deleted, where a temporary `T` or an array is made: `new T{x}` with a constructor of
  `std::initializer_list<T>`, `new T({x})` with a constructor template, `new T[2]{c, c}` where `c` converts to `T` by a function.

What only names a reference or a pointer to a class makes no object of it, and is judged so (`test/cpp/codegen/named-types.cpp`).

Of the standard headers, `<memory>`, `<any>` and `<map>` are compared whole with g++ (`hdr-memory.cpp`, `hdr-any-map.cpp`), `std::bind` and `std::function`
of `<functional>` in `hdr-functional.cpp`. Open, refused by name: `std::variant<int, std::string> v = "abc"` ("no viable function among 0") and `std::visit` (an `if constexpr` condition not
evaluated). A program of `<tuple>` and `<string>` with `std::make_tuple`, `tie`, `tuple_cat` and `apply` equals g++'s, run by hand; its
pattern of two packs in one parameter list is `two-packs.cpp`. Not yet compared: the rest of `<functional>`; `<optional>`, whose one program
equals g++'s by hand; and `<chrono>`, whose program had not been generated after 400 s on a loaded host.

A member template defined outside its class is the declaration with its template parameters, constraints and signature, and a definition
that fits none or several is refused by name (`member-template-definitions.cpp`, `template-definitions.cpp`); of two conversion function
templates the more specialized one converts (`conversion-templates.cpp`); a constrained pack holds each argument to its concept,
in templates and lambdas (`lambda-constraint.cpp`). A declaration's default arguments and `explicit(...)` are judged in its own
parameters' names, whatever the definition calls them (`declaration-names.cpp`). A member outside a partial specialization is found by its
qualifier after preprocessing; one that names no specialization declared before is refused, never the primary template's
(`partial-outside.cpp`). Of two specializations that differ by a constraint alone the template-head tells which, and a qualifier may leave out
default arguments (`member-qualifiers.cpp`); members that differ by `&`, `&&`, const or volatile alone each have their own body (`ref-qualified-members.cpp`). A member of a member class template of a class template is defined outside both
(`nested-template-members.cpp`); refused by name are one of a partial specialization of the member template, one more than one class
template deep, and an explicit specialization `template <> template <> int A<char>::M<char>::g()`. A class's member hides a base's of the same signature that a using-declaration names (`hidden-members.cpp`).
typeid and throw of a pointer to member have its `type_info` (`member-pointer-type-info.cpp`). The call of an object takes the operators
of its class only, and an operator's unqualified lookup ignores member functions (`operator-lookup.cpp`).
A constant object's initializer is evaluated with class objects assigned by their implicit operator= and with functions' addresses, so
that a table of functions made by a constexpr function is a constant, std::visit's among them (`constexpr-function-table.cpp`, `hdr-visit.cpp`). An implicit copy or move of
a class whose subobjects have operators of their own runs them (`constexpr-implicit-copies.cpp`).
A judgement kept for the next question -- a concept's satisfaction, a partial specialization's constraints, a conversion through a
constructor or conversion template -- is final, and a template's own signature that does not analyze is no failure of whoever asks first
(`asked-early.cpp`, `hdr-iterator-concepts.cpp` and its questions reversed). One that looked at a class not finished yet does not outlive
the class's completion (cpp-slow-1225): the checker gives it and asks again; the code generator keeps it with every unfinished class it
looked at, each with its record and with whether the point of evaluation stands before the class, within it or after it. A member or a
friend declared and the completion each make another record, and an answer holds only while every record and place is the same. An answer
that looked at a specialization only named is not kept: its template's definition further on does not change its record. Before,
`std::span`'s iterator, which names a member class never defined, had 8984 questions evaluated 3274 times for 309 answers
(test/cpp/selftest/constraint-atoms-count.sh counts them).
A class, alias or variable template with a constraint, named with arguments that surely do not satisfy it, is ill-formed ([temp.names]/7), in
the code generator too since cpp-guides-1225: a substitution's failure in a signature, a partial specialization, a requirement or a
deduction guide's type (`constrained-names.cpp`, `constrained-names-2.cpp`). A deduction guide written for a constrained class template has its own
constraints; the template's are asked for the guides made from its constructors ([over.match.class.deduct]/1; `guides-*.cpp`).
A guide's own type-constraints count too, those of its template-head and of an abbreviated parameter (`guides-type-constraints.cpp`). A template
parameter pack given in part is still deduced from the parameters that name it ([temp.arg.explicit]/9, `explicit-packs-extended.cpp`).
`CPP_NO_MEMO=1` keeps none, the control: the forms are the same with and without. `sizeof` and `alignof` of a class not defined yet are
ill-formed, a substitution's failure.
An array declared without a bound has the one its completing declaration, its definition outside the class template or its explicit
specialization gives, a pack's elements and elided braces counted, and `sizeof` of one never completed is refused (`array-bounds.cpp`; the
checker's r31-array-bounds.C). `template <class T> int M<T>::b[][2] = {1, 2, 3, 4}` has 16 bytes, clang++'s answer and the standard's; g++
15.2 says 32, a brace-elided list in a template counted by its items. A variable template declared `extern` and defined later is one template.
Open: `decltype(x)` of a plain name or member is mangled `DT`...`E` in a signature or a
constraint, where clang writes `Dt`...`E`, so such a specialization has another symbol than clang's.

The reverse, `A{1}` of an array type, counts as ill-formed and is not.
Traits still wrong, as they were (`<type_traits>` against g++ 15.2): `__is_trivially_copyable` is 0 for a class whose copy constructor
is deleted and whose move is defaulted, and for one with a deleted destructor (g++: 1).

**A class's shape and deleted members (cpp-small-1224; `test/cpp/selftest/silent/`, against g++ 15.2, the code generator's).**
`__is_trivial`, `__is_pod` and `__has_trivial_constructor` ask the default constructor itself, not whether it had been analyzed yet, and the
first two that it is not deleted; `__is_standard_layout` is [class.prop]/3's: members of one access in one class of the hierarchy, no
reference, no base repeated or of the first member's type. clang++ 23 differs for an array or a union as the first member (g++ is
followed). Braces are not elided in parentheses, `AB(1, 2, 3)`; an array takes a parenthesized list (`int a[2](1, 2)`, `new`, a
mem-initializer) and is constructible from one; a list longer than its array is refused. A class that inherits constructors is no aggregate
(C++17), and a base object neither constructs nor converts to it. A call of an implicit or defaulted member that is defined as deleted is
refused, an inherited constructor's too (it had been written with an empty body); a deleted virtual function's slot is
`__cxa_deleted_virtual`. A parenthesized list takes braced ones, `A a({1}, 2)`, and gives an array its bound, `int a[](1, 2)`,
`char s[]("abc")` (`paren-nested`). It extends no temporary, the braced lists within it neither: `RR q(D0{5}, 6);` ends `D0{5}` with the
statement, where `RR q{D0{5}, 6};` keeps it as long as q ([class.temporary]/6; `paren-references`: ours had kept both).

**Alignments and pragmas.** `#pragma pack` is g++'s: a mark in the token stream where the directive or its `_Pragma` stands, in any file and in a macro's
replacement or argument, so its state goes through a header and out of it. A class takes the limit in force at its `}`, a template's instances
their definition's, and a base, a virtual base and the table pointer are lowered as a member is, an empty base not (cpp-pack-1223: a header's pack
was dropped, a base's never applied; `test/cpp/selftest/static-asserts/packs.cpp`). A member, a base or a table pointer less aligned than its
type, by packed, `#pragma pack` or a typedef's lower `aligned`, is refused by name by the code generator, as is an enumeration with an alignment of its own;
`__attribute__((packed))` is refused so even where every member lies at a multiple of its alignment. Of the other pragmas, of any file
(`test/cpp/selftest/pragmas/`): `redefine_extname` is refused by name, and `weak` of an alias or of a name the file does not define; `GCC error` is an error and a name
`GCC poison` took is one where it is read after; `push_macro`, `pop_macro`, `once` and `#line` do what they do in g++; `GCC visibility`, `GCC diagnostic`,
`#ident` and `scalar_storage_order` (which g++ has for C alone) change nothing in a program's meaning. A limit, in silence: `GCC target` defines no macro here (g++: `__AVX2__`
after `target("avx2")`).

**Class layouts are g++'s** where Itanium's text leaves a choice (cpp-pack-1223; test/cpp/selftest/static-asserts/attrs.cpp, 439 of g++ 15.2's numbers). `__attribute__((packed))`
on a class packs its table pointer and every member that is POD for the layout or packed itself, no base; one member it cannot pack (a reference, another class) takes it from the
table pointer. A primary base brings its own alignment, not a pointer's. A base or a member moved past an empty object of its type steps by its own alignment, not the lowered one
(clang++ steps by the lowered one). A class is no POD, its tail reused by a derived class, when it declares a constructor, gives a member an initializer, has a [[no_unique_address]]
member, or provides a destructor or a copy assignment (one defaulted where it is declared does not count). A [[no_unique_address]] member with virtual bases takes their bytes too.
An empty class of alignas(8) has 8 bytes. A member's own packed on a type made of a template's argument, no pointer, is ignored.

**The generator's own constants are read under the analysis's state** (cpp-span-assign-1224; test/cpp/selftest/silent/const-again.cpp). A branch's or a switch's constant
in the IR, and a static object's initializer, are folded while the code is written; a const variable is read there by its initializer analyzed again, in its own scope.
That initializer may name a template's specialization, make a closure or call a builtin, `const bool b = X<T>::n == 4 && x > 2; if (b)`: the program's :state holds the
templates and the counters for it. Without them such a unit was a crash, libstdc++'s floating_to_chars.cc among them.

**Three picks of cpp-span-assign-1224.** `n > cap` whose operands have no operator of their own is the built-in operator, never `(n <=> cap) > 0`: where a built-in <=> applies
so does the operator itself, which is no rewritten candidate ([over.match.best]/2.8). A member's object binds a reference ([over.match.funcs]/4): its const makes it worse than
another reference without it, not than a parameter by value; where no function is best by the standard, the one g++ takes with its warning is taken (clang++ refuses). A constant
variable that a conditional or a comma may name is no odr-use when the whole is read ([basic.def.odr]/4): `c ? k : S::m` needs no definition of S::m.

**Refusals and limits of cpp-silent-1224.** A class of `ms_struct` layout with bit-fields is refused by name (before, laid out by the
Itanium rules: ms-struct.cpp's 4 bytes, g++'s and clang's 12); without bit-fields it is taken, laid out by the Itanium rules.
A call of a function declared with GNU's `error` attribute is refused by name
except in code no execution reaches: `if (0)`, a constant's `if (b)`, `while (false)` and after a `return`, all four
taken as g++ 15.2 takes them (clang++ 23 refuses the constant's `if (b)`, so there the route is narrower than clang's refusal); built
as recommended, not ruled by the user. So too behind a branch on a constant of the IR clang writes at -O0 that does not fold in the
front end, `if (__builtin_constant_p(n))`, `__builtin_constant_p(n) ? er(1) : 7`, `if (nullptr)`, and in the body of a switch whose
constant no case and no default takes, `switch (0) { case 1: ... }`: g++ and clang++ take each (a32a3ed's review; the row
error-attr-ir-dead.cpp). The calling convention: a class whose first eightbyte is padding alone, `struct D { Less c; double d; }`,
passes and returns its second alone, a double (clang's direct argument at offset 8); a class of one `__int128` is INTEGER in both
eightbytes; a member function pointer that does not find two integer registers goes byval, by the address of a copy (the row
abi-review.cpp). A long double or binary128 literal below the normal range is rounded to the denormal's fewer bits, ties to even,
`0x1.8p-16445L` the second least long double (ldouble-denormal-ties.cpp). A switch on a constant writes, as clang's EmitSwitchStmt, the
statements of the label it takes, the case that matches or else the default, and those falling in from it: a call of a function with
the error attribute elsewhere in the body is taken (`switch (0) { case 1: er(1); break; default: x = 2; }`, error-attr-switch-default.cpp).
A part no execution reaches from its branch that holds a label, a goto's or a case's, is live, and such a call there refused as by g++
and clang++ (`goto L; if (nullptr) { L: er(1); }`, `goto L; while (false) { L: er(1); }`, `goto L; switch (0) { case 1: L: er(1); }`,
`switch (nn) { if (nullptr) { case 3: er(1); } }`: error-attr-dead-if, -while, -switch, -switch-item, -case.cpp; a32a3ed's e/l03, l05).
Open, for a later branch (main's word, a32a3ed's reviews of 9679b7ae7f and 4ed9bd0550): a function with the error attribute declared
only, as it is mostly used, its dead call still written, so that the link fails loudly with it undefined where both compilers link
(the rows define it); and `switch ((unsigned)x) { case -1: case 4294967295u: ; }` is not seen as a duplicate case value, clang refusing
the IR then, so the program fails loudly. A constructor inherited through a virtual base, `struct V2 : virtual B2 { using B2::B2; }`,
is taken since cpp-inherit-virtual-1224 ([class.inhctor.init]/1 as CWG 2504 words it): the complete object's inheriting constructor,
CI1, constructs the virtual base by the inherited constructor with the arguments, and the base-object one, CI2, takes no argument
but the VTT (clang's CodeGenTypes::inheritingCtorHasParams; the mangled name keeps the parameters, `_ZN2V2CI22B2Ei`), so that a class
derived from V2 constructs B2 itself: by B2(args) again when it inherits V2's constructors (`struct D : V2 { using V2::V2; }`, D's
CI1 calling V2's CI2), by B2's default constructor or its own mem-initializer when its constructor calls V2's inherited one as a
base's (`E(int x) : V2(x)`: x dropped, passed beyond CI2's parameters as clang writes the call); test/cpp/selftest/silent/inherit-virtual
(main's probe, g++ 15.2's and clang++ 23's output and clang's definitions) and test/cpp/codegen/inherit-virtual, -2. A variadic
constructor so inherited, which clang's CodeGen does not compile, is refused by name ("a variadic constructor of B2 inherited
through a virtual base", inherit-virtual-va). An inheriting constructor hands a parameter of class type by value on to the base
constructor as the same object, no copy or move (clang's EmitDelegateCallArg; g++'s alike): `N n(K(7), 8)` of `struct N : B { using
B::B; }`, no virtual base, had printed `K(7) Km(207) B(207,8) ~K(207) ~K(7)` where both print `K(7) B(7,8) ~K(7)`, a silent wrong
output on main before (silent/inherit-virtual-byvalue: main's byvalue.cpp, the lines both compilers print alike). Where the two
compilers differ, named and not judged: a base's mem-initializer calling an inherited constructor whose arguments are dropped,
`E(int n) : V(K(n), n)` with `V : virtual B { using B::B; }`, has its arguments evaluated by clang++ (`B() K(5) ~K(5) E`) and not
by g++ (`B() E`); ours evaluates and drops them, as clang does (F's alike, `K(7) B(7,2) ~K(7) K(6) ~K(6) F` against g++'s `K(7)
B(7,2) ~K(7) F`). And an inheriting constructor whose parameters repeat a class, `B(K a, K b)` inherited by V, is mangled
`_ZN1VCI11BE1KS1_` by g++ and by ours (the base's name B a substitution candidate, abi/unqualified-name) and `_ZN1VCI11BE1KS0_` by
clang++, which does not count it: ours links with itself, not with clang's objects for that symbol. A virtual base's virtual base
(a58e's reading of c02d77a581): `struct V : virtual B { using B::B; }; struct W : virtual V { using V::V; }; W w(7);` constructs B
by B(7) and V by its CI2, the virtual base nearest the class whose constructor is inherited taken (`:inh-vb`), and every virtual
base between by its CI2 (`:mid`) -- B() had run, or, B without a default constructor, nothing, w.v unset; through a class
derived from W and in a double diamond alike (silent/inherit-virtual-vbvb, -vbvb-nodef, -two). Where B has no default constructor,
`struct Y : W { using W::W; }; Y y(8);` is g++'s `B(8)`, ours too; clang++ refuses it ("constructor inherited by 'Y' from base
class 'B' is implicitly deleted"). The base whose inheriting constructor is made, at each step down, is the one a
using-declaration of the class names (a58e's second reading of 41f4b08e29): `struct R : Q, W { using W::W; }` with Q and W both over
B had given Q the inheriting constructor and W its default one, Q() never run, where both compilers print `B(5) Q() r 5 3`; older
than the branch, without `virtual` too, `r -1 5 3` for `r 5 -1 3` (silent/inherit-virtual-named, -named-2, -named-plain,
-named-order, -named-paths: a58e's p1, p3, p5, p6 and m3, the lines both compilers print). Open, for cpp-diff-6 (a58e's reading, older than the branch and without `virtual` too): a
base constructor inherited through a class whose own constructor of the same parameters hides it one class further down
(`using B::B;` beside V(int), then `using V::V;`) is refused as ambiguous, the hiding ([namespace.udecl]/15) judged for the class
constructed alone (loud); `noexcept(V(1L))` of an inherited constructor is always true (silent); and V(1) is taken where another
base has no default constructor, which g++ and clang++ call deleted (silent). Of an explicit specialization, the attribute of an earlier declaration holds at its definition
(`template <> int g<int>(int) __attribute__((error(...)));`). A switch whose case labels share a value is refused by g++'s words,
"duplicate case value" or, the first label in source order that meets an earlier one a GNU range, "duplicate (or overlapping) case
value". `__builtin_add_overflow` and its
siblings over `__int128` operands or results, which g++ and clang take, are refused by name, a stated limit (operands and results
of 8 bytes at most: the check is i128-wide); a `bool` result, which g++ refuses and clang takes, is refused too, as is an enumeration's. The rows of
`test/cpp/selftest/silent-defaults.sh` link `silent/rt-stub.c`, whose `__cxa_throw` aborts: a throw, and a cleanup run as one
unwinds, is unjudged on that route (a9a3's c4-throw, g++'s and clang's `cleanup 4`, `caught 5`, `end`).

**Jumps and constexpr variables (cpp-goto-1224; `test/cpp/selftest/silent/jumps`, `jump-*`, `constexpr-*`, and `checker-right/` goto-*, against
g++ 15.2).** The code generator does not ask the checker, so it refuses by itself, by sema's `jump-refusals` on the analyzed body: a goto
or a case label past an initialized variable ([stmt.dcl]/3), into a try block or a handler ([except.pre]/2), a constexpr if's
substatement or a statement expression, and a goto to a label that is not there. All had been taken, `goto L; S s; L: ;` destroying an s
never constructed. An initialization is vacuous when there is none and the class has a trivial default constructor; its destructor need not be trivial
(CWG 2256, g++.dg's init/goto4.C; clang++ 23 refuses the jump, g++ 15.2 that past an array of such a class, as both compilers and
as is done here, `jump-dtor-array`): the object is destroyed at its scope's end (`jump-vacuous`); when the function returns that object
in place, the flag its destruction asks is made false on entry too, the jump passing the declaration's store (`jump-returned`, `jump-returned-case`). The
checker had its rule on the tree (diag.ae's `jumps`), which misses `S s;` and a range-for's variable: sema adds those, a template's specialization's at the label too. A
goto out of a statement expression in a variable's own initializer may pass that variable, as both compilers have it.
A constexpr variable whose initializer is not folded is evaluated once more for the reason (`constexpr-refusal`): refused when the
evaluation met an operation that surely makes it no constant, a throw, a division by zero, an overflow or a wide shift, a subscript out of
bounds, a call of a function the program wrote without constexpr, a run-time local's value; any other failure is the evaluator's own limit
and the variable is initialized at run time, as before. Open, silent in the code generator: a `static_assert` that fails, which it never
evaluates, and a label twice in the discarded branches of a template's constexpr if (g++ refuses, `E` in both branches).

**noreturn in cpp-dead-case-1224.** The code generator reads a standard `[[noreturn]]` as it reads GNU's noreturn: a direct call of
such a function ends its block with `unreachable`, as clang's EmitCall writes it, and ends a constant switch's case. A virtual call
does not, whichever the spelling, since its overrider may return: g++ 15.2 prints `40` and `43` for
`struct B { [[noreturn]] virtual void f(); }; struct C : B { void f() override { p(40); } };` called through a `B &` (clang++
23 does too for `[[noreturn]]`, and dies after 40 for GNU's attribute; `silent/dead-case-virtual-*`). The checker keeps its old
pattern, blind to the standard spelling, and it no longer matters there: g++ 15.2 refuses every function as the argument of a
parameter typed as a pointer to a non-returning function (a typedef declared with GNU's noreturn, template/pr34938-1.C's): a
specialization, GNU's noreturn, the standard one and a plain function alike, as `S<g>` of `template <fptr> struct S` and
through `bar<g>` and `&bar<g>`. template.ae's noret-check! refuses always where the argument is a function's name, plain or
with & (main's review of fd51800e90; it had taken GNU's spelling; clang++ 23 takes that one and refuses the others;
`test/cpp/selftest/noreturn/`). Still taken where g++ refuses: `S<(g)>`, a cast of the function, `S<0>`, a constexpr pointer to it
and a default argument that is one.
The first declaration is the one of the same scope, parameter types and
qualifiers, a member defined out of its class judged by the class's: g++'s error for `[[noreturn]] void S::m() {}` whose in-class
declaration has no `[[noreturn]]` ([dcl.attr.noreturn]/1) is given (cpp-small-1224). A function template first declared without it, and
a member's explicit specialization, are refused too, as clang++ and the standard have it; g++ 15.2 takes both. Not seen: a first
declaration by a friend declaration or a typedef, or with a parameter type spelled otherwise (`const int`, `int[3]`).

**An alignment's expression (cpp-alignas-1224).** The argument of alignas and of GNU's aligned is read by its text (a number, a type, the
names and operators the text's evaluator knows) and, where that fails, by the expression, which the parser keeps on the attribute's node
(`:_ae`): `alignas(sizeof 0)`, `alignas(sizeof x.l * 2)`, `alignas(8 * sizeof T())` in a template (`test/cpp/selftest/alignas/`,
`silent/alignas-expr`). The text's evaluator reads sizeof's operand in parentheses only, so the checker had dropped the member
(`cpp2a/bit-cast12.C`: "too many initializers") and the code generator refused it. An argument that surely is no constant (`alignas(x)` of a
variable, a call of a function that is not constexpr, a floating literal) is refused, "requested alignment is not an integer constant"; the
declaration had been dropped in silence.

**The code generator's judgements in the checker (cpp-checker-share-1224, cpp-checker-shared-1224, cpp-checker-cond-1224;
`test/cpp/selftest/checker-right/` and its `wrong/`).** Both analyses run on `arbace.cpp.sema`; many of its rules had stood behind
`(not (checking?))`, so that `repr-cpp check` refused right programs. A rule is shared where it is the language's, one by one, each with a
right program it had refused and a wrong neighbour that stays refused; never by answering `checking?` with no as a whole, which lets twelve of
the wrong programs through. Shared so: qualification conversions below the first level and composite pointer types, the constraints' order
between functions, members and conversion functions, deduction through a value's type and a function type's `noexcept(N)`, packs named inside
another expansion, a lambda's capture of a structured binding or a pack, access through using-declarations and a friend's signature, member
functions of volatile objects, traits and requirements over deleted members and abstract classes (the answer "no"), the conditional
operator's operands and the built-in operators' choice of a conversion function. New in the checker: a template parameter's name declared
again in its scope, [temp.local]/6. Since cpp-param-shadow-1224 that rule is one, `arbace.repr.cpp.sema/tparam-redeclarations`, the
checker's and the code generator's, which had generated such a program as if the parameter were another name (`template <class T> void
g() { int T; }`, a member template's header `template <class T>` inside `template <class T> struct A`): refused, "declaration of the
variable 'T' shadows template parameter 'T' of g (line 1)". It judges a function's or a lambda's parameter, a block's declaration (a
variable, a structured binding, a typedef or an alias, a class, an enumerator, a function, a namespace alias), a member of the class or
of a class nested in it (a using-declarator among them), local to it or defined outside it, and an inner template header's parameters
(a member template's, one defined outside its class, a friend's, a lambda's, a template template parameter's own list after an
enclosing parameter). It leaves alone, as [temp.local]/7 wants, a parameter a member of the class hides in a definition outside the
class (`template <class U> void A<U>::f() { int U; }` with a member U of A), and a friend's name (no name the scope binds). We refuse
only what both g++ 15.2 and clang++ 23 refuse (main's runs), so it also takes: a block's using-declarator (`using N::T;`, both take
it), a redeclaration in a class whose non-dependent base has a member or the name of the parameter's ([temp.local]/8 hides the
parameter there, the parser's `:_bhidden`; g++ takes `int T;` and `using B::T;` there, clang++ refuses them), an init-capture (`[T =
2]`, g++ refuses it, clang++ takes it), and a parameter inside another parameter's declarator. A type's entities in the parser's tree
(their template headers) are not walked: the checker had judged a non-type parameter seen through a member function's type
(`test/cpp/codegen/constexpr-function-table.cpp`). The rows: `test/cpp/selftest/silent/tparam-shadow-*.cpp` (refused by name) and
`tparam-ok-*.cpp` (run), `checker-right/tparam-*.cpp` and its `wrong/tparam-*.cpp`. Open, found there: the code generator's lookup
does not apply /7, a member of the class hiding the parameter in a member's definition outside the class (it takes the parameter:
`template <class U> void A<U>::f() { U u = 300; }` with `typedef int U;` in A prints 44 for `A<char>`; a member template's `template
<class B> template <class C> void A<B>::g(C)` with A's member class B prints "8 8" for clang++'s "3 8", g++ refusing it), silently
wrong code the checker takes as it must (`checker-right/tparam-hidden-ool*.cpp`); cpp-macro-heads-1225 replaces the header's scope, which
cures it there. The explanations of a refused call are compared by their words and place, never hashed: a node of theirs
may reach a scope that holds itself.

**Who names a private member in a substitution (cpp-checker-five-1224; `checker-right/partial-friend-*`, `silent/partial-friends`).** The innermost
substitution alone asks: a function template's signature by the friends that name the template, as a class's member by that class; a partial
specialization's arguments by the class template, its enclosing classes and the friend declarations that name it or its specialization
([class.friend]/2, [temp.friend]). A friend class grants its members alone, a friend template named by a qualified name that template alone; a variable the
arguments read asks for itself. One record serves the checker (`*cx-subst*`) and the code generator
(`*asker-fn*`), judged by `befriends?`. A friend class declaration completes no specialization it names ([temp.inst]/2).

**The checker's own checks and right programs (cpp-checker-own-1224; `test/cpp/selftest/checker-right/`, the rows b1- to b8-, and their
wrong neighbours in its `wrong/`, against g++ 15.2 and clang++).** A member defined outside a partial specialization ([temp.spec.partial.member]/1) is
that specialization's: the parser keeps each partial specialization by its arguments, their parameters by position, and its head's
constraints, and finds it again by the member's qualifier, so the member's body, its parameters and its redefinitions are judged in the
right class. A member of a partial specialization of a member template, `A<P>::M<Q *>::g`, is generated too
(`silent/partial-members`); of one whose arguments name the outer template's parameters, or of a template within it, it is refused by name.
Explicit specializations are told apart by their values' types and by names and addresses (`f<1>`, `f<1u>`, `f<&a>`, `f<&b>`). A
`decltype(f)` of a function declares a function to the redefinition and friend rules too; an object's class specialized only partially is
not incomplete; members differing in their requires-clauses do not conflict by their return types; a requires-expression in a template
assigns nothing; an empty case range holds no value; a word in a comment is no specifier.

**Function types by another road (cpp-decltype-function-1224).** A declarator whose type is a function type by another road than a
function declarator of its own declares a function ([dcl.fct]/16), as g++ and clang++ make it: `decltype(f) g;` of a function f
([dcl.type.decltype]/1.3), a typedef or an alias of a function type or of such a decltype (`F g;`, `using A = decltype(nf); A g;`),
an alias template's specialization (`id<int(int)> g;`), a member typedef of a class template's specialization (`rp<int(int)>::type g;`),
at namespace scope, in a namespace, at block scope, extern, as a member (`F f;`, `decltype(nf) h;`, `static F s;`), as a virtual member
(`virtual F q;`, `virtual decltype(nf) r;`, and `virtual F p = 0;`, the pure-specifier) and as a friend (`friend F fr;`,
`friend decltype(nf) fr2;`, a FriendDecl of the parser's, no member). Before, the parser saw through a typedef of a function type
alone, and a friend's or a decltype's declaration was a variable: `decltype(pf) u1;` one byte, called as a function, wrong code and
no refusal. The function's noexcept is its type's ([except.spec]/1): decltype's function's, and an alias's or a typedef's of such a
decltype (`using A = decltype(nf); A g;`). A parameter of such a type is a pointer ([dcl.fct]/5), as it was. One that acquires its
function type through a template argument is ill-formed ([temp.spec.general]/8) and refused by name, "declared with the function
type": `T m;` of `A<int(int)>`, a member typedef's `F m;` of `W<int(int)>`, a block's `T x;` of `f<int(int)>()`, a member class's
`T m;` of `O<int(int)>::I`, a local class's of `f<int(int)>()`, a variable template's `T vt;` of `vt<int(int)>`. The address of a
function template's specialization is taken, by a template-id that names one (`&g<false>`, `&h<int>`, `auto t = &h<long>;`,
[temp.arg.explicit]/4) or deduced from the target type (`int (*s)(int) = &h;`, [over.over]/2); before, "codegen: lvalue" and "call
of a non-function". `typeid(&S::m)` was cured before, by cpp-headers-3-1224's member pointers' type_info. A qualified declarator
of such a type redeclares its namespace's function (`decltype(nf) N::g;`, `F N::h;`, then defined), as g++ and clang++ take it
(main's run); a class's member so declared out of its class is no definition and is refused, "out-of-line declaration of a member
must be a definition" (`decltype(nf) S::g;`), as both refuse it ("must be a definition"). A declaration without an initializer
whose type is no function's is left to the variable's path as before, a placeholder for a deduced class type among them (`D d;`;
resolved first as a function's type, it had been "unknown type D" before the follow-up). The rows:
`test/cpp/selftest/silent/fn-type-*.cpp` and `fn-tmpl-addr.cpp`. Limits, by name: inside a template's specialization (a class
template's or a member class of one, a function template's or a local class in one, an explicit specialization too), a member's or
a block's declaration whose function type comes by decltype or by a member typedef the parser does not see through is refused so
even when it does not depend on a template parameter, which is well-formed (`template<class T> struct S { decltype(nf) h; };`,
which g++ and clang++ take, main's run); a header's such declaration is not taken as a function either, refused by the same name,
so dropped as a header's refused declaration is; the checker is unchanged. An explicit specialization's member so declared
(`template<> decltype(nf) S<int>::g;`, what `template<> int S<int>::g(int);` declares; g++ and clang++ take both, main's run), refused
before as a static data member's, "no static member g", is the member function's since cpp-headers-6-1224 (below). Built as
recommended, not ruled by the user.

**What the standard headers ask (cpp-headers-6-1224).** Main's census of real programs' headers (a58e's programs r01a, r02a, r02b,
r04a and r06a, and l1 and l2 of the limits census) found six loud refusals, and cpp-decltype-function-1224 named a seventh, (e).
Each is cured in the code generator, the checker unchanged, each with its row in `test/cpp/selftest/silent/` (`hdr6-*.cpp`,
`fn-type-espec-member.cpp`) whose output is g++ 15.2's and clang++ 23's, alike (main's runs): (a) `T (&&)[N]` and `const T (&)[N]`
deduce T and N from a braced list ([temp.deduct.call]/1, template.ae's P'[N] clause, the checker's before), so
`std::to_array({3, 1, 2})` and `f({3, 1, 2})` are called (before, "no viable function among 0 for 1 arguments"); (b) the aggregate
deduction candidate of a class whose last element is a base pack expansion, `template<class... T> struct ov : T... { using
T::operator()...; }` deduced from lambdas, std::visit's overload set ([over.match.class.deduct]/1.5 and /1.8 with P2082R1: the
trailing pack takes all the remaining items; before, "no viable constructor or deduction guide"); (c) a conversion function's
implicit object parameter takes the object's volatile as it takes its const ([over.match.funcs]/4, [over.ics.rank]/3.2.6), so
<atomic>'s `operator int() const` is chosen before `operator int() const volatile` for an object that is not volatile, and the
volatile one alone for a volatile object (before, an ambiguous conversion); (d) <cmath>'s `__builtin_NAME` of double, float (f) and
long double (l) calls the C library's NAME, as clang calls them under -fmath-errno, for acos to tgamma, atan2 to remainder, fma,
ldexp, scalbn, scalbln, ilogb, lrint, lround, llrint, llround, modf, remquo and nexttoward (before, "unknown name
__builtin_sqrt"); (e) the explicit specialization above; (f) an object called through its conversion to a pointer or a reference
to function, or a reference to a pointer to function: the surrogate call functions ([over.call.object]/2-3), the one the
arguments' conversions make best called through the conversion's result (before, "no operator()"); (g) init-capture packs,
`[...u = e]` and `[&...u = e]` ([expr.prim.lambda.capture]/17): an init-capture for each element of the expansion, and the name a
pack of those members, which the body's expansions, folds and sizeof... take (before, "a variable the lambda does not capture").
Limits, by name: (b) not when an element before the pack is an array or an aggregate ("a guide not deduced by the slice"), an item
is a braced list ("no viable constructor or deduction guide") or designated, or the pack is not the last element, as before; (d)
not the type-generic builtins (isnormal), GCC's powi, nor the _Float128 and _Float16 forms of <cmath>'s other overloads ("unknown
name", as before); (f) an operator() that is viable is called as before, though a surrogate call function whose arguments convert
better makes the two ambiguous ([over.match.best]: the surrogate's object converts by a conversion function, never better than
the member's): clang++ 23 refuses l1's `m(3)` of `operator F()` beside `operator()(long)` as ambiguous, where g++ 15.2 and ours call
the member; a conversion function template gives no surrogate, and a braced or pack-expanded argument is refused, "no operator()",
as before; (g) the parenthesized and braced init-capture packs (`...u(e)`, `...u{e}`) are refused, "capture of ...u(e)", and a
nested lambda that names an init-capture pack, "an init-capture pack named in a nested lambda" (a plain init-capture named there
crashes the code generator, a path this branch leaves as it was). Built as recommended, not ruled by the user.

**a58e's reading of cpp-headers-6-1224.** Two silent faults in what had been refused before, cured with a row each
(`hdr6-array-temp-dtor`, `hdr6-surrogate-const`), and the loud refusals the reading named, cured in the code generator, the checker
unchanged, each row a58e's program or its lines, its output g++ 15.2's and clang++ 23's, alike (main's runs, 2026-12-24): (h) an
array temporary from a braced list has its elements destroyed, last to first, where its lifetime ends ([class.temporary]/4 and /6):
bound to a parameter `T (&&)[N]` or `const T (&)[N]` at the end of the full-expression, lifetime-extended by a reference variable at
its scope's end (by a static one at exit), in a conditional's arm under its flag, and on the exception path once complete (a later
element's constructor that throws destroys those before it, as before); before, never destroyed, so `std::to_array({std::string(...),
...})` leaked; (i) a surrogate call function's implicit object parameter takes the object's own const and volatile (they had been
dropped before they were read: `const C cc; cc(1)` called a non-const conversion's function) and its value category, a ref-qualified
`operator F() &` an lvalue's and `operator F() &&` a prvalue's (before, ambiguous); (j) a braced list deduces `T (&&)[N]` when T was
given explicitly, its elements converted to it, `f<long>({1, 2})` ([temp.arg.explicit]/7), and a nested list both bounds of
`T (&&)[N][M]` (before, "no viable function"); (k) a class operand of a built-in operator with several conversion functions takes
those whose implicit object parameter binds the object, `*vj` of a volatile J (before, "a class operand with 2 conversion
functions"); (l) a reference bound to a conversion function's result ranks the implicit object parameters' whole binding, volatile
too, [over.ics.rank]/3.2.6 (before, an ambiguous conversion); (m) an array new's bound of class type converts by its conversion
function to size_t, [expr.new]/8 (before, "conversion from" the class). Limits, by name: an array's braced functional cast,
`A{Cc(), Cc()}` of `using A = Cc[2]`, is refused, "a braced functional cast of a scalar type with 2 elements", as before; the
exception path of (h) is read in the IR, the silent rows' runtime stubbing exceptions (its program, main's run of
hdr6-array-temp-throw, gives 3002, 3001 and 3002 by both compilers). Built as recommended, not ruled by the user.

**What the standard headers ask, continued (cpp-headers-7-1224).** Main's census of real programs' headers again (u04's
atomic<struct>, u06's <cmath> of mixed types) and two loud refusals cpp-headers-6-1224 named as its limits, cured in the
code generator, the checker unchanged; each row's output g++ 15.2's and clang++ 23's, alike (main's runs, 2026-12-24)
but where its header says otherwise: (a) an enclosing lambda's init-capture named in a nested lambda is an entity of the
enclosing call operator's body ([expr.prim.lambda.capture]/6), captured by the nested lambda as that body's variables are,
by its default or explicitly, `[x]` and `[&x]`, its initializer the enclosing closure's member; in an unevaluated operand
no capture (`hdr7-nested-init-capture`, with `hdr7-nested-move` a control; before, the member's index taken in the nested
closure's fields, a crash); (b) an init-capture pack named there, `[...u = t] { return [&] { return (u + ...); }(); }`, the
same for each element, by the default, `[u...]` and `[&u...]`, in a lambda inside the pack's own expansion, and in sizeof
and sizeof... alone with no capture (`hdr7-nested-pack`, clang++'s output: g++ 15.2 refuses the lambda inside the expansion,
"parameter packs not expanded", its own gap; before, "an init-capture pack named in a nested lambda"); (c) GNU's generic
`__atomic_load`, `__atomic_store`, `__atomic_exchange` and `__atomic_compare_exchange` of a class, std::atomic<S>'s, of 1, 2,
4 and 8 bytes, inline as g++ makes them: the `_N` built-in of the object's size, its representation moved and compared whole,
padding too (`hdr7-atomic-class`; before, "__atomic_load of" the class); (d) a fold expression in a dependent decltype of a
function template's signature, Itanium 5.1.6's `fl`, `fr`, `fL` and `fR`, a function parameter pack `fp_` (in a parameter's
own type `fL0p_`, the parameter one level out), a type pack's constructions and casts, and an alias template's fold over its
own pack: of `Pt<T, U>` expanded ([temp.variadic]/11), `pl E1 E2`, of `Pt<T...>` kept; with it a function parameter pack's
expansion in a decltype, `decltype(s(t...))`, is the dependent decltype `cl 1s sp fp_`, and a function parameter pack named in
one is `fp_`, `Dtfp_E` of `decltype(x)` in a fold of a requires-clause (before, the pattern's type was mangled, and the pack
as an unresolved name, `2as` and `1x`: the codegen samples pack-trailing-return and lambda-constraint, their forms' digests
recorded again, those names alone changed) (`hdr7-fold-*`, NAME.names the program's mangled names, both compilers' alike,
which silent-defaults.sh now compares; before, "a dependent decltype's a CXXFoldExpr"). Limits, by name: an atomic of a class
of another size is libatomic's call (`__atomic_load_16`, or the generic `__atomic_exchange` by size), which the link has not
(`hdr7-atomic-class-16`, `hdr7-atomic-class-odd`); an alias template's pack bound to a type and an expansion, `Pt<T, U...>`,
"a fold over an alias template's pack beside another pack" (`hdr7-fold-alias-mixed`). The
checker's reading of the nested lambdas is as before. Built as recommended, not ruled by the user.

**a58e's reading of cpp-headers-7-1224.** Its NOT YET and cpp-headers-6-1224's last loud refusals, cured in the code generator,
the checker unchanged, each row a58e's program or main's, its output (and NAME.names its names) g++ 15.2's and clang++ 23's,
alike (main's runs, 2026-12-24) but where its header says otherwise: (e) an alias template's decltype met in a function
template's signature (template.ae's sym-sig, `*sig-decltype*`) is dependent as the function type's own, and in either a
decltype whose operand's subexpressions have dependent types though its own does not, `(T() && T())` (instantiation-dependent,
[temp.dep.expr]): Itanium's DT when its expression mangles, `An<T...>` of `decltype((T() && ...))` DTfraacvT__EE, `An<T,
T>` DTaacvT__EcvS0__EE, one that does not keeping the analysis' type as before (`hdr7-alias-fold`, and `hdr7-fold-shapes`
a58e's two units fo.h and fo1.cpp as one; before, the analysis' type, the pack's expansion and bool); (f) a requires-clause's
sizeof... of a pack and its binary fold in the function's name, Itanium's sZ of a function or a template parameter (the latter
as clang's mangleTemplateParameter writes it, no substitution candidate) and fR of the pack on the left, fL on the right
(`hdr7-requires-sizeof`, `hdr7-requires-fold`, clang++'s names: g++ 15.2 spells a function parameter there fL0p_ and defines
the old name beside each; before, the clause was left out of the name, so the codegen sample lambda-constraint's p1 and p3,
its digest recorded again); (g) an init-capture named in a decltype inside its own lambda is its declared type, the closure's
member's, `[&r = y0]`'s int&, and `static_cast<decltype(u)>(u)` of a pack's element the same (`hdr7-init-capture-decltype`,
`hdr7-init-capture-packs` a58e's u2 to u7, v2 and v3; before, its operand's "* of a non-pointer" left the decltype dependent,
a refused conversion); (h) an array's braced functional cast, `AS{S(3), S(4)}` of `typedef S AS[2]` and `A{1, 2, 3}` of `using
A = int[]`, its bound the list's count ([expr.type.conv]/2), and GNU's compound literal of an array, `(S[]){S(1), S(2)}`,
are a temporary array (GCC's manual: in C++ a compound literal is a temporary), its elements destroyed last to first where
its lifetime ends, discarded, bound to a const reference directly ([dcl.init.ref]/5.3.1, an identity in overload resolution)
and converted to a pointer (`hdr7-array-cast`, `hdr7-complit-bound`, `hdr7-complit-pointer`; before, "a braced functional cast
of a scalar type with 2 elements", cpp-headers-6-1224's limit, and "expression CompoundLiteralExpr"); and a row of what was
right already, a nested list of such a class deducing `T (&&)[N][M]` (`hdr7-nested-list-deduce`). Limits, by name: an array's
cast of an omitted bound whose braces are elided, "an array's braced functional cast of an omitted bound, its braces elided";
`decltype((y))` of an init-capture is the member's non-const lvalue, which clang++ makes const in a lambda not mutable (no row);
a closure's own names (`$_N`) keep their template arguments' type-constraints and requires-clauses (`Tk5Small`, `Q...`), which
clang++ leaves out: internal, no link depends on them. Built as recommended, not ruled by the user.

**a58e's second reading of cpp-headers-7-1224.** Its silent fault, cured in the code generator, the checker unchanged: (i) an
array prvalue keeps its elements' qualifiers ([expr.type]/2 adjusts a prvalue of a non-class, non-array type alone), so (h)'s
temporary array of const elements, `CI3{1, 2, 3}` of `using CI3 = const int[3]` and `(const int[3]){1, 2, 3}`, is not
reference-compatible with `int (&&)[3]` ([dcl.init.ref]/4): no conversion to such a parameter, `o(const int (&)[3])` called
over `o(int (&&)[3])` (`hdr7-array-const-rvalue`, the third line of a58e's q1, both compilers' "3 3"; before, "4 4"), a sole
`o(int (&&)[3])` no viable function (`hdr7-array-const-rvalue-sole`, refused by name), and `int (&&r)[3] = CI3{1, 2, 3};` no
binding, "an array from an expression" (`hdr7-array-const-rvalue-bind`), those two the standard's reading, the compilers not
yet run on them. Limits, by name, older than the branch: a fold over `sizeof(T)` in an alias template's argument, `K<(sizeof(T)
+ ...)>` in a parameter's type, is mangled `1KIXstDpT_EE` where both compilers write `1KIXfrplstT_EE` (two units naming it do
not link); a member template's `requires (sizeof(A) == 4)` of its class's parameter A names A S2_, the compilers' T_; refused:
`sizeof...(T) == 2` in an alias template's argument, "no viable function among 0", `H h{I3{1, 2, 3}, 4}` of a member `const I3
&r`, "conversion from" the pointer "to" the array, and `[x = x * 2](auto t) -> decltype(x + t)`, "a dependent decltype's
variable x". Built as recommended, not ruled by the user.

**Enumerations over bool** (cpp-enum-bool-1224). A value cast to `enum E : bool` is first converted to bool ([expr.static.cast]/10, CWG 2338): `(E)2` and
`(E)256` are true, as clang++ 23.1.5 has them. g++ 15.2 keeps the low bit, and the code generator had done so too, while its constant evaluation said 1. A floating
value is truncated, as in both compilers: `(E)0.5` is false, and from 2 on no constant. The checker refuses for every enumeration what both compilers refuse and it
took in silence: a cast from a pointer or `nullptr`, `op=` and `++` or `--` without an operator of the program's; and `enum E : bool { A = 2 }`. Rows:
`test/cpp/selftest/silent/enum-bool.cpp`, `test/cpp/selftest/enum-bool/` (by `enum-bool-diag.sh`).
Constants read from the text (cpp-enum-bool-2-1224): a template argument, an array bound, an alignment, a bit-field's width and an enumerator's value convert so too:
`Q<(E)4>` is `Q<T1>`, `int a[(E)3 + 1]` has two elements (four before). An enumerator's value where the underlying type is fixed, or a scoped enumeration's int, is a
converted constant expression of it: the checker refuses a floating one (`enum A : bool { h = 1.0 }`) and `nullptr`, as both compilers do. Rows: `silent/enum-bool-consts.cpp`, `enum-bool/e03-fixed.C`. An array designator whose index is no integer literal (`int d[4] = {[k] = 3}`, GNU's) had put its element
where it is written; the code generator refuses it by name (`silent/array-desig-index.cpp`).

**Converted constant expressions** (cpp-narrow-targs-1224), [expr.const]/12. The checker has one rule for them, sema's `cce-fault`, asked of the analyzed expression at
every place that needs one: a template argument, written, defaulted or an explicit specialization's or instantiation's, of the parameter's type; an array bound, a member's,
a parameter's and a dependent one too, of `std::size_t`; a case label, of the condition's promoted type; `noexcept(...)`, `explicit(...)`, a static assertion's and an
`if constexpr`'s condition, of `bool`, contextually, the last two free to narrow; an enumerator, of its fixed type; and, where the standard asks an integral constant
expression, a bit-field's width, `alignas` and an enumerator with no fixed type. It refuses a floating value, a pointer, `nullptr`, a scoped enumeration's value, an
integer for an enumeration, an integer whose value the type does not hold (`Z<2>` of a `bool`), a cast whose value its type does not hold (`Q<(E)2.5>`), and a class with
no conversion function to the type or with two that no rule tells apart; it takes a class with one, `enum A : bool { h = C() }` and `new int[C{}]` too, refused before. In a
substitution it is a failure of the deduction. What it cannot type, a dependent expression or an incomplete class, it leaves alone.
Where the two compilers differ: an argument that names a template's parameter and narrows to `bool` is taken, as g++ 15.2 does (`template<int n> struct R { Z<n> z; }; R<2> r;`;
clang++ 23.1.5 refuses it), and `noexcept(nullptr)` and `explicit(nullptr)`, g++'s too; an enumerator over `bool` of a pointer's value, and a scoped enumeration's value as
a new-expression's bound, are refused, as clang++ does and the standard asks; a bit-field's width of class type is taken, clang++'s; and `new int[C{}]` of a class whose
one conversion function gives a floating value. An explicit specialization of a function template whose argument does not convert matches no template, as g++ says it; its
last parameter pack takes the arguments that are left, extended by the deduced ones ([temp.arg.explicit]/9): `template <> int f<3>()` of `template <int... N>` had been left
out in silence, the primary called, and `f<1, 2>` had stopped both routes (`silent/spec-packs.cpp`). Limits: a non-dependent
argument in a template never instantiated (`template <class T> struct A { Z<2.5> m; };`, both compilers refuse it at the definition) is taken; the code generator refuses by
name a constant of class type as a template argument, an array's bound or a case label (`Z<C{}>`, "not a constant"). Rows: `test/cpp/selftest/narrow-targs/`
(`t01-refused.C`, the 153 lines both compilers refuse, `t02-taken.C`, by `narrow-targs-diag.sh`) and `silent/class-constants.cpp`.

**An explicit specialization's identity** (cpp-spec-key-1224), [temp.over.link], [temp.expl.spec]. It is its template with its arguments (sema's `*specializing*`), not its type: it
redeclares neither another specialization nor an ordinary function of its type, in either route, and name lookup finds the template, never it. Declared by a qualified name,
`template <> int S::n<bool>() {...}` had taken the place of `S::n<int>`, in silence, and stood among the class's ordinary members, which `s.n(1)` preferred. The template is the one with
its cv- and ref-qualifiers (`int c() const;` beside `int c();`); a constructor's, a conversion function's and a namespace's by a qualified name (`template <> int N::f<int>()`) are
taken by the code generator too, refused or misread before; an argument's type may name the parameters before it (`template <class T, T V>`). The same one defined twice is refused by the
checker ("redefinition"); the code generator, as elsewhere, does not look for it. Rows: `silent/spec-keys.cpp`, which the checker takes too, and `narrow-targs/t03-spec-twice.C`.

**`-ftrapv`** (ftrapv-1224, the user's decision of 2026-12-24; a named limit before it; doc/c/SPEC.md §13.2 has the rule and what stays apart from gcc). The code
generator ends the program by `abort` (134) where a signed `+`, `-`, `*` or unary `-` of the program overflows, as g++'s code does, never in its own arithmetic
(`arith!`, `trapv!`); of `-ftrapv`, `-fwrapv` and `-fno-strict-overflow` the last given wins (`cppi_opts`). A GNU complex integer's arithmetic is refused, with the option
or without. A program that our generator refuses and clang takes ends as clang's code ends, at a trap, not an abort. Rows: `bin/cppi ftrapv` (test/cpp/ftrapv).

## 16. Coverage

The language, clause by clause (ISO/IEC 14882:2024 clause 5 to 15 and annex A), against the forms; "form" means §6-§9 of
this spec, "fact" §12, "layer" §10, "dropped" a derived property:

| clause | content | covered by |
|---|---|---|
| 5 | lexical conventions: tokens, alternative tokens, raw strings, literals, UDLs | §9.1, CX2's lexer; `:full` keeps spelling |
| 6 | basics: declarations and scopes, linkage, ODR, lifetime, types | §4-§6; lifetime and ODR are derived |
| 7 | expressions: every operator, new/delete, casts, lambdas, fold, requires, coroutines | §9 |
| 8 | statements: if constexpr, range-for, init-statements, try, coroutine statements | §9.6, §9.7 |
| 9 | declarations: specifiers, enums, namespaces, using, linkage, attributes, structured bindings, `asm` | §5, §6, §4.5 |
| 10 | modules | §15 (read and print) |
| 11 | classes: members, bases, virtual, special members, unions, bit-fields, nested | §7 |
| 12 | overloading: operator functions, user-defined literals, conversions | §6.3 (the resolution is the oracle's) |
| 13 | templates: all kinds, deduction guides, concepts, constraints, specializations, variadics | §8 |
| 14 | exception handling: try, throw, noexcept, function-try-block | §9.6, §6.2 |
| 15 | preprocessing directives | §10 |
| annex A | the grammar | the converter's table (§12.2) is closed against the g++.dg compile corpus (CX4) |

The syntax productions are the table of clang's AST kinds (§12.2) and not a separate list: unlike C's 15.1, no
cc-style production list exists (no native parser, CP3 (a)); the ambiguities that a native parser would need a
name-kind table for are the oracle's (survey §4.4).

### 16.1 Reserved heads

The heads of C++ forms in C++ context, a list the printer and a consumer need (C's reserved heads, C's §15.4, hold):
`cpp/file cpp/namespace cpp/namespace-alias cpp/using cpp/using-namespace cpp/using-enum cpp/alias cpp/linkage cpp/struct cpp/class
cpp/union cpp/enum cpp/enum-class cpp/enum-struct cpp/ctor cpp/dtor access cpp/friend cpp/template cpp/instantiate
cpp/deduction-guide cpp/concept cpp/requires cpp/simple cpp/type-req cpp/compound cpp/nested cpp/construct cpp/brace cpp/paren cpp/new
cpp/new-array cpp/delete cpp/delete-array cpp/static-cast cpp/const-cast cpp/reinterpret-cast cpp/dynamic-cast cpp/lambda cpp/try cpp/catch
cpp/function-try cpp/for-each cpp/if-consteval cpp/decl cpp/structured cpp/fold cpp/udl cpp/scope cpp/global cpp/member-call cpp/dtor-call
cpp/module cpp/module-private cpp/import cpp/export cpp/defaulted cpp/deleted operator <> & && member-ptr typeid typeid-type noexcept
sizeof... pack-expand co-await co-yield co-return throw decltype decltype-auto constrained typename expr template`.

## 17. Worked examples

Each C++ text below was compiled by g++ 15.2 and clang 23.1.4 where it is a whole program (§2, §17.5-§17.7) or taken from
go-whim's whim++ at `80c49bf5` (`/root/go-whim/wpp/src`, §17.1-§17.4); every forms block of this spec was read by Arbace's reader
on stage 0 (`target/seed/amd64/arbace`, `bin/repr-cpp spec-check`).

### 17.1 A class with virtual functions (whim++'s `host.hpp`)

```cpp
namespace whimpp {
struct WinSize
{
    int rows;
    int cols;
};
class Host
{
public:
    virtual ~Host() = default;
    virtual void init(std::function<void(int)> deathtrap) = 0;
    virtual std::optional<WinSize> win_size() = 0;
};
}
```

```clojure
(cpp/namespace whimpp
  (cpp/struct WinSize [] (c/var ^int rows) (c/var ^int cols))
  (cpp/class Host []
    (access :public)
    ^:virtual (cpp/dtor Host (cpp/defaulted))
    (c/declare ^:virtual ^:pure init ^void [^{:tag (<> std/function (fn [int] void))} deathtrap])
    (c/declare ^:virtual ^:pure win_size ^{:tag (<> std/optional WinSize)} [])))
```

The class has a vtable pointer (a fact `:layout`, §14.2), an implicit copy constructor that `~Host() = default` suppresses
the move of (`:def-data`); none of it is a form.

### 17.2 Exceptions and a member function (whim++'s `host.cpp`)

```cpp
void Editor::host_exit(int r)
{
    throw HostExit{r};
}

void *Editor::host_alloc(usize n)
{
    constexpr std::size_t align = alignof(std::max_align_t);
    const std::size_t want = (n + (align - 1)) & ~(align - 1);
    const std::size_t used = glue_->used.fetch_add(want, std::memory_order_relaxed);
    return glue_->arena.get() + used;
}
```

```clojure
(c/defn Editor/host_exit ^void [^int r]
  (throw (cpp/brace HostExit r)))

(c/defn Editor/host_alloc ^{:tag (* void)} [^usize n]
  (let [^:constexpr ^std/size_t align (alignof-type std/max_align_t)
        ^{:tag (const std/size_t)} want (bit-and (+ n (- align 1)) (bit-not (- align 1)))
        ^{:tag (const std/size_t)} used ((.-fetch_add (-> glue_ used)) want std/memory_order_relaxed)]
    (return (+ ((.-get (-> glue_ arena))) used))))
```

`throw HostExit{r}` is a `throw` of a braced construction; the unwinding to `run` is the oracle's landing pads (survey §5.4).
`glue_->used` is `(-> glue_ used)`; `.fetch_add(...)` is a call of a member access whose object is that expression; the
`std::atomic<std::size_t>` type of `used` is a fact. The out-of-class definition's name is the qualified symbol `Editor/host_alloc`.

### 17.3 Named casts and the C subset (whim++'s `editor.cpp`)

```cpp
bool Editor::ascii_isupper(int c)
{
    return static_cast<unsigned>(c) - 'A' < 26;
}
```

```clojure
(c/defn Editor/ascii_isupper ^bool [^int c]
  (return (< (- (cpp/static-cast unsigned c) \A) 26)))
```

whim++ has 5,719 named casts: the converter's commonest C++ form. The comparison is `<` on `unsigned`; `'A'` is `\A`, an
`int` constant in C and a `char` one in C++ (a fact on the literal: C++ differs from C here, and `sizeof('A')` is 1).

### 17.4 Scoped enumerations and pointers to members (whim++'s `editor.hpp`)

```cpp
enum class SpecialKey : int
{
    KS_NAME = 0,
    KS_CE,
    KS_AL
};
using opt_did_set_cb_T = char *(Editor::*)([[maybe_unused]] optset_T *args);
// in a struct:  char_u *(Editor::*ea_getline)(int, int, getline_opt_T);
```

```clojure
^{:cpp/underlying int} (cpp/enum-class SpecialKey [(KS_NAME 0) KS_CE KS_AL])

(cpp/alias opt_did_set_cb_T
  (member-ptr Editor (fn [^{:tag (* optset_T) :c/attrs [maybe_unused]} args] (* char))))

(c/var ^{:tag (member-ptr Editor (fn [int int getline_opt_T] (* char_u)))} ea_getline)
```

### 17.5 The most vexing parse (survey P6)

```cpp
struct T{}; struct U{ U(T){} };
int main(){ U u(T()); }
```

clang reads `u` as a function declaration of type `U (T (*)())` (warning `-Wvexing-parse`), as the standard says: the forms

```clojure
(cpp/struct T [])
(cpp/struct U [] (cpp/ctor U [T] []))
(c/defn main ^int []
  (let [(c/declare u ^U [(* (fn [] T))])]))
```

and `U u((T()));` is a variable with a parenthesised construction, `(c/var ^U u (cpp/paren (cpp/construct T)))`. The
oracle decides; a native parser would need the rule of §4.4 of the survey. Parenthesising the argument is how the program
means the other reading, and the forms differ by structure, not by a flag.

### 17.6 Record layouts as facts (survey P5)

```cpp
struct B { int b; virtual void f(); };
struct D : B { char c; double d; void f() override; };
struct F { unsigned a:3; unsigned b:5; char c; };
```

```clojure
(cpp/struct B [] (c/var ^int b) (c/declare ^:virtual f ^void []))
(cpp/struct D [B] (c/var ^char c) (c/var ^double d) (c/declare ^:override f ^void []))
(cpp/struct F [] (c/var ^{:tag unsigned :c/bits 3} a) (c/var ^{:tag unsigned :c/bits 5} b) (c/var ^char c))
```

and the facts file (`a.facts.ae`, §12.1; the paths are item indices):

```clojure
{[0] {:layout {:size 16 :dsize 12 :align 8 :nvsize 12 :nvalign 8 :vptr 0
               :fields [{:name b :offset 8}]
               :llvm "%struct.B = type <{ ptr, i32, [4 x i8] }>"}}
 [1] {:layout {:size 24 :dsize 24 :align 8 :nvsize 24 :nvalign 8
               :bases [{:type B :offset 0 :primary true}]
               :fields [{:name c :offset 12} {:name d :offset 16}]
               :llvm "%struct.D = type { %struct.B.base, i8, double }"}}
 [2] {:layout {:size 4 :dsize 4 :align 4
               :fields [{:name a :offset 0 :bits [0 2]} {:name b :offset 0 :bits [3 7]} {:name c :offset 1}]
               :llvm "%struct.F = type { i8, i8, [2 x i8] }"}}}
```

The layouts exist only when the unit's code uses the records (`D gd; F gf;` made them used in the probe, §14.2).

### 17.7 A suspending coroutine (survey P8)

```cpp
#include <coroutine>
struct Gen { struct promise_type { int v;
  Gen get_return_object(){ return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
  std::suspend_always initial_suspend(){return {};} std::suspend_always final_suspend() noexcept{return {};}
  std::suspend_always yield_value(int x){ v=x; return {}; } void return_void(){} void unhandled_exception(){} };
  std::coroutine_handle<promise_type> h; };
Gen count(int n){ for(int i=0;i<n;i++) co_yield i; }
int main(){ Gen g=count(3); int s=0; while(!g.h.done()){ g.h.resume(); if(!g.h.done()) s+=g.h.promise().v; } g.h.destroy(); return s; }
```

(g++ and clang both exit with status 3.)

```clojure
(cpp/struct Gen []
  (cpp/struct promise_type []
    (c/var ^int v)
    (c/defn get_return_object ^Gen []
      (return (cpp/brace Gen ((cpp/scope (<> std/coroutine_handle promise_type) from_promise) @this))))
    (c/defn initial_suspend ^std/suspend_always [] (return (cpp/brace)))
    (c/defn ^:noexcept final_suspend ^std/suspend_always [] (return (cpp/brace)))
    (c/defn yield_value ^std/suspend_always [^int x] (set! v x) (return (cpp/brace)))
    (c/defn return_void ^void [])
    (c/defn unhandled_exception ^void []))
  (c/var ^{:tag (<> std/coroutine_handle promise_type)} h))

(c/defn count ^Gen [^int n]
  (for [^int i 0] (< i n) (inc! i) (co-yield i)))

(c/defn main ^int []
  (let [^Gen g (count 3)
        ^int s 0]
    (while (not ((.-done (.-h g))))
      ((.-resume (.-h g)))
      (when (not ((.-done (.-h g))))
        (set! s + (.-v ((.-promise (.-h g)))))))
    ((.-destroy (.-h g)))
    (return s)))
```

`count` has no `co_return` and no `co_await`: `co_yield` makes it a coroutine; `return {}` is `(return (cpp/brace))`. In the IR it is the
ramp function `@_Z5counti` and the `.resume`, `.destroy`, `.cleanup` functions (§14.3).

## 18. Changes to the survey's sketch, open questions

### 18.1 Changes to the survey's §3

- **Qualified names** are single symbols with `/` (`a/b/c`), not `(cpp/scope ...)` lists: the Clojure reader refuses `::` inside a
  symbol, and one symbol keeps the forms short (principle 4).
- **Heads**: the survey named `cpp/class`, `cpp/using`, `cpp/static-cast`, `cpp/new`, `cpp/lambda`, `cpp/try`, `cpp/concept`,
  `cpp/requires`, `cpp/module`, `cpp/import`, `cpp/co-await`. This spec keeps all but `cpp/co-await`: `co_await`, `co_yield` and
  `co_return` are `co-await`, `co-yield`, `co-return` without a family prefix (they are statements and operators as `return`,
  `throw`, `sizeof` are), and `cpp/struct`, `cpp/union` and `cpp/enum-class` are added (survey §3.1 named one class head).
- **Facts**: the survey wrote them "as metadata or in a table"; the spec chooses a table beside the unit (CP21) because a literal
  cannot carry metadata.
- **Instances**: the survey's `:cpp/instances` is kept, in the template form's metadata (§8.5).
- **`nullptr`** is `nil` (C's rule), **`bool`** the symbol `bool` (C's `_Bool` is not used in C++).

### 18.2 Open questions

The questions this milestone raises are the survey's proposals CP20 and on ("As built: CX1"): layouts' source (CP20), the
facts' storage (CP21), the spelling of qualified names (CP22), the compiler whose predefined macros and search list the
preprocessor takes (CP23), the helper's output format (CP24), the libTooling packages (CP25), header units' forms (CP26),
`cpp` as a user's namespace (CP28), and the set of standards (CP27).

### 18.3 As built: CX4's encoding (2026-10-30)

The converter of CX4 (`arbace.repr.cpp.convert`, survey "As built: CX3, CX4") writes the forms above with these
departures and additions, each a proposal of the survey (CP40 and on) until the user decides:

- **A braced list without a type** in an expression (`return {1, 2};`, `f({1})`, `x = {}`) is `(cpp/init-list e*)`;
  `(cpp/brace T e*)` is always the typed `T{e*}`; in an initializer's place (`c/var`, `cpp/new`, a member initializer)
  `(cpp/brace e*)` is the declaration's own braces, `^:cpp/copy` for `= {...}` (§9.4 wrote both as `cpp/brace`, which a
  printer cannot tell apart: a type symbol and an expression symbol look the same). CP40.
- **Text forms.** A node the converter has no form for, or whose first or last token comes from a macro expansion, is
  `(cpp/text "...")`: the source text of its extent, a macro invocation with its argument list as written (§9.4 of the C
  forms recovers invocations the same way; here the unit is the outermost node whose boundary touches an expansion).
  As a statement or a declaration the text holds its `;`; an expression statement of a text is `(c/expr (cpp/text ...))`.
  The converter counts them by kind; a unit with none is fully structured. CP41.
- **Constructor and destructor declarations** (no body) are `^:cpp/declare (cpp/ctor S [params])` and
  `^:cpp/declare (cpp/dtor S)`; without the flag `(cpp/dtor S)` is `~S() {}` (§7.2). CP42.
- **Elaborated type specifiers** are `(cpp/elaborated struct S)` in a type position (clang prints `struct S` where the source
  wrote it; N9 is kept, not normalized, so that the oracle's types of the print equal the original's). CP43.
- **Attributes** are kept as their texts by syntax, in the name's metadata: `:cpp/attrs ["nodiscard" "gnu::cold"]`
  (`[[...]]`), `:c/gnu-attrs ["noinline"]` (`__attribute__((...))`), `:cpp/alignas ["alignas(16)"]`; on a statement
  `:cpp/attrs` on its form (`[[fallthrough]];`); `override` and `final` are `^:override`, `^:final`. Printed before the
  declaration (§5.6 of the C forms places them; CP44).
  **As built (CP44 (b))**, the attribute encoding: each attribute is `name`, `ns/name` (`gnu::cold` is `gnu/cold`) or `[name arg*]`
  for one with arguments (an argument: an integer, an identifier, a plain string, else `(cpp/text "...")`; `[name]` for `name()`), in
  the vectors `:cpp/attrs` (`[[...]]`) and `:c/gnu-attrs` (`__attribute__((...))`); `alignas(N)` is `:cpp/alignas N` (integers) and
  its text otherwise; what is none of these is `(cpp/text "...")`. Inherited and implicit attributes are the oracle's.
- **User-defined literals** are `(cpp/udl "LITERAL" "SUFFIX")`, the literal part's spelling and the suffix (§9.4's value
  form waits for the literal operator's fact). **Literals** otherwise follow the C forms: an `int` is a number, another
  integer type `(lit unsigned 3)`, `(lit long 3)`; a `char` a character or `(lit char 200)`, the others `(lit wchar_t 65)`,
  `(lit char16_t 65)`; a string a string, a narrow one with bytes that are not UTF-8 `(byte-string [...])`, a prefixed one
  `(lit wchar_t [code units])`; `double` a number, `(lit float 2.5M)`, `(lit long-double 2.5M)`; `nullptr` `nil`, `__null`
  the symbol.
- **A declaration statement with several declarators** (`int a, *b;`) is `(cpp/decls (c/var ...) (c/var ...))` in a `let`'s
  bindings (one `DeclStmt` in the oracle's AST: two declarations would be two). At namespace scope and in a class the
  declarators are separate forms (the AST has no statement there).
- **A null statement** is `(c/null)`; a name that is one of the printer's heads or not a readable symbol is `(c/id "...")`
  (`when`, `init`, `access`, `nil`, ...).
- **Template parameters**: `(typename T :constraint Num)` prints `Num T`; `class` and `typename` are one (N8) and the AST level
  normalizes `tagUsed` on template type parameters to match.
- **Parameters' types** are read from the parameter's text when it reads as a declaration (clang prints a parameter's type
  decayed and desugared: `va_list ap` as `__va_list_tag *`), else from clang's type.

CX4b (the fix round after CX4, survey "As built: CX4b, CX5a") adds:

- **A copy-initializer that is a typed or parenthesized construction** (`int c = int{i};`) is the form with `^:cpp/expr` in its
  metadata: `(c/var ^int c ^:cpp/expr (cpp/brace int i))`, printed ` = int{i}` (without the flag `(cpp/brace e*)` in an
  initializer's place is the declaration's own braces, CP40).
- **A member initializer that is a pack expansion** (`T(args)...`) has `^:pack` on its form.
- **Placement new** is `(cpp/new T init? :place [p*])` and `(cpp/new-array T n init? :place [p*])` (§9.4, as the table's row).
- **Explicit instantiations** are `(cpp/instantiate decl)` with `^:extern` for `extern template`; the declaration is `(c/declare
  name ^ret [params])`, `(c/var ^T name)` or `(cpp/class (<> W int))` (§8), read from the text; a constructor's or a destructor's,
  which has no declared type, is the member's declaration, `^:cpp/declare (cpp/ctor (cpp/scope (<> V int) V) [int])` or
  `^:cpp/declare (cpp/dtor (cpp/scope (<> V int) V))` (`extern template V<int>::V(int);`, after-tag 222/233).
- **Structured bindings** are `(cpp/structured ^{:tag T} [a b] init?)` (§9.4's table), `T` the written specifiers
  (`auto`, `(& (const auto))`, ...), `init` as a variable's (`^:cpp/expr`, `(cpp/paren e)`, `(cpp/brace e*)`).
- **Partial specializations** are `(cpp/template [params] (cpp/struct (<> V T *) [bases] members))` with the written template-id
  (read from the text); under an enclosing template's header the outer headers wrap it, as for an out-of-line member.
- **Nested namespace definitions** keep their inline parts: `namespace A::inline B::C` is `(cpp/namespace A/B/C ...)` with
  `{:cpp/inline-parts [1]}` on the name symbol.
- **Abbreviated function templates** (`void f(auto p)`) are the function alone: the invented template parameters are not forms.
- **Directives** (`c/include`, `c/pragma`, `c/directive`) stand between a compound statement's statements too, and the ones inside
  an executed `#if` group are kept (the helper's `{:executed [LINE ...]}` line, CP45 (a)); the conditional lines themselves are not.
  A `#pragma` that clang reads as a loop hint is the directive, not an attribute of the statement.
- A dependent construction `T(a)` / `T{a}` is `(cpp/construct T a)` / `(cpp/brace T a)`.

### 18.4 The parse's nesting bound (queue 843, 2026-12-20; the bound the user confirmed, 2026-12-20)

After-tag 69 (829's survey): the native parser (`arbace.repr.cpp.parse`, the round trip's reader and the front end's) recursed
without a bound. The compiled parse on stage 0 died of Go's stack overflow (the process ended: rc 2, "fatal error: stack
overflow") on 300,000 prefix operators, on 3,000 nested classes and on 20,000 nested lambdas. It also spent quadratic time on
nested parentheses: 0.19 s for 1,000, 2.70 s for 4,000, 17.3 s for 10,000, over 300 s for 100,000. The evaluated parse
threw the evaluator's StackOverflowError near 2,000 parentheses, after 7.9 s.

**The bound.** As repr/c's parse (`arbace.repr.c.parse/*max-nest*`, MAX-NEST) has one:
- `arbace.repr.cpp.parse/*max-nest*`, **2,000 levels**; `REPR_CPP_MAX_NEST` names another: decimal digits naming 1 to
  2^63-1, else the namespace does not load, the refusal `:max-nest` naming the variable (`max-nest-of`, as repr/llvm's; 843's
  review, L3: `abc` was a NumberFormatException that named nothing, `0` and `-5` refused every file).
- Each recursion on the input's nesting is one level: a cast-expression (and so each prefix operator and cast), an
  assignment-expression (and so each parenthesis, conditional and assignment), a statement, a braced list, a declarator, a
  template argument list, a class specifier, a namespace; since 843's review (H1) also a template parameter list (a template
  template parameter's list in it), a template declaration (each of stacked template headers), a linkage specification (braced or
  not) and a decline's recovery over a nested group (`skip-rec!`), the four recursions the review found uncounted, whose depth
  reached the evaluator's StackOverflowError at 100,000. A parenthesis is two levels (its assignment-expression and its
  cast-expression).
- Since 855's review (M4) each pointer operator (`*`, `&`, `&&`, `C::*`) and each array bound is a level too, in a declarator, a
  conversion function's name and a new-expression. The parse reads them in a loop, but the type nests by them, and the type
  printer, the converter and the writer walk the type. The level is held to the end of the outermost declarator the piece stands
  in (`pieces`), its parameters and trailing return type included, so pointers, bounds, parentheses and the blocks around them
  count in one sum: 1,999 pointers or 1,997 bounds at the top level, 999 pointers in 1,000 blocks, 998 of `(*...)[1]`.
- Past the bound the parse throws a StackOverflowError "repr/cpp: the parse nests beyond *max-nest* (N levels,
  REPR_CPP_MAX_NEST)". It is an Error, as the evaluated parse's own is, so the parser's tentative parses and declines (which catch
  ExceptionInfo) let it through.
- `arbace.repr.cpp/read-cpp-native` refuses the file by name, `{:refused :nest-limit}`: the round trip's "refused" with that class.
  Another StackOverflowError (the evaluator's own, which has no message) stays one. The other callers of the native parse class
  it by the same function, `arbace.repr.cpp.parse/nest-refusal` (843's review, M1, where each classed it a crash): the dg check's
  own front end (`arbace.repr.cpp.diag/diagnose`: status `:refused`, "nest-limit: ..."), the tree check
  (`arbace.repr.cpp.tcheck/compare-file`: `native-refused`) and cppi's code generator (`arbace.cpp.codegen/gen-file`: the refusal
  `:nest-limit`, gen.refused's class).

**Why 2,000:**
- *Real inputs need far less.* The deepest the parser reaches on real inputs is **49 levels**: whim++'s `editor.cpp`; then 38 in
  clang's `SemaCXX/concepts-subsumption.cpp` and 37 in `printf.cpp`; 30 in libstdc++'s headers parsed whole. These are the
  deepest files of a lexical scan of the corpora test/cpp/corpora.edn names: g++.dg, g++.old-deja, c-c++-common,
  libstdc++'s testsuite, headers and sources, gcc/cp, clang's SemaCXX, libc++'s tests, hotspot, wpp and the lexical tests, 50,423
  files. That scan counted the deepest `(` `[` `{` nesting (71 in libstdc++'s `17_intro/names.cc`, whose parse reaches 11)
  and the longest run of prefix operators (15). The levels were measured by the parse itself, with the bound lifted and `nest!`
  observed (.tmp/843/maxdepth.ae). So the bound is about 40 times the deepest real input; clang's own
  `-fbracket-depth` is 256.
- *It stops the compiled parse before Go's stack does* on every path stage 0 could measure at the base: nested classes died
  between 2,000 and 3,000.
- *Evaluated, it is the first limit on each path tried since queue 855* (below, "The red zone"). 999 parentheses read and 1,000 are
  refused. Before 855 the evaluator's own StackOverflowError came first on some paths, a catchable crash that each caller classed
  as before.

**What the bound promises** (843's review, M2; measured on the VM's stage 0 at the default bound, 1,990 and 2,100 deep, the
review's w/deflt-tip.log, w/where.log, and .tmp/843b/logs/deflt.log for the four paths H1 added):
- *Compiled* (the gate's executables): every path stops at the bound before Go's stack, the 1 GB that ended the process; nested
  classes, the first to die at the base, died between 2,000 and 3,000. The tip's compiled parse at 2,000 on each path is owed to
  the main host.
- *Evaluated, refused by name past the bound* (the parse reaches the bound before the evaluator's limit, the converter not
  reached): parentheses, prefix operators, lambdas, enum values, lambda parameters, template template parameter lists, template
  headers, linkage specifications without braces, a decline's recovery over parentheses or braces.
- *Evaluated, each path tried reads under the bound and is refused by name past it* (queue 855, after-tag 170, the red zone
  below). This holds for the paths above (lambdas, refused past the bound before, overflowed at 500, under it) and for the ones that overflowed the evaluator below the bound before 855, measured at the base
  875931a60 (843's .tmp/843b/logs/deflt.log; the review's w/deflt-tip.log and w/where.log):
  - the parse overflowed first: nested classes and namespaces (1,990 and 2,100), template argument lists (1,990, after 31 s),
    function-pointer parameter lists (`void f(void (*)(void (*)(...)))`, 1,990), nested if-statements (1,990 and 2,100, after
    41-44 s), and braced linkage specifications (2,100: `extern "C" {` costs the evaluator more frames a level than the
    others);
  - the parse read and the converter overflowed (`read-cpp-native`'s StackOverflowError, the parse `:ok` in 0.1-0.6 s):
    blocks, braced lists, conditionals, assignments, prefix operators (1,990), template template parameter lists, and linkage
    specifications, braced or not (1,990);
  - the printer overflowed on braced lists, try blocks, blocks with a declaration and template argument lists (1,990, queue
    855's probes).
  Each now reads 1,990 levels deep, converted and printed, and is refused by name 2,010 deep (the check below; a level of
  function-pointer parameter lists is half a `void (*)(` since 855's review, its pointer counted).
- The promise is *read, converted and printed*, by `arbace.repr.cpp/read-cpp-native` and `print-cpp`, and no more (855's review, L5).
  The other callers of the parse walk its tree with walks of their own, under no red zone: evaluated, the dg check's own front end
  overflows on 1,990 prefix operators or blocks (`arbace.repr.cpp.diag`'s walk-flat), and cppi's code generator classes 1,990
  blocks a crash; both take 900.
- *The .ae text* (`arbace.repr.c.layout`, shared with repr/c, asm and LLVM, under no red zone) is not promised to the bound for every
  shape. Evaluated, it costs about 4 calls a nested list of the form, so it writes about 2,490 nested lists on a fresh thread, more
  than the bound's 2,000 levels when a level is one list. Two counted kinds are more, of the 65 shapes whose writer calls a level were
  measured (855's review):
  - a pointer, or a pointer to member, with a cv-qualifier is two lists: `int *const *const ... x` reads and prints 1,990 deep and is
    written 1,248 deep;
  - a function pointer's parameter list inside a type, `int (*x)(int (*)(...))`, is three lists for two levels: 860 read, 800
    are written and 860 are not.
  Past that the writer throws the evaluator's StackOverflowError, catchable. After-tag 209 is the cure, a stack helper the four crops
  share. The read verb itself calls the writer 6 evaluated calls deep, so it loses no more than a level. Functions returning function
  pointers and trailing return types are two lists and two levels, so the bound refuses them first: each is written at the 999 units
  it admits (855's review, M3).

**Not counted** (855's review). What does not nest, or nests but reads at any depth tried. The depths were measured evaluated on
the VM's stage 0, not compiled:
- nested names (`typename T::a::a::...`), `decltype(`, parentheses in a requires-clause and statement attributes (`[[likely]] [[likely]]
  ...`) round trip at 100,000, in 15.5, 30.5, 4.3 and 21.8 s;
- flat operator chains (`1 + 1 + ...`, `&&`, the comma), which real code has long: they read and round trip at 2,010, and at 100,000
  the converter overflows the evaluator (its StackOverflowError, no message, catchable). Chains of subscripts (`a[0][0]...`) and
  of calls (`g()()...`) are the same;
- function suffixes one after the other, `int x()()...`, an error in C++: 100,000 read, in 41.6 s and 5.8 GB;
- `typename T::template a<int>::...`, 1,990 read and printed, 2,010 not printed; 1,240 written, 1,260 not (after-tag 204, with the
  mixes of an uncounted chain in counted nesting).

**The red zone** (queue 855). `arbace.repr.cpp.stack/ensure-sufficient-stack` is a copy of repr/rust's (queue 845, rustc's
ensure_sufficient_stack) and of repr/haskell's (847's review). It reads the evaluator's depth on the thread, one field. Past
`red-zone` (7,000 of the evaluator's 10,000) it runs its body on a new thread, which starts at depth 0, with the caller's
bindings conveyed, and gives back its value or throws its throwable (the same object, so `nest-refusal` and the tentative
parses' catches see what the body threw). In compiled code the evaluator counts no calls, so the body always runs in place. It
wraps:
- each counted level, the `nested` macro: the parse's recursions;
- the parse's type printer `qt*` (a function-pointer parameter's type nests as its declarator) and its walk of the finished tree,
  `this-members` (lambdas: three levels each, a dozen nodes deep);
- in the converter, `plain-split-gts` (the whole tree's walk before the conversion), `stmt-items` (statements: try blocks, blocks
  with a declaration), `decl-forms` (namespaces, linkage specifications, classes) and `esc-name` (type forms: function-pointer
  parameter lists);
- in the printer, `expr-str` (braced lists), `stmt!` (try blocks, blocks with a declaration) and `type-name` (template argument
  lists).

Each wrap is held by a mutant that removes it: nest-test or nest-deep.sh fails without it. `qt*`'s is held by a type made by hand,
1,990 function pointers deep (nest-test). 1,990 function-pointer parameter lists of a text held it before, two levels a unit since the
pointers count (855's review, M4), and no shape the bound admits was found to need it since (pointers, function pointers' parameters
and returns in 600 to 1,600 blocks, a chain of 4,000 `auto x = &y`).
The converter's `ex`,
`compound-forms`, `type-for`, `members` and `items-of` and the printer's `item!` and `name-str` are not wrapped: no shape tried
reached the limit in them. Beyond the check's shapes, these were read, converted and printed at the deepest the bound takes
(.tmp/855/probe/mixed.ae): parentheses, binary operators in parentheses, calls, casts, subscripts, declarators, template headers,
conditionals in the middle operand, braced calls, `else if` chains, `for`, range `for`, `do` and `switch` statements, statement
expressions, local classes, namespaces and linkage specifications in turn.

In convert.ae the wraps of `stmt-items` and `esc-name` and the require add no line before the quoted lists (`'(c/null)`,
`'(break)`): a quoted list carries convert.ae's own `:line`, which unit-text's layout reads, so a line added above them changes
the .ae text of every file with an empty statement (two blank lines in four essential files, seen here).

Each wrapped recursion goes at most 3,000 evaluated calls deeper before its next wrapped call: a level of the parse is about
5 (10,000 over the 1,990 to 2,100 where the evaluator stopped). Why the red zone, not a heavier count (a weight per kind, as
847's round does for repr/mlir, charging the evaluator's measured calls a level):
- a heavier count refuses earlier. At the weights the overflowing paths need, the evaluated parse would refuse 1,990 nested
  classes or blocks, which the compiled parse reads. Either the bound would mean two depths, one compiled and one evaluated,
  or it would be lowered for both.
- a count cannot reach past the parse. The converter's and the printer's walks run after it, on the tree it made: blocks,
  braced lists, conditionals, assignments and prefix operators read and then overflowed in the converter. Only charging the
  parse for the converter's frames too would cover them, a weight per kind measured on another component.
- the red zone keeps one bound with one meaning, the parse's levels, compiled and evaluated alike. Below the red zone it costs
  one field read a call, and past it one thread about every 3,000 evaluated calls: the nine linear paths read 1,990 deep in 0.2-0.7 s. It is the
  mechanism two other crops already use.

**Alternatives:**
- 4,000, repr/c's. Then the evaluated parse stops by its own StackOverflowError before the bound on parentheses.
- 10,000. Then the compiled parse still dies on nested classes.
- No bound.

**The quadratic parentheses.** At each `(` the primary expression looked for a fold expression: it found the closer by
skip-balanced! and scanned every token up to it for a `...` at the parentheses' level. That scan is a walk of the rest of the
nesting at every level. Now:
- skip-balanced! reads the closer of a `(` `[` `{` from a table made once per parse (`match-table`: the same closer its scan
  finds, the innermost opener's, another closer passed over; -1 when the stream ends first);
- the fold test runs only when a `...` lies between the parentheses (`ellipses-between`, a prefix count made once).

100,000 parentheses are refused in about 3.5 s, evaluated; 1,000 read in 0.08 s (1.96 s before).

**Not fixed, named** (each now bounded, still slow below the bound):
- nested class specifiers (compiled, 500 in 6.7 s, 1,000 in 49 s);
- `if` chains (20,000 over 60 s compiled; 1,000 in 4.2 s evaluated);
- template argument lists (20,000 over 60 s compiled);
- parenthesized declarators (20,000 in 6.5 s compiled).

**The check** (`arbace.repr.cpp.rtcheck/nest-test`, run with the round trip's negative controls, so by the cpp crop's essential
gate step's `roundtrip-corpus ... --judge own`):
- at a bound of 40: 38 prefix operators read and 39 are refused by name; 19 parentheses read and 20 are refused; each other
  counted path reads 3 deep and is refused 120 deep; the four paths of 843's review at their edges (template template parameter
  lists and template headers 38 read, 39 refused; linkage specifications 40 and 41, without braces 39 and 40; a decline's recovery
  over parentheses or braces 40 and 41); the parse's refusal a StackOverflowError (an ex-info, which the tentative parses' catches
  would take for a wrong disambiguation, fails); 300 declines in one file read (a level a decline throws out of is given back: the
  `nested` macro's `finally`); a file reads after the refusals;
- at a bound of 40 too (855's review, M4), the deepest read and one more refused: pointers, references and pointers to member,
  array bounds, pointers to arrays, bounds in parentheses, a conversion function's pointers, a new-expression's pointers and
  bounds;
- at the bound itself: 300,000 prefix operators, 100,000 parentheses, 100,000 array bounds and 100,000 pointers are refused by name
  within 60 s (2.2-10.5 s on the VM's stage 0, evaluated; the late read's future cancelled). Before the bounds were counted their
  types' texts, quadratic and no longer stopped by the evaluator, took the process's memory (855's review, M4);
- at the default bound (855's review, M3 and M4, `rtcheck/deepest-shapes`): pointers, array bounds, pointers to arrays, to arrays of
  pointers, pointers and bounds in 1,000 blocks, functions returning function pointers and trailing return types, each at the
  most units the bound admits: read, converted, printed, written as .ae text and read back; one unit more is refused by name;
- the red zone itself (855's review, L1 and L2): 1,900 blocks around an `offsetof` print and write at the length 10, 20 and 30 blocks
  give by a quadratic (the bindings conveyed to the new thread: without `bound-fn*` the print is 7,801,929 characters, not
  14,462,877, and nothing else fails); and a body under `ensure-sufficient-stack` goes 2,900 evaluated calls deeper from any depth,
  500 to 9,500 (a red zone of 9,500 fails);
- the type printer's own wrap (855's second review): a type made by hand, each of 1,990 function pointers the parameter of the next,
  printed by `qt` on a thread of its own, 19,901 characters (the evaluator's StackOverflowError without the wrap);
- at the default bound (queue 855, replacing the review's L2, which let the evaluator's own StackOverflowError pass at 1,990
  prefix operators): namespaces, braced linkage specifications, linkage specifications without braces, blocks, blocks with a
  declaration, try blocks, lambdas (a third as many, each three levels), braced lists, conditionals, assignments, prefix operators and template template parameter lists. Each reads 1,990 deep, converted, and
  prints. Each is refused by name 2,010 deep: past the bound on every path, since each unit is at least a level and only the
  function body of nested blocks is not one, so 2,001 blocks are the bound's own 2,000 levels. The whole check takes 47 s
  evaluated on the VM's stage 0;
- `nest-refusal` on the bound's StackOverflowError, the evaluator's (no message), another message and an Exception with the bound's
  message; `max-nest-of` on `abc`, `0`, `-5`, the empty string and `2000x` (refused by name) and `40`;
- the fold guard (`ellipses-between`): folds in parentheses (cpp1z/fold-mangle.C's four, a function template's, a generic
  lambda's) read with no decline. The round trip's verdicts do not see the guard: with it always off the seven fold files whose
  forms change (fold-mangle.C's declines 0 to 4) still pass levels 1 and 5, so no essential file would; this check fails (2
  declines).

`test/cpp/selftest/nest-deep.sh` (`bin/cppi selftest`, the full tier's cpp-selftest; queue 855) holds the four paths whose
evaluated parse is quadratic to the same promise at the default bound: nested classes, function-pointer parameter lists,
template argument lists and if-statements, 1,990 levels deep read, converted and printed, and 2,010 deep refused by name
(`NEST_DEEP_ONLY` names some of them). They take 44 to 102 s each at 1,990 evaluated, and 72 to 96 s to refuse 2,010 template arguments
or if-statements (1.6 GiB at the peak, under the script's GOMEMLIMIT of 1500MiB), so they stay out of the essential step. The classes are 660 inside 1,330 namespaces: 1,990
classes took 20 to 29 minutes, against the 30 the check gives a read (855's review, L3), and prove no more. The 1,990 levels are past
where the evaluator stopped either way, and the 660 hold the class specifier's own wrap: 1,330 namespaces leave the thread a little
under the red zone, and the classes go past the 3,000 calls it leaves, so with that wrap alone removed the read overflows. Their place
matters (855's second review): 500 classes inside 1,400 or 1,490 namespaces, which had just taken a new thread, read without it. 1,990
nested classes were read and printed twice by hand at 7bb1bd6f2 (1,173 and 1,719 s).

`test/cpp/selftest/nest-refusal.sh` (`bin/cppi selftest`, the full tier's cpp-selftest) holds the three other callers to the
refusal by name under `REPR_CPP_MAX_NEST=40`: 39 prefix operators refused by diag, tcheck and cppi's code generator, 38 read by
each.

## 19. Sources

- The survey: [CPP-SURVEY.md](CPP-SURVEY.md) §1-§4, §11 (CX1), §12 (CP1-CP14, decided 2026-10-30).
- C forms: [../c/SPEC.md](../c/SPEC.md) (this file's base), [../C23-SURVEY.md](../C23-SURVEY.md) ("As built: C3b" on the branch `c23-c3b`).
- ISO/IEC 14882:2024 (C++23): the clause numbers; the compilers' documentation.
- clang 23.1.4 (`Alpine clang version 23.1.4`): `-Xclang -ast-dump=json` (the node kinds of §12.2; observed in the dumps of P1 and of
  `io.cpp`), `-Xclang -fdump-record-layouts[-simple]`, `-S -emit-llvm`; clang's AST kinds are named in `clang/include/clang/AST/` of
  `llvm-project` at `llvmorg-23.1.4` (`test/cpp/corpora.edn`'s pin).
- g++ 15.2.0: `-fdump-lang-class`, `-dM -E`, `-std=` names; libstdc++ 15.2.0 (`/usr/include/c++/15.2.0`).
- go-whim `/root/go-whim` at `80c49bf5` (`test/cpp/corpora.edn`): `wpp/src/host.hpp`, `host.cpp`, `editor.cpp`, `editor.hpp`.
- The host data: `test/cpp/host/`; the pins: `test/cpp/corpora.edn`; the helper: `tools/cxxdump`; the script: `bin/repr-cpp`.
