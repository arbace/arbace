# Assembly forms: the spec (draft, AX1, AR1)

Status: draft of AX1 (doc/asm/AMD64-SURVEY.md §4.2, §12), 2026-11-09/10. It settles the forms' frame both assembly crops share
(`:asm-amd64` and `:asm-arm64`, the user's decision of 2026-11-09: AXS1, ARS1/SH1) and the amd64 part AX1 reads: GNU as's
directive language and AT&T syntax. What AX1 leaves to later milestones is marked (AX2: the instruction table and the machine level;
AX3: Intel syntax; AX9: Plan 9). AR1 (doc/asm/ARM64-SURVEY.md §12, 2026-11-10) adds arm64's part: GNU syntax in ELF's and Apple's
spellings (§10) and Plan 9's text lexically (§11), on the same shell. RV1 (doc/asm/RISCV64-SURVEY.md §14, 2026-12-02) adds riscv64's
(§13): RISC-V's GNU syntax, its Mach-O spelling, llvm-mc's disassembler input and Go's riscv64 text lexically. The namespaces are `arbace.repr.asm.*` (`arbace/repr/asm{.ae,/}`),
the command `bin/repr-asm`.

## 1. A file

A file's `.ae` text is a header form, then one item a line, then in mode `:full` the layer's line:

```clojure
(asm/unit {:arch :amd64, :syntax :att})
(asm/global expm1l)
(asm/type expm1l (at function))
(asm/label expm1l)
(fldt (mem {:base rsp, :disp 8}))
(fucomip (reg st) (reg st 1))
(jb (mem {:disp (local 1 :f)}))
(asm/label 1)
#_(asm/layer {:at {0 ["" ".global expm1l" 1861780259], ...}, :n 46})
```

The header is `asm/unit`, not the survey's `asm/file`: `.file` is a directive, `(asm/file ...)` its item (AXS18). Its map is the
text's dialect, which reading the `.ae` back and printing it take from it: `{:arch :amd64 :syntax :att}` (AX1), `{:arch :arm64
:syntax :gnu}` (ELF and COFF), `:syntax :apple` (Darwin's spelling: `;` comments), `:syntax :plan9` (Go's assembler), with `:cpp true`
for a text of the C preprocessor (a `.S` file; Plan 9's always: §4's `asm/cpp-line` and `asm/cpp-invoke`). Two keys name llvm-mc's lexer options
(2026-11-17, AXS35 (a)): `:masm-integers true` (-masm-integers: MASM's radix suffixes, `0B0h`, `10h`, `0x10h`) and
`:motorola-integers true` (-motorola-integers: `$aBcD` hexadecimal, `%0101` binary). The items are not
nested in the header, so a file is a sequence of top-level forms like repr/llvm's. A text is read as ISO-8859-1 (a character a
byte) and written back the same way.

## 2. The lexer (`arbace.repr.asm.lex`)

GNU as's tokens as LLVM's AsmLexer makes them for an x86 ELF target (llvm-project 23.1.5, `llvm/lib/MC/MCParser/AsmLexer.cpp`):

- a statement ends at a newline, a carriage return (with its newline) or `;`; `#` starts a line comment anywhere outside a
  string (a cpp line marker `# 1 "f.c"` included), and `//` and `/* */` are comments too (`/* */` may span lines); GNU as's
  own text (`{:slash :start}`): one `/` or two begin a comment at a statement's start, behind its labels, and nowhere else;
- identifiers `[A-Za-z_.][A-Za-z0-9_.$?]*`; `.` alone is the location counter; a `.` and digits a float when no identifier
  character follows (`.5`, but `.2byte` an identifier);
- integers: decimal, `0x` hex, `0b` binary, a leading `0` octal, a character `'a'` (`'\n'`; an escape it knows no meaning of
  its own character, `'\q'` q), the darwin suffixes
  `U`, `L`, `LL`, `UL`, `ULL` skipped; `1f` and `2b` (digits and `f` or `b` before a non-identifier character) a local
  label's reference; floats decimal (`1.5`, `1e10`, `2.`) and hex (`0x1.8p3`);
- strings `"..."` with llvm-mc's escapes (`\b \f \n \r \t \" \\`, `\ooo` octal, `\xh...` hex, its low byte); a new line inside
  a string kept (a CR LF its CR), as llvm-mc keeps it with a warning;
- what llvm-mc 23.1.5 refuses of a literal, the statement is refused with its words (repr-asm-escapes-1224; AsmParser.cpp's
  parseEscapedString, AsmLexer.cpp's LexQuote and LexSingleQuote): an escape it does not know (`\q`, `\a`, `\'`, a backslash
  before a new line) "invalid escape sequence (unrecognized character)", `\x` without a hex digit "invalid hexadecimal escape
  sequence", an octal past 255 "invalid octal escape sequence (out of range)", a string not closed "unterminated string
  constant", a character not closed after it (`'a`, `'ab'`, `'\x41'`) "single quote way too long". The lexer gives such a
  literal as a token `:error` of those words and the statement that holds it is refused, so a macro's body, lexed only to find
  its `.endm`, is refused where it is used, as llvm-mc parses it (`\a` a macro's argument there). Plan 9's strings and
  characters keep the earlier rules: a string ends at its line's end, an unknown escape is its character, a closing `'` optional;
- punctuators `, ( ) [ ] { } $ % * + - / : ~ ! = < > | & ^ @ \` and `<< >> <= >= <> == != && || ->`.

The arm64 dialects (AR1, LLVM's `AArch64MCAsmInfo.cpp`): ELF's and COFF's comment string is `//` and `#` is a line comment only at
a statement's start (`AsmLexer::LexToken`: so a `.S`'s cpp lines and `# 1 "f.c"` markers), elsewhere the punctuator of an immediate;
Darwin's is `;` with `%%` the separator. Plan 9's (Go's `cmd/asm/internal/lex`): `//` and `/* */`, `;` the separator, a byte above
127 an identifier's character (Go's `·` U+00B7 and `∕` U+2215 in UTF-8, which the ISO-8859-1 reading sees as two or three
characters, kept as such in the `.ae`), `->` and `@>` punctuators.

