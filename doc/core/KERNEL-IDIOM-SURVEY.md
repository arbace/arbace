# The printed Rust of the kernel's units, as a kernel programmer would read it (kidiom-1226)

A survey, 2026-12-25: read and measured, nothing then built into c2r; rules 1, 3 to 9 and 11 since (§4.2), rule 2 designed (§10). It asks what the Rust that c2r prints for K3's 23 kernel
units looks like to someone who writes Rust in the kernel, and which general rules would bring it nearer. A rule here is one a
translator can prove from the C, for any C; none is for a kernel file. No kernel text and no translation of one is quoted: the
examples of §6 are Arbace's own. The decisions (§8) are recommendations; **none is ruled**.

## 1. The answer in short

- **Seven eighths of the text is not the unit's code.** Formatted, the 23 units are about 250,000 lines; their own 948 functions
  are 30,987 of them. The rest is type definitions, layout assertions, header functions and tables, most of it the same text
  again in each unit.
- **Two rules remove nearly three quarters of the lines**: a table printed by its common element (−67,653), and one crate for what the
  headers define (−113,248). With the rest of §4's measured rules the text is about 62,000 lines.
- **The functions themselves shrink by 18%** (30,987 to 25,517 lines, 212,255 to 175,440 tokens) by rules that only say the same
  thing the usual way. They then read as plain C-like Rust.
- **They do not become kernel Rust by that.** `unsafe` stays at about 30 blocks per 1,000 tokens, against 8 in the kernel's own
  abstractions and 1 in its drivers. Only knowledge about callers (references, `Result`, guards that own their data) changes that
  number, and the reference rungs reach at most an eighth of the blocks (§5.1).
- **What a reader misses most is not a matter of Rust at all**: the names of the macros and constants and the comments. Both are
  gone before c2r starts, because it reads `gcc -E`'s output (K3-D6). They need Arbace's own preprocessor (kpp-1226) in that place.

## 2. What was measured, and how far to trust it

**The texts.** The 23 units c2r printed on 2026-12-22 from Linux 7.3.8, in a
folder of the demo's that is in no repository, and their C files from the same
tree. c2r has changed since. Seven small units printed by the c2r of 12-25 were compared: each rule below applies as often there,
but one, a static by its name (4 places before, 0 now), which §15.6.7's tidy already cures in some spellings. **For the 16
larger units today's c2r was not measured**, so the row for statics may be too high.

**The method.** Scripts over text. A reader and printer of the subset of Rust that c2r prints; all 23 texts come back token for
token, parentheses, commas and semicolons apart. Each rule was tried as a rewrite of that tree, the result formatted by the
pinned rustfmt (1.99.1, edition 2021) and counted again.

**The limits.**

- **No rewritten kernel unit was compiled**, let alone booted. rustfmt accepted all of them, so they parse. Only §6's own example
  went through rustc, and only its checker (metadata, no code).
- A rewrite's proof was approximated from the Rust text. c2r has the C's types and can decide more exactly, both ways.
- Lines are of formatted text, blank lines left out. The classes of §3 add up to 250,061, the whole files to 250,951: rustfmt
  gives up on a few long expressions in one form and not in the other.
- C-side counts of macros and constants include every `#if` branch, so they are slightly high.
- Sizes are estimates, in slices like this month's (about half a day of one agent, its review not counted).

**The yardstick** is the pinned tree 7.3.11: `rust/kernel`, the drivers in Rust, Binder, `Documentation/rust/coding-guidelines.rst`,
and the flags of the top `Makefile` and `rust/Makefile`.

## 3. How it looks now

### 3.1 The whole text

| class | items | lines | one copy of each name | lines |
|---|---|---|---|---|
| type definitions | 5,920 | 60,393 | 1,075 | 11,510 |
| layout assertions | 5,920 | 59,202 | 1,075 | 11,193 |
| header functions | 4,138 | 23,956 | 1,321 | 7,921 |
| declarations of external names | 1,186 | 1,390 | 911 | 1,069 |
| the unit's statics | 282 | 70,723 | | |
| generated statics (strings, exports, parameters, initcalls) | 919 | 2,896 | | |
| the unit's own functions | 948 | 30,987 | | |
| `global_asm!` and the runtime module | 326 | 514 | | |

The 948 functions are 22,131 lines of C.

### 3.2 The functions, against the kernel's own Rust

Per 1,000 tokens:

| | ours, printed | after §4's rules | `rust/kernel` | drivers | Binder |
|---|---|---|---|---|---|
| `unsafe {` | 30.1 | 30.7 | 8.1 | 1.2 | 2.6 |
| `as` | 22.5 | 18.1 | 1.6 | 1.5 | 1.2 |
| raw pointer types | 16.6 | 15.3 | 3.6 | 0.4 | 0.9 |
| `&raw` | 12.7 | 7.7 | 0.5 | 0.1 | 0.3 |
| `wrapping_*` | 8.3 | 9.3 | 0.1 | 0.1 | 0.1 |
| `?` | 0 | 0 | 2.2 | 6.0 | 5.7 |
| `// SAFETY:` | 0 | 0 | 9.9 | 1.6 | 2.9 |

The rates of `unsafe` and `wrapping_*` do not fall because the rules remove other tokens faster than these.

What a kernel reviewer would say first, by the kernel's own guidelines and lints:

1. **No `// SAFETY:` comment** on any of 6,712 `unsafe` blocks. The guidelines ask for one on each, and
   `clippy::undocumented_unsafe_blocks` is on.
2. **Types and constants are restated** in each file, where the kernel has one `bindings` crate for all.
3. **`as` for everything.** `ptr_as_ptr`, `ptr_cast_constness`, `ref_as_ptr`, `cast_lossless` and `as_underscore` are on.
4. **No comment and no macro's name**; numbers where C has a name.
5. **C's `bool` is a `u8`**, compared with 0; `const` is lost on pointers.
6. **Not rustfmt's layout.** The printer breaks each `unsafe { x }` over three lines.

## 4. The rules, by gain over cost

Gains are over the 23 units. "Own" is the 948 functions, each rule tried alone; rules overlap, so the rows do not add up (§4.1 has
the sum). Size: S under one slice, M one or two, L three or more. "Proof" is what c2r must know.

| | rule | gain | proof | size | risk |
|---|---|---|---|---|---|
| 1 | **A table by its common element.** An array where one element stands more than half the time: `[x; N]`, then the others by index | statics 70,723 to 3,070 lines; 65,540 of them are two arrays of 4,096 in one unit | equal initializers, already evaluated | S | low: the object's bytes can be compared |
| 2 | **One crate for what headers define** (§5.8): types, their assertions, external names, header functions | −113,248 lines | same name, same text, defined in a header | L | medium: what is a unit's own must stay in it |
| 3 | **Dead shapes**: `do {} while (0)` (550), constant conditions (562), `else if` (154) | own −2,108, −913 and −330 lines | no `break` or `continue` of that loop; the condition a constant without effect | S | low; a folded branch may hold the only use of a name |
| 4 | **Null and truth values once**: `is_null()`, `null_mut()` (1,066 places), no double conversion (508) | own −266 lines, −665 casts | C's types | S | low |
| 5 | **A local declared where it gets its first value** (642) | own −615 lines, −5,407 tokens | no use before, no jump over it, same block | S | low: rustc refuses a mistake in scope |
| 6 | **A function pointer called by `.unwrap()(..)`, tested by `.is_some()`** (207) | own −600 lines | none: `null_call` is a panic in the kernel's profile too | S | low; the hosted profile keeps its signal |
| 7 | **A static by its name** (814) | own −426 lines, −6,505 tokens; perhaps less with today's tidy (§2) | not volatile, aligned | S | low |
| 8 | **Strings in place**, `c"..".as_ptr()` (446 uses, 521 statics) | −311 lines in functions, −525 in statics | no NUL inside, address not compared, not written | S | low; whether equal strings are one object is unspecified in C as well |
| 9 | **Labels only where needed** | 125 of 126 loop labels go | the jump leaves the innermost loop | S | none seen |
| 10 | **Generated items by macro**: export, parameter, `__setup`, initcall, module information | 398 items and 290 `global_asm!`, 2,697 lines, to about one line each (estimated) | the section and shape c2r already knows | M | low if the macro's expansion equals today's text |
| 11 | **Characters as characters**, `b'x'` (126) | −126 casts | a comparison of a plain char with a character constant | S | none for meaning; my prototype guessed from the value, c2r must ask how C spells it |
| 12 | **rustfmt's layout** (§8, KID-D4) | own functions 41,030 raw lines to 31,934 (both with blank lines) | none | S to M | none for meaning |
| 13 | **Guards by one line** (§5.4) | 118 of 120 cleanup guards, −636 lines, −4,580 tokens | the cleanup function and its lock, from the attribute | M | medium: order of release |
| 14 | **`container_of!` and `offset_of!`** instead of a number (76) | −26 lines; the member's name comes back | the subtraction came from `offsetof` of that type | S | low: the number is checked against the layout |
| 15 | **C's `bool` as `bool`** | 642 tests lose `!= 0`; up to 254 casts; 87 results, 47 parameters | C's type is `_Bool` | M | **high**: a byte other than 0 or 1 is undefined behaviour in Rust (KID-D5) |
| 16 | **`*const T` for C's `const T *`** | 301 of 1,215 pointer parameters | C's type | M | low; some new casts, not counted |
| 17 | **C's `long` as `isize`/`usize`**, and names `c_int`, `c_ulong` as `rust/ffi.rs` has them | up to 274 casts | C's type and the target | M | low on a 64-bit target; wrong as a general choice elsewhere |
| 18 | **Macros and constants by name** (§5.6) | about 15,500 tokens; 1,626 uses of constants and 1,217 calls | our preprocessor's record, and the expansion compared | L | medium: many macros have no Rust shape |
| 19 | **Comments** (§5.7) | 1,187 inside functions, 376 functions with one above | positions from our own preprocessor | M | low for meaning |
| 20 | **References for parameters** (§5.1) | at most 740 of 5,813 `unsafe` blocks go, 512 shrink | every caller | L | high |
| 21 | **`unsafe` blocks joined** (1,215 statements in 391 runs) | −958 blocks, **+710 lines** | adjacent statements | S | hides which operation is the unsafe one (KID-D6) |
| 22 | **Counted loops as `for`** | 20 loops of 52 candidates, −40 lines | bound and counter not written, counter not used after | S | low; hardly worth it |
| 23 | **`Result` for error codes** (§5.3) | 41 static functions, 87 returns | every caller, every return | L | high |
| 24 | **List walks as iterators** (§5.5) | 33 walks | the macro's name (18), and what the body does to the list | M | medium |

