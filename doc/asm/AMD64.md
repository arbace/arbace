# amd64: the table, the matcher and the encoder (AX2)

The machine half of the x86-64 crop (doc/asm/AMD64-SURVEY.md §7.2, §8.2; the forms are doc/asm/SPEC.md's). AX2's first slice:
the instruction table generated from LLVM's TableGen files by Arbace's own TableGen, the AT&T matcher and the encoder of the
legacy, VEX and XOP encodings (EVEX since its second slice), the check of `MC/X86`'s stated encodings by their own CHECK lines, and since
its third slice the printer (§5) and the CHECK texts' print level. No LLVM tool runs in any of it; llvm-tblgen and llvm-mc are the
oracle tier's, by hand.

## 1. The table (`asm/amd64/table.edn`)

Generated, committed, checked by regeneration (`bin/repr-asm table gen|check`; the Makefile's `repr-asm-table`,
`repr-asm-table-check`), like repr/ocaml's and repr/haskell's tables.

- **Source.** llvm-project 23.1.5's `llvm/lib/Target/X86/X86.td` and what it includes (`llvm/include/llvm/{Target,CodeGen,IR}`:
  144,000 lines in 106 files), from the release tarball pinned in `test/asm/corpora.edn` (`:tables`), extracted with the corpora
  by `bin/repr-asm corpus extract`.
- **TableGen** (`arbace.tablegen`): the language read and evaluated after `TGLexer.cpp`, `TGParser.cpp`, `Record.cpp` and
  ProgRef: the preprocessor's `#ifdef`, classes with template arguments (positional and named; the let stack around a class's
  definition applied after its superclasses, ParseObjectBody's ApplyLetStack, since AX2's fourth slice), defs, multiclasses and
  `defm` (several multiclasses in one defm, the defm's classes after them), `let` (fields and bit ranges), `foreach`,
  `defvar`, `defset`, `if`, values (bits, lists, dags, `!` operators, `!cond`, anonymous records `C<...>`), names pasted with
  `#`. A record's fields are made as TGParser makes them (superclasses in order, a later one's field overriding; the body;
  the let stack; for a defm's records its classes and the let stack around it, level by level outwards) and evaluated
  lazily against the finished record (TableGen's late resolution). The generator keeps only the fields it reads of the
  instructions and aliases (evaluated when each record is complete) and drops the fields of the record kinds it never reads
  (intrinsics, patterns, scheduling): about 2 minutes, 1.2 GiB.
- **The matchables** (`arbace.asm.amd64.gen`, after `AsmMatcherEmitter.cpp`): each instruction and `InstAlias` of the AT&T
  variant (not `isCodeGenOnly`, no `#` in its string, no operand written twice), its string flattened
  (`FlattenAsmStringVariants`: the outer `{a|b}` only) and tokenized with the variant's characters; the operand classes
  (register sets named as LLVM names them, by CodeGenRegBank's order: the size info, the larger set, the name; singleton
  registers; the `AsmOperandClass` records with their predicate and render methods; tokens); the order of
  `shouldBeMatchedBefore` (mnemonic, operand count, the classes' partial order, the record position for `HasPositionOrder`,
  the number of required features) by a stable merge sort; the conversion of each matchable into the machine operands (an
  asm operand rendered, a tied operand copied, an alias's fixed register or immediate). The `MnemonicAlias` records
  (`applyMnemonicAliases`), the assembler predicates, the registers (AsmName, HWEncoding) and each instruction's encoding
  fields (`X86Inst`: opcode, format, map, prefix, operand and address size, encoding, immediate, the VEX/EVEX bits,
  `CD8_Scale`, the operands and ties) of the matchables' instructions and of those processInstruction rewrites them into
  (optimizeShiftRotateWithImmediateOne's shifts by 1). Since the third slice the printer's fields too (after `AsmWriterInst.cpp` and
  `AsmWriterEmitter.cpp`): each instruction's `:print`, its AT&T AsmString (variant 0) parsed into literal fragments and
  `[MI-OPERAND PRINT-METHOD]` for each `$operand` (the Operand's or RegisterOperand's `PrintMethod`, else `printOperand`), and
  `:print-aliases`, printAliasInstr's patterns (InstAliases of `EmitPriority` 1 or more with no more operands than their
  instruction, their conditions on the MCInst's operands, the ambiguous ones dropped): X86 has three, `aad`, `aam`, `xstorerng`.
- **Its oracle** (`bin/repr-asm table oracle`, by hand): llvm-tblgen 23.1.5's `-gen-asm-matcher` on the same files; its
  `MatchTable0` and the table's matchables are the same 23,014 rows in the same order with the same classes (MatchTable1 and
  `:match-intel` 22,609). Since AXS37 (`test/asm/table_oracle.ae`) also each row's conversion (ConversionTable's steps by
  convertToMCInst's cases: the asm operand, its render method and machine-operand count, TiedAsmOperandTable's result operand,
  the immediates and registers), every `:insns` entry's encoding fields, operands (MIOperandInfo's counts), defs and ties
  against `-print-records`' resolved fields, and every `:print` and `:print-intel` against `-gen-asm-writer`'s
  printInstruction decoded (AsmStrs, the OpInfo words, each fragment's command): 20,477 entries, equal.
- **The conversion** (since AXS37) is buildInstructionResultOperands': an operand of one machine operand tied to an earlier one
  copies it (`[:t EARLIER]`); else the first asm operand whose name, canonicalized to the untied operand (`$src1` tied to
  `$dst` is `$dst`, buildInstructionOperandReference), is the operand's renders it (`[:a K]`); else one immediate 0.

## 2. The matcher (`arbace.asm.amd64.asm`)

An AX1 form's operands as `X86Operand`s (registers by AsmName, `%dbN` as `%drN`, the 64-bit-only registers refused outside
64-bit mode; immediates and displacements folded when constant, `.set`/`=` constants inlined as LLVM's parser does; memory
with mode and size 0, AT&T's), then `parseInstruction`'s rewrites (`{disp8}`, `{disp32}`, `{vex3}`, `.d8`/`.d32`, `lock`/`rep`/
`notrack` as flags, the prefix words cs, ds, rex64, data16, xacquire... as instructions of their own, `data32` in 16-bit mode,
`setXXb`, the comparison predicates of `cmpXXps`/`vcmpXX*`/`vpcmpXX*`/`vpcomXX*`, the string instructions' default operands,
`(%dx)`, `mov` of a segment register, x87's `fsub`/`fdiv` alone, `finit`'s FWAIT), `MatchInstructionImpl` (the mnemonic
aliases, the entries of the mnemonic in order, each operand's class, the assembler predicates for the mode, X86's
`checkTargetMatchPredicate`), `matchAndEmitATTInstruction`'s suffix retry and its messages, `processInstruction` (VEX3 to
VEX2, `int $3`, shifts by 1). `.code16gcc` matches as 32-bit.

## 3. The encoder

`X86MCCodeEmitter::encodeInstruction` with LLVM's choices (AXS5 (a): the mode `:llvm`): the segment, `rep`, address-size,
operand-size, `lock` and mandatory prefixes, REX (W, R, X, B; `%spl`-`%dil`), VEX2 or VEX3 (`determineOptimalKind`) and
XOP, the maps, every legacy and VEX format, ModRM, SIB and the displacement's choices (none, disp8, disp32; 16-bit
addressing; RIP-relative), the immediates, `Imm8Reg`, and fixups (a symbolic value's bytes shown as llvm-mc shows them,
`A`, `B`, ...). Since AX2's second slice EVEX too (AVX-512, AVX10, AVX512-FP16's maps 5 and 6, map 7): `emitVEXOpcodePrefix`'s
EVEX operands form by form (R and R' of ModRM.reg, B and X of ModRM.rm, X of a memory index and V' of a VSIB index, vvvv and
V', aaa from the opmask), the instruction's W, z, L'L, b and U, the embedded rounding (`{rn-sae}`...`{rz-sae}` an immediate
rendered into L'L with EVEX.b, `{sae}` a token: L'L zero), the broadcast's `{1toN}` (its own instruction, EVEX.b), and the
displacement compressed by `CD8_Scale` (`isDispOrCDisp8`: disp8*N when aligned and in range, else disp32); the matcher takes
`%xmm16`-`%xmm31`, `%ymm16`-`%ymm31`, `%zmm`, `%k0`-`%k7` (the 64-bit-only ones refused outside 64-bit mode, as
`MatchRegisterByName` does), the opmask and `{z}` decorations, the mask pairs of `vp2intersect` (`addMaskPairOperands`) and
the `{evex}` pseudo prefix (`checkTargetMatchPredicate`). Since AX2's fourth slice APX: the extended GPRs `%r16`-`%r31` at each width
(UseApxExtendedReg: an instruction takes them when canUseApxExtendedReg says so, EVEX or the legacy maps OB and TB but XSAVE*/XRSTOR*),
REX2 (`D5`, its M R4 X4 B4 W R X B; chosen when a register's bit 4 is set, for the ExplicitREX2 instructions JMPABS, PUSHP and POPP, or
by `{rex2}`; its M bit the 0F escape), EVEX map 4 with APX's fields (B4 of a GPR rm or base, not inverted; X4 of an index in EVEX.U; the
new data destination in vvvv, hasNewDataDest, skipped by the forms' operand walk; NF in aaa's bit 2; CCMP's and CTEST's `{dfv=...}` in
vvvv and their condition in V' and aaa), `{nf}` (checkTargetMatchPredicate's ForcedNoFlag, CFCMOV excepted), `{evex} cmp`/`test` as
`ccmpt`/`ctest {dfv=}` (replaceWithCCMPCTEST), the shift by 1 of an NDD form (ROL8r1_ND, DisassembleOnly, in the table for it),
validateInstruction's high byte registers with EVEX, REX2 or REX (`can't encode 'ah' ...`), and VEX's maps 5 and 7 (AMX-FP8, USERMSR,
MSR_IMM). Not yet: relaxation (llvm-mc's `-show-encoding` prints the unrelaxed instruction, so the stated encodings need
none; objects do, AX4), gas's mode (`:gnu`, AXS5).

## 4. The check (`arbace.asm.amd64.check`, `bin/repr-asm encode-check`)

Each `MC/X86` file's RUN lines give its runs (mode from the triple, the FileCheck prefixes, `-show-encoding`, `not llvm-mc`);
its statements are read by AX1's reader and assembled in each run's mode (`.code16`, `.code32`, `.code64`, `.code16gcc`
followed); each stated encoding (`<PREFIX>: ... encoding: [...]`) is matched as FileCheck matches it in llvm-mc's output: the
first instruction, from the last one matched on, whose `encoding: [...]` the pattern matches (`{{regex}}`, blanks collapsed).
An unmet one is classed (`test/asm/divergences-encode.edn`). An error test's `error:` lines are matched in order against
the assembler's own messages. Rows by file in `test/asm/encode-results-amd64.edn`; negative controls in
`test/asm/controls-encode.txt` (a test's statements judged against another test's CHECK lines must fail).

Its print level (AX2's third slice): each run's statements are printed (§5), and each CHECK line's text (its part before an
`encoding:`, a trailing `#` dropped) of a run that is not an error test is held to the printed lines as FileCheck holds it to
llvm-mc's output: forward from the last match, the rest of the matched line first (`-SAME` only there), blanks collapsed, the
encoding's comment beside the text when the run shows encodings. A text of a line the printer does not make (a directive, a label,
an assignment, a fixup's or a verbose comment, an MCInst dump, a diagnostic: by its content, or its first word no instruction's
mnemonic) is classed by its kind; the runs whose output is not this printer's (Intel's output variant, another tool reading an
object, the LFI rewriter, options that change the instructions) by the run. The rows' `:text` in `test/asm/encode-results-amd64.edn`,
the classes `test/asm/divergences-print.edn`, the negative controls `test/asm/controls-print.txt` (other instructions, another mode,
and a test's own statements printed with immediates in hex). `--record` only from a run with no failure at either level.

## 5. The printer (`arbace.asm.amd64.print`)

`X86ATTInstPrinter::printInst` over the matcher's MCInst (the table's instruction, its operands `{:reg}`, `{:imm}`, `{:expr}` after
processInstruction, the statement's flags): `printInstFlags` (lock, notrack, rep and repne, `{nf}`, `{vex}` `{vex2}` `{vex3}`
`{evex}` from the statement or the instruction's explicit prefix, `{disp8}` `{disp32}`), `callq` for CALLpcrel32 in 64-bit mode,
`data32` for DATA16_PREFIX in 16-bit mode, then printAliasInstr, `printVecCompareInstr` (`cmp`/`vcmp`/`vpcmp`/`vpcom` with the
predicate in the mnemonic, `{1toN}` and `{sae}`, the mask), else the instruction's `:print` fragments with the print methods
(`printOperand`, `printMemReference` and the `print*mem` methods, `printSrcIdx*`, `printDstIdx*`, `printMemOffs*`, `printU8Imm`,
`printSTiRegOperand`, `printCondCode`, `printCondFlags`, `printRoundingControl`, `printPCRelImm`, `printVKPair`). Immediates as
`formatImm` writes them (decimal, `--print-imm-hex` hex); expressions as `MCExpr::print` (only `+`/`-` group without parentheses,
`X-42` for an addition of a negative constant, symbols quoted when needed, a specifier after the symbol, `tlscall`/`tlsdesc` in lower
case, a specifier after an expression put on its symbols as `applyModifierToExpr` does; a negative literal is the text's unary minus,
and a constant subexpression that needed parentheses where it stands is folded as LLVM's parser folds a parenthesized one).
`printExprOperand`'s parentheses around an expression starting with `$`. Not printed yet (classed): a directional local label (`1f`:
llvm-mc's `.Ltmp` name) and the location counter.

By hand (`bin/repr-asm print-oracle`, the oracle tier): every AT&T file's printed lines against the host's llvm-mc 23.1.5 run with
the file's triple, file by file.

## 6. Intel syntax (AX3)

The table's Intel variant (§1): `:match-intel` (MatchTable1, llvm-tblgen's row for row by hand), `:aliases-intel`,
`:print-aliases-intel` and each instruction's `:print-intel`, made by the same generator with variant 1's flattening, the empty
register prefix (an isolated token naming a register is a singleton class) and `;` as the comment delimiter.

The matcher (`arbace.asm.amd64.asm`, `*intel*` true for a statement read in Intel, `*variant*` the table): the operands in the text's
order; parseIntelOperand's address swaps (an index with RIP drops the base; without a written scale ESP/RSP as index and a vector register
as base swap; SI/DI as base with BX/BP as index swap; a scale with a 16-bit index refused); the value as the expression state machine
computes it (one symbol plus the rest folded, `intel-value`; two symbols refused); a bracketed or sized `jmp`/`call` target not a direct
branch (`isAbsMem`); matchAndEmitIntelInstruction (`call`, `jmp`, `push`, `pop` with an unsized memory operand at the pointer's width; a
push of a constant that fits matched in AT&T's table with the mode's suffix; an unsized memory operand tried at 8 ... 512 bits, each new
instruction a match; one match wins, more is `ambiguous operand size for instruction`); the comparison predicate taken from the mnemonic
appended last; the string instructions' defaults in Intel's order; `xlat mem8` as `xlatb`.

