# The amd64 encoder at its edges, for llvm-mc

amd64-encode-edges-1224. These are the instruction forms the native emitter writes (arbace.kernel.native.amd64; its templates'
enumeration, `arbace.kernel.native templates`, gives 1,326 forms in 212 shapes), at the edges its enumeration leaves out.

Each form is encoded as the emitter encodes it: the asm crop's matcher and encoder, arbace.asm.amd64.asm's assemble-one, with a
short branch relaxed. Each line records the architecture's verdict and Arbace's answer, so that llvm-mc 23.1.5 can judge the
answer on a host that has it. The VM that wrote the pack has no llvm-mc.

## What holds these forms already

- **encode-check over mc-x86:** about 301,000 stated encodings of LLVM's MC tests, each held to llvm-mc's bytes.
- **`bin/repr-asm limits`:** test/asm/limits/amd64.tsv, 1,092 rows of immediates and displacements at their fields' limits,
  held to llvm-mc 23.1.5's bytes. Its registers are mostly rax and rbx.
- **The loader's own check** (go/arbace/corecheck/check_x86.ae): every instruction of an image decoded by x86i must have the
  matcher's MCInst text, inside a whitelist. Executables (`*exe*`) do not go through the loader.
- **The templates' test** (`bin/core-kernel native-sample --only templates`): every form the emitter's source can write, with
  its unknowns enumerated, judged by the loader's check. That enumeration uses two registers (r8, rdi), two displacements
  (0, 8) and fourteen immediates.

This pack fills the holes those leave:

- **Addressing:** each of the sixteen bases and RIP, each index but rsp at scales 1, 2, 4 and 8, and the displacements 0, ±1,
  127, 128, −128, −129 and the disp32 ends. rbp and r13 as bases (always a displacement), rsp and r12 (always a SIB). An index
  with no base, and an absolute address.
- **Immediates:** imm8 against imm32, imm32 sign-extended to 64 bits (0x7fffffff, 0x80000000, −0x80000000), movabs, the 32-bit
  operations' unsigned range, and the short forms of rax, eax, ax and al.
- **The 8-bit registers:** spl, bpl, sil and dil (REX), r8b to r15b, and ah, ch, dh and bh, which cannot share an instruction
  with a REX prefix.
- **Shifts:** by 0, 1, 2, 31, 32 and 63, by CL, at each width; shld, shrd, bt and btc.
- **SSE's and AVX's memory forms:** xmm8 to xmm15 against r12, r13, rsp, rbp and RIP bases; VEX's R, X and B.
- **Atomics:** cmpxchg, xadd and xchg at each width, locked and not; cmpxchg8b and cmpxchg16b.
- **lea at each scale:** 0, 3 and 16 are refused.

A branch's reach is not here. It is the emitter's layout (always rel32: JCC_4 and JMP_4), and the loader's boundary check holds
it, with x86i's decode of each rel32 against an instruction's start.

## The judge on this side

`bin/repr-asm encode-edges` (`--arch amd64`, the default) runs test/asm/encode-edges-amd64.ae, which does four things:

- **The verdict:** each row is held to the architecture's verdict, written from the SDM's operand and field rules and not from
  the encoder.
- **x86i's decode:** every word is decoded alone by x86i (`x86i decode-hex`). Its text must be the matcher's MCInst (the
  loader's rule, each integer read modulo the instruction's width). It must also hold the form's own registers, its memory
  operand (base, scale, index and displacement) and its immediate, apart from an operand the opcode holds: the accumulator of a
  short form, the count 1 and CL.
- **The judge's control:** each word with its last byte changed must be found. 3,295 of 3,295 are; mfence is left out, because
  its ModRM's r/m is a field the CPU ignores.
- **The pack:** these files must be the run's, as SHA256SUMS lists them (`--record` writes them again).

## The lines

There is one file per family. Each line is:

    TEXT<TAB># VERDICT ours: [0xB0,0xB1,...]
    TEXT<TAB># VERDICT ours: refused

TEXT is the form in AT&T syntax, as repr/asm prints it; each reads back to its form. The bytes are as llvm-mc's `-show-encoding`
prints them. VERDICT is the architecture's:

- `ok`: it gives an encoding;
- `refuse`: it has none (rsp as an index, a scale of 3, an imm32 that does not sign-extend to the value, ah with REX, a disp32
  out of range);