### 4.1 The rules together

| the own functions | lines | tokens | `unsafe` blocks | casts |
|---|---|---|---|---|
| as printed | 30,987 | 212,255 | 6,712 | 5,015 |
| rules 3 to 7, 11, 22 | 25,850 | 183,544 | 6,624 | 4,047 |
| and 21 | 26,492 | 182,454 | 5,813 | 4,047 |
| and 8, 9, 13, 14 | 25,517 | 175,440 | 5,607 | 3,307 |

The third row also joins a few statements the earlier rules made adjacent. Without rule 21 the last row would be shorter and hold
more blocks; that variant was not measured. The header functions, once each, go from 7,921 to 6,833 lines.

**The whole text**: about 250,000 lines become 62,077 (measured class by class), or about 60,000 with rule 10 (estimated).

### 4.2 What was built, measured (kidiom-1226)

Rules 1, 3 to 9 and 11 are in c2r (SPEC §15.41, §15.48). Measured on three of the 23 units, `lib/vsprintf.c`, `8250_port.c` and `printk.c`:
357 own functions. Before: rule 1 switched off (`C2R_FAULT=table`). After: a later state of the kernel's branch. Both
cut to what the object can hold (SPEC §15.40), so the totals are not those of §2; other slices' changes to c2r between the two commits
are in the figures too. Lines are rustfmt's.

| | before | after | the prototype's forecast for these units |
|---|---|---|---|
| statics, lines (rules 1 and 8) | 69,047 | 1,162 | - |
| own functions, lines | 12,911 | 11,207 | 11,046 |
| own functions, tokens | 84,413 | 74,737 | 74,529 |
| own functions, casts | 2,139 | 1,766 | 1,749 |
| own functions, `unsafe` blocks | 2,729 | 2,635 | 2,679 |
| header functions, lines | 8,207 | 7,283 | - |
| loops with a label | 279 | 5 | - |
| strings in statics of their own | 171 | 27 | - |

- The forecast is the prototype of §2 with the rules built here and one not asked for, the unused value of `x++`; it leaves out rules 8 and 9.
- What is left: 70 null pointers that keep their type (an argument's, a block's value), 5 constant conditions whose branch would give a
  value no type, 27 literals (used at two places, or with a NUL or a byte outside ASCII).
- printk alone, read and printed without its round trip: 3.5 to 4.5 minutes and 2.0 GiB. With its tables written out it took 2.8 GiB
  (that run made the round trip too, so the two are not a pure comparison).
- All three units compile, and define the same global symbols as gcc's objects. None was linked into a kernel or booted.
- rustc's time was not measured.

## 5. The parts the brief asks about

### 5.1 Raw pointers by role

The 948 functions have 1,274 raw pointer parameters. What each does with its parameter:

| role | parameters | a safe shape |
|---|---|---|
| only passed on (251 are `char` or `void`) | 416 | follows the callee |
| one object, used here alone | 212 | `&T` or `&mut T` |
| one object, also passed on or copied | 191 | the same, if the callee does not keep it |
| indexed | 113 | a slice, if the length is known |
| compared, or another use | 87 | none |
| unused | 76 | none needed |
| kept: stored or returned | 73 | none without a lifetime |
| moved by itself (a cursor) | 50 | a slice; measured before and not built (§15.7.2) |
| written, never read (an out parameter) | 48 | a returned value |
| `void` or `char` seen as another type | 8 | none |

**An owned allocation is rare in these units**: 31 calls that allocate and 23 that free. REFS-OWNERSHIP.md found 254 of 283
candidates for `Box` held back in a friendlier corpus, so nothing is to be won there now.

**The ceiling of references.** 433 parameters in 381 functions stand for one object and 1,549 of 4,009 dereferences go through
them, yet only 740 of 5,813 blocks would vanish. And c2r may use only the static functions of an object build (§15.7.2), because
the callers of the others are not in sight. Of the two "one object" rows, 209 parameters belong to static functions whose address
is not taken. In the kernel a reference also claims more than C does: that no interrupt handler or other processor writes the
object meanwhile. **C does not state that, so c2r cannot prove it from the unit.** A shared structure would need a wrapping like
`rust/kernel`'s `Opaque`, whose content is again reached through a raw pointer, so fewer than the 740 blocks would go.

### 5.2 Casts

5,015 in the own functions. By kind: integer to integer 2,009; pointer to integer 702; to `usize` 545; a string's address 449;
from a byte pointer 272; `bool` to `u8` 254; to a byte pointer 237; null 178; `bool` to `i32` 124; an array to its first element
120; between other pointers 55; integer to pointer 43. The other 27 were not classed.

After the rules of §4, 4,047 before strings and guards. What then remains of the integer casts is C's own promotion made visible:
371 make an index a `usize`, 248 widen only to test bits, 178 narrow an operation's result. The 248 can go by testing in the
narrow type when the mask fits it, which is provable. That rule was not tried.

### 5.3 Error pointers and error codes

C writes 159 returns of a negative error constant, in 88 functions; in the Rust they are numbers. Counted on the Rust, by the
number, 92 functions return one: 41 static, 15 whose address is taken, 36 external. There are 24 uses of error pointers.

- **The constant's name** (`-EINVAL`) is rule 18's, costs nothing in meaning, and is most of what a reader wants.
- **`Result<()>` inside, a number at the border** is the kernel's idiom (`to_result`, `from_result`). For a static function whose
  returns are 0 or a negative constant or another such function's result, it can be proved. That is at most 41 functions, every call
  site changes, and it only reads better where `?` follows. I would leave it until the names are there.

### 5.4 Locks and cleanup guards

C has 87 uses of `guard`, `scoped_guard` and `__free`, and 197 calls that lock or unlock by hand.

- c2r prints C's cleanup as a drop guard (K3-D20): the right semantics in ten lines. For 86 guards the handler unlocks; 32 more
  belong to a second variable of the same macro whose handler is empty. **One macro or type per lock class in the shared crate
  makes each one line.**
- **Locks by hand should stay by hand.** A `Guard` that owns the data, as in `sync::lock`, needs to know which data a lock
  protects. C says so only in comments and in `__guarded_by`, where it is present.

### 5.5 Loops over lists

