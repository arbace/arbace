# The arm64 encoder at its edges, for llvm-mc

arm64-encode-1224. These are the instruction forms the native emitter writes (arbace.kernel.native.arm64, exe_arm64,
arm64_templates; the census was 215,210 words in 153 shapes), each one at the edges of its fields. Every form is encoded as the
emitter encodes it (arbace.repr.asm.arm64.enc; FP16 by arbace.repr.asm.arm64.lenc). Each line records the architecture's verdict
and Arbace's answer, so that llvm-mc 23.1.5 can judge the answer on a host that has it. The VM that wrote the pack has no
llvm-mc.

- Immediates: each field's least and greatest value, one past each, negative and unaligned.
- Registers: 0, 30, and 31 both as SP and as XZR.
- Shifts at width − 1, and bitfields up to lsb + width = 64.
- Logical immediates: every one (5,334 of 64 bits and 1,302 of 32, from the Arm ARM's DecodeBitMasks), plus 524 values that
  are not logical immediates.
- FP immediates: all 256 values of VFPExpandImm, plus values outside it.
- Branches, CBZ, TBZ, ADR and ADRP at both ends of their ranges.

The generator and the judge on this side are test/asm/encode-edges-arm64.ae, run by `bin/repr-asm --arch arm64 encode-edges`.
It does four things:

- It holds each row to the architecture's verdict, written from the field widths and not from the encoder.
- It runs a control: under `gnu/*fp-radix-mutant*` (the reader with no FP spelling kept), the radix rows must be caught.
- It has a64i check every word (words-check: a64i's decode of the word against its own lowering of the form).
- It requires these files to be the run's, as SHA256SUMS lists them (`--record` writes them again).

## The lines

There is one file per family. Each line is:

    TEXT<TAB>// VERDICT ours: [0xB0,0xB1,0xB2,0xB3]
    TEXT<TAB>// VERDICT ours: refused

- TEXT is the form as arbace.repr.asm.arm64.gnu prints it, with a tab between the mnemonic and its operands.
- The bytes are little-endian, as llvm-mc's `-show-encoding` prints them.
- VERDICT is the architecture's:
  - `ok`: it gives a word;
  - `refuse`: it has none (a field out of range, a value with no encoding, a register the form does not take);
  - `either`: the word is a choice of the assembler. Examples: an alias, a negative ADD written as a SUB, an unscaled offset
    taken as LDUR, SP as the Rn of ADDS, a W logical immediate whose upper 32 bits are ones (LLVM's `isLogicalImm` keeps the
    low 32).

## Running it (main's host)

    test/asm/encode-edges-arm64/judge.sh PATH/TO/llvm-mc

The judge runs `llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding` on each line alone and compares the result with the
`ours:` field:

| llvm-mc | ours    | class                                                             |
|---------|---------|-------------------------------------------------------------------|
| word W  | W       | the same                                                          |
| error   | refused | the same                                                          |
| word    | refused | refused by Arbace alone: a refusal by name, not a fault           |
| word W' | W       | FAULT differ: Arbace encodes something else                       |
| error   | word    | FAULT accepted: Arbace takes what LLVM refuses                    |
| error   | word    | either, on a line whose verdict is `either`: named, not a fault   |

It also prints an `unlike` line where llvm-mc's verdict is not the pack's (an `ok` line LLVM refuses, or a `refuse` line it
encodes). Such a line is an error in the table, not in the encoder. The judge exits 1 on any fault.

To check the judge itself, with no llvm-mc, run `bin/repr-asm --arch arm64 encode-edges`:

- A stub llvm-mc that answers each line with the pack's own word must give every line the same.
- The same stub with one word's first byte changed must give exactly one `FAULT differ`.

The pack's shasum: `sha256sum -c SHA256SUMS` in this directory.

## The table as written (2026-12-24, with the guard)

| family      | rows  | ours: a word | ours: refused | ok   | refuse | either |
|-------------|-------|--------------|---------------|------|--------|--------|
| addsub-imm  | 212   | 108          | 104           | 88   | 72     | 52     |
| addsub-reg  | 488   | 287          | 201           | 275  | 201    | 12     |
| bitfield    | 160   | 95           | 65            | 95   | 60     | 5      |
| branch      | 116   | 73           | 43            | 73   | 43     | 0      |
| condsel     | 161   | 148          | 13            | 148  | 13     | 0      |
| dataproc    | 103   | 78           | 25            | 78   | 25     | 0      |
| exclusive   | 85    | 61           | 24            | 49   | 16     | 20     |
| fp          | 632   | 607          | 25            | 605  | 23     | 4      |
| ldst-imm    | 239   | 102          | 137           | 99   | 83     | 57     |
| ldst-pair   | 56    | 37           | 19            | 37   | 18     | 1      |
| ldst-reg    | 66    | 46           | 20            | 34   | 20     | 12     |
| logical-imm | 7190  | 6664         | 526           | 6662 | 524    | 4      |
| move-wide   | 78    | 47           | 31            | 47   | 27     | 4      |
| radix       | 92    | 60           | 32            | 60   | 31     | 1      |
| shift-imm   | 64    | 48           | 16            | 48   | 16     | 0      |
| system      | 21    | 18           | 3             | 18   | 3      | 0      |
| all         | 9763  | 8479         | 1284          | 8416 | 1175   | 172    |

On this side, every `ok` row gets a word and every `refuse` row is refused. Of the 172 `either` rows:

- the encoder refuses 103 (the alias spellings it does not take);
- the guard refuses 6 (values past 32 bits, below);
- the emitter gives a word for 63.

The table's last column (`emitter`) says which, for every row. a64i's check: 8479 of 8479 words equal.

## The guard: a 32-bit instruction's immediate past 32 bits

emit-imm-guard-1224 puts a guard on the emitter's encoding (arbace.repr.asm.arm64.fit, called by arbace.kernel.native.arm64's
`encode-word`). An instruction whose first operand is a W register, with an integer immediate outside −2^31 ≤ v < 2^32, is
refused by name, with the instruction and the value. It is never cut to its low 32 bits. Built as main ruled, not ruled by the
user.

The encoder reads such a value as LLVM's parser does, by its low 32 bits:

- `mov w0, #4294967296` gives movz w0, #0. The MOVZ and MOVN aliases mask the value, after AArch64_AM::isMOVZMovAlias.
- `and w0, w1, #-2147483649` gives #0x7fffffff. A logical immediate whose bits above 32 are all ones is taken as a bitwise
  NOT, as AArch64Operand::isLogicalImm does.

The encoder holds every other field to its range itself and refuses past it: a shift's, a bitfield's, an offset's, a branch's.

The guard brings 13 rows to the table:

- `tst w1, #-2147483649` (either);
- `mov w0` past 32 bits (4294967296, −2147483649, 0x1ffff0000, −4294967296; either);
- `mov w0` within 32 bits (5 rows, ok);
- `mov x0` with the same values (3 rows, ok).

The 6 rows the guard refuses are `and` and `tst w`, #−2147483649, and the four `mov w0`. The emitter's own forms write none of
them: it builds its constants on X registers with movz and movk.

The guard's control (guard-off, `fit/*guard*` false): the 6 rows are all encoded with the guard off, and `mov w0, #4294967296`
is then 52800000 (movz w0, #0). With the guard on, it is refused by name.

The cost is measured as for amd64 (test/asm/encode-edges-amd64/README.md):

- The templates' test writes the same images with the guard, apart from its source line labels.
- The default sample's digests are unchanged.
- The guard takes 35–44 ms over all 52,815 words of native-sample's arm64 image, about 0.7 µs a call: at most 7 ms for its
  9,156 distinct forms, against 2.5–4 s of emission.

The new lines have not been through llvm-mc yet.

Main's first run of judge.sh, with llvm-mc 23.1.5 over the 9,708 lines of the first pack, found no word that differs. It found
these lines that the pack's verdict had wrong, and they are now `either`:

- `fcmp d0, #0` and `fcmp s0, #0`, the zero the emitter writes. LLVM wants `#0.0` ("too few operands for instruction"); GNU as
  takes `#0`.
- `sxtb`, `sxth` and `sxtw x0, x1`. LLVM takes an X source; Arbace refuses it by name.
- `fmov d0, #0`. LLVM takes it as `fmov d0, xzr`, and enc refuses it.

The second pack, 9,750 lines, by the same llvm-mc: no word differs, and the judge exits 0 (2026-12-24).

The decimal `fmov` immediates were also against the first pack's verdict. They encode again, as the next section says.

## The radix rows: an FP immediate's spelling

LLVM's AArch64AsmParser (tryParseFPImm) reads an FP immediate's token by its spelling:

- `#0x10` is the encoded imm8 (4.0). `#0x100` and `#-0x10` are errors ("encoded floating point value out of range").
- `#16` is the value 16.0. `#010` is 10.0, read as a real and not as octal. `#0b11` and `#0X10` are errors.

The reader once kept only the integer, so the spelling was lost, and enc gave `#0x10` 16.0's word (1e661000) and `#010` 8.0's.
Each was another word, with no error. The first commit refused every integer, decimals included.

Now the reader keeps the spelling (arbace.repr.asm.arm64.gnu's fp-spelling), where an instruction of `fp-imm-mnemonics` writes a
bare integer that is not decimal:

- `#0x..` becomes `(hex N WIDTH)`, which enc and lenc take as the imm8 itself (enc/fp-imm8-of). Past 255 or negated, it is
  refused by name: "operands: fmov: encoded floating point value out of range".
- Any other spelling becomes `(float "010")`, the spelling read as a real. One that reads as none (`0b11`, `0X10`) is refused.
- A decimal keeps its value, so `fmov d3, #3` encodes as before.

The printer writes `#0x10` and `#010` back as they were written. Each radix row is read from its text, and its word must be the
word of its float (`fmov d0, #0x10` must give `fmov d0, #4.0`'s).

The control is `gnu/*fp-radix-mutant*`: the reader with no spelling kept, as before. Under it, the 54 rows marked "the
control's" are read again, and each must give another word, or a word where LLVM has none. All 54 are caught.

Two cases remain outside this table:

- An expression such as `#0x10+1` is taken by its value; LLVM reads one token and refuses the rest.
- A spelling LLVM reads as none is refused here with "operands: fmov", not with LLVM's own words.