The printer (`arbace.asm.amd64.print`, `*intel*` true for `-output-asm-variant=1`): X86IntelInstPrinter's printOperand (no `%` or `$`,
an expression after `offset`), printMemReference (`seg:[base + scale*index + disp]`, ` - N` after a register), the `print*mem` size words,
printSrcIdx, printDstIdx (`es:[...]`), printMemOffs, printU8Imm, printSTiRegOperand, printVecCompareInstr's Intel layout (destination and
mask first, the memory size its encoding implies), printAliasInstr from `:print-aliases-intel`, and Intel output's quoting of register
names and keywords (populateReservedIdentifiers).

The check (§4): each run reads the file in its own syntax (`-x86-asm-syntax=intel` in the run's own command), `.intel_syntax` and
`.att_syntax` switch it statement by statement, and the CHECK texts are held to the printer of the run's output variant (the last llvm-mc
of the pipe). The cross-syntax judge (`cross-judge`): every matched instruction of the file's first AT&T run printed in Intel, read back
and matched in the statement's mode with the file's constant symbols, the same instruction and operands (quoted and bare names one);
the rows' `:cross`, the classes `test/asm/divergences-cross.edn`, the controls `test/asm/controls-cross.txt` (`control-cross`).

## 7. Objects (AX4, first slice)

`arbace.asm.amd64.obj` assembles a file's forms into an ELF64 relocatable object as `llvm-mc -filetype=obj` writes it, and
`arbace.asm.elf` writes the object and reads any ELF64 object back (doc/asm/AMD64-SURVEY.md §7.3; "As built: AX4 (first slice)").

