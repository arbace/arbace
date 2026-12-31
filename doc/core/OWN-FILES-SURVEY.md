# Running a person's own files across languages: the survey

Written 2026-12-25 at main 0c96d1b23c. A person writes `main.c`, `table.ml` and `rules.scm`, and one command checks, links and runs them. Nothing
is built yet: the command's name and words wait for the user. "The boundary" is the typed crossing between languages of [SPEC.md](SPEC.md) §20 and §36.
Directions and limits are read from the code and the test programs' declarations; I did not run those programs again. "Tried" marks what I ran.

**In short.** Six languages can call each other today, but only in seven named test programs whose crossings (up to 160 in one) are kept by hand.
Most of that can be derived. Two gaps matter most: C can hand others only whole numbers, booleans and handles (tokens for objects), and a type that OCaml
or C states differently from the declaration is mostly not noticed. Only Haskell's own front end does not suffice yet.

## 1. Who can call whom today

| from \ to | C | Scheme, OCaml, JavaScript, Python, Haskell |
|---|---|---|
| **C** | its own files | numbers without a fraction, booleans, lent handles; one whole number or boolean back. No text, no `double`, no list (`arbace/kernel/bound.ae` 144-149) |
| **the other five** | numbers, booleans, text, bytes, handles; back: a number, a boolean, text, a handle. No list or record (`bound.ae` 122-139). Text arrives as address **and length**, so an ordinary `f(const char *)` does not fit (`bound.ae` 104-109, 130) | everything in SPEC.md §36.2's table: also lists, tuples, records, options, functions |

- All 20 ordered pairs of the five, and C both ways with each, are declared in `test/core/bound/{cross,duo,trio,quartet,quintet}.core`.
- **Go, Rust, C++, Java and Clojure are not on this boundary** (SPEC.md §36.0). Go calls C in one program, `bzip2.core`, through Go written for it.
- Only the first thread may cross, with at most 10,000 calls nested ([LIMITS.md](LIMITS.md) §16).

## 2. What is written by hand today, and what can be derived

| by hand today | can it be derived? |
|---|---|
| one entry a function and caller: name, both languages, types, adapter's name, locks (`duo.core` 115-148) | yes: names and types from the files (below), the adapter's name from the types (`managed-adapter-name`, `bound.ae` 244), the locks from the languages |
| each file's translated form, made by a separate command (§36.0's steps 1 to 4) | yes: the same steps, run by the command |
| a Go build for every program (`bin/lib/core/bound-diff` 391) | for `run`, avoidable: the adapters are regular enough for a table read at the start |
| the boundary's own words inside a file: Scheme's `(primitive f)`, OCaml's `Callback.register "f" f` | yes, from an ordinary import and an ordinary top-level definition |
| an object handed over as a handle, and what frees it | **no**: the person must say it |

**Types.** C, OCaml and Haskell state them, Python may (annotations), Scheme and JavaScript cannot. If one end is typed, its type is the crossing's; if
both are, the two must meet; if neither is, or for a handle, the person writes one line. Today the check compares only the number of
arguments (`bound.ae` 379-383), and for C whether each is a whole number or a fraction (`bound.ae` 488-496). A wrong
parameter type inside OCaml is not found (SPEC.md CR8-M19, line 29689). Haskell's types are compared as it starts (`quintet-hs/Bound.hs`, header).

## 3. Does each language's own front end suffice?

| language | without an outside compiler? | what a person's ordinary file lacks at the boundary |
|---|---|---|
| C | **yes**, tried. The type error came as `check-error: 4: invalid operands to binary +`: a line, no file, no types | its `main` is never called; the test programs are built without the C library, though the runtime can start it (`go/arbace/corebound/bound.ae` 433) |
| OCaml | **yes**, tried: both types named, but no file or line, and a crash report | the standard library (typed against a stub, `test/core/bound/duo-stdlib`) |
| Scheme | **yes**, by its documentation; not tried | macros and `(import (rnrs))`: a side is written in expanded forms (SPEC.md §36.0) |
| JavaScript | **yes**, tried on the build of 12-13: `Unexpected token`, no line | `console`, modules |
| Python | **yes**, tried: the syntax error has its line and column | every module but six built-in ones (`bound.ae` 386) |
| Haskell | **not yet**: the test programs' form is made by GHC (`bin/lib/core/bound-hs-stg`). Tried: a plain program passes our front end; the boundary's library `Bound.hs` stops at a missing interface, `GHC.Generics`; with that import renamed, at 4 type errors (the three it prints are about `Typeable`) | not established |

