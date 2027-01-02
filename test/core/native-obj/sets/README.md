# The sets: what a store decides about a later test

Seven sets of small C functions, 40,803 in all. In each a value the compiler knows stands in an object, something may write the object, and a test asks it: what `arbace.c.build`'s walk
(doc/core/KERNEL-NATIVE-SURVEY.md §22) must not get wrong. They found its faults of December 2026 (`failed.tsv`). Every text here is Arbace's own: `sets.py`, a program of ours, writes it. There is no
randomness and so no seed: the same command writes the same text.

- **`sets.py`**, python3's standard library alone (CPython at its pin, tools/pydump), for the oracle tier alone. `bin/core-kernel native-obj-sets [SET...]` runs it: each function's answers by our object beside gcc's (at its pin) at `-O0` and `-O2`, on this
  host's machine, with 9 pairs of arguments (`store` and `known`), 12 (`where`, `held`, `shadow`) or 162 (`edges`, `guarded`), all with `--walk-always` but `edges`.
- **`sample/`**, 40 functions of each set, for `bin/core-kernel native-obj-sample`: no gcc, no python3, no library. `names` lists them, with the reason; `SET.c` and its other side `SET.main.c` are the texts, one for both
  machines (an asm statement is a macro that each machine's assembler reads its own way), `SET.out` the answers; `faults` says which function tells which planted fault of the walk. All but `names` and `faults` are
  written by `bin/core-kernel native-obj-sets --sample --record`, which wants gcc's two levels to agree; without `--record` it compares.
- **`failed.tsv`**, the functions that were wrong once, with the commit.

The answers are the same for arm64 and x86-64: `char` is unsigned on both (`-funsigned-char`), as in the judge's fixtures, and nothing else the texts ask differs between the two machines (`native-obj-sets --sample` on each says whether that holds).

## The sets

### `store`

4,383 functions: `PLACE = 0` or `1`; a writer; a test.

- 39 places: globals, externs, statics, of int, long, unsigned char, _Bool, float, double and pointers; members, elements, bit-fields, unions; through pointers, one or two deep; locals whose address went out, and some whose didn't; a parameter.
- 23 writers: calls (direct, a static function's, in another unit, by a pointer), in a comma, an argument, a VLA's size, a statement expression, a loop, under a condition, behind a `goto`; stores through a pointer; `memcpy`, `memset`; an asm's output, an asm's memory clobber; `__atomic_store_n`, `__atomic_exchange_n`; two that write nothing (`none`, and calls declared `const` and `pure`).
- 8 tests: `if`, `if (!x)`, `?:`, `&&` and `||`, `switch`, a loop's condition, `==` and `!=`, `if` without `else`. Each place and writer has `if` and about two of the others in turn.
- 40 single shapes, `x0` to `x39`.

### `known`

549 functions: a local of a known value, written by a type's evaluation (`sizeof`, a cast, `typeof`, a typedef, a pointer to a VLA), a declaration, an operand, a jump, an asm statement or an inlined callee; then a test; the same again in a loop's second turn; 39 single shapes.

### `where`

6,869 functions: the same writers in every place of the grammar where something is evaluated, and the test in every place, the writer's own included.

- 101 shapes with 396 places (the table `SHAPES`: `#` is a place for a statement, `«D»` one for an expression, `«D|»` one whose value is free, so that the writer or the object itself can be the condition): `for`'s head, condition, step and body; `while`, `do`; `if`, else-if; `switch`'s index, its cases, fall-through, jumps into a block and into a loop's body; both sides of `&&`, `||`, `?:`, `,`; a statement expression in each of these; `return`; declarators, array sizes, typedefs, designated initializers, literals; index, argument, callee; `sizeof`, `typeof` (where nothing is evaluated); asm operands; nested loops with `break` and `continue`; `goto` forwards, backwards, into and out of a block, computed.
- Every shape x every place of the writer x every place of the test x known 0 and 1. For each of these two functions: an assignment with `if`, and one of 19 other writers with one of 10 other tests, in turn (a third of these know the value by a test, `if (k != 0) return 77;`, not by a store).
- `m` gives the loops' turns: none, one, two, three. The tests write an order-sensitive trace, so a test asked too often or too rarely shows as well.
- The last 5 functions are the shapes the set was made after, as they were written.
- The text has no unsequenced use (`gcc -Wsequence-point -Wuninitialized` is silent) and gcc's two levels agree on all of it.

### `held`

9,090 functions: a declared object takes its value from a place, the place is changed, the object is tested and must have the old value; the place is tested, too, and must have the new one.

- 14 places (a local, the parameter itself, a global, a static, members, a bit-field, elements, through a pointer, `long`, `signed char`, `_Bool`, `double`) x 14 expressions of it (`R`, `R+1`, `!R`, `R&1`, a cast, `?:`, two places, `({R;})`, a call, ...) x 24 positions of the declaration (a block, a `for`'s head, a loop's body, a statement expression, a case, one branch, a `goto` back; chains; two declarators, the second changing the place; an array, a member, a literal, `static const` beside).
- For each: `const int`, the place set to 0, `if`; and one of 9 other declarations (`volatile`, `register`, `const long`, `const _Bool`, `__auto_type`, ...), of 6 other changes and of 9 other tests, in turn.
- `pointer` and `assigned` are the counter-proofs: a pointer to the place must see the NEW value, and an assignment is no declaration.

### `edges`

7,117 functions of two `long`: comparisons with constants at the types' edges.

- 17 types: the integer ones, `_Bool`, five bit-fields, two enums; the object is a parameter, a local, a global, behind a pointer or a member, in turn.
- One test: every type x about 20 constants (0, 1, 5, -1, the type's ends and one beyond, 0x7f ... 2^64-1) x 6 operators, the constant left or right, plain or with `u` or `l`. Two tests: every type x two operators x 5 of 13 forms (`&&`, `||`, one inside the other's branch, after an early return, in a loop, with a cast), the second constant beside the first. Then `x-5<3`, `x%8`, `(x&7)>5` and such, `switch` with ranges, and every two types compared with each other.
- The arguments are `EDGES` (54), each with three second arguments. A wrong answer is shown with its arguments, the first three of them and how many of the 162.

### `guarded`

6,743 functions: a guard on x; in its arm, in its else, behind an early return a test on a conversion of x; and the other way round, a guard on the conversion and a test on x.

- 4,876 where the mistake would show. For each type of `edges`, each type it is converted to, each operator, both ways round, the generator works out by C's rules which constants make "what is known of x holds of its conversion too" decide the test although C answers otherwise for one of the arguments, and takes two of them. The conversion is a cast, a second object or an inlined function's parameter; the object a local, a parameter or an `always_inline` function's parameter; one of four forms has an assertion in the arm.
- 1,862 of a grid: the 17 types x 6 operators of the guard x 73 conversions, one in four (`x+c`, `x-c`, `x*2`, `-x`, `~x`, `!x`, `x&c`, `x|1`, `x^1`, `x>>c`, `x/2`, `x%5`, casts, inlined comparisons), 15 forms and the constants in turn.
- The last 5 are the shapes the set was made after.

### `shadow`

6,052 functions: two objects of one name, `k`, one inside the other's scope, a value handed between them in `j`; what is held of the one is asked of the other.

- 12 outer objects (known constants, `const`, `static`, `register`, one whose address goes out, `signed char`, `_Bool`, `unsigned long`, written and not) x 36 shapes (a block, two blocks, three levels; a loop's body, a `for`'s head against its body; a statement expression, `typeof` and `sizeof` that name the outer one or the inner; `static` and `extern` inside; a label, a tag, a member, an enumeration constant, a typedef, a pointer and an array of that name; cases, branches, a `goto` back; across a call) x 7 values of the inner one, twice: the inner one an `int`, and one of 9 other types.
- The questions are nine inlined functions (bounds in bits, a constant, its sign, a parameter or a local of the same name, two calls in a row) and tests in place, the outer object asked again behind the block.
- The inlined functions hold an assertion that only the walk finds dead (`HOLD`): without it they aren't copied into their caller, and the set sees nothing. So this set always compiles with `-DASK_`; gcc's `-O0` side without.

## The same functions by c2r: `--road rust`

`arbace.kernel.c2r` prints the kernel's C as Rust and decides, for each compile-time assertion, whether gcc's own knowledge of values drops it. `bin/core-kernel native-obj-sets --road rust [--ask KIND] [SET...]` asks both by the
same functions. No rustc is needed: **`rs2c.py`** reads the Rust that c2r prints and writes C that says the same, each operation a statement in Rust's order, with Rust's casts, checks of an index and wrapping; gcc compiles
that, and its answers stand beside gcc's of the C at `-O0` and `-O2`. So nothing here says that rustc takes the text (`c2r-rustc` does, on its host), and a slip of rs2c.py's could hide one of c2r's.

- Without `--ask`: the functions as they are. c2r prints a plain test as it stands and folds nothing from a local, so this asks the order of effects, scopes, jumps and conversions. A function that c2r leaves in C isn't asked, and is counted.
- `--ask KIND`: an assertion on every `if`'s condition and every `?:` on a name, `t` being the condition. `true`: `if (__builtin_constant_p (t) && t) bad ();`, `false` the same with `!t`, `known`, `unknown` with the question
  alone. gcc's assembly at `-O2` says whether it kept the call; one that c2r leaves out and gcc keeps is `LET PASS`. `is` and `isnt`: `(__builtin_constant_p (t) | 1) && t`, so that nothing hangs on what gcc knows;
  `bad` marks the answer, so a call that is made and was left out shows in the run. `imm`: the condition as an asm statement's immediate where it is known.
  Most assertions c2r doesn't decide and refuses by name, which is no fault: the function stays in C.
- `NATIVE_SETS_RUST_ARCH=arm64`: the text for that machine; without it x86-64's, on any host, x86-64's asm statements turned to C one by one.
- `faults-rust` lists planted faults of c2r with the kind and the function that finds each. Each run plants a wrong function in the Rust and c2r's faults of its own kind, and a fault that isn't found fails it.
- Nothing asked is a failure too: of a set whose tests all hang on what c2r doesn't decide, `is` and `isnt` may ask none when `NATIVE_SETS_LIMIT` is small.

**`wide-table.c`**: 166 expressions of bit-fields wider than int, which gcc reckons in their own bits or in the wider bits of what stands beside, `wide-table.out` their numbers (gcc 15.2 at both levels). **`narrow-table.c`**: a small function
for each use of what c2r knows of a number's bits. Both hold their program too (`-DPROGRAM`); no check runs them: they were written for c2r's faults of 2026-12-31, whose fixtures are test/core/kernel/object-numbers-below.c and `-wide.c`.

## By hand

    python3 -I sets.py run --set where --arch arm64 --root ROOT --cc GCC --work DIR

ROOT is the checkout whose `bin/core-kernel` builds our objects, its environment the caller's; DIR takes all that is made. More:
- `--ours '--regs body --place-always'`: native-obj's options beside `--hosted`. A value that begins with `-` and has no space needs the equals sign: `--ours=--walk-always`.
- `--limit 20`: so many functions, spread over the set. `--parts N`: units; one start of arbace builds all.
- `--wrap 'CMD ...'`: what the build runs under (a lock, `nice`). `--timeout`: seconds for each program (20).
- `--ask-walk call|constant`: every function begins with what makes native-obj go through it with what is known, which it otherwise does only where it must: `call`, `{int q_=1;q_=0;if(q_)bad_();}`, a call of an
  error-attribute function that dies only by that walk (left, the unit is refused by name); `constant`, `if(__builtin_constant_p(n))return 99;`, taken as 0. No answer changes; gcc -O0 is given no such call.
- `--plant`: no native-obj at all; gcc stands in our place with one wrong function in each part, and must be caught.
- `--road rust`, `--rust-arch arm64|amd64`, `--ask-tests KIND`: by c2r, as above. `--names FILE`: the functions alone that its lines `SET FUNCTION` name (`failed.tsv` is such a file).
- `write` instead of `run`: the C files alone. `compare`: the objects of an earlier `run` once more, without a build.

In DIR: `PART.c` (the functions), `PART.main.c` (the table that calls them), `other.c` (the other unit), `list` and `ours.log` (native-obj's), `PART.o` and `PART.s` (ours), `PART.O0`, `PART.O2`, `PART.ours` (the programs).

A wrong answer shows so, the answers in the order of the arguments, the last the fastest:

    WRONG store0 f0_if: g = 0; call; if | gcc 2 2 2 1 1 1 1 1 1 | ours 2 2 2 0 0 0 0 0 0

The last line is `store: N asked, M wrong`; the status is 0 only when some were asked, none is wrong and nothing failed. A refused unit is named and counts as a failure. `gcc against itself` means its two levels differ,
and the function isn't asked.

The text has no undefined behaviour that clang 23's `-fsanitize=undefined` in trap mode finds, in any function of the seven sets with their arguments, but for `x0` of `store`, whose VLA has no element when `n` is 0.