- **The streamer** (MCObjectStreamer, MCELFStreamer): sections by name and group, made by `.text`, `.data`, `.bss`, `.section`
  (ELFAsmParser's defaults by name, the flags `awxMSTGoeR`, the types, the merge size, the linked-to symbol of `o`, the comdat group),
  `.pushsection`/`.popsection`/`.previous`; each section a list of chunks as MC's fragments are: data (bytes and fixups), a relaxable
  instruction, an alignment, a fill (`.zero`, `.skip`, `.space`, `.fill`, `.lcomm`'s zeros), NOPs (`.nops`); `.text` made first and aligned
  to 4 by an empty code alignment (initSections). Labels (local `1:` labels and `.` as temporary symbols), `.globl`, `.weak`, `.local`,
  `.hidden`, `.protected`, `.internal`, `.type` (CombineSymbolTypes), `.size`, `.comm`, `.lcomm`, assignments (`=`, `.set`, `.equ`: a
  variable, its value followed), `.byte` ... `.quad`, `.ascii`, `.asciz`, `.string`, `.align` (bytes on ELF), `.balign`, `.p2align` and
  their `w`/`l` forms (code alignment with NOPs in an executable section without a fill), `.even`, `.file` (STT_FILE), `.ident`
  (`.comment`), `.code16/32/64`. A symbol is registered in MC's order (its first label, attribute or use).
- **The instructions**: arbace.asm.amd64.asm's encoder, whose fixups carry X86MCCodeEmitter's kinds (FK_Data_N, reloc_signed_4byte and
  `_relax`, the RIP-relative kinds with the GOTPCRELX choices by opcode, reloc_branch_4byte_pcrel for `call`/`jmp`/`jcc` to a symbol's
  reference; since the asm branches' merge the prefix's kinds too: `_rex` under REX, `_rex2` under REX2, `_relax_evex` for ADD64's
  NDD and NF memory forms, and TLSCALL's FK_NONE at the instruction's start with no displacement) and the RIP-relative bias of a
  following immediate. An instruction that may need relaxation (JCC_1, JMP_1, the short
  immediate forms of X86EncodingOptimizationForImmediate.def with a symbolic immediate) is a chunk of its own; the rest is data.
- **The layout** (MCAssembler::layout, relaxOnce): the sections laid out, then relaxed to a fixed point, each pass forward with the
  stretch of a later target; a branch relaxed when its target is not resolved (a global or undefined symbol, another section) or out of
  a signed byte, or has a specifier; JCC_2/JMP_2 in 16-bit code. The relaxed branches' encodings (codegen-only in the table) are given
  after X86InstrControl.td.
- **The fixups** (evaluateFixup, X86AsmBackend, X86ELFObjectWriter, ELFObjectWriter::recordRelocation): the PC-relative bias (-1, -2,
  -4), resolved within a section for a local symbol, else a relocation: its type by kind, size and specifier (PC32, PLT32, 32, 32S, 64,
  PC64, 16, 8, GOTPCREL, GOTPCRELX, REX_GOTPCRELX, CODE_4_GOTPCRELX, GOT32/64, GOTPC32/64, GOTOFF64, TPOFF32/64, DTPOFF32/64, SIZE32/64, TLSGD, TLSLD,
  GOTTPOFF, CODE_4_GOTTPOFF, CODE_6_GOTTPOFF, TLSDESC, CODE_4_GOTPC32_TLSDESC, TLSDESC_CALL, PLTOFF64), against the section symbol for a defined local unless the specifier needs the symbol, a
  mergeable section's nonzero addend or a TLS section forbid it; a difference with its subtrahend in the fixup's section PC-relative.
- **CFI** (MCDwarf's FrameEmitterImpl, emitted after the layout): `.cfi_startproc [simple]`, `.cfi_endproc`, `def_cfa`,
  `def_cfa_offset`, `adjust_cfa_offset`, `def_cfa_register`, `offset`, `rel_offset`, `val_offset`, `restore`, `undefined`,
  `same_value`, `register`, `remember_state`, `restore_state`, `escape`, `gnu_args_size`, `signal_frame`, `return_column`,
  `personality`, `lsda` into `.eh_frame` (SHT_X86_64_UNWIND): the frames sorted by their CIE's key, a CIE for each (augmentation `zPLRS`,
  x86-64's initial frame state), an FDE for each (PC-relative `sdata4`), the advances from the final offsets.
- **The file** (`arbace.asm.elf`, ELFWriter): `.strtab` first (StringTableBuilder's tail-merged table, sorted by reversed names),
  each section's data aligned with its `.rela` after it in the table, the groups' sections, `.symtab` (STT_FILE, then the locals, then
  the rest in registration order; MC's membership: a symbol used by a relocation, else not temporary nor a section's; a group's
  signature that nothing defines or uses stands in `.group`, local when no directive binds it: `groups.s`), the
  relocations, the string table, the section headers.
- **The reader** (`read-object`): any ELF64 little-endian object's header, sections and bytes, symbols and relocations; `canonical`,
  the judge's view (the sections with contents, the symbols, the relocations, by name).
- **The check** (`bin/repr-asm object-check`): each file of `musl`, `synthetic` (`test/asm/obj/*.s`, Arbace's own) and `mc-x86-obj`
  (MC/X86's object tests for x86-64 ELF) assembled and held to llvm-mc 23.1.5's object recorded in `test/asm/records/obj-CORPUS-llvm-mc-
  23.1.5.edn` (made by hand, `object-record`, each object twice; pinned by its `.sha256`, checked first): byte for byte, else its sections,
  symbols and relocations compared (`:canonical` when only the layout differs); rows `test/asm/object-results-amd64.edn`, classes
  `test/asm/divergences-object.edn`, controls `test/asm/controls-object.txt` (a file's object against another's record).

### 7.1 What ordinary programs use (asm-ordinary-1225)

80 programs of ordinary amd64 assembly, 40 in AT&T's syntax and 40 in Intel's, held to GNU as 2.45.1 and to llvm-mc 23.1.5; the rows are
`test/asm/limits/data.tsv`'s, the run test `test/asm/run/assigned-again.s`. The shared assembler's, so arm64's and RISC-V's too:

- **A symbol means the assignment in force where it is written.** `.set p, f; call p; .set p, g; call p` calls f, then g; a use before
  any assignment takes the first; so does a constant beside a label (`.quad t+8*i` in a `.rept`). Before, every use had the last. A
  symbol that is `.globl` or `.weak`, used and then assigned again is refused by name: gas refuses it, llvm-mc writes its name twice.
- **Real numbers**: `.float`, `.single`, `.double` (decimal, `0x1.8p3`, `inf`, `nan`; a half rounded to even, where gas 2.45.1 is one off at
  some) and `.octa`. `0x10` and `0b11` without an exponent are refused, as llvm-mc does; gas reads them as decimal and says nothing.
- **`.uleb128` and `.sleb128`** of constants and of the distance of two labels of one section, the size found by the layout; a layout whose
  sizes chase each other (`a: .fill 4-(b-a); b:`) is refused by name, as gas does. `.sleb128 0xffffffffffffffff` is -1, one byte, as
  llvm-mc has it; gas writes ten.
- **`.subsection N`, `.text N`** for amd64 and arm64 (RVS76). **`.org`, `.skip`, `.rept`, `.if`** of a distance known before the layout.
- **Macros**: `.altmacro` (`local`, `<...>`, `%expr`, `&name`), `.exitm`, `.print`, `.warning`, `.error`, `.err`. Under `.altmacro` `"&a"` in a
  string and `local` on its own line are gas's, which llvm-mc has not. Blanks beside an operator are dropped (`m 1 + 2` gives 1+2, `m 5 -2` one
  argument, 5-2), and a comma ends an argument in `[ ]` and `{ }` too, not in `( )`: as llvm-mc has it, on both machines (`arguments.s`). gas's way is told below (Macros).
- **`. = . + 3`** moves the place as `.org` does.
- In Intel's syntax a symbol set to a distance not known yet (`.set len, end - msg` before both labels) is memory in `mov eax, len`, read
  at the value, as llvm-mc has it; gas takes the constant.
- **AT&T's register symbols** (asm-takes-1225): after `.set r, %rbx`, `r` is the register, `(r)` and `8(%rcx, r, 2)` the memory at it, the form
  of a name alone in parentheses marked `:paren`; the name is no symbol of the object's. `.quad r` is refused, as in llvm-mc (gas takes it for a
  symbol of the register's name), and so is `r = %st(1)`, which both take.
- **Quoted names** as values (`.quad "a b"`, `.set x, "a b"`), and `.ascii "a" "b"`, the strings joined; `.asciz "a" "b"` is refused, as in
  llvm-mc, where gas joins them. arm64's `.arch` and `.cpu` with `+crypto` and `+nocrypto` as llvm-mc's: SHA3 and SM4 with them from v8.4 on.

**What was wrong without a word (kernel-obj-read-1226)**, read against GNU as's manual and the ELF gABI; the rows are `test/asm/limits_check.ae`'s `own-lines`:

- **`.fill N, SIZE, VALUE`** with a SIZE above 4 repeats the value's lowest four bytes, the others zeros (it repeated all eight).
- **A section without contents** (`.bss`, `@nobits`) given anything but zeros ends the assembly: the bytes were dropped.
- **A section named again** with another type or other flags ends it; without them it is the same section. gas's own answer (a warning, or an error) is asked.
- **Two sections of one name about two others** (`"ao",@progbits,.t1`, then `.t2`: gcc's `__patchable_function_entries`) stay two; they were one, about the first.
- **A `.comm` name** that then gets a label, or another size or alignment, ends it: the label was lost.
- **A name's own flags** stand beside fewer written ones (`.section .data..x,"a"` is `"aw"`: the kernel's `.data..relocate_kernel`), in both assemblers.

A second reading asked GNU as 2.45.1 for aarch64 what every ELF target of it shares (`measured-lines`; x86's own questions are asked apart). Cured, in the object GNU as writes unless said:

- **Macros**: what gas's reader leaves of a blank decides (gas-cures-1228; every pair of signs asked, on both machines): a run of them, or a comment, is one blank between two signs of names
  (letters, digits, `_`, `.`, `$`, a quote), on x86 `%`, `(`, `*`, `-` and `[` too, and none anywhere else; `'c'` is its number. Then a comma ends an argument outside a string, in brackets too, and a
  blank does outside `(` and `[`; a string at an argument's start is all of it, `""` in it a quote. So `m 7 - 3` is three arguments on x86 and one on AArch64. The same in `:vararg`, `.irp`, a parameter's
  default and `.ifc`; the alternate syntax has no `NAME=VALUE`.
  A bracket is closed by its own sign alone (gas-rest-1228): `([) a b` is one argument. An argument is `NAME=VALUE` when a `=` comes before any blank, comma, quote or round bracket, and
  what stands before it must then be a parameter's name: `x+a=1` ends the assembly, `(a=1)` is a text. An empty value, `a=` or `""`, is the parameter's default, and a comma at the end adds
  no argument. A list of parameters has names alone, one comma at most between two and none behind the last, and nothing behind a vararg. In the alternate syntax texts and strings right
  behind a `<...>` are one argument with it, and the text's end closes a `<`. The reader keeps every sign in these texts (`?`, a lone quote).
  `NAME=VALUE` of no parameter, a positional argument after a keyword and two parameters of one name are errors, everywhere; an `.if` left open at a macro's end is one;
  `.irp a,1,` has one value, `.irpc a` without characters runs once; macros nest 200 deep.
- **A slash** (x86-64, gas-x86-slash): `/` begins a line comment at a statement's start, behind its labels too; `//` is none elsewhere, so `m // 2` hands on `//2` and `nop // x` is refused.
- **Symbols**: a name assigned one that has no value yet keeps the first value it gets, not each later (everywhere); an alias has the type and size its value's symbol had when it was
  assigned; the last `.type` counts; `==` may not be assigned again; an undefined `.local` is global; `..x` is local; a group's name that nothing defines or uses is local, in `.group`, after the others.
- **Sections and data**: the types and flags of `.plt`, `.got`, `.noinit`, `.persistent`, `.gnu.linkonce.b.*`, `.note.GNU-stack` (`.dynamic`, `.hash`, `.rela*` and such are refused by name); entry sizes of
  `"S"` and of the constructors' arrays, and another entry size for the same section is an error; `.fill N,,V` writes nothing; `.ident "a","b"` both. Everywhere: an argument too many, `.org` into another section and an alignment by words that don't fit end the assembly.
- **Frames**: an offset that isn't a multiple of 8, a frame without its end or that ends in another section, `.cfi_restore_state` without its remember end it; a negative offset of the
  frame's address has its signed form. `.cfi_sections .debug_frame` is taken when no frame follows and refused by name otherwise.
- **Instructions**: a prefix on a jump's line stays when the jump is made long (`ds jne f`); `enter` and `leave` after `.code16gcc`, and `leavel` in 16-bit code, have their 0x66; an immediate
  that would lose more than its sign (`movb $0x1ff, %al`, `push $0x80000000`) and a shift by 64 or more are refused by name.
- **`.code16gcc`**, asked of GNU as statement by statement (201 of them, in each of the three modes; `test/asm/gas/code16gcc.s`): a string instruction without operands addresses by `%si` and `%di`, and
  `jmp *mem`, `ljmp`, `iret`, `lgdt`, `lidt`, `sgdt` and `sidt` keep 16 bits unless a suffix says otherwise; llvm-mc widens them all. `data32` is a prefix of any instruction (`data32 stosw`). Refused by name, where
  as takes them: `leavew`, `loopl`, `addr32` before an instruction. Taken where as refuses: `data32` before an instruction that has the prefix already (one is written).

### 7.2 The object GNU as writes (kasm-1226)

The default object is llvm-mc's. `bin/repr-asm object --gas [OPTION...] IN OUT` writes GNU as 2.45.1's, for sources whose reference is gas
(the kernel's `.S` units): `--64`, `--32`, `-mrelax-relocations=no|yes`, `-mx86-used-note=no|yes`, `-I DIR`, `--gdwarf-3` to `--gdwarf-5`, `--nocompress-debug-sections`; any other option is refused by
name. It is held to gas's sections (order, type, flags, entry size, alignment, bytes), relocations and symbols in their order; the file's own
layout (where the string tables and section headers stand) stays Arbace's. `arbace.asm.objcopy/prefix` with "" for its prefix lays an object of 64
bits out as GNU as does: then the whole file is gas's, byte for byte, which `:file`, its SHA-256 in `test/asm/gas/objects.edn`, holds. One of 32 bits has no such step yet.
What differs from llvm-mc's:

- **Sections and symbols**: `.text`, `.data` and `.bss` always, aligned to 1; a symbol stands where it was first named, one assigned again
  included, a `.L` name where an expression first names it; a weak symbol neither defined nor used is left out; `_GLOBAL_OFFSET_TABLE_` is made
  by the first specifier other than `@PLT` and `@SIZE`; no `.symtab` without a symbol; `.comm` and `.lcomm` without an alignment take the size's;
  a common symbol that is local (`.lcomm`, or `.local` and `.comm`) stands in `.bss`'s subsection 1, behind all `.bss` holds itself (`commons.s`: ours stood where it was met, seen when K0's C units
  were assembled from gcc's text and `.bss` came out in another order).
- **Which jumps grow**: round by round, and one that grew stays long. In a round a target further on is taken to move along with the jumps grown before it, but not when an alignment (or an
  `.org`) stands between, which may take the movement up (`grow.s`). Ours took every target along; one unit of K0's 574 had a jump of the other size. Asked of the pinned as by 300 texts of
  random jumps and alignments: all equal with the rule, 11 not without. The rule was tried because it was half remembered; the answers, not the memory, are why it stands.
- **Relocations**: a jump whose size gas finds is resolved to a global symbol of its own section (no `-mshared`); a call is not; a branch is PLT32 to
  a weak, global or undefined symbol, else PC32, always PC32 in a 32-bit object (`branches.s`, `branches32.s`: each kind of symbol), and PC32
  at a call where the symbol stands defined and a later `.globl` or `.weak` changes it (`calls.s`; a jump goes by what it is in the end); `f@PLT` of a local symbol is `f`; the jumps' relocations follow the
  section's others.
- **Encodings**: a symbolic immediate is never of 8 bits, the accumulator's form is taken; the sources of a commutative VEX instruction are not
  exchanged for a shorter prefix; the prefixes stand segment, `67`, `66`, repeat, `f0`.
- **Names, groups and prefixes** (asm-cures-1230, each asked of the pinned as; all were silent): `.ifdef` knows a common symbol and no name of a register; `\+` in `.irp` and `.irpc` counts their copies; the
  name of a section in a group is the section's symbol, the first's of the name (`defined.s`), and a group named by a section has that section's symbol (`group-of-section.s`; one named by a `.L` label is refused); a `@gnu_unique_object` symbol is the object's own to its jumps and relocations unless `.weak` or `.globl` names it
  (`unique.s`); an address of 32 bits, and `lea`'s into 32 or 16, has R_X86_64_32, not 32S (`short.s`). Where as takes a prefix otherwise than it says (`data16` before a call, a jump or a push of more than a
  byte: an operand of two bytes; an address's prefix before a call or a jump, a segment's before a call: left out) ours ends by name: `data16 push $0x7fff` had come out with four bytes of number, of which the
  processor takes two.
- **Padding of code**: `asm/amd64/gas-pad.edn`, measured: `bin/repr-asm gas-pad` (by hand, the pinned binutils) asks as for every length from 1 to
  4,095 in 64-bit and 32-bit objects, in 64-bit, 32-bit and 16-bit code, after an instruction and after a byte of data, and finds the rows in the
  answers: the fills of each length to the longest, and from which length on a jump stands first. A longer padding is refused by its name.
  `.balign N, 0x90` is code's padding, any other fill is itself. Which forms count as data (a `90` first) is asked by `test/asm/gas/pad.s`.
- **`.note.gnu.property`**, the last section but `.eh_frame`: the ISA level and the features the object's instructions use, by
  `asm/amd64/gas-note.edn`, measured: `bin/repr-asm gas-note` (by hand, the pinned binutils) assembles each instruction of the table alone, in a
  64-bit and a 32-bit object, and holds `insn-note` to every answer. An instruction gas refused, or noted in two ways under one spelling here,
  is refused by its name; `-mx86-used-note=no` leaves the note out.
- **`.eh_frame`**: PROGBITS, the frames in the source's order, a CIE made where none before it fits, the first instructions of a frame in its CIE; `.cfi_signal_frame` and `.cfi_return_column` behind
  an instruction are places the table goes on from, though they write nothing (`places.s`).
- **Merged sections** end with a whole entry, each subsection for itself: filled with zeros (NOPs in code) up to a multiple of the power of two in the entries' size, the section's alignment as it was
  (`filled.s`).

**How these facts were obtained.** GNU as is GPL, and its source (`tc-i386.c`, `opcodes/`) is not read (doc/asm/AMD64-SURVEY.md): it was not on the
host. The first version (kasm-1226) was all the same written with some knowledge of that source from memory: its comments named the source's
functions and tables, its first rule for a branch's relocation was from memory and then corrected by measuring, and the shape of the padding's code
and of the 32-bit note's exceptions followed what was remembered. Both are now tables written by the commands above from the pinned assembler's
answers, and the other rules are each held to its answers for files of our own in `test/asm/gas/`.

The check is `bin/repr-asm limits`' last part (`test/asm/gas_check.ae`): `test/asm/gas/*.s` against gas's objects recorded in
`test/asm/gas/objects.edn` (`bin/repr-asm gas-record`, by hand), with altered records as controls. Not ruled: that the gas object is an option
and llvm-mc's stays the default; that an unmeasured instruction is refused.

`-gdwarf-3` to `-gdwarf-5` are taken (below); `-g` and `-gdwarf-2`, which mean version 2 to GNU as, are refused.

The same work cured, for every architecture and both objects: a weak or global name assigned a place stays the name its relocations carry
(a weak alias had become its target's section); `.type f STT_FUNC` without the comma; `.if` of two registers (`\r == %rsp`, through symbols
too); a symbol for a register given another register after a use; `.incbin` with a skip and a count.

**A selector's instructions, a branch and nought (khost-1226).** Found by Alpine's 55 assembler members of `vmlinux.a` against the recorded objects, asked of the pinned assembler
(`test/asm/gas/selectors.s`): REX.W is left out where it says nothing, of `mov` between a selector and a register of 64 bits, `lar`, `lsl`, `sldt` and `str` (`smsw` keeps it); a
branch to a symbol and a number that comes to nought is one to the symbol (PLT32), any other number makes it PC32; of `xchg`'s two
registers the first (AT&T) stands in the register field. All three had been printed otherwise without a word.

**Tables of data taken whole (khost-1226).** The kernel's table of names is an assembler source of 492,781 lines, nearly all `.byte`, `.long NAME - . + (N)` and comments: 14 minutes, of which the
preprocessor took more than half (0.9 ms a line; reading 0.4, assembling 0.27). `arbace.asm.gccas` takes 64 and more such lines on end out of the text before the preprocessor and puts one line in
their place, which names the directives and symbols, so that a macro of such a name shows, and a `#line`; `arbace.asm.obj` gives the bytes and fixups the lines would (`*rows*`). The object is the
same byte for byte, in 21 s. Where a line isn't what it was taken for (a macro's name, a number too wide, a directive's own macro) the file is assembled line by line, for its errors too.
`bin/repr-asm rows-check` (in `limits`): six files both ways, five mutants.

**What gcc writes with `-g`, and the loud ones (kernel-obj-read-1226, the third reading).** Measured by the pinned assembler for aarch64 where every
target shares it (the rows of `limits_check.ae`), else from GNU as's manual and the SDM:

- **`.loc`'s line table** is GNU as's own (`emit-gas-line!`): an entry stands at the next instruction, wherever that is, never at data, and where it is
  written when it has a `view`; a view's symbol is the count of the entries before it at its address, at the final layout; `view -0` begins a count and
  writes the address again, `view 0` is checked; the column stays where none is written. The table is of version 5 with a `.file 0`, its names in
  `.debug_line_str`, else 3; it is written when a `.loc` made an entry, or beside a `.debug_info`. `md5` is refused.
  GNU as writes the address again where it does not know, as it reads, that the row has moved on from the one before; it doesn't either where its piece of memory ended right at
  that one, which we do not follow (doc/core/LIMITS.md): the same rows, 32 bytes of the object more.
- **`.cfi_sections .debug_frame`** with frames, which gcc writes under `-g` without unwind tables.
- **A macro's name in any case** (`.macro ADD` takes `add` too), and `NAME = 5` an assignment even where NAME is a macro.
- A register's equated name with a mask (`R{%k1}{z}`), `{load}`, `{store}`, `rex.w` and its like, `movsxd`, `loopl`, `.extern`, `.base64`,
  `.version`, `unique,N`, `@gnu_unique_object`, a section's type and flags by number.

**What GNU as makes of its own (kernel-obj-read-1226, the fourth reading).** Measured by the pinned assembler for aarch64, and its line rows, files and
functions on the 112 `.S` units of Linux 7.3.11 at Alpine's configuration equal to ours (each x86 mnemonic a macro of one no-op there):

- **`--gdwarf-N` on a source without `.loc`** (every hand-written `.S` under `-gdwarf-5`): an entry for each instruction of a code section whose line isn't the last
  one's. The line is the text's, by its `# N "FILE"` lines; all of a macro's instructions are its invocation's line, a repetition's are its body's, each copy again; a
  line marker in a repetition's body says nothing of what follows `.endr`; a comment over lines leaves what follows it on its first; `# 0` says nothing. Files are
  numbered in the table's order, section by section, not the text's. The first `.file N` or `.loc` ends all that and drops what was made.
- **`.debug_info` and its companions** for line entries without one of the file's own, `-g` or not: a unit named by file 1 (or 0), the run's directory, the
  producer `GNU AS 2.45.1`, and a subprogram for each defined function with a size, in the symbols' order; `.debug_aranges`, and ranges for more
  sections than one (`.debug_rnglists` in version 5, `.debug_ranges` before). `DW_AT_external` is a flag that is present alone where all are external (from version 4).
- `.debug_line`'s relocations stand by their places; an i386 object's addresses are 4 bytes.
- **`.symver`** (`@`, `@@`, `@@@`, `local`, `hidden`, `remove`) and **`.weakref`**, which gcc writes for the attributes of those names; `.largecomm` (`-mcmodel=medium`).
- By the pinned binutils' answers: `{load}` and `{store}` choose for `xchg`, `test` and `pextrw` too; `bnd` is refused, as binutils 2.45.1 refuses it for x86-64.

- **By the objects of 53 more units, all equal now:** a name of the object's own (`.L`) has its place in the symbol table where a directive says something of
  it (`.type`, `.size`, `.set` to it), else, when a relocation keeps it, after every other local one; GNU as's own debug sections come before the frames; `.largecomm`
  makes `.lbss`, though empty; `{load}` and `{store}` of an `xchg` whose second operand is the accumulator.

Alpine's GNU as compresses debug sections that become smaller (zlib) unless `--nocompress-debug-sections` says no; ours are never compressed, and no word is said.

Refused by name, as neither gcc 15.2 for x86-64 nor the kernel at Alpine's configuration writes them: `.nop` (the instruction is `nop`), `.lcomm` with an alignment
(GNU as refuses it too; gcc writes `.local` and `.comm`), `{disp16}`, a branch hint `jne,pt` (gcc writes the prefix `ds` or `cs`), `.cfi_label`, `.cfi_window_save`
(SPARC's), `md5` in `.file` (clang's), the flag `l`, `.base64` of a length that is no multiple of four, `movsxd` to 32 bits, a mask by an equated name (`{K}`).

Not yet: APX (the encoder's), a group named by its own section, x32 and i386 objects.

### 7.3 A build's passes over an object (kobjtool-1226)

`bin/repr-asm objtool PASS... IN OUT` (or `PASS... --list FILE`, a line IN<tab>OUT) does to a finished amd64 object what the Linux kernel's build asks of its
objtool (`arbace.asm.objtool`; doc/asm/KERNEL-OBJTOOL-SURVEY.md: which option writes what, what a boot needs, how the facts were obtained): `--static-call`
writes `.static_call_sites`; `--prefix=N` the symbols of the room before the functions; `--hacks=jump_label` makes no-ops of the jumps `__jump_table` marks; `--hacks=noinstr` refuses an object it would change; `--retpoline`,
`--rethunk` and `--hacks=skylake` write the places of the branches to the thunks and of the other calls; `--ibt`, with `--link`, those of the functions whose address nothing takes; `--orc` the unwinder's
tables (`arbace.asm.orc`), refusing an object whose stack it cannot follow and saying on stderr what it takes on trust. Two
checks are made, `--uaccess` and, with `--link`, `--noinstr`: what they find wrong is said on stderr and the object is written all the same. Another option that only checks, or one that is not written here, ends with status 2 and its reason; an object that cannot be kept as it was otherwise, with 1. The check is
part of `bin/repr-asm limits`: `test/asm/objtool/*.s`, each with its options in its `# objtool:` line, against the real tool's recorded objects
(`ARBACE_KERNEL_OBJTOOL=EXE bin/repr-asm gas-record`, by hand).

## 8. The static linker and the runs (AX4, second slice)

`arbace.asm.link` (`arbace/asm/link.ae`) links ELF64 relocatable objects into a static executable (`ET_EXEC`) for x86-64 Linux as lld
lays one out with no linker script (llvm-project 23.1.5's `lld/ELF`, read and written again; doc/asm/AMD64-SURVEY.md §7.3, "As built:
AX4 (second slice)").

- **Inputs**: ELF64 relocatable objects (an archive or a shared object is classed: `:archive`, `:shared`). The object's own tables, its
  groups, `.note.GNU-stack` and SHF_EXCLUDE sections never reach the output. A compressed section (SHF_COMPRESSED) that is not loaded
  is left out, a loaded one refused by name; lld inflates both.
- **COMDAT** (InputFiles): the first group of a signature kept, a later one's members discarded; a symbol defined in a discarded section
  is an undefined reference of its binding; a relocation from a live section to a local symbol of a discarded one is an error.
- **Symbols** (Symbol::resolve): the global table in the order names are first seen; defined over common over undefined, strong over
  weak, two strong definitions `duplicate symbol: NAME`, the larger common (the stricter alignment) kept, the most constraining
  visibility of all references; an undefined strong symbol a relocation needs is `undefined symbol: NAME`, an undefined weak one 0.
  Commons are allocated into `.bss` (COMMON) in the table's order. The symbols lld defines when referenced: `__ehdr_start`,
  `__executable_start`, `_etext`/`etext`, `_edata`/`edata`, `_end`/`end`, `__bss_start`, `_GLOBAL_OFFSET_TABLE_` (`.got.plt`'s start),
  `__start_SEC`/`__stop_SEC` of a section named as a C identifier, `__{preinit,init,fini}_array_{start,end}`; hidden.
- **Output sections** (getOutputSectionName, finalizeInputSections, getSectionRank): `.text.*` into `.text` and GNU's other prefixes
  likewise, created in input order, then sorted stably by lld's rank (R, RX, RW TLS, RW RELRO, RW, NOBITS after PROGBITS, non-alloc
  last); the flags ORed, the alignment the largest; a mergeable section (SHF_MERGE) split into pieces (strings at their terminators, else
  by entry size) and deduplicated into one synthetic section at its first input's place; `.eh_frame` parsed into CIEs and FDEs, the CIEs
  deduplicated by contents and personality, an FDE whose function is not live dropped, each FDE's CIE pointer rewritten (one CIE for a
  program's MC objects); `.got` (an entry for each symbol a GOT relocation keeps: its address, no dynamic relocation), `.got.plt` (three
  header words) when GOTOFF/GOTPC or `_GLOBAL_OFFSET_TABLE_` need it, `.relro_padding` after a RELRO section, `.comment` with the
  linker's line, then `.symtab`, `.shstrtab`, `.strtab`. An executable section's padding is `int3` (0xcc).
  Inside an output section (kernel-obj-read-1226): `.init_array.N` and `.fini_array.N` by N before those without, `.ctors` and `.dtors` the other way round (sortSection; they
  stood in the objects' order), a section about another (SHF_LINK_ORDER) in the order of those others. A relocation of 1 or 2 bytes, or of 4 on arm64, in a section that isn't loaded
  is held to its range (the value was cut). Not yet: `.note.gnu.property` stays each object's own instead of what all have in common; no program header names it.
- **Program headers** (createPhdrs): PT_PHDR; the PT_LOADs by permission (the first holds the ELF header and the program headers with
  the read-only sections; a RELRO run ends a PT_LOAD; a PROGBITS section after a NOBITS one starts one); PT_TLS; PT_GNU_RELRO;
  PT_GNU_STACK (RW). An empty PT_LOAD is removed after the layout (removeEmptyPTLoad).
- **Addresses and offsets** (assignAddresses, fixSectionAlignments, assignFileOffsets): from 0x200000 past the headers; a PT_LOAD's first
  section on the next 4 KiB page at the same page offset (the TLS one aligned to PT_TLS's alignment), each section aligned; `.tbss` takes
  no address space; `.relro_padding` reaches the next common page; a PT_LOAD's first section's file offset congruent to its address, the
  rest at their distance from it, a NOBITS section at the current offset; the section headers last, aligned to 8.
- **Relocations** (X86_64::relocate, RelocScan::process): `R_X86_64_64`, `32` (unsigned), `32S`, `16`, `8`, `PC64`, `PC32`, `PC16`,
  `PC8`, `PLT32` (direct: nothing is preemptible), `GOTPCREL`, `GOTPCRELX` and `REX_GOTPCRELX` relaxed as adjustGotPcExpr and relaxGot
  relax them (an addend of -4 and not an absolute, undefined weak or TLS symbol: `mov` into `lea`, `call *` into `addr32 call`, `jmp *`
  into `jmp; nop`, `test` and the binary operations of REX_GOTPCRELX into immediates; the rest through a `.got` entry), `GOT32`,
  `GOT64`, `GOTOFF64`, `GOTPC32`, `GOTPC64`, `PLTOFF64`, `SIZE32`, `SIZE64`, `TPOFF32`, `TPOFF64`, `DTPOFF32`/`64` (TP-relative in an
  executable), `GOTTPOFF` relaxed to local exec (relaxTlsIeToLe); a TLS symbol's address is its offset in PT_TLS and the thread pointer's
  offset getTlsTpOffset's (variant II). Range checks give lld's `relocation R_X86_64_... out of range`. TLS GD/LD/TLSDESC are classed
  (`:tls-gd-ld`), and so are relocations inside a mergeable section.
- **The symbol table** (demoteAndCopyLocalSymbols, sortSymTabSymbols): each file's locals but section symbols and `.L` symbols of
  mergeable sections, then the globals in the table's order with their final binding (a hidden or internal one local, grouped with its
  file's locals); `.strtab` in the order of addition, `.shstrtab` deduplicated.
- **Entry**: `_start` (else lld's warning and 0).

**The run check** (`bin/repr-asm run-check [--record]`): each test of `test/asm/run/` (Arbace's own freestanding programs: syscalls,
loops, calls, data and `.bss`, commons, relocations across objects, GOT relaxation, weak symbols, COMDAT, merged strings, `.eh_frame`,
TLS with `arch_prctl`, linker-defined symbols, musl 1.2.6's `crti`/`crtn`, `memcpy`/`memmove`/`memset` and `setjmp`/`longjmp` assembled
from its tarball) states its verdict in its header (`# exit:`, `# stdout:`, `# with:` and `# before:` the other sources, `# link-error:`
a refusal in lld's words, `# linked: FILE SHA256` an executable another toolchain made, kept as bytes and held to its digest, as
the core's gcc-made riscv64 fixtures are, riscv-gcc-1225, `# section-start: .NAME=ADDRESS...` sections placed as --section-start
places them, asm-statics-1225); the sources are assembled (`arbace.asm.amd64.obj`) and linked by Arbace in one process, each program run by
the CPU under a time limit, and judged by its own verdict: no assembler, linker or compiler of the host at check time. Rows
`test/asm/run-results-amd64.edn`, classes `test/asm/divergences-run.edn`, controls `test/asm/controls-run.txt` (a program's run judged
by another test's verdict). `bin/repr-asm link OBJ... -o OUT` links by hand, `link-dump EXE` reads an executable back canonically,
`link-oracle` is the oracle tier's (the host's ld.lld when present, else GNU ld, on the same objects: runs and canonical views compared,
by hand only).

Not yet: archives (musl's `libc.a` needs its C compiled: AX7), shared objects and dynamic linking (AXS11), static PIE, TLS GD/LD/TLSDESC
relaxation, `--gc-sections`, ICF, linker scripts, the merge pieces' order by lld's hash shards (Arbace's: first seen).

## 9. The decoder (AX4, third slice)

`arbace.asm.amd64.decode` (`arbace/asm/amd64/decode.ae`) reads machine code back into the machine instructions the encoder encodes:
the table's instruction and its MCInst operands (`{:reg R}`, `{:imm V}`; a memory operand's five), with the flags the printer reads,
as LLVM's X86 disassembler decodes them (llvm-project 23.1.5's `lib/Target/X86/Disassembler/X86Disassembler.cpp`, read from the
pinned tarball and written again in Arbace; doc/asm/AMD64-SURVEY.md, "As built: AX4 (third slice)"). No LLVM tool runs in it.

- **The tables** (TableGen's `-gen-disassembler`, made here from `asm/amd64/table.edn` at their first use, lazily): the table holds
  every instruction the disassembler emits (X86RecognizableInstr's shouldBeEmitted: not Pseudo's form, not codegen-only unless
  ForceDisassemble, not asm-parser-only; `:dis` 0, 32 or 64 for its mode predicate, In64BitMode or Not64BitMode/In32BitMode). Each
  one's instruction context (`insnContext`), ModRM filter (`emitDecodePath`'s Dumb, Mod, Extended, ExtendedRM and Exact filters),
  opcodes (eight for AddRegFrm, sixteen for the condition-code forms) and operand specifiers (`emitInstructionSpecifier`: each
  operand's encoding and type, a tied operand a DUP of its source, the compressed displacement's scale); a decision, the 256
  ModRM bytes' instructions of an opcode type, a context and an opcode, is filled as `setTableFields` fills it, the instructions in
  the enum's order (pseudos first, then by name), a context taking an instruction when it inherits from the instruction's
  (`inheritsFrom` with noPrefix, VEX_LIG, WIG and AdSize64, LLVM's defaults in its recursive calls kept), a later instruction
  replacing an earlier one unless the earlier's context outranks it (the contexts' ranks of X86DisassemblerDecoderCommon.h), NOOP
  kept against XCHG*ar. A decision is one entry when its 256 are the same (no ModRM read).
- **The decoder**: readPrefixes (legacy prefixes, the first LOCK and xacquire/xrelease's F2/F3 left as instructions of their own, the
  mandatory prefix, REX, REX2, VEX2, VEX3, XOP and EVEX with LES/LDS/BOUND/POP outside 64-bit mode), readOpcode (the maps, 3DNow!'s
  ModRM before its opcode), getInstructionID (the attribute mask, the context it names, the W bit outside 64-bit mode, the
  absolute moves' and umonitor's prefixes, OpSize's 16-bit equivalent, `90` with REX.B), readModRM and readSIB (16-, 32- and 64-bit
  addressing, RIP, the extension bits of REX, REX2 and EVEX), readOperands (each specifier: registers fixed up by type, VSIB,
  immediates, the register in an immediate, vvvv, the opmask, the rounding control, the condition code and flags), and the
  translation into the MCInst (immediates sign-extended by encoding, EIZ/RIZ, the string instructions' indexes, the offsets'
  segment), its flags (`:lock`, `:rep`, `:repne` when not mandatory; `:addr32`/`:addr16` when the operands do not need the
  address-size prefix, X86_MC::needsAddressSizeOverride, printed by printInstFlags). `decode-all` reads a byte stream as llvm-mc
  does, an undecodable instruction skipped by its bytes read (at least one).
- **Printing** is §5's printer, unchanged but for the decoder's address-size flags.
- **The check** (`arbace.asm.amd64.decode-check`, `bin/repr-asm decode-check [--record] [dis|rt|obj]`): `dis`, MC/Disassembler/X86's
  tests (`test/asm/corpora.edn`'s `:decode-corpora`) by their own CHECK lines: each run's options (the triple's mode, the output
  variant, `--print-imm-hex`, `--show-encoding` re-encoded by the encoder, `--hex`, split-file parts), the input read as llvm-mc's
  `Disassembler.cpp` reads it (tokens, `#` comments, `[...]` atomic blocks, its errors), decoded, printed, the CHECK lines held to
  that output as FileCheck holds them (CHECK, -NEXT, -SAME, -EMPTY, -NOT, `--implicit-check-not`, `{{regex}}`, blanks collapsed);
  `rt`, the round trip: every encoding encode-check meets in MC/X86 decoded back to the matcher's instruction and operands (a
  symbol's operand any immediate; LLVM's lone LOCK first and another instruction of the same bytes counted apart); `obj`, musl
  1.2.6's files assembled into objects by §7's assembler, their code sections decoded and held to the files' instructions in order
  (a branch relaxed to its long form). Rows `test/asm/decode-results-amd64.edn`, classes `test/asm/divergences-decode.edn`,
  controls `test/asm/controls-decode.txt`. `bin/repr-asm decode MODE [intel] HEX...` and `decode-object OBJ` by hand.

Not yet: `--mdis`'s markup printer; FileCheck's variables (`[[...]]`); a symbolizer (llvm-objdump's targets and relocations).

## 10. x86i, the x86-64 integer machine (AX5.2-AX5.5)

x86i interprets a static x86-64 Linux executable's integer instructions (doc/asm/AMD64-SURVEY.md, "As built: AX5.2"; the design
AX5-DESIGN, AXS51-AXS62, decided by the user 2026-11-10). It is Go forms built alone by TamaGo's go, a light driver as si's and
oi's are (AXS51 (a)), out of every key (`arbace_crop_paths`): no Arbace build reads it.

- **`go/arbace/emu`**, the frame of the machine emulators: `AS`, a process's address space over crt's `Mem` (crt's slabs hold the
  bytes and, since emu-protect-1223, each page's R/W/X permissions, crt the one keeper: its slabs' NA, RO and X; emu keeps Linux's
  layout and a 256-entry software TLB, a cached answer emptied by emu's changes and crt's Gen; an access returns a fault instead
  of panicking, crt's `R`/`W` never on the hot path); `ReadELF`/`LoadELF` (an ELF64 executable's PT_LOADs page-aligned with their
  permissions, file bytes then zeros, a page two segments share given both's permissions; PT_INTERP refused, a static PIE at
  Linux's no-ASLR base); `Stack` (the stack as Linux gives it from 0x7ffffffff000: argc, argv, envp, auxv with AT_PHDR, AT_ENTRY,
  AT_RANDOM, AT_EXECFN, AT_PLATFORM, AT_HWCAP, AT_MINSIGSTKSZ ..., no AT_SYSINFO_EHDR: no vdso; from the psABI and getauxval(3),
  not the kernel's source); `Kernel`, the system calls beyond crt's (brk from the page after the highest PT_LOAD; anonymous
  mmap top-down from 128 MiB below the stack's top, MAP_FIXED, munmap, mprotect, with their permissions; exit and exit_group;
  clone, fork, vfork, execve -ENOSYS), every other call crt's `Sys.Syscall` on the same `Mem` unchanged (crt untouched,
  AXS52 (a)); the tracer `Tracee` (`trace_linux`: ptrace from one locked thread, ASLR off by `personality(ADDR_NO_RANDOMIZE)`,
  PTRACE_O_TRACESYSGOOD and EXITKILL, memory through /proc/PID/mem).
- **`go/arbace/x86i`**: the decoder (`decode`, `tables`) is §9's, LLVM's X86 disassembler, rebuilt in Go for 64-bit mode's legacy
  and REX encodings over the tables `arbace.asm.amd64.dgen` writes from `asm/amd64/table.edn` (`dectab.ae`, generated, checked by
  regeneration: `bin/repr-asm x86i gen|gen-check`): the contexts the attribute mask names, each map's (one byte, 0F, 0F38, 0F3A)
  decisions by context and opcode (one instruction, or 256 by ModRM), every instruction a decision names with its Intel mnemonic
  and operand specifiers (encoding, type, size or tied operand). readPrefixes, readOpcode, getInstructionID's corrections,
  readModRM/SIB/displacement, readOperands and the translation follow §9's port; VEX, EVEX, XOP, REX2 and 3DNow! are refused
  (SIGILL, `:unimplemented`). The machine (`cpu`): sixteen registers, RIP, lazy flags (`flags`, AXS55 (a): the last
  flag-setting instruction's kind, size, operands and result; a condition computed from them, a `cmp`'s directly; RFLAGS
  materialized on a whole read; `Undef`, the bits the SDM leaves undefined after it), FS and GS bases; instructions decoded once
  per address (since queue 315 in a page's array by offset, each entry's bytes compared with the page's at every fetch, so a store
  into code is seen at the next fetch; an instruction across a page's end kept by address, its bytes on both pages compared). The families (`sem`, hand-written from the Intel SDM vol. 2
  and the AMD APM vol. 3 as references, AXS54 (a)), chosen by the instruction's Intel mnemonic from the table: alu (add or adc sbb
  and sub xor cmp test), unary (inc dec neg not), mov (mov movabs movzx movsx movsxd lea xchg bswap cmovcc setcc), stack (push pop
  pushfq popfq leave), branch (jmp jcc call ret loop loope loopne jrcxz jecxz), muldiv (mul imul div idiv; #DE is SIGFPE), shift
  (shl sal shr sar rol ror), string (movs stos lods scas cmps, rep/repe/repne, DF), conv (cbw cwde cdqe cwd cdq cqo), atomic
  (cmpxchg xadd; one thread), misc (nop and the prefixes LLVM decodes as instructions, clc stc cmc cld std lahf sahf, syscall,
  cpuid with x86i's own model, rdtsc, ud2/int3/hlt as SIGILL/SIGTRAP/SIGSEGV). Every other mnemonic, and an operand of a register
  file x86i does not model (XMM, x87, MMX, segment, debug, control), raises SIGILL naming the instruction (`:unimplemented`),
  never a silent wrong result. A fault (an unmapped or protected access, a fetch from a page without X) is SIGSEGV; with no
  handler (AX5.4 builds the frames) the process ends with 128 + the signal, as the shell sees the CPU's.
- **The lockstep's sys mode** (`lockstep_linux`, AX5.3's first part, AXS56 (a)-AXS58 (a)): the executable run natively under
  ptrace and on x86i from the native's own initial state (its stack's bytes, the auxv's AT_SYSINFO_EHDR made AT_IGNORE in both),
  compared at each system call's entry (the number, RIP, every register but RAX, RCX and R11, the flags the last instruction
  defined, FS's base) and exit (the result), the world's results and buffers copied from the native (clock_gettime,
  gettimeofday, time, getrandom, getpid, gettid, getppid, uname, sched_getaffinity), mmap's address and the break's start taken
  from it; a signal compared by number and RIP; at the end the status, stdout and stderr. The verdict: `equal`, or the first
  difference.
- **The driver** (`test/asm/x86i-driver`, `x86idriver`): `run [--stats] EXE [ARG...]`, `decode-text EXE`, `trace --mode sys|step|bisect EXE`;
  `X86I_INJECT=FAMILY:FLAG` flips the flag after each instruction of the family (the negative controls' fault; `loader:random` alters
  x86i's own stack for the loader's judge). `bin/repr-asm x86i
  light` prints the forms by repr/go and builds them by TamaGo's go into `.tmp/x86i/x86i` (seconds); `x86i run|decode-text|trace`.
- **The check** (`bin/repr-asm x86i-check [--record]`, `test/asm/x86i_judge.ae`): `test/asm/run/`'s programs and x86i's own
  hand-written ones (`test/asm/x86i/`: `alu.s`, `muldiv.s`, `string.s`, `misc.s`, eight `fault-*.s`; `# judge: cpu` in a header:
  its stdout's judge is the CPU's run, AXS9 (a)), assembled and linked by Arbace, each run by the CPU and by x86i: `x86i/NAME`, x86i's
  run by the program's own verdict and equal to the CPU's (status, stdout, stderr); `decode/NAME`, every instruction of its code
  as x86i decodes it equal to `arbace.asm.amd64.decode`'s decoding of the same bytes; `lockstep/NAME`, the sys mode equal. Rows
  `test/asm/x86i-results-amd64.edn`, classes `test/asm/divergences-x86i.edn`, controls `test/asm/controls-x86i.txt` (a run judged by
  another's verdict or against another's CPU run, a decoding held to another's bytes, injected faults the CPU's run and the
  lockstep must catch).

- **The lockstep's step mode, the bisection and the loader's judge** (AX5.3, AXS56 (a), AXS57 (a), AXS72 (a)): `trace --mode step`
  single-steps the native process (PTRACE_SINGLESTEP from the tracing thread, pure Go) and compares after every instruction the
  sixteen registers, RIP, the status flags and DF less those the last flag-setting instruction left undefined (the SDM's rule for that
  instruction, not a family's; the native's undefined bits are then copied into x86i so the two stay one state), FS's and GS's bases,
  the bytes the instruction stored (x86i's store log, read back from the native), XMM and MXCSR when the instruction names an XMM
  register (PTRACE_GETFPREGS), and the writable mappings every 4,096 instructions and at each system call but write(2) (a page one maps
  writable and the other does not is a difference). mmap's address and the break's start are x86i's own choice there, held to the
  native's (the layout; the vdso's and vvar's eight pages below mmap's top, `emu.VdsoSize`, judged against the native's maps).
  Single-stepping's artifacts handled by rule: a `rep` instruction traps after each iteration (stepped until RIP moves), a prefix LLVM
  decodes as an instruction of its own (`lock` before an instruction it decodes apart) is one native step, `pushfq` stores TF (cleared
  in the native's word), a syscall's R11 holds TF (cleared), rt_sigreturn's orig_rax is -1, each step's trap is a SIGTRAP the kernel
  forces (it unblocks SIGTRAP and is the thread's last trap, #DB: x86i's mask and trap state follow), cpuid's native answer overwritten
  with x86i's model's, rdtsc's and rdtscp's copied from the native. `X86I_STEP_LIMIT=N` ends the step mode after N instructions, the
  rest in sys mode (a header's `# step-limit: N`: alu, muldiv). `trace --mode bisect` runs the sys mode and, at a difference, the sys
  mode again to the last system call both agreed on and the step mode from there: the first differing instruction, decoded, with its
  family. The sys mode also compares the bytes write(2) writes. The loader's judge (every trace's second line): x86i's own initial
  stack (`emu.Stack` with the native's AT_RANDOM bytes) against the native's at its exec: the registers at the entry (zero but RSP,
  RIP the entry, the flags clear), argc, argv's and envp's addresses, the auxv in order (AT_HWCAP, AT_HWCAP2, AT_MINSIGSTKSZ and the
  kernel's AT_RSEQ_* masked; AT_SYSINFO_EHDR x86i omits), the strings' bytes, RSP by the entries x86i omits. It found the loader's
  first difference: Linux maps a segment's whole file pages, so the bytes before a segment in its first page (the ELF header before
  `.data`) are the file's, not zeros (`emu.LoadELF` now maps them so).
- **AX5.4's families**: shift's rcl and rcr (the count modulo 9 and 17 for bytes and words) and shld and shrd (a 16-bit count beyond 16
  leaves the result and flags undefined: x86i computes the 32-bit concatenation, :vendor); bit: bt bts btr btc (a register offset into
  memory reaches beyond the operand, signed, in operand-sized steps), bsf bsr (a zero source sets ZF and leaves the destination, the
  APM's choice), tzcnt lzcnt popcnt; enter with its nesting levels; xlatb; movbe; rdtscp. cpuid answers x86i's model (AXS59): leaf 0 the
  vendor "ArbaceX86iVM" and the highest leaf 1, leaf 1's EDX `0x178bfbff` (AT_HWCAP) and ECX POPCNT and MOVBE, 0x80000001's LZCNT,
  SYSCALL, NX and LM; tzcnt runs as BMI1's though the model claims BMI1 only with its VEX forms (AX5.5).
- **Signals with handlers** (`signal`; the split since emu-signals-1224): the actions, the masks, the queues and the order of delivery are
  crt's (`Sys.Framed`: crt says which signal goes to its handler, with which siginfo and saved mask), the frames x86i's, made at the
  call's end, one on the other when several come at once; a wait that a handler interrupts answers EINTR, or is made again after the handler
  (SA_RESTART: the instruction taken back); while ITIMER_REAL runs, crt is looked at every 4,096 instructions (`tickSteps`). sigaltstack is
  x86i's own;
  a fault with a handler, or a pending signal, gets the frame Linux builds on x86-64 (the restorer, the ucontext with uc_stack, the
  mcontext's 23 registers with ERR, TRAPNO, OLDMASK and CR2 (the thread's last trap's, CR2 the last page fault's: a later frame shows
  them stale, as Linux's), the fpstate's address, the mask, the siginfo with si_code and si_addr or a kill's sender, the fpstate an
  XSAVE image of the model's size, `XSaveModel`; RFLAGS saved with RF for a fault), below the red zone or on the alternate stack
  (SA_ONSTACK), 16-aligned less 8; RDI, RSI, RDX the signal, siginfo and ucontext, RAX 0, DF and TF cleared, the mask with sa_mask and
  the signal (SA_NODEFER, SA_RESETHAND), MXCSR 0x1f80 and the vector registers zero; the registers above XMM's 128 bits are in no frame of
  the model's (its XSTATE_BV is 3) but come back at the return; rt_sigreturn restores the registers, the user flags, the mask, MXCSR and XMM, the alternate
  stack. A fault blocked or with no handler kills the process. The lockstep delivers the native first (single-stepped into the
  handler: its fpstate's address gives the host's XSAVE size, which x86i's frame then takes) and compares the frame byte for byte, the
  fpstate's MXCSR and XMM, the rest of it (the host's XSAVE components) copied.
  A signal that ends the process is an end both must meet (the control `signal:end`). What the lockstep does not compare: a program whose
  ITIMER_REAL signal comes while it computes (the native's comes at an instruction of its own) or that reads the time left of a wait: a
  difference it reports. A wait nothing in the program can end ends it by name, 134 (`wait-forever`), where Linux waits for a signal from
  outside. External signals to the driver, threads, ITIMER_VIRTUAL and ITIMER_PROF are not x86i's (crt's named refusals).
- **The synthetic programs** (`test/asm/x86i/gen.ae`, AXS60 (a)): `bin/repr-asm x86i synth DIR [--record]` writes one program a family
  (bit, rotc, shiftd, cond: every setcc and cmovcc over the 32 combinations of CF PF ZF SF OF and after the lazily computed producers,
  misc: enter, xlatb, movbe, bswap, cmpxchg, xadd), seeded, into `.tmp`; their digests in `test/asm/x86i/synth-digests.edn`. x86i-check
  writes them into its work directory and judges them with the rest: the CPU's run and both lockstep modes.
- **The check** adds the rows `step/NAME` (the step mode equal) and `loader/NAME` (the loader's judge), the hand-written `signals.s` and
  `cpuid.s` (`# cpu: cpuid`: its own stated stdout, the model's; its CPU-compared run and sys mode the class `:cpuid`), and the controls
  `step`, `bisect` (an injected fault caught at, or bisected to, an instruction of its family) and `loader` (`X86I_INJECT=loader:random`).

- **AX5.5: the VEX contexts** (AXS81 (a), AXS69's "until needed"): dgen's attribute mask has seven bits (VEX and VEX.L beside the five
  legacy ones), so `dectab.ae` holds the sixteen IC_VEX contexts and every VEX instruction of maps 0F, 0F38 and 0F3A (1.9 MB); the Go
  decoder reads the C4 and C5 prefixes (REX's bits from the inverted R, X, B and W, VEX.pp as the mandatory prefix, VEX.L, VEX.vvvv and
  its validity, the register in an imm8's high nibble, VSIB, YMM, mask and tile registers as unmodelled operands) after
  X86DisassemblerDecoder as decode.ae ports it. EVEX, XOP, REX2, 3DNow! and VEX's maps 5-7 stay refused (`:encoding-deferred` in the
  decode check, SIGILL at run time).
- **AX5.5's families** (AXS59 (a), each behind its bit in the model's CPUID: leaf 0's highest leaf 7; leaf 1's ECX RDRAND, POPCNT,
  MOVBE, CMPXCHG16B; leaf 7's EBX BMI1, BMI2, RDSEED, ADX and ECX RDPID): `bmi` (andn bextr blsi blsmsk blsr bzhi with their flags,
  the undefined ones per instruction; mulx pdep pext rorx sarx shlx shrx, flags unchanged; adcx adox, CF or OF alone), cmpxchg8b and
  cmpxchg16b (atomic; 16-byte alignment, the write made either way), rdrand, rdseed, rdpid (misc; the lockstep copies the native's
  value, and a native failure's CF). SSE and SSE2 for XMM operands (`sem_sse`; an instruction with an XMM operand is bound by its
  mnemonic in SSE's table, so `movsd` and `cmpsd` are SSE's or the string family's by their operands): `sse` (the moves, halves,
  sign masks, pextrw/pinsrw, the logic, shuffles and unpacks, maskmovdqu, ldmxcsr/stmxcsr with MXCSR_MASK 0xffff, movnti, the
  prefetches, clflush), `sseint` (the packed integer arithmetic, saturations, multiplies, psadbw, averages, minimum and maximum,
  comparisons, packs, shifts), `ssefp` (add sub mul div sqrt min max, scalar and packed, single and double; cmpps/ss/pd/sd's eight
  predicates; comis and ucomis) and `ssecvt` (every conversion between int32, int64, single and double, rounded or truncated). A
  16-byte memory operand must be aligned but for movups, movupd and movdqu (#GP: SIGSEGV). The floating point is computed in
  software at round to nearest (AXS62 (a)): Go's float64 arithmetic is IEEE 754's; a single's result is the double's rounded again
  (innocuous: 53 ≥ 2·24 + 2); MXCSR's flags from the operation: IE for an SNaN operand, a QNaN in a signalling comparison, min/max
  or comis, and the invalid operations (the indefinite QNaN), ZE, DE for a denormal operand of an operation that is not invalid
  nor divides by zero (the CPU reports the higher-priority one alone), OE, PE from the exact error term (two-sum, a fused
  multiply-add) and, near the range's bottom, from math/big's exact value, UE for a tiny (after rounding, as x86 detects it) and
  inexact result; the integer indefinite for a NaN or an out-of-range conversion; the first operand's NaN quieted, else the
  second's. Not claimed (SIGILL, `:unimplemented`): a rounding mode other than nearest, DAZ, FTZ or an unmasked exception (AX8),
  rcpps/rsqrtps (each vendor's own approximation), SSE3 and later, the MMX forms (pextrw's memory form, SSE4.1's, is bound by its
  mnemonic and raises `:unimplemented` from its routine, so the coverage counts it claimed).
- **The lockstep** compares XMM and MXCSR after every instruction of the SSE families (ldmxcsr and stmxcsr have no XMM operand).
  `X86I_INJECT=FAMILY:xmm` flips the lowest bit of the instruction's XMM destination, `FAMILY:pe` MXCSR's PE.
- **The per-run coverage**: `x86i run --coverage FILE` counts each instruction executed; `x86i claimed` lists the decode tables'
  instructions a family claims (bind's rule over their operands' kinds); x86i-check writes `coverage.txt` (by family, executed of
  claimed, and the claimed ones never executed) and holds it to `test/asm/x86i-coverage-amd64.txt` (an instruction executed when
  recorded and not now fails).
- **The decode check** (`bin/repr-asm x86i-decode-check [--record]`, AXS70 (b); `test/asm/x86i_decode_judge.ae`): every encoding
  the decode check's `rt` level meets in MC/X86 in 64-bit mode and every byte string of MC/Disassembler/X86's 64-bit runs
  (`arbace.asm.amd64.decode-check`'s `x86i-corpus`), each decoded alone by `x86i decode-hex` and held to arbace.asm.amd64.decode's
  decoding (instruction, MCInst operands, lock/rep/repne, or `!invalid`); rows `xrt/FILE`, `xdis/FILE` in
  `test/asm/x86i-decode-results-amd64.edn`, controls `test/asm/controls-x86i-decode.txt`.
- **The synthetic programs** add seven families (bmi, adx, ssemov, sseint, ssefp, ssecmp, ssecvt; `lib/hex.s`'s `put_vec` writes a
  vector and MXCSR in one write), and `test/asm/x86i/fault-movaps.s` a misaligned movaps's SIGSEGV.

Not yet (AX5.6): musl's harnesses.- **Queue 633, N13: EVEX and the AVX families** (MLIR's three inline-asm runs, doc/mlir/MLIRI.md §16, need `vaddps`, `vblendps` and
  `vmovdqu32`; the coordinator's scope: those instructions with every VEX and EVEX form, not the ISA). dgen's tables hold EVEX's
  contexts and its maps 1-3 (`arbace/asm/amd64/dgen.ae`, from the pin's X86 tables as `arbace.tablegen` reads them, as the VEX
  contexts of AX5.5; `dectab.ae` regenerated); the Go decoder reads the 62 prefix (`x86i/evex.ae`: P0-P2's inverted R, X, B, R'
  and V', W, vvvv, pp, mm, z, L'L, b, aaa; EVEX.b's broadcast, the embedded rounding at 512 bits and SAE; the mask and
  mask-pair registers; disp8*N's compressed displacement by the tables' CD8 attributes), after X86DisassemblerDecoder as decode.ae
  ports it. APX's extended general registers (R4, X4, B4), EVEX's maps 4-7, the NF forms of APX's promoted BMI instructions (map 2's
  f2, f3, f5 and f7 with EVEX.NF) and a register index beyond
  the 32 vector registers are refused (`!unsupported`; SIGILL at run time), never decoded as something else. The decode check:
  **231 of 487** files pass (163 before; the rest `:encoding-deferred`: XOP, REX2, 3DNow!, maps 5-7). The families (`x86i/sem_avx.ae`,
  hand-written from the Intel SDM vol. 2, the AMD APM vol. 4 a reference): the vector registers at their full width (ZMM0-31, the
  XU and XZ fields beside XMM's X) and the eight mask registers; `avxfp` (vaddps: VEX.128 and .256, EVEX.128, .256 and .512, merge-
  and zero-masked, the embedded broadcast, {rn-sae}; vblendps, VEX.128 and .256, and SSE4.1's blendps), `avxmov` (vmovdqu, VEX;
  vmovdqu8, 16, 32 and 64, EVEX at every width: loads, stores and moves, masked, a masked-off element's fault suppressed) and
  `kmask` (kmovb, kmovw, kmovd and kmovq between mask registers, general registers and memory, zero-extended). A VEX or EVEX write
  zeroes the destination above its width (merge-masked too); a legacy SSE write keeps it. Floating point as SSE's (fpArith, round
  to nearest, MXCSR's flags); another embedded rounding, DAZ or FTZ raises SIGILL (`:unimplemented`, AX8). The CPUID model is
  unchanged (no AVX bit): a program that dispatches by CPUID keeps its SSE2 paths. `x86i.CPU`'s `Vec` and `SetVec` give a run's
  vector registers to a host (go/arbace/mliri's `ops_asm.go`). `X86I_INJECT=avxfp:xmm`, `avxmov:xmm` flip the lowest bit of the
  instruction's vector destination.
- **Their programs** (queue 633, N13): `test/asm/x86i/avx.s` (the VEX forms and blendps, each result held to the value the SDM's
  definitions give, written as hex; exit 0, stdout the CPU's: `# judge: cpu`) and `test/asm/x86i/avx512.s` (the EVEX forms and the
  mask moves, each result held to the definitions' value; `# cpu: none`). `# cpu: none` (`test/asm/x86i_judge.ae`'s `cpu-none`): a
  program this host's CPU cannot run (AVX-512; doc/asm/AMD64-SURVEY.md, "What the CPU cannot run": own verdicts only) is not run by
  the CPU nor in lockstep; its rows are `x86i/NAME`, judged by its stated verdict alone, and `decode/NAME`; an `inject` control on it
  is judged against that verdict. Controls: `inject-avx-avxfp-xmm`, `step-avx-avxmov-xmm`, `inject-avx512-avxfp-xmm`,
  `inject-avx512-avxmov-xmm`. Their rows and the coverage are recorded by `bin/repr-asm x86i-check --record` on an amd64 host.

## 11. Queue 633, 633-D22 (a): the reciprocal square root approximations

The user's ruling 633-D22 (a) (2026-12-09): MLIR's rsqrt.mlir#1 (`x86.avx.rsqrt`, `llvm.x86.avx.rsqrt.ps.256`) is recorded on the
main host's CPU (AMD EPYC 7763, Zen 3, VRSQRTPS) and ported. The SDM and the APM state only the bound (|relative error| <=
1.5 * 2^-12); the values are the CPU's. The record, `test/mlir/rsqrt/vrsqrtps-zen3.edn` (main's run of `test/mlir/rsqrt/recorder`,
641620307; doc/mlir/MLIRI.md §17): a table of 2^12 outputs per exponent parity, the exponent rule over fields 1-254, 33 special
rows (and 15 again under DAZ and FTZ, the same), and the model swept equal to the CPU over all 2^32 inputs.
- **The family `rsqrt`** (`x86i/sem_rsqrt.ae`): RSQRTPS and RSQRTSS (legacy SSE, the destination's other lanes and the bits above
  128 kept, m128 aligned), VRSQRTPS (VEX.128 and VEX.256, the bits above zeroed) and VRSQRTSS (VEX, lanes 1-3 from the first
  source), register and memory forms; every lane `x86i.Rsqrt32`, the record's model exactly: a positive normal of exponent field
  e and mantissa m gives the table's entry of parity p = (e - 127) & 1 and of m's top 12 bits with its exponent field moved by
  -(e - 127 - p) / 2; a NaN quieted, sign and payload kept; the zeros, the infinities, every negative and the denormals (as their
  zero) the record's rules. No exception and no MXCSR flag (the record's rows, even a signalling NaN's); DAZ and FTZ change nothing
  (the record's rows under 0x9fc0); a rounding mode other than nearest, which the record does not hold, raises SIGILL
  (`:unimplemented`, AX8). No EVEX form (VRSQRT14 and VRSQRT28 are other instructions).
- **The table** (`x86i/rsqrt_table.ae`, generated): `test/mlir/rsqrt/table.ae`'s `go` writes `rsqrt_table.go` from the record (the
  hex of each parity, the rules as constants; a record of another model refused), converted to forms by repr/go's reader;
  its `check` holds the committed forms' strings and constants to the record's.
- **The program** `test/asm/x86i/rsqrt.s` (`# cpu: none`: the record is one CPU's, the lockstep host may be another's): vrsqrtps ymm
  from a register (rsqrt.mlir#1's inputs) and from memory (the special values), xmm, rsqrtps from a register and aligned memory,
  rsqrtss, vrsqrtss from a register and from memory, MXCSR after them; each result the record's (its rows, its table with the
  exponent rule). Controls: `inject-rsqrt-table` (`X86I_INJECT=rsqrt:table`, the table's entry for [1, 1 + 2^-12) with its lowest
  bit flipped) and `inject-rsqrt-rsqrt-xmm` (the destination's lowest bit). Proven on a scratch arm64 build of the committed forms:
  rsqrt.s exit 0, decode/ 72 instructions, both injected runs exit 1; by hand, a Go test of `Rsqrt32` against the record's 48 rows
  and its table at every mantissa of exponent fields 127 and 128 passed. Its rows are recorded by `bin/repr-asm x86i-check --record`
  on an amd64 host.