C's and OCaml's took 7 to 16 seconds and 1.1 to 1.3 GB for a tiny file, evaluated from the checkout, so results must be kept by content.

**One file alone** goes to its language's own command: `bin/ci run`, `bin/oi run`, `bin/si run`, `bin/jsi run`, `bin/pyi run`. By their documentation
`bin/hsi run` needs GHC and `bin/cppi run` clang; for a lone Rust, Go or Java file I did not establish it.

## 4. The command: three proposals

| | A: two languages | B: three languages | C: one file |
|---|---|---|---|
| **1. `bin/arbace`** (recommended) | `bin/arbace run shop.py price.c` | `bin/arbace run main.c table.ml rules.scm` | `bin/arbace run hello.ml` |
| 2. `bin/mix`, a file that lists the program | `bin/mix shop.mix` | `bin/mix main.mix` | `bin/mix hello.ml` |
| 3. a verb of `bin/core-kernel` | `bin/core-kernel own run shop.py price.c` | `bin/core-kernel own run main.c table.ml rules.scm` | `bin/core-kernel own run hello.ml` |

The first has the shape of `go run`, for one file or many; its risk is that the Arbace executable is also called `arbace`. The second asks for a file that
mostly repeats what the sources say. The third sits among a hundred developers' verbs. All three print the same, as below.

The words: `run FILE... [-- ARG...]`, `build -o OUT FILE...`, and `check FILE...`, which lists the crossings and runs nothing. **The first file is the
program**; the others start before it. A caller imports in its own language's words: `from price import total`, `external`, `extern`, `(import (rules))`.
What no file can say goes into one more file, `NAME.cross`, a line each: `(keep "rules.scm" (fn [s64] [bool]))`.

**Program A.** `shop.py`: `from price import total`, then `print(total(3, 250))`. `price.c`: `long total(long count, long each) { return count * each; }`

    $ bin/arbace run shop.py price.c
    750
    $ bin/arbace run shop.py price.c                         # the call is now total("3", 250)
    shop.py:2: total was given the string "3" as argument 1
    price.c:1: total takes a long there

Python states no type here, so this is found at the call, as an exception in Python; uncaught, the status is 1.

**Program B.** `main.c` declares `extern double average(const char *name);` and prints it. `table.ml` defines `average` and declares
`external keep : int -> bool = "keep"`. `rules.scm` has `(define (keep n) (> n 2))`.

    $ bin/arbace run main.c table.ml rules.scm
    4.5
    $ bin/arbace check main.c table.ml rules.scm
    main.c    -> table.ml   average : text -> float
    table.ml  -> rules.scm  keep    : whole number -> boolean   (rules.scm states no type: checked at each call)
    $ bin/arbace build -o shop main.c table.ml rules.scm
    built shop
    $ bin/arbace run main.c table.ml rules.scm               # main.c now says: extern long average(...)
    main.c:2: average gives a long here
    table.ml:3: average gives a float there
    The two types don't meet. Nothing ran.                   # status 2

**Program C.** The language's own road, its error in the same form.

    $ bin/arbace run hello.ml
    hello
    $ bin/arbace run hello.ml                                # print_endline 5
    hello.ml:1: this is an int, and a string is expected here
    Nothing ran.

On success nothing is printed but the program's own output, and its status is the program's.

## 5. What must be built, in order

| | part | reuses |
|---|---|---|
| 1 | the command: files by their ending, one file to its own road, results kept by content, files outside the checkout | each language's command; `bound-diff`'s steps |
| 2 | names and types read from each file; the crossings derived; `NAME.cross` | C's checker, OCaml's typer (`types` prints every signature), Python's reader, `side-defs` (`bound.ae`) |
| 3 | the check that two types meet, and every front end's error with file and line. This closes §2's gap for OCaml and C | `boundary-problems`; OCaml's typed expressions carry their place |
| 4 | one ready-made runner that reads the crossings as a table, so `run` needs no Go build | `tools/boundrun`; the runtime's type table (`Itype`, `go/arbace/corebound/managed.ae` 11) |
| 5 | C as an equal: `main` started, `const char *` and `double` both ways, the C library | the adapters' generator; the runtime's start of the C library |
| 6 | ordinary files: Scheme's macros and imports, OCaml's library, Python's modules, JavaScript's `console` and modules | si's `DumpProgram`, `bin/oi stdlib`, pyi's imports, jsi's host |
| 7 | `build`: one executable; a part the compiler refuses is run by its evaluator, and `build` says so | `bound-build --compiled`, which leaves C to its evaluator today |
| 8 | Haskell without GHC: the missing interface, the 4 type errors | `arbace.repr.haskell.front` |
| 9 | the rows: the named programs, five new ones, ten wrong ones with a control each | `bound-sample` and its judges |

