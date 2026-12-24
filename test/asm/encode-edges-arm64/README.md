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
- It runs a control: `enc/*fp-int-mutant*`, the integer FP immediate the cure refuses, must be caught.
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

It also prints an `unlike` line where llvm-mc's verdict is not the pack's (an `ok` line LLVM refuses, or a `refuse` line it
encodes). Such a line is an error in the table, not in the encoder. The judge exits 1 on any fault.

To check the judge itself, with no llvm-mc, run `bin/repr-asm --arch arm64 encode-edges`:

- A stub llvm-mc that answers each line with the pack's own word must give every line the same.
- The same stub with one word's first byte changed must give exactly one `FAULT differ`.

The pack's shasum: `sha256sum -c SHA256SUMS` in this directory.

## The table as written (2026-12-24)

| family      | rows  | ours: a word | ours: refused | ok   | refuse | either |
|-------------|-------|--------------|---------------|------|--------|--------|
| addsub-imm  | 212   | 108          | 104           | 88   | 72     | 52     |
| addsub-reg  | 488   | 287          | 201           | 275  | 201    | 12     |
| bitfield    | 160   | 95           | 65            | 95   | 63     | 2      |
| branch      | 116   | 73           | 43            | 73   | 43     | 0      |
| condsel     | 161   | 148          | 13            | 148  | 13     | 0      |
| dataproc    | 103   | 78           | 25            | 78   | 25     | 0      |
| exclusive   | 85    | 61           | 24            | 49   | 16     | 20     |
| fp          | 632   | 606          | 26            | 606  | 24     | 2      |
| ldst-imm    | 239   | 102          | 137           | 99   | 83     | 57     |
| ldst-pair   | 56    | 37           | 19            | 37   | 18     | 1      |
| ldst-reg    | 66    | 46           | 20            | 34   | 20     | 12     |
| logical-imm | 7189  | 6665         | 524           | 6662 | 524    | 3      |
| move-wide   | 66    | 39           | 27            | 39   | 27     | 0      |
| radix       | 50    | 16           | 34            | 16   | 34     | 0      |
| shift-imm   | 64    | 48           | 16            | 48   | 16     | 0      |
| system      | 21    | 18           | 3             | 18   | 3      | 0      |
| all         | 9708  | 8427         | 1281          | 8365 | 1182   | 161    |

On this side, every `ok` row gets a word and every `refuse` row is refused. Of the 161 `either` rows, Arbace refuses 99 (the
alias spellings it does not take) and gives a word for 62. a64i's check: 8427 of 8427 words equal.

## The radix rows: what was cured

The reader writes `fmov d0, #0x10` and `fmov d0, #16` as the same form, `(imm 16)`, because it keeps no radix. LLVM reads them
differently (AArch64AsmParser's tryParseFPImm): `#0x10` is the encoded imm8 (4.0), and `#16` is the value 16.0. So any word for
`(imm 16)` is right for one text and silently wrong for the other. Before the cure, enc gave 16.0's word (1e661000) for both,
`fmov d0, #-0x10` encoded where LLVM refuses it, and FP16's `fmov h0` went the same way through lenc.

Now an integer is not an FP immediate (enc/fp-value). The refusal says so by name: `operands: fmov: an integer is no
floating-point immediate (… the form keeps no radix): write the value as a float`. A float such as `#16.0` is unchanged.

Zero is unaffected, because fcmp and fcmeq's `#0` stands for `#0.0`: the native emitter writes fcmp's zero as `(imm 0)`. The
emitter writes no other FP immediate, so the cure reaches the asm crop's text path only.

The `radix` file holds these rows. Under the mutant, 23 of them encode again, and the run requires every one of the 23 to be
caught.