- `either`: the encoding is llvm-mc's own choice (see below).

## Running it (main's host)

    test/asm/encode-edges-amd64/judge.sh PATH/TO/llvm-mc

The judge runs `llvm-mc -triple=x86_64 -show-encoding` on each line alone and compares the result with the `ours:` field. When
both give bytes and they differ, it decodes both with `llvm-mc -triple=x86_64 -disassemble` and compares the texts.

Main's run of judge.sh with llvm-mc 23.1.5 on 9388cbc717: "3588 lines: 3588 the same, 0 other, 0 differ, 0 accepted by Arbace
alone, 0 unlike the pack's verdict". Every word of ours was llvm-mc's own bytes, so the judge never reached its `-disassemble`
path. That path has run only against `bin/repr-asm encode-edges`' stub llvm-mc, never against the real one.

| llvm-mc | ours                                    | class                                                      |
|---------|-----------------------------------------|------------------------------------------------------------|
| bytes B | B                                       | the same                                                   |
| error   | refused                                 | the same                                                   |
| bytes   | other bytes that decode the same        | other: a longer or shorter right encoding, a prefix's place |
| bytes   | refused                                 | refused by Arbace alone: a refusal by name                 |
| error   | bytes, on an `either` line              | either: named, not a fault                                 |
| bytes   | bytes that decode to another instruction | FAULT differ                                              |
| error   | bytes, on an `ok` or `refuse` line      | FAULT accepted                                             |

It also prints an `unlike` line wherever llvm-mc's verdict differs from the pack's; that is an error in the table, not in the
encoder. The judge exits 1 on any fault.

`bin/repr-asm encode-edges` checks the judge itself on a stub llvm-mc:

- With its own bytes, every line is the same.
- With one byte changed, there is exactly one `FAULT differ`.
- With one line answered by a CS prefix before its bytes, there is exactly one `other`.

The pack's shasum: `sha256sum -c SHA256SUMS` in this directory.

## The either rows: llvm-mc's own takes, the same here

- **An absolute address of 0x80000000** (`movq 2147483648, %rdx`): llvm-mc writes the disp32 0x80000000. In 64-bit mode that is
  sign-extended to 0xffffffff80000000 (test/asm/limits/amd64.tsv). x86i reads −2147483648 where the matcher's MCInst holds
  2147483648, so the loader would refuse the image.
- **`movq $imm, %reg` past imm32:** llvm-mc writes it as movabsq (MOV64ri).
- **A 32-bit operation's immediate past 32 bits** (`addl $4294967296, %eax`): llvm-mc truncates it (05 00000000; limits'
  rows), and so does the encoder.
- **A byte's immediate past 8 bits:** truncated the same way.
- **A shift's count past the width** (64, 255): an imm8 the CPU masks.
- **`lock` on a mov:** #UD on the CPU, but llvm-mc writes the prefix.

Truncation is a value that encodes to something else without a word, in llvm-mc as here. The emitter never writes such a value:
its 32-bit operations take an unsigned 32-bit value. For a loader's image, the loader's text check would refuse one, because
x86i's decode would not be the MCInst. An executable has no such check. An emitter-side guard (an immediate within its
instruction's width, signed or unsigned) would close it. Whether to add one is left to the user; it is not built.

## The table as written (2026-12-24)

| family  | rows | ours: bytes | ours: refused | ok   | refuse | either |
|---------|------|-------------|---------------|------|--------|--------|
| address | 1486 | 1478        | 8             | 1477 | 8      | 1      |
| atomic  | 104  | 102         | 2             | 101  | 2      | 1      |
| byte    | 612  | 496         | 116           | 494  | 116    | 2      |
| imm     | 864  | 716         | 148           | 660  | 148    | 56     |
| lea     | 65   | 62          | 3             | 62   | 3      | 0      |
| shift   | 200  | 185         | 15            | 149  | 15     | 36     |
| short   | 133  | 133         | 0             | 129  | 0      | 4      |
| sse     | 124  | 124         | 0             | 124  | 0      | 0      |
| all     | 3588 | 3296        | 292           | 3196 | 292    | 100    |

On this side, every `ok` row gets bytes, every `refuse` row is refused (by name), and every `either` row gets bytes. x86i's
decode of the 3,296 words: 3,295 as the form and the matcher say, and one `either` (the absolute 0x80000000), 0 faults.