Parts 1 to 5 give program A; B needs Scheme's macros and imports from part 6 too. No new dependency, download or gate step; the step `core-bound` could take the rows.

**A snag in part 9.** Only `cross`, `duo`, `trio`, `quartet` and `quintet` have an `.expect`. Their Scheme is in expanded forms and all use handles: each needs a
`NAME.cross`, and its Scheme rewritten or taken in the old form by a switch. `quintet` waits for part 8. `bzip2`'s other side is Arbace's own Go, no person's file.

## 6. For the user to decide (my recommendation first)

1. The name and form: `bin/arbace`; or `bin/mix` with a listing file; or a verb of `bin/core-kernel`.
2. The program is the first file; or a flag names it.
3. Crossings are read from the files, `NAME.cross` only for the rest; or always written there.
4. The first delivery is parts 1 to 5 with part 6's Scheme, so that programs A, B and C run, without Haskell; or all nine at once.

## 7. As built (own-files-1226): parts 1 to 5, part 6's Scheme, part 7's smallest case

`bin/arbace run|check FILE...` and `bin/arbace build -o OUT FILE...` (.py and .c). Haskell, part 8, is for later. What stands behind `--` is the program's.

- **One file alone** goes its own road: `.c`, `.ml` and `.scm` as in a program of several; `.py` on the runner with Python's own library and the modules beside it;
  `.clj` on the host executable; `.js` by `bin/jsi bun`, whose machine is made first. `.go`, `.java`, `.rs`, `.hs` and C++ are refused by name with the endings that run.

- **The command** (`bin/arbace`) takes each file's language from its ending and builds a language's tools when it is first used (OCaml's library: the 71 units of
  `bin/oi stdlib` alone, about 4 minutes once per checkout, not the 131 of unix and compiler-libs).