A character no token starts with (a byte outside ASCII outside a comment or string, a `\` outside a macro's body) is a token
`:other` that refuses the statement (unless the statement invokes a macro: its arguments are text).
LLVM's AsmLexer is the reference here too: a byte above 127 is such a character in the GNU dialects, and LLVM's own
`MC/AsmParser/non-english-characters.s` requires the refusal (`not llvm-mc` on a section name of the byte 0xF1: "invalid
character in input"), though gas takes bytes above 127 as name characters (its `lex_type`, `read.c`), so `été:` assembles
under gas (read-print-diff-1224, R5: the main session's ruling, 2026-12-24).

## 3. Expressions (`arbace.repr.asm.gnu`)

| text | form |
|---|---|
| `42`, `0x2a`, `'*'` | `42` (an integer; above 64 bits a BigInt) |
| `foo`, `.Ltmp0`, `$foo` (in an expression) | `foo` (a symbol when a Clojure symbol holds the name, else `(sym "NAME")`) |
| `"a b"` (a quoted name, in an instruction) | `(sym "a b")` |
| `"text"` (in a directive's arguments) | `"text"` |
| `1f`, `2b` | `(local 1 :f)`, `(local 2 :b)` |
| `1.5e3`, `0x1p-2` | `(float "1.5e3")` (the text is the float's) |
| `.` | `(asm/dot)` |
| `foo@PLT`, `(a+b)@GOTPCREL`, `f@8` | `(at foo PLT)`, `(at (+ a b) GOTPCREL)`, `(at f 8)` |
| `@function`, `%function` (in a directive) | `(at function)`, `(pct function)` |
| `%pltpcrel(f)`, `f@AUTH(ia,42,addr)` (arm64's data directives), `$d:` (arm64's mapping symbol) | `(pct pltpcrel f)`, `(at f AUTH [ia 42 addr])`, `(asm/label $d)` |
| Plan 9's `R1->3`, `R1@>3`, `·f`, `f<>`, `f<ABIInternal>` | `(-> R1 3)`, `(at> R1 3)` (the shifts' precedence), `(id "·f")` (its bytes), `(id "f<>")`, `(id "f<ABIInternal>")` (`id` when no symbol holds the name; printed as written) |
| `-4`, `-x`, `+x`, `~x`, `!x` | `-4` (a negative integer), `(- x)`, `(+ x)`, `(bnot x)`, `(lnot x)` |
| `a OP b` | `(OP a b)`, OP one of `\|\| && == != < <= > >= + - \| ornot xor & * / % << >>` (`<>` is `!=`, `^` is `xor`, binary `!` is `ornot`) |

The precedence is LLVM's GNU precedence (AsmParser.cpp's `getGNUBinOpPrecedence`): `||` 1, `&&` 2, comparisons 3, `+ -` 4,
`| ! ^ &` 5, `* / % << >>` 6, every operator left associative; a unary operator binds tighter. The canonical text puts no space
around a binary operator and parentheses only where the precedence needs them.

## 4. Items

| text | form |
|---|---|
| `foo:`, `1:`, `"a b":`, `_f@8:` | `(asm/label foo)`, `(asm/label 1)`, `(asm/label (sym "a b"))`, `(asm/label (sym "_f@8"))` |
| `x = e`, `x == e`, `. = . + 4` | `(asm/= x E)`, `(asm/== x E)`, `(asm/= (asm/dot) (+ (asm/dot) 4))` (the expression read as a directive's: `v = %ecx` is `(pct ecx)`) |
| `.NAME a, b c, , d` | `(asm/NAME A [B C] nil D)`: comma-separated arguments, an empty one `nil`, space-separated expressions within one a vector |
| `.2byte 1` (a name no symbol holds) | `(asm/directive "2byte" 1)` |
| `.ifc a,b` and the other text directives | `(asm/ifc "a,b")`: `.ifc .ifnc .ifb .ifnb .print .symver .secure_log_unique .abort` keep their arguments as text |
| `.macro m a=1` ... `.endm` | `(asm/macro "m a=1" BODY "endm")`: BODY the text between the header's last token and the end directive; also `.rept`/`.rep`, `.irp`, `.irpc`, `.irpw` (ended by `.endr`), each nesting its own kind |
| `m 1, 2` (a macro defined above in the file) | `(asm/invoke m "1, 2")`: the arguments as text |
| `#include "x.h"`, `# define S b` (`:cpp`: a line whose first character but blanks is `#`, `\`-continued lines with it) | `(asm/cpp-line "include \"x.h\"")`: the text after `#`, printed at the line's start |
| `CAS`, `SYMBOL_TYPE(_init, function)` (`:cpp`: a statement that starts with a name the text `#define`s, or with `NAME(` and no blank) | `(asm/cpp-invoke CAS)`, `(asm/cpp-invoke SYMBOL_TYPE "(_init, function)")`: the rest as text |
| `fred .req x0` (arm64) | `(asm/reg-alias fred x0)` |
| an instruction | the architecture's (§5) |

A directive's name is lower case in the form (`.TEXT` is `(asm/text)`; the spelling is the layer's). Macro bodies and invocations
are text because gas expands them as text (`\arg`, `\()`, altmacro's `%expr` and `<str>`); AX2's assembler expands them as LLVM's
AsmParser does (AXS19). `.intel_syntax noprefix` switches the reader to Intel syntax (§5a, AX3) until `.att_syntax`; a file whose first llvm-mc run reads it with
`-x86-asm-syntax=intel` is read in Intel from its start (the header's `:syntax :intel`). The printer follows the same switches, so each
instruction prints in the syntax it was read in.

## 5. AT&T instructions (`arbace.repr.asm.amd64.att`)

`(MNEMONIC ATTRS? OPERAND ...)`: the mnemonic as written, lower case (`movl`, `vmovaps.s`, `cmovl`); ATTRS a map, only when not
empty, of `:pseudo` (the `{vex3}`, `{disp32}`, ... written before it, as strings) and `:prefix` (the prefixes written before it on
the same statement: `lock`, `rep`, `repz`, `notrack`, `data16`, `rex64`, a segment, ...; `lock/incl` too); the operands in the
**reverse of the text's order**, the SDM's (destination first) for every instruction but the few gas keeps in text order (`enter`,
`bound`, ...), which AX2's table names.

| text | operand |
|---|---|
| `%rax`, `%st`, `%st(1)` | `(reg rax)`, `(reg st)`, `(reg st 1)` |
| `%zmm3 {%k1} {z}` (`{k1}` too) | `(reg zmm3 {:k k1, :z true})` |
| `$e` | `(imm E)` |
| `disp(%base,%index,scale)`, any part left out | `(mem {:disp E, :base B, :index I, :scale E})`, only the parts written (`(%rax,%rbx)` has no `:scale`, `0(%rax)` has `:disp 0`) |
| `%fs:8`, `%es:(%rdi)`, `v_gs:(,v_eax)` | `:seg fs`; a segment or a register named by an equated symbol: `:segsym v_gs`, `:index (asm/eq v_eax)` |
| `(%rax,)`, `(%rax,%rbx,)` | `:comma 1`, `:comma 2` (the empty parts written) |
| `(%rax){1to16}` | `(mem {:base rax, :bcst 16})` |
| `foo`, `1f`, `foo@GOTPCREL(%rip)` (a bare expression, a branch's target too) | `(mem {:disp E})`, ... (LLVM's absolute memory operand; AX2's matcher makes a branch target of it) |
| `*%rax`, `*8(%rax)`, `%cs:*0x10` | `(ind (reg rax))`, `(ind (mem ...))`, `(ind (mem {:seg cs, :disp 16}))` |
| `{rn-sae}`, `{sae}`, `{dfv=of}` | `(rc "rn-sae")` (a standalone operand; after it the comma is optional) |

So the forms of AX1 are the syntax level in the machine's operand order. AX2 makes them the machine level (AXS2 (a), the user's
decision of 2026-11-09): the table resolves the mnemonic to the opcode and its width (`movl` to `(mov {:w 32} ...)`, `cmovl` to a
condition, not a suffix), and the spelling moves into the layer (AXS17).

## 5a. Intel instructions (`arbace.repr.asm.amd64.intel`, AX3)

llvm-mc's `.intel_syntax noprefix` (no MASM, no MS inline assembly), after X86AsmParser's parseIntelOperand, ParseIntelExpression and its
IntelExprStateMachine. `(MNEMONIC ATTRS? OPERAND ...)`: the mnemonic as written, lower case (Intel's carry no size suffix), ATTRS AT&T's
(`:pseudo`, `:prefix`; Intel also takes `acquire`, `release`), the operands **in the text's order**, which is the SDM's (destination first):
the two syntaxes' forms share their operand order. `short` after a jump is skipped.

| text | operand |
|---|---|
| `eax`, `RAX`, `st(1)`, `zmm1 {k5} {z}` | `(reg eax)`, `(reg rax)`, `(reg st 1)`, `(reg zmm1 {:k k5, :z true})` |
| `4*3+1`, `offset foo+4`, `len` (a constant `.set` before) | `(imm (+ (* 4 3) 1))`, `(imm (+ foo 4))`, `(imm len)` |
| `dword ptr [rax + 4*rbx + 8]` | `(mem {:size 32, :base rax, :index rbx, :scale 4, :disp 8})` |
| `[rbx*4 + rax]`, `_g0[rbp + 1<<1]`, `[ebx].4` | `(mem {:base rax, :index rbx, :scale 4})`, `(mem {:base rbp, :disp (+ _g0 (<< 1 1))})`, `(mem {:base ebx, :disp 4})` |
| `fs:320`, `QWORD PTR FS:[320]`, `foo` (a label), `jmp foo` | `(mem {:seg fs, :disp 320, :bare true})`, `(mem {:size 64, :seg fs, :disp 320})`, `(mem {:disp foo, :bare true})` |
| `qword ptr [rax]{1to8}`, `{rn-sae}` | `(mem {:size 64, :base rax, :bcst 8})`, `(rc "rn-sae")` |

The expression's precedence is the infix calculator's (`|` 0, `^` 1, `&` 2, `<<` `>>` 4, `+` `-` 5, `*` `/` `%` 6, left associative; the
named `or xor and shl shr mod not` in lower or upper case), the forms of §3 (`^` is `xor`, `~` and `not` are `bnot`). The registers are
taken out of the sum as the state machine takes them: a register times a constant is the index with its `:scale`, another register the base,
then the index; the rest of the value is the displacement, the registers counted 0 (`[rax - 4]` is `:disp -4`; nothing left, no `:disp`).
`:size` comes from `byte` ... `zmmword ptr` (`float` and `long` 32, `fword` 48, `double` and `mmword` 64, `xword` and `tbyte` 80); `:bare`
marks a memory operand written without brackets, which for `jmp` and `call` (with no `ptr`) is the direct branch target.

**MASM's symbol rule** (P3), as llvm-mc applies it: an operand without brackets, segment or register is an immediate unless it names a
symbol that is not a constant at that point of the file; a symbol assigned a constant before (`x = 6`, `.set`, `.equ`, folded as AsmParser
folds them) is inlined as parsePrimaryExpr inlines it, so `mov edx, len` is an immediate after `len = 6` and a load from `len` before it or
when `len` is a label; `offset SYM` is always an immediate. The machine level (AX2's matcher) computes the value as the state machine
does: one symbol plus the rest folded to an integer (`_g0 + 18`).

The canonical text is X86IntelInstPrinter's layout: `dword ptr fs:[rax + 4*rbx + 8]` (`- N` for a negative displacement after a register),
an immediate's symbols after `offset`, the size words of `print*mem`.

## 6. Mode :full (`arbace.repr.asm.full`)

The canonical print writes each item on a line of its own, a label at the line's start and every other item after a tab, a
directive's arguments after a tab separated by `, ` (`,` before an empty one), an instruction's mnemonic then a tab then its operands
separated by `, ` (llvm-mc's layout), integers in decimal, names and directives in lower case, strings with `\"`, `\\`, `\n`, `\t`
and `\ooo` for the other bytes outside 32-126; the text ends with a newline. The layer `{:n COUNT :at {K ENTRY} :end TEXT}` keeps,
for each item K that differs, the gap before it (a string: white space, comments, `;`, line markers) or `[GAP TEXT MARK]` (its own
text when the spelling differs, GAP nil when canonical), MARK the canonical text itself or a long one's SHA-256 (`arbace.repr.kept`; a 32-bit hash until memo-sweep-1224): an item whose form changed
prints canonically. `:end` is the text after the last item when it is not the canonical newline. The layer is the `.ae`'s last line,
`#_(asm/layer {...})`, which a reader skips.

## 7. Commands

`bin/repr-asm [--arch amd64|arm64] read [--syntax att|gnu|apple|plan9] [--full] FILE [-o OUT.ae]`, `print [--full] FILE.ae [-o OUT]`
(the dialect the header's), `corpus extract|lists`, `roundtrip [--record] [CORPUS...]`, `divergences`; the Makefile's `repr-asm-*`
(`ARCH=`, `repr-asm-roundtrip-arm64`, `repr-asm-record-arm64`). Since AX2 (doc/asm/AMD64.md): `table gen|check|oracle` (amd64's
instruction table; arm64's since AR2 `--arch arm64 table gen|check`, §12) and `encode-check [--record] [CORPUS...]` (the stated
encodings by their own CHECK lines; `--arch` picks the encoder and its record); the forms stay this
spec's, the machine level a view the matcher makes (AXS26). Since AX4: `object FILE OUT` (an ELF64 object as llvm-mc writes it), `object-dump`,
`object-check [--record] [CORPUS...]` and `object-record CORPUS` (doc/asm/AMD64.md §7); since AX4's second slice `link OBJ... -o OUT` (a
static executable as lld lays one out), `link-dump EXE`, `run-check [--record]` (test/asm/run/'s programs linked and run by the CPU, judged
by their own verdicts) and `link-oracle` (by hand) (doc/asm/AMD64.md §8).

## 8. The judges of AX1 and AR1 (own verdicts only)

Each file of `test/asm/corpora.edn`'s corpora of the architecture is read in `:full`; its `.ae` text read back gives the same header,
forms and layer; the forms printed with the layer give the original byte for byte; the canonical print read again gives the same forms
and an empty layer. A file whose four hold is `:pass` in `test/asm/roundtrip-results-ARCH.edn`; every other is in a class of
`test/asm/divergences-read.edn` (amd64: `:intel`, `:error-test`, `:error-input`, `:lexer-option`, `:other-arch`, `:not-input`) or
`test/asm/divergences-read-arm64.edn` (arm64: `:error-test`, `:other-arch`, `:not-input`), each named from the test's own RUN lines
(`not llvm-mc`, `-x86-asm-syntax=intel`, a triple, the file given to llvm-mc or not; for arm64 a file whose triples are all Darwin's is
read in Apple's spelling). split-file tests are read as their parts (`NAME.PART`), as llvm-mc reads them. The negative controls
(`test/asm/controls.txt`, `controls-arm64.txt`): a file's `.ae` printed back must differ from another file's original. No assembler
runs; gas and llvm-mc are the oracle tier's, from AX2 and AR2 on (the stated encodings and CHECK texts are their own verdicts).

**Queue 871, ruled (the user, 2026-12-21, "accept with the additions"):** 871's decisions (a)-(f) stand, each with the
review's addition: (a) the known-row form `{:status S :reason R}`, plus an optional `:detail RE` that the result's detail must
match (F4, item 300); (b) a bare reason excuses nothing, Go's forms converted (f); (c) rule 1's exemptions (the source itself,
the sides of one process), plus a "no form" guard where the read always yields a wrapper form (Haskell, Rust, C++; Java since
item 324, doc/classes/PRINTER-NOTES.md); (d) each judge's plan as built, with the floor against an empty plan; (e) C's and
Python's class -> levels tables moved into the known files, each class's `:levels`; (f) Go's level -> status map, with reap's
reader, a reap self-test case and a check of the listed levels and statuses. F5, ruled "in each crop's fragment":
`test/judges/asm.bash` runs as the gate step `asm-amd64-rt-judges` (test/gate/crops/asm.edn and test/gate/steps.edn), when the
crop's paths change.

Queue 871's rules (after-tag 214 and 215; ruled by the user (2026-12-21, "accept with the additions")): the object level's judge
(test/asm/object_judge.ae) takes the run's corpora from the works it is given, not from the rows it read, so a work that wrote
no row has its recorded rows `recorded, not run` (the round trip's judge holds the planned corpora so already); a recorded
non-pass keeps its result and class (the round trip's: its recorded result and the class of its recorded reason; the object
level's: its recorded class; run-check's, x86i's, x86i decode's and a64i's: the class each row records), another fails
(`recorded as ...`, `ID: C, recorded C0`; until 871 only a recorded `:pass` was held). Two empty sides
cannot meet: the round trip compares in one process the source with its forms, print and reread, and an empty source is an
empty program (the object round trip's `:no-code`, no pass). Planted cases: test/judges/asm.bash.

## 9. Later

AX2: the table from LLVM's `.td` (AXS4 (a)), the matcher's acceptance and messages, the machine-level forms; the canonical
print against `MC/X86`'s CHECK lines. AX3: Intel syntax, the cross-syntax judge. AR2: arm64's tables (Go's optab and arm64asm,
ARS5 (a)), the aliases resolved, the machine-level forms and LLVM's InstPrinter spelling against `MC/AArch64`'s CHECK lines. AR8 and
AX9: Plan 9 through Go's own assembler (ARS3 (a), AXS15 (a)), its forms bridged to the machine level.

## 10. arm64's GNU syntax (`arbace.repr.asm.arm64.gnu`, AR1)

`(MNEMONIC OPERAND ...)`: the mnemonic as written, lower case (`add`, `b.eq`, `ld1b`, `smstart`); the operands **in the text's order**,
which for A64 is the Arm ARM's (destination first): unlike AT&T, nothing is reversed. AR1 is the syntax level, as AX1's amd64 forms
are (AXS17 (a), ARS17): `mov` is not yet `orr` or `movz`, a bare `4` is not yet an immediate; AR2's table resolves the aliases and the
operand classes.

| text | operand |
|---|---|
| `x0`, `W1`, `sp`, `xzr`, `fp`, `lr`, `q0`, `z31`, `p7`, `pn8`, `za`, `za1h`, `zt0` | `(reg x0)`, `(reg w1)` (lower case; the spelling is the layer's), ... |
| `v0.4s`, `z0.d`, `za0h.s`, `p0.b` | `(reg v0 :4s)`, `(reg z0 :d)`, `(reg za0h :s)`, `(reg p0 :b)` (the kind after the first `.`) |
| `p0/z`, `p0/m` | `(reg p0 {:pred z})`, `(reg p0 {:pred m})` |
| `#4`, `#-1.25`, `#(1<<12)`, `#:lo12:sym` | `(imm 4)`, `(imm (- (float "1.25")))`, `(imm (<< 1 12))`, `(imm (spec lo12 sym))` |
| `:got:sym`, `:abs_g1_nc:x+4` | `(spec got sym)`, `(spec abs_g1_nc (+ x 4))`: a relocation's specifier over the expression after it |
| `=0x1234`, `=sym` | `(lit 4660)`, `(lit sym)` (the literal pool's pseudo operand) |
| `[x0]`, `[x0, #16]`, `[x1, x2, lsl #3]`, `[x0, #1, mul vl]` | `(mem (reg x0))`, `(mem (reg x0) (imm 16))`, `(mem (reg x1) (reg x2) (shift lsl (imm 3)))`, ... |
| `[x0, #16]!`, `x2!` (MOPS) | `(wb (mem (reg x0) (imm 16)))`, `(wb (reg x2))`; `[x0], #16` is a memory operand and an immediate |
| `{v0.4s, v1.4s}`, `{z0.d - z3.d}`, `{za}` | `(rlist (reg v0 :4s) (reg v1 :4s))`, `(rlist (range (reg z0 :d) (reg z3 :d)))`, `(rlist (reg za))` |
| `v0.s[1]`, `{v0.s, v1.s}[1]`, `za0h.s[w12, 0]`, `za.d[w8, 0:1, vgx2]` | `(elt (reg v0 :s) 1)`, `(elt (rlist ...) 1)`, `(elt (reg za0h :s) (reg w12) 0)`, `(elt (reg za :d) (reg w8) (range 0 1) vgx2)` |
| `lsl #12`, `uxtw`, `sxtw #2`, `msl 8`, `mul vl` | `(shift lsl (imm 12))`, `(shift uxtw)`, `(shift sxtw (imm 2))`, `(shift msl 8)`, `(shift mul vl)` |
| `x(tmp0)` (in a `.S`: a cpp macro's call) | `(cpp-call x "tmp0")` |
| `foo`, `1f`, `eq`, `vmalle1is`, `CNTVCT_EL0`, `c7`, `4` | the expression itself: a label, a condition, an operation's or a system register's name (case kept), a bare immediate; a register's name where a label stands is the label as LLVM reads it (`b p1`, `adr x0, x1`; `b x0` is a register), and a symbol so named prints elsewhere in parentheses, `(x0)` |

The canonical text is llvm-mc's layout (a tab after the mnemonic, `, ` between operands, `{ a, b }` with blanks inside the braces as
LLVM's InstPrinter writes lists, `{ a - b }` for a range, integers in decimal); AR2 holds it to the `CHECK:` lines. `.arch`,
`.arch_extension`, `.cpu` and `.fpu` keep their arguments as text (`armv8.2-a+crypto` is not an expression).

## 11. Plan 9's syntax, lexically (`arbace.repr.asm.plan9`, AR1)

`(p9/MNEMONIC OPERAND ...)`: the mnemonic as written (Plan 9's are upper case, `MOVD`, `MOVD.W`, `TEXT`, `DATA`, `GLOBL`), the operands
**in the text's order** (Plan 9's, source first), registers as the names they are (`R1`, `V0.S4`, `ZR`, `RSP`): a lexical reading,
which reads and prints back every text Go's assembler takes without knowing what the operands are; AR8 bridges it to the machine level
through Go's own assembler (ARS3 (a)).

| text | operand |
|---|---|
| `R1`, `V0.S4`, `R1<<3`, `R1->3`, `R1.UXTW<<2`, `NOSPLIT\|NOFRAME` | an expression: `R1`, `V0.S4`, `(<< R1 3)`, `(-> R1 3)`, `(<< R1.UXTW 2)`, `(\| NOSPLIT NOFRAME)` |
| `$1`, `$-8`, `$0-24`, `$(3<<20)`, `$"abc"`, `$f(SB)` | `(imm 1)`, `(imm -8)`, `(imm (- 0 24))`, `(imm (addr [(<< 3 20)]))`, `(imm "abc")`, `(imm (addr f [SB]))` |
| `8(RSP)`, `(R1)(R2<<3)`, `·f(SB)`, `(R6, R7)`, `(VL*4)(RSP)` | `(addr 8 [RSP])`, `(addr [R1] [(<< R2 3)])`, `(addr (id "·f") [SB])`, `(addr [R6 R7])`, `(addr [(* VL 4)] [RSP])` |
| `[V0.B16, V1.B16]`, `[Z4.B-Z7.B]` | `(rlist V0.B16 V1.B16)`, `(rlist (- Z4.B Z7.B))` |
| `V0.D[1]`, `x+0(SB)/8`, `*R1` | `(elt V0.D 1)`, `(size (addr (+ x 0) [SB]) 8)`, `(ind R1)` |

A parenthesized group is always a group, never an expression's parentheses, so `$(1)` and `(R1)` print back as written.

## 12. arm64's encoder (`arbace.repr.asm.arm64.enc`, AR2, first slice)

`encode` takes an instruction form of §10 and gives its 32-bit word, the operands left as fixups (a symbol, `:lo12:sym`,
`sym@PAGEOFF`: the field zero) and the row it used, or refuses with a cause (`:no-mnemonic`, `:operands`, `:arg-kind`,
`:unpredictable`). The table, `arbace.repr.asm.arm64.table`, is generated (`bin/repr-asm --arch arm64 table gen`, `table check`) from Go's
golang.org/x/arch/arm64/arm64asm as TamaGo's GOROOT vendors it (`tables.go`'s 1,208 rows: mask, value, op, argument kinds, alias
condition; `condition.go`'s conditions as Arbace functions over the word; `inst.go`'s DC and TLBI operations; `inst.json`'s
should-be-one bits) and `cmd/internal/obj/arm64/sysRegEnc.go`'s 431 system registers (ARS5 (a)). The rows of the mnemonic are tried in
arm64asm's order (MOV's immediate as LLVM prefers it: MOVZ's alias, MOVN's, ORR's); each argument kind consumes operands and sets
fields (the inverse of arm64asm's `decodeArg`); a row whose fields conflict, whose operands are left over, whose should-be-one bits
are unset or whose condition fails is skipped; a second pass takes the aliases LLVM prints where arm64asm's decoder prefers another
(`lsl w3, w2, #0`, `bfi x0, xzr, #5, #9`). LLVM's conventions where its bytes differ from the architecture's choice: MOVZ with a TLS
relocation is MOVN's opcode (fixMOVZ), the constrained-unpredictable forms are refused (a load pair into one register, a written-back
base that is the transfer's register, an exclusive store's status that is a source), a bare symbolic immediate is not a relocation.
Apple's older NEON spelling (`ld1.8b {v0}, [x1]`, `shrn.8b v0, v0, #1`) is read as the suffix on the first operand and the
candidates (the suffix, widened, narrowed, 16b) on the others.

The judges (`bin/repr-asm --arch arm64 encode-check`, `arbace.repr.asm.arm64.encheck`; own verdicts, no llvm-mc): over
`llvm/test/MC/AArch64`'s base files, (encode) every line that states an encoding, its CHECK text (each alternative of a FileCheck
`{{a|b}}`, a class `{{[wx]}}`, an optional group) or, for a block of text-less `CHECK: encoding:` lines, the input line it pairs
with, encoded to the stated bytes on every stated bit (a fixup's `A` bits unstated); (print) the CHECK text's forms printed
canonically equal to it, white space collapsed; (reject) each error test's `error:` lines: the instruction the line echoes or
follows refused. Records `test/asm/encode-results-arm64.edn` (each file's lines and passes a level, every non-pass by
`CORPUS/NAME:LINE`), classes `test/asm/divergences-encode-arm64.edn` (a `mismatch:` or `crash:` is in none), negative controls
`test/asm/controls-encode-arm64.txt` (a line's text against another line's bytes).

Since AR2's second slice (ARS24-ARS29 (a), the user's of 2026-11-10): what Go's table refuses is matched against LLVM's AArch64
records, `asm/arm64/table.edn` (generated by `arbace.asm.arm64.gen` from llvm-project 23.1.5's `AArch64.td` through Arbace's TableGen,
`bin/repr-asm --arch arm64 table gen|check`; `table oracle` against llvm-tblgen by hand), by `arbace.repr.asm.arm64.lenc`: each
instruction's and InstAlias's AsmString a template of the operands' text, each `$NAME` matched by its operand's class and encoded by
its EncoderMethod into the Inst bits its field sets; the system aliases (IC, DC, AT, TLBI, TLBIP, PLBI, GIC, GSB, GICR, the prediction
restrictions) as AArch64AsmParser builds them. A refusal carries `:asm/message`, AArch64AsmParser's words; under `*features*` (a set
of feature records, `features-of` from `-mcpu` and `-mattr`) an instruction, alias, system register or operation that needs a feature
not enabled is refused with `instruction requires: ...` or the alias's own message. The print by kind (`print-kinds`): a logical
immediate and MOVI's 64-bit pattern in hexadecimal as LLVM's InstPrinter spells them, every integer immediate under `-print-imm-hex`;
the form `(hex N WIDTH)` prints `0x` and at least WIDTH digits. The judges add the input level (each input instruction paired in order
with the encoding lines of the first prefix that has as many) and judge the reject level by LLVM's fragment, under the features of
the run that checks the line.

## 13. riscv64 (`arbace.repr.asm.riscv64.gnu`, `arbace.repr.asm.dis`, RV0, RV1)

The crop `:asm-riscv64` (doc/asm/RISCV64-SURVEY.md, RVS1 (a)) reads on the same shell. Its dialects: `{:arch :riscv64 :syntax :gnu}`
(ELF), `{:arch :riscv64 :syntax :apple}` (Mach-O, chosen when every triple of the file's RUN lines is Darwin's), `{:arch :riscv64
:syntax :dis}` (llvm-mc's disassembler input, §13.4) and `{:arch :riscv64 :syntax :plan9}` (Go's text, §11, lexically: RVS17 (a)),
`:cpp true` for a `.S`. RV32's files are read under the same header (RVS16 (a)): at the syntax level nothing differs; RV3's matcher
takes the XLEN from the file's triple and `.option arch`.

### 13.1 The lexer

`RISCVMCAsmInfo` (llvm-project 23.1.5, `lib/Target/RISCV/MCTargetDesc/RISCVMCAsmInfo.cpp`): ELF's comment string is `#`, so the
lexer's rules are x86 ELF's (§2: `#` a comment anywhere, `//` and `/* */` too, `;` the separator), with two keys of the dialect's map
the shell reads (`:pct`, `:dollar`): `%NAME(E)` is an expression, `(pct NAME E)`, in an instruction's operand and in a directive's
argument (`parseOperandWithSpecifier`, `parseDataExpr`), and `$x:` is a label (the mapping symbols). `RISCVMCAsmInfoDarwin`'s are
arm64's Darwin ones (`;` a comment, `%%` the separator).

### 13.2 Instructions

`(MNEMONIC OPERAND ...)`: the mnemonic as written, lower case (`addi`, `c.addi16sp`, `amoadd.w.aqrl`, `vadd.vv`, `qc.e.li`), the
operands **in the text's order** (the ISA's: destination first). RV1 is the syntax level, as arm64's AR1 (ARS17): pseudo-instructions
stay as written (`(li (reg x 10) 16657)`, `(call f)`); what `RISCVAsmParser`'s custom operand parsers read as words stays a bare
symbol until RV2's table and RV3's matcher class it: a CSR's name (`mstatus`, `fflags`), a rounding mode (`rne`, `dyn`), a fence set
(`rw`, `iorw`), vtype's four words (`e32, m1, ta, ma`: four operands), an XSfmm tile (`mt0`), `vl` and `ssp` (registers of the
`.td`, not of the operands' general grammar).

| text | operand |
|---|---|
| `a0`, `x10`; `s0`, `fp`, `x8`; `fa0`, `f10`; `v8` | `(reg x 10)`; `(reg x 8)`; `(reg f 10)`; `(reg v 8)`: by number, whatever name was written (RISCVRegisterInfo.td's AsmName and AltNames, case-sensitive as `MatchRegisterName` is), printed by its ABI name as RISCVInstPrinter prints it; the spelling is the layer's |
| `v0.t` | `(mask (reg v 0))` (parseMaskReg) |
| `-8(sp)`, `%lo(f)(a0)`, `(a1)`, `0(a1)` | `(mem {:base (reg x 2) :disp -8})`, `(mem {:base (reg x 10) :disp (pct lo f)})`, `(mem {:base (reg x 11)})`, `(mem {:base (reg x 11) :disp 0})` |
| `t2(t1)` (XCVmem, parseRegReg) | `(mem {:base (reg x 6) :index (reg x 7)})` |
| `{ra, s0-s11}`, `{x1, x8-x9, x18-x27}` | `(rlist (reg x 1) (range (reg x 8) (reg x 27)))`, `(rlist (reg x 1) (range (reg x 8) (reg x 9)) (range (reg x 18) (reg x 27)))` (parseRegList) |
| `%hi(f)`, `%pcrel_lo(1b)`, `%tprel_add(x)`, `%qc.abs20(f)` | `(pct hi f)`, `(pct pcrel_lo (local 1 :b))`, ...: the specifier's name as written, an expression of §3 |
| `f@plt`, `1.0`, `-1.0`, `inf` | `(at f plt)`, `(float "1.0")`, `(- (float "1.0"))`, `inf` |
| `""` at a statement's start | the mnemonic `(sym "")` (AsmParser reads a string there as a name; llvm-mc refuses it as an unrecognized mnemonic) |

A register is read where `parseOperand` reads one: an identifier naming one, alone in its operand (followed by `,`, the end, `)`, `}`,
`-` in a list, or `(` of `R2(R)`); else the identifier is an expression's symbol. The canonical text is RISCVInstPrinter's layout: a tab
after the mnemonic, `, ` between operands, `0(a0)`, `(a0)`, `{ra, s0-s11}`, `v0.t`, integers in decimal.

### 13.3 Directives

`.option` keeps its arguments as text, `(asm/option "arch, +zba, -c")`, `(asm/option "push")` (an ISA string's `+` and `-` are not
expressions). `.attribute` (`(asm/attribute arch "rv64i2p1_m2p0")`, `(asm/attribute Tag_RISCV_stack_align 16)`), `.variant_cc` and
`.reloc` are the shell's. `.insn` is read and printed as an instruction is (the shell's option `:dirs`, its printer's `*arch-dirs*`):
`(asm/insn :r 51 0 0 (reg x 10) (reg x 11) (reg x 12))` for `.insn r 0x33, 0, 0, a0, a1, a2` (an identifier first is the format,
parseDirectiveInsn), `(asm/insn 4 19)` for `.insn 0x4, 0x13`; printed `.insn\tr 51, 0, 0, a0, a1, a2`. A section's type may be a
number, `@0x70000003` `(at 1879048195)` (ELFAsmParser's parseSectionArguments; the shell's, every architecture).

### 13.4 llvm-mc's disassembler input (`arbace.repr.asm.dis`)

The text `llvm-mc --disassemble` (and `--cdis`) reads (llvm/tools/llvm-mc/Disassembler.cpp): bytes as integers, white space and commas
between them, `#` a comment, `[` ... `]` an atomic block. A file is read so when an llvm-mc run of its RUN lines disassembles it. A
line of bytes is `(dis/bytes 19 5 69 6)`, a block on one line `(dis/block 19 5 69 6)`; the canonical text writes each byte `0x13`
(`0x` and two hexadecimal digits, Disassembler/RISCV's spelling), a block `[0x13,0x05,0x45,0x06]`. A token that is not an integer is
refused (`invalid input token`); a block not closed on its line is refused too (llvm-mc's blocks may span lines; none of the corpus's
does). The forms are the decoder's input at RV4; the instructions' texts are the tests' CHECK lines.

### 13.5 The judges (RV1)

§8's, over `test/asm/corpora.edn`'s six riscv64 corpora: `rv-musl`, `mc-riscv`, `mc-riscv-dis`, `lld-riscv` (split-file tests as their
`.s` parts), `rv-go`, `rv-go-testdata`; records `test/asm/roundtrip-results-riscv64.edn`, classes `divergences-read-riscv64.edn`, the
negative controls `controls-riscv64.txt` and AXS96 (a)'s `controls-error-riscv64.txt`; the flags from each file's RUN lines (`reject`,
`other-arch`, `apple`, `dis`, `not-input`). The stated encodings and errors, the CHECK texts and the bytes are RV3's and RV4's.