33 uses of the `for_each` family and 96 of `container_of` and its kin. After `-E` a walk is an ordinary loop with a subtraction,
which rule 14 makes readable. An iterator over raw pointers in the shared crate is possible once the macro's name is known; the
safe `List` of `rust/kernel` is another data structure and cannot stand over C's lists.

### 5.6 Macros' names

The own functions are 94,817 tokens as C writes them, 163,101 after `-E` and 206,479 in Rust. (The last counts the 906 functions
that could be paired with their C.) **Expansion costs as much as translation.** For 699 functions the preprocessor adds less than
half; 63 functions more than triple.

What has a Rust shape:

- a constant: `const`, with the type its uses need. 1,626 uses of 552 names, and 376 uses of 110 enumerators. The enumerators
  need no preprocessor: they reach c2r as `core.enum-ref`, and it prints the value;
- a macro that is an expression or a statement: `macro_rules!`.

The proof can be mechanical: expand the printed macro with Arbace's own Rust front end and compare it with the text c2r prints
today for that call. Equal, the name is used; else the expansion stays, with the reason counted. 514 of the locals that remain
after the other rules are macros' own (`__x`), and they would go with their macros.

### 5.7 Comments

The C files have 1,914 comments in 9,087 of 32,864 lines; the Rust has none. They can be carried by position: the one above a
function, and the one before or behind a statement. A comment inside an expression, or in a macro's body, is lost and counted.

**`// SAFETY:` is a different thing**, a reason a person gives. c2r knows facts, not reasons: "C reads through `p` here" is true,
"`p` is valid" is not known. A comment made up from facts must not read as a proof (KID-D7).

### 5.8 Repeated header types: one crate, or one a unit

The measurement speaks clearly for sharing:

- 5,920 type definitions are 1,075 names, 92 of them in one unit only. **No two units disagree**: 46 names have more than one text,
  each time because a pointer to an incomplete structure is a byte pointer in one unit and typed in another. Declaring the
  incomplete structure as an opaque type cures this, and is bindgen's way too.
- 1,186 external declarations are 911 names, without a conflict.
- 4,138 header functions are 1,321 names. 32 have several texts: 22 differ only by the name of their unit's assembler shim, 7 by
  a macro's running number, one by both kinds or an incomplete type, one by a folded constant, one because an array's size is
  known in one unit and not in the other.
- **One header function owns a mutable static of its unit.** C has one such object per unit, so that function stays in the unit.

Rules for the shared crate: a definition goes there when it comes from a header and its text is the same in each unit that has
it; else it stays in its unit. Over 539 units there will be real conflicts (a header read under other macros), and then the unit
keeps its own copy. A header function stays `#[inline]`, so that each object remains one that can replace its C object alone
(§15.15). The assertions stand once, in the crate; the kernel's bindgen runs with `--no-layout-tests`, but ours are the proof that
the layout is C's, and 11,193 lines is a fair price.

### 5.9 Generated names

2,833 locals: 587 are c2r's own (`c2r_*`), 520 the macros', the rest C's. After the rules 346, 514 and 1,683. Of the statics, 521
are numbered strings (rule 8). The remaining `c2r_*` hold a value that C evaluates once and Rust would twice; they need a better
name, not removal.

`static mut`: 265 of 282 statics. In 6 internal ones nothing in the unit writes the object or takes its address for writing, and
12 external ones are the same as far as the unit shows. 30 are `const` in C. Only C's `const` proves anything here (K3-D12 is open).

## 6. Three functions, before and after

The C is Arbace's own, written for this note. **Printed** is c2r's text of 12-25, formatted by rustfmt. **Rules** is what the
prototypes of §4 make of it without help. **Aim** is written by hand: what rules 14 to 19 would add.

Lines of each function, C / printed raw / printed and formatted / rules / aim: 14 / 32 / 17 / 17 / 17, then 16 / 29 / 19 / 17 / 15,
then 15 / 38 / 26 / 14 / 14. All three Rust files pass rustc 1.99.1's checker (metadata only). They were not run.

### 6.1 A scan of a string, an out parameter, an error

```c
/* Reads "on" or "off", whatever blanks stand before. */
int parse_switch(const char *s, bool *on)
{
	while (*s == ' ' || *s == '\t')
		s++;
	if (s[0] == 'o' && s[1] == 'n') {
		*on = true;
		return 0;
	}
	if (s[0] == 'o' && s[1] == 'f' && s[2] == 'f') {
		*on = false;
		return 0;
	}
	return -EINVAL;
}
```

Printed:

```rust
pub unsafe extern "C" fn parse_switch(mut s: *mut u8, on: *mut u8) -> i32 {
    while unsafe { *s } as i32 == 32 || unsafe { *s } as i32 == 9 {
        s = s.wrapping_add(1usize)
    }
    if unsafe { *s } as i32 == 111 && unsafe { *s.wrapping_add(1usize) } as i32 == 110 {
        unsafe { *on = 1 }
        return 0;
    }
    // the second test alike
    -22
}
```