- **What is kept**, in `.tmp/arbace/kept/`: each file as its front end read it, by the file's name, place and bytes and the front end's own sources, so an edit reads
  one file again and not the others (C's files are read and linked together). With C it keeps the digest of every header read, at any depth, and each path where one
  was looked for in vain, so a header edited, or put where the C library's own was found before, is read; a refused program is kept by the same rule. (Until
  2026-12-26 09:30 this did not hold: no header of the person's own was seen, and an edited one ran the old program.) There is no `-I` yet: `#include "x.h"`
  is looked for beside the file that includes it, `#include <x.h>` only in the C library. Measured 2026-12-26 on program A, on a
  busy host: kept, 0.7 s; `shop.py` edited, 6 s; `price.c` edited, 38 s, of which about 21 s load C's front end from source, once per process.
  Where the rest goes (measured again on 2026-12-26, 31 to 35 s in all, 15 s of it the loading): reading `price.c` 4.4 s, reading the runner's own few C lines 1.3 s,
  the C library 0.5 s, making the nodes 0.3 s, joining the program 1 s, bin/arbace's checks 2.8 s, the rest starting up. So the reading, too, runs in code loaded
  from source. Both get quicker when the front end is compiled into the executable, which waits for the final proofs: it changes the executable they prove.
  On a terminal it says within a third of a second which files it reads.
- **The front end** (`arbace/kernel/own.ae`) reads each file by its language's own front end (`unit`): C's checker, OCaml's typer, Python's reader and compiler, and
  for Scheme the runner's reader (`ownrun scheme-face`). Then `join` derives the crossings, meets the two ends' types, and writes a table. Every refusal names file
  and line; status 2.
- **The runner** (`tools/ownrun`) is an executable of its own beside `boundrun`'s packages, so neither boundrun's key nor the gate's artefacts change. All crossings
  go through one adapter (`carry`). C is a world like the others: its functions are called by words, a text is copied both ways, and `main` may be the program.
- **Start order**: a file starts after those it calls into, the program last. A call into a file that hasn't defined the name yet is an error by file and line.

Errors: a wrong value is told by the call's file and line and by the end that states the type (a list by its first wrong item); an error of one language's reaches
the caller's as an exception it can catch, through any number of languages; a C crash names the call it happened under and ends the program with a shell's status.

Types that cross: C's integer types, `bool`, `float`, `double`, `const char *`; OCaml's `int float string bool char bytes unit`, lists, options, tuples and plain
functions; Python's `int float str bool bytes` where a function is annotated throughout; what a `.cross` line says for the rest. A list or an array of numbers
crosses to a C pointer to numbers (OF-9). C takes no option, tuple, character, bytes or function yet, and gives no array back as its result.

Refused by name for now: a second file of a language other than C, JavaScript beside another file, `char *` without const, structs, pointers to pointers and pointers C gives back, a varying
number of arguments (`...`), OCaml's labelled arguments and open types, Python's own library in a program of several languages.

DECISIONS (not ruled by the user; each as built):

- OF-1: a separate executable for the runner, not a mode of `boundrun`.
- OF-2: OCaml's `int`, and Python's, is a whole number of no stated width: it meets any C integer type, whose range is checked at the call. C's `int` also meets a
  boolean. An untyped language's whole number is taken where a fraction is due, when a fraction holds it exactly.
- OF-3: a text a C function is given lives until the call returns; a text given back to C is `malloc`'s and C's to free.
- OF-4: a program's file name in a message is as the person typed it.
- OF-5: an error that no file caught prints its places and ends the program with status 1. An error passing through C leaves C's calls at once.
- OF-6: a Scheme file that imports nothing gets `(import (rnrs))`.
- OF-7: OCaml's error places are added from `arbace.kernel.own`, not in the typer, whose sources are the key of `bin/oi`'s library.
- OF-9: an array given to C is the runner's copy: made for the call, freed when it returns, so C must not keep the pointer. Behind `const` nothing comes back;
  without it, each item C changed is written into the caller's own list as the call returns, so that list must be one that can change (Python's list, Scheme's
  vector, OCaml's array; not a tuple or a Scheme list). The count is an ordinary argument the caller gives: C's types don't tie it to the pointer. The copy has
  nothing mapped on either side, so a count too large ends the program with the argument that was overrun, never with a wrong sum.
- OF-10: `build` first makes a program that carries its files as read, not machine code, and says so (below).
- OF-11: an OCaml file is held to the `.mli` of its name beside it, though only the `.ml` is given: a function the `.mli` leaves out can't be called from another
  file, and the types it states are the ones that count. No other file of the directory is looked at.
- OF-12: `(load "FILE")` as a form of a Scheme program's own puts FILE's forms in its place, FILE beside the program, unless the program imports a library that
  has a `load`. R6RS has none, and Chez's evaluates in an environment the program's own names aren't in. What only a loaded file defines can't be called from
  another language's file.
- OF-8: an OCaml function whose result may be of any type (`'a`: it always fails) crosses as one that gives nothing.

`build -o OUT FILE...`, the design. OUT is a copy of the runner with the program behind it: the files as their front ends left them, the table of what crosses, and what
the languages' libraries need, zipped, then the zip's length and a mark. The runner looks for the mark at its own end first, so OUT needs none of the files, no
checkout and no environment. The same files give the same bytes. If the part behind the runner is damaged, OUT says so and ends with status 70. OUT runs inside Arbace's own machines, as `run`
does, and `build` prints that. It takes Python and C files today; the rest are refused by name.
The second step is machine code: `bin/lib/core/bound-build --compiled` does it for the managed languages of programs that Arbace wrote (45 s recorded with the core's
build kept, SPEC.md) and leaves C to its evaluator. It isn't tried on a person's files, and its cost there isn't measured.

The rows: `bin/core-kernel own-sample` (`test/core/own`): the programs A, B and C, each with its wrong twin; `text`, `list`, `array`, `fail`, `through` and `pointer` (texts,
wrong arguments, lists, arrays C reads or changes; a C function that exits, crashes or divides by zero; an error through three languages; a refused pointer); `args` and `files` (arguments,
input, output into another program; several C files, a Scheme library, a `.clj`); `headers` and `second` (a file that a given one reads, edited between two runs); `build`.
Each is a hand-written transcript of commands, output and status, run twice (the second time from what was kept; once where the commands edit files). Without names it also
sends Ctrl-C to a program that runs and to one whose files are being read, and runs six controls: five faults put into the tools, and a changed expectation.
