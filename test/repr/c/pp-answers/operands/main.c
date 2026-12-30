/* The instructions of a small machine as its disassembler prints them. An operand an instruction doesn't use is left empty, and SHORT marks
   the narrow forms on the machines that have them; this one has none. */
#define SHORT
#define SPELL(...) #__VA_ARGS__
#define SPELL_ALL(...) SPELL(__VA_ARGS__)
#define INSN(code, name, ...) { code, #name, SPELL_ALL([__VA_ARGS__]) }
#define JUMP(code, name, ...) { code, #name, SPELL_ALL(name __VA_OPT__(if __VA_ARGS__ SHORT);) }
static const struct insn { unsigned char code; const char *name, *form; } insns[] = {
  INSN(0x10, add, r1, r2, r3),
  INSN(0x11, neg, , r2, r3),
  INSN(0x12, load, r1, , ),
  INSN(0x13, halt),
  INSN(0x14, swap, r1 , r2 SHORT , r3),
  JUMP(0x20, go),
  JUMP(0x21, branch, zero),
  JUMP(0x22, loop, r1, not zero),
};