Aim (the rules alone give the characters; `*const`, `bool` and the constant's name need 16, 15 and 18):

```rust
// Reads "on" or "off", whatever blanks stand before.
pub unsafe extern "C" fn parse_switch(mut s: *const c_char, on: *mut bool) -> c_int {
    while unsafe { *s } == b' ' || unsafe { *s } == b'\t' {
        s = s.wrapping_add(1);
    }
    if unsafe { *s } == b'o' && unsafe { *s.wrapping_add(1) } == b'n' {
        unsafe { *on = true };
        return 0;
    }
    // the second test alike
    -EINVAL
}
```

### 6.2 A walk of a list under a lock

```c
int count_open(void)
{
	struct link *l;
	int n;

	take(&shelves_lock);
	n = 0;
	for (l = shelves.next; l != NULL; l = l->next) {
		struct shelf *s = container_of(l, struct shelf, node);

		if (s->flags & SHELF_OPEN)
			n++;
	}
	give(&shelves_lock);
	return n;
}
```

Printed:

```rust
pub unsafe extern "C" fn count_open() -> i32 {
    let mut l: *mut link = core::ptr::null_mut::<link>();
    let mut n: i32 = 0;
    unsafe { take(&raw mut shelves_lock) }
    n = 0;
    l = unsafe { shelves.next };
    while l as usize != core::ptr::null_mut::<u8>() as usize {
        let s: *mut shelf = {
            let __p: *mut u8 = l as *mut u8;
            __p.wrapping_sub(16usize) as *mut shelf
        };
        if unsafe { (*s).flags } as i32 & 16 != 0 {
            n = n.wrapping_add(1)
        }
        l = unsafe { (*l).next }
    }
    unsafe { give(&raw mut shelves_lock) }
    n
}
```

Aim:

```rust
pub unsafe extern "C" fn count_open() -> c_int {
    unsafe { take(&raw mut shelves_lock) };
    let mut n: c_int = 0;
    let mut l = unsafe { shelves.next };
    while !l.is_null() {
        let s = container_of!(l, shelf, node);

        if unsafe { (*s).flags } & SHELF_OPEN != 0 {
            n = n.wrapping_add(1);
        }
        l = unsafe { (*l).next };
    }
    unsafe { give(&raw mut shelves_lock) };
    n
}
```

### 6.3 A call through a table, a message, a flag

```c
int open_shelf(struct shelf *s, unsigned int mode)
{
	int ret;

	if (!s->ops || !s->ops->open)
		return -ENOENT;	/* nothing to open it with */
	ret = s->ops->open(s, mode);
	if (ret < 0) {
		if (noisy)
			report("%u: refused, %d\n", s->id, ret);
		return ret;
	}
	s->flags |= SHELF_OPEN;
	return 0;
}
```

Printed:

```rust
pub unsafe extern "C" fn open_shelf(s: *mut shelf, mode: u32) -> i32 {
    let mut ret: i32 = 0;
    if !(unsafe { (*s).ops } as usize != 0)
        || !match unsafe { (*(*s).ops).open } {
            None => false,
            _ => true,
        }
    {
        return -2;
    }
    ret = match unsafe { (*(*s).ops).open } {
        Some(c2r_g1) => unsafe { c2r_g1(s, mode) },
        None => c2r_rt::null_call(),
    };
    if ret < 0 {
        if unsafe { (&raw const noisy).read() } != 0 {
            'l1: loop {
                unsafe { say(&raw const c2r_str_0 as *mut u8, (*s).id, ret) };
                break 'l1;
            }
        }
        return ret;
    }
    unsafe { (*s).flags = ((*s).flags as i32 | 16) as u16 }
    0
}
```

Aim (its shape comes from the rules alone; the names, the comment and `|=` do not):

```rust
pub unsafe extern "C" fn open_shelf(s: *mut shelf, mode: c_uint) -> c_int {
    if unsafe { (*s).ops }.is_null() || unsafe { (*(*s).ops).open }.is_none() {
        return -ENOENT; // nothing to open it with
    }
    let ret = unsafe { (*(*s).ops).open.unwrap()(s, mode) };
    if ret < 0 {
        if unsafe { noisy } {
            unsafe { report!("%u: refused, %d\n", (*s).id, ret) };
        }
        return ret;
    }
    unsafe { (*s).flags |= SHELF_OPEN };
    0
}
```

It is still C in Rust's clothes: every access is `unsafe`, and nothing says why it is sound.

## 7. An order of work

1. **Tables** (rule 1), one small slice, for its size alone.
2. **The plain rules** (3 to 9, 11, 14), two slices, each rule with a fixture of its own and a mutant that breaks its condition. The
   samples of c2r-idiom show the effect outside the kernel, as the rules hold for all C.
3. **The shared crate** (2, with 10 and 13), three to four slices, before many more units are translated: with 518 units to come,
   each printed the old way is printed again later. It may also shorten rustc's time per unit; that was not measured.
4. **Types** (16, 17, and 15 if ruled), one or two slices, best together with the crate, as they change every signature.
5. **Names and comments** (18, 19), after kpp-1226's stream equals gcc's on all units. Enumerators can go first, without it.
6. References, `Result` and iterators only then, and by measure.

**How each step is judged**: the 23 units printed and compiled again, their symbols the same, the transcript the same with the Rust
mutant still failing, and c2r's own fixtures. For rules 1, 2, 9 and 12 rustc's object code should stay the same, which is a
stronger check and cheaper than a boot; whether it does was not tried.

**Two things to mend besides**, found on the way:

- SPEC §15.3 says that a pointer to const is `*const T`. c2r prints `*mut T` "whatever C's const" (its own header says so). One of
  the two is to change; rule 16 would make the SPEC true. (Mended since: §15.3 says `*mut T`, and names rule 16 as the way to print the other.)
- c2r-idiom's record fails when the operations inside `unsafe` rise (IDM-D4). Rule 21 raises them on purpose, so the two contradict
  each other as they stand.

## 8. Decisions (none ruled)

- **KID-D1, header definitions.** (a) One shared crate, a unit's own copy only where the texts differ (recommended). (b) One crate
  a unit, as now: simplest, and each unit stands alone. (c) The kernel's own `bindings`: no proof that it is the C this unit
  read, and it lacks many of the types.
- **KID-D2, layout assertions.** (a) Once, in the shared crate (recommended). (b) In each unit. (c) None, as the kernel does.
- **KID-D3, macros by name.** (a) Only where the expansion is proved equal to today's text, the others counted by reason
  (recommended). (b) A table by hand for the common ones: quicker, but a rule for particular files and no proof. (c) Never.
- **KID-D4, layout.** (a) repr/rust's printer keeps a short block on one line, and the published text is passed through the pinned
  rustfmt (recommended). (b) rustfmt alone, which makes the printer's text and the published one differ more. (c) A full rustfmt of
  our own: large, no gain in meaning.
- **KID-D5, `_Bool`.** (a) `bool` for locals, parameters and results; `u8` in structures and statics, which others may write
  through a pointer (recommended). It keeps the undefined case at a conversion c2r prints. The gain is then smaller than row 15's,
  and was not measured. (b) `bool` everywhere, as bindgen does. (c) `u8` as now.
- **KID-D6, joining `unsafe`.** (a) No (recommended): it adds lines, and one block then holds several operations, each with a
  reason of its own. (b) Yes, and IDM-D4's measure changed.
- **KID-D7, `SAFETY` comments.** (a) None generated; the crate's head says in one sentence that the text is a translation and
  rests on the C's own validity (recommended). (b) The fact c2r knows at each block, worded as a fact. (c) A formula at each block to satisfy
  the lint: it would claim what nobody checked.
- **KID-D8, `Result`.** (a) Not now (recommended). (b) For the static functions of §5.3.

## 9. Not established

- That a rewritten unit boots (three compile: §4.2); the time rustc would take with a shared crate.
- How often the rule for statics still applies in the 16 larger units with today's c2r.
- How many types will differ between units over all 539.
- How many of the 293 macros called have a Rust shape that can be proved equal.

## 10. The shared crate, a design (rule 2, KID-D1 and KID-D2 as recommended; built since as the prototype of §11)

### 10.1 The shape

c2r prints a unit whole, as now. A second step, the **factoring**, takes the printed forms of all units and gives one crate, `c2r_headers`,
and a shorter text for each unit. It works on forms and translates nothing. So the whole text of a unit stays what it is
today: the text that is judged, and the text a unit alone is compiled from.

An item goes to the crate when all of these hold:

1. **It comes from a header**: the C declaration's position names another file than the unit's own.
2. **It leaves nothing to link.** The crate holds types, their `Copy` and layout assertions, constants, `extern` declarations and functions
   that are `#[inline]` or `#[inline(always)]`, whose code rustc makes in the crate that calls them. c2r prints most header functions with
   neither: they get `#[inline]`, and so do the functions of `c2r_rt`. (Not so since 2026-12-27: §11.5, KID-D17.)
3. **All it names is in the crate too**, or in `core`. A type and a value may have one name (C's tags): the two are looked up apart.

So these stay in the unit: a static, mutable or not (C has one object a unit); a function that names such a static; a header function that is
`noinline` or has a section, whose code would be in the crate's object; one whose asm goes through the unit's C shim, as the shim's name is
the unit's (22 of the 32 functions with several texts; the assembler printed as `asm!`, §15.32 of the SPEC, lowers this number).

A unit then begins with `use c2r_headers::{..}`, naming what it uses. A glob would be shorter, but a name of the unit's own would hide the
crate's silently, and the list is also the unit's key (§10.4).

### 10.2 The driver and the link

- The crate is compiled first, once, as an `rlib` with the options of the units (target, `panic`, code model, the mitigations: rustc
  refuses crates that differ in some of them, and an object that differed in the others would be wrong in silence). Units get
  `--extern c2r_headers=PATH` and are independent of each other as now.
- **The kernel's link does not change.** A unit's object replaces its C object, and the crate's own object is linked nowhere. That is what
  condition 2 is for, and it is checked: no unit's object may have an undefined symbol of `c2r_headers`. The check is by name (`nm -u`)
  and needs no kernel.
- Units whose options differ (an object of the early boot, built without some mitigations or for another code model) need a crate of
  their own options. The crate's key holds the options; the driver makes as many as there are sets. How many sets the 539 units have
  was not counted.

### 10.3 Two units that see one header differently

A macro set before the include, or a type completed in one unit only, gives one name two texts. The rules, in this order:

1. **An incomplete type is an opaque type** (`#[repr(C)] pub struct x { _p: [u8; 0] }`), not a byte pointer. This cures the 46 types known
   to differ. A unit that completes the type and one that does not still differ in this item, and then the complete one is the
   crate's: a pointer to it is the same pointer, and the unit that knows less names nothing of its members.
2. **A name whose texts still differ**: the crate holds one, chosen **once**, when the second text first appears, and written down in a table
   beside the crate: the text in which the most types it reaches are complete (equal: the one with the smaller digest). Units that come later do
   not change the choice, or a new unit could change the texts of old ones. Each other unit keeps its own copy, and with it its own copy of everything that names it, by condition 3. A structure is laid out as
   that unit's C lays it out, and its own assertions hold that.
3. **Never two texts under one name in the crate, and never a `cfg`**: the unit's macros are gone after the preprocessor, and a condition put
   back from outside would be a guess.

Compared are the forms after the names c2r counts itself (`c2r_t3`) are numbered from one in each function, and the macros' running numbers
(7 of the 32) as well. Between units nothing breaks when types differ: they meet only at C symbols, by address and by C's calling convention, as they
do in C.

### 10.4 Keys, and what a change of a header means

- c2r's store keeps a function by what its translation asked for (SPEC §39.7). It is not touched: a header's change reaches the functions that
  asked for the changed fact, and no others.
- **An item's digest** is that of its form and of the digests of all it names (a cycle through pointers: the group's digest once).
- **The crate's key**: the items' digests, the options, rustc's pin. **A unit's object key**: its short text, the digests of the items in its `use` list, the
  options, rustc's pin. The whole crate is *not* in it. A new member in a structure thus compiles again the crate and the units that
  reach this structure, and no other; for a structure all units reach that is all units, as in C.
- rustc itself does not promise this: it sees one changed crate. The claim that an object depends only on the items it reaches is ours, so
  it is tested: after a change, the units kept are compiled once anyway and their objects compared.
- **The crate grows with the units.** Every header item that meets the conditions goes there, also one used in a single unit (92 types of
  1,075). Otherwise the second unit that uses it would change the first one's text. A new unit that brings a second text of a name changes no
  other unit: the table of §10.3 holds the choice.

### 10.5 A unit alone, and how it is judged

- `c2r-objects` prints the whole text as now; nothing asks for the crate. Fixtures, `c2r-objects-judge` and a first look at a new
  unit work without it.
- The factored form has a judge of its own: for each unit, the object from the short text and the crate against the object from the whole text.
  First the same global symbols, sections and undefined names, then the same code, function by function (their order may differ), and the same data.
  Both are compiled for this with `-Zlocation-detail=none`: `f.unwrap()` stores its file and line, which differ between the two texts.
- The forms can be checked without rustc: the short text with the crate's items put back must be the whole text, item for item.
- Mutants: an item with two texts taken as one; a header's static moved to the crate; a `noinline` function moved there; a unit's own copy
  dropped while something of its own names it.

### 10.6 The slices

| slice | what | size | done when |
|---|---|---|---|
| H1 | the factoring over forms, the conditions of §10.1, the putting back; fixtures of three small units and a header read under two macros | M | the putting back is equal on the fixtures and on the 23 units; the mutants are refused |
| H2 | opaque types for incomplete ones; c2r's own numbers and the macros' made regular | S | types with two texts among the 23 units: 0; functions: those of the shims only |
| H3 | the judge with rustc: `rlib`, `--extern`, the objects compared; rustc's time with and without the crate | M | fixtures equal; the time beside the survey's guess |
| H4 | digests and keys, the test of the units kept | M | one member added in a fixture's header: only the units that reach it are compiled |
| H5 | the demo's driver (its own repository): the crate by option set, 23 units linked and booted | S to M | the transcript the same, the Rust mutant failing |

H3 asks the question on which the rest depends, whether the code stays the same, so it was tried first, by hand (a script over the printed text, no
code of Arbace's): `lib/vsprintf.c`, `8250_port.c` and `printk.c`, the demo's compile options, one crate.

| | whole texts | short texts | the crate |
|---|---|---|---|
| lines, as printed | 49,883 | 31,104 | 11,218 |
| rustc, user and system time, the middle one of three runs | 15.4 s | 9.7 s | 3.3 s |

- **The code is the same**: all 304 functions instruction for instruction with their relocations, the global symbols, the undefined ones, the sections'
  sizes and the five data sections compared. `#[inline]` on the header functions changes nothing by itself either (today's texts against the same with it).
- **The crate's object is empty.** At the first try it was not: three division functions of `c2r_rt` had no `#[inline]`, and the check of §10.2 showed them.
- rustc is quicker by about a third a unit, seconds beside the minutes c2r needs for it. The gain is the reader's, not the build's.
- The short texts are still long: 26 names had two texts, and with them 436 items that name them stayed in the units. H2 is what shortens them.
- Not tried: a unit with other options, a link, a boot, more than three units.

So the design stands, and H1 and H2 come next; H3 as a judge of `core-kernel` after them. **If a later unit's code differs in more than order, stop
there** and keep the crate for reading only.

### 10.7 Decisions of this design (KID-D9 to D12: each (a) confirmed as built by the user, 2026-12-27)

- **KID-D9, where an item of a single unit goes.** (a) To the crate, if it comes from a header (recommended: texts stay stable as units are
  added). (b) To the unit until a second one uses it: a smaller crate, but adding a unit changes others.
- **KID-D10, a name with two texts.** (a) One in the crate, chosen once by the complete types, the others' in their units (recommended; first it was the
  majority's, which a new unit could turn). (b) In every unit that uses it:
  simpler and never turns, but one odd unit takes a common structure, and all that names it, out of the crate. (c) Two modules in the crate: all text in one
  place, but a reader must know which module a unit's name means.
- **KID-D11, a unit's object key.** (a) The items it reaches, tested as in §10.4 (recommended). (b) The whole crate: nothing to prove, but any
  header change compiles all units.
- **KID-D12, what is published.** (a) The crate and the short units (recommended: the gain is for the reader). (b) The whole texts, the crate only for the build.

## 11. The shared crate, a prototype (2026-12-26, branch kshare-1226; KID-D9 to D17 as built, and the demo's use of it: the user, 2026-12-27)

`arbace.kernel.c2r.crate` is slices H1 to H3 of §10.6 as a prototype, under KID-D9 to D12 (a). The crate is named `kernel`. c2r keeps a unit's forms and
where the C declares its names (`C2R_SHARE=1`, `arbace.kernel.c2r.share`) and prints an incomplete type as a type of its own (`C2R_OPAQUE=1`,
§11.2). Without the two switches c2r prints what it printed. The fixture is `test/core/kernel/share/` (one header, three units).

### 11.1 What the units hold and what the crate

Two sets of ten units that have booted, each unit printed by c2r as today and once more with opaque types, factored, and compiled with the demo's options:
in the demo's own configuration (`-Os`; `lib/` rbtree, klist, kobject, idr, string_helpers, scatterlist, `mm/` interval_tree, mempool, mmap_lock, pgtable-generic), and
in Alpine's (`-O2`, more than one processor, `ibt`, return thunks, padding before functions; `lib/` extable, find_bit, flex_proportions, lockref, once, plist, rbtree,
refcount, siphash, timerqueue). A set has a crate of its own (§10.2).

| | today's texts | short texts | the crate | together |
|---|---|---|---|---|
| demo's ten: lines | 50,171 | 10,610 | 14,163 | 24,773 |
| `unsafe` blocks | 2,150 | 1,602 | 361 | 1,963 |
| rustc, user and system time | 15.2 s | 3.7 s | 3.5 s | 7.3 s |
| Alpine's ten: lines | 21,738 | 5,840 | 8,155 | 13,995 |
| `unsafe` blocks | 814 | 617 | 188 | 805 |
| rustc, user and system time | 7.2 s | 2.5 s | 2.5 s | 5.0 s |

- **The objects are the same**, in both sets and for all twenty units: every function instruction for instruction with its relocations (120 functions in Alpine's set, 176 in
  the demo's), in the same order; the same global and undefined names; every other section with its relocations, among them `__bug_table`, `__ex_table`,
  `.altinstructions` and the entries' padding. The crate's object holds no code and no data (at `ibt` the 32 bytes of its property note), and it is linked nowhere.
- **The putting back is the same** for all twenty: a unit's short text and the crate give back every item of the whole text.
- No header function of these twenty writes `__bug_table` itself: the entries there are the units' own. The fixture has one that does, inlined
  three times from the crate: the same entries. One that names its file (`WARN` as the kernel writes it) has a string, a static, and stays in the unit.
- What stays in a unit is its own: of 1,823 functions of the demo's ten 268 are left, 252 of them the units' own; 7 have another text than the crate's, 9 name one of
  these or a function the unit itself defines. In `mm/mmap_lock.c` 170 lines are left of 9,074.
- A guess for all 382 units of the demo's kernel, from their texts (1,894,885 lines): their 74,684 structures are 1,892 different ones, and the structures with their
  assertions are 879,181 lines, the accessors 200,743, the functions that two units or more share 99,176. So about three fifths would leave the units, for a crate of some
  40,000 lines.

- The factoring's faults are each seen on the fixture: one text for two (`share-texts`: not put back, and rustc refuses), what an item names not asked (`share-names`:
  rustc refuses), asked by name alone (`share-mixed`: rustc refuses), a function never inlined in the crate (`share-noinline`: the unit's object lacks it, the crate's
  has it). A function with a section of its own is no fault there (`share-placed`): rustc makes it in the unit, at its place; the prototype still leaves it in the unit.
  (Since KID-D17 `share-noinline` is no fault either: rustc makes the function in the unit, the same code under the crate's name, and the crate's object stays empty. Both kinds could go
  to the crate, 913 functions of K0's; not done.)

### 11.2 What the prototype taught

- **An incomplete type as its own name is what makes the crate possible.** `struct room { c2r_unseen: [u8; 0] }` where C has only `struct room;`. Before it
  a pointer to it was a byte pointer in one unit and `*mut room` in another, and through structures that point to each other nearly every type had
  two texts. c2r needed a change in one place (`pointee`); its casts follow by themselves. The whole texts of ten units grew by 4 %, their code did not change.
- **A type the unit's own file completes goes to the crate when a header points to it.** §10.1 put it in the unit ("it comes from the unit's file"), and with
  it every header structure and function that names it. Now that unit gives the crate the members, and the others name the same type.
- **`unsafe impl Sync` is no part of a type's text.** c2r writes it where a unit has a static of the type. Taken as a difference it cut two structures
  of the kernel's, and 546 types behind them, out of the crate. No unit can say it of another crate's type, so the crate says it when one unit asks.
- **An item goes in as one unit holds it whole**: all it names must be the crate's item in that very unit. Asked by name alone, a structure of one unit was
  laid out with a member's structure of another; its assertion refused the crate (fixture, `share-mixed`).
- **Of two texts the first one stays** (KID-D10 (a), sharper): of equally complete texts the crate keeps the one of the unit that came first, not that of the smaller
  digest, so that a new unit never turns a choice.
- **A unit that defines a function the headers call keeps those header functions.** In the crate they would call it through the symbol, in the unit directly.
- **The second texts left are c2r's own**: `__builtin_constant_p` in a header's function, answered by the calls of each unit, gives the function one
  parameter more in one unit than in another, or a `return` less. If c2r asked once for all (the parameter always there), they would be one.
- **Accessors of bit-fields are printed for every field of every structure, called or not.** In the prototype's crate 488, called 8. In the 382 units of
  the demo's kernel they are 200,743 of 1,894,885 lines. Printing the called ones needs no crate and no ruling on it.

- **A function left to C is the crate's too, where a header gave it** (kshare-1226, 2026-12-27; KID-D16). Its name held the unit's (`c2r_asm_UNIT_NAME`), so the header functions
  that call it were another text in every unit. c2r now writes beside a unit's forms what each entry of its shim is made of (`ID.shared.edn`: the texts of the functions, enumerations and
  typedefs it reaches, those of the structures, and whether it reaches a static object or a function of the unit's Rust) and a shim of the entries that hold nothing of the unit's
  (`ID.shared.c`). An entry of one text in two units is the crate's `c2r_asm_kernel_NAME`, compiled once from `kernel.UNIT.shim.c` with the command of the unit that gave it; the units'
  own shims leave it out as they do one the Rust does not call. An entry of another text, one that reads another structure, and one of the unit's own function stay in the unit, under the
  unit's name. The fixture has each of these cases; its nine entries are the same code as in the units' own shims, with the functions they call.
  Mutants: `share-shim-types` (the structures not compared: `tally.c`'s entry reads the wrong place, seen in its code), `share-shim-lost` (no shim of the crate's: five entries missing).
  `share-shim-own` (a unit's own function under the crate's name) is no fault, only another place: the texts are compared all the same.
  A function of the shim with a static object in a block (`static int given;`) is no part of the crate: gcc gives each unit an object of its own, and one shim for all counted in one (kadv-1227, `shelf_given`; fault
  `share-shim-static`).

### 11.3 Twenty functions, and what each would need

From the texts of the 382 units: 1,723 functions stand in two units or more (accessors left out), 1,282 of them `unsafe`. How each uses its pointers, a pointer handed on judged by the
function that gets it (read from the text by a script, so a first sorting and no proof), and how many `unsafe` blocks of all units are one call of such a function:

| what it does | functions | blocks that call one |
|---|---|---|
| takes no pointer and follows none: machine statements, C symbols, functions alike | 183 | 4,593 |
| takes none, follows one it got elsewhere | 37 | 374 |
| follows its pointer and no more: a reference could stand there | 663 | 7,263 |
| steps it: a slice, with a length | 5 | 326 |
| casts it | 141 | 2,294 |
| keeps or returns it | 123 | 1,352 |
| hands it to C | 130 | 1,091 |

Together 17,293 of the 77,698 blocks, so **22 % of the units' `unsafe` hangs on functions that would now stand once**. The rest are members followed (17,812), calls of functions no other unit holds
(11,995) and of C's (10,010), statics (7,171) and machine statements (4,612), as far as a block's beginning tells. Moving a function to the crate removes no `unsafe` at its callers; changing it there does, in all units at once.

The twenty of these most called, `unsafe` today (one processor's configuration, in which a lock's functions do not touch the lock):

| function | units | calls | what it would need |
|---|---|---|---|
| `get_current` | 95 | 827 | nothing for `fn` instead of `unsafe fn` (it takes nothing, gives a raw pointer); then a value that lends `&task_struct` |
| `__preempt_count_add` | 144 | 491 | nothing for `fn`; better a guard, made here and ended by its `Drop` |
| `arch_test_bit` | 125 | 449 | the bitmap as `&[AtomicU64]`: a length, which the C does not pass; for a number below 64 `&AtomicU64` |
| `__preempt_count_dec_and_test` | 141 | 437 | the guard's `Drop` |
| `set_bit` | 63 | 399 | as `arch_test_bit`; `&`, not `&mut`: others write the word too |
| `spin_unlock` | 49 | 356 | the guard's `Drop` |
| `_test_bit` | 80 | 257 | as `arch_test_bit` |
| `spin_lock` | 49 | 242 | `&spinlock`, the lock's word an atomic inside; gives the guard |
| `arch_local_irq_save` | 88 | 232 | nothing for `fn`; a guard that remembers the flags |
| `_kzalloc_noprof` | 61 | 218 | nothing for `fn`: sizes in, a raw pointer out; `Option<NonNull<u8>>` says the null |
| `arch_local_irq_enable` | 112 | 195 | stays `unsafe`: what is kept from interrupts by their being off would be open; the guard's `Drop` in its place |
| `arch_local_irq_disable` | 113 | 193 | nothing for `fn` |
| `arch_local_irq_restore` | 88 | 191 | the guard's `Drop`, as `enable` |
| `instrument_atomic_write` | 108 | 168 | nothing for `fn`: in this configuration it follows no pointer; else its caller's contract |
| `_kmalloc_noprof` | 80 | 163 | as `_kzalloc_noprof` |
| `atomic_read` | 60 | 141 | `&atomic_t`, its number an `AtomicI32` |
| `size_mul` | 73 | 139 | nothing: numbers in and out. It is `unsafe` inside because c2r writes the product through a pointer to a local; a rule for `__builtin_mul_overflow` ends that |
| `rcu_read_unlock` | 37 | 139 | a guard's `Drop`; what was read under it must not outlive it, a lifetime |
| `spinlock_check` | 55 | 135 | `&spinlock` in, `&raw_spinlock` out |
| `variable_test_bit` | 125 | 126 | as `arch_test_bit` |

**What holds the first class** (kshare-1226, second part). Its 183 functions, each by what the bodies down to the last callee do; blocks that hold such a call anywhere, 5,105 (the
4,593 above begin with it). "Plain" is what §15.87 of the SPEC, KID-D15 (a), proves with no list:

| what the calls end in | functions | blocks | with D15 alone |
|---|---|---|---|
| an instruction that counts in a word of memory: `__preempt_count_add`, `rcu_read_lock` | 15 | 1,304 | `unsafe` |
| interrupts turned on or off: `arch_local_irq_save`, `native_irq_disable` | 7 | 1,039 | `unsafe` |
| a function of C's, at times with instructions or a static: `_kzalloc_noprof`, `udelay`, `outb_p` | 45 | 793 | `unsafe` |
| a static of C's read, with instructions or without: `get_current` (542), `preempt_count` | 19 | 698 | `unsafe` |
| a machine register or a port: `native_read_msr`, `__outb` | 11 | 383 | `unsafe` |
| other instructions: `cpu_relax`, `stac`, `task_size_max`, `rdtsc` | 32 | 271 | `unsafe` |
| a pointer followed or a function pointer called further down: `pfn_pte`, `rlimit` | 33 | 246 | `unsafe` |
| the flags read: `arch_local_save_flags` | 2 | 207 | `unsafe` |
| not sorted | 2 | 6 | `unsafe` |
| registers in, registers out, and the C says no more; a static's address: `fls64`, `variable__ffs`, `get_order`, `get_cpu_mask` | 17 | 158 | **plain** |

So D15 alone makes 158 of the 5,105 safe calls, not all: "takes no pointer and follows none" is not "needs nothing". Over the 382 units it makes 487 of 18,424 `unsafe fn` plain (251 names; 5,043
of 23,467 are plain today) and ends 422 blocks; most of them take a pointer and only show it to an empty statement (`instrument_atomic_write`, 168 blocks). Counted from the texts by a script with the
rule's own cases, the C's `volatile` looked up by hand. Seven units printed with the rule have the same functions plain that the script says, where both read one text (four of K0's), and
objects the same function by function (129 of 129). What a person could add, a line of reason each: the flags read, `cpu_relax`, `rdtsc`, `task_size_max` and the like, about 300
blocks. The rest is contracts on the machine's state, for step (3)'s guards, or on C's functions, which §15.87 cannot know.

So the road to safer has three steps, by rising cost and none of them ruled: (1) functions that need nothing become `fn`: 422 blocks by proof and some 300 by a list, not the 4,593 this section first gave; not those like `arch_local_irq_enable` whose contract is
about the machine's state and which a reader must sort by hand, once each; (2) `&T` where the pointer is only followed: 7,263, but only where the structure's shared members are
atomics or cells first, because C's other writers go on writing: a `&` over a plain member another processor writes is undefined behaviour; (3) guards for locks, preemption,
interrupts and RCU: few types, and the C's pairs of calls must be seen to be pairs in every caller.

### 11.4 Decisions the prototype adds (each (a) confirmed as built by the user, 2026-12-27)

- **KID-D13, a structure completed in the unit's own file, to which a header points.** (a) To the crate (built, recommended). (b) To the unit: nearer to C, where nobody else
  sees the members, and with it all header items that name it stay there too.
- **KID-D14, the accessors of bit-fields.** (a) Printed where one is called (recommended, built on its own branch, cshort-1226: SPEC §15.86). (b) All, as before.
- **KID-D15, a function that needs nothing to be safe.** (a) `fn` where c2r proves that each of its `unsafe` blocks holds its own answer (recommended, built: SPEC §15.87).
  (b) That, and a list a person has read, a line of reason each (not built). (c) Always `unsafe fn`, as before.

- **KID-D16, a header's function that is left to C.** (a) The crate's, once, in a shim of the crate's own (built, recommended). (b) In each unit's shim, as before: a header's Rust
  function that calls it is then another text in each unit and stays there too.
- **KID-D17, how rustc is told that the crate's functions are made where they are called.** (a) By its option `-Zcross-crate-inline-threshold=always` for the crate alone, the text
  without a hint (built, recommended: §11.5 says why). Since 2026-12-30 every file has it, the units' whole and short texts too (the user; SPEC §15.43): the crate's alone made other code of it than the whole
  text at opt-level 2, which the fixture, compiled at `s` alone, had not shown. It is an unstable option, as others of the demo's are; a new rustc must be asked again. (b) By `#[inline]` on each
  function: stable, and code that differs from the unshared text's in many units.

### 11.5 K0 whole over one crate (2026-12-27)

All 541 C units of the demo's configuration, in Rust, over one crate. The 541 texts were the ones of the kernel that boots with all of them (printed by five heads of c2r); **c2r did not run again**, and
not `arbace.kernel.c2r.crate` but scripts did the factoring, on the text, by the prototype's rules. They have no forms and no opaque types to go by, so a structure or declaration whose texts differ
only in what a pointer points to (114 of 2,578 structures) has the named type in the crate, and where a unit then holds a byte pointer, rustc's own error places a cast (354, in 85 units).

| | whole texts | short texts | the crate | together |
|---|---|---|---|---|
| lines | 3,330,881 | 781,731 | 97,240 | 878,971 |
| megabytes | 147.5 | 22.9 | 3.8 | 26.7 |
| `unsafe` blocks | 143,958 | 113,257 | 7,502 | 120,759 |

- **No class of unit cannot share**, the two `-fPIC` units of the start among them. The crate has 8,188 functions, 2,325 structures and 4,754 declarations, each once; the units took from it
  144,266 structures, 114,763 functions and 11,845 declarations. Its object has no code and no data.
- **The objects are the same**: 541 of 541, 12,752 functions instruction for instruction with what their relocations point at, every other section with its relocations, the same global
  and undefined names; in 92 units the functions stand in another order. Two things are left out of this: a panic's file, line and column, which are the text's own, and 13 copies of a clean-up's
  `drop` that nothing calls. Of the C shims' 64 entries all are the same, 6 of them now the crate's (two functions, two shims).
  The judge's control: 271 objects with one bit or one relocation changed; seen but for 13, which are 9 places of panics and 4 patches without an effect.
  An earlier judge did not follow a section's offset and missed three such changes of 12; what it had passed was judged again.
- **`#[inline]` is not harmless**, against §10.6: with the hint on the crate's functions LLVM weighed them otherwise, and 465 functions of
  12,944 had other code by the comparison of that hour (ten and ten units had not shown it). Without the hint, and with rustc told to make the crate's functions in every unit (KID-D17), 45 were left, and
  these went with the next point and with a judge that no longer took a jump's shorter form or a patch's place in its section for a difference.
- **`c2r_rt`'s `Cleanup` stays in each unit that uses it.** Its `drop` for a closure of the unit's is a function other objects may see when the type is the unit's own, and a local one when the type is another
  crate's: LLVM then inlined it at more places and left it out (1,200 copies that nothing calls gone, which is no loss, and 32 that something calls: other code there). Both rules are in the prototype now; the
  fixture has a clean-up.
  (Since 2026-12-30 it is the crate's, as every item of `c2r_rt` with one text: under KID-D17's option for every file rustc takes `drop` for "cross-crate inlinable" wherever its type stands, cross_crate_inline.rs:34, so it is
  a private copy of each unit's in both texts, rustc_middle/src/mono.rs:132. The fixture's fault `share-cleanup`, which put it there, gave the same code at `s` and at 2, and is gone with the rule. Without the option for
  every file the rule is needed again.)
- What stays in the units, of 17,596 functions: 9,023 the unit's own, 6,681 with a symbol, 829 with a section, 595 that name something the unit keeps, 379 of another text (the parameter that c2r adds for
  `__builtin_constant_p`, §11.2), 84 never inlined, 5 kept or naked. Every static stays, 8,507.
- Of the crate's functions 4,274 have one unit that uses them, about half; KID-D9 (a) puts them there all the same.
- **One module a header** would be some 1,370 modules, the middle one of 12 lines, 8 of more than 1,000. Under `include/linux` 614 of them with 44,378 lines, the machine's 314 with 12,796. For 14,279 lines
  (1,807 functions, 660 structures: names c2r made, and what a macro declares) the scripts do not know the header; the forms do.
- **239 functions came from `.c` files** that another `.c` includes (the scheduler's), since "not the unit's own file" was read as "a header", in the prototype too. They belong in their unit. Cured in the prototype the same day: what
  any `.c` declares is its unit's (the fixture's `cellar.c`, which two units include; fault `share-included`: its names are in the crate). The scripts' K0 above still has them in the crate.
- **The kernel boots**: linked by the demo's own trial with the crate's two shims beside the runtime's object, both command lines, the ladder's judge passes. Arbace's machine compares it
  with the C kernel as it did the unshared one: the same; 548,006 functions entered and characters sent, in the same order; 303,584 calls of 1,492 functions, no difference; 184 units have no function that
  this boot enters. (Arguments the Rust does not read are not compared, a rule of the demo's that nobody has ruled either; with the list of an earlier run 17 of them were told as differences, as many and in
  the same two units as for the unshared kernel.) Nothing of it is in the demo's records.

### 11.6 Not done

- (No link and no boot, said this line first; since 2026-12-27 there are both.) The ten Alpine units over the crate, compiled as the demo compiles, stand in Alpine's 7.3.11 kernel in place of
  gcc's, the crate's object, empty, linked beside them; it boots with the first program and the ladder's judge passes: 281 of 288 lines byte for byte, 7 in the classes a clock or a build explains.
  Once, one command line. In the recorded kernel of the same ten units 40 of 80 Rust functions are entered; not counted again here. For K0 see §11.5.
- (The keys of §10.4 and the driver, H4 and H5, stood here: §11.7.)
- Another machine than x86-64.
- K0 whole by `arbace.kernel.c2r.crate` itself, from forms: 541 prints with `C2R_SHARE` and `C2R_OPAQUE`.
- The crate is one flat file in the order of names. One module a header, in the header's order, would read better; the positions are there.

### 11.7 The keys and the driver (H4, H5; 2026-12-27)

- **Two verbs.** `bin/core-kernel c2r-crate LIST OUT` makes the crate and the short texts of the units that LIST names, in the order in which they came, from the prints of
  `c2r-objects` with `C2R_SHARE=1 C2R_OPAQUE=1`. `bin/core-kernel c2r-crate-judge [--mutants]` holds the fixture: printed whole and for the crate, factored, compiled, each object against the
  whole text's, at `s` and at 2 (with a control there without KID-D17's option), the shims' entries, the keys, the faults. Its rustc and gcc are the pinned ones, so it is a check of the oracle tier; it is in no gate yet.
- **The memory.** The factoring keeps a digest of an item in place of its form, reads each unit once for that and once more to write it, so 541 units need not stand in memory at once.
- **`keys.tsv`**: the crate's digest (its text's); an item's (its text and those of all it reaches in the crate; items that reach each other, one digest of the group); a unit's: its short text, the
  digests of what it names in the crate, and what it holds of `c2r_rt`. The driver adds the options, rustc's pin and the shim. An item of `c2r_rt` with another text than the crate's stays in its unit.
- **The claim of §10.4 is tested on the fixture**: one member more in a structure that `clerk.c` alone reaches, and only through another that it names. The key of `clerk` changes, no other; the two units kept, compiled
  all the same, are the same objects byte for byte, and `clerk`'s is another. With an item's own text alone in the digest (`share-key`) `clerk` would be kept: seen.
- **One thing depends on the whole crate all the same**: the place of a panic, file, line and column, where the function is the crate's. The machine code is right, but a stop would name a line of
  an older text. The demo's driver compiles a unit whose object names `kernel.rs` again when the crate's text has changed.
- **Which file declares a name, when c2r reads the source itself.** The ladder's prints are made so (SPEC §15.40): our preprocessor's tokens, a line each, said no file, and the first ten units printed by the driver
  held every header name as their own: 8,230 lines in the crate, 20,637 in the units. Under `C2R_SHARE=1` those tokens now have a marker where the file changes, an expansion's tokens being of the file that calls the
  macro, and the lines are numbered as before. The fixture is printed from the source since, and its control `files-lost` takes the files away.
- **Ten of K0's units through the driver** (2026-12-27, `bin/ladder batch --crate --crate-check --to obj`, each unit read from its source): 47,329 lines are 11,466 in the crate and 8,444 in the
  units (without the files: 8,230 and 20,637), the ten whole texts byte for byte those printed before the markers. 133 of 133 functions are the same as in the whole texts. rustc's user and system time: 15.7 s for the
  whole texts, 5.7 s for the short ones and 2.3 s for the crate, in one run on a busy host. With one unit fewer the crate has another text: 7 of the other 9 objects are kept, 2 are compiled again only for the lines
  of the crate that they name. None of the ten has a shim, and nothing was linked or booted.

### 11.8 Read against what c2r has gained since (2026-12-28; not ruled, as built)

The factoring was last changed on 27 December, 12:47 UTC; c2r has had some 150 commits since. What it would have met, each with a case of forms written by hand (`bin/core-kernel c2r-crate-cases`: no C, no rustc,
seconds) and a fault that must fail there:

- **An assertion's names were not asked.** The twin of a structure (SPEC §15.46: a pointer where the other has an integer) is asserted against that structure. With one text of the twin and two of the structure the
  twin went to the crate, and the second unit had its twin held to the *other* unit's structure, without a word. Now it stays in that unit (`share-asserts`).
- **Two public types of `c2r_rt` had one name**, `pub`. Of `Align16` and `AlignSync64` the crate had the first, and the second's `impl` without its type: rustc would have refused the crate
  (`share-rt-pub`).
- **A type without its members (SPEC §15.38) is Copy only in a unit where another structure holds it.** That made two texts of it, and of all that names it. It is now treated as `Sync` is: the crate says it when one
  unit does (`share-derive`).
- **The shared shim was printed in C23's spelling**, whatever the unit's standard: `typeof_unqual`, which gcc refuses under gnu11. The unit's own shim has the unit's; the shared one now has GNU's spelling, which every
  standard takes (`share-std`).
- **A shared shim that c2r refuses refused the whole unit**, whose own shim was good. Now that unit's entries stay in it, and c2r says so (`share-refused`).
- **A `use` brings every item of a name.** A structure and an object may have one name, and a unit that has the structure alone may name a parameter or a local so, which Rust refuses beside a static in sight (E0530): 2 of
  the kernel's 541 units, met on 29 December, when all 541 were factored. Such a unit now takes the type alone, by `type room = kernel::room;` (`share-name-twice`). Where a local has the name of an object that stands beside it all the same,
  in a unit or in the crate, the factoring refuses it by name, as rustc would (`share-shadow`): c2r renames such a local where the unit itself has the object, so only another unit's object can meet it.
- **An entry of the shared shim was taken for one whose meaning differed by unit** (read on 30 December, each shown by a run of two units against gcc; the crate's entry gave the second unit the first one's answer, and the Rust's own
  comparison says nothing of it, for the entries are C). Compared are now also: the declaration of each object and external function that an entry reaches, with its type (`share-shim-symbols`); the structure behind a member's pointer, a typedef's or a
  function's result (`share-shim-pointee`); a structure or an enumerator that stands in a typedef, an object's declaration or another structure (`share-shim-inner`); a name the function uses before a block of its own hides it (`share-shim-hidden`); and
  the unit's options that may change code, `-funsigned-char` for one, for the entry is compiled with the giver's (`share-shim-options`). A structure that one unit doesn't complete still changes nothing. The fixture's entries are shared as before.
- **c2r itself was loaded for its three lines of a printer.** Without it ten units take 1.2 GiB in place of 2.1, the executable's own 0.8 among them. A third argument reads several units at once: the same files byte for byte, 34 s with one
  and 20 s with three for ten units.

What changes nothing: a parameter that says a size or a constant (`c2r_cp1`, `c2r_ln0`, `c2r_os0_1`) is numbered or kept as any name is, and two texts that become one that way take the same arguments at the same
places; more functions than before will have another text in another unit, though, and stay there (379 of 17,596 on 27 December; to be counted on K0). A weak name's `c2r_addr_NAME`, a string's `c2r_str_N`, a function's
body `c2r_ra_NAME`, an object left to the C shim: each goes or stays by the rules that were there.

**Three faults planted** (`c2r-crate-judge --mutants`, `test/core/kernel/share/plant.py`), tried on the fixture's prints of 27 December with the pinned rustc: two members of a structure of the crate's in the other order, seen by rustc through
the structure's assertion; the same with an assertion that says so too, seen in the code of the two units that read them, the third the same; a header's function changed in one unit's forms alone, which stays in that unit, whose
code alone differs. The fixture as it is now has not been printed and judged with this (c2r's prints wait for the host).

### 11.9 For more units than fit in memory (2026-12-29; not ruled, as built)

The factoring read every unit three times and kept of each its items: K0's 541 units took 1,373 s with three threads and nearly all of 8 GiB. Now:

- **Of a unit the memory holds one line an item** (name, kind, digest, what it names, why it stays), and a line that several units have but once: 41,168 different lines for K0's 541 units. The forms of as many units as there are
  threads are in memory, and the crate's own.
- **What was read of a unit is kept in a STORE** (`c2r-crate LIST OUT THREADS STORE`), under a digest of its files and of the program's: those lines, the items it gives the crate, and its short text, whose key has what it takes from
  the crate and from `c2r_rt` too. A unit that didn't change is read no more.
- **SECONDS**, a fifth argument: no unit is read after so long, status 3, and the same command goes on; each run makes at least one reading, so the runs come to an end.
- **An item is asked again only when something it names has gone** from the crate, where every round asked all; and the types without members that an item reaches are counted backwards from those types. The rules are the ones of §11, the choice the same.

K0's 541 units: the same 545 files byte for byte, 899 s and 4.1 GiB with three threads; with one unit's forms changed after that 87 s and 1.9 GiB, that unit alone read (`briefs` and `shorts` have one file more). For the
memory, each unit eight times under as many names (4,328 units, 2.2 million items; their kept lines made from the first ones by a script): the factoring itself 131 s, the whole at most 6.6 GiB under a limit of 6.5 for the collector; it was
stopped behind 1,347 short texts, as told. The different lines are K0's there; a kernel of other units has more.
Case and faults: the first unit's helper gets the second's text, so that the second, whose files stay, takes it from the crate; the store must give what a run from the start gives (`share-store`: a unit's files left out of the key;
`share-store-crate`: what it takes from the crate left out).

What the store has is never taken away by the tool: a changed program or unit leaves the old files behind. It can be deleted at any time.
